# NanoGL GLES frontend adapter

The context-local frontend caches program, array/element buffers, active texture and 2D texture bindings, viewport/scissor, blend/depth/cull state, blend factors, vertex-array binding, framebuffer binding, and renderbuffer binding. A vertex-array switch invalidates the cached element-array binding because GLES stores that binding as VAO state. This avoids suppressing a required bind when switching VAOs.

The current C ABI tracks these values but does not yet snapshot all vertex attribute pointer/enabled-array state per VAO. The GLES wrappers currently issue calls for the earlier core set (program, buffers, texture-2D, viewport/scissor and fixed-function toggles). VAO/FBO/RBO dispatch wrappers and desktop OpenGL entrypoint interception remain subsequent integration work.

All cache operations are render-thread-affine. After external GL state changes, call `nanogl_context_invalidate_state`. On EGL context loss, call `nanogl_context_on_context_lost` to invalidate cached state and object mappings.
