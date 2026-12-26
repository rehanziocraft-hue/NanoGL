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
