#include "nanogl/desktop_gl_abi.h"

#include <cassert>
#include <cstring>
#include <stdexcept>
#include <string>

namespace {
void marker_proc() {}
NanoGLGLProc resolve(void*, const char* name) {
    return std::strcmp(name, "glNanoGLTestMarker") == 0 ? &marker_proc : nullptr;
}
NanoGLGLProc throwing_resolve(void*, const char*) { throw std::runtime_error("resolver failure"); }
NanoGLDesktopGLBackend make_backend() {
    NanoGLDesktopGLBackend backend{};
    backend.struct_size = sizeof(backend);
    backend.abi_version = NANOGL_DESKTOP_GL_ABI_VERSION;
    backend.resolve_proc = resolve;
    backend.capabilities.struct_size = sizeof(backend.capabilities);
    backend.capabilities.abi_version = NANOGL_DESKTOP_GL_ABI_VERSION;
    backend.capabilities.gl_major = 3;
    backend.capabilities.gl_minor = 3;
    backend.capabilities.feature_bits = 0x5u;
    backend.capabilities.max_texture_size = 4096;
    backend.capabilities.max_vertex_attributes = 16;
    return backend;
}
}

int main() {
    assert(nanogl_desktop_gl_abi_version() == NANOGL_DESKTOP_GL_ABI_VERSION);
    NanoGLDesktopGL* context = reinterpret_cast<NanoGLDesktopGL*>(1);
    assert(nanogl_desktop_gl_create(nullptr, &context) == NANOGL_DESKTOP_GL_INVALID_ARGUMENT);
    assert(context == nullptr);

    auto backend = make_backend();
    assert(nanogl_desktop_gl_create(&backend, &context) == NANOGL_DESKTOP_GL_OK);
    assert(context != nullptr);
    assert(nanogl_desktop_gl_get_proc_address(context, nullptr) == nullptr);
    assert(nanogl_desktop_gl_get_proc_address(context, "") == nullptr);
    assert(nanogl_desktop_gl_get_proc_address(context, "gl NanoGL") == nullptr);
    assert(nanogl_desktop_gl_get_proc_address(context, "glNanoGLTestMarker") != nullptr);
    assert(nanogl_desktop_gl_get_proc_address(context, "glNotProvided") == nullptr);
    const char* available_set[] = {"glNanoGLTestMarker"};
    uint32_t missing_index = 99;
    assert(nanogl_desktop_gl_validate_proc_set(context, available_set, 1, &missing_index)
           == NANOGL_DESKTOP_GL_OK);
    assert(missing_index == UINT32_MAX);
    const char* missing_set[] = {"glNanoGLTestMarker", "glMissingEntry"};
    assert(nanogl_desktop_gl_validate_proc_set(context, missing_set, 2, &missing_index)
           == NANOGL_DESKTOP_GL_NOT_READY);
    assert(missing_index == 1);
    const char* invalid_set[] = {"glNanoGLTestMarker", "bad name"};
    assert(nanogl_desktop_gl_validate_proc_set(context, invalid_set, 2, &missing_index)
           == NANOGL_DESKTOP_GL_INVALID_ARGUMENT);
    assert(missing_index == 1);
    assert(nanogl_desktop_gl_validate_proc_set(context, nullptr, 1, &missing_index)
           == NANOGL_DESKTOP_GL_INVALID_ARGUMENT);
    assert(nanogl_desktop_gl_validate_proc_set(context, nullptr, 0, &missing_index)
           == NANOGL_DESKTOP_GL_OK);
    assert(nanogl_desktop_gl_supports_feature(context, 0x1u) == 1);
    assert(nanogl_desktop_gl_supports_feature(context, 0x5u) == 1);
    assert(nanogl_desktop_gl_supports_feature(context, 0x3u) == 0);
    assert(nanogl_desktop_gl_supports_feature(context, 0u) == 0);
    const std::string too_long_name(256, 'x');
    assert(nanogl_desktop_gl_get_proc_address(context, too_long_name.c_str()) == nullptr);
    backend.resolve_proc = throwing_resolve;
    NanoGLDesktopGL* throwing_context = nullptr;
    assert(nanogl_desktop_gl_create(&backend, &throwing_context) == NANOGL_DESKTOP_GL_OK);
    assert(nanogl_desktop_gl_get_proc_address(throwing_context, "glThrows") == nullptr);
    nanogl_desktop_gl_destroy(throwing_context);

    NanoGLDesktopGLCapabilities caps{};
    caps.struct_size = sizeof(caps);
    assert(nanogl_desktop_gl_get_capabilities(context, &caps) == NANOGL_DESKTOP_GL_OK);
    assert(caps.gl_major == 3 && caps.gl_minor == 3);
    assert(caps.max_texture_size == 4096);

    nanogl_desktop_gl_destroy(context);
    context = nullptr;

    backend.capabilities.gl_major = 5;
    assert(nanogl_desktop_gl_create(&backend, &context) ==
           NANOGL_DESKTOP_GL_UNSUPPORTED_VERSION);
    assert(context == nullptr);

    backend = make_backend();
    backend.abi_version = NANOGL_DESKTOP_GL_ABI_VERSION + 1u;
    assert(nanogl_desktop_gl_create(&backend, &context) == NANOGL_DESKTOP_GL_ABI_MISMATCH);
    assert(context == nullptr);

    backend = make_backend();
    backend.capabilities.struct_size = sizeof(NanoGLDesktopGLCapabilities) - 1u;
    assert(nanogl_desktop_gl_create(&backend, &context) == NANOGL_DESKTOP_GL_ABI_MISMATCH);
    assert(context == nullptr);

    backend = make_backend();
    assert(nanogl_desktop_gl_create(&backend, &context) == NANOGL_DESKTOP_GL_OK);
    NanoGLDesktopGLCapabilities too_small{};
    too_small.struct_size = sizeof(too_small) - 1u;
    assert(nanogl_desktop_gl_get_capabilities(context, &too_small) ==
           NANOGL_DESKTOP_GL_INVALID_ARGUMENT);
    nanogl_desktop_gl_destroy(context);
    context = nullptr;

    backend = make_backend();
    backend.resolve_proc = nullptr;
    assert(nanogl_desktop_gl_create(&backend, &context) == NANOGL_DESKTOP_GL_NO_RESOLVER);
    assert(context == nullptr);
    return 0;
}
