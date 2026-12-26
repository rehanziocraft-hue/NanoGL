#pragma once
#include "nanogl/frontend_abi.h"
#include "nanogl/gles_dispatch.h"
#ifdef __cplusplus
extern "C" {
#endif
/* These wrappers update NanoGL's context-local cache and issue the matching
 * native GLES call only when the cached value changes. Call on the EGL
 * context-owning render thread. Route state changes through this adapter or
 * explicitly invalidate the cache after external GL calls. */
NanoGLContext* nanogl_gles_context_create(const NanoGLGLESDispatch* gl);
/* Object lifecycle adapters return frontend virtual names, never backend IDs. */
int32_t nanogl_gles_gen_buffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, uint32_t*);
int32_t nanogl_gles_delete_buffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, const uint32_t*);
int32_t nanogl_gles_gen_textures(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, uint32_t*);
int32_t nanogl_gles_delete_textures(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, const uint32_t*);
int32_t nanogl_gles_create_shader(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_delete_shader(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_create_program(NanoGLContext*, const NanoGLGLESDispatch*);
int32_t nanogl_gles_delete_program(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_gen_vertex_arrays(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, uint32_t*);
int32_t nanogl_gles_gen_framebuffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, uint32_t*);
int32_t nanogl_gles_gen_renderbuffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, uint32_t*);
int32_t nanogl_gles_delete_vertex_arrays(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, const uint32_t*);
int32_t nanogl_gles_delete_framebuffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, const uint32_t*);
int32_t nanogl_gles_delete_renderbuffers(NanoGLContext*, const NanoGLGLESDispatch*, int32_t, const uint32_t*);
int32_t nanogl_gles_use_program(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_bind_vertex_array(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_bind_framebuffer(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_bind_renderbuffer(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t);
int32_t nanogl_gles_bind_buffer(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t target, uint32_t buffer);
int32_t nanogl_gles_active_texture(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit);
int32_t nanogl_gles_bind_texture_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit, uint32_t texture);
int32_t nanogl_gles_viewport(NanoGLContext*, const NanoGLGLESDispatch*, int32_t x, int32_t y, int32_t width, int32_t height);
int32_t nanogl_gles_scissor(NanoGLContext*, const NanoGLGLESDispatch*, int32_t x, int32_t y, int32_t width, int32_t height);
int32_t nanogl_gles_enable_blend(NanoGLContext*, const NanoGLGLESDispatch*, int32_t enabled);
int32_t nanogl_gles_enable_depth_test(NanoGLContext*, const NanoGLGLESDispatch*, int32_t enabled);
int32_t nanogl_gles_enable_cull_face(NanoGLContext*, const NanoGLGLESDispatch*, int32_t enabled);
int32_t nanogl_gles_blend_func(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t src, uint32_t dst);
#ifdef __cplusplus
}
#endif
