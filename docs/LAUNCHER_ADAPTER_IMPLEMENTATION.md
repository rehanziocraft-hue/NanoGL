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

 
## Adapter boundary clarification (ABI v2)

- `nanogl_launcher_session_get_gles_proc_address` is the explicitly named GLES symbol resolver.
- The legacy `nanogl_launcher_session_get_proc_address` remains as an ABI-v2 compatibility alias and has **GLES-only** semantics.
- Neither function is a desktop OpenGL resolver and neither may be passed to LWJGL as a substitute for Minecraft's desktop GL function table.
- Session attach, validation, access, context-loss notification, and rebind are thread-affine to the thread owning the launcher's current EGL context.
- The session validates the exact current EGL display, context, and draw surface before returning runtime/dispatch/frontend handles.
- This does not implement AmberLauncher Renderer V2 callbacks or plugin discovery packaging. Those require the launcher's actual plugin contract and a real desktop-GL compatibility backend; registering the current GLES bridge as a renderer would be incorrect.


## LWJGL FunctionProvider bridge ABI v1

The native `nanogl_lwjgl_bridge` library now exposes a narrow function-provider boundary:

- Create a bridge from a registered `NanoGLDesktopGL` backend.
- Resolve a named desktop GL function through that backend.
- Supply the callback shape `(user_data, function_name) -> function_pointer` used by a native LWJGL FunctionProvider integration.
- Query the backend's advertised GL version and feature bits.
- Return null for names the backend does not implement.

The bridge borrows the desktop backend; the backend must outlive the bridge. It deliberately does not resolve GLES driver symbols, synthesize missing desktop GL functions, or claim that Minecraft's complete LWJGL function set is available.

The Android build now packages `libnanogl_lwjgl_bridge.so` for ARM32 and ARM64, and CI checks its exported ABI symbols. Native core tests exercise backend registration, function lookup, unsupported-name rejection, provider callback dispatch, and capability forwarding.

### Remaining before a Minecraft LWJGL runtime can use it

1. Implement a real desktop-GL-to-GLES backend that registers with `nanogl_desktop_gl_create`.
2. Implement the GL entrypoints and semantic translation required by the selected Minecraft/LWJGL version.
3. Connect the launcher's actual FunctionProvider creation path to this callback, preserving native library lifetime and context-thread rules.
4. Run symbol coverage and in-game tests on the target launcher and device.

This milestone is a real proc-address bridge boundary, not a complete Minecraft renderer or a Minecraft-ready LWJGL integration.


## Native bridge build correction and verification

The native CMake test target now compiles `src/lwjgl_bridge.cpp` into the shared `NanoGL::NanoGL` static core, so the host-side bridge tests link against the actual implementation rather than only its declarations. The bridge test suite also covers null bridge arguments, empty function names, zero feature masks, and undersized capability structures.

Android packaging keeps `nanogl_lwjgl_bridge` as a separate shared library linked to `nanogl_desktop_gl_abi`. CI verifies the bridge's public ABI symbols and its dynamic dependency on the desktop backend-registration library for both Android ABIs.

The native compatibility-core step passed on workflow run 233 after the CMake correction. Workflow #233 subsequently completed successfully, including native compatibility tests, Android ARM32/ARM64 build, APK library verification, and artifact upload. Workflow #235 also completed successfully with the expanded bridge symbol and dependency checks.


## LWJGL startup proc-set validation

The desktop GL ABI and LWJGL bridge now expose a proc-set validation operation. A launcher integration can provide the exact function names required by its LWJGL/Minecraft version and receive either success or the index of the first missing/invalid function. The call rejects null argument combinations and excessively large lists, and it reports missing symbols without pretending to synthesize them.

This is a startup capability check only. It does not implement the missing OpenGL functions, translate GLES semantics, or define a universal required-symbol list. The selected launcher/LWJGL version must supply its own tested function list. CI checks that the validation entrypoint is exported, while native tests cover complete, incomplete, and invalid sets.
