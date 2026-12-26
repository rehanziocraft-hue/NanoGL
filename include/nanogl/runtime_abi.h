#pragma once
#include <stdint.h>
#if defined(__cplusplus)
extern "C" {
#endif

#define NANOGL_RUNTIME_ABI_VERSION 1u
#define NANOGL_RUNTIME_CAP_GLES  (1u << 0)
#define NANOGL_RUNTIME_CAP_EGL_CONTEXT_ATTACH (1u << 1)

typedef struct NanoGLRuntimeInfo {
    uint32_t struct_size;
    uint32_t abi_version;
    uint32_t capabilities;
    int32_t gl_major;
    int32_t gl_minor;
    char gl_version[128];
    char gl_renderer[128];
} NanoGLRuntimeInfo;

/* These functions inspect/attach to an EGL context already made current by
 * the host. They do not create a context or implement Minecraft's GL ABI. */
uint32_t nanogl_runtime_abi_version(void);
int32_t nanogl_runtime_attach_current_context(NanoGLRuntimeInfo* out_info);
void nanogl_runtime_detach(void);

#if defined(__cplusplus)
}
#endif
