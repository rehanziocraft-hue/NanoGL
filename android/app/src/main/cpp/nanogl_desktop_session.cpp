#include "nanogl/desktop_session.h"
#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>
#include <thread>
namespace {
struct Session { NanoGLContext* context; const NanoGLGLESDispatch* gl; std::thread::id owner; };
thread_local Session current{nullptr,nullptr,{}};
bool valid_dispatch(const NanoGLGLESDispatch* g) {
 return g && g->struct_size>=sizeof(NanoGLGLESDispatch) && g->abi_version==NANOGL_GLES_DISPATCH_ABI_VERSION;
}
bool ready(){return current.context && current.gl && current.owner==std::this_thread::get_id();}
int32_t toggle(uint32_t cap,bool enabled){
 if(!ready()) return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(cap==GL_BLEND) return nanogl_gles_enable_blend(current.context,current.gl,enabled?1:0);
 if(cap==GL_DEPTH_TEST) return nanogl_gles_enable_depth_test(current.context,current.gl,enabled?1:0);
 if(cap==GL_CULL_FACE) return nanogl_gles_enable_cull_face(current.context,current.gl,enabled?1:0);
 return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
}
}
extern "C" uint32_t nanogl_desktop_session_abi_version(){return NANOGL_DESKTOP_SESSION_ABI_VERSION;}
extern "C" NanoGLDesktopSessionStatus nanogl_desktop_session_attach(NanoGLContext* c,const NanoGLGLESDispatch* g){
 if(!c||!valid_dispatch(g)||!g->GetString||!g->GetError||!g->ClearColor||!g->Clear||!g->Viewport)
  return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current={c,g,std::this_thread::get_id()}; return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" void nanogl_desktop_session_detach(){current={nullptr,nullptr,{}};}
extern "C" int32_t nanogl_desktop_gl_viewport(int32_t x,int32_t y,int32_t w,int32_t h){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(w<0||h<0)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 return nanogl_gles_viewport(current.context,current.gl,x,y,w,h);
}
extern "C" int32_t nanogl_desktop_gl_clear_color(float r,float g,float b,float a){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 current.gl->ClearColor(r,g,b,a);return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_clear(uint32_t mask){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 const uint32_t allowed=GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT;
 if(mask&~allowed)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->Clear(mask);return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_enable(uint32_t cap){return toggle(cap,true);}
extern "C" int32_t nanogl_desktop_gl_disable(uint32_t cap){return toggle(cap,false);}
extern "C" uint32_t nanogl_desktop_gl_get_error(){
 if(!ready())return NANOGL_GL_INVALID_OPERATION;
 const uint32_t frontend=nanogl_context_get_error(current.context);
 if(frontend!=NANOGL_GL_NO_ERROR)return frontend;
 return current.gl->GetError();
}
