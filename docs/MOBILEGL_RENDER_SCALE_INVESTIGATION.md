# MobileGL render-scale investigation

## Scope

This note records a source-level investigation of render scaling against the pinned upstream revision:

- Repository: https://github.com/MobileGL-Dev/MobileGL
- Revision: `7a04609972a2886a55eab98e358f738dc37706ef`
- Backend selected for the first Android target: DirectGLES / Espryt
- NanoGL integration branch: `integration/nanogl-query-typed-batch`

This is an engineering boundary document, not an implementation claim. The current NanoGL present callback measures successful-present cadence only.

## Findings from the pinned source

1. `MobileGL/MG_Backend/DirectGLES/DirectGLESContext.cpp` owns the DirectGLES current-surface-size query. `QueryCurrentSurfaceSize` reads `EGL_WIDTH` and `EGL_HEIGHT` for the current context's draw surface and memoizes the result against native surface/context epochs. This is the authoritative surface extent path; a NanoGL-side guessed display size is not sufficient.
2. The same file publishes default-framebuffer attachment format information through `PublishDefaultFramebufferDepthStencilFormat` and `PublishWindowSurfaceShape`. The default framebuffer is represented in MobileGL's frontend by a special default-FBO object; the backend's handling is not equivalent to blindly binding an arbitrary GLES FBO at swap time.
3. `MobileGL/MG_Impl/GLImpl/Framebuffer/GL_Framebuffer.h` exposes `DefaultFramebufferInfo` with color, depth, and stencil attachment objects. The frontend treats framebuffer zero specially in framebuffer binding, draw/read buffer selection, attachment queries, and blits.
4. `MobileGL/MG_Backend/DirectGLES/ManagersFramebuffers.cpp` maintains backend FBO mirrors for user-created framebuffer objects and scratch FBOs for internal operations. Those facilities are not, by themselves, a public default-framebuffer render-scale API.
5. `MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp` owns EGL swap success/failure. The existing NanoGL hook runs only after MobileGL's successful swap accounting and immediately before the successful return. That boundary is suitable for cadence telemetry, but it is too late to redirect the frame's draw calls into a scaled target.

## Why viewport scaling is not enough

Changing `glViewport`, the stored NanoGL scale, or the UI slider does not reduce the default framebuffer's allocated render dimensions. A viewport-only change also alters application-visible GL state and can break rendering assumptions. The scale must change the actual target dimensions while preserving the logical window/surface dimensions seen by Minecraft.

## Required renderer-owned design

A correct DirectGLES implementation ultimately needs a MobileGL-owned render-target path keyed to the actual native context and draw-surface identity. However, the pinned revision has an important upstream limitation: its frontend default framebuffer object is still process-global and shared by every GLContext, even though each context has its own framebuffer binding entry. The upstream state-ownership design explicitly defers a genuinely per-context default framebuffer until a later backend per-context native-tuple phase. Therefore NanoGL must not independently create one default target per context against this revision; that would conflict with MobileGL's global pDefaultFramebufferInfo identity checks. The required upstream prerequisite is to make default-framebuffer identity/attachments and their backend bookkeeping context-aware before enabling isolated per-context scaling. Once that prerequisite exists, the target path must:

1. Receive a requested scale as a validated policy value (for example 40–100%) through a narrow control ABI. The request may be written from the Android control Activity, but it must be applied only on the renderer/backend thread that owns the relevant GL context.
2. At a safe frame boundary, query the current EGL surface extent using MobileGL's own surface/context machinery. Derive physical target dimensions from the extent and requested scale, with explicit minimums and alignment rules.
3. Allocate and validate an off-screen color target plus depth/stencil attachments matching the active default framebuffer's format, sample count, and required capabilities. Handle allocation failure by retaining the previous valid target.
4. Route all default-framebuffer draw operations to the off-screen target while preserving framebuffer-zero semantics to the desktop GL frontend. This includes read/draw binding behavior, buffer selection, attachment queries, blits, copies/readbacks, clears, invalidation, and any extension path that addresses the default framebuffer.
5. At present, resolve or blit the off-screen image into the actual window surface at the native surface extent. Preserve relevant color-space, multisample, damage-region, buffer-age, and synchronization behavior. The resolve must occur before the native successful swap.
6. Recreate targets on surface resize, rotation, context recreation/loss, and surface replacement; release them on the owning context before teardown. Keep separate targets where contexts/surfaces are not share-compatible.
7. Expose the *applied* scale and target dimensions back to NanoGL telemetry only after allocation and routing succeed. A requested scale is not proof that a scale was applied.

## Required validation before enabling the control

