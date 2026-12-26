# NanoGL GLES dispatch foundation

The nanogl_gles_dispatch_load function builds a versioned function table for a small GLES 2.0 baseline using the host's current EGL context and runtime procedure resolver.

## Contract

- Call only on a thread where the launcher's GLES context is current.
- Initialize struct_size to sizeof(NanoGLGLESDispatch) before calling.
- A failed load leaves the caller's output unchanged.
- The table contains native GLES entry points. It does not implement desktop OpenGL, LWJGL's complete native surface, shader translation, missing desktop features, or Minecraft compatibility.
- Function pointers are context/driver-specific. Reload after context recreation; do not cache across unrelated EGL contexts.
- The host retains EGL ownership. NanoGL does not make, unbind, or destroy the host context.

This is a loader foundation for the future compatibility layer, not a launcher-installable renderer yet.
