# MobileGlues reference map for NanoGL

Status: architecture study and implementation guidance. This document does not claim feature parity.

## Upstream examined

- Project: https://github.com/MobileGL-Dev/MobileGlues
- License: LGPL-2.1-only (confirmed from the upstream repository LICENSE and source-file SPDX headers).
- Source areas examined:
  - `MobileGlues-cpp/gl/gl.cpp`
  - `MobileGlues-cpp/gl/gl_native.cpp`
  - `MobileGlues-cpp/gl/glsl/glsl_for_es.cpp`
  - `MobileGlues-cpp/egl/context.cpp`

Do not copy source files or treat this study as permission to relicense upstream code. Any future code reuse requires a separate license and dependency review.

## Engineering observations

### 1. Desktop GL entrypoints are semantic wrappers, not symbol aliases

MobileGlues separates functions that can be forwarded natively from functions that require compatibility behavior. Its native wrapper list itself leaves selected operations to dedicated modules (for example, buffer and framebuffer paths). This is an important design constraint: NanoGL must not return a GLES function pointer for a desktop GL name just because the names match.

NanoGL implementation direction:
- Keep typed desktop entrypoints separate from the raw GLES dispatch table.
- Route every supported desktop call through a typed wrapper.
- Reject or leave unresolved functions whose semantics are not implemented.
- Maintain a per-entrypoint test that checks arguments, state changes, GLES calls, and error behavior.

### 2. Context ownership is part of rendering correctness

MobileGlues tracks current contexts per thread and maintains context records keyed by EGL context handles. Its GL helper objects are context-scoped; context destruction and switching require explicit cleanup and safe ownership.

NanoGL implementation direction:
- Replace process-global GL state with context/session-scoped state before enabling multi-context launcher use.
- Make current-context binding thread-local.
- Invalidate cached bindings on context switch and clear context-owned object mappings only when the owning context is actually released.
- Never delete an object name against a different current EGL context.

### 3. Shader conversion needs a compiler pipeline

MobileGlues' GLSL conversion module uses glslang and SPIRV-Cross, plus a shader cache. That is materially more capable than lexical substitutions.

NanoGL implementation direction:
- Evaluate pinned glslang and SPIRV-Cross versions and their transitive licenses.
- Define desktop GLSL input profiles and target ESSL profiles explicitly.
- Preserve compile/link diagnostics and map translated shader/program state back to desktop-facing objects.
- Cache by source, stage, translation options, target GLES capabilities, and driver identity.
- Keep the current lexical adapter marked as a limited fallback, not as a general translator.

### 4. GLES capability and fallback policy must be explicit

The upstream code routes operations through a loaded GLES function table and uses extension/driver-specific paths where needed. A fallback is valid only when it preserves the observable desktop behavior.

NanoGL implementation direction:
- Build a capability snapshot from the actual current GLES context.
- Separate core GLES symbols, extension aliases, and emulated desktop functions.
- Validate all required function groups before exposing a desktop feature.
- Do not advertise desktop versions or extensions based solely on GLES version numbers.

## NanoGL implementation sequence

1. **Typed desktop GL dispatch layer** — define exact desktop signatures and wrapper registration; no raw GLES aliasing.
2. **Context/session layer** — thread-local current session, context identity, ownership and reset behavior.
3. **Core state and object virtualization** — buffers, textures, VAOs, programs, FBOs, pixel-store and error semantics.
4. **Shader translator** — compiler-backed GLSL conversion and cache.
5. **Advanced desktop behavior** — sync, queries, readback, blit, multisample and extension surfaces as supported.
6. **LWJGL integration** — resolve only implemented entrypoints for a pinned LWJGL/Minecraft target.
7. **Runtime validation** — vanilla first, then Sodium and Iris separately, on actual launcher EGL contexts and ARM devices.

## Current NanoGL boundary

The existing GLES frontend and dispatch provide useful native GLES operations and object/state bookkeeping. The desktop GL ABI and LWJGL bridge are registration/resolver boundaries only. They do not yet implement a desktop OpenGL renderer or make NanoGL Minecraft-ready.

## Reference links

- MobileGlues: https://github.com/MobileGL-Dev/MobileGlues
- MobileGlues desktop GL wrappers: https://github.com/MobileGL-Dev/MobileGlues/tree/main/MobileGlues-cpp/gl
- MobileGlues GLSL conversion: https://github.com/MobileGL-Dev/MobileGlues/tree/main/MobileGlues-cpp/gl/glsl
- MobileGlues EGL context tracking: https://github.com/MobileGL-Dev/MobileGlues/tree/main/MobileGlues-cpp/egl
