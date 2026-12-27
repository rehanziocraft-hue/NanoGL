#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>
#include <cstdint>
#include <limits>

namespace {
bool valid(const NanoGLGLESDispatch* g) {
    return g && g->struct_size >= sizeof(NanoGLGLESDispatch) &&
           g->abi_version == NANOGL_GLES_DISPATCH_ABI_VERSION;
}
bool resolve(NanoGLContext* c, NanoGLObjectKind kind, uint32_t name, GLuint* out) {
    if (!c || !out) return false;
    if (name == 0) { *out = 0; return true; }
    uint32_t native = 0;
    if (nanogl_object_resolve(c, kind, name, &native) != 1) return false;
    *out = static_cast<GLuint>(native);
    return true;
}
bool texture_target(GLenum target) {
    return target == GL_TEXTURE_2D;
}
bool index_type(GLenum type, uint32_t* alignment) {
    if (type == GL_UNSIGNED_BYTE) { *alignment = 1; return true; }
    if (type == GL_UNSIGNED_SHORT) { *alignment = 2; return true; }
#ifdef GL_UNSIGNED_INT
    if (type == GL_UNSIGNED_INT) { *alignment = 4; return true; }
#endif
    return false;
}
}

extern "C" int32_t nanogl_gles_texture_sub_image_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit,
    uint32_t texture, int32_t level, int32_t x, int32_t y,
    int32_t width, int32_t height, uint32_t format, uint32_t type,
    const void* pixels) {
    if (!valid(g) || !g->TexSubImage2D || level < 0 || x < 0 || y < 0 ||
        width < 0 || height < 0 ||
        nanogl_gles_bind_texture_2d(c, g, unit, texture) < 0) return 0;
    g->TexSubImage2D(GL_TEXTURE_2D, level, x, y, width, height,
                     format, type, pixels);
    return 1;
}

extern "C" int32_t nanogl_gles_generate_mipmap_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit,
    uint32_t texture) {
    if (!valid(g) || !g->GenerateMipmap ||
        nanogl_gles_bind_texture_2d(c, g, unit, texture) < 0) return 0;
    g->GenerateMipmap(GL_TEXTURE_2D);
    return 1;
}

extern "C" int32_t nanogl_gles_vertex_attrib_array(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t index,
    int32_t enabled) {
    if (!c || !valid(g) || !g->GetIntegerv || (enabled != 0 && enabled != 1) ||
        (enabled ? !g->EnableVertexAttribArray : !g->DisableVertexAttribArray))
        return 0;
    GLint max_attributes = 0;
    g->GetIntegerv(GL_MAX_VERTEX_ATTRIBS, &max_attributes);
    if (max_attributes <= 0 || index >= static_cast<uint32_t>(max_attributes))
        return 0;
    const int32_t changed = nanogl_state_vertex_attrib_enabled(c, index, enabled);
    if (changed < 0) return 0;
    if (changed > 0) (enabled ? g->EnableVertexAttribArray : g->DisableVertexAttribArray)(index);
    return 1;
}

extern "C" int32_t nanogl_gles_vertex_attrib_pointer(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t index,
    int32_t size, uint32_t type, int32_t normalized, int32_t stride,
    uint32_t array_buffer, uint64_t offset) {
    if (!c || !valid(g) || !g->GetIntegerv || !g->VertexAttribPointer ||
        (size < 1 || size > 4) || (normalized != 0 && normalized != 1) ||
        stride < 0 || offset > static_cast<uint64_t>(
            std::numeric_limits<uintptr_t>::max()) ||
        array_buffer == 0 ||
        nanogl_gles_bind_buffer(c, g, GL_ARRAY_BUFFER, array_buffer) < 0)
        return 0;
    GLint max_attributes = 0;
    g->GetIntegerv(GL_MAX_VERTEX_ATTRIBS, &max_attributes);
    if (max_attributes <= 0 || index >= static_cast<uint32_t>(max_attributes))
        return 0;
    const void* pointer = reinterpret_cast<const void*>(
        static_cast<uintptr_t>(offset));
    const int32_t changed = nanogl_state_vertex_attrib_pointer(
        c, index, size, type, normalized, stride, array_buffer, offset);
    if (changed < 0) return 0;
    if (changed > 0) g->VertexAttribPointer(index, size, type,
        normalized ? GL_TRUE : GL_FALSE, stride, pointer);
    return 1;
}

extern "C" int32_t nanogl_gles_draw_arrays(
    const NanoGLGLESDispatch* g, uint32_t mode, int32_t first,
    int32_t count) {
    if (!valid(g) || !g->DrawArrays || first < 0 || count < 0) return 0;
    g->DrawArrays(mode, first, count);
    return 1;
}

