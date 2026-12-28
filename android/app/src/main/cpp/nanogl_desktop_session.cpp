#include "nanogl/desktop_session.h"
#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>
#include <thread>

// GLES headers on some Android NDK releases omit these ES 3.0 query enums.
#ifndef GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE 0x8212
#endif
#ifndef GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE 0x8213
#endif
#ifndef GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE 0x8214
#endif
#ifndef GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE 0x8215
#endif
#ifndef GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE 0x8216
#endif
#ifndef GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE
#define GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE 0x8217
#endif
namespace {
struct Session { NanoGLContext* context; const NanoGLGLESDispatch* gl; std::thread::id owner; };
thread_local Session current{nullptr,nullptr,{}};
bool valid_dispatch(const NanoGLGLESDispatch* g) {
 return g && g->struct_size>=sizeof(NanoGLGLESDispatch) && g->abi_version==NANOGL_GLES_DISPATCH_ABI_VERSION;
}
bool ready(){return current.context && current.gl && current.owner==std::this_thread::get_id();}
bool resolve_session_object(NanoGLObjectKind kind, uint32_t name, GLuint* native);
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
extern "C" const uint8_t* nanogl_desktop_gl_get_string(uint32_t name){
 if(!ready()||!current.gl->GetString)return nullptr;
 if(name!=GL_VENDOR&&name!=GL_RENDERER)return nullptr;
 return current.gl->GetString(name);
}
extern "C" int32_t nanogl_desktop_gl_get_integer(uint32_t pname,int32_t* values,uint32_t count){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!values||!current.gl->GetIntegerv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 uint32_t required=1;
 if(pname==GL_MAX_VIEWPORT_DIMS)required=2;
 else if(pname==GL_VIEWPORT||pname==GL_SCISSOR_BOX)required=4;
 else if(pname!=GL_MAX_TEXTURE_SIZE&&pname!=GL_MAX_CUBE_MAP_TEXTURE_SIZE&&
         pname!=GL_MAX_TEXTURE_IMAGE_UNITS&&pname!=GL_MAX_VERTEX_ATTRIBS&&
         pname!=GL_MAX_RENDERBUFFER_SIZE&&pname!=GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS&&
         pname!=GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 if(count<required)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result[4]={0,0,0,0};current.gl->GetIntegerv(pname,result);
 for(uint32_t i=0;i<required;++i)values[i]=result[i];
 return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_is_enabled(uint32_t capability,uint32_t* enabled){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!enabled||!current.gl->IsEnabled)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(capability!=GL_BLEND&&capability!=GL_DEPTH_TEST&&capability!=GL_CULL_FACE)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 *enabled=current.gl->IsEnabled(capability)?1u:0u;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" uint32_t nanogl_desktop_gl_get_error(){
 if(!ready())return NANOGL_GL_INVALID_OPERATION;
 const uint32_t frontend=nanogl_context_get_error(current.context);
 if(frontend!=NANOGL_GL_NO_ERROR)return frontend;
 return current.gl->GetError();
}

/* Shader/program and resource entrypoints. Every operation is scoped to the
 * EGL context attached to this thread and uses frontend virtual object names. */
extern "C" int32_t nanogl_desktop_gl_gen_buffers(int32_t n,uint32_t* p){return ready()?nanogl_gles_gen_buffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_buffers(int32_t n,const uint32_t* p){return ready()?nanogl_gles_delete_buffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_buffer(uint32_t t,uint32_t n){return ready()?nanogl_gles_bind_buffer(current.context,current.gl,t,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_buffer_data(uint32_t t,uint32_t n,int64_t z,const void* d,uint32_t u){return ready()?nanogl_gles_buffer_data(current.context,current.gl,t,n,z,d,u):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_buffer_sub_data(uint32_t t,uint32_t n,int64_t o,int64_t z,const void* d){return ready()?nanogl_gles_buffer_sub_data(current.context,current.gl,t,n,o,z,d):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_get_buffer_parameteriv(uint32_t target,uint32_t name,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!value||!current.gl->GetBufferParameteriv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(target!=GL_ARRAY_BUFFER&&target!=GL_ELEMENT_ARRAY_BUFFER)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 if(pname!=GL_BUFFER_SIZE&&pname!=GL_BUFFER_USAGE)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 GLuint native=0;
 if(!resolve_session_object(NANOGL_OBJECT_BUFFER,name,&native)||!current.gl->GetIntegerv)
  return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint bound=0;
 const GLenum binding_pname=target==GL_ARRAY_BUFFER?GL_ARRAY_BUFFER_BINDING:GL_ELEMENT_ARRAY_BUFFER_BINDING;
 current.gl->GetIntegerv(binding_pname,&bound);
 if(static_cast<GLuint>(bound)!=native)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result=0;current.gl->GetBufferParameteriv(target,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_gen_textures(int32_t n,uint32_t* p){return ready()?nanogl_gles_gen_textures(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_textures(int32_t n,const uint32_t* p){return ready()?nanogl_gles_delete_textures(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_active_texture(uint32_t u){return ready()?nanogl_gles_active_texture(current.context,current.gl,u):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_texture_2d(uint32_t u,uint32_t n){return ready()?nanogl_gles_bind_texture_2d(current.context,current.gl,u,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_texture_parameter_2d(uint32_t u,uint32_t n,uint32_t p,int32_t v){return ready()?nanogl_gles_texture_parameter_2d(current.context,current.gl,u,n,p,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_get_texture_parameter_2d(uint32_t u,uint32_t n,uint32_t p,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!value||!current.gl->GetTexParameteriv||!current.gl->GetIntegerv||!current.gl->ActiveTexture)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(p!=GL_TEXTURE_MIN_FILTER&&p!=GL_TEXTURE_MAG_FILTER&&p!=GL_TEXTURE_WRAP_S&&p!=GL_TEXTURE_WRAP_T)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 GLuint native=0;
 if(!resolve_session_object(NANOGL_OBJECT_TEXTURE,n,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint max_units=0,previous_active=0;
 current.gl->GetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS,&max_units);
 if(max_units<=0||u>=static_cast<uint32_t>(max_units))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->GetIntegerv(0x84E0,&previous_active); // GL_ACTIVE_TEXTURE
 current.gl->ActiveTexture(0x84C0+u); // GL_TEXTURE0 + unit
 GLint bound=0;current.gl->GetIntegerv(0x8069,&bound); // GL_TEXTURE_BINDING_2D
 if(static_cast<GLuint>(bound)!=native){current.gl->ActiveTexture(static_cast<GLenum>(previous_active));return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;}
 GLint result=0;current.gl->GetTexParameteriv(GL_TEXTURE_2D,p,&result);
 current.gl->ActiveTexture(static_cast<GLenum>(previous_active));
 *value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_texture_image_2d(uint32_t u,uint32_t n,int32_t l,int32_t i,int32_t w,int32_t h,int32_t b,uint32_t f,uint32_t t,const void* p){return ready()?nanogl_gles_texture_image_2d(current.context,current.gl,u,n,l,i,w,h,b,f,t,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_texture_sub_image_2d(uint32_t u,uint32_t n,int32_t l,int32_t x,int32_t y,int32_t w,int32_t h,uint32_t f,uint32_t t,const void* p){return ready()?nanogl_gles_texture_sub_image_2d(current.context,current.gl,u,n,l,x,y,w,h,f,t,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_generate_mipmap_2d(uint32_t u,uint32_t n){return ready()?nanogl_gles_generate_mipmap_2d(current.context,current.gl,u,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_create_shader(uint32_t t){if(!ready())return -NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;if(t==GL_VERTEX_SHADER)return nanogl_gles_create_shader(current.context,current.gl,GL_VERTEX_SHADER);if(t==GL_FRAGMENT_SHADER)return nanogl_gles_create_shader(current.context,current.gl,GL_FRAGMENT_SHADER);return NANOGL_DESKTOP_SESSION_UNSUPPORTED;}
extern "C" int32_t nanogl_desktop_gl_delete_shader(uint32_t s){return ready()?nanogl_gles_delete_shader(current.context,current.gl,s):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_shader_source(uint32_t s,uint32_t t,const char* p,uint64_t z){if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;if(z>SIZE_MAX)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;NanoGLShaderStage stage;if(t==GL_VERTEX_SHADER)stage=NANOGL_SHADER_VERTEX;else if(t==GL_FRAGMENT_SHADER)stage=NANOGL_SHADER_FRAGMENT;else return NANOGL_DESKTOP_SESSION_UNSUPPORTED;return nanogl_gles_shader_source(current.context,current.gl,s,stage,p,static_cast<size_t>(z));}
extern "C" int32_t nanogl_desktop_gl_compile_shader(uint32_t s,char* p,uint64_t* z){if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;if(!z||*z>SIZE_MAX)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;size_t n=static_cast<size_t>(*z);int32_t r=nanogl_gles_compile_shader(current.context,current.gl,s,p,&n);*z=n;return r;}
extern "C" int32_t nanogl_desktop_gl_create_program(){return ready()?nanogl_gles_create_program(current.context,current.gl):-NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_program(uint32_t p){return ready()?nanogl_gles_delete_program(current.context,current.gl,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_attach_shader(uint32_t p,uint32_t s){return ready()?nanogl_gles_attach_shader(current.context,current.gl,p,s):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_attrib_location(uint32_t p,uint32_t i,const char* n){return ready()?nanogl_gles_bind_attrib_location(current.context,current.gl,p,i,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_link_program(uint32_t p,char* l,uint64_t* z){if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;if(!z||*z>SIZE_MAX)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;size_t n=static_cast<size_t>(*z);int32_t r=nanogl_gles_link_program(current.context,current.gl,p,l,&n);*z=n;return r;}
extern "C" int32_t nanogl_desktop_gl_use_program(uint32_t p){return ready()?nanogl_gles_use_program(current.context,current.gl,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_get_uniform_location(uint32_t p,const char* n){return ready()&&n?nanogl_gles_get_uniform_location(current.context,current.gl,p,n):-2;}
extern "C" int32_t nanogl_desktop_gl_get_attrib_location(uint32_t p,const char* n){if(!ready())return -2;if(!n||!current.gl->GetAttribLocation)return -2;GLuint native=0;if(!resolve_session_object(NANOGL_OBJECT_PROGRAM,p,&native))return -2;return current.gl->GetAttribLocation(native,n);}
namespace {
bool resolve_session_object(NanoGLObjectKind kind, uint32_t name, GLuint* native) {
 if (!ready() || !native || name == 0) return false;
 uint32_t value = 0;
 if (nanogl_object_resolve(current.context, kind, name, &value) != 1) return false;
 *native = static_cast<GLuint>(value);
 return true;
}
}
extern "C" int32_t nanogl_desktop_gl_get_shader_iv(uint32_t shader,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 GLuint native=0;
 if(!value||!current.gl->GetShaderiv||!resolve_session_object(NANOGL_OBJECT_SHADER,shader,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result=0;current.gl->GetShaderiv(native,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_program_iv(uint32_t program,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 GLuint native=0;
 if(!value||!current.gl->GetProgramiv||!resolve_session_object(NANOGL_OBJECT_PROGRAM,program,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result=0;current.gl->GetProgramiv(native,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_shader_info_log(uint32_t shader,int32_t capacity,int32_t* length,char* output){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 GLuint native=0;
 if(capacity<0||(capacity>0&&!output)||!current.gl->GetShaderInfoLog||!resolve_session_object(NANOGL_OBJECT_SHADER,shader,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLsizei written=0;current.gl->GetShaderInfoLog(native,capacity,&written,output);if(length)*length=written;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_program_info_log(uint32_t program,int32_t capacity,int32_t* length,char* output){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 GLuint native=0;
 if(capacity<0||(capacity>0&&!output)||!current.gl->GetProgramInfoLog||!resolve_session_object(NANOGL_OBJECT_PROGRAM,program,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLsizei written=0;current.gl->GetProgramInfoLog(native,capacity,&written,output);if(length)*length=written;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_uniform1i(int32_t l,int32_t v){return ready()?nanogl_gles_uniform1i(current.context,current.gl,l,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform1f(int32_t l,float v){return ready()?nanogl_gles_uniform1f(current.context,current.gl,l,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform2f(int32_t l,float x,float y){return ready()?nanogl_gles_uniform2f(current.context,current.gl,l,x,y):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform3f(int32_t l,float x,float y,float z){return ready()?nanogl_gles_uniform3f(current.context,current.gl,l,x,y,z):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform4f(int32_t l,float x,float y,float z,float w){return ready()?nanogl_gles_uniform4f(current.context,current.gl,l,x,y,z,w):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform2i(int32_t l,int32_t x,int32_t y){return ready()?nanogl_gles_uniform2i(current.context,current.gl,l,x,y):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform3i(int32_t l,int32_t x,int32_t y,int32_t z){return ready()?nanogl_gles_uniform3i(current.context,current.gl,l,x,y,z):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform4i(int32_t l,int32_t x,int32_t y,int32_t z,int32_t w){return ready()?nanogl_gles_uniform4i(current.context,current.gl,l,x,y,z,w):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform_matrix2fv(int32_t l,int32_t n,int32_t t,const float* v){return ready()?nanogl_gles_uniform_matrix2fv(current.context,current.gl,l,n,t,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform_matrix3fv(int32_t l,int32_t n,int32_t t,const float* v){return ready()?nanogl_gles_uniform_matrix3fv(current.context,current.gl,l,n,t,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_uniform_matrix4fv(int32_t l,int32_t n,int32_t t,const float* v){return ready()?nanogl_gles_uniform_matrix4fv(current.context,current.gl,l,n,t,v):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_enable_vertex_attrib_array(uint32_t i){return ready()?nanogl_gles_vertex_attrib_array(current.context,current.gl,i,1):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_disable_vertex_attrib_array(uint32_t i){return ready()?nanogl_gles_vertex_attrib_array(current.context,current.gl,i,0):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_vertex_attrib_pointer(uint32_t i,int32_t s,uint32_t t,int32_t n,int32_t stride,uint32_t b,uint64_t o){return ready()?nanogl_gles_vertex_attrib_pointer(current.context,current.gl,i,s,t,n,stride,b,o):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_vertex_attrib_divisor(uint32_t i,uint32_t d){return ready()?nanogl_gles_vertex_attrib_divisor(current.context,current.gl,i,d):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_draw_arrays(uint32_t m,int32_t f,int32_t n){return ready()?nanogl_gles_draw_arrays(current.gl,m,f,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_draw_elements(uint32_t m,int32_t n,uint32_t t,uint32_t b,uint64_t o){return ready()?nanogl_gles_draw_elements(current.context,current.gl,m,n,t,b,o):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_blend_func(uint32_t s,uint32_t d){return ready()?nanogl_gles_blend_func(current.context,current.gl,s,d):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_scissor(int32_t x,int32_t y,int32_t w,int32_t h){return ready()?nanogl_gles_scissor(current.context,current.gl,x,y,w,h):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}

extern "C" int32_t nanogl_desktop_gl_gen_vertex_arrays(int32_t n,uint32_t* p){return ready()?nanogl_gles_gen_vertex_arrays(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_vertex_arrays(int32_t n,const uint32_t* p){return ready()?nanogl_gles_delete_vertex_arrays(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_vertex_array(uint32_t n){return ready()?nanogl_gles_bind_vertex_array(current.context,current.gl,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_gen_framebuffers(int32_t n,uint32_t* p){return ready()?nanogl_gles_gen_framebuffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_framebuffers(int32_t n,const uint32_t* p){return ready()?nanogl_gles_delete_framebuffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_framebuffer(uint32_t n){return ready()?nanogl_gles_bind_framebuffer(current.context,current.gl,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_framebuffer_texture_2d(uint32_t f,uint32_t a,uint32_t t,uint32_t x,int32_t l){return ready()?nanogl_gles_framebuffer_texture_2d(current.context,current.gl,f,a,t,x,l):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_check_framebuffer_status(uint32_t f,uint32_t* s){if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;if(!s)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;*s=nanogl_gles_check_framebuffer_status(current.context,current.gl,f);return 0;}
extern "C" int32_t nanogl_desktop_gl_gen_renderbuffers(int32_t n,uint32_t* p){return ready()?nanogl_gles_gen_renderbuffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_delete_renderbuffers(int32_t n,const uint32_t* p){return ready()?nanogl_gles_delete_renderbuffers(current.context,current.gl,n,p):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_bind_renderbuffer(uint32_t n){return ready()?nanogl_gles_bind_renderbuffer(current.context,current.gl,n):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_renderbuffer_storage(uint32_t r,uint32_t f,int32_t w,int32_t h){return ready()?nanogl_gles_renderbuffer_storage(current.context,current.gl,r,f,w,h):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_framebuffer_renderbuffer(uint32_t f,uint32_t a,uint32_t r){return ready()?nanogl_gles_framebuffer_renderbuffer(current.context,current.gl,f,a,r):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_get_framebuffer_attachment_parameteriv(uint32_t framebuffer,uint32_t attachment,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!value||!current.gl->GetFramebufferAttachmentParameteriv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 switch(pname){case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE:case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL:case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE:case GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE:case GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE:case GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE:case GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE:case GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE:case GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE:break;default:return NANOGL_DESKTOP_SESSION_UNSUPPORTED;}
 if(!current.gl->GetIntegerv)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 GLuint native=0;GLint bound=0;
 if(framebuffer!=0&&!resolve_session_object(NANOGL_OBJECT_FRAMEBUFFER,framebuffer,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->GetIntegerv(0x8CA6,&bound); // GL_FRAMEBUFFER_BINDING
 if(static_cast<GLuint>(bound)!=native)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result=0;current.gl->GetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER,attachment,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_renderbuffer_parameteriv(uint32_t renderbuffer,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!value||!current.gl->GetRenderbufferParameteriv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 switch(pname){case GL_RENDERBUFFER_WIDTH:case GL_RENDERBUFFER_HEIGHT:case GL_RENDERBUFFER_INTERNAL_FORMAT:case GL_RENDERBUFFER_RED_SIZE:case GL_RENDERBUFFER_GREEN_SIZE:case GL_RENDERBUFFER_BLUE_SIZE:case GL_RENDERBUFFER_ALPHA_SIZE:case GL_RENDERBUFFER_DEPTH_SIZE:case GL_RENDERBUFFER_STENCIL_SIZE:break;default:return NANOGL_DESKTOP_SESSION_UNSUPPORTED;}
 if(renderbuffer==0)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(!current.gl->GetIntegerv)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 GLuint native=0;GLint bound=0;
 if(!resolve_session_object(NANOGL_OBJECT_RENDERBUFFER,renderbuffer,&native))return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->GetIntegerv(0x8CA7,&bound); // GL_RENDERBUFFER_BINDING
 if(static_cast<GLuint>(bound)!=native)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 GLint result=0;current.gl->GetRenderbufferParameteriv(GL_RENDERBUFFER,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_draw_arrays_instanced(uint32_t m,int32_t f,int32_t n,int32_t i){return ready()?nanogl_gles_draw_arrays_instanced(current.gl,m,f,n,i):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}
extern "C" int32_t nanogl_desktop_gl_draw_elements_instanced(uint32_t m,int32_t n,uint32_t t,uint32_t b,uint64_t o,int32_t i){return ready()?nanogl_gles_draw_elements_instanced(current.context,current.gl,m,n,t,b,o,i):NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;}


extern "C" int32_t nanogl_desktop_gl_get_uniformfv(uint32_t program,int32_t location,float* values){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 uint32_t native_program=0;int32_t native_location=-1;
 if(!current.gl->GetUniformfv)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 if(!values||!resolve_session_object(NANOGL_OBJECT_PROGRAM,program,&native_program)||
    !nanogl_context_uniform_location_resolve(current.context,location,program,&native_location))
  return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->GetUniformfv(native_program,native_location,values);return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_uniformiv(uint32_t program,int32_t location,int32_t* values){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 uint32_t native_program=0;int32_t native_location=-1;
 if(!current.gl->GetUniformiv)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 if(!values||!resolve_session_object(NANOGL_OBJECT_PROGRAM,program,&native_program)||
    !nanogl_context_uniform_location_resolve(current.context,location,program,&native_location))
  return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 current.gl->GetUniformiv(native_program,native_location,values);return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_vertex_attribiv(uint32_t index,uint32_t pname,int32_t* value){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!value||!current.gl->GetVertexAttribiv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 switch(pname){
  case GL_VERTEX_ATTRIB_ARRAY_ENABLED:
  case GL_VERTEX_ATTRIB_ARRAY_SIZE:
  case GL_VERTEX_ATTRIB_ARRAY_STRIDE:
  case GL_VERTEX_ATTRIB_ARRAY_TYPE:
  case GL_VERTEX_ATTRIB_ARRAY_NORMALIZED:
   break;
  default:return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 }
 GLint result=0;current.gl->GetVertexAttribiv(index,pname,&result);*value=result;return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_vertex_attribfv(uint32_t index,uint32_t pname,float* values){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!values||!current.gl->GetVertexAttribfv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(pname!=GL_CURRENT_VERTEX_ATTRIB)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 GLfloat result[4]={0.f,0.f,0.f,1.f};
 current.gl->GetVertexAttribfv(index,pname,result);
 for(uint32_t i=0;i<4;++i)values[i]=result[i];
 return NANOGL_DESKTOP_SESSION_OK;
}
extern "C" int32_t nanogl_desktop_gl_get_vertex_attrib_pointerv(uint32_t index,uint32_t pname,void** pointer){
 if(!ready())return NANOGL_DESKTOP_SESSION_NO_CURRENT_SESSION;
 if(!pointer||!current.gl->GetVertexAttribPointerv)return NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT;
 if(pname!=GL_VERTEX_ATTRIB_ARRAY_POINTER)return NANOGL_DESKTOP_SESSION_UNSUPPORTED;
 void* result=nullptr;current.gl->GetVertexAttribPointerv(index,pname,&result);*pointer=result;return NANOGL_DESKTOP_SESSION_OK;
}
