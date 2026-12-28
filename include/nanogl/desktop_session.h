#pragma once
#include "nanogl/frontend_abi.h"
#include "nanogl/gles_dispatch.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_DESKTOP_SESSION_ABI_VERSION 1u
typedef enum NanoGLDesktopSessionStatus {
 NANOGL_DESKTOP_SESSION_OK=0, NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT=1,
 NANOGL_DESKTOP_SESSION_WRONG_THREAD=2, NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION=3,
 NANOGL_DESKTOP_SESSION_UNSUPPORTED=4
} NanoGLDesktopSessionStatus;
/* Bind an already-current host GLES context to this thread. The host retains EGL ownership. */
NanoGLDesktopSessionStatus nanogl_desktop_session_attach(NanoGLContext*, const NanoGLGLESDispatch*);
void nanogl_desktop_session_detach(void);
uint32_t nanogl_desktop_session_abi_version(void);
int32_t nanogl_desktop_gl_viewport(int32_t x,int32_t y,int32_t width,int32_t height);
int32_t nanogl_desktop_gl_clear_color(float red,float green,float blue,float alpha);
int32_t nanogl_desktop_gl_clear(uint32_t mask);
int32_t nanogl_desktop_gl_enable(uint32_t capability);
int32_t nanogl_desktop_gl_disable(uint32_t capability);
uint32_t nanogl_desktop_gl_get_error(void);
const uint8_t* nanogl_desktop_gl_get_string(uint32_t name);
int32_t nanogl_desktop_gl_get_integer(uint32_t pname, int32_t* values, uint32_t value_count);
int32_t nanogl_desktop_gl_is_enabled(uint32_t capability, uint32_t* enabled);

/* Context-scoped desktop entrypoints backed by NanoGL's virtual object registry.
 * Object names returned here are NanoGL virtual names, never raw GLES names. */
