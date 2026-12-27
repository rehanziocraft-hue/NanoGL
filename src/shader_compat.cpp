#include "nanogl/shader_compat.h"
#include <cstring>
#include <string>

namespace {
std::string trim_left(const std::string& s) {
    const auto p = s.find_first_not_of(" \t\r");
    return p == std::string::npos ? std::string{} : s.substr(p);
}

std::string strip_comments(const std::string& s) {
    std::string out = s;
    bool line_comment = false, block_comment = false;
    for (size_t i = 0; i < s.size(); ++i) {
        if (line_comment) {
            if (s[i] == '\n') line_comment = false;
            else out[i] = ' ';
            continue;
        }
        if (block_comment) {
            if (s[i] == '*' && i + 1 < s.size() && s[i + 1] == '/') {
                out[i] = out[i + 1] = ' ';
                ++i;
                block_comment = false;
            } else if (s[i] != '\n') out[i] = ' ';
            continue;
        }
        if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '/') {
            out[i] = out[i + 1] = ' ';
            ++i;
            line_comment = true;
        } else if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '*') {
            out[i] = out[i + 1] = ' ';
            ++i;
            block_comment = true;
        }
    }
    return out;
}

bool supported_version(const std::string& directive) {
    const std::string t = trim_left(directive);
    if (t.rfind("#version", 0) != 0) return false;
    size_t p = 8;
    while (p < t.size() && (t[p] == ' ' || t[p] == '\t')) ++p;
    unsigned version = 0;
    size_t digits = 0;
    while (p < t.size() && t[p] >= '0' && t[p] <= '9') {
        version = version * 10u + unsigned(t[p] - '0');
        ++p;
        ++digits;
    }
    if (digits == 0 || version < 130 || version > 330) return false;
    if (p == t.size()) return true;
    if (t[p] != ' ' && t[p] != '\t' && t[p] != '\r') return false;
    while (p < t.size() && (t[p] == ' ' || t[p] == '\t' || t[p] == '\r')) ++p;
    size_t end = t.find_last_not_of(" \t\r");
    if (p == t.size()) return true;
    if (end == std::string::npos || end < p) return false;
    const std::string profile = t.substr(p, end - p + 1);
    return profile == "core" || profile == "compatibility" || profile == "es";
}

bool has_precision(const std::string& text, const char* type) {
    const std::string clean = strip_comments(text);
    size_t p = 0;
    while ((p = clean.find("precision", p)) != std::string::npos) {
        const bool boundary = p == 0 ||
            !((clean[p - 1] >= 'a' && clean[p - 1] <= 'z') ||
              (clean[p - 1] >= 'A' && clean[p - 1] <= 'Z') ||
              (clean[p - 1] >= '0' && clean[p - 1] <= '9') || clean[p - 1] == '_');
        if (!boundary) { p += 9; continue; }
        const size_t end = clean.find(';', p);
        if (end == std::string::npos) return false;
        const std::string declaration = clean.substr(p, end - p);
        const size_t last = declaration.find_last_not_of(" \t\r\n");
        if (last == std::string::npos) { p = end + 1; continue; }
        const size_t split = declaration.find_last_of(" \t\r\n", last);
        const size_t token_start = split == std::string::npos ? 0 : split + 1;
        if (declaration.substr(token_start, last - token_start + 1) == type) return true;
        p = end + 1;
    }
    return false;
}

