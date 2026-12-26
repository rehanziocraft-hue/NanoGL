#include "nanogl/gles_dispatch.h"
#include "nanogl/runtime_abi.h"
namespace {
template <typename T> T resolve(const char* name) {
 return reinterpret_cast<T>(nanogl_runtime_get_proc_address(name));
}
template <typename T> T resolve_alias(const char* core, const char* extension) {
 T value = resolve<T>(core);
 return value ? value : resolve<T>(extension);
}
bool shader_ok(const NanoGLGLESDispatch& d) {
 return d.CreateShader && d.ShaderSource && d.CompileShader && d.GetShaderiv &&
 d.GetShaderInfoLog && d.DeleteShader && d.CreateProgram && d.AttachShader &&
 d.BindAttribLocation && d.LinkProgram && d.GetProgramiv && d.GetProgramInfoLog &&
 d.UseProgram && d.DeleteProgram;
}
bool buffers_ok(const NanoGLGLESDispatch& d) {
 return d.GenBuffers && d.BindBuffer && d.BufferData && d.BufferSubData && d.DeleteBuffers;
}
bool textures_ok(const NanoGLGLESDispatch& d) {
 return d.GenTextures && d.ActiveTexture && d.BindTexture && d.TexParameteri &&
 d.TexImage2D && d.DeleteTextures && d.PixelStorei;
}
bool vertex_ok(const NanoGLGLESDispatch& d) {
 return d.GetAttribLocation && d.EnableVertexAttribArray && d.VertexAttribPointer;
}
bool uniforms_ok(const NanoGLGLESDispatch& d) {
 return d.GetUniformLocation && d.Uniform1i && d.Uniform1f && d.UniformMatrix4fv;
}
}
extern "C" int32_t nanogl_gles_dispatch_load(NanoGLGLESDispatch* out) {
 if (!out || out->struct_size < sizeof(NanoGLGLESDispatch)) return 0;
 NanoGLGLESDispatch d{};
 d.struct_size=sizeof(d); d.abi_version=NANOGL_GLES_DISPATCH_ABI_VERSION;
#define LOAD(member, symbol) d.member=resolve<decltype(d.member)>(symbol)
 LOAD(GetString,"glGetString"); LOAD(GetIntegerv,"glGetIntegerv"); LOAD(GetError,"glGetError");
 LOAD(Viewport,"glViewport"); LOAD(ClearColor,"glClearColor"); LOAD(Clear,"glClear");
 LOAD(CreateShader,"glCreateShader"); LOAD(ShaderSource,"glShaderSource"); LOAD(CompileShader,"glCompileShader");
 LOAD(GetShaderiv,"glGetShaderiv"); LOAD(GetShaderInfoLog,"glGetShaderInfoLog"); LOAD(DeleteShader,"glDeleteShader");
 LOAD(CreateProgram,"glCreateProgram"); LOAD(AttachShader,"glAttachShader"); LOAD(BindAttribLocation,"glBindAttribLocation");
 LOAD(LinkProgram,"glLinkProgram"); LOAD(GetProgramiv,"glGetProgramiv"); LOAD(GetProgramInfoLog,"glGetProgramInfoLog");
 LOAD(UseProgram,"glUseProgram"); LOAD(DeleteProgram,"glDeleteProgram");
 LOAD(GenBuffers,"glGenBuffers"); LOAD(BindBuffer,"glBindBuffer"); LOAD(BufferData,"glBufferData");
 LOAD(BufferSubData,"glBufferSubData"); LOAD(DeleteBuffers,"glDeleteBuffers");
 LOAD(GenTextures,"glGenTextures"); LOAD(ActiveTexture,"glActiveTexture"); LOAD(BindTexture,"glBindTexture");
 LOAD(TexParameteri,"glTexParameteri"); LOAD(TexImage2D,"glTexImage2D"); LOAD(DeleteTextures,"glDeleteTextures");
 LOAD(PixelStorei,"glPixelStorei"); LOAD(GetAttribLocation,"glGetAttribLocation");
 LOAD(EnableVertexAttribArray,"glEnableVertexAttribArray"); LOAD(VertexAttribPointer,"glVertexAttribPointer");
 LOAD(GetUniformLocation,"glGetUniformLocation"); LOAD(Uniform1i,"glUniform1i"); LOAD(Uniform1f,"glUniform1f");
 LOAD(UniformMatrix4fv,"glUniformMatrix4fv"); LOAD(DrawArrays,"glDrawArrays"); LOAD(DrawElements,"glDrawElements");
 LOAD(DisableVertexAttribArray,"glDisableVertexAttribArray");
 LOAD(TexSubImage2D,"glTexSubImage2D"); LOAD(GenerateMipmap,"glGenerateMipmap");
 LOAD(FramebufferTexture2D,"glFramebufferTexture2D"); LOAD(FramebufferRenderbuffer,"glFramebufferRenderbuffer");
 LOAD(CheckFramebufferStatus,"glCheckFramebufferStatus"); LOAD(RenderbufferStorage,"glRenderbufferStorage");
 LOAD(Enable,"glEnable"); LOAD(Disable,"glDisable"); LOAD(BlendFunc,"glBlendFunc"); LOAD(Scissor,"glScissor");
 d.BindVertexArray=resolve_alias<decltype(d.BindVertexArray)>("glBindVertexArray","glBindVertexArrayOES");
 LOAD(BindFramebuffer,"glBindFramebuffer"); LOAD(BindRenderbuffer,"glBindRenderbuffer");
 d.GenVertexArrays=resolve_alias<decltype(d.GenVertexArrays)>("glGenVertexArrays","glGenVertexArraysOES");
 d.DeleteVertexArrays=resolve_alias<decltype(d.DeleteVertexArrays)>("glDeleteVertexArrays","glDeleteVertexArraysOES");
 d.GenFramebuffers=resolve_alias<decltype(d.GenFramebuffers)>("glGenFramebuffers","glGenFramebuffersOES");
 d.DeleteFramebuffers=resolve_alias<decltype(d.DeleteFramebuffers)>("glDeleteFramebuffers","glDeleteFramebuffersOES");
 d.GenRenderbuffers=resolve_alias<decltype(d.GenRenderbuffers)>("glGenRenderbuffers","glGenRenderbuffersOES");
 d.DeleteRenderbuffers=resolve_alias<decltype(d.DeleteRenderbuffers)>("glDeleteRenderbuffers","glDeleteRenderbuffersOES");
#undef LOAD
 if (!d.GetString || !d.GetIntegerv || !d.GetError || !d.Viewport || !d.ClearColor || !d.Clear) return 0;
 if (shader_ok(d)) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_SHADER_PIPELINE;
 if (buffers_ok(d)) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_BUFFER_OBJECTS;
 if (textures_ok(d)) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_TEXTURES;
 if (vertex_ok(d)) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_VERTEX_INPUT;
 if (uniforms_ok(d)) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_UNIFORMS;
 if (d.DrawElements) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_INDEXED_DRAW;
 if (d.Enable && d.Disable && d.BlendFunc && d.Scissor) d.capabilities |= NANOGL_GLES_DISPATCH_CAP_BLEND_SCISSOR;
 *out=d; return 1;
}
