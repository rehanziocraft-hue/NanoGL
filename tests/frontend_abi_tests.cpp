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
    assert(nanogl_state_bind_vertex_array(context, 1) == 1);
    assert(nanogl_state_bind_vertex_array(context, 1) == 0);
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
    assert(nanogl_context_get_error(context) == 0x0500u);
    assert(nanogl_context_get_error(context) == 0x0503u);
    assert(nanogl_context_get_error(context) == 0x0504u);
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
    assert(nanogl_object_resolve(context, NANOGL_OBJECT_TEXTURE, frontend, &backend) == 0);
    nanogl_context_destroy(context);
}
