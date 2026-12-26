#pragma once
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
uint32_t nanogl_core_abi_version(void);
float nanogl_core_clamp_scale(float scale);
float nanogl_core_set_scale(float scale);
float nanogl_core_get_scale(void);
void nanogl_core_set_adaptive(bool enabled);
bool nanogl_core_is_adaptive(void);
float nanogl_core_adaptive_update(uint64_t frame_time_ns, uint32_t target_fps);
void nanogl_core_record_frame(uint64_t frame_time_ns);
uint64_t nanogl_core_frame_count(void);
uint64_t nanogl_core_last_frame_time_ns(void);
uint64_t nanogl_core_target_frame_time_ns(uint32_t target_fps);
#ifdef __cplusplus
}
#endif
