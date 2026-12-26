#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace nanogl {

struct Rect {
    std::int32_t x{0}, y{0}, width{0}, height{0};
    bool operator==(const Rect& other) const noexcept {
        return x == other.x && y == other.y && width == other.width && height == other.height;
    }
};

class GLState final {
public:
    explicit GLState(std::uint32_t texture_units = 8);

    bool set_program(std::uint32_t value) noexcept;
    bool set_array_buffer(std::uint32_t value) noexcept;
    bool set_element_array_buffer(std::uint32_t value) noexcept;
    bool set_active_texture(std::uint32_t unit) noexcept;
    bool set_texture_binding(std::uint32_t unit, std::uint32_t texture) noexcept;
    bool set_viewport(Rect value) noexcept;
    bool set_scissor(Rect value) noexcept;
    bool set_blend_enabled(bool value) noexcept;
    bool set_depth_test(bool value) noexcept;
    bool set_cull_face(bool value) noexcept;
    bool set_blend_factors(std::uint32_t src_rgb, std::uint32_t dst_rgb,
                           std::uint32_t src_alpha, std::uint32_t dst_alpha) noexcept;
    void invalidate() noexcept;

    std::uint32_t program() const noexcept { return program_; }
    std::uint32_t array_buffer() const noexcept { return array_buffer_; }
    std::uint32_t element_array_buffer() const noexcept { return element_array_buffer_; }
    std::uint32_t active_texture() const noexcept { return active_texture_; }
    std::uint32_t texture_binding(std::uint32_t unit) const noexcept;
    Rect viewport() const noexcept { return viewport_; }
    Rect scissor() const noexcept { return scissor_; }
    bool blend_enabled() const noexcept { return blend_enabled_; }
    bool depth_test() const noexcept { return depth_test_; }
    bool cull_face() const noexcept { return cull_face_; }
    bool valid() const noexcept;
    std::uint32_t texture_unit_count() const noexcept { return static_cast<std::uint32_t>(texture_bindings_.size()); }

private:
    enum Known : std::uint32_t {
        Program = 1u << 0, ArrayBuffer = 1u << 1, ElementBuffer = 1u << 2,
        ActiveTexture = 1u << 3, Viewport = 1u << 4, Scissor = 1u << 5,
        BlendEnabled = 1u << 6, DepthTest = 1u << 7, CullFace = 1u << 8,
        BlendFactors = 1u << 9,
    };
    bool known(Known bit) const noexcept { return (known_mask_ & bit) != 0; }
    void mark(Known bit) noexcept { known_mask_ |= bit; }

    std::uint32_t known_mask_{0};
    std::uint32_t program_{0}, array_buffer_{0}, element_array_buffer_{0};
    std::uint32_t active_texture_{0};
    std::vector<std::uint32_t> texture_bindings_;
    std::vector<bool> texture_known_;
    Rect viewport_{}, scissor_{};
    bool blend_enabled_{false}, depth_test_{false}, cull_face_{false};
    std::array<std::uint32_t, 4> blend_factors_{{1, 0, 1, 0}};
};

} // namespace nanogl
