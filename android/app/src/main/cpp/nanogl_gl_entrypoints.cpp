#include "nanogl/gl_entrypoints.h"
#include <cstring>

namespace {
thread_local GLenum pending_error = GL_NO_ERROR;
void set_error(GLenum e) { if (pending_error == GL_NO_ERROR) pending_error=e; }
bool ok(int32_t status) {
    if (status == 0) return true;
    if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else set_error(GL_INVALID_OPERATION);
    return false;
}
const GLubyte* GL_APIENTRY nglGetString(GLenum name) {
    // The session API deliberately exposes only operations with validated semantics.
    if (name != GL_VERSION && name != GL_VENDOR && name != GL_RENDERER && name != GL_EXTENSIONS) {
        set_error(GL_INVALID_ENUM); return nullptr;
    }
    set_error(GL_INVALID_OPERATION);
    return nullptr; // A truthful desktop identity requires a real compatibility backend.
}
void GL_APIENTRY nglGetIntegerv(GLenum, GLint* value) {
    if (!value) { set_error(GL_INVALID_VALUE); return; }
    set_error(GL_INVALID_OPERATION);
}
GLenum GL_APIENTRY nglGetError(void) {
    if (pending_error != GL_NO_ERROR) { GLenum e=pending_error; pending_error=GL_NO_ERROR; return e; }
    return static_cast<GLenum>(nanogl_desktop_gl_get_error());
}
void GL_APIENTRY nglViewport(GLint x,GLint y,GLsizei w,GLsizei h) { ok(nanogl_desktop_gl_viewport(x,y,w,h)); }
void GL_APIENTRY nglClearColor(GLfloat r,GLfloat g,GLfloat b,GLfloat a) { ok(nanogl_desktop_gl_clear_color(r,g,b,a)); }
void GL_APIENTRY nglClear(GLbitfield mask) { ok(nanogl_desktop_gl_clear(mask)); }
void GL_APIENTRY nglEnable(GLenum cap) { ok(nanogl_desktop_gl_enable(cap)); }
void GL_APIENTRY nglDisable(GLenum cap) { ok(nanogl_desktop_gl_disable(cap)); }
void GL_APIENTRY nglBlendFunc(GLenum src,GLenum dst) { ok(nanogl_desktop_gl_blend_func(src,dst)); }
void GL_APIENTRY nglScissor(GLint x,GLint y,GLsizei w,GLsizei h) { ok(nanogl_desktop_gl_scissor(x,y,w,h)); }
}
extern "C" uint32_t nanogl_gl_entrypoints_abi_version(void) { return 1u; }
extern "C" NanoGLGLProc nanogl_gl_get_proc_address(const char* n) {
    if (!n || !n[0] || std::strlen(n)>255) return nullptr;
#define MAP(name, fn) if (std::strcmp(n,name)==0) return reinterpret_cast<NanoGLGLProc>(&fn)
    MAP("glGetString",nglGetString);
    MAP("glGetIntegerv",nglGetIntegerv);
    MAP("glGetError",nglGetError);
    MAP("glViewport",nglViewport);
    MAP("glClearColor",nglClearColor);
    MAP("glClear",nglClear);
    MAP("glEnable",nglEnable);
    MAP("glDisable",nglDisable);
    MAP("glBlendFunc",nglBlendFunc);
    MAP("glScissor",nglScissor);
#undef MAP
    return nullptr;
}
