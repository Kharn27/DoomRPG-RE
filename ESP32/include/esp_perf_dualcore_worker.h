#pragma once
#include <stddef.h>
#include <stdint.h>
#ifndef DOOMRPG_PERF_DUALCORE
#define DOOMRPG_PERF_DUALCORE 1
#endif
#ifndef DOOMRPG_PERF_DUALCORE_WORKER
#define DOOMRPG_PERF_DUALCORE_WORKER DOOMRPG_PERF_DUALCORE
#endif
/* One owner. Start -> join before any framebuffer write or release.
 * False means no lease. kind=0 preflight, kind=1 LCD shadow. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_DUALCORE && DOOMRPG_PERF_DUALCORE_WORKER
#ifdef __cplusplus
extern "C" {
#endif
int EspP7Worker_start(const void* pixels,size_t bytes,unsigned kind);
uint32_t EspP7Worker_join(void);
#ifdef __cplusplus
}
#endif
#else
static inline int EspP7Worker_start(const void* pixels,size_t bytes,unsigned kind) {
    (void)pixels; (void)bytes; (void)kind; return 0;
}
static inline uint32_t EspP7Worker_join(void) { return 0U; }
#endif
