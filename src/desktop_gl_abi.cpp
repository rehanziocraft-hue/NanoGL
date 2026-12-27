#include "nanogl/desktop_gl_abi.h"

#include <cstring>
#include <cstddef>
#include <new>

struct NanoGLDesktopGL {
    NanoGLDesktopGLBackend backend{};
};

namespace {
bool valid_version(const NanoGLDesktopGLCapabilities& caps) {
    if (caps.gl_major < 1 || caps.gl_major > 4) return false;
    if (caps.gl_major == 1 && caps.gl_minor > 5) return false;
    if (caps.gl_major == 2 && caps.gl_minor > 1) return false;
    if (caps.gl_major == 3 && caps.gl_minor > 3) return false;
    if (caps.gl_major == 4 && caps.gl_minor > 6) return false;
    return true;
}

bool valid_name(const char* name) {
    if (!name || !name[0]) return false;
    for (std::size_t i = 0; i <= NANOGL_DESKTOP_GL_MAX_PROC_NAME; ++i) {
        const unsigned char ch = static_cast<unsigned char>(name[i]);
        if (ch == 0) return i > 0;
        if (ch <= 0x20 || ch == 0x7f) return false;
    }
    return false;
}
}

extern "C" uint32_t nanogl_desktop_gl_abi_version(void) {
    return NANOGL_DESKTOP_GL_ABI_VERSION;
}

extern "C" NanoGLDesktopGLStatus nanogl_desktop_gl_create(
    const NanoGLDesktopGLBackend* backend, NanoGLDesktopGL** out_context) {
    if (!out_context) return NANOGL_DESKTOP_GL_INVALID_ARGUMENT;
    *out_context = nullptr;
    if (!backend || backend->struct_size < sizeof(NanoGLDesktopGLBackend))
        return NANOGL_DESKTOP_GL_INVALID_ARGUMENT;
    if (backend->abi_version != NANOGL_DESKTOP_GL_ABI_VERSION ||
        backend->capabilities.abi_version != NANOGL_DESKTOP_GL_ABI_VERSION ||
        backend->capabilities.struct_size < sizeof(NanoGLDesktopGLCapabilities))
        return NANOGL_DESKTOP_GL_ABI_MISMATCH;
    if (!backend->resolve_proc) return NANOGL_DESKTOP_GL_NO_RESOLVER;
    if (!valid_version(backend->capabilities)) return NANOGL_DESKTOP_GL_UNSUPPORTED_VERSION;

    auto* context = new (std::nothrow) NanoGLDesktopGL();
    if (!context) return NANOGL_DESKTOP_GL_NOT_READY;
    context->backend = *backend;
    *out_context = context;
    return NANOGL_DESKTOP_GL_OK;
}

extern "C" void nanogl_desktop_gl_destroy(NanoGLDesktopGL* context) {
    delete context;
}

extern "C" NanoGLDesktopGLStatus nanogl_desktop_gl_get_capabilities(
    const NanoGLDesktopGL* context, NanoGLDesktopGLCapabilities* out_capabilities) {
    if (!context || !out_capabilities ||
        out_capabilities->struct_size < sizeof(NanoGLDesktopGLCapabilities))
        return NANOGL_DESKTOP_GL_INVALID_ARGUMENT;
    *out_capabilities = context->backend.capabilities;
    return NANOGL_DESKTOP_GL_OK;
}

extern "C" int32_t nanogl_desktop_gl_supports_feature(const NanoGLDesktopGL* context,uint64_t mask){if(!context||mask==0)return 0;return (context->backend.capabilities.feature_bits&mask)==mask?1:0;}

extern "C" NanoGLGLProc nanogl_desktop_gl_get_proc_address(
    const NanoGLDesktopGL* context, const char* name) {
    if (!context || !valid_name(name)) return nullptr;
    // Resolver ownership and semantic correctness belong to the registered backend.
    try {
        return context->backend.resolve_proc(context->backend.user_data, name);
    } catch (...) {
        return nullptr;
    }
}

extern "C" NanoGLDesktopGLStatus nanogl_desktop_gl_validate_proc_set(
    const NanoGLDesktopGL* context, const char* const* names,
    uint32_t name_count, uint32_t* missing_index) {
    if (missing_index) *missing_index = UINT32_MAX;
    if (!context || (name_count != 0 && !names) || name_count > 4096u)
        return NANOGL_DESKTOP_GL_INVALID_ARGUMENT;
    for (uint32_t i = 0; i < name_count; ++i) {
        if (!valid_name(names[i])) {
            if (missing_index) *missing_index = i;
            return NANOGL_DESKTOP_GL_INVALID_ARGUMENT;
        }
        if (!nanogl_desktop_gl_get_proc_address(context, names[i])) {
            if (missing_index) *missing_index = i;
            return NANOGL_DESKTOP_GL_NOT_READY;
        }
    }
    return NANOGL_DESKTOP_GL_OK;
}
