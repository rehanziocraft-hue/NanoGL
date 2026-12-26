#include "nanogl/gles_shader_compile.h"
#include "nanogl/gles_dispatch.h"
#include <string>
#include <vector>
#include <cstring>
namespace {
void write_log(const std::string& log, char* output, size_t* size) {
    const size_t required = log.size() + 1;
    if (!output || *size < required) { *size = required; return; }
    std::memcpy(output, log.c_str(), required);
    *size = required;
}
}
extern "C" int32_t nanogl_shader_compile_es300(
    const NanoGLGLESDispatch* gl, NanoGLShaderStage stage,
    const char* source, size_t source_size, uint32_t* out_shader,
    char* info_log, size_t* inout_log_size) {
    if (out_shader) *out_shader = 0;
    if (!gl || !out_shader || !inout_log_size || !source ||
        gl->struct_size < sizeof(NanoGLGLESDispatch) ||
        gl->abi_version != NANOGL_GLES_DISPATCH_ABI_VERSION ||
        !(gl->capabilities & NANOGL_GLES_DISPATCH_CAP_SHADER_PIPELINE) ||
        !gl->CreateShader || !gl->ShaderSource || !gl->CompileShader ||
        !gl->GetShaderiv || !gl->GetShaderInfoLog || !gl->DeleteShader) return 0;
    GLenum type = stage == NANOGL_SHADER_VERTEX ? GL_VERTEX_SHADER :
                  stage == NANOGL_SHADER_FRAGMENT ? GL_FRAGMENT_SHADER : 0;
    if (!type) return 0;
    size_t prepared_size = 0;
    nanogl_shader_prepare_es300(stage, source, source_size, nullptr, &prepared_size);
    if (!prepared_size || prepared_size > static_cast<size_t>(0x7fffffff)) return 0;
    std::vector<char> prepared(prepared_size);
    if (!nanogl_shader_prepare_es300(stage, source, source_size,
                                     prepared.data(), &prepared_size)) return 0;
    const GLuint shader = gl->CreateShader(type);
    if (!shader) return 0;
    const GLchar* text = prepared.data();
    const GLint length = static_cast<GLint>(prepared_size - 1);
    gl->ShaderSource(shader, 1, &text, &length);
    gl->CompileShader(shader);
    GLint compiled = 0, log_length = 0;
    gl->GetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    gl->GetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
    std::string log;
    if (log_length > 1) {
        std::vector<GLchar> bytes(static_cast<size_t>(log_length), 0);
        GLsizei written = 0;
        gl->GetShaderInfoLog(shader, log_length, &written, bytes.data());
        if (written > 0) log.assign(bytes.data(), static_cast<size_t>(written));
    }
    write_log(log, info_log, inout_log_size);
    if (!compiled) { gl->DeleteShader(shader); return 0; }
    *out_shader = shader;
    return 1;
}
