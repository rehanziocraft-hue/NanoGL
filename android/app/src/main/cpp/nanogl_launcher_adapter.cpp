#include "nanogl/launcher_adapter.h"
#include "nanogl/gles_frontend.h"
#include <EGL/egl.h>
#include <new>
#include <thread>

struct NanoGLLauncherSession {
 NanoGLRuntimeInfo runtime{};
 NanoGLGLESDispatch dispatch{};
 NanoGLContext* frontend{nullptr};
 EGLDisplay display{EGL_NO_DISPLAY};
 EGLContext context{EGL_NO_CONTEXT};
 EGLSurface draw_surface{EGL_NO_SURFACE};
 std::thread::id owner{};
 bool context_lost{false};
};
namespace {
bool on_owner(const NanoGLLauncherSession* s) {
 return s && s->owner == std::this_thread::get_id();
}
NanoGLLauncherStatus build_context(NanoGLRuntimeInfo* info, NanoGLGLESDispatch* dispatch,
                   NanoGLContext** frontend) {
 info->struct_size = sizeof(*info);
 if (!nanogl_runtime_attach_current_context(info)) return NANOGL_LAUNCHER_NO_CURRENT_CONTEXT;
 if (info->gl_major < 3) return NANOGL_LAUNCHER_GLES_TOO_OLD;
 dispatch->struct_size = sizeof(*dispatch);
 if (!nanogl_gles_dispatch_load(dispatch)) return NANOGL_LAUNCHER_DISPATCH_UNAVAILABLE;
 *frontend = nanogl_gles_context_create(dispatch);
 return *frontend ? NANOGL_LAUNCHER_OK : NANOGL_LAUNCHER_FRONTEND_UNAVAILABLE;
}
}
extern "C" uint32_t nanogl_launcher_adapter_abi_version(void) {
 return NANOGL_LAUNCHER_ADAPTER_ABI_VERSION;
}
extern "C" NanoGLLauncherStatus nanogl_launcher_session_attach(NanoGLLauncherSession** out) {
 if (!out) return NANOGL_LAUNCHER_INVALID_ARGUMENT;
 *out = nullptr;
 auto* s = new (std::nothrow) NanoGLLauncherSession();
 if (!s) return NANOGL_LAUNCHER_FRONTEND_UNAVAILABLE;
 s->owner = std::this_thread::get_id();
 const auto status = nanogl_launcher_session_rebind_current_context(s);
 if (status != NANOGL_LAUNCHER_OK) { delete s; return status; }
 *out = s;
 return NANOGL_LAUNCHER_OK;
}
extern "C" void nanogl_launcher_session_detach(NanoGLLauncherSession* s) {
 if (!on_owner(s)) return;
 if (s->frontend) nanogl_context_destroy(s->frontend);
 s->frontend = nullptr;
 nanogl_runtime_detach();
 delete s;
}
extern "C" NanoGLLauncherStatus nanogl_launcher_session_validate(const NanoGLLauncherSession* s) {
 if (!s) return NANOGL_LAUNCHER_INVALID_ARGUMENT;
 if (!on_owner(s)) return NANOGL_LAUNCHER_WRONG_THREAD;
 if (s->context_lost || eglGetCurrentDisplay()!=s->display ||
     eglGetCurrentContext()!=s->context ||
     eglGetCurrentSurface(EGL_DRAW)!=s->draw_surface)
  return NANOGL_LAUNCHER_CONTEXT_CHANGED;
 return NANOGL_LAUNCHER_OK;
}
extern "C" NanoGLLauncherStatus nanogl_launcher_session_context_lost(NanoGLLauncherSession* s) {
 if (!s) return NANOGL_LAUNCHER_INVALID_ARGUMENT;
 if (!on_owner(s)) return NANOGL_LAUNCHER_WRONG_THREAD;
 s->context_lost = true;
 if (s->frontend) nanogl_context_on_context_lost(s->frontend);
 return NANOGL_LAUNCHER_OK;
}
extern "C" NanoGLLauncherStatus nanogl_launcher_session_rebind_current_context(NanoGLLauncherSession* s) {
 if (!s) return NANOGL_LAUNCHER_INVALID_ARGUMENT;
 if (!on_owner(s)) return NANOGL_LAUNCHER_WRONG_THREAD;
 const EGLDisplay display = eglGetCurrentDisplay();
 const EGLContext context = eglGetCurrentContext();
 const EGLSurface surface = eglGetCurrentSurface(EGL_DRAW);
 if (display==EGL_NO_DISPLAY || context==EGL_NO_CONTEXT || surface==EGL_NO_SURFACE)
  return NANOGL_LAUNCHER_NO_CURRENT_CONTEXT;
 NanoGLRuntimeInfo info{};
 NanoGLGLESDispatch dispatch{};
 NanoGLContext* frontend = nullptr;
 const NanoGLLauncherStatus build_status = build_context(&info,&dispatch,&frontend);
 if (build_status != NANOGL_LAUNCHER_OK) return build_status;
 NanoGLContext* old = s->frontend;
 s->runtime=info; s->dispatch=dispatch; s->frontend=frontend;
 s->display=display; s->context=context; s->draw_surface=surface;
 s->context_lost=false;
 if (old) nanogl_context_destroy(old);
 return NANOGL_LAUNCHER_OK;
}
extern "C" const NanoGLRuntimeInfo* nanogl_launcher_session_runtime_info(const NanoGLLauncherSession* s) {
 return nanogl_launcher_session_validate(s)==NANOGL_LAUNCHER_OK ? &s->runtime : nullptr;
}
extern "C" const NanoGLGLESDispatch* nanogl_launcher_session_gles_dispatch(const NanoGLLauncherSession* s) {
 return nanogl_launcher_session_validate(s)==NANOGL_LAUNCHER_OK ? &s->dispatch : nullptr;
}
extern "C" NanoGLContext* nanogl_launcher_session_frontend_context(const NanoGLLauncherSession* s) {
 return nanogl_launcher_session_validate(s)==NANOGL_LAUNCHER_OK ? s->frontend : nullptr;
}
extern "C" uint32_t nanogl_launcher_session_capabilities(const NanoGLLauncherSession* s) {
 return nanogl_launcher_session_validate(s)==NANOGL_LAUNCHER_OK ? s->dispatch.capabilities : 0;
}
extern "C" void* nanogl_launcher_session_get_gles_proc_address(const NanoGLLauncherSession* s,const char* name) {
 if (nanogl_launcher_session_validate(s)!=NANOGL_LAUNCHER_OK || !name || !name[0]) return nullptr;
 // GLES symbols are not a desktop OpenGL ABI and must never be given to LWJGL.
 return nanogl_runtime_get_proc_address(name);
}
extern "C" void* nanogl_launcher_session_get_proc_address(const NanoGLLauncherSession* s,const char* name) {
 return nanogl_launcher_session_get_gles_proc_address(s,name);
}
