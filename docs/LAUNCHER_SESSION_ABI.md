# Launcher adapter session ABI

This is an adapter-neutral **host EGL session bridge**, not a Minecraft renderer
plugin. It is deliberately separate from launcher-specific discovery metadata.

## Contract

- The launcher makes its EGL context current before calling
  `nanogl_launcher_session_attach`.
- NanoGL verifies the current context, requires GLES 3.0 or newer, resolves the
  versioned dispatch table, and creates a context-scoped frontend state object.
- The launcher retains ownership of EGL display/context/surface. Detach only
  destroys NanoGL's frontend state and session allocation; it never unbinds or
  destroys EGL objects.
- Attach, all session getters, rendering calls, and detach must occur on the
  same thread. Getters return null/zero on the wrong thread.
- The dispatch capability bitmask describes native GLES entrypoint groups; it
  does not claim desktop OpenGL or LWJGL compatibility.

## Lifecycle additions (ABI v2)

- `nanogl_launcher_session_validate` verifies that the exact EGL display,
  context, and draw surface captured by the session are still current.
- Call `nanogl_launcher_session_context_lost` when the host reports context loss.
- Once the launcher makes a replacement GLES 3.x context current, call
  `nanogl_launcher_session_rebind_current_context`. It builds a new dispatch
  and frontend first, then swaps them into the session only on success.
- `nanogl_launcher_session_get_proc_address` exposes native GLES symbol lookup
  only while the captured context is current; it is not a desktop GL resolver.

## Current hard boundary

This ABI does not export a desktop `gl* ` function table, does not translate
desktop GLSL comprehensively, and is not valid as AmberLauncher
`rendererGLPath`. Do not publish renderer plugin metadata until a complete
desktop GL frontend and the launcher's renderer lifecycle contract are
implemented and verified. Other launchers need separate adapters.

## Status

ABI v2 is an integration foundation only. Minecraft runtime loading, game
rendering, shader-pack validation, context recreation, and launcher-specific
plugin packaging remain unimplemented.