int32_t nanogl_desktop_gl_gen_buffers(int32_t count, uint32_t* names);
int32_t nanogl_desktop_gl_delete_buffers(int32_t count, const uint32_t* names);
int32_t nanogl_desktop_gl_bind_buffer(uint32_t target, uint32_t name);
int32_t nanogl_desktop_gl_buffer_data(uint32_t target, uint32_t name, int64_t size, const void* data, uint32_t usage);
int32_t nanogl_desktop_gl_buffer_sub_data(uint32_t target, uint32_t name, int64_t offset, int64_t size, const void* data);
int32_t nanogl_desktop_gl_get_buffer_parameteriv(uint32_t target, uint32_t name, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_gen_textures(int32_t count, uint32_t* names);
int32_t nanogl_desktop_gl_delete_textures(int32_t count, const uint32_t* names);
int32_t nanogl_desktop_gl_active_texture(uint32_t unit);
int32_t nanogl_desktop_gl_bind_texture_2d(uint32_t unit, uint32_t name);
int32_t nanogl_desktop_gl_texture_parameter_2d(uint32_t unit, uint32_t name, uint32_t pname, int32_t value);
int32_t nanogl_desktop_gl_get_texture_parameter_2d(uint32_t unit, uint32_t name, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_texture_image_2d(uint32_t unit, uint32_t name, int32_t level, int32_t internal_format, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void* pixels);
int32_t nanogl_desktop_gl_texture_sub_image_2d(uint32_t unit, uint32_t name, int32_t level, int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void* pixels);
int32_t nanogl_desktop_gl_generate_mipmap_2d(uint32_t unit, uint32_t name);
int32_t nanogl_desktop_gl_create_shader(uint32_t shader_type);
int32_t nanogl_desktop_gl_delete_shader(uint32_t shader);
int32_t nanogl_desktop_gl_shader_source(uint32_t shader, uint32_t shader_type, const char* source, uint64_t source_size);
int32_t nanogl_desktop_gl_compile_shader(uint32_t shader, char* info_log, uint64_t* info_log_size);
int32_t nanogl_desktop_gl_create_program(void);
int32_t nanogl_desktop_gl_delete_program(uint32_t program);
int32_t nanogl_desktop_gl_attach_shader(uint32_t program, uint32_t shader);
int32_t nanogl_desktop_gl_bind_attrib_location(uint32_t program, uint32_t index, const char* name);
int32_t nanogl_desktop_gl_link_program(uint32_t program, char* info_log, uint64_t* info_log_size);
int32_t nanogl_desktop_gl_use_program(uint32_t program);
int32_t nanogl_desktop_gl_get_uniform_location(uint32_t program, const char* name);
/* Returns a GL attribute location, or -2 when the session/dispatch is invalid. */
int32_t nanogl_desktop_gl_get_attrib_location(uint32_t program, const char* name);
int32_t nanogl_desktop_gl_get_shader_iv(uint32_t shader, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_get_program_iv(uint32_t program, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_get_shader_info_log(uint32_t shader, int32_t capacity, int32_t* length, char* output);
int32_t nanogl_desktop_gl_get_program_info_log(uint32_t program, int32_t capacity, int32_t* length, char* output);
int32_t nanogl_desktop_gl_uniform1i(int32_t location, int32_t value);
int32_t nanogl_desktop_gl_uniform1f(int32_t location, float value);
int32_t nanogl_desktop_gl_uniform2f(int32_t location, float x, float y);
int32_t nanogl_desktop_gl_uniform3f(int32_t location, float x, float y, float z);
int32_t nanogl_desktop_gl_uniform4f(int32_t location, float x, float y, float z, float w);
int32_t nanogl_desktop_gl_uniform2i(int32_t location, int32_t x, int32_t y);
int32_t nanogl_desktop_gl_uniform3i(int32_t location, int32_t x, int32_t y, int32_t z);
int32_t nanogl_desktop_gl_uniform4i(int32_t location, int32_t x, int32_t y, int32_t z, int32_t w);
int32_t nanogl_desktop_gl_uniform_matrix2fv(int32_t location, int32_t count, int32_t transpose, const float* values);
int32_t nanogl_desktop_gl_uniform_matrix3fv(int32_t location, int32_t count, int32_t transpose, const float* values);
int32_t nanogl_desktop_gl_uniform_matrix4fv(int32_t location, int32_t count, int32_t transpose, const float* values);
int32_t nanogl_desktop_gl_enable_vertex_attrib_array(uint32_t index);
int32_t nanogl_desktop_gl_disable_vertex_attrib_array(uint32_t index);
int32_t nanogl_desktop_gl_vertex_attrib_pointer(uint32_t index, int32_t size, uint32_t type, int32_t normalized, int32_t stride, uint32_t array_buffer, uint64_t offset);
int32_t nanogl_desktop_gl_vertex_attrib_divisor(uint32_t index, uint32_t divisor);
int32_t nanogl_desktop_gl_draw_arrays(uint32_t mode, int32_t first, int32_t count);
int32_t nanogl_desktop_gl_draw_elements(uint32_t mode, int32_t count, uint32_t type, uint32_t element_buffer, uint64_t offset);
int32_t nanogl_desktop_gl_blend_func(uint32_t src, uint32_t dst);
int32_t nanogl_desktop_gl_scissor(int32_t x, int32_t y, int32_t width, int32_t height);

int32_t nanogl_desktop_gl_gen_vertex_arrays(int32_t count, uint32_t* names);
int32_t nanogl_desktop_gl_delete_vertex_arrays(int32_t count, const uint32_t* names);
int32_t nanogl_desktop_gl_bind_vertex_array(uint32_t name);
int32_t nanogl_desktop_gl_gen_framebuffers(int32_t count, uint32_t* names);
int32_t nanogl_desktop_gl_delete_framebuffers(int32_t count, const uint32_t* names);
int32_t nanogl_desktop_gl_bind_framebuffer(uint32_t name);
int32_t nanogl_desktop_gl_framebuffer_texture_2d(uint32_t framebuffer, uint32_t attachment, uint32_t textarget, uint32_t texture, int32_t level);
int32_t nanogl_desktop_gl_check_framebuffer_status(uint32_t framebuffer, uint32_t* status);
int32_t nanogl_desktop_gl_gen_renderbuffers(int32_t count, uint32_t* names);
int32_t nanogl_desktop_gl_delete_renderbuffers(int32_t count, const uint32_t* names);
int32_t nanogl_desktop_gl_bind_renderbuffer(uint32_t name);
int32_t nanogl_desktop_gl_renderbuffer_storage(uint32_t renderbuffer, uint32_t internal_format, int32_t width, int32_t height);
int32_t nanogl_desktop_gl_framebuffer_renderbuffer(uint32_t framebuffer, uint32_t attachment, uint32_t renderbuffer);
int32_t nanogl_desktop_gl_get_framebuffer_attachment_parameteriv(uint32_t framebuffer, uint32_t attachment, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_get_renderbuffer_parameteriv(uint32_t renderbuffer, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_draw_arrays_instanced(uint32_t mode, int32_t first, int32_t count, int32_t instances);
int32_t nanogl_desktop_gl_draw_elements_instanced(uint32_t mode, int32_t count, uint32_t type, uint32_t element_buffer, uint64_t offset, int32_t instances);

int32_t nanogl_desktop_gl_get_vertex_attribiv(uint32_t index, uint32_t pname, int32_t* value);
int32_t nanogl_desktop_gl_get_vertex_attribfv(uint32_t index, uint32_t pname, float* values);
int32_t nanogl_desktop_gl_get_vertex_attrib_pointerv(uint32_t index, uint32_t pname, void** pointer);

int32_t nanogl_desktop_gl_get_uniformfv(uint32_t program, int32_t location, float* values);
int32_t nanogl_desktop_gl_get_uniformiv(uint32_t program, int32_t location, int32_t* values);
#ifdef __cplusplus
}
#endif
