#include "nanogl/frontend_abi.h"

#include <cassert>
#include <cstdint>
#include <thread>

int main() {
    assert(nanogl_frontend_abi_version() == NANOGL_FRONTEND_ABI_VERSION);
    auto* context = nanogl_context_create(4);
    assert(context);

    assert(nanogl_state_use_program(context, 0) == 1);
    assert(nanogl_state_use_program(context, 0) == 0);
    uint32_t active_program = 99;
    assert(nanogl_state_get_program(context, &active_program) == 1 && active_program == 0);
    assert(nanogl_state_use_program(context, 7) == 1);
    assert(nanogl_state_get_program(context, &active_program) == 1 && active_program == 7);
    const int32_t uniform_token = nanogl_context_uniform_location_register(context, 7, 12);
    assert(uniform_token > 0);
    int32_t native_uniform = -1;
    assert(nanogl_context_uniform_location_resolve(context, uniform_token, 7, &native_uniform) == 1 && native_uniform == 12);
    assert(nanogl_context_uniform_location_resolve(context, uniform_token, 8, &native_uniform) == 0);
    nanogl_context_invalidate_program_uniforms(context, 7);
    assert(nanogl_context_uniform_location_resolve(context, uniform_token, 7, &native_uniform) == 0);
    assert(nanogl_state_use_program(context, 0) == 1);
    assert(nanogl_state_bind_vertex_array(context, 1) == 1);
    assert(nanogl_state_bind_vertex_array(context, 1) == 0);
    assert(nanogl_state_vertex_attrib_enabled(context, 2, 1) == 1);
    assert(nanogl_state_vertex_attrib_pointer(context, 2, 3, 0x1406u, 1, 24, 11, 16) == 1);
    assert(nanogl_state_vertex_attrib_divisor(context, 2, 3) == 1);
    NanoGLVertexAttribState attrib{};
    assert(nanogl_state_get_vertex_attrib(context, 2, &attrib) == 1);
    assert(attrib.enabled == 1 && attrib.pointer_known == 1 && attrib.size == 3);
    assert(attrib.type == 0x1406u && attrib.normalized == 1 && attrib.stride == 24);
    assert(attrib.array_buffer == 11 && attrib.offset == 16 && attrib.divisor == 3);
    assert(nanogl_state_bind_vertex_array(context, 2) == 1);
    assert(nanogl_state_get_vertex_attrib(context, 2, &attrib) == 0);
    assert(nanogl_state_vertex_attrib_enabled(context, 2, 0) == 1);
    assert(nanogl_state_vertex_attrib_enabled(context, 2, 0) == 0);
    assert(nanogl_state_vertex_attrib_divisor(context, 2, 0) == 1);
    assert(nanogl_state_vertex_attrib_divisor(context, 2, 0) == 0);
    assert(nanogl_state_bind_vertex_array(context, 1) == 1);
    assert(nanogl_state_get_vertex_attrib(context, 2, &attrib) == 1 && attrib.enabled == 1);
    assert(nanogl_state_vertex_attrib_enabled(context, 2, 1) == 0);
    assert(nanogl_state_vertex_attrib_pointer(context, 2, 3, 0x1406u, 1, 24, 11, 16) == 0);
    nanogl_context_invalidate_state(context);
    assert(nanogl_state_get_vertex_attrib(context, 2, &attrib) == 1);
    assert(attrib.enabled == 1 && attrib.pointer_known == 1 && attrib.divisor == 3);
    assert(nanogl_state_bind_framebuffer(context, 2) == 1);
    assert(nanogl_state_bind_renderbuffer(context, 3) == 1);
    assert(nanogl_state_active_texture(context, 4) == -1);
    assert(nanogl_state_viewport(context, 0, 0, -1, 10) == -1);
    assert(nanogl_context_get_error(context) == 0);
    assert(nanogl_context_record_error(context, 0x0500u) == 1);
    assert(nanogl_context_record_error(context, 0x0500u) == 0);
    assert(nanogl_context_record_error(context, 0x0501u) == 1);
    assert(nanogl_context_record_error(context, 0x0503u) == 1);
    assert(nanogl_context_record_error(context, 0x0504u) == 1);
    assert(nanogl_context_get_error(context) == 0x0500u);
    assert(nanogl_context_record_error(context, 0x0500u) == 1);
    assert(nanogl_context_get_error(context) == 0x0501u);
    assert(nanogl_context_get_error(context) == 0x0503u);
    assert(nanogl_context_get_error(context) == 0x0504u);
    assert(nanogl_context_get_error(context) == 0x0500u);
    assert(nanogl_context_record_error(context, 0x0502u) == 1);
    nanogl_context_clear_errors(context);
    assert(nanogl_context_get_error(context) == 0);
    const uint32_t all_gl_errors[] = {0x0500u, 0x0501u, 0x0502u, 0x0503u, 0x0504u, 0x0505u, 0x0506u};
    for (uint32_t error : all_gl_errors) assert(nanogl_context_record_error(context, error) == 1);
    assert(nanogl_context_record_error(context, 0x0500u) == 0);
    for (uint32_t error : all_gl_errors) assert(nanogl_context_get_error(context) == error);
    assert(nanogl_context_get_error(context) == 0);

    int32_t cross_thread_result = 0;
    std::thread wrong_thread([&] {
        cross_thread_result = nanogl_state_use_program(context, 7);
    });
    wrong_thread.join();
    assert(cross_thread_result == -1);

    uint32_t frontend = 0;
    uint32_t backend = 0;
    assert(nanogl_object_register(context, NANOGL_OBJECT_VERTEX_ARRAY, 77, &frontend) == 1);
    assert(frontend != 77);
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_VERTEX_ARRAY, frontend, &backend) == 1);
    assert(backend == 77);
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_BUFFER, frontend, &backend) == 0);
    assert(nanogl_object_delete(context, NANOGL_OBJECT_VERTEX_ARRAY, frontend) == 1);
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_VERTEX_ARRAY, frontend, &backend) == 0);

    assert(nanogl_object_register(context, NANOGL_OBJECT_TEXTURE, 91, &frontend) == 1);
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_TEXTURE, frontend, &backend) == 1);
    assert(backend == 91);

    nanogl_context_on_context_lost(context);
    assert(nanogl_state_get_vertex_attrib(context, 2, &attrib) == 0);
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_TEXTURE, frontend, &backend) == 0);
    nanogl_context_destroy(context);
}
