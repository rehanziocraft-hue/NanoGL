#include "nanogl/gl_entrypoints.h"
#include <cstring>

namespace {
thread_local GLenum pending_error = GL_NO_ERROR;
void set_error(GLenum e) { if (pending_error == GL_NO_ERROR) pending_error=e; }
bool ok_state(int32_t status) {
    if (status == 0 || status == 1) return true;
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else set_error(GL_INVALID_OPERATION);
    return false;
}
bool ok_zero(int32_t status) {
    if (status == 0) return true;
    if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else set_error(GL_INVALID_OPERATION);
    return false;
}
GLenum GL_APIENTRY nglGetError(void) {
    if (pending_error != GL_NO_ERROR) { GLenum e=pending_error; pending_error=GL_NO_ERROR; return e; }
    return static_cast<GLenum>(nanogl_desktop_gl_get_error());
}
void GL_APIENTRY nglViewport(GLint x,GLint y,GLsizei w,GLsizei h) { if(w<0||h<0){set_error(GL_INVALID_VALUE);return;} ok_state(nanogl_desktop_gl_viewport(x,y,w,h)); }
void GL_APIENTRY nglClearColor(GLfloat r,GLfloat g,GLfloat b,GLfloat a) { ok_zero(nanogl_desktop_gl_clear_color(r,g,b,a)); }
void GL_APIENTRY nglClear(GLbitfield mask) { const GLbitfield allowed=GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT; if(mask&~allowed){set_error(GL_INVALID_VALUE);return;} ok_zero(nanogl_desktop_gl_clear(mask)); }
void GL_APIENTRY nglEnable(GLenum cap) { ok_state(nanogl_desktop_gl_enable(cap)); }
void GL_APIENTRY nglDisable(GLenum cap) { ok_state(nanogl_desktop_gl_disable(cap)); }
void GL_APIENTRY nglBlendFunc(GLenum src,GLenum dst) { ok_state(nanogl_desktop_gl_blend_func(src,dst)); }
void GL_APIENTRY nglScissor(GLint x,GLint y,GLsizei w,GLsizei h) { if(w<0||h<0){set_error(GL_INVALID_VALUE);return;} ok_state(nanogl_desktop_gl_scissor(x,y,w,h)); }

thread_local GLuint bound_array_buffer = 0;
thread_local GLuint bound_element_buffer = 0;
void GL_APIENTRY nglGenBuffers(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_gen_buffers(count, names));
}
void GL_APIENTRY nglDeleteBuffers(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_zero(nanogl_desktop_gl_delete_buffers(count, names))) return;
    for (GLsizei i=0; i<count; ++i) {
        if (names[i] == bound_array_buffer) bound_array_buffer = 0;
        if (names[i] == bound_element_buffer) bound_element_buffer = 0;
    }
}
void GL_APIENTRY nglBindBuffer(GLenum target, GLuint name) {
    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (!ok_zero(nanogl_desktop_gl_bind_buffer(target, name))) return;
    if (target == GL_ARRAY_BUFFER) bound_array_buffer = name;
    else bound_element_buffer = name;
}
void GL_APIENTRY nglBufferData(GLenum target, GLsizeiptr size, const void* data, GLenum usage) {
    GLuint name = target == GL_ARRAY_BUFFER ? bound_array_buffer : target == GL_ELEMENT_ARRAY_BUFFER ? bound_element_buffer : 0;
    if (!name) { set_error(target == GL_ARRAY_BUFFER || target == GL_ELEMENT_ARRAY_BUFFER ? GL_INVALID_OPERATION : GL_INVALID_ENUM); return; }
    if (size < 0) { set_error(GL_INVALID_VALUE); return; }
    if (usage != GL_STREAM_DRAW && usage != GL_STATIC_DRAW && usage != GL_DYNAMIC_DRAW) { set_error(GL_INVALID_ENUM); return; }
    ok_zero(nanogl_desktop_gl_buffer_data(target, name, static_cast<int64_t>(size), data, usage));
}
void GL_APIENTRY nglBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void* data) {
    GLuint name = target == GL_ARRAY_BUFFER ? bound_array_buffer : target == GL_ELEMENT_ARRAY_BUFFER ? bound_element_buffer : 0;
    if (!name) { set_error(target == GL_ARRAY_BUFFER || target == GL_ELEMENT_ARRAY_BUFFER ? GL_INVALID_OPERATION : GL_INVALID_ENUM); return; }
    if (offset < 0 || size < 0 || (size > 0 && !data)) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_buffer_sub_data(target, name, static_cast<int64_t>(offset), static_cast<int64_t>(size), data));
}
}
extern "C" uint32_t nanogl_gl_entrypoints_abi_version(void) { return 1u; }
extern "C" NanoGLGLProc nanogl_gl_get_proc_address(const char* n) {
    if (!n || !n[0] || std::strlen(n)>255) return nullptr;
#define MAP(name, fn) if (std::strcmp(n,name)==0) return reinterpret_cast<NanoGLGLProc>(&fn)
    MAP("glGetError",nglGetError);
    MAP("glViewport",nglViewport);
    MAP("glClearColor",nglClearColor);
    MAP("glClear",nglClear);
    MAP("glEnable",nglEnable);
    MAP("glDisable",nglDisable);
    MAP("glBlendFunc",nglBlendFunc);
    MAP("glScissor",nglScissor);
    MAP("glGenBuffers",nglGenBuffers);
    MAP("glDeleteBuffers",nglDeleteBuffers);
    MAP("glBindBuffer",nglBindBuffer);
    MAP("glBufferData",nglBufferData);
    MAP("glBufferSubData",nglBufferSubData);
#undef MAP
    return nullptr;
}
