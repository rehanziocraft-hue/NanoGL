#include "nanogl/gl_state.h"

#include <cassert>

// Native regression coverage for the context-local GL state cache.

int main() {
    nanogl::GLState state(4);
    assert(!state.valid());
    assert(state.set_program(7));
    assert(!state.set_program(7));
    assert(state.set_array_buffer(11));
    assert(state.set_element_array_buffer(12));
    assert(state.set_active_texture(2));
    assert(!state.set_active_texture(9));
    assert(state.set_texture_binding(2, 21));
    assert(state.texture_binding(2) == 21);
    assert(state.set_viewport({0, 0, 800, 600}));
    assert(!state.set_viewport({0, 0, 800, 600}));
    assert(state.set_scissor({10, 10, 200, 100}));
    assert(state.set_blend_enabled(true));
    assert(state.blend_enabled());
    assert(state.set_depth_test(true));
    assert(state.depth_test());
    assert(state.set_cull_face(true));
    assert(state.cull_face());
    assert(state.set_blend_factors(0x0302, 0x0303, 1, 0));
    state.invalidate();
    assert(!state.valid());
    assert(state.set_program(7)); // invalidated cache must refresh
}
