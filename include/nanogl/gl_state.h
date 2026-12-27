#pragma once
#include <array>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <cstdint>
namespace nanogl {
struct VertexAttribState { bool enabled{false}; bool enabled_known{false}; bool pointer_known{false}; std::int32_t size{4}; std::uint32_t type{0x1406u}; bool normalized{false}; std::int32_t stride{0}; std::uint32_t array_buffer{0}; std::uint64_t offset{0}; std::uint32_t divisor{0}; bool divisor_known{false}; };
}
namespace nanogl {
struct Rect { std::int32_t x{0},y{0},width{0},height{0}; bool operator==(const Rect&o)const noexcept{return x==o.x&&y==o.y&&width==o.width&&height==o.height;} };
class GLState final {
public:
 explicit GLState(std::uint32_t texture_units=8);
 bool set_program(std::uint32_t) noexcept;
 bool set_vertex_array(std::uint32_t);
 bool set_framebuffer(std::uint32_t) noexcept;
 bool set_renderbuffer(std::uint32_t) noexcept;
 bool set_array_buffer(std::uint32_t) noexcept;
 bool set_element_array_buffer(std::uint32_t);
 bool set_vertex_attrib_enabled(std::uint32_t,bool);
 bool set_vertex_attrib_pointer(std::uint32_t,std::int32_t,std::uint32_t,bool,std::int32_t,std::uint32_t,std::uint64_t);
 bool set_vertex_attrib_divisor(std::uint32_t,std::uint32_t);
 bool get_vertex_attrib(std::uint32_t,VertexAttribState*) const noexcept;
 bool get_program(std::uint32_t* out) const noexcept;
 bool set_active_texture(std::uint32_t) noexcept;
 bool set_texture_binding(std::uint32_t,std::uint32_t) noexcept;
 bool set_viewport(Rect) noexcept; bool set_scissor(Rect) noexcept;
 bool set_blend_enabled(bool) noexcept; bool set_depth_test(bool) noexcept; bool set_cull_face(bool) noexcept;
 bool set_blend_factors(std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) noexcept;
 void invalidate() noexcept;
 void reset_context() noexcept;
 std::uint32_t texture_unit_count()const noexcept{return static_cast<std::uint32_t>(texture_bindings_.size());}
 std::uint32_t texture_binding(std::uint32_t unit)const noexcept;
 bool valid()const noexcept;
private:
 enum Known:std::uint32_t{Program=1u<<0,ArrayBuffer=1u<<1,ElementBuffer=1u<<2,ActiveTexture=1u<<3,Viewport=1u<<4,Scissor=1u<<5,BlendEnabled=1u<<6,DepthTest=1u<<7,CullFace=1u<<8,BlendFactors=1u<<9,VertexArray=1u<<10,Framebuffer=1u<<11,Renderbuffer=1u<<12};
 bool known(Known b)const noexcept{return(known_mask_&b)!=0;} void mark(Known b)noexcept{known_mask_|=b;}
 std::uint32_t known_mask_{0},program_{0},array_buffer_{0},element_array_buffer_{0},active_texture_{0};
 std::unordered_map<std::uint32_t,std::uint32_t> vao_element_buffers_;
 std::unordered_map<std::uint32_t,std::unordered_map<std::uint32_t,VertexAttribState>> vao_attributes_;
 std::uint32_t vertex_array_{0},framebuffer_{0},renderbuffer_{0};
 std::vector<std::uint32_t> texture_bindings_; std::vector<bool> texture_known_;
 Rect viewport_{},scissor_{}; bool blend_enabled_{false},depth_test_{false},cull_face_{false};
 std::array<std::uint32_t,4> blend_factors_{{1,0,1,0}};
};
}