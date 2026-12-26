#include "nanogl/shader_compat.h"
#include <cstring>
#include <string>
namespace {
bool supported_version(const std::string& line) {
    if (line.rfind("#version", 0) != 0) return false;
    size_t p = 8;
    while (p < line.size() && (line[p] == ' ' || line[p] == '\t')) ++p;
    unsigned version = 0; size_t digits = 0;
    while (p < line.size() && line[p] >= '0' && line[p] <= '9') {
        version = version * 10u + unsigned(line[p] - '0'); ++p; ++digits;
    }
    return digits && version >= 130 && version <= 330;
}
bool has_precision(const std::string& text, const char* type) {
    size_t p = 0;
    while ((p = text.find("precision", p)) != std::string::npos) {
        const size_t line = text.rfind('\n', p);
        const size_t begin = line == std::string::npos ? 0 : line + 1;
        const size_t end = text.find(';', p);
        if (end == std::string::npos) return false;
        const std::string prefix = text.substr(begin, p - begin);
        const std::string declaration = text.substr(p, end - p);
        const size_t type_pos = declaration.find_last_of(" \t\r");
        const std::string declared_type = type_pos == std::string::npos
            ? declaration : declaration.substr(type_pos + 1);
        if (prefix.find("//") == std::string::npos &&
            prefix.find("/*") == std::string::npos && declared_type == type) return true;
        p = end + 1;
    }
    return false;
}
bool prepare_source(const std::string& body, std::string& result) {
    bool version_seen = false; size_t pos = 0;
    while (pos < body.size()) {
        const size_t end = body.find('\n', pos);
        const size_t count = (end == std::string::npos ? body.size() : end) - pos;
        const std::string line = body.substr(pos, count);
        if (line.rfind("#version", 0) == 0) {
            if (version_seen || !supported_version(line)) return false;
            result += "#version 300 es"; version_seen = true;
        } else result += line;
        if (end != std::string::npos) result += '\n';
        pos = end == std::string::npos ? body.size() : end + 1;
    }
    if (!version_seen) result = "#version 300 es\n" + result;
    std::string precision;
    if (!has_precision(result, "float")) precision += "precision highp float;\n";
    if (!has_precision(result, "int")) precision += "precision highp int;\n";
    if (!precision.empty()) {
        size_t cursor = result.find('\n');
        if (cursor == std::string::npos) { result += '\n'; cursor = result.size() - 1; }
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
}
extern "C" int32_t nanogl_shader_prepare_es300(
    NanoGLShaderStage stage, const char* source, size_t source_size,
    char* output, size_t* inout_size) {
    if (!source || !inout_size ||
        (stage != NANOGL_SHADER_VERTEX && stage != NANOGL_SHADER_FRAGMENT)) return 0;
    std::string result;
    if (!prepare_source(std::string(source, source_size), result)) return 0;
    const size_t required = result.size() + 1;
    if (!output || *inout_size < required) { *inout_size = required; return 0; }
    std::memcpy(output, result.c_str(), required);
    *inout_size = required;
    return 1;
}
