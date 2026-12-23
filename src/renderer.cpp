#include "nanogl/renderer.h"

namespace nanogl {

class Renderer::Impl {
public:
    bool initialized{false};
    Backend active{Backend::Auto};
    DeviceInfo device{};
};

Renderer::Renderer() : impl_(std::make_unique<Impl>()) {}
Renderer::~Renderer() = default;
Renderer::Renderer(Renderer&&) noexcept = default;
Renderer& Renderer::operator=(Renderer&&) noexcept = default;

Result Renderer::initialize(const RendererConfig& config) {
    if (!impl_) {
        impl_ = std::make_unique<Impl>();
    }

    shutdown();

    if (config.preferred_backend != Backend::Auto &&
        config.preferred_backend != Backend::OpenGLES &&
        config.preferred_backend != Backend::Vulkan) {
        return {Status::InvalidArgument, "Unknown renderer backend."};
    }

    // No platform backend is registered in this initial core-only milestone.
    // Keep this explicit rather than pretending a graphics context exists.
    (void)config;
    return {Status::BackendUnavailable,
            "No graphics backend is available in this build yet."};
}

void Renderer::shutdown() noexcept {
    if (!impl_) return;
    impl_->initialized = false;
    impl_->active = Backend::Auto;
    impl_->device = DeviceInfo{};
}

bool Renderer::is_initialized() const noexcept {
    return impl_ && impl_->initialized;
}

Backend Renderer::active_backend() const noexcept {
    return impl_ ? impl_->active : Backend::Auto;
}

DeviceInfo Renderer::device_info() const {
    return impl_ ? impl_->device : DeviceInfo{};
}

const char* backend_name(Backend backend) noexcept {
    switch (backend) {
        case Backend::Auto: return "Auto";
        case Backend::OpenGLES: return "OpenGL ES";
        case Backend::Vulkan: return "Vulkan";
    }
    return "Unknown";
}

const char* status_name(Status status) noexcept {
    switch (status) {
        case Status::Ok: return "Ok";
        case Status::InvalidArgument: return "InvalidArgument";
        case Status::UnsupportedBackend: return "UnsupportedBackend";
        case Status::BackendUnavailable: return "BackendUnavailable";
        case Status::NotInitialized: return "NotInitialized";
        case Status::InternalError: return "InternalError";
    }
    return "Unknown";
}

} // namespace nanogl