extern "C" int32_t nanogl_gles_draw_elements(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t mode,
    int32_t count, uint32_t type, uint32_t element_buffer,
    uint64_t offset) {
    uint32_t alignment = 0;
    if (!valid(g) || !g->DrawElements || count < 0 ||
        element_buffer == 0 || !index_type(type, &alignment) ||
        offset % alignment != 0 ||
        offset > static_cast<uint64_t>(std::numeric_limits<uintptr_t>::max()) ||
        nanogl_gles_bind_buffer(c, g, GL_ELEMENT_ARRAY_BUFFER,
                                element_buffer) < 0) return 0;
    const void* indices = reinterpret_cast<const void*>(
        static_cast<uintptr_t>(offset));
    g->DrawElements(mode, count, type, indices);
    return 1;
}

extern "C" int32_t nanogl_gles_framebuffer_texture_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t framebuffer,
    uint32_t attachment, uint32_t textarget, uint32_t texture, int32_t level) {
    GLuint native_fbo = 0, native_texture = 0;
    if (!valid(g) || !g->FramebufferTexture2D || level < 0 ||
        !texture_target(textarget) ||
        !resolve(c, NANOGL_OBJECT_FRAMEBUFFER, framebuffer, &native_fbo) ||
        !resolve(c, NANOGL_OBJECT_TEXTURE, texture, &native_texture) ||
        nanogl_gles_bind_framebuffer(c, g, framebuffer) < 0) return 0;
    g->FramebufferTexture2D(GL_FRAMEBUFFER, attachment, textarget,
                            native_texture, level);
    return 1;
}

extern "C" int32_t nanogl_gles_framebuffer_renderbuffer(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t framebuffer,
    uint32_t attachment, uint32_t renderbuffer) {
    GLuint native_fbo = 0, native_renderbuffer = 0;
    if (!valid(g) || !g->FramebufferRenderbuffer ||
        !resolve(c, NANOGL_OBJECT_FRAMEBUFFER, framebuffer, &native_fbo) ||
        !resolve(c, NANOGL_OBJECT_RENDERBUFFER, renderbuffer, &native_renderbuffer) ||
        nanogl_gles_bind_framebuffer(c, g, framebuffer) < 0) return 0;
    g->FramebufferRenderbuffer(GL_FRAMEBUFFER, attachment, GL_RENDERBUFFER,
                               native_renderbuffer);
    return 1;
}

extern "C" uint32_t nanogl_gles_check_framebuffer_status(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t framebuffer) {
    GLuint native_fbo = 0;
    if (!valid(g) || !g->CheckFramebufferStatus ||
        !resolve(c, NANOGL_OBJECT_FRAMEBUFFER, framebuffer, &native_fbo) ||
        nanogl_gles_bind_framebuffer(c, g, framebuffer) < 0) return 0;
    return g->CheckFramebufferStatus(GL_FRAMEBUFFER);
}

extern "C" int32_t nanogl_gles_renderbuffer_storage(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t renderbuffer,
    uint32_t internal_format, int32_t width, int32_t height) {
    GLuint native = 0;
    if (!valid(g) || !g->RenderbufferStorage || width < 0 || height < 0 ||
        !resolve(c, NANOGL_OBJECT_RENDERBUFFER, renderbuffer, &native) ||
        renderbuffer == 0 ||
        nanogl_gles_bind_renderbuffer(c, g, renderbuffer) < 0) return 0;
    g->RenderbufferStorage(GL_RENDERBUFFER, internal_format, width, height);
    return 1;
}

extern "C" int32_t nanogl_gles_draw_arrays_instanced(
    const NanoGLGLESDispatch* g, uint32_t mode, int32_t first,
    int32_t count, int32_t instances) {
    if (!valid(g) || !g->DrawArraysInstanced || first < 0 ||
        count < 0 || instances < 0) return 0;
    g->DrawArraysInstanced(mode, first, count, instances);
    return 1;
}

extern "C" int32_t nanogl_gles_draw_elements_instanced(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t mode,
    int32_t count, uint32_t type, uint32_t element_buffer,
    uint64_t offset, int32_t instances) {
    uint32_t alignment = 0;
    if (!valid(g) || !g->DrawElementsInstanced || count < 0 ||
        instances < 0 || element_buffer == 0 ||
        !index_type(type, &alignment) || offset % alignment != 0 ||
        offset > static_cast<uint64_t>(std::numeric_limits<uintptr_t>::max()) ||
        nanogl_gles_bind_buffer(c, g, GL_ELEMENT_ARRAY_BUFFER,
                                element_buffer) < 0) return 0;
    const void* indices = reinterpret_cast<const void*>(
        static_cast<uintptr_t>(offset));
    g->DrawElementsInstanced(mode, count, type, indices, instances);
    return 1;
}

extern "C" int32_t nanogl_gles_vertex_attrib_divisor(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t index,
    uint32_t divisor) {
    if (!c || !valid(g) || !g->GetIntegerv || !g->VertexAttribDivisor)
        return 0;
    GLint max_attributes = 0;
    g->GetIntegerv(GL_MAX_VERTEX_ATTRIBS, &max_attributes);
    if (max_attributes <= 0 || index >= static_cast<uint32_t>(max_attributes))
        return 0;
    const int32_t changed = nanogl_state_vertex_attrib_divisor(c, index, divisor);
    if (changed < 0) return 0;
    if (changed > 0) g->VertexAttribDivisor(index, divisor);
    return 1;
}
