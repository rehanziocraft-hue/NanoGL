#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_FRONTEND_ABI_VERSION 1u
typedef struct NanoGLContext NanoGLContext;
typedef enum NanoGLObjectKind{NANOGL_OBJECT_BUFFER=1,NANOGL_OBJECT_TEXTURE=2,NANOGL_OBJECT_SHADER=3,NANOGL_OBJECT_PROGRAM=4,NANOGL_OBJECT_VERTEX_ARRAY=5,NANOGL_OBJECT_FRAMEBUFFER=6,NANOGL_OBJECT_RENDERBUFFER=7}NanoGLObjectKind;
typedef enum NanoGLFrontendError {
    NANOGL_GL_NO_ERROR = 0x0000u,
    NANOGL_GL_INVALID_ENUM = 0x0500u,
    NANOGL_GL_INVALID_VALUE = 0x0501u,
    NANOGL_GL_INVALID_OPERATION = 0x0502u,
    NANOGL_GL_STACK_OVERFLOW = 0x0503u,
    NANOGL_GL_STACK_UNDERFLOW = 0x0504u,
    NANOGL_GL_OUT_OF_MEMORY = 0x0505u,
    NANOGL_GL_INVALID_FRAMEBUFFER_OPERATION = 0x0506u
} NanoGLFrontendError;
typedef struct NanoGLVertexAttribState { int32_t enabled; int32_t pointer_known; int32_t size; uint32_t type; int32_t normalized; int32_t stride; uint32_t array_buffer; uint64_t offset; uint32_t divisor; } NanoGLVertexAttribState;
uint32_t nanogl_frontend_abi_version(void);
NanoGLContext* nanogl_context_create(uint32_t);void nanogl_context_destroy(NanoGLContext*);
void nanogl_context_invalidate_state(NanoGLContext*);void nanogl_context_on_context_lost(NanoGLContext*);
int32_t nanogl_context_record_error(NanoGLContext*,uint32_t gl_error);
uint32_t nanogl_context_get_error(NanoGLContext*);
void nanogl_context_clear_errors(NanoGLContext*);
int32_t nanogl_context_uniform_location_register(NanoGLContext*,uint32_t program,int32_t native_location);
int32_t nanogl_context_uniform_location_resolve(NanoGLContext*,int32_t token,uint32_t active_program,int32_t* native_location);
void nanogl_context_invalidate_program_uniforms(NanoGLContext*,uint32_t program);
int32_t nanogl_state_use_program(NanoGLContext*,uint32_t);
int32_t nanogl_state_get_program(NanoGLContext*,uint32_t*);
int32_t nanogl_state_bind_vertex_array(NanoGLContext*,uint32_t);
int32_t nanogl_state_bind_framebuffer(NanoGLContext*,uint32_t);
int32_t nanogl_state_bind_renderbuffer(NanoGLContext*,uint32_t);
int32_t nanogl_state_bind_array_buffer(NanoGLContext*,uint32_t);
int32_t nanogl_state_bind_element_array_buffer(NanoGLContext*,uint32_t);
int32_t nanogl_state_vertex_attrib_enabled(NanoGLContext*,uint32_t,int32_t);
int32_t nanogl_state_vertex_attrib_pointer(NanoGLContext*,uint32_t,int32_t,uint32_t,int32_t,int32_t,uint32_t,uint64_t);
int32_t nanogl_state_vertex_attrib_divisor(NanoGLContext*,uint32_t,uint32_t);
int32_t nanogl_state_get_vertex_attrib(NanoGLContext*,uint32_t,NanoGLVertexAttribState*);
int32_t nanogl_state_active_texture(NanoGLContext*,uint32_t);
int32_t nanogl_state_bind_texture(NanoGLContext*,uint32_t,uint32_t);
int32_t nanogl_state_viewport(NanoGLContext*,int32_t,int32_t,int32_t,int32_t);
int32_t nanogl_state_scissor(NanoGLContext*,int32_t,int32_t,int32_t,int32_t);
int32_t nanogl_state_blend_enabled(NanoGLContext*,int32_t);
int32_t nanogl_state_depth_test(NanoGLContext*,int32_t);
int32_t nanogl_state_cull_face(NanoGLContext*,int32_t);
int32_t nanogl_state_blend_factors(NanoGLContext*,uint32_t,uint32_t,uint32_t,uint32_t);
int32_t nanogl_object_register(NanoGLContext*,NanoGLObjectKind,uint32_t,uint32_t*);
int32_t nanogl_object_resolve(NanoGLContext*,NanoGLObjectKind,uint32_t,uint32_t*);
int32_t nanogl_object_delete(NanoGLContext*,NanoGLObjectKind,uint32_t);
#ifdef __cplusplus
}
#endif