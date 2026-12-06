#pragma once
#include "esp_perf_dualcore_sample.h"
#include "esp_perf_dualcore_lcd.h"
#ifndef DOOMRPG_PERF_DUALCORE
#define DOOMRPG_PERF_DUALCORE 1
#endif
#if DOOMRPG_PERF_DUALCORE
void EspPerfDualcore_begin();
void EspPerfDualcore_phase(P7Phase next);
void EspPerfDualcore_report(bool gameplay);
bool EspPerfDualcore_lcdBegin(P7LcdSample& sample);
void EspPerfDualcore_lcdEnd(const P7LcdSample& sample);
#else
inline void EspPerfDualcore_begin() {}
inline void EspPerfDualcore_phase(P7Phase) {}
inline void EspPerfDualcore_report(bool) {}
inline bool EspPerfDualcore_lcdBegin(P7LcdSample&) { return false; }
inline void EspPerfDualcore_lcdEnd(const P7LcdSample&) {}
#endif
