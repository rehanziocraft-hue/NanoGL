#include "nanogl/typed_desktop_gl_dispatch.h"
#include <cassert>
namespace {
const unsigned char* gs(NanoGLenum){static const unsigned char s[]="NanoGL";return s;}
void gi(NanoGLenum,NanoGLint*){} NanoGLenum ge(){return 0;}
void v(NanoGLint,NanoGLint,NanoGLsizei,NanoGLsizei){}
void cc(NanoGLfloat,NanoGLfloat,NanoGLfloat,NanoGLfloat){} void cl(NanoGLbitfield){}
void en(NanoGLenum){} void da(NanoGLenum,NanoGLint,NanoGLsizei){}
void de(NanoGLenum,NanoGLsizei,NanoGLenum,const void*){}
void gb(NanoGLsizei,NanoGLuint*){} void db(NanoGLsizei,const NanoGLuint*){}
void bb(NanoGLenum,NanoGLuint){} void bd(NanoGLenum,NanoGLsizeiptr,const void*,NanoGLenum){}
NanoGLuint cs(NanoGLenum){return 1;} void ss(NanoGLuint,NanoGLsizei,const NanoGLchar* const*,const NanoGLint*){}
void one(NanoGLuint){} void gsi(NanoGLuint,NanoGLenum,NanoGLint*){}
void logg(NanoGLuint,NanoGLsizei,NanoGLsizei*,NanoGLchar*){} NanoGLuint cp(){return 1;}
void two(NanoGLuint,NanoGLuint){} void gp(NanoGLuint,NanoGLenum,NanoGLint*){}
NanoGLint gul(NanoGLuint,const NanoGLchar*){return 0;} void ui(NanoGLint,NanoGLint){}
void uf(NanoGLint,NanoGLfloat){} void um(NanoGLint,NanoGLsizei,NanoGLboolean,const NanoGLfloat*){}
NanoGLTypedDesktopGLDispatch make(){NanoGLTypedDesktopGLDispatch d{};d.struct_size=sizeof(d);d.abi_version=NANOGL_TYPED_DESKTOP_GL_ABI_VERSION;
d.GetString=gs;d.GetIntegerv=gi;d.GetError=ge;d.Viewport=v;d.ClearColor=cc;d.Clear=cl;d.Enable=en;d.Disable=en;
d.DrawArrays=da;d.DrawElements=de;d.GenBuffers=gb;d.DeleteBuffers=db;d.BindBuffer=bb;d.BufferData=bd;
d.CreateShader=cs;d.ShaderSource=ss;d.CompileShader=one;d.GetShaderiv=gsi;d.GetShaderInfoLog=logg;d.DeleteShader=one;
d.CreateProgram=cp;d.AttachShader=two;d.LinkProgram=one;d.UseProgram=one;d.GetProgramiv=gp;d.GetProgramInfoLog=logg;
d.DeleteProgram=one;d.GetUniformLocation=gul;d.Uniform1i=ui;d.Uniform1f=uf;d.UniformMatrix4fv=um;return d;}
}
int main(){assert(nanogl_typed_desktop_gl_dispatch_abi_version()==1);auto s=make();NanoGLTypedDesktopGLDispatch d{};uint32_t missing=99;
assert(nanogl_typed_desktop_gl_dispatch_init(&s,&d,&missing)==NANOGL_TYPED_DESKTOP_GL_OK);assert(missing==UINT32_MAX);assert(d.CreateShader(0)==1);
s.BufferData=nullptr;assert(nanogl_typed_desktop_gl_dispatch_init(&s,&d,&missing)==NANOGL_TYPED_DESKTOP_GL_MISSING_FUNCTION);assert(missing==13);
s=make();s.abi_version++;assert(nanogl_typed_desktop_gl_dispatch_init(&s,&d,&missing)==NANOGL_TYPED_DESKTOP_GL_ABI_MISMATCH);
s=make();s.struct_size--;assert(nanogl_typed_desktop_gl_dispatch_init(&s,&d,&missing)==NANOGL_TYPED_DESKTOP_GL_ABI_MISMATCH);
assert(nanogl_typed_desktop_gl_dispatch_init(nullptr,&d,&missing)==NANOGL_TYPED_DESKTOP_GL_INVALID_ARGUMENT);return 0;}
