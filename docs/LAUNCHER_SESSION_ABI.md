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

## Current hard boundary

This ABI does not export a desktop `gl* ` function table, does not translate
desktop GLSL comprehensively, and is not valid as AmberLauncher
`rendererGLPath`. Do not publish renderer plugin metadata until a complete
desktop GL frontend and the launcher's renderer lifecycle contract are
implemented and verified. Other launchers need separate adapters.

## Status

ABI v1 is an integration foundation only. Minecraft runtime loading, game
rendering, shader-pack validation, context recreation, and launcher-specific
plugin packaging remain unimplemented.
