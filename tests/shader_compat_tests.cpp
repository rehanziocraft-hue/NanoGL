#include "nanogl/shader_compat.h"
#include <cassert>
#include <string>
#include <vector>
static std::string prepare(NanoGLShaderStage stage,const std::string& input) {
 size_t n=0; assert(!nanogl_shader_prepare_es300(stage,input.data(),input.size(),nullptr,&n));
 std::vector<char> out(n); assert(nanogl_shader_prepare_es300(stage,input.data(),input.size(),out.data(),&n)); return std::string(out.data());
}
int main() {
 auto v=prepare(NANOGL_SHADER_VERTEX,"#version 330 core\nvoid main() {}\n");
 assert(v.rfind("#version 300 es\nprecision highp float;\n",0)==0);
 auto f=prepare(NANOGL_SHADER_FRAGMENT,"out vec4 color;\n");
 assert(f.rfind("#version 300 es\nprecision highp float;\n",0)==0);
 size_t n=64; char out[64]{}; const char bad[]="#version 460 core\n";
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,bad,sizeof(bad)-1,out,&n));
 assert(!nanogl_shader_prepare_es300(static_cast<NanoGLShaderStage>(0),bad,sizeof(bad)-1,out,&n));
}
