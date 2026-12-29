#ifndef DOOMRPG_ESP32_PICKUP_MINIATURE_H
#define DOOMRPG_ESP32_PICKUP_MINIATURE_H

#include <stdint.h>
#include "esp_world_scanout_receipt.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_PICKUP_MINI_SIZE 24U
#define ESP_PICKUP_MINI_PIXELS (ESP_PICKUP_MINI_SIZE * ESP_PICKUP_MINI_SIZE)
#define ESP_PICKUP_MINI_MASK_BYTES ((ESP_PICKUP_MINI_PIXELS + 7U) / 8U)
#define ESP_PICKUP_MINI_FIFO_CAP 16U

/* Presentation-only RGB565 lift for the tiny 20x20 pickup glyph. Approx.
 * +50% per nonzero channel, saturating at native channel maximum. Black
 * outline, source hue, transparent mask and the world renderer stay intact.
 * Integer-only: evaluated once per decoded icon pixel, never per blink. */
static inline uint16_t EspPickupMini_brighten565(uint16_t source) {
    uint32_t r = (uint32_t)(source >> 11);
    uint32_t g = (uint32_t)((source >> 5) & 63U);
    uint32_t b = (uint32_t)(source & 31U);
    r = (r * 3U + 1U) / 2U;
    g = (g * 3U + 1U) / 2U;
    b = (b * 3U + 1U) / 2U;
    if (r > 31U) r = 31U;
    if (g > 63U) g = 63U;
    if (b > 31U) b = 31U;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

/* Fit the actual PAK bitshape in the miniature, including upscaling
 * source art smaller than the canvas. Keeping native dimensions would only
 * increase invisible padding for e.g. a 12px pickup. Nearest-neighbor
 * sampling occurs downstream, with source aspect ratio preserved. */
static inline int EspPickupMini_fitDimensions(
    uint32_t width, uint32_t height,
    uint32_t* outWidth, uint32_t* outHeight) {
    uint32_t maxDim;
    uint32_t drawW, drawH;
    if (outWidth == 0 || outHeight == 0 ||
        width == 0U || height == 0U ||
        width > 64U || height > 64U) return 0;
    maxDim = width > height ? width : height;
    drawW = (width * ESP_PICKUP_MINI_SIZE + maxDim / 2U) / maxDim;
    drawH = (height * ESP_PICKUP_MINI_SIZE + maxDim / 2U) / maxDim;
    if (drawW == 0U) drawW = 1U;
    if (drawH == 0U) drawH = 1U;
    if (drawW > ESP_PICKUP_MINI_SIZE ||
        drawH > ESP_PICKUP_MINI_SIZE) return 0;
    *outWidth = drawW;
    *outHeight = drawH;
    return 1;
}

/* Match the visual identity of the pickup, not the immutable container
 * record. Destroyed crates keep their original BSP sprite but the native
 * crate overlay substitutes a new effective entity-def tile in the renderer.
 * Monster drops pass their def tile as sourceLogical with transformed=0.
 * CROSS even IDs use the actual art frame at logical-1. Cosmetic fail-closed. */
static inline int EspPickupMini_resolveVisualLogical(
    uint16_t sourceLogical,
    uint16_t effectiveDefTile,
    int transformed,
    uint16_t* outLogical) {
    uint16_t logical = transformed ? effectiveDefTile : sourceLogical;
    if (outLogical == 0 || logical >= 256U) return 0;
    if (logical >= 82U && logical <= 90U && (logical & 1U) == 0U)
        --logical;
    *outLogical = logical;
    return 1;
}

/* Cosmetic-only FIFO; all calls are on the native gameplay loop task. */
void EspPickupMini_reset(void);
void EspPickupMini_enqueue(uint16_t sourceLogical);
void EspPickupMini_markFreshFrame(void);
/* Opaque screen takeover: retain FIFO and restart the current phase on return. */
void EspPickupMini_suspend(void);
void EspPickupMini_beforePresent(uint32_t nowMs);
void EspPickupMini_afterPresent(uint32_t nowMs);
int EspPickupMini_due(uint32_t nowMs);

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
typedef struct EspPickupMiniTestSnapshot_s {
    uint32_t phaseAtMs;
    uint16_t logical;
    uint8_t phase, awaiting, lit, active, pending, presentedMask, ackCount, pixelsExact, pixelMask, freshMask;
    uint32_t ackAt[6], ackLcd[6];
} EspPickupMiniTestSnapshot;
int EspPickupMini_cydTestSnapshot(EspPickupMiniTestSnapshot* out);
#endif

/* Borrowed, fresh-raster-only candidate. The outer serialized frame owner
 * supplies non-overlapping scratch, distinct from the framebuffer and other
 * owners. Art is needed only for a FIFO decode; underlay only for an ON
 * phase. Neither buffer is resident or allocated here. Aborting discards
 * the candidate raster: the caller must recompose any recovery frame.
 * Keep all scratch alive and unchanged through logical publication. */
typedef struct EspPickupMiniCandidateArt_s {
    uint16_t colors[ESP_PICKUP_MINI_PIXELS];
    uint8_t mask[ESP_PICKUP_MINI_MASK_BYTES];
} EspPickupMiniCandidateArt;

typedef struct EspPickupMiniFreshCandidate_s {
    EspPickupMiniCandidateArt* art;
    uint16_t* underlay;
    uint16_t* framebuffer;
    uint32_t baselineFNV;
    uint16_t logical;
    uint8_t head, count, active, phase, awaiting;
    uint8_t started, artWritten, lit, ready, ended;
} EspPickupMiniFreshCandidate;

/* out is a fresh, disposable plan; underlay has 576 uint16_t if supplied.
 * Read-only with respect to the live PickupMini owner; may paint candidate
 * pixels and use the existing bounded PAK decoder. */
int EspPickupMini_prepareFreshCandidate(
    uint32_t nowMs, EspPickupMiniCandidateArt* art, uint16_t* underlay,
    EspPickupMiniFreshCandidate* out);
/* Revalidate before any irreversible logical publication. The fingerprint
 * is a consistency check, NOT a generation token; the outer owner must
 * guarantee no reentry, reset, owner mutation or framebuffer replacement. */
int EspPickupMini_canCommitFreshCandidate(const EspPickupMiniFreshCandidate* candidate);
/* Call only after a strict receipt AND successful outer logical commit.
 * Consumes the plan even on refusal; never retries a failed receipt. */
int EspPickupMini_commitFreshCandidate(
    EspPickupMiniFreshCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt, uint32_t presentedAtMs);
void EspPickupMini_abortFreshCandidate(EspPickupMiniFreshCandidate* candidate);

/* Read-only admission for an invisible continuation frame reuse. */
int EspPickupMini_moveFrameQuiet(void);

#ifdef __cplusplus
}
#endif
#endif
