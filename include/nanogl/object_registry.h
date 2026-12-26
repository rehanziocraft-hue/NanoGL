#pragma once

#include <cstddef>
#include <cstdint>\n#include <functional>
#include <mutex>
#include <unordered_map>

namespace nanogl {

enum class ObjectKind : std::uint8_t {
    Buffer = 1,
    Texture,
    Shader,
    Program,
    VertexArray,
    Framebuffer,
    Renderbuffer,
};

struct ObjectHandle {
    ObjectKind kind{ObjectKind::Buffer};
    std::uint32_t virtual_name{0};
    std::uint64_t context_generation{0};

    explicit operator bool() const noexcept { return virtual_name != 0; }
};

// Maps frontend-visible object names to backend GLES names. A registry is
// owned by one GL context; clear_context invalidates all names on context loss.
class ObjectRegistry final {
public:
    ObjectHandle insert(ObjectKind kind, std::uint32_t backend_name);
    bool resolve(ObjectHandle handle, std::uint32_t* backend_name) const noexcept;
    bool erase(ObjectHandle handle) noexcept;
    void clear_context() noexcept;
    std::size_t size() const noexcept;
    std::uint64_t context_generation() const noexcept;

private:
    struct Key {
        ObjectKind kind;
        std::uint32_t name;
        bool operator==(const Key& other) const noexcept {
            return kind == other.kind && name == other.name;
        }
    };
    struct KeyHash {
        std::size_t operator()(const Key& key) const noexcept {
            const auto packed = (static_cast<std::uint64_t>(key.kind) << 32u) | key.name;\n            return std::hash<std::uint64_t>{}(packed);
        }
    };

    mutable std::mutex mutex_;
    std::unordered_map<Key, std::uint32_t, KeyHash> objects_;
    std::uint32_t next_name_{1};
    std::uint64_t generation_{1};
};

} // namespace nanogl
