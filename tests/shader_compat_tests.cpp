#include "nanogl/shader_compat.h"
#include <cassert>
#include <string>
#include <vector>
static std::string prepare(const std::string& input, NanoGLShaderStage stage=NANOGL_SHADER_FRAGMENT) {
 size_t size=0;assert(!nanogl_shader_prepare_es300(stage,input.data(),input.size(),nullptr,&size));
 std::vector<char> out(size);assert(nanogl_shader_prepare_es300(stage,input.data(),input.size(),out.data(),&size));
 return std::string(out.data());
}
int main(){
 const auto legacy_vertex=prepare("#version 130\\nattribute vec3 Position;\\nvarying vec2 uv;\\nvoid main(){ uv=Position.xy; gl_Position=vec4(Position,1.0); }",NANOGL_SHADER_VERTEX);
 assert(legacy_vertex.find("in vec3 Position;")!=std::string::npos);
 assert(legacy_vertex.find("out vec2 uv;")!=std::string::npos);
 const auto legacy_fragment=prepare("#version 130\\nvarying vec2 uv;\\nvoid main(){ gl_FragColor=texture2D(tex,uv); }");
 assert(legacy_fragment.find("in vec2 uv;")!=std::string::npos);
 assert(legacy_fragment.find("out vec4 nanogl_FragColor;")!=std::string::npos);
 assert(legacy_fragment.find("nanogl_FragColor=texture(tex,uv)")!=std::string::npos);
 const auto comment_safe=prepare("#version 330 core\\n// texture2D and varying remain comments\\nvoid main(){}");
 assert(comment_safe.find("// texture2D and varying remain comments")!=std::string::npos);
 const auto basic=prepare("#version 330 core\nvoid main() {}\n");
 assert(basic.rfind("#version 300 es\nprecision highp float;\n",0)==0);
 const auto extension=prepare("#version 330 core\n#extension GL_EXT_shader_texture_lod : enable\nvoid main() {}\n");
 assert(extension.find("#extension GL_EXT_shader_texture_lod : enable\nprecision highp float;")!=std::string::npos);
 const auto existing=prepare("#version 330 core\nprecision mediump float;\nvoid main() {}\n");
 assert(existing.find("precision highp float;")==std::string::npos);
 assert(existing.find("precision highp int;")!=std::string::npos);
 const auto indented=prepare("  #version 330 core\n  #extension GL_EXT_shader_texture_lod : enable\nvoid main(){}");
 assert(indented.rfind("#version 300 es\n",0)==0);
 assert(indented.find("#extension GL_EXT_shader_texture_lod : enable\nprecision highp float;")!=std::string::npos);
 const auto version_in_comment=prepare("/*\n#version 460 core\n*/\n// comment\n#version 330 core\nvoid main(){}");
 assert(version_in_comment.rfind("#version 300 es\n",0)==0);
 const auto version_pos=version_in_comment.find("#version 300 es");
 const auto precision_pos=version_in_comment.find("precision highp float;");
 const auto code_pos=version_in_comment.find("void main");
 assert(precision_pos>version_pos && precision_pos<code_pos);
 const auto comments=prepare("/* precision mediump float;\n still comment */\n// precision lowp int;\n#version 330 core\nvoid main(){}");
 assert(comments.find("precision highp float;")!=std::string::npos);
 assert(comments.find("precision highp int;")!=std::string::npos);
 const auto commented=prepare("#version 330 core\nprecision mediump /* ignored */ float;\nvoid main(){}");
 assert(commented.find("precision highp float;")==std::string::npos);
 size_t size=64;char output[64]{};const char unsupported[]="#version 460 core\n";
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,unsupported,sizeof(unsupported)-1,output,&size));
 assert(!nanogl_shader_prepare_es300(static_cast<NanoGLShaderStage>(0),unsupported,sizeof(unsupported)-1,output,&size));
 const char multiple_outputs[]="#version 330 core\\nvoid main(){ gl_FragData[0]=vec4(1.0); }";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_FRAGMENT,multiple_outputs,sizeof(multiple_outputs)-1,output,&size));
 const char fragment_output_in_vertex[]="#version 330 core\\nvoid main(){ gl_FragColor=vec4(1.0); }";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,fragment_output_in_vertex,sizeof(fragment_output_in_vertex)-1,output,&size));
 const auto macro_preserved=prepare("#version 330 core\\n  #define LEGACY_SAMPLE texture2D\\nvoid main(){}");
 assert(macro_preserved.find("#define LEGACY_SAMPLE texture2D")!=std::string::npos);
 const char invalid_profile[]="#version 330 potato\nvoid main(){}";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,invalid_profile,sizeof(invalid_profile)-1,output,&size));
 const char invalid_missing_separator[]="#version 330core\nvoid main(){}";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,invalid_missing_separator,sizeof(invalid_missing_separator)-1,output,&size));
 const char valid_trailing_space[]="#version 330 core   \nvoid main(){}";
 size=0;
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,valid_trailing_space,sizeof(valid_trailing_space)-1,nullptr,&size));
 assert(size>0);
 const char valid_compatibility[]="#version 150 compatibility\nvoid main(){}";
 size=0;
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,valid_compatibility,sizeof(valid_compatibility)-1,nullptr,&size));
 assert(size>0);
 const char duplicate[]="#version 330 core\n#version 300 es\nvoid main(){}";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,duplicate,sizeof(duplicate)-1,output,&size));
 const char code_before_version[]="void main(){}\n#version 330 core\n";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,code_before_version,sizeof(code_before_version)-1,output,&size));
 const char extension_before_version[]="#extension GL_EXT_shader_texture_lod : enable\n#version 330 core\n";
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,extension_before_version,sizeof(extension_before_version)-1,output,&size));
 size=sizeof(output);
 assert(!nanogl_shader_prepare_es300(NANOGL_SHADER_VERTEX,nullptr,0,output,&size));
}
