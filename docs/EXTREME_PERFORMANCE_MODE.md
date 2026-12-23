# Extreme Performance Mode — design specification

**Status:** Partially implemented in the Android preview app; not integrated with Minecraft.

Extreme Performance Mode is an adaptive policy layer for NanoGL. It must optimize frame-time consistency and stability before pursuing peak FPS. It must never claim a performance gain until measured on a real device with a repeatable benchmark.

## Goals

- Offer predictable Eco, Balanced, Extreme, and Unlimited profiles.
- Adapt render resolution gradually when GPU load changes.
- Keep frame pacing stable instead of chasing short-lived FPS spikes.
- Detect device/backend capabilities and avoid enabling unsupported features.
- Respect Android thermal and memory pressure signals.
- Keep user overrides visible and reversible.

## Profiles

| Profile | Policy |
| --- | --- |
| Eco | Conservative render scale and frame cap; minimize resource use. |
| Balanced | Default profile; moderate render scale and stable frame pacing. |
| Extreme | Prefer performance; allow a wider dynamic render-scale range and reduce optional effects. |
| Unlimited | Remove NanoGL's profile FPS cap, but remain limited by display refresh, game loop, driver, and device capability. |

Profiles are policies, not promises of a particular FPS. The application must show measured FPS and frame-time data separately from target values.

## Adaptive render scale

Initial proposed bounds (to be tuned through device testing):

- Balanced: 0.75–1.00
- Extreme: 0.50–1.00
- Eco: 0.60–0.85
- Unlimited: user-configurable, with a conservative default

The controller should:
1. Measure GPU/frame time over a rolling window, not a single frame.
2. Reduce scale in small steps only after sustained frame-time misses.
3. Increase scale only after a longer period of stable headroom.
4. Use hysteresis and a cooldown to prevent rapid scale oscillation.
5. Clamp to backend/device limits and report when dynamic scaling is unavailable.

Dynamic resolution changes must not silently alter the game's simulation tick rate.

## Frame pacing and FPS limits

- Support configurable caps such as 30, 45, 60, 90, and 120 FPS when the display supports them.
- Treat the display refresh rate and actual presentation cadence as hard constraints.
- Track frame-time percentiles (for example p50, p95, and p99), dropped frames, and sustained FPS.
- Prefer stable pacing over unstable peaks.
- Do not busy-wait to force a target FPS.

## Capability detection

At startup, record:
- GPU and driver strings.
- Available OpenGL ES version/extensions.
- Vulkan availability and device/API capabilities, when a Vulkan backend exists.
- Maximum texture dimensions and relevant format support.
- Display refresh modes and surface characteristics.
- Available memory/thermal signals exposed by Android.

A capability must be explicitly detected before it is enabled. Vulkan must remain unavailable until its backend is implemented and tested; detecting Vulkan on a device does not mean NanoGL supports it.

## Shader and resource policy

- Start with shader compile/link correctness and cache correctness.
- Cache only validated shader/program artifacts with driver/device-aware keys.
- Bound cache size and provide invalidation on driver or renderer changes.
- Do not rewrite arbitrary shader-pack code or promise compatibility without a conformance test suite.
- Optional post-processing may be disabled only when the user selects a profile that permits it and the effect is known to be optional.

## Memory and thermal behavior

- Bound transient allocations and resource caches.
- Reuse buffers where safe; avoid unbounded object pooling.
- Release stale GPU resources on context loss and lifecycle changes.
- If Android reports thermal pressure, reduce optional work and/or render scale gradually.
- Never use hidden background work to maintain a misleading FPS reading.

## Telemetry and benchmark requirements

Every benchmark record should include device model, Android version, GPU/driver, backend, render scale, profile, shader pack and settings, world/scene, warm-up duration, test duration, average FPS, 1% low, frame-time p50/p95/p99, memory use, and thermal state where available.

Compare builds using the same scene and settings. Do not compare a preview triangle test with Minecraft gameplay. Do not publish estimated FPS as measured results.

## Implementation sequence

1. Define a platform-independent profile/config model and unit tests.
2. Add capability reporting to the Android GLES preview.
3. Add frame-time sampling and a stable render-scale controller.
4. Add Android thermal/memory signals with safe fallbacks.
5. Implement and test the Minecraft-facing graphics compatibility layer.
6. Add shader/resource handling and conformance tests.
7. Implement Vulkan only after a stable backend contract and device test plan exist.
8. Integrate with TFN after the runtime ABI and lifecycle contract are verified.

## Implementation status

Implemented in the standalone Android GLES 3 preview:
- Eco, Balanced, Extreme, and Unlimited profile selector.
- Per-profile preview-loop FPS cap (Unlimited removes NanoGL's cap; display/driver limits still apply).
- Offscreen GLES framebuffer rendering at the selected fixed render scale, followed by an upscale blit to the Android surface.
- Live preview-loop FPS display and GPU/GL identification.

Not implemented yet:
- Automatic dynamic render-scale controller driven by GPU timing.
- Frame-time percentile telemetry, thermal-aware adaptation, and memory-pressure policy.
- Minecraft graphics compatibility/translation ABI, Minecraft shader-pack support, Vulkan backend, and TFN integration.

The render-scale control affects only the triangle preview. Preview FPS is not a Minecraft benchmark and is not a GPU timer-query measurement.
