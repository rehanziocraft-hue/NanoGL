# Desktop session bridge — ABI v1

The session bridge binds an existing NanoGL frontend context and a validated GLES dispatch table to the calling thread. EGL remains owned by the launcher: this library does not create, make current, unbind, or destroy EGL objects.

## Implemented desktop-facing surface

All calls require an attached session on the current thread. Object names passed to or returned from resource APIs are NanoGL virtual names, not raw driver GLES names.

- Context/session: attach, detach, thread-local current session.
- State and clears: Viewport, Scissor, ClearColor, Clear, Enable/Disable for BLEND, DEPTH_TEST, CULL_FACE, BlendFunc, GetError.
- Buffers: generate/delete/bind, BufferData, BufferSubData.
- Textures: generate/delete, active unit, 2D bind/parameters/image/sub-image/mipmap.
- Shader/program pipeline: create/delete vertex and fragment shaders, source preparation, compile status/log, create/delete/attach/link/use program, attribute binding, uniform locations.
- Uniforms: scalar/vector float and integer setters plus 2x2, 3x3, and 4x4 matrix setters, including desktop transpose semantics handled by the frontend.
- Vertex input and drawing: VAO generate/delete/bind, attribute enable/disable/pointer/divisor, DrawArrays, DrawElements, and instanced draw variants.
- Framebuffers: framebuffer and renderbuffer generate/delete/bind, texture/renderbuffer attachments, storage, and completeness status.

The source-size and log-size parameters on the C ABI use explicit byte counts. Shader stage inputs are limited to vertex and fragment. Texture targets are limited to 2D. Unsupported capabilities are reported rather than silently forwarded.

## Important limits

This is a larger desktop-facing wrapper surface, **not yet a complete desktop OpenGL implementation**. It does not yet expose a standard gl* proc-address table for LWJGL, cover all OpenGL versions/extensions and query/state APIs, implement complete desktop error semantics, or translate the full desktop GLSL language to GLES. The current shader adapter is intentionally conservative. No Minecraft runtime or launcher integration is claimed.

## Architecture reference

The thread/context ownership model and semantic-wrapper approach are informed by the MobileGlues architecture review in docs/MOBILEGLUES_REFERENCE_MAP.md. No MobileGlues backend code is copied by this bridge.
