# NanoGL GLES frontend adapter

The context-local frontend caches program, array/element buffers, active texture and 2D texture bindings, viewport/scissor, blend/depth/cull state, blend factors, vertex-array binding, framebuffer binding, and renderbuffer binding. A vertex-array switch invalidates the cached element-array binding because GLES stores that binding as VAO state.

## Virtual object names

The GLES bind wrappers treat incoming object IDs as **frontend virtual names**. Before issuing native GLES calls, they resolve nonzero names through the context-owned object registry for programs, buffers, textures, shaders, VAOs, FBOs, and RBOs. Name zero is passed through as the corresponding default object. The cache stores frontend names, so backend IDs are never used as cache keys. An unregistered or stale nonzero name is rejected.

The object lifecycle adapters now cover:
- Buffers and textures: generate, register, resolve on bind, delete and unregister.
- Shaders and programs: create, register, delete and unregister.
- Vertex arrays, framebuffers and renderbuffers: generate, register, resolve on bind, delete and unregister.
- Context loss: invalidate cached state and all registered virtual names.

If registry allocation fails after the native driver generated a group of objects, the adapter unregisters any partial mappings and asks GLES to delete the generated native objects. Batch deletion validates every nonzero virtual name before deleting any native object, avoiding partial deletion on an invalid input name. Object-generation and deletion batches are capped at 4096 entries per call to prevent unbounded temporary allocations from malformed callers. Deleting shader or program name zero is treated as a successful no-op, matching OpenGL semantics.

## Remaining compatibility work

This is not yet a complete desktop OpenGL frontend. The shader compile helper still returns a native shader handle; it is not yet connected to virtual shader IDs. Program attach/link, shader source translation, program/uniform virtualization, texture upload/parameter wrappers, buffer data wrappers, vertex attribute snapshots per VAO, framebuffer attachment/completeness handling, GL error semantics, and desktop GL entrypoint interception remain incomplete.

The current framebuffer bind wrapper uses the combined `GL_FRAMEBUFFER` target. Separate read/draw framebuffer targets are not implemented. VAO support depends on GLES core or OES entrypoints being available; the loader resolves both names, but callers must check the pointers before use.

All cache operations are render-thread-affine. After external GL state changes, call `nanogl_context_invalidate_state`. On EGL context loss, call `nanogl_context_on_context_lost` to invalidate cached state and object mappings.
