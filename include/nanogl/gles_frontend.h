#pragma once
#include "nanogl/frontend_abi.h"
#include "nanogl/gles_dispatch.h"
#include "nanogl/shader_compat.h"
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
NanoGLContext* nanogl_gles_context_create(const NanoGLGLESDispatch* gl);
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
int32_t nanogl_gles_buffer_data(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t target, uint32_t buffer, int64_t size, const void* data, uint32_t usage);
int32_t nanogl_gles_buffer_sub_data(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t target, uint32_t buffer, int64_t offset, int64_t size, const void* data);
int32_t nanogl_gles_texture_parameter_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit, uint32_t texture, uint32_t pname, int32_t value);
int32_t nanogl_gles_texture_image_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit, uint32_t texture, int32_t level, int32_t internal_format, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void* pixels);
int32_t nanogl_gles_texture_sub_image_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit, uint32_t texture, int32_t level, int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void* pixels);
int32_t nanogl_gles_generate_mipmap_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t unit, uint32_t texture);
int32_t nanogl_gles_vertex_attrib_array(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t index, int32_t enabled);
int32_t nanogl_gles_vertex_attrib_pointer(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t index, int32_t size, uint32_t type, int32_t normalized, int32_t stride, uint32_t array_buffer, uint64_t offset);
int32_t nanogl_gles_draw_arrays(const NanoGLGLESDispatch*, uint32_t mode, int32_t first, int32_t count);
int32_t nanogl_gles_draw_arrays_instanced(const NanoGLGLESDispatch*, uint32_t mode, int32_t first, int32_t count, int32_t instances);
int32_t nanogl_gles_draw_elements_instanced(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t mode, int32_t count, uint32_t type, uint32_t element_buffer, uint64_t offset, int32_t instances);
int32_t nanogl_gles_vertex_attrib_divisor(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t index, uint32_t divisor);
int32_t nanogl_gles_draw_elements(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t mode, int32_t count, uint32_t type, uint32_t element_buffer, uint64_t offset);
int32_t nanogl_gles_framebuffer_texture_2d(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t framebuffer, uint32_t attachment, uint32_t textarget, uint32_t texture, int32_t level);
int32_t nanogl_gles_framebuffer_renderbuffer(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t framebuffer, uint32_t attachment, uint32_t renderbuffer);
uint32_t nanogl_gles_check_framebuffer_status(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t framebuffer);
int32_t nanogl_gles_renderbuffer_storage(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t renderbuffer, uint32_t internal_format, int32_t width, int32_t height);
int32_t nanogl_gles_shader_source(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t shader, NanoGLShaderStage stage, const char* source, size_t source_size);
int32_t nanogl_gles_compile_shader(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t shader, char* info_log, size_t* inout_info_log_size);
int32_t nanogl_gles_attach_shader(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t program, uint32_t shader);
int32_t nanogl_gles_bind_attrib_location(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t program, uint32_t index, const char* name);
int32_t nanogl_gles_link_program(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t program, char* info_log, size_t* inout_info_log_size);
int32_t nanogl_gles_get_uniform_location(NanoGLContext*, const NanoGLGLESDispatch*, uint32_t program, const char* name);
int32_t nanogl_gles_uniform1i(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t value);
int32_t nanogl_gles_uniform1f(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, float value);
int32_t nanogl_gles_uniform2f(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, float x, float y);
int32_t nanogl_gles_uniform3f(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, float x, float y, float z);
int32_t nanogl_gles_uniform4f(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, float x, float y, float z, float w);
int32_t nanogl_gles_uniform2i(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t x, int32_t y);
int32_t nanogl_gles_uniform3i(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t x, int32_t y, int32_t z);
int32_t nanogl_gles_uniform4i(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t x, int32_t y, int32_t z, int32_t w);
int32_t nanogl_gles_uniform_matrix2fv(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t count, int32_t transpose, const float* value);
int32_t nanogl_gles_uniform_matrix3fv(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t count, int32_t transpose, const float* value);
int32_t nanogl_gles_uniform_matrix4fv(NanoGLContext*, const NanoGLGLESDispatch*, int32_t location, int32_t count, int32_t transpose, const float* value);
#ifdef __cplusplus
}
#endif
