#![deny(unsafe_op_in_unsafe_fn)]
//! Dependency-free renderer policy and telemetry for NanoGL Rust.
use std::sync::atomic::{AtomicBool, AtomicU32, AtomicU64, Ordering};
const ABI_VERSION: u32 = 2;
const MIN_SCALE: f32 = 0.40;
const MAX_SCALE: f32 = 1.00;
const SCALE_STEP_DOWN: f32 = 0.05;
const SCALE_STEP_UP: f32 = 0.025;
const ADAPTIVE_WINDOW: u32 = 24;
static FRAME_COUNT: AtomicU64 = AtomicU64::new(0);
static FRAME_TIME_NS: AtomicU64 = AtomicU64::new(0);
static RENDER_SCALE_BITS: AtomicU32 = AtomicU32::new(0.75f32.to_bits());
// Keep adaptive policy off until MobileGL exposes a safe live render-scale endpoint.
static ADAPTIVE_ENABLED: AtomicBool = AtomicBool::new(false);
static WINDOW_TOTAL_NS: AtomicU64 = AtomicU64::new(0);
static WINDOW_FRAMES: AtomicU32 = AtomicU32::new(0);
#[no_mangle]
pub extern "C" fn nanogl_core_abi_version() -> u32 { ABI_VERSION }
#[no_mangle]
pub extern "C" fn nanogl_core_clamp_scale(scale: f32) -> f32 {
    if !scale.is_finite() { return 1.0; }
    scale.clamp(MIN_SCALE, MAX_SCALE)
}
#[no_mangle]
pub extern "C" fn nanogl_core_set_scale(scale: f32) -> f32 {
    ADAPTIVE_ENABLED.store(false, Ordering::Relaxed);
    let safe = nanogl_core_clamp_scale(scale);
    RENDER_SCALE_BITS.store(safe.to_bits(), Ordering::Relaxed);
    safe
}
#[no_mangle]
pub extern "C" fn nanogl_core_get_scale() -> f32 {
    f32::from_bits(RENDER_SCALE_BITS.load(Ordering::Relaxed))
}
#[no_mangle]
pub extern "C" fn nanogl_core_set_adaptive(enabled: bool) {
    WINDOW_TOTAL_NS.store(0, Ordering::Relaxed);
    WINDOW_FRAMES.store(0, Ordering::Relaxed);
    ADAPTIVE_ENABLED.store(enabled, Ordering::Relaxed);
}
#[no_mangle]
pub extern "C" fn nanogl_core_is_adaptive() -> bool {
    ADAPTIVE_ENABLED.load(Ordering::Relaxed)
}
#[no_mangle]
pub extern "C" fn nanogl_core_adaptive_update(frame_time_ns: u64, target_fps: u32) -> f32 {
    if !ADAPTIVE_ENABLED.load(Ordering::Relaxed) || target_fps == 0 {
        return nanogl_core_get_scale();
    }
    WINDOW_TOTAL_NS.fetch_add(frame_time_ns, Ordering::Relaxed);
    let count = WINDOW_FRAMES.fetch_add(1, Ordering::Relaxed) + 1;
    if count < ADAPTIVE_WINDOW { return nanogl_core_get_scale(); }
    let total = WINDOW_TOTAL_NS.swap(0, Ordering::Relaxed);
    WINDOW_FRAMES.store(0, Ordering::Relaxed);
    let average = total / u64::from(ADAPTIVE_WINDOW);
    let budget = nanogl_core_target_frame_time_ns(target_fps);
    let current = nanogl_core_get_scale();
    let next = if average > budget.saturating_mul(108) / 100 {
        current - SCALE_STEP_DOWN
    } else if average < budget.saturating_mul(75) / 100 {
        current + SCALE_STEP_UP
    } else { current };
    let safe = nanogl_core_clamp_scale(next);
    RENDER_SCALE_BITS.store(safe.to_bits(), Ordering::Relaxed);
    safe
}
#[no_mangle]
pub extern "C" fn nanogl_core_record_frame(frame_time_ns: u64) {
    FRAME_TIME_NS.store(frame_time_ns, Ordering::Relaxed);
    FRAME_COUNT.fetch_add(1, Ordering::Relaxed);
}
#[no_mangle]
pub extern "C" fn nanogl_core_frame_count() -> u64 { FRAME_COUNT.load(Ordering::Relaxed) }
#[no_mangle]
pub extern "C" fn nanogl_core_last_frame_time_ns() -> u64 { FRAME_TIME_NS.load(Ordering::Relaxed) }
// Pure sizing helper for the future renderer-owned off-screen target. This does not
// allocate a framebuffer or alter MobileGL state; the caller must apply it on the
// owning render thread and report the scale only after target creation succeeds.
fn scaled_target_extent(width: u32, height: u32, scale: f32) -> Option<(u32, u32)> {
    if width == 0 || height == 0 { return None; }
    let safe_scale = nanogl_core_clamp_scale(scale) as f64;
    let scaled_width = ((width as f64) * safe_scale).floor() as u32;
    let scaled_height = ((height as f64) * safe_scale).floor() as u32;
    Some((scaled_width.clamp(1, width), scaled_height.clamp(1, height)))
}

#[no_mangle]
pub extern "C" fn nanogl_core_target_frame_time_ns(target_fps: u32) -> u64 {
    if target_fps == 0 { return 0; }
    1_000_000_000u64 / u64::from(target_fps.clamp(1, 1000))
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn scale_is_clamped_and_non_finite_values_are_safe() {
        assert_eq!(nanogl_core_clamp_scale(0.1), MIN_SCALE);
        assert_eq!(nanogl_core_clamp_scale(1.5), MAX_SCALE);
        assert_eq!(nanogl_core_clamp_scale(f32::NAN), 1.0);
        assert_eq!(nanogl_core_clamp_scale(f32::INFINITY), 1.0);
    }
    #[test]
    fn scaled_target_extent_preserves_native_size_and_aspect_ratio() {
        assert_eq!(scaled_target_extent(1920, 1080, 0.75), Some((1440, 810)));
        assert_eq!(scaled_target_extent(1279, 719, 1.0), Some((1279, 719)));
    }
    #[test]
    fn scaled_target_extent_clamps_small_dimensions_and_rejects_zero_surface() {
        assert_eq!(scaled_target_extent(1, 1, 0.40), Some((1, 1)));
        assert_eq!(scaled_target_extent(0, 720, 0.75), None);
        assert_eq!(scaled_target_extent(1280, 0, 0.75), None);
    }
    #[test]
    fn scaled_target_extent_handles_non_finite_scale_safely() {
        assert_eq!(scaled_target_extent(800, 600, f32::NAN), Some((800, 600)));
    }
    #[test]
    fn frame_budget_is_calculated_safely() {
        assert_eq!(nanogl_core_target_frame_time_ns(60), 16_666_666);
        assert_eq!(nanogl_core_target_frame_time_ns(0), 0);
        assert_eq!(nanogl_core_target_frame_time_ns(10_000), 1_000_000);
    }
    #[test]
    fn manual_scale_disables_adaptive_mode() {
        nanogl_core_set_adaptive(true);
        let scale = nanogl_core_set_scale(0.65);
        assert!((scale - 0.65).abs() < 0.0001);
        assert!(!nanogl_core_is_adaptive());
        nanogl_core_set_adaptive(true);
    }
}
