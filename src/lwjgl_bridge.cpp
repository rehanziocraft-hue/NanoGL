#include "nanogl/lwjgl_bridge.h"
#include <new>

struct NanoGLLWJGLBridge {
    const NanoGLDesktopGL* desktop_context{nullptr};
};

extern "C" uint32_t nanogl_lwjgl_bridge_abi_version(void) {
    return NANOGL_LWJGL_BRIDGE_ABI_VERSION;
}

extern "C" NanoGLLWJGLStatus nanogl_lwjgl_bridge_create(
    const NanoGLDesktopGL* desktop_context, NanoGLLWJGLBridge** out_bridge) {
    if (!out_bridge) return NANOGL_LWJGL_INVALID_ARGUMENT;
    *out_bridge = nullptr;
    if (!desktop_context) return NANOGL_LWJGL_BACKEND_UNAVAILABLE;

    NanoGLDesktopGLCapabilities caps{};
    caps.struct_size = sizeof(caps);
    if (nanogl_desktop_gl_get_capabilities(desktop_context, &caps) != NANOGL_DESKTOP_GL_OK)
        return NANOGL_LWJGL_BACKEND_UNAVAILABLE;

    auto* bridge = new (std::nothrow) NanoGLLWJGLBridge();
    if (!bridge) return NANOGL_LWJGL_BACKEND_UNAVAILABLE;
    bridge->desktop_context = desktop_context;
    *out_bridge = bridge;
    return NANOGL_LWJGL_OK;
}

extern "C" void nanogl_lwjgl_bridge_destroy(NanoGLLWJGLBridge* bridge) {
    delete bridge;
}

extern "C" NanoGLGLProc nanogl_lwjgl_bridge_get_proc_address(
    const NanoGLLWJGLBridge* bridge, const char* name) {
    if (!bridge || !bridge->desktop_context) return nullptr;
    return nanogl_desktop_gl_get_proc_address(bridge->desktop_context, name);
}

extern "C" NanoGLGLProc nanogl_lwjgl_function_provider_get_proc_address(
    void* user_data, const char* name) {
    return nanogl_lwjgl_bridge_get_proc_address(
        static_cast<const NanoGLLWJGLBridge*>(user_data), name);
}

extern "C" NanoGLLWJGLFunctionProvider nanogl_lwjgl_bridge_function_provider(void) {
    return &nanogl_lwjgl_function_provider_get_proc_address;
}

extern "C" NanoGLLWJGLStatus nanogl_lwjgl_bridge_get_capabilities(
    const NanoGLLWJGLBridge* bridge, NanoGLDesktopGLCapabilities* out_capabilities) {
    if (!bridge || !bridge->desktop_context || !out_capabilities)
        return NANOGL_LWJGL_INVALID_ARGUMENT;
    return nanogl_desktop_gl_get_capabilities(bridge->desktop_context, out_capabilities)
        == NANOGL_DESKTOP_GL_OK ? NANOGL_LWJGL_OK : NANOGL_LWJGL_BACKEND_UNAVAILABLE;
}

extern "C" int32_t nanogl_lwjgl_bridge_supports_feature(
    const NanoGLLWJGLBridge* bridge, uint64_t feature_mask) {
    if (!bridge || !bridge->desktop_context) return 0;
    return nanogl_desktop_gl_supports_feature(bridge->desktop_context, feature_mask);
}

extern "C" NanoGLLWJGLStatus nanogl_lwjgl_bridge_validate_proc_set(
    const NanoGLLWJGLBridge* bridge, const char* const* names,
    uint32_t name_count, uint32_t* missing_index) {
    if (missing_index) *missing_index = UINT32_MAX;
    if (!bridge || !bridge->desktop_context || (name_count != 0 && !names) ||
        name_count > 4096u)
        return NANOGL_LWJGL_INVALID_ARGUMENT;
    const NanoGLDesktopGLStatus status = nanogl_desktop_gl_validate_proc_set(
        bridge->desktop_context, names, name_count, missing_index);
    if (status == NANOGL_DESKTOP_GL_OK) return NANOGL_LWJGL_OK;
    if (status == NANOGL_DESKTOP_GL_INVALID_ARGUMENT) return NANOGL_LWJGL_INVALID_ARGUMENT;
    return NANOGL_LWJGL_UNSUPPORTED_FUNCTION;
}
