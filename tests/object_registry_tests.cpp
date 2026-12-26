#include "nanogl/object_registry.h"

#include <cassert>
#include <cstdint>

int main() {
    nanogl::ObjectRegistry registry;
    const auto buffer = registry.insert(nanogl::ObjectKind::Buffer, 41);
    const auto texture = registry.insert(nanogl::ObjectKind::Texture, 41);
    assert(buffer && texture);
    assert(buffer.virtual_name != texture.virtual_name);

    std::uint32_t native = 0;
    assert(registry.resolve(buffer, &native) && native == 41);
    assert(registry.resolve(texture, &native) && native == 41);
    assert(registry.size() == 2);

    assert(registry.erase(buffer));
    assert(!registry.resolve(buffer, &native));
    assert(registry.size() == 1);

    const auto old_generation = texture.context_generation;
    registry.clear_context();
    assert(registry.size() == 0);
    assert(registry.context_generation() != old_generation);
    assert(!registry.resolve(texture, &native));

    const auto recreated = registry.insert(nanogl::ObjectKind::Buffer, 9);
    assert(recreated);\n    assert(recreated.virtual_name != texture.virtual_name);
    assert(registry.resolve(recreated, &native) && native == 9);
    assert(!registry.resolve({}, &native));
    assert(!registry.resolve(recreated, nullptr));
}
