#include "nanogl/gl_entrypoints.h"
#include <cstring>
#include <array>
#include <string>
#include <vector>
#include <limits>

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
    if (status == NANOGL_DESKTOP_SESSION_OK) return true;
    if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else set_error(GL_INVALID_OPERATION);
    return false;
}
bool ok_bool(int32_t status) {
    if (status == 1) return true;
    if (status == 0) set_error(GL_INVALID_OPERATION);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else set_error(GL_INVALID_OPERATION);
    return false;
}
const GLubyte* GL_APIENTRY nglGetString(GLenum name) {
    if (name != GL_VENDOR && name != GL_RENDERER) { set_error(GL_INVALID_ENUM); return nullptr; }
    const uint8_t* value = nanogl_desktop_gl_get_string(name);
    if (!value) set_error(GL_INVALID_OPERATION);
    return reinterpret_cast<const GLubyte*>(value);
}
bool integer_query_supported(GLenum pname) {
    switch (pname) {
        case GL_MAX_TEXTURE_SIZE:
        case GL_MAX_CUBE_MAP_TEXTURE_SIZE:
        case GL_MAX_TEXTURE_IMAGE_UNITS:
        case GL_MAX_VERTEX_ATTRIBS:
        case GL_MAX_RENDERBUFFER_SIZE:
        case GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS:
        case GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS:
        case GL_MAX_VIEWPORT_DIMS:
        case GL_VIEWPORT:
        case GL_SCISSOR_BOX: return true;
        default: return false;
    }
}
void GL_APIENTRY nglGetFloatv(GLenum pname, GLfloat* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    if (!integer_query_supported(pname)) { set_error(GL_INVALID_ENUM); return; }
    GLint values[4] = {0, 0, 0, 0};
    const uint32_t count = pname == GL_MAX_VIEWPORT_DIMS ? 2u : (pname == GL_VIEWPORT || pname == GL_SCISSOR_BOX ? 4u : 1u);
    const int32_t status = nanogl_desktop_gl_get_integer(pname, values, count);
    if (status != NANOGL_DESKTOP_SESSION_OK) {
        if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
        else set_error(GL_INVALID_OPERATION);
        return;
    }
    for (uint32_t i=0; i<count; ++i) params[i] = static_cast<GLfloat>(values[i]);
}
void GL_APIENTRY nglGetBooleanv(GLenum pname, GLboolean* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    if (!integer_query_supported(pname)) { set_error(GL_INVALID_ENUM); return; }
    GLint values[4] = {0, 0, 0, 0};
    const uint32_t count = pname == GL_MAX_VIEWPORT_DIMS ? 2u : (pname == GL_VIEWPORT || pname == GL_SCISSOR_BOX ? 4u : 1u);
    const int32_t status = nanogl_desktop_gl_get_integer(pname, values, count);
    if (status != NANOGL_DESKTOP_SESSION_OK) {
        if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
        else set_error(GL_INVALID_OPERATION);
        return;
    }
    for (uint32_t i=0; i<count; ++i) params[i] = values[i] ? GL_TRUE : GL_FALSE;
}
void GL_APIENTRY nglGetIntegerv(GLenum pname, GLint* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const uint32_t count = pname == GL_MAX_VIEWPORT_DIMS ? 2u : (pname == GL_VIEWPORT || pname == GL_SCISSOR_BOX ? 4u : 1u);
    const int32_t status = nanogl_desktop_gl_get_integer(pname, params, count);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
GLboolean GL_APIENTRY nglIsEnabled(GLenum capability) {
    uint32_t enabled=0;
    const int32_t status=nanogl_desktop_gl_is_enabled(capability,&enabled);
    if(status==NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if(status!=NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
    return enabled?GL_TRUE:GL_FALSE;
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
thread_local GLuint bound_vertex_array = 0;
thread_local GLuint bound_framebuffer = 0;
thread_local GLuint bound_renderbuffer = 0;
struct VaoElementBinding { GLuint vao; GLuint element; bool used; };
thread_local std::array<VaoElementBinding, 256> vao_element_bindings{};
GLuint current_element_buffer() {
    for (const auto& slot : vao_element_bindings)
        if (slot.used && slot.vao == bound_vertex_array) return slot.element;
    return 0;
}
bool set_current_element_buffer(GLuint element) {
    for (auto& slot : vao_element_bindings) {
        if (slot.used && slot.vao == bound_vertex_array) { slot.element = element; return true; }
    }
    for (auto& slot : vao_element_bindings) {
        if (!slot.used) { slot = {bound_vertex_array, element, true}; return true; }
    }
    set_error(GL_OUT_OF_MEMORY);
    return false;
}
void GL_APIENTRY nglGenBuffers(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_gen_buffers(count, names));
}
void GL_APIENTRY nglDeleteBuffers(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_bool(nanogl_desktop_gl_delete_buffers(count, names))) return;
    for (GLsizei i=0; i<count; ++i) {
        if (names[i] == bound_array_buffer) bound_array_buffer = 0;
        for (auto& slot : vao_element_bindings) if (slot.used && slot.element == names[i]) slot.element = 0;
    }
}
void GL_APIENTRY nglBindBuffer(GLenum target, GLuint name) {
    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (!ok_state(nanogl_desktop_gl_bind_buffer(target, name))) return;
    if (target == GL_ARRAY_BUFFER) bound_array_buffer = name;
    else (void)set_current_element_buffer(name);
}
void GL_APIENTRY nglBufferData(GLenum target, GLsizeiptr size, const void* data, GLenum usage) {
    GLuint name = target == GL_ARRAY_BUFFER ? bound_array_buffer : target == GL_ELEMENT_ARRAY_BUFFER ? current_element_buffer() : 0;
    if (!name) { set_error(target == GL_ARRAY_BUFFER || target == GL_ELEMENT_ARRAY_BUFFER ? GL_INVALID_OPERATION : GL_INVALID_ENUM); return; }
    if (size < 0) { set_error(GL_INVALID_VALUE); return; }
    if (usage != GL_STREAM_DRAW && usage != GL_STATIC_DRAW && usage != GL_DYNAMIC_DRAW) { set_error(GL_INVALID_ENUM); return; }
    ok_bool(nanogl_desktop_gl_buffer_data(target, name, static_cast<int64_t>(size), data, usage));
}
void GL_APIENTRY nglGetBufferParameteriv(GLenum target, GLenum pname, GLint* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) { set_error(GL_INVALID_ENUM); return; }
    const GLuint name = target == GL_ARRAY_BUFFER ? bound_array_buffer : current_element_buffer();
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    const int32_t status = nanogl_desktop_gl_get_buffer_parameteriv(target, name, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_OPERATION);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void* data) {
    GLuint name = target == GL_ARRAY_BUFFER ? bound_array_buffer : target == GL_ELEMENT_ARRAY_BUFFER ? current_element_buffer() : 0;
    if (!name) { set_error(target == GL_ARRAY_BUFFER || target == GL_ELEMENT_ARRAY_BUFFER ? GL_INVALID_OPERATION : GL_INVALID_ENUM); return; }
    if (offset < 0 || size < 0 || (size > 0 && !data)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_buffer_sub_data(target, name, static_cast<int64_t>(offset), static_cast<int64_t>(size), data));
}

constexpr GLuint kTrackedTextureUnits = 32;
thread_local GLuint active_texture_unit = 0;
thread_local GLuint bound_textures_2d[kTrackedTextureUnits] = {};
void GL_APIENTRY nglActiveTexture(GLenum texture) {
    if (texture < GL_TEXTURE0 || texture >= GL_TEXTURE0 + kTrackedTextureUnits) { set_error(GL_INVALID_ENUM); return; }
    const GLuint unit = texture - GL_TEXTURE0;
    if (ok_state(nanogl_desktop_gl_active_texture(unit))) active_texture_unit = unit;
}
void GL_APIENTRY nglGenTextures(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_gen_textures(count, names));
}
void GL_APIENTRY nglDeleteTextures(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_bool(nanogl_desktop_gl_delete_textures(count, names))) return;
    for (GLsizei i=0; i<count; ++i)
        for (GLuint unit=0; unit<kTrackedTextureUnits; ++unit)
            if (bound_textures_2d[unit] == names[i]) bound_textures_2d[unit] = 0;
}
void GL_APIENTRY nglBindTexture(GLenum target, GLuint name) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    if (ok_state(nanogl_desktop_gl_bind_texture_2d(active_texture_unit, name)))
        bound_textures_2d[active_texture_unit] = name;
}
void GL_APIENTRY nglGetTexParameteriv(GLenum target, GLenum pname, GLint* params) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const GLuint name = bound_textures_2d[active_texture_unit];
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    const int32_t status = nanogl_desktop_gl_get_texture_parameter_2d(active_texture_unit, name, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglTexParameteri(GLenum target, GLenum pname, GLint value) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    const GLuint name = bound_textures_2d[active_texture_unit];
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_texture_parameter_2d(active_texture_unit, name, pname, value));
}
void GL_APIENTRY nglTexImage2D(GLenum target, GLint level, GLint internal_format,
                               GLsizei width, GLsizei height, GLint border,
                               GLenum format, GLenum type, const void* pixels) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    if (width < 0 || height < 0 || level < 0 || border != 0) { set_error(GL_INVALID_VALUE); return; }
    const GLuint name = bound_textures_2d[active_texture_unit];
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_texture_image_2d(active_texture_unit, name, level,
        internal_format, width, height, border, format, type, pixels));
}
void GL_APIENTRY nglTexSubImage2D(GLenum target, GLint level, GLint x, GLint y,
                                  GLsizei width, GLsizei height, GLenum format,
                                  GLenum type, const void* pixels) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    if (level < 0 || x < 0 || y < 0 || width < 0 || height < 0) { set_error(GL_INVALID_VALUE); return; }
    const GLuint name = bound_textures_2d[active_texture_unit];
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_texture_sub_image_2d(active_texture_unit, name,
        level, x, y, width, height, format, type, pixels));
}
void GL_APIENTRY nglGenerateMipmap(GLenum target) {
    if (target != GL_TEXTURE_2D) { set_error(GL_INVALID_ENUM); return; }
    const GLuint name = bound_textures_2d[active_texture_unit];
    if (!name) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_generate_mipmap_2d(active_texture_unit, name));
}
void GL_APIENTRY nglEnableVertexAttribArray(GLuint index) {
    ok_bool(nanogl_desktop_gl_enable_vertex_attrib_array(index));
}
void GL_APIENTRY nglDisableVertexAttribArray(GLuint index) {
    ok_bool(nanogl_desktop_gl_disable_vertex_attrib_array(index));
}
void GL_APIENTRY nglVertexAttribPointer(GLuint index, GLint size, GLenum type,
                                        GLboolean normalized, GLsizei stride,
                                        const void* pointer) {
    if (size < 1 || size > 4 || stride < 0) { set_error(GL_INVALID_VALUE); return; }
    if (!bound_array_buffer) { set_error(GL_INVALID_OPERATION); return; }
    const uintptr_t offset = reinterpret_cast<uintptr_t>(pointer);
    ok_bool(nanogl_desktop_gl_vertex_attrib_pointer(index, size, type,
        normalized == GL_TRUE ? 1 : 0, stride, bound_array_buffer, offset));
}
void GL_APIENTRY nglDrawArrays(GLenum mode, GLint first, GLsizei count) {
    if (first < 0 || count < 0) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_draw_arrays(mode, first, count));
}
void GL_APIENTRY nglDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) {
    if (count < 0) { set_error(GL_INVALID_VALUE); return; }
    const GLuint element_buffer = current_element_buffer();
    if (!element_buffer) { set_error(GL_INVALID_OPERATION); return; }
    const uintptr_t offset = reinterpret_cast<uintptr_t>(indices);
    ok_bool(nanogl_desktop_gl_draw_elements(mode, count, type, element_buffer, offset));
}
void GL_APIENTRY nglGenVertexArrays(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_gen_vertex_arrays(count, names));
}
void GL_APIENTRY nglDeleteVertexArrays(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_bool(nanogl_desktop_gl_delete_vertex_arrays(count, names))) return;
    for (GLsizei i=0;i<count;++i) {
        if (bound_vertex_array == names[i]) bound_vertex_array = 0;
        for (auto& slot : vao_element_bindings)
            if (slot.used && slot.vao == names[i]) slot = {};
    }
}
void GL_APIENTRY nglBindVertexArray(GLuint name) {
    if (!ok_state(nanogl_desktop_gl_bind_vertex_array(name))) return;
    bound_vertex_array = name;
}
void GL_APIENTRY nglVertexAttribDivisor(GLuint index, GLuint divisor) {
    ok_bool(nanogl_desktop_gl_vertex_attrib_divisor(index, divisor));
}
void GL_APIENTRY nglDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei instances) {
    if (first < 0 || count < 0 || instances < 0) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_draw_arrays_instanced(mode, first, count, instances));
}
void GL_APIENTRY nglDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type,
                                          const void* indices, GLsizei instances) {
    if (count < 0 || instances < 0) { set_error(GL_INVALID_VALUE); return; }
    const GLuint element_buffer = current_element_buffer();
    if (!element_buffer) { set_error(GL_INVALID_OPERATION); return; }
    const uintptr_t offset = reinterpret_cast<uintptr_t>(indices);
    ok_bool(nanogl_desktop_gl_draw_elements_instanced(mode, count, type,
        element_buffer, offset, instances));
}
void GL_APIENTRY nglGenFramebuffers(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_gen_framebuffers(count, names));
}
void GL_APIENTRY nglDeleteFramebuffers(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_bool(nanogl_desktop_gl_delete_framebuffers(count, names))) return;
    for (GLsizei i=0;i<count;++i) if (bound_framebuffer == names[i]) bound_framebuffer = 0;
}
void GL_APIENTRY nglBindFramebuffer(GLenum target, GLuint name) {
    if (target != GL_FRAMEBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (ok_state(nanogl_desktop_gl_bind_framebuffer(name))) bound_framebuffer = name;
}
void GL_APIENTRY nglFramebufferTexture2D(GLenum target, GLenum attachment,
                                         GLenum textarget, GLuint texture, GLint level) {
    if (target != GL_FRAMEBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (bound_framebuffer == 0) { set_error(GL_INVALID_OPERATION); return; }
    if (level < 0) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_framebuffer_texture_2d(
        bound_framebuffer, attachment, textarget, texture, level));
}
GLenum GL_APIENTRY nglCheckFramebufferStatus(GLenum target) {
    if (target != GL_FRAMEBUFFER) { set_error(GL_INVALID_ENUM); return 0; }
    uint32_t status = 0;
    if (!ok_zero(nanogl_desktop_gl_check_framebuffer_status(bound_framebuffer, &status))) return 0;
    return static_cast<GLenum>(status);
}
void GL_APIENTRY nglGenRenderbuffers(GLsizei count, GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_gen_renderbuffers(count, names));
}
void GL_APIENTRY nglDeleteRenderbuffers(GLsizei count, const GLuint* names) {
    if (count < 0 || (count > 0 && !names)) { set_error(GL_INVALID_VALUE); return; }
    if (!ok_bool(nanogl_desktop_gl_delete_renderbuffers(count, names))) return;
    for (GLsizei i=0;i<count;++i) if (bound_renderbuffer == names[i]) bound_renderbuffer = 0;
}
void GL_APIENTRY nglBindRenderbuffer(GLenum target, GLuint name) {
    if (target != GL_RENDERBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (ok_state(nanogl_desktop_gl_bind_renderbuffer(name))) bound_renderbuffer = name;
}
void GL_APIENTRY nglRenderbufferStorage(GLenum target, GLenum format, GLsizei width, GLsizei height) {
    if (target != GL_RENDERBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (width < 0 || height < 0) { set_error(GL_INVALID_VALUE); return; }
    if (!bound_renderbuffer) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_renderbuffer_storage(bound_renderbuffer, format, width, height));
}
void GL_APIENTRY nglGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint* params) {
    if (target != GL_FRAMEBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_framebuffer_attachment_parameteriv(bound_framebuffer, attachment, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint* params) {
    if (target != GL_RENDERBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    if (!bound_renderbuffer) { set_error(GL_INVALID_OPERATION); return; }
    const int32_t status = nanogl_desktop_gl_get_renderbuffer_parameteriv(bound_renderbuffer, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglFramebufferRenderbuffer(GLenum target, GLenum attachment,
                                            GLenum renderbuffer_target, GLuint renderbuffer) {
    if (target != GL_FRAMEBUFFER || renderbuffer_target != GL_RENDERBUFFER) { set_error(GL_INVALID_ENUM); return; }
    if (!bound_framebuffer) { set_error(GL_INVALID_OPERATION); return; }
    ok_bool(nanogl_desktop_gl_framebuffer_renderbuffer(bound_framebuffer, attachment, renderbuffer));
}
GLuint GL_APIENTRY nglCreateShader(GLenum type) {
    if (type != GL_VERTEX_SHADER && type != GL_FRAGMENT_SHADER) { set_error(GL_INVALID_ENUM); return 0; }
    const int32_t shader = nanogl_desktop_gl_create_shader(type);
    if (shader <= 0) { set_error(GL_INVALID_OPERATION); return 0; }
    return static_cast<GLuint>(shader);
}
void GL_APIENTRY nglDeleteShader(GLuint shader) {
    if (shader == 0) return;
    ok_bool(nanogl_desktop_gl_delete_shader(shader));
}
void GL_APIENTRY nglShaderSource(GLuint shader, GLsizei count,
                                 const GLchar* const* strings, const GLint* lengths) {
    if (count < 0 || (count > 0 && !strings)) { set_error(GL_INVALID_VALUE); return; }
    try {
        std::string source;
        for (GLsizei i=0;i<count;++i) {
            if (!strings[i]) { set_error(GL_INVALID_VALUE); return; }
            const size_t n = lengths && lengths[i] >= 0
                ? static_cast<size_t>(lengths[i]) : std::strlen(strings[i]);
            if (n > (1u << 24) || source.size() > (1u << 24) - n) {
                set_error(GL_INVALID_VALUE); return;
            }
            source.append(strings[i], n);
        }
        int32_t type = 0;
        if (!ok_zero(nanogl_desktop_gl_get_shader_iv(shader, GL_SHADER_TYPE, &type))) return;
        ok_bool(nanogl_desktop_gl_shader_source(shader, static_cast<uint32_t>(type),
            source.data(), static_cast<uint64_t>(source.size())));
    } catch (...) { set_error(GL_OUT_OF_MEMORY); }
}
void GL_APIENTRY nglCompileShader(GLuint shader) {
    uint64_t log_size = 0;
    const int32_t status = nanogl_desktop_gl_compile_shader(shader, nullptr, &log_size);
    if (status != 0 && status != 1) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetShaderiv(GLuint shader, GLenum pname, GLint* value) {
    if (!value) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_get_shader_iv(shader, pname, value));
}
void GL_APIENTRY nglGetShaderInfoLog(GLuint shader, GLsizei capacity,
                                     GLsizei* length, GLchar* output) {
    if (capacity < 0 || (capacity > 0 && !output)) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_get_shader_info_log(shader, capacity, length, output));
}
GLuint GL_APIENTRY nglCreateProgram(void) {
    const int32_t program = nanogl_desktop_gl_create_program();
    if (program <= 0) { set_error(GL_INVALID_OPERATION); return 0; }
    return static_cast<GLuint>(program);
}
void GL_APIENTRY nglDeleteProgram(GLuint program) {
    if (program == 0) return;
    ok_bool(nanogl_desktop_gl_delete_program(program));
}
void GL_APIENTRY nglAttachShader(GLuint program, GLuint shader) {
    ok_bool(nanogl_desktop_gl_attach_shader(program, shader));
}
void GL_APIENTRY nglBindAttribLocation(GLuint program, GLuint index, const GLchar* name) {
    if (!name) { set_error(GL_INVALID_VALUE); return; }
    ok_bool(nanogl_desktop_gl_bind_attrib_location(program, index, name));
}
void GL_APIENTRY nglLinkProgram(GLuint program) {
    uint64_t log_size = 0;
    const int32_t status = nanogl_desktop_gl_link_program(program, nullptr, &log_size);
    if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status != NANOGL_DESKTOP_SESSION_OK && status != 0 && status != 1) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetProgramiv(GLuint program, GLenum pname, GLint* value) {
    if (!value) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_get_program_iv(program, pname, value));
}
void GL_APIENTRY nglGetProgramInfoLog(GLuint program, GLsizei capacity,
                                      GLsizei* length, GLchar* output) {
    if (capacity < 0 || (capacity > 0 && !output)) { set_error(GL_INVALID_VALUE); return; }
    ok_zero(nanogl_desktop_gl_get_program_info_log(program, capacity, length, output));
}
void GL_APIENTRY nglUseProgram(GLuint program) {
    ok_state(nanogl_desktop_gl_use_program(program));
}
GLint GL_APIENTRY nglGetAttribLocation(GLuint program, const GLchar* name) {
    if (!name) { set_error(GL_INVALID_VALUE); return -1; }
    const int32_t location = nanogl_desktop_gl_get_attrib_location(program, name);
    if (location == -2) { set_error(GL_INVALID_OPERATION); return -1; }
    return location;
}
GLint GL_APIENTRY nglGetUniformLocation(GLuint program, const GLchar* name) {
    if (!name) { set_error(GL_INVALID_VALUE); return -1; }
    const int32_t location = nanogl_desktop_gl_get_uniform_location(program, name);
    if (location == -2) { set_error(GL_INVALID_OPERATION); return -1; }
    return location;
}
void GL_APIENTRY nglUniform1i(GLint location, GLint value) { ok_bool(nanogl_desktop_gl_uniform1i(location,value)); }
void GL_APIENTRY nglUniform1f(GLint location, GLfloat value) { ok_bool(nanogl_desktop_gl_uniform1f(location,value)); }
void GL_APIENTRY nglUniform2f(GLint location, GLfloat x, GLfloat y) { ok_bool(nanogl_desktop_gl_uniform2f(location,x,y)); }
void GL_APIENTRY nglUniform3f(GLint location, GLfloat x, GLfloat y, GLfloat z) { ok_bool(nanogl_desktop_gl_uniform3f(location,x,y,z)); }
void GL_APIENTRY nglUniform4f(GLint location, GLfloat x, GLfloat y, GLfloat z, GLfloat w) { ok_bool(nanogl_desktop_gl_uniform4f(location,x,y,z,w)); }
void GL_APIENTRY nglUniform2i(GLint location, GLint x, GLint y) { ok_bool(nanogl_desktop_gl_uniform2i(location,x,y)); }
void GL_APIENTRY nglUniform3i(GLint location, GLint x, GLint y, GLint z) { ok_bool(nanogl_desktop_gl_uniform3i(location,x,y,z)); }
void GL_APIENTRY nglUniform4i(GLint location, GLint x, GLint y, GLint z, GLint w) { ok_bool(nanogl_desktop_gl_uniform4i(location,x,y,z,w)); }
void GL_APIENTRY nglUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { ok_bool(nanogl_desktop_gl_uniform_matrix2fv(location,count,transpose==GL_TRUE?1:0,value)); }
void GL_APIENTRY nglUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { ok_bool(nanogl_desktop_gl_uniform_matrix3fv(location,count,transpose==GL_TRUE?1:0,value)); }
void GL_APIENTRY nglUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { ok_bool(nanogl_desktop_gl_uniform_matrix4fv(location,count,transpose==GL_TRUE?1:0,value)); }


void GL_APIENTRY nglGetUniformfv(GLuint program, GLint location, GLfloat* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_uniformfv(program, location, params);
    if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_OPERATION);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetUniformiv(GLuint program, GLint location, GLint* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_uniformiv(program, location, params);
    if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetVertexAttribiv(GLuint index, GLenum pname, GLint* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_vertex_attribiv(index, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetVertexAttribfv(GLuint index, GLenum pname, GLfloat* params) {
    if (!params) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_vertex_attribfv(index, pname, params);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}
void GL_APIENTRY nglGetVertexAttribPointerv(GLuint index, GLenum pname, void** pointer) {
    if (!pointer) { set_error(GL_INVALID_VALUE); return; }
    const int32_t status = nanogl_desktop_gl_get_vertex_attrib_pointerv(index, pname, pointer);
    if (status == NANOGL_DESKTOP_SESSION_UNSUPPORTED) set_error(GL_INVALID_ENUM);
    else if (status == NANOGL_DESKTOP_SESSION_INVALID_ARGUMENT) set_error(GL_INVALID_VALUE);
    else if (status != NANOGL_DESKTOP_SESSION_OK) set_error(GL_INVALID_OPERATION);
}

}
extern "C" uint32_t nanogl_gl_entrypoints_abi_version(void) { return 1u; }
extern "C" NanoGLGLProc nanogl_gl_get_proc_address(const char* n) {
    if (!n || !n[0] || std::strlen(n)>255) return nullptr;
#define MAP(name, fn) if (std::strcmp(n,name)==0) return reinterpret_cast<NanoGLGLProc>(&fn)
    MAP("glGetError",nglGetError);
    MAP("glGetString",nglGetString);
    MAP("glGetIntegerv",nglGetIntegerv);
    MAP("glGetFloatv",nglGetFloatv);
    MAP("glGetBooleanv",nglGetBooleanv);
    MAP("glIsEnabled",nglIsEnabled);
    MAP("glGetVertexAttribiv",nglGetVertexAttribiv);
    MAP("glGetVertexAttribfv",nglGetVertexAttribfv);
    MAP("glGetUniformfv",nglGetUniformfv);
    MAP("glGetUniformiv",nglGetUniformiv);
    MAP("glGetVertexAttribPointerv",nglGetVertexAttribPointerv);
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
    MAP("glGetBufferParameteriv",nglGetBufferParameteriv);
    MAP("glBufferSubData",nglBufferSubData);
    MAP("glActiveTexture",nglActiveTexture);
    MAP("glGenTextures",nglGenTextures);
    MAP("glDeleteTextures",nglDeleteTextures);
    MAP("glBindTexture",nglBindTexture);
    MAP("glTexParameteri",nglTexParameteri);
    MAP("glGetTexParameteriv",nglGetTexParameteriv);
    MAP("glTexImage2D",nglTexImage2D);
    MAP("glTexSubImage2D",nglTexSubImage2D);
    MAP("glGenerateMipmap",nglGenerateMipmap);
    MAP("glEnableVertexAttribArray",nglEnableVertexAttribArray);
    MAP("glDisableVertexAttribArray",nglDisableVertexAttribArray);
    MAP("glVertexAttribPointer",nglVertexAttribPointer);
    MAP("glDrawArrays",nglDrawArrays);
    MAP("glDrawElements",nglDrawElements);
    MAP("glGenVertexArrays",nglGenVertexArrays);
    MAP("glDeleteVertexArrays",nglDeleteVertexArrays);
    MAP("glBindVertexArray",nglBindVertexArray);
    MAP("glVertexAttribDivisor",nglVertexAttribDivisor);
    MAP("glDrawArraysInstanced",nglDrawArraysInstanced);
    MAP("glDrawElementsInstanced",nglDrawElementsInstanced);
    MAP("glGenFramebuffers",nglGenFramebuffers);
    MAP("glDeleteFramebuffers",nglDeleteFramebuffers);
    MAP("glBindFramebuffer",nglBindFramebuffer);
    MAP("glFramebufferTexture2D",nglFramebufferTexture2D);
    MAP("glCheckFramebufferStatus",nglCheckFramebufferStatus);
    MAP("glGenRenderbuffers",nglGenRenderbuffers);
    MAP("glDeleteRenderbuffers",nglDeleteRenderbuffers);
    MAP("glBindRenderbuffer",nglBindRenderbuffer);
    MAP("glRenderbufferStorage",nglRenderbufferStorage);
    MAP("glFramebufferRenderbuffer",nglFramebufferRenderbuffer);
    MAP("glGetFramebufferAttachmentParameteriv",nglGetFramebufferAttachmentParameteriv);
    MAP("glGetRenderbufferParameteriv",nglGetRenderbufferParameteriv);
    MAP("glCreateShader",nglCreateShader);
    MAP("glDeleteShader",nglDeleteShader);
    MAP("glShaderSource",nglShaderSource);
    MAP("glCompileShader",nglCompileShader);
    MAP("glGetShaderiv",nglGetShaderiv);
    MAP("glGetShaderInfoLog",nglGetShaderInfoLog);
    MAP("glCreateProgram",nglCreateProgram);
    MAP("glDeleteProgram",nglDeleteProgram);
    MAP("glAttachShader",nglAttachShader);
    MAP("glBindAttribLocation",nglBindAttribLocation);
    MAP("glLinkProgram",nglLinkProgram);
    MAP("glGetProgramiv",nglGetProgramiv);
    MAP("glGetProgramInfoLog",nglGetProgramInfoLog);
    MAP("glUseProgram",nglUseProgram);
    MAP("glGetUniformLocation",nglGetUniformLocation);
    MAP("glGetAttribLocation",nglGetAttribLocation);
    MAP("glUniform1i",nglUniform1i);
    MAP("glUniform1f",nglUniform1f);
    MAP("glUniform2f",nglUniform2f);
    MAP("glUniform3f",nglUniform3f);
    MAP("glUniform4f",nglUniform4f);
    MAP("glUniform2i",nglUniform2i);
    MAP("glUniform3i",nglUniform3i);
    MAP("glUniform4i",nglUniform4i);
    MAP("glUniformMatrix2fv",nglUniformMatrix2fv);
    MAP("glUniformMatrix3fv",nglUniformMatrix3fv);
    MAP("glUniformMatrix4fv",nglUniformMatrix4fv);
#undef MAP
    return nullptr;
}
