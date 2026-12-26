#include "nanogl/object_registry.h"

#include <limits>

namespace nanogl {

// Names are frontend-owned and never expose backend GLES object IDs directly.

ObjectHandle ObjectRegistry::insert(ObjectKind kind, std::uint32_t backend_name) {
    if (backend_name == 0) return {kind, 0, context_generation()};
    std::lock_guard<std::mutex> lock(mutex_);
    if (next_name_ == 0 || next_name_ == std::numeric_limits<std::uint32_t>::max()) {
        return {kind, 0, generation_};
    }
    const auto name = next_name_++;
    objects_.emplace(Key{kind, name}, backend_name);
    return {kind, name, generation_};
}

bool ObjectRegistry::resolve(ObjectHandle handle, std::uint32_t* backend_name) const noexcept {
    if (!backend_name || !handle) return false;
    std::lock_guard<std::mutex> lock(mutex_);
    if (handle.context_generation != generation_) return false;
    const auto it = objects_.find(Key{handle.kind, handle.virtual_name});
    if (it == objects_.end()) return false;
    *backend_name = it->second;
    return true;
}

bool ObjectRegistry::erase(ObjectHandle handle) noexcept {
    if (!handle) return false;
    std::lock_guard<std::mutex> lock(mutex_);
    if (handle.context_generation != generation_) return false;
    return objects_.erase(Key{handle.kind, handle.virtual_name}) != 0;
}

void ObjectRegistry::clear_context() noexcept {
    std::lock_guard<std::mutex> lock(mutex_);
    objects_.clear();
    // Keep frontend names monotonic so stale names cannot alias new objects.
    ++generation_;
    if (generation_ == 0) generation_ = 1;
}

std::size_t ObjectRegistry::size() const noexcept {
    std::lock_guard<std::mutex> lock(mutex_);
    return objects_.size();
}

std::uint64_t ObjectRegistry::context_generation() const noexcept {
    std::lock_guard<std::mutex> lock(mutex_);
    return generation_;
}

} // namespace nanogl
