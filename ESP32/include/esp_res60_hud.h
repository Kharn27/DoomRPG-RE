#ifndef DOOMRPG_ESP32_RES60_HUD_H
#define DOOMRPG_ESP32_RES60_HUD_H

#include <stddef.h>
#include "esp_native_gameplay_hud.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EspRes60HudReport_s {
    EspNativeGameplayHudStats source;
    uint32_t topFNV;
    uint32_t bottomFNV;
} EspRes60HudReport;

/* HD runner-only composition boundary for the real canonical base HUD.
 * Paints only its two 24-row target bands; never consumes dirty requests,
 * installs HUD/session state or presents. Failure may leave partial band
 * pixels, which the caller must not present. World pixels are untouched. */
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
int EspRes60Hud_composeBase(uint16_t* framebuffer, size_t bytes,
    const EspNativeGameplayHudModel* model, EspRes60HudReport* report);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
/* Repaint only the canonical top base. Caller has already validated
 * and retained the complete bottom-band model/pixels/backing lease. */
int EspRes60Hud_composeTop(uint16_t* framebuffer,size_t bytes,
    EspNativeGameplayHudStats* stats);
#endif
#endif

#ifdef __cplusplus
}
#endif
#endif
