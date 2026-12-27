#include "nanogl/gles_frontend.h"
#include <climits>
#include <cstring>
#include <string>
#include <vector>

namespace {
bool dispatch_ok(const NanoGLGLESDispatch* g) {
    return g && g->struct_size >= sizeof(NanoGLGLESDispatch) &&
           g->abi_version == NANOGL_GLES_DISPATCH_ABI_VERSION;
}
bool resolve(NanoGLContext* c, NanoGLObjectKind kind, uint32_t name, GLuint* native) {
    if (!c || !native || name == 0) return false;
    uint32_t value = 0;
    if (nanogl_object_resolve(c, kind, name, &value) != 1) return false;
    *native = static_cast<GLuint>(value);
    return true;
}
void copy_log(const std::string& log, char* out, size_t* size) {
    if (!size) return;
    const size_t required = log.size() + 1;
    if (!out || *size < required) { *size = required; return; }
    std::memcpy(out, log.c_str(), required);
    *size = required;
}
std::string shader_log(const NanoGLGLESDispatch* g, GLuint shader) {
    GLint length = 0;
    g->GetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    if (length <= 1 || length > (1 << 20)) return {};
    std::vector<GLchar> bytes(static_cast<size_t>(length), 0);
    GLsizei written = 0;
    g->GetShaderInfoLog(shader, length, &written, bytes.data());
    return written > 0 ? std::string(bytes.data(), static_cast<size_t>(written)) : std::string{};
}
std::string program_log(const NanoGLGLESDispatch* g, GLuint program) {
    GLint length = 0;
    g->GetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    if (length <= 1 || length > (1 << 20)) return {};
    std::vector<GLchar> bytes(static_cast<size_t>(length), 0);
    GLsizei written = 0;
    g->GetProgramInfoLog(program, length, &written, bytes.data());
    return written > 0 ? std::string(bytes.data(), static_cast<size_t>(written)) : std::string{};
}
}

extern "C" int32_t nanogl_gles_shader_source(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t shader,
    NanoGLShaderStage stage, const char* source, size_t source_size) {
    GLuint native = 0;
    if (!dispatch_ok(g) || !g->ShaderSource || !source || source_size > static_cast<size_t>(INT_MAX) ||
        !resolve(c, NANOGL_OBJECT_SHADER, shader, &native)) return 0;
    size_t required = 0;
    (void)nanogl_shader_prepare_es300(stage, source, source_size, nullptr, &required);
    if (!required || required > static_cast<size_t>(INT_MAX)) return 0;
    std::vector<char> prepared(required);
    if (!nanogl_shader_prepare_es300(stage, source, source_size, prepared.data(), &required)) return 0;
    const GLchar* text = prepared.data();
    const GLint length = static_cast<GLint>(required - 1);
    g->ShaderSource(native, 1, &text, &length);
    return 1;
}

extern "C" int32_t nanogl_gles_compile_shader(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t shader,
    char* info_log, size_t* inout_info_log_size) {
    GLuint native = 0;
    if (!dispatch_ok(g) || !g->CompileShader || !g->GetShaderiv || !g->GetShaderInfoLog ||
        !inout_info_log_size || !resolve(c, NANOGL_OBJECT_SHADER, shader, &native)) return 0;
    g->CompileShader(native);
    GLint status = 0;
    g->GetShaderiv(native, GL_COMPILE_STATUS, &status);
    copy_log(shader_log(g, native), info_log, inout_info_log_size);
    return status == GL_TRUE ? 1 : 0;
}

extern "C" int32_t nanogl_gles_attach_shader(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t program, uint32_t shader) {
    GLuint p = 0, s = 0;
    if (!dispatch_ok(g) || !g->AttachShader ||
        !resolve(c, NANOGL_OBJECT_PROGRAM, program, &p) ||
        !resolve(c, NANOGL_OBJECT_SHADER, shader, &s)) return 0;
    g->AttachShader(p, s);
    return 1;
}

