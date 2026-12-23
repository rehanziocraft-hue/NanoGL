#include <jni.h>
#include <android/native_window_jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <chrono>
#include <string>

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "NanoGL", __VA_ARGS__)

namespace {
ANativeWindow* windowHandle = nullptr;
EGLDisplay displayHandle = EGL_NO_DISPLAY;
EGLSurface surfaceHandle = EGL_NO_SURFACE;
EGLContext contextHandle = EGL_NO_CONTEXT;
GLuint program = 0;
GLuint vertexBuffer = 0;
GLint colorLocation = -1;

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
    colorLocation = glGetUniformLocation(program,"uColor");
    const GLfloat vertices[] = {-0.72f,-0.58f, 0.72f,-0.58f, 0.0f,0.72f};
    glGenBuffers(1,&vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER,vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,nullptr);
    return glGetError() == GL_NO_ERROR;
}

void releaseEgl() {
    if (displayHandle != EGL_NO_DISPLAY) {
        eglMakeCurrent(displayHandle,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        if (program) glDeleteProgram(program);
        if (vertexBuffer) glDeleteBuffers(1,&vertexBuffer);
        if (surfaceHandle != EGL_NO_SURFACE) eglDestroySurface(displayHandle,surfaceHandle);
        if (contextHandle != EGL_NO_CONTEXT) eglDestroyContext(displayHandle,contextHandle);
        eglTerminate(displayHandle);
    }
    program=0; vertexBuffer=0; surfaceHandle=EGL_NO_SURFACE;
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
    std::string info="READY - ";
    info += renderer ? renderer : "Unknown GPU";
    info += " - ";
    info += version ? version : "OpenGL ES";
    return env->NewStringUTF(info.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_dev_nanogl_demo_MainActivity_nativeDraw(JNIEnv* env, jobject) {
    if (displayHandle == EGL_NO_DISPLAY ||
        !eglMakeCurrent(displayHandle,surfaceHandle,surfaceHandle,contextHandle))
        return env->NewStringUTF("ERROR - EGL context unavailable");
    EGLint width=0,height=0;
    eglQuerySurface(displayHandle,surfaceHandle,EGL_WIDTH,&width);
    eglQuerySurface(displayHandle,surfaceHandle,EGL_HEIGHT,&height);
    glViewport(0,0,width,height);
    glClearColor(0.035f,0.07f,0.12f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(program);
    const auto ticks = std::chrono::steady_clock::now().time_since_epoch();
    const float t = static_cast<float>(
        std::chrono::duration_cast<std::chrono::milliseconds>(ticks).count() % 6000) / 6000.0f;
    glUniform4f(colorLocation,0.1f+0.2f*t,0.85f-0.2f*t,0.72f,1.0f);
    glBindBuffer(GL_ARRAY_BUFFER,vertexBuffer);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,nullptr);
    glDrawArrays(GL_TRIANGLES,0,3);
    if (!eglSwapBuffers(displayHandle,surfaceHandle))
        return env->NewStringUTF("ERROR - eglSwapBuffers failed");
    return env->NewStringUTF("NanoGL GLES3 preview");
}

extern "C" JNIEXPORT void JNICALL
Java_dev_nanogl_demo_MainActivity_nativeStop(JNIEnv*, jobject) { releaseEgl(); }
