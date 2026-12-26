#include "nanogl/frontend_abi.h"
#include "nanogl/gl_state.h"
#include "nanogl/object_registry.h"
#include <new>
struct NanoGLContext{explicit NanoGLContext(uint32_t n):state(n){}nanogl::GLState state;nanogl::ObjectRegistry objects;};
namespace{bool valid(const NanoGLContext*c){return c!=nullptr;}bool kind_ok(NanoGLObjectKind k){return k>=NANOGL_OBJECT_BUFFER&&k<=NANOGL_OBJECT_RENDERBUFFER;}nanogl::ObjectKind kind_of(NanoGLObjectKind k){return static_cast<nanogl::ObjectKind>(static_cast<uint8_t>(k));}int32_t changed(bool v){return v?1:0;}}
extern "C" uint32_t nanogl_frontend_abi_version(){return NANOGL_FRONTEND_ABI_VERSION;}
extern "C" NanoGLContext* nanogl_context_create(uint32_t n){try{return new(std::nothrow)NanoGLContext(n);}catch(...){return nullptr;}}
extern "C" void nanogl_context_destroy(NanoGLContext*c){delete c;}
extern "C" void nanogl_context_invalidate_state(NanoGLContext*c){if(valid(c))c->state.invalidate();}
extern "C" void nanogl_context_on_context_lost(NanoGLContext*c){if(valid(c)){c->state.invalidate();c->objects.clear_context();}}
#define STATE_CALL(fn,expr) extern "C" int32_t fn(NanoGLContext*c,uint32_t v){return valid(c)?changed(expr):-1;}
STATE_CALL(nanogl_state_use_program,c->state.set_program(v))
STATE_CALL(nanogl_state_bind_vertex_array,c->state.set_vertex_array(v))
STATE_CALL(nanogl_state_bind_framebuffer,c->state.set_framebuffer(v))
STATE_CALL(nanogl_state_bind_renderbuffer,c->state.set_renderbuffer(v))
STATE_CALL(nanogl_state_bind_array_buffer,c->state.set_array_buffer(v))
STATE_CALL(nanogl_state_bind_element_array_buffer,c->state.set_element_array_buffer(v))
extern "C" int32_t nanogl_state_active_texture(NanoGLContext*c,uint32_t v){return !valid(c)||v>=c->state.texture_unit_count()?-1:changed(c->state.set_active_texture(v));}
#undef STATE_CALL
extern "C" int32_t nanogl_state_bind_texture(NanoGLContext*c,uint32_t u,uint32_t t){return !valid(c)||u>=c->state.texture_unit_count()?-1:changed(c->state.set_texture_binding(u,t));}
extern "C" int32_t nanogl_state_viewport(NanoGLContext*c,int32_t x,int32_t y,int32_t w,int32_t h){return !valid(c)||w<0||h<0?-1:changed(c->state.set_viewport({x,y,w,h}));}
extern "C" int32_t nanogl_state_scissor(NanoGLContext*c,int32_t x,int32_t y,int32_t w,int32_t h){return !valid(c)||w<0||h<0?-1:changed(c->state.set_scissor({x,y,w,h}));}
extern "C" int32_t nanogl_state_blend_enabled(NanoGLContext*c,int32_t v){return !valid(c)||(v!=0&&v!=1)?-1:changed(c->state.set_blend_enabled(v!=0));}
extern "C" int32_t nanogl_state_depth_test(NanoGLContext*c,int32_t v){return !valid(c)||(v!=0&&v!=1)?-1:changed(c->state.set_depth_test(v!=0));}
extern "C" int32_t nanogl_state_cull_face(NanoGLContext*c,int32_t v){return !valid(c)||(v!=0&&v!=1)?-1:changed(c->state.set_cull_face(v!=0));}
extern "C" int32_t nanogl_state_blend_factors(NanoGLContext*c,uint32_t a,uint32_t b,uint32_t d,uint32_t e){return valid(c)?changed(c->state.set_blend_factors(a,b,d,e)):-1;}
extern "C" int32_t nanogl_object_register(NanoGLContext*c,NanoGLObjectKind k,uint32_t b,uint32_t*out){if(!valid(c)||!out||!kind_ok(k)||!b)return 0;auto h=c->objects.insert(kind_of(k),b);if(!h)return 0;*out=h.virtual_name;return 1;}
extern "C" int32_t nanogl_object_resolve(NanoGLContext*c,NanoGLObjectKind k,uint32_t n,uint32_t*out){if(!valid(c)||!out||!kind_ok(k)||!n)return 0;return c->objects.resolve({kind_of(k),n,c->objects.context_generation()},out)?1:0;}
extern "C" int32_t nanogl_object_delete(NanoGLContext*c,NanoGLObjectKind k,uint32_t n){if(!valid(c)||!kind_ok(k)||!n)return 0;return c->objects.erase({kind_of(k),n,c->objects.context_generation()})?1:0;}