extern "C" int32_t nanogl_gles_bind_attrib_location(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t program,
    uint32_t index, const char* name) {
    GLuint p = 0;
    if (!dispatch_ok(g) || !g->BindAttribLocation || !name ||
        !resolve(c, NANOGL_OBJECT_PROGRAM, program, &p)) return 0;
    g->BindAttribLocation(p, index, name);
    return 1;
}

extern "C" int32_t nanogl_gles_link_program(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t program,
    char* info_log, size_t* inout_info_log_size) {
    GLuint p = 0;
    if (!dispatch_ok(g) || !g->LinkProgram || !g->GetProgramiv || !g->GetProgramInfoLog ||
        !inout_info_log_size || !resolve(c, NANOGL_OBJECT_PROGRAM, program, &p)) return 0;
    nanogl_context_invalidate_program_uniforms(c, program);
    g->LinkProgram(p);
    GLint status = 0;
    g->GetProgramiv(p, GL_LINK_STATUS, &status);
    copy_log(program_log(g, p), info_log, inout_info_log_size);
    return status == GL_TRUE ? 1 : 0;
}

extern "C" int32_t nanogl_gles_get_uniform_location(
    NanoGLContext* c, const NanoGLGLESDispatch* g, uint32_t program, const char* name) {
    GLuint p = 0;
    if (!dispatch_ok(g) || !g->GetUniformLocation || !name ||
        !resolve(c, NANOGL_OBJECT_PROGRAM, program, &p)) return -2;
    const GLint native = g->GetUniformLocation(p, name);
    return native < 0 ? -1 : nanogl_context_uniform_location_register(c, program, native);
}

extern "C" int32_t nanogl_gles_uniform1i(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t location, int32_t value) {
    uint32_t active = 0; int32_t native = -1;
    if (!dispatch_ok(g) || !g->Uniform1i || location < -1 || nanogl_state_get_program(c, &active) != 1 || !nanogl_context_uniform_location_resolve(c, location, active, &native)) return 0;
    if (native == -1) return 1;
    g->Uniform1i(native, value);
    return 1;
}
extern "C" int32_t nanogl_gles_uniform1f(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t location, float value) {
    uint32_t active = 0; int32_t native = -1;
    if (!dispatch_ok(g) || !g->Uniform1f || location < -1 || nanogl_state_get_program(c, &active) != 1 || !nanogl_context_uniform_location_resolve(c, location, active, &native)) return 0;
    if (native == -1) return 1;
    g->Uniform1f(native, value);
    return 1;
}
extern "C" int32_t nanogl_gles_uniform_matrix4fv(
    NanoGLContext* c, const NanoGLGLESDispatch* g, int32_t location, int32_t count,
    int32_t transpose, const float* value) {
    uint32_t active = 0; int32_t native = -1;
    if (!dispatch_ok(g) || !g->UniformMatrix4fv || location < -1 ||
        count < 0 || count > 16384 || (count > 0 && !value) ||
        (transpose != 0 && transpose != 1) || nanogl_state_get_program(c, &active) != 1 || !nanogl_context_uniform_location_resolve(c, location, active, &native)) return 0;
    if (native == -1) return 1;
    if (!transpose || count == 0) {
        g->UniformMatrix4fv(native, count, GL_FALSE, value);
        return 1;
    }
    // GLES requires transpose == GL_FALSE. Preserve desktop semantics by
    // transposing each 4x4 matrix on the CPU before forwarding to GLES.
    std::vector<float> transposed(static_cast<size_t>(count) * 16u);
    for (int32_t matrix = 0; matrix < count; ++matrix) {
        const float* src = value + static_cast<size_t>(matrix) * 16u;
        float* dst = transposed.data() + static_cast<size_t>(matrix) * 16u;
        for (size_t row = 0; row < 4; ++row)
            for (size_t col = 0; col < 4; ++col)
                dst[col * 4u + row] = src[row * 4u + col];
    }
    g->UniformMatrix4fv(native, count, GL_FALSE, transposed.data());
    return 1;
}
