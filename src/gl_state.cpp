#include "nanogl/gl_state.h"
#include <algorithm>
namespace nanogl {
GLState::GLState(std::uint32_t n):texture_bindings_(std::max(n,1u),0u),texture_known_(std::max(n,1u),false){}
bool GLState::set_program(std::uint32_t v)noexcept{if(known(Program)&&program_==v)return false;program_=v;mark(Program);return true;}
bool GLState::set_vertex_array(std::uint32_t v)noexcept{if(known(VertexArray)&&vertex_array_==v)return false;if(known(VertexArray)&&known(ElementBuffer))vao_element_buffers_[vertex_array_]=element_array_buffer_;vertex_array_=v;mark(VertexArray);const auto it=vao_element_buffers_.find(v);if(it!=vao_element_buffers_.end()){element_array_buffer_=it->second;mark(ElementBuffer);}else{known_mask_&=~static_cast<std::uint32_t>(ElementBuffer);}return true;}
bool GLState::set_framebuffer(std::uint32_t v)noexcept{if(known(Framebuffer)&&framebuffer_==v)return false;framebuffer_=v;mark(Framebuffer);return true;}
bool GLState::set_renderbuffer(std::uint32_t v)noexcept{if(known(Renderbuffer)&&renderbuffer_==v)return false;renderbuffer_=v;mark(Renderbuffer);return true;}
bool GLState::set_array_buffer(std::uint32_t v)noexcept{if(known(ArrayBuffer)&&array_buffer_==v)return false;array_buffer_=v;mark(ArrayBuffer);return true;}
bool GLState::set_element_array_buffer(std::uint32_t v)noexcept{if(known(ElementBuffer)&&element_array_buffer_==v)return false;element_array_buffer_=v;mark(ElementBuffer);if(known(VertexArray))vao_element_buffers_[vertex_array_]=v;return true;}
bool GLState::set_active_texture(std::uint32_t v)noexcept{if(v>=texture_bindings_.size())return false;if(known(ActiveTexture)&&active_texture_==v)return false;active_texture_=v;mark(ActiveTexture);return true;}
bool GLState::set_texture_binding(std::uint32_t u,std::uint32_t v)noexcept{if(u>=texture_bindings_.size())return false;if(texture_known_[u]&&texture_bindings_[u]==v)return false;texture_bindings_[u]=v;texture_known_[u]=true;return true;}
bool GLState::set_viewport(Rect v)noexcept{if(known(Viewport)&&viewport_==v)return false;viewport_=v;mark(Viewport);return true;}
bool GLState::set_scissor(Rect v)noexcept{if(known(Scissor)&&scissor_==v)return false;scissor_=v;mark(Scissor);return true;}
bool GLState::set_blend_enabled(bool v)noexcept{if(known(BlendEnabled)&&blend_enabled_==v)return false;blend_enabled_=v;mark(BlendEnabled);return true;}
bool GLState::set_depth_test(bool v)noexcept{if(known(DepthTest)&&depth_test_==v)return false;depth_test_=v;mark(DepthTest);return true;}
bool GLState::set_cull_face(bool v)noexcept{if(known(CullFace)&&cull_face_==v)return false;cull_face_=v;mark(CullFace);return true;}
bool GLState::set_blend_factors(std::uint32_t a,std::uint32_t b,std::uint32_t c,std::uint32_t d)noexcept{std::array<std::uint32_t,4>v{{a,b,c,d}};if(known(BlendFactors)&&blend_factors_==v)return false;blend_factors_=v;mark(BlendFactors);return true;}
void GLState::invalidate()noexcept{known_mask_=0;vao_element_buffers_.clear();std::fill(texture_known_.begin(),texture_known_.end(),false);}
std::uint32_t GLState::texture_binding(std::uint32_t u)const noexcept{return u<texture_bindings_.size()&&texture_known_[u]?texture_bindings_[u]:0u;}
bool GLState::valid()const noexcept{constexpr std::uint32_t all=Program|ArrayBuffer|ElementBuffer|ActiveTexture|Viewport|Scissor|BlendEnabled|DepthTest|CullFace|BlendFactors|VertexArray|Framebuffer|Renderbuffer;return known_mask_==all&&std::all_of(texture_known_.begin(),texture_known_.end(),[](bool v){return v;});}
}