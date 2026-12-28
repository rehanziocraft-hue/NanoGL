#pragma once
#include <stdint.h>
#include <GLES2/gl2.h>
#if defined(__cplusplus)
extern "C" {
#endif
#define NANOGL_GLES_DISPATCH_ABI_VERSION 13u
#define NANOGL_GLES_DISPATCH_CAP_SHADER_PIPELINE (1u << 0)
#define NANOGL_GLES_DISPATCH_CAP_BUFFER_OBJECTS (1u << 1)
#define NANOGL_GLES_DISPATCH_CAP_TEXTURES (1u << 2)
#define NANOGL_GLES_DISPATCH_CAP_VERTEX_INPUT (1u << 3)
#define NANOGL_GLES_DISPATCH_CAP_UNIFORMS (1u << 4)
#define NANOGL_GLES_DISPATCH_CAP_INDEXED_DRAW (1u << 5)
#define NANOGL_GLES_DISPATCH_CAP_BLEND_SCISSOR (1u << 6)
#define NANOGL_GLES_DISPATCH_CAP_FRAMEBUFFER (1u << 7)
#define NANOGL_GLES_DISPATCH_CAP_VERTEX_ARRAYS (1u << 8)
#define NANOGL_GLES_DISPATCH_CAP_TEXTURE_SUBIMAGE (1u << 9)
#define NANOGL_GLES_DISPATCH_CAP_MIPMAP (1u << 10)
#define NANOGL_GLES_DISPATCH_CAP_INSTANCED_DRAW (1u << 11)
typedef struct NanoGLGLESDispatch {
 uint32_t struct_size, abi_version, capabilities;
 const GLubyte* (GL_APIENTRYP GetString)(GLenum);
 void (GL_APIENTRYP GetIntegerv)(GLenum, GLint*);
 GLenum (GL_APIENTRYP GetError)(void);
 GLboolean (GL_APIENTRYP IsEnabled)(GLenum);
 void (GL_APIENTRYP Viewport)(GLint, GLint, GLsizei, GLsizei);
 void (GL_APIENTRYP ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
 void (GL_APIENTRYP Clear)(GLbitfield);
 GLuint (GL_APIENTRYP CreateShader)(GLenum);
 void (GL_APIENTRYP ShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
 void (GL_APIENTRYP CompileShader)(GLuint);
 void (GL_APIENTRYP GetShaderiv)(GLuint, GLenum, GLint*);
 void (GL_APIENTRYP GetShaderInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
 void (GL_APIENTRYP DeleteShader)(GLuint);
 GLuint (GL_APIENTRYP CreateProgram)(void);
 void (GL_APIENTRYP AttachShader)(GLuint, GLuint);
 void (GL_APIENTRYP BindAttribLocation)(GLuint, GLuint, const GLchar*);
 void (GL_APIENTRYP LinkProgram)(GLuint);
 void (GL_APIENTRYP GetProgramiv)(GLuint, GLenum, GLint*);
 void (GL_APIENTRYP GetProgramInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*);
 void (GL_APIENTRYP UseProgram)(GLuint);
 void (GL_APIENTRYP DeleteProgram)(GLuint);
 void (GL_APIENTRYP GenBuffers)(GLsizei, GLuint*);
 void (GL_APIENTRYP BindBuffer)(GLenum, GLuint);
 void (GL_APIENTRYP BufferData)(GLenum, GLsizeiptr, const void*, GLenum);
 void (GL_APIENTRYP BufferSubData)(GLenum, GLintptr, GLsizeiptr, const void*);
 void (GL_APIENTRYP GetBufferParameteriv)(GLenum, GLenum, GLint*);
 void (GL_APIENTRYP DeleteBuffers)(GLsizei, const GLuint*);
 void (GL_APIENTRYP GenTextures)(GLsizei, GLuint*);
 void (GL_APIENTRYP ActiveTexture)(GLenum);
 void (GL_APIENTRYP BindTexture)(GLenum, GLuint);
 void (GL_APIENTRYP TexParameteri)(GLenum, GLenum, GLint);
 void (GL_APIENTRYP GetTexParameteriv)(GLenum, GLenum, GLint*);
 void (GL_APIENTRYP TexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
 void (GL_APIENTRYP DeleteTextures)(GLsizei, const GLuint*);
 void (GL_APIENTRYP PixelStorei)(GLenum, GLint);
 GLint (GL_APIENTRYP GetAttribLocation)(GLuint, const GLchar*);
 void (GL_APIENTRYP EnableVertexAttribArray)(GLuint);
 void (GL_APIENTRYP VertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
 void (GL_APIENTRYP GetVertexAttribiv)(GLuint, GLenum, GLint*);
 void (GL_APIENTRYP GetVertexAttribfv)(GLuint, GLenum, GLfloat*);
 void (GL_APIENTRYP GetVertexAttribPointerv)(GLuint, GLenum, void**);
 GLint (GL_APIENTRYP GetUniformLocation)(GLuint, const GLchar*);
 void (GL_APIENTRYP GetUniformfv)(GLuint, GLint, GLfloat*);
 void (GL_APIENTRYP GetUniformiv)(GLuint, GLint, GLint*);
 void (GL_APIENTRYP Uniform1i)(GLint, GLint);
 void (GL_APIENTRYP Uniform1f)(GLint, GLfloat);
 void (GL_APIENTRYP Uniform2f)(GLint, GLfloat, GLfloat);
 void (GL_APIENTRYP Uniform3f)(GLint, GLfloat, GLfloat, GLfloat);
 void (GL_APIENTRYP Uniform4f)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
 void (GL_APIENTRYP Uniform2i)(GLint, GLint, GLint);
 void (GL_APIENTRYP Uniform3i)(GLint, GLint, GLint, GLint);
 void (GL_APIENTRYP Uniform4i)(GLint, GLint, GLint, GLint, GLint);
 void (GL_APIENTRYP UniformMatrix2fv)(GLint, GLsizei, GLboolean, const GLfloat*);
 void (GL_APIENTRYP UniformMatrix3fv)(GLint, GLsizei, GLboolean, const GLfloat*);
 void (GL_APIENTRYP UniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat*);
 void (GL_APIENTRYP DrawArrays)(GLenum, GLint, GLsizei);
 void (GL_APIENTRYP DrawElements)(GLenum, GLsizei, GLenum, const void*);
 void (GL_APIENTRYP Enable)(GLenum);
 void (GL_APIENTRYP Disable)(GLenum);
 void (GL_APIENTRYP BlendFunc)(GLenum, GLenum);
 void (GL_APIENTRYP Scissor)(GLint, GLint, GLsizei, GLsizei);
 void (GL_APIENTRYP BindVertexArray)(GLuint);
 void (GL_APIENTRYP BindFramebuffer)(GLenum, GLuint);
 void (GL_APIENTRYP BindRenderbuffer)(GLenum, GLuint);
 void (GL_APIENTRYP GenVertexArrays)(GLsizei, GLuint*);
 void (GL_APIENTRYP DeleteVertexArrays)(GLsizei, const GLuint*);
 void (GL_APIENTRYP GenFramebuffers)(GLsizei, GLuint*);
 void (GL_APIENTRYP DeleteFramebuffers)(GLsizei, const GLuint*);
 void (GL_APIENTRYP GenRenderbuffers)(GLsizei, GLuint*);
 void (GL_APIENTRYP DeleteRenderbuffers)(GLsizei, const GLuint*);
 void (GL_APIENTRYP DisableVertexAttribArray)(GLuint);
 void (GL_APIENTRYP TexSubImage2D)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
 void (GL_APIENTRYP GenerateMipmap)(GLenum);
 void (GL_APIENTRYP FramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
 void (GL_APIENTRYP FramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
 GLenum (GL_APIENTRYP CheckFramebufferStatus)(GLenum);
 void (GL_APIENTRYP RenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
 void (GL_APIENTRYP GetRenderbufferParameteriv)(GLenum, GLenum, GLint*);
 void (GL_APIENTRYP GetFramebufferAttachmentParameteriv)(GLenum, GLenum, GLenum, GLint*);
 void (GL_APIENTRYP DrawArraysInstanced)(GLenum, GLint, GLsizei, GLsizei);
 void (GL_APIENTRYP DrawElementsInstanced)(GLenum, GLsizei, GLenum, const void*, GLsizei);
 void (GL_APIENTRYP VertexAttribDivisor)(GLuint, GLuint);
} NanoGLGLESDispatch;
/* Call only with the launcher's EGL context current on this thread.
 * On failure, out_dispatch is unchanged. Optional groups have NULL pointers
 * and a cleared capability bit when the driver does not expose every member. */
int32_t nanogl_gles_dispatch_load(NanoGLGLESDispatch* out_dispatch);
#if defined(__cplusplus)
}
#endif
