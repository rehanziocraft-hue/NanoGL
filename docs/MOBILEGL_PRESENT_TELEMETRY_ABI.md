# NanoGL ↔ MobileGL present telemetry companion ABI

## ABI v1

NanoGL now defines one narrow optional callback exported by `libnanogl_control.so`:

```c
void nanogl_mobilegl_on_present(uint64_t present_interval_ns);
```

MobileGL's Android integration overlay resolves this symbol lazily with `dlopen` / `dlsym` and calls it only after its backend reports a successful EGL buffer swap. The interval is measured between consecutive successful present calls using a monotonic clock.

The callback:
- records the interval in the NanoGL Rust core;
- feeds the existing adaptive policy with a 60 FPS target;
- does not create, bind, or destroy EGL contexts;
- does not call GLES or desktop GL entrypoints;
- does not change MobileGL's surface size or render resolution.

## Important measurement limits

This is **present cadence**, not GPU execution time or a guaranteed measure of Minecraft's CPU frame workload. VSync, queued frames, compositor scheduling, and backend behavior can affect the interval. It is useful as an initial live signal, not sufficient by itself for advanced adaptive quality decisions.

The Rust policy currently updates its scale value, but MobileGL has no verified NanoGL render-scale application endpoint in this patch. Therefore the control UI can show present telemetry and policy state, but the scale slider is not yet changing the live Minecraft render resolution.

## Loading and lifecycle

The callback library is optional. If `libnanogl_control.so` cannot be loaded or the symbol is absent, MobileGL's normal rendering path continues without NanoGL telemetry. The integration keeps the handle for process lifetime and does not unload it while callback execution may be in flight.

This ABI is an integration patch against pinned MobileGL commit `7a04609972a2886a55eab98e358f738dc37706ef`; it is not claimed to be an upstream public MobileGL API. Any upstream revision change must revalidate the EGL swap insertion point.

## Validation still required

- CI verifies the source hook marker and exported callback symbol in the ARM64 APK.
- Runtime proof still requires launching the plugin in a compatible launcher and confirming the present counter changes during actual Minecraft rendering.
- The exact Android dynamic-linker namespace behavior for loading the companion library from MobileGL must be confirmed on device.
- Render-scale application, launcher adapter validation, world rendering, shader paths, context loss, and shutdown validation remain outstanding.
