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
#ifdef __cplusplus
}
#endif
