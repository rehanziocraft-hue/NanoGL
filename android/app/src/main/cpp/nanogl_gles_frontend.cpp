#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>

namespace {
bool valid(const NanoGLGLESDispatch* gl) {
    return gl && gl->struct_size >= sizeof(NanoGLGLESDispatch) &&
           gl->abi_version == NANOGL_GLES_DISPATCH_ABI_VERSION;
}

bool resolve_name(NanoGLContext* context, NanoGLObjectKind kind,
                  uint32_t frontend_name, uint32_t* backend_name) {
    if (!context || !backend_name) return false;
    if (frontend_name == 0) {
        *backend_name = 0;
        return true;
    }
    return nanogl_object_resolve(context, kind, frontend_name, backend_name) == 1;
}
}

extern "C" NanoGLContext* nanogl_gles_context_create(const NanoGLGLESDispatch* gl) {
    if (!valid(gl) || !gl->GetIntegerv) return nullptr;
    GLint units = 0;
    gl->GetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &units);
    if (units < 1 || units > 256) return nullptr;
    return nanogl_context_create(static_cast<uint32_t>(units));
}

extern "C" int32_t nanogl_gles_bind_vertex_array(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->BindVertexArray ||
        !resolve_name(c, NANOGL_OBJECT_VERTEX_ARRAY, frontend, &backend)) return -1;
    const int32_t r = nanogl_state_bind_vertex_array(c, frontend);
    if (r > 0) g->BindVertexArray(backend);
    return r;
}

extern "C" int32_t nanogl_gles_bind_framebuffer(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->BindFramebuffer ||
        !resolve_name(c, NANOGL_OBJECT_FRAMEBUFFER, frontend, &backend)) return -1;
    const int32_t r = nanogl_state_bind_framebuffer(c, frontend);
    if (r > 0) g->BindFramebuffer(GL_FRAMEBUFFER, backend);
    return r;
}

extern "C" int32_t nanogl_gles_bind_renderbuffer(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->BindRenderbuffer ||
        !resolve_name(c, NANOGL_OBJECT_RENDERBUFFER, frontend, &backend)) return -1;
    const int32_t r = nanogl_state_bind_renderbuffer(c, frontend);
    if (r > 0) g->BindRenderbuffer(GL_RENDERBUFFER, backend);
    return r;
}

extern "C" int32_t nanogl_gles_use_program(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->UseProgram ||
        !resolve_name(c, NANOGL_OBJECT_PROGRAM, frontend, &backend)) return -1;
    const int32_t r = nanogl_state_use_program(c, frontend);
    if (r > 0) g->UseProgram(backend);
    return r;
}

extern "C" int32_t nanogl_gles_bind_buffer(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t target, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->BindBuffer ||
        !resolve_name(c, NANOGL_OBJECT_BUFFER, frontend, &backend)) return -1;

    int32_t r = -1;
    if (target == GL_ARRAY_BUFFER) r = nanogl_state_bind_array_buffer(c, frontend);
    else if (target == GL_ELEMENT_ARRAY_BUFFER)
        r = nanogl_state_bind_element_array_buffer(c, frontend);
    if (r > 0) g->BindBuffer(target, backend);
    return r;
}

extern "C" int32_t nanogl_gles_active_texture(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit) {
    if (!c || !valid(g) || !g->ActiveTexture || unit > 255) return -1;
    const int32_t r = nanogl_state_active_texture(c, unit);
    if (r > 0) g->ActiveTexture(GL_TEXTURE0 + unit);
    return r;
}

extern "C" int32_t nanogl_gles_bind_texture_2d(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t unit, uint32_t frontend) {
    uint32_t backend = 0;
    if (!c || !valid(g) || !g->ActiveTexture || !g->BindTexture ||
        !resolve_name(c, NANOGL_OBJECT_TEXTURE, frontend, &backend)) return -1;
    const int32_t active = nanogl_gles_active_texture(c, g, unit);
    if (active < 0) return -1;
    const int32_t bound = nanogl_state_bind_texture(c, unit, frontend);
    if (bound < 0) return -1;
    if (bound > 0) g->BindTexture(GL_TEXTURE_2D, backend);
    return (active > 0 || bound > 0) ? 1 : 0;
}

extern "C" int32_t nanogl_gles_viewport(
    NanoGLContext* c, const NanoGLGLESDispatch* g,
    int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!c || !valid(g) || !g->Viewport) return -1;
    const int32_t r = nanogl_state_viewport(c, x, y, w, h);
    if (r > 0) g->Viewport(x, y, w, h);
    return r;
}

extern "C" int32_t nanogl_gles_scissor(
    NanoGLContext* c, const NanoGLGLESDispatch* g,
    int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!c || !valid(g) || !g->Scissor) return -1;
    const int32_t r = nanogl_state_scissor(c, x, y, w, h);
    if (r > 0) g->Scissor(x, y, w, h);
    return r;
}

extern "C" int32_t nanogl_gles_enable_blend(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t enabled) {
    if (!c || !valid(g) || !g->Enable || !g->Disable) return -1;
    const int32_t r = nanogl_state_blend_enabled(c, enabled);
    if (r > 0) (enabled ? g->Enable : g->Disable)(GL_BLEND);
    return r;
}

extern "C" int32_t nanogl_gles_enable_depth_test(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t enabled) {
    if (!c || !valid(g) || !g->Enable || !g->Disable) return -1;
    const int32_t r = nanogl_state_depth_test(c, enabled);
    if (r > 0) (enabled ? g->Enable : g->Disable)(GL_DEPTH_TEST);
    return r;
}

extern "C" int32_t nanogl_gles_enable_cull_face(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t enabled) {
    if (!c || !valid(g) || !g->Enable || !g->Disable) return -1;
    const int32_t r = nanogl_state_cull_face(c, enabled);
    if (r > 0) (enabled ? g->Enable : g->Disable)(GL_CULL_FACE);
    return r;
}

extern "C" int32_t nanogl_gles_blend_func(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t src, uint32_t dst) {
    if (!c || !valid(g) || !g->BlendFunc) return -1;
    const int32_t r = nanogl_state_blend_factors(c, src, dst, src, dst);
    if (r > 0) g->BlendFunc(src, dst);
    return r;
}
