#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>
#include <limits>
#include <cstdint>

namespace {
bool valid(const NanoGLGLESDispatch* g) {
    return g && g->struct_size >= sizeof(NanoGLGLESDispatch) &&
           g->abi_version == NANOGL_GLES_DISPATCH_ABI_VERSION;
}
bool resolve_buffer(NanoGLContext* c, uint32_t name, GLuint* native) {
    if (!c || !native || name == 0) return false;
    uint32_t backend = 0;
    if (nanogl_object_resolve(c, NANOGL_OBJECT_BUFFER, name, &backend) != 1)
        return false;
    *native = static_cast<GLuint>(backend);
    return true;
}
bool resolve_texture(NanoGLContext* c, uint32_t name, GLuint* native) {
    if (!c || !native || name == 0) return false;
    uint32_t backend = 0;
    if (nanogl_object_resolve(c, NANOGL_OBJECT_TEXTURE, name, &backend) != 1)
        return false;
    *native = static_cast<GLuint>(backend);
    return true;
}
bool buffer_target(GLenum target) {
    return target == GL_ARRAY_BUFFER || target == GL_ELEMENT_ARRAY_BUFFER;
}
bool bind_texture(NanoGLContext* c, const NanoGLGLESDispatch* g,
                  uint32_t unit, uint32_t name, GLuint* native) {
    if (!valid(g) || !g->ActiveTexture || !g->BindTexture ||
        !resolve_texture(c, name, native) || unit > 255) return false;
    return nanogl_gles_bind_texture_2d(c, g, unit, name) >= 0;
}
}

extern "C" int32_t nanogl_gles_buffer_data(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t target,
    uint32_t buffer, int64_t size, const void* data, uint32_t usage) {
    GLuint native = 0;
    if (!valid(g) || !g->BindBuffer || !g->BufferData || !buffer_target(target) ||
        size < 0 || static_cast<uint64_t>(size) >
            static_cast<uint64_t>(std::numeric_limits<GLsizeiptr>::max()) ||
        !resolve_buffer(c, buffer, &native)) return 0;
    if (nanogl_gles_bind_buffer(c, g, target, buffer) < 0) return 0;
    g->BufferData(target, static_cast<GLsizeiptr>(size), data, usage);
    return 1;
}

extern "C" int32_t nanogl_gles_buffer_sub_data(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t target,
    uint32_t buffer, int64_t offset, int64_t size, const void* data) {
    GLuint native = 0;
    if (!valid(g) || !g->BindBuffer || !g->BufferSubData || !buffer_target(target) ||
        offset < 0 || size < 0 || (size > 0 && !data) ||
        static_cast<uint64_t>(offset) >
            static_cast<uint64_t>(std::numeric_limits<GLintptr>::max()) ||
        static_cast<uint64_t>(size) >
            static_cast<uint64_t>(std::numeric_limits<GLsizeiptr>::max()) ||
        !resolve_buffer(c, buffer, &native)) return 0;
    if (nanogl_gles_bind_buffer(c, g, target, buffer) < 0) return 0;
    g->BufferSubData(target, static_cast<GLintptr>(offset),
                     static_cast<GLsizeiptr>(size), data);
    return 1;
}

extern "C" int32_t nanogl_gles_texture_parameter_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit,
    uint32_t texture, uint32_t pname, int32_t value) {
    GLuint native = 0;
    if (!valid(g) || !g->TexParameteri ||
        !bind_texture(c, g, unit, texture, &native)) return 0;
    g->TexParameteri(GL_TEXTURE_2D, pname, value);
    return 1;
}

extern "C" int32_t nanogl_gles_texture_image_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit,
    uint32_t texture, int32_t level, int32_t internal_format,
    int32_t width, int32_t height, int32_t border, uint32_t format,
    uint32_t type, const void* pixels) {
    GLuint native = 0;
    if (!valid(g) || !g->TexImage2D || width < 0 || height < 0 ||
        level < 0 || border != 0 ||
        !bind_texture(c, g, unit, texture, &native)) return 0;
    g->TexImage2D(GL_TEXTURE_2D, level, internal_format, width, height,
                  border, format, type, pixels);
    return 1;
}
