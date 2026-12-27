#include "nanogl/lwjgl_bridge.h"
#include <cassert>
#include <cstring>

namespace {
void marker_proc() {}
NanoGLGLProc resolver(void*, const char* name) {
    return std::strcmp(name, "glNanoGLLWJGLMarker") == 0 ? &marker_proc : nullptr;
}
}

int main() {
    assert(nanogl_lwjgl_bridge_abi_version() == NANOGL_LWJGL_BRIDGE_ABI_VERSION);
    NanoGLLWJGLBridge* bridge = reinterpret_cast<NanoGLLWJGLBridge*>(1);
    assert(nanogl_lwjgl_bridge_create(nullptr, &bridge) == NANOGL_LWJGL_BACKEND_UNAVAILABLE);
    assert(bridge == nullptr);
    assert(nanogl_lwjgl_bridge_create(nullptr, nullptr) == NANOGL_LWJGL_INVALID_ARGUMENT);
    assert(nanogl_lwjgl_bridge_get_proc_address(nullptr, "glNanoGLLWJGLMarker") == nullptr);
    assert(nanogl_lwjgl_bridge_function_provider() != nullptr);
    assert(nanogl_lwjgl_bridge_supports_feature(nullptr, 0x1u) == 0);
    NanoGLDesktopGLCapabilities invalid_caps{};
    assert(nanogl_lwjgl_bridge_get_capabilities(nullptr, &invalid_caps) == NANOGL_LWJGL_INVALID_ARGUMENT);

    NanoGLDesktopGLBackend backend{};
    backend.struct_size = sizeof(backend);
    backend.abi_version = NANOGL_DESKTOP_GL_ABI_VERSION;
    backend.resolve_proc = resolver;
    backend.capabilities.struct_size = sizeof(backend.capabilities);
    backend.capabilities.abi_version = NANOGL_DESKTOP_GL_ABI_VERSION;
    backend.capabilities.gl_major = 3;
    backend.capabilities.gl_minor = 3;
    backend.capabilities.feature_bits = 0x9u;
    backend.capabilities.max_texture_size = 2048;
    backend.capabilities.max_vertex_attributes = 16;

    NanoGLDesktopGL* desktop = nullptr;
    assert(nanogl_desktop_gl_create(&backend, &desktop) == NANOGL_DESKTOP_GL_OK);
    assert(nanogl_lwjgl_bridge_create(desktop, &bridge) == NANOGL_LWJGL_OK);
    assert(bridge != nullptr);
    assert(nanogl_lwjgl_bridge_get_proc_address(bridge, "glNanoGLLWJGLMarker") != nullptr);
    assert(nanogl_lwjgl_bridge_get_proc_address(bridge, "glNotImplemented") == nullptr);
    assert(nanogl_lwjgl_function_provider_get_proc_address(bridge, "glNanoGLLWJGLMarker") != nullptr);
    assert(nanogl_lwjgl_bridge_function_provider() == &nanogl_lwjgl_function_provider_get_proc_address);
    assert(nanogl_lwjgl_bridge_supports_feature(bridge, 0x1u) == 1);
    assert(nanogl_lwjgl_bridge_supports_feature(bridge, 0x3u) == 0);
    assert(nanogl_lwjgl_bridge_supports_feature(bridge, 0u) == 0);
    assert(nanogl_lwjgl_bridge_get_proc_address(bridge, nullptr) == nullptr);
    assert(nanogl_lwjgl_bridge_get_proc_address(bridge, "") == nullptr);
    const char* present[] = {"glNanoGLLWJGLMarker"};
    uint32_t missing_index = 7;
    assert(nanogl_lwjgl_bridge_validate_proc_set(bridge, present, 1, &missing_index)
           == NANOGL_LWJGL_OK);
    assert(missing_index == UINT32_MAX);
    const char* absent[] = {"glNanoGLLWJGLMarker", "glNotImplemented"};
    assert(nanogl_lwjgl_bridge_validate_proc_set(bridge, absent, 2, &missing_index)
           == NANOGL_LWJGL_UNSUPPORTED_FUNCTION);
    assert(missing_index == 1);
    assert(nanogl_lwjgl_bridge_validate_proc_set(bridge, nullptr, 1, &missing_index)
           == NANOGL_LWJGL_INVALID_ARGUMENT);

    NanoGLDesktopGLCapabilities caps{};
    caps.struct_size = sizeof(caps);
    assert(nanogl_lwjgl_bridge_get_capabilities(bridge, &caps) == NANOGL_LWJGL_OK);
    assert(caps.gl_major == 3 && caps.gl_minor == 3);
    assert(caps.max_texture_size == 2048);

    NanoGLDesktopGLCapabilities undersized_caps{};
    undersized_caps.struct_size = 1;
    assert(nanogl_lwjgl_bridge_get_capabilities(bridge, &undersized_caps)
           == NANOGL_LWJGL_BACKEND_UNAVAILABLE);

    nanogl_lwjgl_bridge_destroy(bridge);
    nanogl_desktop_gl_destroy(desktop);
    return 0;
}
