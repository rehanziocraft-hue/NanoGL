#pragma once
#include <stdint.h>
#include "nanogl/desktop_gl_abi.h"
#ifdef __cplusplus
extern "C" {
#endif

#define NANOGL_LWJGL_BRIDGE_ABI_VERSION 1u

typedef struct NanoGLLWJGLBridge NanoGLLWJGLBridge;
/* Shape expected by a native LWJGL FunctionProvider callback. */
typedef NanoGLGLProc (*NanoGLLWJGLFunctionProvider)(void* user_data, const char* name);

typedef enum NanoGLLWJGLStatus {
    NANOGL_LWJGL_OK = 0,
    NANOGL_LWJGL_INVALID_ARGUMENT = 1,
    NANOGL_LWJGL_BACKEND_UNAVAILABLE = 2,
    NANOGL_LWJGL_UNSUPPORTED_FUNCTION = 3,
    NANOGL_LWJGL_ABI_MISMATCH = 4
} NanoGLLWJGLStatus;

/* The desktop context is borrowed and must outlive the bridge. */
uint32_t nanogl_lwjgl_bridge_abi_version(void);
NanoGLLWJGLStatus nanogl_lwjgl_bridge_create(
    const NanoGLDesktopGL* desktop_context, NanoGLLWJGLBridge** out_bridge);
void nanogl_lwjgl_bridge_destroy(NanoGLLWJGLBridge* bridge);
NanoGLGLProc nanogl_lwjgl_bridge_get_proc_address(
    const NanoGLLWJGLBridge* bridge, const char* name);
NanoGLGLProc nanogl_lwjgl_function_provider_get_proc_address(
    void* user_data, const char* name);
NanoGLLWJGLFunctionProvider nanogl_lwjgl_bridge_function_provider(void);
NanoGLLWJGLStatus nanogl_lwjgl_bridge_get_capabilities(
    const NanoGLLWJGLBridge* bridge, NanoGLDesktopGLCapabilities* out_capabilities);
int32_t nanogl_lwjgl_bridge_supports_feature(
    const NanoGLLWJGLBridge* bridge, uint64_t feature_mask);
NanoGLLWJGLStatus nanogl_lwjgl_bridge_validate_proc_set(
    const NanoGLLWJGLBridge* bridge, const char* const* names,
    uint32_t name_count, uint32_t* missing_index);

#ifdef __cplusplus
}
#endif
