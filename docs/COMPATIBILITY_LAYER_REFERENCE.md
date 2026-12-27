# NanoGL compatibility-layer reference study

NanoGL uses the following upstream projects as **design and compatibility references**, not as silently copied source code or bundled backends.

## Primary reference: MobileGlues

Repository: https://github.com/MobileGL-Dev/MobileGlues

MobileGlues is specifically aimed at Minecraft: Java Edition on Android and implements desktop OpenGL semantics over host OpenGL ES 3.x. Its source tree is useful for studying these boundaries:

- `gl/` — desktop GL entry points and stateful wrappers (shader, program, buffer, texture, framebuffer, draw, query and transfer paths).
- `gl/glsl/` — desktop GLSL to ESSL conversion, shader compilation/linking integration and shader cache.
- `egl/` — EGL context tracking and per-context lifetime/state.
- `gles/` — GLES symbol loading and driver dispatch.
- `config/` — runtime capability/settings and diagnostics.

NanoGL design lessons: a function-pointer table alone is not a renderer; desktop GL calls need stateful emulation, context-scoped object tracking, shader translation, extension/capability reporting, and carefully validated GLES fallbacks. Minecraft/Sodium/Iris compatibility must be tested as separate feature sets.

License note: MobileGlues source identifies LGPL-2.1. NanoGL will not copy or vendor source files from it unless a deliberate dependency decision is made and the license obligations, notices, source availability and relinking requirements are met.

## Secondary reference: MobileGL

Repository: https://github.com/MobileGL-Dev/MobileGL

MobileGL's architecture separates the desktop-API frontend/state layer from independent backends. Its `MG_Impl`, `MG_State`, `MG_Pipe`, and `MG_Backend/DirectGLES` boundaries are useful architectural references. The project also documents a Direct Vulkan backend, but NanoGL's initial target remains Android GLES.

License note: MobileGL repository describes LGPL-3.0. Do not copy or combine its code with NanoGL without a separate license compatibility review.

## NanoGL implementation plan

1. **GL frontend ABI:** export the desktop GL entry points required by the target LWJGL/Minecraft build, with correct signatures and calling conventions.
2. **Context/state ownership:** maintain per-EGL-context state and object namespaces; invalidate resources safely on context destruction/recreation.
3. **GLES backend:** dispatch to the host GLES context and implement missing desktop behavior with tested fallbacks. Never report unsupported features as supported.
4. **Shader pipeline:** translate desktop GLSL to ESSL using a maintained compiler toolchain (evaluate glslang + SPIRV-Cross versions and licenses); preserve logs and cache by source + options + driver identity.
5. **Capability/extension layer:** expose only capabilities actually implemented and supported by the current GLES driver.
6. **Minecraft integration:** validate LWJGL symbol resolution and EGL lifecycle through one launcher adapter, then test vanilla, Sodium, Iris, and other render paths independently.
7. **Validation:** unit tests for state and shader transforms, GLES integration tests, ABI/symbol checks for ARM32/ARM64, then real Minecraft runtime tests.

## Current boundary

The existing `nanogl_runtime` and `nanogl_gles_dispatch` libraries only inspect the host EGL context and resolve a small native GLES function set. They are not yet a desktop OpenGL implementation, do not satisfy LWJGL's GL ABI, and must not be advertised as a usable Minecraft renderer.

## Upstream references

- MobileGlues core: https://github.com/MobileGL-Dev/MobileGlues
- MobileGlues release and Minecraft compatibility notes: https://github.com/MobileGL-Dev/MobileGlues-release
- MobileGL desktop OpenGL architecture: https://github.com/MobileGL-Dev/MobileGL
- MobileGL documentation: https://github.com/MobileGL-Dev/MobileGL-docs


## First shader compatibility increment

NanoGL now exposes `nanogl_shader_prepare_es300` through
`include/nanogl/shader_compat.h`. It rewrites supported desktop
`#version` directives (130–330) to a GLSL ES 3.00 preamble and inserts
default high-precision float/int declarations. It rejects unsupported version
directives and invalid stage values, and reports the required output capacity.

This is only a preamble adapter. It does **not** convert desktop-only GLSL
features, rewrite interface qualifiers, translate extension behavior, remove
unsupported layout qualifiers, or prove that a shader will compile on a given
GPU. A real Minecraft renderer still requires a complete shader translator,
GL state virtualization, desktop OpenGL entry-point coverage, and runtime
integration. Do not register this library as a Minecraft renderer yet.


## Driver-backed shader compilation increment

The shader compatibility ABI is now version 2 and includes
`nanogl_shader_compile_es300`. It accepts a populated GLES dispatch table,
prepares the supported ES 3.00 source, compiles it on the caller's current
GLES context, returns the shader object on success, and exposes the driver's
compile log. The caller owns a successfully returned shader and must delete it
through the dispatch table when finished.

This still does not translate desktop-only GLSL constructs, create/link
programs, emulate desktop OpenGL state, or validate a Minecraft shader pack.
The caller must ensure the correct EGL context is current on the same thread.


The portable `nanogl_shader_prepare_es300` API is now separated from the Android-only `nanogl_shader_compile_es300` helper. This keeps the root CMake unit-test target independent of Android GLES headers. The Android helper consumes the host-provided dispatch table and is built into the Android shader compatibility library. It compiles on the current GLES context and returns the driver log; it is not a desktop GLSL translator.

## Detailed MobileGlues reference map

See [MOBILEGLUES_REFERENCE_MAP.md](MOBILEGLUES_REFERENCE_MAP.md) for the source areas examined, engineering observations, licensing boundary, and the staged NanoGL implementation sequence.
