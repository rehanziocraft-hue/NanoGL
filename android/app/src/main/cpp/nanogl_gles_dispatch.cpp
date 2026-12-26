#include "nanogl/gles_dispatch.h"
#include "nanogl/runtime_abi.h"
namespace {
template <typename T> T resolve(const char* name) { return reinterpret_cast<T>(nanogl_runtime_get_proc_address(name)); }
}
extern "C" int32_t nanogl_gles_dispatch_load(NanoGLGLESDispatch* out) {
 if (out == nullptr || out->struct_size < sizeof(NanoGLGLESDispatch)) return 0;
 NanoGLGLESDispatch d{}; d.struct_size=sizeof(d); d.abi_version=NANOGL_GLES_DISPATCH_ABI_VERSION;
#define NANOGL_LOAD(member, symbol) d.member=resolve<decltype(d.member)>(symbol)
 NANOGL_LOAD(GetString,"glGetString"); NANOGL_LOAD(GetIntegerv,"glGetIntegerv"); NANOGL_LOAD(GetError,"glGetError");
 NANOGL_LOAD(Viewport,"glViewport"); NANOGL_LOAD(ClearColor,"glClearColor"); NANOGL_LOAD(Clear,"glClear");
 NANOGL_LOAD(CreateShader,"glCreateShader"); NANOGL_LOAD(ShaderSource,"glShaderSource"); NANOGL_LOAD(CompileShader,"glCompileShader"); NANOGL_LOAD(GetShaderiv,"glGetShaderiv");
 NANOGL_LOAD(CreateProgram,"glCreateProgram"); NANOGL_LOAD(AttachShader,"glAttachShader"); NANOGL_LOAD(LinkProgram,"glLinkProgram"); NANOGL_LOAD(UseProgram,"glUseProgram");
 NANOGL_LOAD(DeleteShader,"glDeleteShader"); NANOGL_LOAD(DeleteProgram,"glDeleteProgram"); NANOGL_LOAD(GenBuffers,"glGenBuffers"); NANOGL_LOAD(BindBuffer,"glBindBuffer"); NANOGL_LOAD(BufferData,"glBufferData");
 NANOGL_LOAD(ActiveTexture,"glActiveTexture"); NANOGL_LOAD(BindTexture,"glBindTexture"); NANOGL_LOAD(TexImage2D,"glTexImage2D"); NANOGL_LOAD(DrawArrays,"glDrawArrays");
#undef NANOGL_LOAD
 if (!d.GetString||!d.GetIntegerv||!d.GetError||!d.Viewport||!d.ClearColor||!d.Clear||!d.CreateShader||!d.ShaderSource||!d.CompileShader||!d.GetShaderiv||!d.CreateProgram||!d.AttachShader||!d.LinkProgram||!d.UseProgram||!d.GenBuffers||!d.BindBuffer||!d.BufferData||!d.ActiveTexture||!d.BindTexture||!d.TexImage2D||!d.DrawArrays) return 0;
 d.capabilities=NANOGL_GLES_DISPATCH_CAP_SHADER_PIPELINE|NANOGL_GLES_DISPATCH_CAP_BUFFER_OBJECTS|NANOGL_GLES_DISPATCH_CAP_TEXTURES|NANOGL_GLES_DISPATCH_CAP_DRAW;
 *out=d; return 1;
}
