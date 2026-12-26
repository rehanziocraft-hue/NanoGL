#include "nanogl/shader_compat.h"
#include "nanogl/gles_dispatch.h"
#include <cstring>
#include <string>
#include <vector>

namespace {
bool supported_version(const std::string& line) {
    if (line.rfind("#version", 0) != 0) return false;
    size_t p = 8;
    while (p < line.size() && (line[p] == ' ' || line[p] == '\t')) ++p;
    unsigned version = 0;
    size_t digits = 0;
    while (p < line.size() && line[p] >= '0' && line[p] <= '9') {
        version = version * 10u + unsigned(line[p] - '0');
        ++p;
        ++digits;
    }
    return digits != 0 && version >= 130 && version <= 330;
}
bool has_precision(const std::string& text, const char* type) {
    const std::string needle = std::string("precision ") + type;
    size_t p = 0;
    while ((p = text.find(needle, p)) != std::string::npos) {
        const size_t end = text.find(';', p);
        const size_t line = text.rfind('\n', p);
        const size_t begin = line == std::string::npos ? 0 : line + 1;
        const std::string prefix = text.substr(begin, p - begin);
        if (prefix.find("//") == std::string::npos &&
            prefix.find("/*") == std::string::npos && end != std::string::npos)
            return true;
        ++p;
    }
    return false;
}
bool prepare_source(const std::string& body, std::string& result) {
    bool version_seen = false;
    size_t pos = 0;
    while (pos < body.size()) {
        const size_t end = body.find('\n', pos);
        const size_t count = (end == std::string::npos ? body.size() : end) - pos;
        const std::string line = body.substr(pos, count);
        if (line.rfind("#version", 0) == 0) {
            if (version_seen || !supported_version(line)) return false;
            result += "#version 300 es";
            version_seen = true;
        } else {
            result += line;
        }
        if (end != std::string::npos) result += '\n';
        pos = end == std::string::npos ? body.size() : end + 1;
    }
    if (!version_seen) result = "#version 300 es\n" + result;

    std::string precision;
    if (!has_precision(result, "float")) precision += "precision highp float;\n";
    if (!has_precision(result, "int")) precision += "precision highp int;\n";
    if (!precision.empty()) {
        size_t cursor = result.find('\n');
        if (cursor == std::string::npos) {
            result += '\n';
            cursor = result.size() - 1;
        }
        ++cursor;
        while (cursor < result.size()) {
            const size_t end = result.find('\n', cursor);
            const std::string line = result.substr(cursor,
                (end == std::string::npos ? result.size() : end) - cursor);
            if (line.rfind("#extension", 0) != 0) break;
            cursor = end == std::string::npos ? result.size() : end + 1;
        }
        result.insert(cursor, precision);
    }
    return true;
}
void write_log(const std::string& log, char* output, size_t* size) {
    if (!size) return;
    const size_t required = log.size() + 1;
    if (!output || *size < required) {
        *size = required;
        return;
    }
    std::memcpy(output, log.c_str(), required);
    *size = required;
}
}

extern "C" int32_t nanogl_shader_prepare_es300(
    NanoGLShaderStage stage, const char* source, size_t source_size,
    char* output, size_t* inout_size) {
    if (!source || !inout_size ||
        (stage != NANOGL_SHADER_VERTEX && stage != NANOGL_SHADER_FRAGMENT)) return 0;
    std::string result;
    if (!prepare_source(std::string(source, source_size), result)) return 0;
    const size_t required = result.size() + 1;
    if (!output || *inout_size < required) {
        *inout_size = required;
        return 0;
    }
    std::memcpy(output, result.c_str(), required);
    *inout_size = required;
    return 1;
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

    GLenum shader_type = 0;
    if (stage == NANOGL_SHADER_VERTEX) shader_type = GL_VERTEX_SHADER;
    if (stage == NANOGL_SHADER_FRAGMENT) shader_type = GL_FRAGMENT_SHADER;
    if (!shader_type) return 0;

    std::string translated;
    if (!prepare_source(std::string(source, source_size), translated) ||
        translated.size() > static_cast<size_t>(0x7fffffff)) return 0;

    const GLuint shader = gl->CreateShader(shader_type);
    if (!shader) return 0;
    const GLchar* shader_text = translated.c_str();
    const GLint shader_length = static_cast<GLint>(translated.size());
    gl->ShaderSource(shader, 1, &shader_text, &shader_length);
    gl->CompileShader(shader);

    GLint compiled = 0;
    gl->GetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    GLint log_length = 0;
    gl->GetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
    std::string log;
    if (log_length > 1) {
        std::vector<GLchar> bytes(static_cast<size_t>(log_length), 0);
        GLsizei written = 0;
        gl->GetShaderInfoLog(shader, log_length, &written, bytes.data());
        if (written > 0) log.assign(bytes.data(), static_cast<size_t>(written));
    }
    write_log(log, info_log, inout_log_size);
    if (!compiled) {
        gl->DeleteShader(shader);
        return 0;
    }
    *out_shader = shader;
    return 1;
}
