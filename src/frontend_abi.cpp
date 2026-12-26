#include "nanogl/frontend_abi.h"
#include "nanogl/gl_state.h"
#include "nanogl/object_registry.h"
#include <new>
#include <thread>

struct NanoGLContext {
    explicit NanoGLContext(uint32_t units)
        : state(units), owner(std::this_thread::get_id()) {}
    nanogl::GLState state;
    nanogl::ObjectRegistry objects;
    const std::thread::id owner;
};

namespace {
bool valid(const NanoGLContext* context) {
    return context != nullptr && context->owner == std::this_thread::get_id();
}
bool kind_ok(NanoGLObjectKind kind) {
    return kind >= NANOGL_OBJECT_BUFFER && kind <= NANOGL_OBJECT_RENDERBUFFER;
}
nanogl::ObjectKind kind_of(NanoGLObjectKind kind) {
    return static_cast<nanogl::ObjectKind>(static_cast<uint8_t>(kind));
}
int32_t changed(bool value) { return value ? 1 : 0; }
}

extern "C" uint32_t nanogl_frontend_abi_version() {
    return NANOGL_FRONTEND_ABI_VERSION;
}
extern "C" NanoGLContext* nanogl_context_create(uint32_t units) {
    try { return new (std::nothrow) NanoGLContext(units); }
    catch (...) { return nullptr; }
}
extern "C" void nanogl_context_destroy(NanoGLContext* context) {
    if (valid(context)) delete context;
}
extern "C" void nanogl_context_invalidate_state(NanoGLContext* context) {
    if (valid(context)) context->state.invalidate();
}
extern "C" void nanogl_context_on_context_lost(NanoGLContext* context) {
    if (valid(context)) {
        context->state.invalidate();
        context->objects.clear_context();
    }
}

#define STATE_CALL(function, expression) \
extern "C" int32_t function(NanoGLContext* context, uint32_t value) { \
    return valid(context) ? changed(expression) : -1; \
}
STATE_CALL(nanogl_state_use_program, context->state.set_program(value))
STATE_CALL(nanogl_state_bind_vertex_array, context->state.set_vertex_array(value))
STATE_CALL(nanogl_state_bind_framebuffer, context->state.set_framebuffer(value))
STATE_CALL(nanogl_state_bind_renderbuffer, context->state.set_renderbuffer(value))
STATE_CALL(nanogl_state_bind_array_buffer, context->state.set_array_buffer(value))
STATE_CALL(nanogl_state_bind_element_array_buffer, context->state.set_element_array_buffer(value))
#undef STATE_CALL

extern "C" int32_t nanogl_state_active_texture(NanoGLContext* context, uint32_t unit) {
    return !valid(context) || unit >= context->state.texture_unit_count()
        ? -1 : changed(context->state.set_active_texture(unit));
}
extern "C" int32_t nanogl_state_bind_texture(NanoGLContext* context, uint32_t unit, uint32_t texture) {
    return !valid(context) || unit >= context->state.texture_unit_count()
        ? -1 : changed(context->state.set_texture_binding(unit, texture));
}
extern "C" int32_t nanogl_state_viewport(NanoGLContext* context, int32_t x, int32_t y, int32_t width, int32_t height) {
    return !valid(context) || width < 0 || height < 0
        ? -1 : changed(context->state.set_viewport({x, y, width, height}));
}
extern "C" int32_t nanogl_state_scissor(NanoGLContext* context, int32_t x, int32_t y, int32_t width, int32_t height) {
    return !valid(context) || width < 0 || height < 0
        ? -1 : changed(context->state.set_scissor({x, y, width, height}));
}
extern "C" int32_t nanogl_state_blend_enabled(NanoGLContext* context, int32_t enabled) {
    return !valid(context) || (enabled != 0 && enabled != 1)
        ? -1 : changed(context->state.set_blend_enabled(enabled != 0));
}
extern "C" int32_t nanogl_state_depth_test(NanoGLContext* context, int32_t enabled) {
    return !valid(context) || (enabled != 0 && enabled != 1)
        ? -1 : changed(context->state.set_depth_test(enabled != 0));
}
extern "C" int32_t nanogl_state_cull_face(NanoGLContext* context, int32_t enabled) {
    return !valid(context) || (enabled != 0 && enabled != 1)
        ? -1 : changed(context->state.set_cull_face(enabled != 0));
}
extern "C" int32_t nanogl_state_blend_factors(
    NanoGLContext* context, uint32_t src_rgb, uint32_t dst_rgb,
    uint32_t src_alpha, uint32_t dst_alpha) {
    return valid(context)
        ? changed(context->state.set_blend_factors(src_rgb, dst_rgb, src_alpha, dst_alpha))
        : -1;
}
extern "C" int32_t nanogl_object_register(
    NanoGLContext* context, NanoGLObjectKind kind, uint32_t backend, uint32_t* output) {
    if (!valid(context) || !output || !kind_ok(kind) || backend == 0) return 0;
    const auto handle = context->objects.insert(kind_of(kind), backend);
    if (!handle) return 0;
    *output = handle.virtual_name;
    return 1;
}
extern "C" int32_t nanogl_object_resolve(
    NanoGLContext* context, NanoGLObjectKind kind, uint32_t name, uint32_t* output) {
    if (!valid(context) || !output || !kind_ok(kind) || name == 0) return 0;
    return context->objects.resolve(
        {kind_of(kind), name, context->objects.context_generation()}, output) ? 1 : 0;
}
extern "C" int32_t nanogl_object_delete(
    NanoGLContext* context, NanoGLObjectKind kind, uint32_t name) {
    if (!valid(context) || !kind_ok(kind) || name == 0) return 0;
    return context->objects.erase(
        {kind_of(kind), name, context->objects.context_generation()}) ? 1 : 0;
}
