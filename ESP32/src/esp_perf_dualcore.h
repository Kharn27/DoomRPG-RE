#pragma once
#include "esp_perf_dualcore_sample.h"
#ifndef DOOMRPG_PERF_DUALCORE
#define DOOMRPG_PERF_DUALCORE 1
#endif
#if DOOMRPG_PERF_DUALCORE
void EspPerfDualcore_begin();
void EspPerfDualcore_phase(P7Phase next);
void EspPerfDualcore_report(bool gameplay);
#else
inline void EspPerfDualcore_begin() {}
inline void EspPerfDualcore_phase(P7Phase) {}
inline void EspPerfDualcore_report(bool) {}
#endif
