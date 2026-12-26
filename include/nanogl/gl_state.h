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

struct BlendState {
    bool enabled{false};
    std::uint32_t src_rgb{1}, dst_rgb{0}, src_alpha{1}, dst_alpha{0};
    std::uint32_t equation_rgb{0x8006}, equation_alpha{0x8006};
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
    bool blend_enabled() const noexcept { return blend_.enabled; }
    bool depth_test() const noexcept { return depth_test_; }
    bool cull_face() const noexcept { return cull_face_; }
    bool valid() const noexcept { return valid_; }

private:
    std::uint32_t program_{0};
    std::uint32_t array_buffer_{0};
    std::uint32_t element_array_buffer_{0};
    std::uint32_t active_texture_{0};
    std::vector<std::uint32_t> texture_bindings_;
    Rect viewport_{};
    Rect scissor_{};
    BlendState blend_{};
    bool depth_test_{false};
    bool cull_face_{false};
    bool valid_{false};
};

} // namespace nanogl
