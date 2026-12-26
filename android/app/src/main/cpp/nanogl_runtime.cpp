#include "nanogl/runtime_abi.h"

#include <EGL/egl.h>
#include <GLES2/gl2.h>

#include <dlfcn.h>
#include <cstdlib>
#include <cstring>

namespace {

bool parse_gles_version(const char* version, int32_t* major, int32_t* minor) {
    if (version == nullptr || major == nullptr || minor == nullptr) return false;

    const char* cursor = std::strstr(version, "OpenGL ES");
    if (cursor != nullptr) {
        cursor += std::strlen("OpenGL ES");
    } else {
        cursor = version;
    }

    while (*cursor != '\0' && (*cursor < '0' || *cursor > '9')) ++cursor;
    if (*cursor == '\0') return false;

    char* end = nullptr;
    const long parsed_major = std::strtol(cursor, &end, 10);
    if (end == cursor || *end != '.') return false;

    cursor = end + 1;
    const long parsed_minor = std::strtol(cursor, &end, 10);
    if (end == cursor || parsed_major < 1 || parsed_major > 99 ||
        parsed_minor < 0 || parsed_minor > 99) return false;

    *major = static_cast<int32_t>(parsed_major);
    *minor = static_cast<int32_t>(parsed_minor);
    return true;
}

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

}  // namespace

extern "C" uint32_t nanogl_runtime_abi_version(void) {
    return NANOGL_RUNTIME_ABI_VERSION;
}

extern "C" int32_t nanogl_runtime_attach_current_context(NanoGLRuntimeInfo* out_info) {
    if (out_info == nullptr || out_info->struct_size < sizeof(NanoGLRuntimeInfo)) return 0;
    if (eglGetCurrentContext() == EGL_NO_CONTEXT ||
        eglGetCurrentDisplay() == EGL_NO_DISPLAY ||
        eglGetCurrentSurface(EGL_DRAW) == EGL_NO_SURFACE) return 0;

    // Do not call glGetError(): it would consume error state belonging to the host.
    const auto* version = glGetString(GL_VERSION);
    if (version == nullptr) return 0;

    NanoGLRuntimeInfo info{};
    info.struct_size = sizeof(NanoGLRuntimeInfo);
    info.abi_version = NANOGL_RUNTIME_ABI_VERSION;
    info.capabilities = NANOGL_RUNTIME_CAP_GLES |
                        NANOGL_RUNTIME_CAP_EGL_CONTEXT_ATTACH |
                        NANOGL_RUNTIME_CAP_GL_PROC_RESOLVER;
    if (!parse_gles_version(reinterpret_cast<const char*>(version),
                            &info.gl_major, &info.gl_minor)) return 0;

    copy_gl_string(info.gl_version, sizeof(info.gl_version), GL_VERSION);
    copy_gl_string(info.gl_renderer, sizeof(info.gl_renderer), GL_RENDERER);

    *out_info = info;
    return 1;
}

extern "C" void nanogl_runtime_detach(void) {
    // The host owns EGL. NanoGL must never unbind or destroy the host context.
}

extern "C" void* nanogl_runtime_get_proc_address(const char* name) {
    if (name == nullptr || name[0] == '\0') return nullptr;

    // EGL is the preferred resolver for extension and driver entry points.
    const auto egl_proc = eglGetProcAddress(name);
    if (egl_proc != nullptr) return reinterpret_cast<void*>(egl_proc);

    // Core GLES exports are also available from the system GLES library.
    static void* gles_library = dlopen("libGLESv2.so", RTLD_NOW | RTLD_LOCAL);
    if (gles_library == nullptr) return nullptr;
    return dlsym(gles_library, name);
}
