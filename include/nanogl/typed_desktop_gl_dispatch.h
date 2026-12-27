#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_TYPED_DESKTOP_GL_ABI_VERSION 1u
typedef uint32_t NanoGLenum; typedef uint32_t NanoGLuint; typedef int32_t NanoGLint;
typedef int32_t NanoGLsizei; typedef uint8_t NanoGLboolean; typedef uint32_t NanoGLbitfield;
typedef float NanoGLfloat; typedef intptr_t NanoGLsizeiptr; typedef char NanoGLchar;
typedef const unsigned char* (*NanoGLPFN_GetString)(NanoGLenum);
typedef void (*NanoGLPFN_GetIntegerv)(NanoGLenum, NanoGLint*);
typedef NanoGLenum (*NanoGLPFN_GetError)(void);
typedef void (*NanoGLPFN_Viewport)(NanoGLint,NanoGLint,NanoGLsizei,NanoGLsizei);
typedef void (*NanoGLPFN_ClearColor)(NanoGLfloat,NanoGLfloat,NanoGLfloat,NanoGLfloat);
typedef void (*NanoGLPFN_Clear)(NanoGLbitfield);
typedef void (*NanoGLPFN_Enable)(NanoGLenum); typedef void (*NanoGLPFN_Disable)(NanoGLenum);
typedef void (*NanoGLPFN_DrawArrays)(NanoGLenum,NanoGLint,NanoGLsizei);
typedef void (*NanoGLPFN_DrawElements)(NanoGLenum,NanoGLsizei,NanoGLenum,const void*);
typedef void (*NanoGLPFN_GenBuffers)(NanoGLsizei,NanoGLuint*);
typedef void (*NanoGLPFN_DeleteBuffers)(NanoGLsizei,const NanoGLuint*);
typedef void (*NanoGLPFN_BindBuffer)(NanoGLenum,NanoGLuint);
typedef void (*NanoGLPFN_BufferData)(NanoGLenum,NanoGLsizeiptr,const void*,NanoGLenum);
typedef NanoGLuint (*NanoGLPFN_CreateShader)(NanoGLenum);
typedef void (*NanoGLPFN_ShaderSource)(NanoGLuint,NanoGLsizei,const NanoGLchar* const*,const NanoGLint*);
typedef void (*NanoGLPFN_CompileShader)(NanoGLuint);
typedef void (*NanoGLPFN_GetShaderiv)(NanoGLuint,NanoGLenum,NanoGLint*);
typedef void (*NanoGLPFN_GetShaderInfoLog)(NanoGLuint,NanoGLsizei,NanoGLsizei*,NanoGLchar*);
typedef void (*NanoGLPFN_DeleteShader)(NanoGLuint);
typedef NanoGLuint (*NanoGLPFN_CreateProgram)(void);
typedef void (*NanoGLPFN_AttachShader)(NanoGLuint,NanoGLuint);
typedef void (*NanoGLPFN_LinkProgram)(NanoGLuint); typedef void (*NanoGLPFN_UseProgram)(NanoGLuint);
typedef void (*NanoGLPFN_GetProgramiv)(NanoGLuint,NanoGLenum,NanoGLint*);
typedef void (*NanoGLPFN_GetProgramInfoLog)(NanoGLuint,NanoGLsizei,NanoGLsizei*,NanoGLchar*);
typedef void (*NanoGLPFN_DeleteProgram)(NanoGLuint);
typedef NanoGLint (*NanoGLPFN_GetUniformLocation)(NanoGLuint,const NanoGLchar*);
typedef void (*NanoGLPFN_Uniform1i)(NanoGLint,NanoGLint);
typedef void (*NanoGLPFN_Uniform1f)(NanoGLint,NanoGLfloat);
typedef void (*NanoGLPFN_UniformMatrix4fv)(NanoGLint,NanoGLsizei,NanoGLboolean,const NanoGLfloat*);
typedef struct NanoGLTypedDesktopGLDispatch {
 uint32_t struct_size; uint32_t abi_version;
 NanoGLPFN_GetString GetString; NanoGLPFN_GetIntegerv GetIntegerv; NanoGLPFN_GetError GetError;
 NanoGLPFN_Viewport Viewport; NanoGLPFN_ClearColor ClearColor; NanoGLPFN_Clear Clear;
 NanoGLPFN_Enable Enable; NanoGLPFN_Disable Disable; NanoGLPFN_DrawArrays DrawArrays;
 NanoGLPFN_DrawElements DrawElements; NanoGLPFN_GenBuffers GenBuffers;
 NanoGLPFN_DeleteBuffers DeleteBuffers; NanoGLPFN_BindBuffer BindBuffer; NanoGLPFN_BufferData BufferData;
 NanoGLPFN_CreateShader CreateShader; NanoGLPFN_ShaderSource ShaderSource;
 NanoGLPFN_CompileShader CompileShader; NanoGLPFN_GetShaderiv GetShaderiv;
 NanoGLPFN_GetShaderInfoLog GetShaderInfoLog; NanoGLPFN_DeleteShader DeleteShader;
 NanoGLPFN_CreateProgram CreateProgram; NanoGLPFN_AttachShader AttachShader;
 NanoGLPFN_LinkProgram LinkProgram; NanoGLPFN_UseProgram UseProgram;
 NanoGLPFN_GetProgramiv GetProgramiv; NanoGLPFN_GetProgramInfoLog GetProgramInfoLog;
 NanoGLPFN_DeleteProgram DeleteProgram; NanoGLPFN_GetUniformLocation GetUniformLocation;
 NanoGLPFN_Uniform1i Uniform1i; NanoGLPFN_Uniform1f Uniform1f;
 NanoGLPFN_UniformMatrix4fv UniformMatrix4fv;
} NanoGLTypedDesktopGLDispatch;
typedef enum NanoGLTypedDesktopGLStatus {
 NANOGL_TYPED_DESKTOP_GL_OK=0, NANOGL_TYPED_DESKTOP_GL_INVALID_ARGUMENT=1,
 NANOGL_TYPED_DESKTOP_GL_ABI_MISMATCH=2, NANOGL_TYPED_DESKTOP_GL_MISSING_FUNCTION=3
} NanoGLTypedDesktopGLStatus;
NanoGLTypedDesktopGLStatus nanogl_typed_desktop_gl_dispatch_init(
 const NanoGLTypedDesktopGLDispatch* source, NanoGLTypedDesktopGLDispatch* destination,
 uint32_t* missing_index);
uint32_t nanogl_typed_desktop_gl_dispatch_abi_version(void);
#ifdef __cplusplus
}
#endif
