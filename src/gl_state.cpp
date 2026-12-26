#include "nanogl/gl_state.h"

#include <algorithm>

namespace nanogl {

GLState::GLState(std::uint32_t texture_units)
    : texture_bindings_(std::max<std::uint32_t>(texture_units, 1u), 0u),
      texture_known_(std::max<std::uint32_t>(texture_units, 1u), false) {}

bool GLState::set_program(std::uint32_t v) noexcept {
    if (known(Program) && program_ == v) return false;
    program_ = v; mark(Program); return true;
}
bool GLState::set_array_buffer(std::uint32_t v) noexcept {
    if (known(ArrayBuffer) && array_buffer_ == v) return false;
    array_buffer_ = v; mark(ArrayBuffer); return true;
}
bool GLState::set_element_array_buffer(std::uint32_t v) noexcept {
    if (known(ElementBuffer) && element_array_buffer_ == v) return false;
    element_array_buffer_ = v; mark(ElementBuffer); return true;
}
bool GLState::set_active_texture(std::uint32_t v) noexcept {
    if (v >= texture_bindings_.size()) return false;
    if (known(ActiveTexture) && active_texture_ == v) return false;
    active_texture_ = v; mark(ActiveTexture); return true;
}
bool GLState::set_texture_binding(std::uint32_t unit, std::uint32_t v) noexcept {
    if (unit >= texture_bindings_.size()) return false;
    if (texture_known_[unit] && texture_bindings_[unit] == v) return false;
    texture_bindings_[unit] = v; texture_known_[unit] = true; return true;
}
bool GLState::set_viewport(Rect v) noexcept {
    if (known(Viewport) && viewport_ == v) return false;
    viewport_ = v; mark(Viewport); return true;
}
bool GLState::set_scissor(Rect v) noexcept {
    if (known(Scissor) && scissor_ == v) return false;
    scissor_ = v; mark(Scissor); return true;
}
bool GLState::set_blend_enabled(bool v) noexcept {
    if (known(BlendEnabled) && blend_enabled_ == v) return false;
    blend_enabled_ = v; mark(BlendEnabled); return true;
}
bool GLState::set_depth_test(bool v) noexcept {
    if (known(DepthTest) && depth_test_ == v) return false;
    depth_test_ = v; mark(DepthTest); return true;
}
bool GLState::set_cull_face(bool v) noexcept {
    if (known(CullFace) && cull_face_ == v) return false;
    cull_face_ = v; mark(CullFace); return true;
}
bool GLState::set_blend_factors(std::uint32_t sr, std::uint32_t dr,
                                std::uint32_t sa, std::uint32_t da) noexcept {
    const std::array<std::uint32_t, 4> v{{sr, dr, sa, da}};
    if (known(BlendFactors) && blend_factors_ == v) return false;
    blend_factors_ = v; mark(BlendFactors); return true;
}
void GLState::invalidate() noexcept {
    known_mask_ = 0;
    std::fill(texture_known_.begin(), texture_known_.end(), false);
}
std::uint32_t GLState::texture_binding(std::uint32_t unit) const noexcept {
    return unit < texture_bindings_.size() && texture_known_[unit] ? texture_bindings_[unit] : 0u;
}
bool GLState::valid() const noexcept {
    constexpr std::uint32_t all = Program | ArrayBuffer | ElementBuffer | ActiveTexture |
        Viewport | Scissor | BlendEnabled | DepthTest | CullFace | BlendFactors;
    return known_mask_ == all &&
        std::all_of(texture_known_.begin(), texture_known_.end(), [](bool v) { return v; });
}

} // namespace nanogl
