#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
uint32_t nanogl_core_abi_version(void);
float nanogl_core_clamp_scale(float scale);
float nanogl_core_set_scale(float scale);
float nanogl_core_get_scale(void);
void nanogl_core_record_frame(uint64_t frame_time_ns);
uint64_t nanogl_core_frame_count(void);
uint64_t nanogl_core_last_frame_time_ns(void);
uint64_t nanogl_core_average_frame_time_ns(void);
void nanogl_core_reset_telemetry(void);
uint64_t nanogl_core_target_frame_time_ns(uint32_t target_fps);
#ifdef __cplusplus
}
#endif
