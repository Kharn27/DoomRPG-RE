#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_ACTION_PAINT_CANDIDATE_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_ACTION_PAINT_CANDIDATE_H

#include "esp_native_gameplay_facing_label.h"
#include "esp_native_gameplay_status_message.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Fresh WORLD top-bar only. The caller owns a freshly rendered framebuffer,
 * serialization (including timer service, reset, map and owner mutation),
 * outer admission, physical receipt and final logical publication. A pointer
 * and fingerprint are consistency witnesses, not a frame generation ID.
 * Active/pending flash or directional work is deliberately unsupported here.
 * No legacy markFreshFrame or HUD status acknowledgment may run in this scope. */
typedef struct EspNativeGameplayActionPaintCandidate_s {
    EspNativeGameplayFacingPaintCandidate facing;
    EspNativeGameplayStatusPaintCandidate status;
    const void* framebuffer;
    uint32_t actionFNV;
    uint8_t source;
    uint8_t kind;
    uint8_t ready;
    uint8_t painted;
} EspNativeGameplayActionPaintCandidate;

int EspNativeGameplayActionEngine_preparePaintCandidate(
    EspNativeGameplayActionPaintCandidate* candidate);
int EspNativeGameplayActionEngine_paintCandidate(
    EspNativeGameplayActionPaintCandidate* candidate);
int EspNativeGameplayActionEngine_canCommitPaintCandidate(
    const EspNativeGameplayActionPaintCandidate* candidate);
int EspNativeGameplayActionEngine_commitPaintCandidate(
    EspNativeGameplayActionPaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt, uint32_t presentedAtMs);
void EspNativeGameplayActionEngine_abortPaintCandidate(
    EspNativeGameplayActionPaintCandidate* candidate);

#ifdef __cplusplus
}
#endif
#endif
