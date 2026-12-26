#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_GIB_FX_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_GIB_FX_H

#include <stdint.h>
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Adopt an already-restored checkpoint monster state without replaying death
 * presentation. Existing dead monsters are marked as historical in the bounded
 * GIB FX owner; monsters that are alive remain eligible for a future real death
 * burst. No gameplay, RNG, topology or renderer state is mutated.
 */
int EspNativeGameplayGibFx_adoptCheckpointState(void);

/* Stateless capture-shaped EV_SPAWNPARTICLES family 3 overlay. The event
 * continuation owns time; this painter owns no lease, RNG or world mutation. */
int EspNativeGameplayGibFx_paintCapture(uint32_t operand, uint32_t ageMs,
    uint32_t durationMs, uint32_t seed);

/* Paint only the already-active burst with a warm atlas. Caller serializes
 * presentation, supplies a fresh WORLD framebuffer and discards speculative
 * pixels on failure. Clear or discard the value to abort. Commit follows
 * full transfer and outer logical publication. New bursts and fallback
 * are handled by the ordinary presenter. */
typedef struct EspNativeGameplayGibRepaintCandidate_s {
    void* framebuffer;
    uint32_t ownerFNV;
    uint32_t berserk;
    uint32_t pixels;
    uint32_t seal;
} EspNativeGameplayGibRepaintCandidate;

int EspNativeGameplayGibFx_paintRepaintCandidate(
    uint32_t nowMs, EspNativeGameplayGibRepaintCandidate* candidate);
int EspNativeGameplayGibFx_canCommitRepaintCandidate(
    const EspNativeGameplayGibRepaintCandidate* candidate);
int EspNativeGameplayGibFx_commitRepaintCandidate(
    EspNativeGameplayGibRepaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt);

/* Operation on a fresh settled WORLD raster. 0 = refused before painting
 * (ordinary presentation may proceed); 1 = presented and acknowledged;
 * -1 = speculative raster or transfer failed, caller must recover by redraw.
 * Existing effects only; unsupported owner states retain their ordinary route. */
int EspNativeGameplayGibFx_presentFreshWorldCandidate(uint32_t nowMs);

/* Read-only admission for an invisible continuation frame reuse. */
int EspNativeGameplayGibFx_moveFrameQuiet(void);

#ifdef __cplusplus
}
#endif

#endif
