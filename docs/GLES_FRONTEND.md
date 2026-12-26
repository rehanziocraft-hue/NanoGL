# NanoGL GLES frontend adapter

`nanogl_gles_frontend` connects the context-local C frontend ABI to a
launcher-provided `NanoGLGLESDispatch` table. It queries the host's
`GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS` when creating a NanoGL context and
provides cache-aware wrappers for program, array/element buffers, active
texture, 2D texture binding, viewport, scissor, blend/depth/cull toggles, and
basic blend factors.

The wrapper must run on the same render thread as the current EGL context.
It suppresses a call only when the corresponding cache value is known and
unchanged. After any GL state mutation that bypasses these wrappers, call
`nanogl_context_invalidate_state` before relying on the cache again.

Texture binding currently tracks the 2D target only. Separate cube/3D/array
texture target tracking, VAO and framebuffer state, sampler state, full
desktop GL semantics, and LWJGL compatibility remain pending.
