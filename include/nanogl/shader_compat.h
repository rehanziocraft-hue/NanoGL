#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_SHADER_COMPAT_ABI_VERSION 1u
typedef enum NanoGLShaderStage { NANOGL_SHADER_VERTEX = 1, NANOGL_SHADER_FRAGMENT = 2 } NanoGLShaderStage;
/* Conservative GLSL ES 3.00 preamble adapter only; not a full GLSL translator. */
int32_t nanogl_shader_prepare_es300(NanoGLShaderStage stage, const char* source, size_t source_size, char* output, size_t* inout_output_size);
#ifdef __cplusplus
}
#endif
