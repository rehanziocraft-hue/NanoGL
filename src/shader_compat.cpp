#include "nanogl/shader_compat.h"
#include <cstring>
#include <string>
namespace {
bool supported_version(const std::string& line) {
 if (line.rfind("#version", 0) != 0) return false;
 size_t p=8; while (p<line.size() && line[p]==' ') ++p;
 unsigned v=0; size_t digits=0;
 while (p<line.size() && line[p]>='0' && line[p]<='9') { v=v*10u+unsigned(line[p]-'0'); ++p; ++digits; }
 return digits && v>=130 && v<=330;
}
}
extern "C" int32_t nanogl_shader_prepare_es300(NanoGLShaderStage stage, const char* source, size_t source_size, char* output, size_t* inout_output_size) {
 if (!source || !inout_output_size || (stage!=NANOGL_SHADER_VERTEX && stage!=NANOGL_SHADER_FRAGMENT)) return 0;
 std::string body(source,source_size), result; bool version=false; size_t pos=0;
 while (pos<body.size()) {
  size_t end=body.find('\n',pos); size_t count=(end==std::string::npos?body.size():end)-pos;
  std::string line=body.substr(pos,count);
  if (line.rfind("#version",0)==0) { if (version || !supported_version(line)) return 0; result+="#version 300 es"; version=true; }
  else result+=line;
  if (end!=std::string::npos) result+='\n';
  pos=end==std::string::npos?body.size():end+1;
 }
 if (!version) result="#version 300 es\n"+result;
 const char* precision="precision highp float;\nprecision highp int;\n";
 size_t newline=result.find('\n');
 if (newline==std::string::npos) result+="\n"+std::string(precision);
 else result.insert(newline+1,precision);
 size_t required=result.size()+1;
 if (!output || *inout_output_size<required) { *inout_output_size=required; return 0; }
 std::memcpy(output,result.c_str(),required); *inout_output_size=required; return 1;
}
