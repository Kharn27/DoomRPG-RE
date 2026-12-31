#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_HUD_DIRECTION_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_HUD_DIRECTION_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EspNativeGameplayHudDirectionStats_s {
    uint32_t packReads;
    uint32_t bytesRead;
    uint32_t rowsRead;
    uint32_t pixelsWritten;
    uint8_t angle;
    uint8_t resourcesValidated;
    uint8_t rendered;
    uint8_t reserved;
} EspNativeGameplayHudDirectionStats;

/* Repaint only the exact bottom-HUD compass dirty rectangle for one cardinal
 * angle. The horizontal range is derived from the real o.bmp arrow width plus
 * the one-character a.bmp direction glyph, so neighboring ammo/icon pixels are
 * never cleared. The background is reconstructed from the same 20x20 k.bmp
 * tile phase used by the hardware-proven full HUD. No HUD/game/player legacy
 * owner is touched. */
int EspNativeGameplayHudDirection_render(
    uint8_t angle,
    EspNativeGameplayHudDirectionStats* outStats);

/* Raster only: no StatusMessage acknowledgement or player projection hook.
 * Uses the existing bounded transient BMP workspace. On failure pixels may
 * be partial; the enclosing fresh-frame transaction must recover them. */
int EspNativeGameplayHudDirection_paintCandidate(
    uint8_t angle, EspNativeGameplayHudDirectionStats* outStats);

#ifdef __cplusplus
}
#endif

#endif
