#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace nanogl {

enum class Backend : std::uint8_t {
    Auto = 0,
    OpenGLES = 1,
    Vulkan = 2,
};

enum class Status : std::uint8_t {
    Ok = 0,
    InvalidArgument,
    UnsupportedBackend,
    BackendUnavailable,
    NotInitialized,
    InternalError,
};

struct RendererConfig {
    Backend preferred_backend{Backend::Auto};
    bool allow_fallback{true};
};

struct DeviceInfo {
    std::string name{"Unknown device"};
    std::string driver{"Unknown driver"};
    Backend backend{Backend::Auto};
};

struct Result {
    Status status{Status::Ok};
    std::string message{};

    explicit operator bool() const noexcept { return status == Status::Ok; }
};

// NanoGL's stable public entry point. Platform graphics backends are added
// separately; until one is registered, initialization reports unavailable.
class Renderer final {
public:
    Renderer();
    ~Renderer();

    Renderer(Renderer&&) noexcept;
    Renderer& operator=(Renderer&&) noexcept;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    Result initialize(const RendererConfig& config = {});
    void shutdown() noexcept;

    bool is_initialized() const noexcept;
    Backend active_backend() const noexcept;
    DeviceInfo device_info() const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

const char* backend_name(Backend backend) noexcept;
const char* status_name(Status status) noexcept;

} // namespace nanogl
