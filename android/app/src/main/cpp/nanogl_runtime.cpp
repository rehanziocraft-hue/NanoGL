#include "nanogl/runtime_abi.h"

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <cstring>

namespace {
thread_local bool g_attached = false;

void copy_gl_string(char* destination, size_t capacity, GLenum name) {
    if (capacity == 0) return;
    const auto* value = glGetString(name);
    if (value == nullptr) {
        destination[0] = '\0';
        return;
    }
    std::strncpy(destination, reinterpret_cast<const char*>(value), capacity - 1);
    destination[capacity - 1] = '\0';
}
}

extern "C" uint32_t nanogl_runtime_abi_version(void) {
    return NANOGL_RUNTIME_ABI_VERSION;
}

extern "C" int32_t nanogl_runtime_attach_current_context(NanoGLRuntimeInfo* out_info) {
    if (out_info == nullptr || out_info->struct_size < sizeof(NanoGLRuntimeInfo)) return 0;
    if (eglGetCurrentContext() == EGL_NO_CONTEXT ||
        eglGetCurrentDisplay() == EGL_NO_DISPLAY ||
        eglGetCurrentSurface(EGL_DRAW) == EGL_NO_SURFACE) return 0;

    const auto* version = glGetString(GL_VERSION);
    if (version == nullptr || glGetError() != GL_NO_ERROR) return 0;

    NanoGLRuntimeInfo info{};
    info.struct_size = sizeof(NanoGLRuntimeInfo);
    info.abi_version = NANOGL_RUNTIME_ABI_VERSION;
    info.capabilities = NANOGL_RUNTIME_CAP_GLES | NANOGL_RUNTIME_CAP_EGL_CONTEXT_ATTACH;
    glGetIntegerv(GL_MAJOR_VERSION, &info.gl_major);
    glGetIntegerv(GL_MINOR_VERSION, &info.gl_minor);
    copy_gl_string(info.gl_version, sizeof(info.gl_version), GL_VERSION);
    copy_gl_string(info.gl_renderer, sizeof(info.gl_renderer), GL_RENDERER);
    if (glGetError() != GL_NO_ERROR) return 0;

    *out_info = info;
    g_attached = true;
    return 1;
}

extern "C" void nanogl_runtime_detach(void) {
    // The host owns EGL. NanoGL must never unbind or destroy the host context.
    g_attached = false;
}
