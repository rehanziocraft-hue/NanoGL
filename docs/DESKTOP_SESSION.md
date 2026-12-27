# Desktop session bridge — ABI v1

This is a deliberately small, thread-local session bridge built on the MobileGlues architectural lesson that current GL context and state are thread/context scoped.

It binds an existing NanoGL frontend context and a validated GLES dispatch table to the calling thread. It never creates, makes current, unbinds, or destroys EGL objects; the launcher remains the EGL owner.

Currently implemented desktop-facing calls:
- Viewport, routed through NanoGL state tracking.
- ClearColor and Clear, forwarded only after validating the clear mask.
- Enable/Disable for BLEND, DEPTH_TEST, and CULL_FACE, routed through tracked state.
- GetError, draining NanoGL frontend errors before consulting the driver queue.

Unsupported capabilities return an explicit unsupported status; they are not silently passed through. Detach clears only the calling thread's NanoGL session.

This is not a complete desktop OpenGL implementation. It does not yet provide a complete proc-address table, object virtualization for every call, desktop error equivalence, shader translation, or LWJGL/Minecraft integration.

Reference: MobileGlues context tracking and semantic wrapper architecture, documented in docs/MOBILEGLUES_REFERENCE_MAP.md.
