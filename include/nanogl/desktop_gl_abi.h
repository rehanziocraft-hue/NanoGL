#pragma once
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NANOGL_DESKTOP_GL_ABI_VERSION 1u
#define NANOGL_DESKTOP_GL_MAX_PROC_NAME 255u

typedef void (*NanoGLGLProc)(void);
typedef NanoGLGLProc (*NanoGLDesktopGLUserResolver)(void* user_data, const char* name);

typedef enum NanoGLDesktopGLStatus {
    NANOGL_DESKTOP_GL_OK = 0,
    NANOGL_DESKTOP_GL_INVALID_ARGUMENT = 1,
    NANOGL_DESKTOP_GL_ABI_MISMATCH = 2,
    NANOGL_DESKTOP_GL_UNSUPPORTED_VERSION = 3,
    NANOGL_DESKTOP_GL_NO_RESOLVER = 4,
    NANOGL_DESKTOP_GL_NOT_READY = 5
} NanoGLDesktopGLStatus;

typedef struct NanoGLDesktopGLCapabilities {
    uint32_t struct_size;
    uint32_t abi_version;
    uint16_t gl_major;
    uint16_t gl_minor;
    uint64_t feature_bits;
    uint32_t max_texture_size;
    uint32_t max_vertex_attributes;
} NanoGLDesktopGLCapabilities;

typedef struct NanoGLDesktopGLBackend {
    uint32_t struct_size;
    uint32_t abi_version;
    void* user_data;
    NanoGLDesktopGLUserResolver resolve_proc;
    NanoGLDesktopGLCapabilities capabilities;
} NanoGLDesktopGLBackend;

typedef struct NanoGLDesktopGL NanoGLDesktopGL;

/*
 * This is a backend-registration boundary, not an OpenGL translator.
 * A backend may be registered only after it implements the advertised desktop
 * GL semantics. The ABI never promotes GLES symbols to desktop GL by name.
 */
NanoGLDesktopGLStatus nanogl_desktop_gl_create(
    const NanoGLDesktopGLBackend* backend, NanoGLDesktopGL** out_context);
void nanogl_desktop_gl_destroy(NanoGLDesktopGL* context);
NanoGLDesktopGLStatus nanogl_desktop_gl_get_capabilities(
    const NanoGLDesktopGL* context, NanoGLDesktopGLCapabilities* out_capabilities);
int32_t nanogl_desktop_gl_supports_feature(const NanoGLDesktopGL* context, uint64_t feature_mask);
NanoGLGLProc nanogl_desktop_gl_get_proc_address(
    const NanoGLDesktopGL* context, const char* name);
/* Validates a caller-supplied function set; missing_index receives the first missing entry. */
NanoGLDesktopGLStatus nanogl_desktop_gl_validate_proc_set(
    const NanoGLDesktopGL* context, const char* const* names,
    uint32_t name_count, uint32_t* missing_index);
uint32_t nanogl_desktop_gl_abi_version(void);

#ifdef __cplusplus
}
#endif
