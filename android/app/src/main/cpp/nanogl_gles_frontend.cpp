#include "nanogl/gles_frontend.h"
#include <GLES2/gl2.h>
#include <vector>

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


namespace {
template <typename GenFn, typename DeleteFn>
int32_t generate_objects(NanoGLContext* c, int32_t count, uint32_t* output,
                         NanoGLObjectKind kind, GenFn gen, DeleteFn del) {
    if (!c || count < 0 || count > 4096 || (count > 0 && !output) || !gen || !del) return 0;
    if (count == 0) return 1;
    std::vector<GLuint> native(static_cast<size_t>(count), 0);
    gen(count, native.data());
    std::vector<uint32_t> virtual_names(static_cast<size_t>(count), 0);
    for (int32_t i = 0; i < count; ++i) {
        if (native[static_cast<size_t>(i)] == 0) continue;
        if (nanogl_object_register(c, kind, native[static_cast<size_t>(i)],
                                   &virtual_names[static_cast<size_t>(i)]) != 1) {
            for (int32_t j = 0; j < i; ++j)
                if (virtual_names[static_cast<size_t>(j)] != 0)
                    nanogl_object_delete(c, kind, virtual_names[static_cast<size_t>(j)]);
            del(count, native.data());
            return 0;
        }
    }
    for (int32_t i = 0; i < count; ++i)
        output[static_cast<size_t>(i)] = virtual_names[static_cast<size_t>(i)];
    return 1;
}

template <typename DeleteFn>
int32_t delete_objects(NanoGLContext* c, int32_t count, const uint32_t* names,
                       NanoGLObjectKind kind, DeleteFn del) {
    if (!c || count < 0 || count > 4096 || (count > 0 && !names) || !del) return 0;
    if (count == 0) return 1;
    std::vector<GLuint> native(static_cast<size_t>(count), 0);
    for (int32_t i = 0; i < count; ++i) {
        if (names[i] == 0) continue;
        if (nanogl_object_resolve(c, kind, names[i],
                                  &native[static_cast<size_t>(i)]) != 1) return 0;
    }
    del(count, native.data());
    for (int32_t i = 0; i < count; ++i)
        if (names[i] != 0) nanogl_object_delete(c, kind, names[i]);
    nanogl_context_invalidate_state(c);
    return 1;
}

int32_t register_created(NanoGLContext* c, NanoGLObjectKind kind, GLuint native) {
    if (!c || native == 0) return 0;
    uint32_t frontend = 0;
    if (nanogl_object_register(c, kind, native, &frontend) != 1) return 0;
    return static_cast<int32_t>(frontend);
}
}

extern "C" int32_t nanogl_gles_gen_buffers(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, uint32_t* out) {
    if (!valid(g) || !g->GenBuffers) return 0;
    return generate_objects(c, n, out, NANOGL_OBJECT_BUFFER, g->GenBuffers, g->DeleteBuffers);
}
extern "C" int32_t nanogl_gles_delete_buffers(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, const uint32_t* names) {
    if (!valid(g) || !g->DeleteBuffers) return 0;
    return delete_objects(c, n, names, NANOGL_OBJECT_BUFFER, g->DeleteBuffers);
}
extern "C" int32_t nanogl_gles_gen_textures(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, uint32_t* out) {
    if (!valid(g) || !g->GenTextures) return 0;
    return generate_objects(c, n, out, NANOGL_OBJECT_TEXTURE, g->GenTextures, g->DeleteTextures);
}
extern "C" int32_t nanogl_gles_delete_textures(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, const uint32_t* names) {
    if (!valid(g) || !g->DeleteTextures) return 0;
    return delete_objects(c, n, names, NANOGL_OBJECT_TEXTURE, g->DeleteTextures);
}
extern "C" int32_t nanogl_gles_create_shader(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t type) {
    if (!c || !valid(g) || !g->CreateShader) return 0;
    const GLuint native = g->CreateShader(type);
    const int32_t frontend = register_created(c, NANOGL_OBJECT_SHADER, native);
    if (frontend == 0 && native && g->DeleteShader) g->DeleteShader(native);
    return frontend;
}
extern "C" int32_t nanogl_gles_delete_shader(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t name) {
    if (!c || !valid(g) || !g->DeleteShader) return 0;
    if (name == 0) return 1; // OpenGL deletion of name zero is a no-op.
    uint32_t native = 0;
    if (nanogl_object_resolve(c, NANOGL_OBJECT_SHADER, name, &native) != 1) return 0;
    g->DeleteShader(native);
    nanogl_object_delete(c, NANOGL_OBJECT_SHADER, name);
    return 1;
}
extern "C" int32_t nanogl_gles_create_program(
    NanoGLContext* c, const NanoGLGLESDispatch* g) {
    if (!c || !valid(g) || !g->CreateProgram) return 0;
    const GLuint native = g->CreateProgram();
    const int32_t frontend = register_created(c, NANOGL_OBJECT_PROGRAM, native);
    if (frontend == 0 && native && g->DeleteProgram) g->DeleteProgram(native);
    return frontend;
}
extern "C" int32_t nanogl_gles_delete_program(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t name) {
    if (!c || !valid(g) || !g->DeleteProgram) return 0;
    if (name == 0) return 1; // OpenGL deletion of name zero is a no-op.
    uint32_t native = 0;
    if (nanogl_object_resolve(c, NANOGL_OBJECT_PROGRAM, name, &native) != 1) return 0;
    g->DeleteProgram(native);
    nanogl_context_invalidate_program_uniforms(c, name);
    nanogl_object_delete(c, NANOGL_OBJECT_PROGRAM, name);
    nanogl_context_invalidate_state(c);
    return 1;
}

#define NANOGL_DEFINE_OBJECT_GROUP(label, kind, gen_member, delete_member) \
extern "C" int32_t nanogl_gles_gen_##label(NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, uint32_t* out) { \
    if (!valid(g) || !g->gen_member) return 0; \
    return generate_objects(c, n, out, kind, g->gen_member, g->delete_member); \
} \
extern "C" int32_t nanogl_gles_delete_##label(NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t n, const uint32_t* names) { \
    if (!valid(g) || !g->delete_member) return 0; \
    return delete_objects(c, n, names, kind, g->delete_member); \
}
NANOGL_DEFINE_OBJECT_GROUP(vertex_arrays, NANOGL_OBJECT_VERTEX_ARRAY, GenVertexArrays, DeleteVertexArrays)
NANOGL_DEFINE_OBJECT_GROUP(framebuffers, NANOGL_OBJECT_FRAMEBUFFER, GenFramebuffers, DeleteFramebuffers)
NANOGL_DEFINE_OBJECT_GROUP(renderbuffers, NANOGL_OBJECT_RENDERBUFFER, GenRenderbuffers, DeleteRenderbuffers)
#undef NANOGL_DEFINE_OBJECT_GROUP
