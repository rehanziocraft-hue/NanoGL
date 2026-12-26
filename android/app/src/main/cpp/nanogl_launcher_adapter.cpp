#include "nanogl/launcher_adapter.h"
#include "nanogl/gles_frontend.h"
#include <new>
#include <thread>

struct NanoGLLauncherSession {
 NanoGLRuntimeInfo runtime{};
 NanoGLGLESDispatch dispatch{};
 NanoGLContext* frontend{nullptr};
 std::thread::id owner{};
};

namespace {
bool on_owner(const NanoGLLauncherSession* session) {
 return session && session->owner == std::this_thread::get_id();
}
}
extern "C" uint32_t nanogl_launcher_adapter_abi_version(void) {
 return NANOGL_LAUNCHER_ADAPTER_ABI_VERSION;
}
extern "C" NanoGLLauncherStatus nanogl_launcher_session_attach(
 NanoGLLauncherSession** out_session) {
 if (!out_session) return NANOGL_LAUNCHER_INVALID_ARGUMENT;
 *out_session = nullptr;
 NanoGLLauncherSession* session = new (std::nothrow) NanoGLLauncherSession();
 if (!session) return NANOGL_LAUNCHER_FRONTEND_UNAVAILABLE;
 session->owner = std::this_thread::get_id();
 session->runtime.struct_size = sizeof(session->runtime);
 if (!nanogl_runtime_attach_current_context(&session->runtime)) {
  delete session;
  return NANOGL_LAUNCHER_NO_CURRENT_CONTEXT;
 }
 if (session->runtime.gl_major < 3) {
  delete session;
  return NANOGL_LAUNCHER_GLES_TOO_OLD;
 }
 session->dispatch.struct_size = sizeof(session->dispatch);
 if (!nanogl_gles_dispatch_load(&session->dispatch)) {
  delete session;
  return NANOGL_LAUNCHER_DISPATCH_UNAVAILABLE;
 }
 session->frontend = nanogl_gles_context_create(&session->dispatch);
 if (!session->frontend) {
  delete session;
  return NANOGL_LAUNCHER_FRONTEND_UNAVAILABLE;
 }
 *out_session = session;
 return NANOGL_LAUNCHER_OK;
}
extern "C" void nanogl_launcher_session_detach(NanoGLLauncherSession* session) {
 if (!on_owner(session)) return;
 nanogl_context_destroy(session->frontend);
 session->frontend = nullptr;
 nanogl_runtime_detach();
 delete session;
}
extern "C" const NanoGLRuntimeInfo* nanogl_launcher_session_runtime_info(
 const NanoGLLauncherSession* session) {
 return on_owner(session) ? &session->runtime : nullptr;
}
extern "C" const NanoGLGLESDispatch* nanogl_launcher_session_gles_dispatch(
 const NanoGLLauncherSession* session) {
 return on_owner(session) ? &session->dispatch : nullptr;
}
extern "C" NanoGLContext* nanogl_launcher_session_frontend_context(
 const NanoGLLauncherSession* session) {
 return on_owner(session) ? session->frontend : nullptr;
}
extern "C" uint32_t nanogl_launcher_session_capabilities(
 const NanoGLLauncherSession* session) {
 return on_owner(session) ? session->dispatch.capabilities : 0;
}
