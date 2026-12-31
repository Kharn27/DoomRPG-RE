#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_PROJECTION_OVERLAY_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_PROJECTION_OVERLAY_H

#include <stdint.h>
#include "esp_native_gameplay_hud_direction.h"
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ARCH-RC7: explicit final read-only composition atop ActionEngine's
 * fire/destructible projection. Order is stable: ActionEngine base, then
 * resource-consumed hiding + monster attack pose (visual); or crate overlay,
 * then consumed link/order suppression (entity). A base failure returns zero
 * without running later overlays. No BSP/topology mutation or allocation.
 * Caller selects this projected view deliberately; raw topology stays raw. */
int EspNativeGameplayProjectionOverlay_getVisualState(
    uint32_t spriteIndex, uint8_t* outVisualState);
int EspNativeGameplayProjectionOverlay_getEntity(
    uint32_t spriteIndex, uint8_t* outType, uint8_t* outSubType,
    uint16_t* outLinkState, uint16_t* outLinkOrder);

/* ARCH-RC5: after the compass owner has completed and closed its PAK lease,
 * refresh the projected live-player bottom HUD only when its immutable view is
 * dirty. No additional framebuffer, heap owner, gameplay mutation, or turn.
 * Zero signals the same fail-closed rendering failure as the former --wrap. */
int EspNativeGameplayProjectionOverlay_afterHudDirectionRender(
    uint8_t angle,
    EspNativeGameplayHudDirectionStats* outStats);

/* Candidate-only bottom HUD raster. One in-flight process-local transaction
 * is authorized by caller pointer + epoch + integrity seal, not a
 * caller-forgeable painted bit. Copies cannot publish or cancel the session.
 * Serialized caller supplies fresh pixels and excludes owner mutations/reentry
 * until commit or abort. Active pain is deliberately refused; its independent
 * presentation lease is not staged here. Failed raster/abort requires fresh
 * framebuffer recovery, not pixel rollback. No new resident HUD image or
 * framebuffer. Commit only after full scanout AND outer publication.
 * The caller must present exactly this frame and exclude other painters.
 * An indeterminate LCD transfer requires fresh-frame recovery. */
typedef struct EspNativeProjectionHudCandidate_s {
    const void* framebuffer;
    uint32_t beforePlayer, beforePain, player, pain;
    uint32_t epoch, seal;
    uint8_t beforeMap, map, painted, angle;
} EspNativeProjectionHudCandidate;
int EspNativeGameplayProjectionOverlay_paintCandidate(
    uint8_t angle, EspNativeGameplayHudDirectionStats* stats,
    EspNativeProjectionHudCandidate* candidate);
int EspNativeGameplayProjectionOverlay_commitCandidate(
    EspNativeProjectionHudCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt);
void EspNativeGameplayProjectionOverlay_abortCandidate(
    EspNativeProjectionHudCandidate* candidate);
/* Read-only serialized admission: legacy compass/status must not repaint
 * or acknowledge while an outer HUD candidate owns speculative pixels. */
int EspNativeGameplayProjectionOverlay_candidateActive(void);

#ifdef __cplusplus
}
#endif
#endif
