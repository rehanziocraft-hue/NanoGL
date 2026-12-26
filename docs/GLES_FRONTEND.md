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

## Shader and program pipeline foundation

The frontend now accepts virtual shader/program names for source submission, compilation, shader attachment, attribute binding, program linking, uniform lookup, and common uniform updates. Shader source is passed through the conservative GLSL ES 3.00 preamble adapter before driver compilation. The uniform-matrix wrapper emulates desktop transpose requests on the CPU because GLES requires the transpose argument to be false.

Uniform locations remain native driver locations and are valid only for the linked native program that produced them. This is an internal GLES adapter contract, not yet a complete desktop OpenGL ABI. The source adapter only normalizes supported version directives and precision declarations; it does not translate the full desktop GLSL language or desktop-only built-ins/extensions.

## Remaining compatibility work

This is not yet a complete desktop OpenGL frontend. The shader compile helper still returns a native shader handle; it is not yet connected to virtual shader IDs. Program/shader virtualization is now partially implemented for source submission, compile, attach, link, attribute binding, uniform lookup, and common uniform updates. The frontend now also has explicit virtual-name buffer data/subdata calls and 2D texture parameter/upload calls. These operations bind the requested backend object before forwarding, so callers must route mutations through these wrappers to avoid bypassing virtual-name translation. The GLES dispatch table is ABI v5 and adds entrypoints for texture sub-images, mipmap generation, vertex attribute disabling, framebuffer attachments/status, and renderbuffer storage. The frontend exposes buffer-backed vertex attribute setup, draw arrays/elements, 2D texture sub-image/mipmap operations, framebuffer texture/renderbuffer attachments, framebuffer status checks, and renderbuffer storage. Native GLES VAO objects retain the backend attribute state. Still incomplete: frontend GL error semantics, desktop GL entrypoint interception, complete VAO emulation on devices without VAO support, broad desktop GL coverage, and full shader translation.

The current framebuffer bind wrapper uses the combined `GL_FRAMEBUFFER` target. Separate read/draw framebuffer targets are not implemented. VAO support depends on GLES core or OES entrypoints being available; the loader resolves both names, but callers must check the pointers before use.

All cache operations are render-thread-affine. After external GL state changes, call `nanogl_context_invalidate_state`. On EGL context loss, call `nanogl_context_on_context_lost` to invalidate cached state and object mappings.
