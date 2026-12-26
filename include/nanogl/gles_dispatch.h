#pragma once
#include <stdint.h>
#include <GLES2/gl2.h>
#if defined(__cplusplus)
extern "C" {
#endif
#define NANOGL_GLES_DISPATCH_ABI_VERSION 1u
#define NANOGL_GLES_DISPATCH_CAP_SHADER_PIPELINE (1u << 0)
#define NANOGL_GLES_DISPATCH_CAP_BUFFER_OBJECTS (1u << 1)
#define NANOGL_GLES_DISPATCH_CAP_TEXTURES (1u << 2)
#define NANOGL_GLES_DISPATCH_CAP_DRAW (1u << 3)
typedef struct NanoGLGLESDispatch {
 uint32_t struct_size; uint32_t abi_version; uint32_t capabilities;
 const GLubyte* (GL_APIENTRYP GetString)(GLenum);
 void (GL_APIENTRYP GetIntegerv)(GLenum, GLint*);
 GLenum (GL_APIENTRYP GetError)(void);
 void (GL_APIENTRYP Viewport)(GLint, GLint, GLsizei, GLsizei);
 void (GL_APIENTRYP ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
 void (GL_APIENTRYP Clear)(GLbitfield);
 GLuint (GL_APIENTRYP CreateShader)(GLenum);
 void (GL_APIENTRYP ShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
 void (GL_APIENTRYP CompileShader)(GLuint);
 void (GL_APIENTRYP GetShaderiv)(GLuint, GLenum, GLint*);
 GLuint (GL_APIENTRYP CreateProgram)(void);
 void (GL_APIENTRYP AttachShader)(GLuint, GLuint);
 void (GL_APIENTRYP LinkProgram)(GLuint);
 void (GL_APIENTRYP UseProgram)(GLuint);
 void (GL_APIENTRYP DeleteShader)(GLuint);
 void (GL_APIENTRYP DeleteProgram)(GLuint);
 void (GL_APIENTRYP GenBuffers)(GLsizei, GLuint*);
 void (GL_APIENTRYP BindBuffer)(GLenum, GLuint);
 void (GL_APIENTRYP BufferData)(GLenum, GLsizeiptr, const void*, GLenum);
 void (GL_APIENTRYP ActiveTexture)(GLenum);
 void (GL_APIENTRYP BindTexture)(GLenum, GLuint);
 void (GL_APIENTRYP TexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
 void (GL_APIENTRYP DrawArrays)(GLenum, GLint, GLsizei);
} NanoGLGLESDispatch;
int32_t nanogl_gles_dispatch_load(NanoGLGLESDispatch* out_dispatch);
#if defined(__cplusplus)
}
#endif