bool transform_legacy_tokens(std::string& source, NanoGLShaderStage stage, bool& uses_frag_color) {
    std::string out;
    out.reserve(source.size() + 32u);
    bool line_comment = false, block_comment = false, preprocessor = false, line_has_token = false;
    for (size_t i = 0; i < source.size();) {
        const char ch = source[i];
        if (line_comment) {
            out += ch; ++i;
            if (ch == '\n') { line_comment = false; preprocessor = false; line_has_token = false; }
            continue;
        }
        if (block_comment) {
            out += ch; ++i;
            if (ch == '\n') line_has_token = false;
            if (ch == '*' && i < source.size() && source[i] == '/') {
                out += source[i++]; block_comment = false;
            }
            continue;
        }
        if (ch == '/' && i + 1 < source.size() && source[i + 1] == '/') {
            out += "//"; i += 2; line_comment = true; continue;
        }
        if (ch == '/' && i + 1 < source.size() && source[i + 1] == '*') {
            out += "/*"; i += 2; block_comment = true; continue;
        }
        if (ch == '\n') { out += ch; ++i; preprocessor = false; line_has_token = false; continue; }
        if (ch == '#' && !line_has_token) preprocessor = true;
        if (!preprocessor && ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == '_')) {
            const size_t begin = i++;
            while (i < source.size()) {
                const char c = source[i];
                if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                      (c >= '0' && c <= '9') || c == '_')) break;
                ++i;
            }
            const std::string token = source.substr(begin, i - begin);
            line_has_token = true;
            if (token == "attribute") {
                if (stage != NANOGL_SHADER_VERTEX) return false;
                out += "in";
            } else if (token == "varying") {
                out += stage == NANOGL_SHADER_VERTEX ? "out" : "in";
            } else if (token == "texture2D" || token == "textureCube") {
                out += "texture";
            } else if (token == "gl_FragColor") {
                if (stage != NANOGL_SHADER_FRAGMENT) return false;
                uses_frag_color = true;
                out += "nanogl_FragColor";
            } else if (token == "gl_FragData") {
                return false;
            } else {
                out += token;
            }
            continue;
        }
        if (ch != ' ' && ch != '\t' && ch != '\r') line_has_token = true;
        out += ch; ++i;
    }
    source.swap(out);
    return true;
}

bool prepare_source(const std::string& body, NanoGLShaderStage stage, std::string& result) {
    const std::string clean_body = strip_comments(body);
    std::string content;
    bool version_seen = false;
    bool token_before_version = false;
    size_t pos = 0;
    while (pos < body.size()) {
        const size_t end = body.find('\n', pos);
        const size_t count = (end == std::string::npos ? body.size() : end) - pos;
        const std::string line = body.substr(pos, count);
        const std::string directive = trim_left(clean_body.substr(pos, count));
        if (directive.rfind("#version", 0) == 0) {
            if (version_seen || token_before_version || !supported_version(directive)) return false;
            version_seen = true;
        } else {
            if (!directive.empty() && !version_seen) token_before_version = true;
            content += line;
            if (end != std::string::npos) content += '\n';
        }
        pos = end == std::string::npos ? body.size() : end + 1;
    }

    // Normalize the version directive to the first line. Leading comments and
    // whitespace remain legal and are retained immediately after it.
    result = "#version 300 es\n" + content;

    std::string precision;
    if (!has_precision(result, "float")) precision += "precision highp float;\n";
    if (!has_precision(result, "int")) precision += "precision highp int;\n";
    size_t preamble_cursor = result.find('\n') + 1;
    const std::string clean_result = strip_comments(result);
    while (preamble_cursor < result.size()) {
        const size_t end = result.find('\n', preamble_cursor);
        const size_t count = (end == std::string::npos ? result.size() : end) - preamble_cursor;
        const std::string directive = trim_left(clean_result.substr(preamble_cursor, count));
        if (!directive.empty() && directive.rfind("#extension", 0) != 0) break;
        preamble_cursor = end == std::string::npos ? result.size() : end + 1;
    }
    if (!precision.empty()) result.insert(preamble_cursor, precision);

    bool uses_frag_color = false;
    if (!transform_legacy_tokens(result, stage, uses_frag_color)) return false;
    if (uses_frag_color) {
        const size_t version_end = result.find('\n');
        if (version_end == std::string::npos) return false;
        // Place the output after the version and any extension directives.
        size_t insert_at = version_end + 1;
        const std::string clean = strip_comments(result);
        while (insert_at < result.size()) {
            const size_t end = result.find('\n', insert_at);
            const size_t count = (end == std::string::npos ? result.size() : end) - insert_at;
            const std::string line = trim_left(clean.substr(insert_at, count));
            if (line.empty() || line.rfind("#extension", 0) == 0 ||
                line.rfind("precision ", 0) == 0) {
                insert_at = end == std::string::npos ? result.size() : end + 1;
                continue;
            }
            break;
        }
        result.insert(insert_at, "out vec4 nanogl_FragColor;\n");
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
    if (!prepare_source(std::string(source, source_size), stage, result)) return 0;
    const size_t required = result.size() + 1;
    if (!output || *inout_size < required) {
        *inout_size = required;
        return 0;
    }
    std::memcpy(output, result.c_str(), required);
    *inout_size = required;
    return 1;
}
