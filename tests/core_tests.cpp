#include "nanogl/renderer.h"

#include <cassert>
#include <utility>

int main() {
    using namespace nanogl;

    assert(backend_name(Backend::OpenGLES) == std::string("OpenGL ES"));
    assert(status_name(Status::BackendUnavailable) == std::string("BackendUnavailable"));

    Renderer renderer;
    assert(!renderer.is_initialized());
    const Result result = renderer.initialize();
    assert(result.status == Status::BackendUnavailable);
    assert(!renderer.is_initialized());

    renderer.shutdown();
    assert(!renderer.is_initialized());

    Renderer moved(std::move(renderer));
    assert(!moved.is_initialized());
    return 0;
}
