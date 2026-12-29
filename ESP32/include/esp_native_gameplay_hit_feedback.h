#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_HIT_FEEDBACK_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_HIT_FEEDBACK_H

#include <stdint.h>
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Presentation-only player->monster impact cue.
 *
 * The combat owner may provisionally arm the cue immediately before its attack
 * frame so blood is painted on the same physical frame as pain/death. If that
 * render transaction fails, cancel() is called before the rollback redraw.
 * Neither operation mutates combat state or consumes gameplay RNG.
 */
int EspNativeGameplayHitFeedback_arm(uint32_t sequence,
                                     uint16_t spriteIndex,
                                     uint8_t weaponIndex,
                                     uint8_t distance,
                                     int32_t healthBefore,
                                     int32_t armorBefore,
                                     int32_t totalDamage,
                                     int32_t totalArmorDamage);
int EspNativeGameplayHitFeedback_cancel(uint32_t sequence);

/* Caller-owned serialized fresh WORLD raster. A candidate may represent
 * a quiet/expired cue without acknowledging expiry. Active HIT uses the
 * historical particle geometry and paint-time lease anchor; no live owner
 * bytes change before full scanout AND outer logical publication. The caller
 * excludes other painters, timer service, arm/cancel/reset and map changes.
 * Fingerprints are consistency witnesses, not a security or frame-generation
 * token. Abort discards metadata only; recover speculative pixels by redraw.
 * GIB, player pain, flash and physical coordination are separate layers. */
typedef struct EspNativeGameplayHitPaintCandidate_s {
    const void* framebuffer;
    uint32_t arena, monsterFNV, ownerFNV, paintAtMs;
    uint32_t clearAtMs, pixels, mode, seal;
} EspNativeGameplayHitPaintCandidate;

int EspNativeGameplayHitFeedback_paintCandidate(
    uint32_t nowMs, EspNativeGameplayHitPaintCandidate* candidate);
int EspNativeGameplayHitFeedback_canCommitPaintCandidate(
    const EspNativeGameplayHitPaintCandidate* candidate);
int EspNativeGameplayHitFeedback_commitPaintCandidate(
    EspNativeGameplayHitPaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt);
void EspNativeGameplayHitFeedback_abortPaintCandidate(
    EspNativeGameplayHitPaintCandidate* candidate);

#ifdef __cplusplus
}
#endif

#endif
