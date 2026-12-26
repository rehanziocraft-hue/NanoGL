#pragma once
#include "nanogl/gles_dispatch.h"
#include "nanogl/shader_compat.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Android/GLES runtime helper. Requires the host EGL context current on this
 * thread. Caller owns a successfully returned shader object. */
int32_t nanogl_shader_compile_es300(const NanoGLGLESDispatch* gl,
 NanoGLShaderStage stage, const char* source, size_t source_size,
 uint32_t* out_shader, char* info_log, size_t* inout_info_log_size);
#ifdef __cplusplus
}
#endif
