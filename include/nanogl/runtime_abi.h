#pragma once
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

#define NANOGL_RUNTIME_ABI_VERSION 2u
#define NANOGL_RUNTIME_CAP_GLES                 (1u << 0)
#define NANOGL_RUNTIME_CAP_EGL_CONTEXT_ATTACH  (1u << 1)
#define NANOGL_RUNTIME_CAP_GL_PROC_RESOLVER     (1u << 2)

typedef struct NanoGLRuntimeInfo {
    uint32_t struct_size;
    uint32_t abi_version;
    uint32_t capabilities;
    int32_t gl_major;
    int32_t gl_minor;
    char gl_version[128];
    char gl_renderer[128];
} NanoGLRuntimeInfo;

/* Inspect the EGL context already made current by the host. The host retains
 * ownership of the EGL context, display, and surface. */
uint32_t nanogl_runtime_abi_version(void);
int32_t nanogl_runtime_attach_current_context(NanoGLRuntimeInfo* out_info);
void nanogl_runtime_detach(void);

/* Resolve an OpenGL ES entry point for a host GL loader. Returns NULL for an
 * empty name or an unavailable symbol. The returned address is driver-owned;
 * callers must not free it. This does not emulate desktop OpenGL or translate
 * unsupported GL features. */
void* nanogl_runtime_get_proc_address(const char* name);

#if defined(__cplusplus)
}
#endif
