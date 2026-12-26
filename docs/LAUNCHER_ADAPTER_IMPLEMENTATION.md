# NanoGL launcher adapter implementation

This change adds the first shared runtime boundary, not a finished Minecraft renderer.

## Implemented now

1. **Renderer interface:** `include/nanogl/runtime_abi.h` defines a versioned C ABI and a capability report.
2. **OpenGL/EGL bridge:** `nanogl_runtime` checks and attaches logically to an EGL context already current on the calling thread, then reports GLES version and renderer. It never creates, unbinds, or destroys a host-owned context.
3. **Launcher packaging foundation:** Android builds package `libnanogl_runtime.so` for ARM32 and ARM64. Launcher-specific plugin metadata remains separate until each launcher's actual GL/EGL runtime ABI is implemented and tested.

## Not implemented / not claimed

- No GL function interception or full OpenGL ES dispatch table.
- No Minecraft framebuffer, texture, shader, synchronization, or swapchain compatibility.
- No universal launcher registration mechanism.
- No verified AmberLauncher, FTN/TFN, NUX, Zalith, or Pojav Minecraft launch support.

The bridge is deliberately conservative: a launcher must provide a current EGL context on the thread that calls the bridge. The host remains owner of EGL lifecycle. Returning success only verifies that a current GLES context can be queried; it does not prove Minecraft renderer compatibility.

## Next required engineering

1. Obtain each launcher's public runtime source/API contract.
2. Implement the complete GL/EGL ABI expected by that runtime.
3. Add host-specific plugin metadata and native packaging.
4. Run native symbol-load tests and lifecycle tests.
5. Only then enable discovery metadata for that launcher and perform in-game smoke tests.
