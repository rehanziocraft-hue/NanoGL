#include "nanogl/gl_state.h"

#include <algorithm>

namespace nanogl {

GLState::GLState(std::uint32_t texture_units)
    : texture_bindings_(std::max<std::uint32_t>(texture_units, 1u), 0u) {}

bool GLState::set_program(std::uint32_t value) noexcept {
    if (valid_ && program_ == value) return false;
    program_ = value; valid_ = true; return true;
}
bool GLState::set_array_buffer(std::uint32_t value) noexcept {
    if (valid_ && array_buffer_ == value) return false;
    array_buffer_ = value; valid_ = true; return true;
}
bool GLState::set_element_array_buffer(std::uint32_t value) noexcept {
    if (valid_ && element_array_buffer_ == value) return false;
    element_array_buffer_ = value; valid_ = true; return true;
}
bool GLState::set_active_texture(std::uint32_t unit) noexcept {
    if (unit >= texture_bindings_.size()) return false;
    if (valid_ && active_texture_ == unit) return false;
    active_texture_ = unit; valid_ = true; return true;
}
bool GLState::set_texture_binding(std::uint32_t unit, std::uint32_t texture) noexcept {
    if (unit >= texture_bindings_.size()) return false;
    if (valid_ && texture_bindings_[unit] == texture) return false;
    texture_bindings_[unit] = texture; valid_ = true; return true;
}
bool GLState::set_viewport(Rect value) noexcept {
    if (valid_ && viewport_ == value) return false;
    viewport_ = value; valid_ = true; return true;
}
bool GLState::set_scissor(Rect value) noexcept {
    if (valid_ && scissor_ == value) return false;
    scissor_ = value; valid_ = true; return true;
}
bool GLState::set_blend_enabled(bool value) noexcept {
    if (valid_ && blend_.enabled == value) return false;
    blend_.enabled = value; valid_ = true; return true;
}
bool GLState::set_depth_test(bool value) noexcept {
    if (valid_ && depth_test_ == value) return false;
    depth_test_ = value; valid_ = true; return true;
}
bool GLState::set_cull_face(bool value) noexcept {
    if (valid_ && cull_face_ == value) return false;
    cull_face_ = value; valid_ = true; return true;
}
bool GLState::set_blend_factors(std::uint32_t sr, std::uint32_t dr,
                                std::uint32_t sa, std::uint32_t da) noexcept {
    if (valid_ && blend_.src_rgb == sr && blend_.dst_rgb == dr &&
        blend_.src_alpha == sa && blend_.dst_alpha == da) return false;
    blend_.src_rgb = sr; blend_.dst_rgb = dr;
    blend_.src_alpha = sa; blend_.dst_alpha = da;
    valid_ = true; return true;
}
void GLState::invalidate() noexcept { valid_ = false; }
std::uint32_t GLState::texture_binding(std::uint32_t unit) const noexcept {
    return unit < texture_bindings_.size() ? texture_bindings_[unit] : 0u;
}

} // namespace nanogl