- Tests for target-size calculation, alignment, minimum dimensions, and scale clamping.
- Tests for allocation failure preserving the previous target.
- Tests for resize, context loss/recreation, surface replacement, and multi-context isolation.
- GL conformance tests for framebuffer-zero semantics, read/draw operations, blits, depth/stencil, multisampling, sRGB, and damage/buffer-age paths.
- Device validation on Adreno and Mali hardware, including memory pressure and repeated resize/reload.
- A Minecraft session proving that the game renders through the scaled target and that the reported applied dimensions match the actual target.

## NanoGL sizing groundwork

The Rust core now includes a tested, pure `scaled_target_extent(width, height, scale)` helper. It rejects zero-sized surfaces, clamps scale through the existing safe policy bounds, preserves native dimensions at 100%, and computes bounded target dimensions without allocating or binding any graphics resources. It is not exported as a renderer control API and does not apply scaling to MobileGL. The future renderer adapter must call equivalent sizing logic on the owning render thread and report the applied dimensions only after allocation and routing succeed.

## Current status

- [x] Successful-present cadence telemetry is integrated as a private optional NanoGL companion hook.
- [x] NanoGL adaptive policy remains disabled by default; the UI scale/adaptive controls remain disabled.
- [ ] No verified public MobileGL API currently accepts a NanoGL render-scale request.
- [ ] No renderer-owned off-screen default-framebuffer target/resolve path has been added.
- [ ] No applied-scale telemetry exists.
- [ ] No Minecraft runtime validation exists.

Do not enable render scale or describe it as implemented until the renderer-owned target, complete framebuffer-zero routing, resolve path, lifecycle handling, and validation above are in place.

## Additional pinned-source lifecycle findings (2026-12-29)

A second pass over the pinned DirectGLES sources confirms two constraints that the render-target adapter must preserve:

- Native EGL context and surface records are keyed by a resolved session/context-token tuple. The backend also has a thread-local active-tuple cache guarded by a native-registry epoch. This backend identity is more granular than the frontend default framebuffer today: upstream docs/Disaggregated/design/11-state-ownership.md explicitly states that pDefaultFramebufferInfo remains one process-wide object shared by all GLContexts. The same document defers a true per-context default framebuffer to a later backend per-context native-tuple phase. This mismatch is a hard prerequisite/blocker for isolated multi-context render scaling.
- Current surface dimensions are memoized per active native tuple and invalidated by a surface-size epoch. The epoch advances on swaps and draw-surface movement, while registry mutations also invalidate the native tuple cache. The adapter should use MobileGL's existing surface-size query and lifecycle notifications rather than maintain a competing display-size cache.
- The backend framebuffer manager mirrors application-created FBOs and maintains driver binding shadows. The default framebuffer is deliberately special and has no ordinary backend-FBO twin. Any scaled-default-framebuffer implementation must integrate at the default-FBO abstraction boundary, not insert an unrelated FBO into the application FBO map.

These findings narrow the next implementation target to an upstream-compatible default-framebuffer ownership change followed by a context/surface-keyed render-target adapter with explicit surface-epoch invalidation. The pinned revision does not expose a ready-made public render-scale endpoint, and its process-global default framebuffer means a NanoGL-only per-context adapter would be unsafe. No code path is enabled by this investigation alone.


## Critical correction: frontend default framebuffer is process-global

The pinned upstream state-ownership design (docs/Disaggregated/design/11-state-ownership.md) explicitly documents that pDefaultFramebufferInfo is currently one process-wide object. Each GLContext installs that same framebuffer object as its framebuffer-zero object and maintains its own binding slot, but the underlying default framebuffer object/attachments are shared. The backend's native EGL contexts and surfaces, by contrast, are keyed by session/context token.

This means the previous wording that implied the default framebuffer itself was already per-context was too strong. Only the binding state is per-context; the default framebuffer object remains process-global in this revision. A safe multi-context scaling implementation therefore requires an upstream MobileGL change to make default-framebuffer object/attachment ownership and backend identity checks context-aware. NanoGL's current integration overlay does not make that change, and no render-scale path is enabled.

## Existing MobileGL surface-change notification is not a render-target hook

The pinned DirectGLES source already has a surface-shape publication path: `PublishWindowSurfaceShape` calls `PublishDefaultFramebufferDepthStencilFormat`; under the disaggregated transport, this can emit `MGPSurfaceInfo` through `gMGPipeCallbacks.OnSurfaceChanged`. The client-side `ApplySurfaceChangedToClient` updates the existing default framebuffer attachment metadata/storage from that message. `RepublishWindowSurfaceShape` also republishes when the server-owned window changes size.

This is useful lifecycle evidence, but it is not a NanoGL control endpoint. The message carries the default surface's format and, for the server-owned window case, its native extent; it does not accept a requested render scale, allocate a second target, reroute framebuffer-zero draws, or resolve a scaled image before swap. Reusing it as if it were a render-scale API would conflate surface resize with render-target policy and is explicitly out of scope.
