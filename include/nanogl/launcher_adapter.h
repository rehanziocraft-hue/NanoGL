#pragma once
#include <stdint.h>
#include "nanogl/runtime_abi.h"
#include "nanogl/gles_dispatch.h"
#include "nanogl/frontend_abi.h"
#ifdef __cplusplus
extern "C" {
#endif
#define NANOGL_LAUNCHER_ADAPTER_ABI_VERSION 2u
typedef struct NanoGLLauncherSession NanoGLLauncherSession;
typedef enum NanoGLLauncherStatus {
 NANOGL_LAUNCHER_OK = 0,
 NANOGL_LAUNCHER_INVALID_ARGUMENT = 1,
 NANOGL_LAUNCHER_NO_CURRENT_CONTEXT = 2,
 NANOGL_LAUNCHER_GLES_TOO_OLD = 3,
 NANOGL_LAUNCHER_DISPATCH_UNAVAILABLE = 4,
 NANOGL_LAUNCHER_FRONTEND_UNAVAILABLE = 5,
 NANOGL_LAUNCHER_WRONG_THREAD = 6,
 NANOGL_LAUNCHER_CONTEXT_CHANGED = 7,
 NANOGL_LAUNCHER_REBIND_FAILED = 8
} NanoGLLauncherStatus;
/* Attach to an EGL context already made current by the launcher. NanoGL never
 * creates, switches, unbinds, or destroys the host EGL context. Attach and all
 * session access/render calls must happen on the same thread. */
uint32_t nanogl_launcher_adapter_abi_version(void);
NanoGLLauncherStatus nanogl_launcher_session_attach(NanoGLLauncherSession** out_session);
void nanogl_launcher_session_detach(NanoGLLauncherSession* session);
NanoGLLauncherStatus nanogl_launcher_session_validate(const NanoGLLauncherSession* session);
NanoGLLauncherStatus nanogl_launcher_session_context_lost(NanoGLLauncherSession* session);
NanoGLLauncherStatus nanogl_launcher_session_rebind_current_context(NanoGLLauncherSession* session);
/* GLES resolver only. This is NOT a desktop OpenGL/LWJGL proc resolver. */
void* nanogl_launcher_session_get_gles_proc_address(const NanoGLLauncherSession* session, const char* name);
/* ABI v2 compatibility alias; retains GLES-only semantics. */
void* nanogl_launcher_session_get_proc_address(const NanoGLLauncherSession* session, const char* name);
const NanoGLRuntimeInfo* nanogl_launcher_session_runtime_info(const NanoGLLauncherSession* session);
const NanoGLGLESDispatch* nanogl_launcher_session_gles_dispatch(const NanoGLLauncherSession* session);
NanoGLContext* nanogl_launcher_session_frontend_context(const NanoGLLauncherSession* session);
uint32_t nanogl_launcher_session_capabilities(const NanoGLLauncherSession* session);
#ifdef __cplusplus
}
#endif
