#include "nanogl/typed_desktop_gl_dispatch.h"
#include <cstring>
#define NANOGL_TYPED_PROC_LIST(X) \
 X(GetString) X(GetIntegerv) X(GetError) X(Viewport) X(ClearColor) X(Clear) \
 X(Enable) X(Disable) X(DrawArrays) X(DrawElements) X(GenBuffers) X(DeleteBuffers) \
 X(BindBuffer) X(BufferData) X(CreateShader) X(ShaderSource) X(CompileShader) \
 X(GetShaderiv) X(GetShaderInfoLog) X(DeleteShader) X(CreateProgram) X(AttachShader) \
 X(LinkProgram) X(UseProgram) X(GetProgramiv) X(GetProgramInfoLog) X(DeleteProgram) \
 X(GetUniformLocation) X(Uniform1i) X(Uniform1f) X(UniformMatrix4fv)
extern "C" uint32_t nanogl_typed_desktop_gl_dispatch_abi_version(void) {
 return NANOGL_TYPED_DESKTOP_GL_ABI_VERSION;
}
extern "C" NanoGLTypedDesktopGLStatus nanogl_typed_desktop_gl_dispatch_init(
 const NanoGLTypedDesktopGLDispatch* source, NanoGLTypedDesktopGLDispatch* destination,
 uint32_t* missing_index) {
 if (missing_index) *missing_index=UINT32_MAX;
 if (!source || !destination) return NANOGL_TYPED_DESKTOP_GL_INVALID_ARGUMENT;
 if (source->struct_size<sizeof(NanoGLTypedDesktopGLDispatch) ||
     source->abi_version!=NANOGL_TYPED_DESKTOP_GL_ABI_VERSION)
  return NANOGL_TYPED_DESKTOP_GL_ABI_MISMATCH;
 uint32_t index=0;
#define NANOGL_CHECK_PROC(name) do { if (!source->name) { if(missing_index)*missing_index=index; return NANOGL_TYPED_DESKTOP_GL_MISSING_FUNCTION; } ++index; } while(0);
 NANOGL_TYPED_PROC_LIST(NANOGL_CHECK_PROC)
#undef NANOGL_CHECK_PROC
 std::memcpy(destination,source,sizeof(*destination));
 return NANOGL_TYPED_DESKTOP_GL_OK;
}
