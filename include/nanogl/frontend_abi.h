#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_FRONTEND_ABI_VERSION 1u
typedef struct NanoGLContext NanoGLContext;
typedef enum NanoGLObjectKind {
 NANOGL_OBJECT_BUFFER=1, NANOGL_OBJECT_TEXTURE=2, NANOGL_OBJECT_SHADER=3,
 NANOGL_OBJECT_PROGRAM=4, NANOGL_OBJECT_VERTEX_ARRAY=5,
 NANOGL_OBJECT_FRAMEBUFFER=6, NANOGL_OBJECT_RENDERBUFFER=7
} NanoGLObjectKind;
/* Context state is render-thread-affine. Host retains EGL and GLES ownership. */
uint32_t nanogl_frontend_abi_version(void);
NanoGLContext* nanogl_context_create(uint32_t texture_units);
void nanogl_context_destroy(NanoGLContext* context);
void nanogl_context_invalidate_state(NanoGLContext* context);
void nanogl_context_on_context_lost(NanoGLContext* context);
int32_t nanogl_state_use_program(NanoGLContext*, uint32_t);
int32_t nanogl_state_bind_array_buffer(NanoGLContext*, uint32_t);
int32_t nanogl_state_bind_element_array_buffer(NanoGLContext*, uint32_t);
int32_t nanogl_state_active_texture(NanoGLContext*, uint32_t);
int32_t nanogl_state_bind_texture(NanoGLContext*, uint32_t unit, uint32_t texture);
int32_t nanogl_state_viewport(NanoGLContext*, int32_t x, int32_t y, int32_t width, int32_t height);
int32_t nanogl_state_scissor(NanoGLContext*, int32_t x, int32_t y, int32_t width, int32_t height);
int32_t nanogl_state_blend_enabled(NanoGLContext*, int32_t);
int32_t nanogl_state_depth_test(NanoGLContext*, int32_t);
int32_t nanogl_state_cull_face(NanoGLContext*, int32_t);
int32_t nanogl_state_blend_factors(NanoGLContext*, uint32_t src_rgb, uint32_t dst_rgb,
                                   uint32_t src_alpha, uint32_t dst_alpha);
/* State setters return 1 changed, 0 unchanged, -1 invalid. They do not issue GLES calls. */
int32_t nanogl_object_register(NanoGLContext*, NanoGLObjectKind, uint32_t backend_name, uint32_t* frontend_name);
int32_t nanogl_object_resolve(NanoGLContext*, NanoGLObjectKind, uint32_t frontend_name, uint32_t* backend_name);
int32_t nanogl_object_delete(NanoGLContext*, NanoGLObjectKind, uint32_t frontend_name);
#ifdef __cplusplus
}
#endif
