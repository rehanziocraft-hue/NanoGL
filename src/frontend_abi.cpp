#include "nanogl/frontend_abi.h"
#include "nanogl/gl_state.h"
#include "nanogl/object_registry.h"
#include <new>
#include <array>
#include <cstddef>
#include <thread>
#include <unordered_map>
#include <limits>

struct UniformLocationRecord { uint32_t program; int32_t native_location; };

struct NanoGLContext {
    explicit NanoGLContext(uint32_t units)
        : state(units), owner(std::this_thread::get_id()) {}
    nanogl::GLState state;
    nanogl::ObjectRegistry objects;
    const std::thread::id owner;
    std::array<bool, 7> error_pending{{false, false, false, false, false, false, false}};
    std::array<uint32_t, 7> error_queue{{0, 0, 0, 0, 0, 0, 0}};
    uint32_t error_head{0};
    uint32_t error_count{0};
    std::unordered_map<int32_t, UniformLocationRecord> uniform_locations;
    int32_t next_uniform_token{1};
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
        context->state.reset_context();
        context->objects.clear_context();
        context->error_pending.fill(false);
        context->error_head = 0;
        context->error_count = 0;
        context->uniform_locations.clear();
    }
}
namespace {
int error_index(uint32_t error) {
    switch (error) {
        case 0x0500u: return 0;
        case 0x0501u: return 1;
        case 0x0502u: return 2;
        case 0x0503u: return 3;
        case 0x0504u: return 4;
        case 0x0505u: return 5;
        case 0x0506u: return 6;
        default: return -1;
    }
}
}
extern "C" int32_t nanogl_context_record_error(NanoGLContext* context, uint32_t error) {
    if (!valid(context)) return -1;
    const int index = error_index(error);
    if (index < 0) return -1;
    if (context->error_pending[static_cast<size_t>(index)]) return 0;
    if (context->error_count >= context->error_queue.size()) return 0;
    const uint32_t tail = (context->error_head + context->error_count) %
                          static_cast<uint32_t>(context->error_queue.size());
    context->error_queue[tail] = error;
    context->error_pending[static_cast<size_t>(index)] = true;
    ++context->error_count;
    return 1;
}
extern "C" uint32_t nanogl_context_get_error(NanoGLContext* context) {
    if (!valid(context) || context->error_count == 0) return 0;
    const uint32_t error = context->error_queue[context->error_head];
    context->error_head = (context->error_head + 1u) %
                          static_cast<uint32_t>(context->error_queue.size());
    --context->error_count;
    const int index = error_index(error);
    if (index >= 0) context->error_pending[static_cast<size_t>(index)] = false;
    return error;
}
extern "C" int32_t nanogl_context_uniform_location_register(NanoGLContext* c,uint32_t program,int32_t native){if(!valid(c)||program==0||native<0)return -1;if(c->next_uniform_token<=0||c->next_uniform_token==std::numeric_limits<int32_t>::max())return -1;const int32_t token=c->next_uniform_token++;try{c->uniform_locations.emplace(token,UniformLocationRecord{program,native});}catch(...){return -1;}return token;}
extern "C" int32_t nanogl_context_uniform_location_resolve(NanoGLContext* c,int32_t token,uint32_t active,int32_t* native){if(!valid(c)||!native)return 0;if(token==-1){*native=-1;return 1;}const auto it=c->uniform_locations.find(token);if(it==c->uniform_locations.end()||it->second.program!=active)return 0;*native=it->second.native_location;return 1;}
extern "C" void nanogl_context_invalidate_program_uniforms(NanoGLContext* c,uint32_t program){if(!valid(c))return;for(auto it=c->uniform_locations.begin();it!=c->uniform_locations.end();){if(it->second.program==program)it=c->uniform_locations.erase(it);else ++it;}}
extern "C" void nanogl_context_clear_errors(NanoGLContext* context) {
    if (!valid(context)) return;
    context->error_pending.fill(false);
    context->error_head = 0;
    context->error_count = 0;
}

extern "C" int32_t nanogl_state_get_program(NanoGLContext* c,uint32_t* out){if(!valid(c)||!out)return -1;return c->state.get_program(out)?1:0;}

#define STATE_CALL(function, expression) \
extern "C" int32_t function(NanoGLContext* context, uint32_t value) { \
    return valid(context) ? changed(expression) : -1; \
}
STATE_CALL(nanogl_state_use_program, context->state.set_program(value))
STATE_CALL(nanogl_state_bind_framebuffer, context->state.set_framebuffer(value))
STATE_CALL(nanogl_state_bind_renderbuffer, context->state.set_renderbuffer(value))
STATE_CALL(nanogl_state_bind_array_buffer, context->state.set_array_buffer(value))
#undef STATE_CALL

extern "C" int32_t nanogl_state_bind_vertex_array(NanoGLContext* context, uint32_t value) {
    if (!valid(context)) return -1;
    try { return changed(context->state.set_vertex_array(value)); }
    catch (...) { return -1; }
}
extern "C" int32_t nanogl_state_vertex_attrib_enabled(NanoGLContext* c,uint32_t i,int32_t v){if(!valid(c)||(v!=0&&v!=1))return -1;try{return changed(c->state.set_vertex_attrib_enabled(i,v!=0));}catch(...){return -1;}}
extern "C" int32_t nanogl_state_vertex_attrib_pointer(NanoGLContext* c,uint32_t i,int32_t size,uint32_t type,int32_t normalized,int32_t stride,uint32_t buffer,uint64_t offset){if(!valid(c)||(normalized!=0&&normalized!=1))return -1;try{return changed(c->state.set_vertex_attrib_pointer(i,size,type,normalized!=0,stride,buffer,offset));}catch(...){return -1;}}
extern "C" int32_t nanogl_state_vertex_attrib_divisor(NanoGLContext* c,uint32_t i,uint32_t v){if(!valid(c))return -1;try{return changed(c->state.set_vertex_attrib_divisor(i,v));}catch(...){return -1;}}
extern "C" int32_t nanogl_state_get_vertex_attrib(NanoGLContext* c,uint32_t i,NanoGLVertexAttribState* out){if(!valid(c)||!out)return -1;nanogl::VertexAttribState a;if(!c->state.get_vertex_attrib(i,&a))return 0;*out={a.enabled?1:0,a.pointer_known?1:0,a.size,a.type,a.normalized?1:0,a.stride,a.array_buffer,a.offset,a.divisor};return 1;}
extern "C" int32_t nanogl_state_bind_element_array_buffer(NanoGLContext* context, uint32_t value) {
    if (!valid(context)) return -1;
    try { return changed(context->state.set_element_array_buffer(value)); }
    catch (...) { return -1; }
}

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
