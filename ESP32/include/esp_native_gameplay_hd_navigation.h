#ifndef DOOMRPG_ESP32_HD_NAVIGATION_H
#define DOOMRPG_ESP32_HD_NAVIGATION_H
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "cyd_test_live.h"
#ifdef __cplusplus
extern "C" {
#endif
/* 0=fatal; 1=continue; 2=exit via native MENU action. */
int EspNativeHDNavigation_start(void);
int EspNativeHDNavigation_service(const CydTestLive* session);
void EspNativeHDNavigation_stop(void);
#ifdef __cplusplus
}
#endif
#endif
#endif
