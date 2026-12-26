# NanoGL GLES frontend adapter

The context-local frontend caches program, array/element buffers, active texture and 2D texture bindings, viewport/scissor, blend/depth/cull state, blend factors, vertex-array binding, framebuffer binding, and renderbuffer binding. A vertex-array switch invalidates the cached element-array binding because GLES stores that binding as VAO state.

The GLES bind wrappers now treat incoming object IDs as **frontend virtual names**. Before issuing native GLES calls, they resolve nonzero names through the context-owned object registry for programs, buffers, textures, VAOs, FBOs, and RBOs. Name zero is passed through as the corresponding default object. The cache stores frontend names, so backend IDs are never used as cache keys. An unregistered or stale nonzero name is rejected instead of being sent to the driver.

Object creation/deletion entrypoints still need to be wired into the complete GL frontend: after a backend `glGen*` / `glCreateProgram` succeeds, register its native ID with `nanogl_object_register` and return the generated virtual name to the caller; on deletion, delete the backend object and unregister the virtual name. Shader object mapping and the remaining object lifecycle are not yet complete.

The current cache still does not snapshot all vertex attribute pointer/enabled-array state per VAO. Read/draw framebuffer split targets, complete GL error semantics, desktop OpenGL entrypoint interception, and full LWJGL compatibility remain subsequent work.

All cache operations are render-thread-affine. After external GL state changes, call `nanogl_context_invalidate_state`. On EGL context loss, call `nanogl_context_on_context_lost` to invalidate cached state and object mappings.
