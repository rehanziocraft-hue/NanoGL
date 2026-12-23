# NanoGL architecture (initial proposal)

## Boundary

NanoGL is an independent native renderer library. A launcher integration layer should communicate through a documented API rather than placing launcher-specific code in the renderer core.

## Layers

1. **Public API** — stable configuration, lifecycle, device information, and result types in `include/nanogl`.
2. **Renderer core** — backend selection, resource lifetime policy, diagnostics, and frame coordination.
3. **Backend adapters** — OpenGL ES and Vulkan implementations. Each adapter owns its native context/device objects and reports capabilities.
4. **Platform layer** — Android surface/window lifecycle, input-independent display events, and ABI/build configuration.
5. **Integration adapter** — the separate bridge needed to connect NanoGL to a Minecraft client/launcher. This is not implemented yet.

## Backend policy

- `Auto` should select only a backend that has been compiled in and successfully initialized.
- An explicitly requested backend should return a clear error if unavailable.
- Fallback is permitted only when `allow_fallback` is true.
- Never claim Vulkan/OpenGL ES support based only on the device model; query runtime capabilities.

## Milestones

- [x] Establish a platform-independent C++17 API and CMake build.
- [ ] Add automated core tests to CI on Linux, Windows, and macOS.
- [ ] Add Android NDK build and lifecycle integration.
- [ ] Implement OpenGL ES backend and validate surface/context recreation.
- [ ] Implement Vulkan backend and device capability checks.
- [ ] Add resource/shader pipeline and frame diagnostics.
- [ ] Prototype Minecraft integration and test with supported client versions.

## Important compatibility note

A renderer library alone cannot automatically replace Minecraft's existing rendering path. Minecraft version, mod loader, Java/native bridge, graphics API expectations, and launcher packaging all affect integration. Those interfaces must be identified and tested before promising compatibility.
