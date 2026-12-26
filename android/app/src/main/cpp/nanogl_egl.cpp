#include <jni.h>
#include "nanogl_rust_core.h"
#include <android/native_window_jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>
#include <atomic>

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "NanoGL", __VA_ARGS__)

namespace {
ANativeWindow* windowHandle = nullptr;
EGLDisplay displayHandle = EGL_NO_DISPLAY;
EGLSurface surfaceHandle = EGL_NO_SURFACE;
EGLContext contextHandle = EGL_NO_CONTEXT;
GLuint program = 0;
GLuint vertexBuffer = 0;
GLuint colorLocation = 0;
GLuint renderTexture = 0;
GLuint renderFramebuffer = 0;
int targetWidth = 0;
int targetHeight = 0;
std::atomic<float> renderScale{0.75f};

const char* vertexShader = "#version 300 es\n"
    "layout(location=0) in vec2 aPosition;\n"
    "void main(){ gl_Position=vec4(aPosition,0.0,1.0); }\n";
const char* fragmentShader = "#version 300 es\n"
    "precision mediump float;\n"
    "uniform vec4 uColor; out vec4 fragColor;\n"
    "void main(){ fragColor=uColor; }\n";

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        LOGE("Shader compile failed: %s", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool ensureRenderTarget(int width, int height) {
    width = std::max(1, width);
    height = std::max(1, height);
    if (renderFramebuffer && width == targetWidth && height == targetHeight) return true;

    if (renderFramebuffer) glDeleteFramebuffers(1, &renderFramebuffer);
    if (renderTexture) glDeleteTextures(1, &renderTexture);
    renderFramebuffer = 0;
    renderTexture = 0;
    targetWidth = width;
    targetHeight = height;

    glGenTextures(1, &renderTexture);
    glBindTexture(GL_TEXTURE_2D, renderTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    glGenFramebuffers(1, &renderFramebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, renderFramebuffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, renderTexture, 0);
    const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (!complete) {
        LOGE("Offscreen framebuffer incomplete at %dx%d", width, height);
        glDeleteFramebuffers(1, &renderFramebuffer);
        glDeleteTextures(1, &renderTexture);
        renderFramebuffer = renderTexture = 0;
        targetWidth = targetHeight = 0;
        return false;
    }
    return true;
}

bool initEgl(ANativeWindow* window) {
    displayHandle = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (displayHandle == EGL_NO_DISPLAY || !eglInitialize(displayHandle, nullptr, nullptr)) return false;
    const EGLint attrs[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT_KHR, EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig config{};
    EGLint count=0;
    if (!eglChooseConfig(displayHandle, attrs, &config, 1, &count) || count < 1) return false;
    if (!eglBindAPI(EGL_OPENGL_ES_API)) return false;
    const EGLint contextAttrs[] = {EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    contextHandle = eglCreateContext(displayHandle, config, EGL_NO_CONTEXT, contextAttrs);
    surfaceHandle = eglCreateWindowSurface(displayHandle, config, window, nullptr);
    if (contextHandle == EGL_NO_CONTEXT || surfaceHandle == EGL_NO_SURFACE) return false;
    if (!eglMakeCurrent(displayHandle, surfaceHandle, surfaceHandle, contextHandle)) return false;

    const GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShader);
    const GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);
    if (!vs || !fs) return false;
    program = glCreateProgram();
    glAttachShader(program,vs);
    glAttachShader(program,fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint linked=GL_FALSE;
    glGetProgramiv(program,GL_LINK_STATUS,&linked);
    if (!linked) return false;
    colorLocation = static_cast<GLuint>(glGetUniformLocation(program,"uColor"));
    const GLfloat vertices[] = {-0.72f,-0.58f, 0.72f,-0.58f, 0.0f,0.72f};
    glGenBuffers(1,&vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER,vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    return glGetError() == GL_NO_ERROR;
}

void releaseEgl() {
    if (displayHandle != EGL_NO_DISPLAY) {
        // Delete GL resources with a valid context current on this thread.
        if (contextHandle != EGL_NO_CONTEXT && surfaceHandle != EGL_NO_SURFACE) {
            eglMakeCurrent(displayHandle, surfaceHandle, surfaceHandle, contextHandle);
        }
        if (program) glDeleteProgram(program);
        if (vertexBuffer) glDeleteBuffers(1,&vertexBuffer);
        if (renderFramebuffer) glDeleteFramebuffers(1,&renderFramebuffer);
        if (renderTexture) glDeleteTextures(1,&renderTexture);
        eglMakeCurrent(displayHandle,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        if (surfaceHandle != EGL_NO_SURFACE) eglDestroySurface(displayHandle,surfaceHandle);
        if (contextHandle != EGL_NO_CONTEXT) eglDestroyContext(displayHandle,contextHandle);
        eglTerminate(displayHandle);
    }
    program=0; vertexBuffer=0; renderFramebuffer=0; renderTexture=0;
    targetWidth=targetHeight=0; surfaceHandle=EGL_NO_SURFACE;
    contextHandle=EGL_NO_CONTEXT; displayHandle=EGL_NO_DISPLAY;
    if (windowHandle) ANativeWindow_release(windowHandle);
    windowHandle=nullptr;
}
}

extern "C" JNIEXPORT jstring JNICALL
Java_dev_nanogl_demo_MainActivity_nativeStart(JNIEnv* env, jobject, jobject surface) {
    releaseEgl();
    windowHandle = ANativeWindow_fromSurface(env,surface);
    if (!windowHandle || !initEgl(windowHandle)) {
        const EGLint error=eglGetError();
        LOGE("EGL initialization failed: 0x%x",error);
        releaseEgl();
        return env->NewStringUTF("ERROR - EGL/GLES 3 initialization failed");
    }
    const char* renderer=reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    const char* version=reinterpret_cast<const char*>(glGetString(GL_VERSION));
    std::string info="READY - NanoGL RustCore v";
    info += std::to_string(nanogl_core_abi_version());
    info += " - ";
    info += renderer ? renderer : "Unknown GPU";
    info += " - ";
    info += version ? version : "OpenGL ES";
    // nativeStart runs on the surface callback thread; release ownership
    // before the dedicated render thread attempts to acquire this context.
    eglMakeCurrent(displayHandle, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    return env->NewStringUTF(info.c_str());
}

extern "C" JNIEXPORT void JNICALL
Java_dev_nanogl_demo_MainActivity_nativeSetRenderScale(JNIEnv*, jobject, jfloat scale) {
    renderScale.store(nanogl_core_set_scale(static_cast<float>(scale)), std::memory_order_relaxed);
}

extern "C" JNIEXPORT void JNICALL
Java_dev_nanogl_demo_MainActivity_nativeSetAdaptive(JNIEnv*, jobject, jboolean enabled) {
    nanogl_core_set_adaptive(enabled == JNI_TRUE);
}

extern "C" JNIEXPORT jstring JNICALL
Java_dev_nanogl_demo_MainActivity_nativeDraw(JNIEnv* env, jobject) {
    const auto frameStart = std::chrono::steady_clock::now();
    if (displayHandle == EGL_NO_DISPLAY ||
        !eglMakeCurrent(displayHandle,surfaceHandle,surfaceHandle,contextHandle))
        return env->NewStringUTF("ERROR - EGL context unavailable");
    EGLint width=0,height=0;
    eglQuerySurface(displayHandle,surfaceHandle,EGL_WIDTH,&width);
    eglQuerySurface(displayHandle,surfaceHandle,EGL_HEIGHT,&height);
    const int scaledWidth=std::max(1,static_cast<int>(std::lround(width*renderScale.load(std::memory_order_relaxed))));
    const int scaledHeight=std::max(1,static_cast<int>(std::lround(height*renderScale.load(std::memory_order_relaxed))));
    if (!ensureRenderTarget(scaledWidth,scaledHeight))
        return env->NewStringUTF("ERROR - render target unavailable");

    glBindFramebuffer(GL_FRAMEBUFFER,renderFramebuffer);
    glViewport(0,0,scaledWidth,scaledHeight);
    glClearColor(0.035f,0.07f,0.12f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(program);
    const auto ticks = std::chrono::steady_clock::now().time_since_epoch();
    const float t = static_cast<float>(
        std::chrono::duration_cast<std::chrono::milliseconds>(ticks).count() % 6000) / 6000.0f;
    glUniform4f(static_cast<GLint>(colorLocation),0.1f+0.2f*t,0.85f-0.2f*t,0.72f,1.0f);
    glBindBuffer(GL_ARRAY_BUFFER,vertexBuffer);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,nullptr);
    glDrawArrays(GL_TRIANGLES,0,3);

    glBindFramebuffer(GL_READ_FRAMEBUFFER,renderFramebuffer);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER,0);
    glBlitFramebuffer(0,0,scaledWidth,scaledHeight,0,0,width,height,
                      GL_COLOR_BUFFER_BIT,GL_LINEAR);
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    if (!eglSwapBuffers(displayHandle,surfaceHandle)) {
        const EGLint error = eglGetError();
        eglMakeCurrent(displayHandle, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        LOGE("eglSwapBuffers failed: 0x%x", error);
        return env->NewStringUTF("ERROR - eglSwapBuffers failed");
    }
    // Release the context between frames so lifecycle cleanup can safely run
    // on the UI thread after the render loop has stopped.
    eglMakeCurrent(displayHandle, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    const auto frameEnd = std::chrono::steady_clock::now();
    const auto frameNs = std::chrono::duration_cast<std::chrono::nanoseconds>(frameEnd - frameStart).count();
    const auto safeFrameNs = static_cast<uint64_t>(std::max<int64_t>(0, frameNs));
    nanogl_core_record_frame(safeFrameNs);
    renderScale.store(nanogl_core_adaptive_update(safeFrameNs, 60), std::memory_order_relaxed);
    return env->NewStringUTF("NanoGL GLES3 + Rust Core preview");
}

extern "C" JNIEXPORT void JNICALL
Java_dev_nanogl_demo_MainActivity_nativeStop(JNIEnv*, jobject) { releaseEgl(); }
