#pragma once
#include <GLES2/gl2.h>
#include "nanogl/desktop_session.h"
#include "nanogl/desktop_gl_abi.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Standard OpenGL symbol resolver. Only functions implemented with compatible
 * signatures and semantics are returned; unsupported names return NULL. */
NanoGLGLProc nanogl_gl_get_proc_address(const char* name);
uint32_t nanogl_gl_entrypoints_abi_version(void);
#ifdef __cplusplus
}
#endif
