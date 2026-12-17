#ifndef DOOMRPG_ESP32_NATIVE_SPRITE_RENDERER_H
#define DOOMRPG_ESP32_NATIVE_SPRITE_RENDERER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Render_s;
struct EspPlayerViewState_s;

typedef struct EspNativeSpriteStats_s {
    uint32_t objects;
    uint32_t hidden;
    uint32_t unsupported;
    uint32_t bspCandidates;
    uint32_t bspRejected;
    uint32_t mode0Objects;
    uint32_t mode7Objects;
    uint32_t nearCulled;
    uint32_t clipCulled;
    uint32_t draws;
    uint32_t spanRuns;
    uint32_t pixelsDrawn;
    uint32_t mode7Pixels;
    uint32_t wallOccludedColumns;
    uint32_t frameLoads;
    uint32_t uniqueLogical;
    uint32_t frameBytes;
    uint32_t maxFrameBytes;
    uint32_t packReads;
    uint32_t glowDeferred;
    uint32_t glowCompanions;
    uint32_t glowDraws;
    uint32_t glowNearCulled;
    uint32_t glowClipCulled;
    uint32_t glowSpanRuns;
    uint32_t glowPixels;
    uint32_t glowWallOccludedColumns;
    uint32_t glowFrameLoads;
    uint32_t glowFrameBytes;
    uint32_t glowMaxFrameBytes;
    uint32_t depthNodes;
    uint32_t depthLeaves;
    uint32_t depthNodeCulled;
    uint32_t depthLines;
    uint32_t depthBackfaceCulled;
    uint32_t depthClipCulled;
    uint32_t depthOccluders;
    uint32_t depthSpriteSpans;
    uint32_t orderFNV1a;
    uint32_t ambientCandidates;
    uint32_t ambientFastCandidates;
    uint32_t ambientRapidCandidates;
    /* FIRE-VIS-P2: first pixel-visible BSP fire in this composed frame.
     * Reporting only; no PAK buffer or decoded texture survives a render. */
    uint32_t fireRasterCount;
    uint32_t fireSampleMs;
    uint16_t fireSampleIndex;
    uint16_t fireSampleLogical;
    uint16_t fireSampleActual;
    uint8_t fireSamplePhase;
} EspNativeSpriteStats;

/*
 * Map-generic native sprite renderer.
 *
 * BSP visibility and wall-column depth come from EspNativeBspVisibility.
 * Base billboards preserve the recovered render modes 0/7; renderer-owned glow
 * companions are emitted in the same sorted view-sprite sequence. Logical IDs
 * remain sparse ownership keys while physical bitshape IDs and packed texels
 * are resolved through bounded PAK reads. Render projection scratch is restored
 * exactly before return.
 */
/* Visual-only idle cadence; suspend on a failed render until next world frame. */
int EspNativeSpriteRenderer_ambientDue(uint32_t nowMs);
void EspNativeSpriteRenderer_suspendAmbient(void);
void EspNativeSpriteRenderer_resetAmbient(void);
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "esp_native_subtype10_terminal.h"
typedef struct EspNativeSubtype10TerminalWitness_s {
    EspNativeSubtype10TerminalState state;
    uint32_t sourceMs, startedMs, selectedMs, lastSelectedMs;
    uint16_t sprite;
    uint8_t beforePose, initialPose, selectedPose;
    uint8_t active, committed, selected, rasterized;
    uint8_t lastSelected, lastPose, lastRaster;
} EspNativeSubtype10TerminalWitness;
/* One diagnostic-only settled movement lease, never an entity/save owner. */
int EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite);
void EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite);
void EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite);
void EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void);
int EspNativeSpriteRenderer_cydTestSubtype10Terminal(
    EspNativeSubtype10TerminalWitness* out);
#endif
int EspNativeSpriteRenderer_render(struct Render_s* render,
                                   EspNativeSpriteStats* outStats);

/* Candidate definitive raster only: exact open capture, no live Automap
 * publication or ambient/terminal presentation acknowledgement.
 * Any failure invalidates the borrowed collection. No production caller. */
struct EspNativeSubtype10FrameCollection_s;
int EspNativeSpriteRenderer_renderCollected(
    struct Render_s* render,
    struct EspNativeSubtype10FrameCollection_s* collection,
    EspNativeSpriteStats* outStats);

/* The 20x20 collectible icon uses the same PAK bitshape decoder as
 * normal world sprites, without a persistent texture atlas. */
#include "esp_native_gameplay_pickup_miniature.h"
int EspNativeSpriteRenderer_decodePickupMini(
    uint16_t logical,
    uint16_t colors[ESP_PICKUP_MINI_PIXELS],
    uint8_t opaque[ESP_PICKUP_MINI_MASK_BYTES]);

/* One optional source bitshape impact at the center of the 160x80
 * first-person world. Render from original PAK logical 180..190 + frame 0..2,
 * without keeping decoded source pixels across frames; backed by the same
 * production mask/texel decoder as the native 3D renderer.
 * Returns painted pixel count, -1 for absent asset/invalid/owner busy.
 * Never changes the legacy monster/weapon path, view, BSP or RNG. */
int EspNativeSpriteRenderer_paintPlayerImpact(
    uint16_t* framebuffer, uint32_t width, uint32_t height,
    uint16_t logical, uint8_t animation);

/* No activation or automap publication for intermediate visual poses. */
int EspNativeSpriteRenderer_renderVisual(
    struct Render_s* render,
    const struct EspPlayerViewState_s* pose,
    EspNativeSpriteStats* outStats);


typedef struct EspNativeSpriteTransient_s {
    int16_t worldX;
    int16_t worldY;
} EspNativeSpriteTransient;

/* Bounded transient world billboards composed by the same native sprite
 * renderer after immutable map sprites. Gameplay owns lifetime/timing and the
 * caller-owned batch storage; renderTurn() consumes the pointer synchronously.
 * The single-item helper remains for crate traps and other one-shot effects. */
int EspNativeSpriteRenderer_armTransient(uint16_t logical,
                                         uint8_t animation,
                                         int16_t worldX,
                                         int16_t worldY);
int EspNativeSpriteRenderer_armTransientBatch(
    uint16_t logical,
    uint8_t animation,
    const EspNativeSpriteTransient* items,
    uint8_t count);
void EspNativeSpriteRenderer_clearTransient(void);
/* Sample the active type-1 transient shake in esp_timer milliseconds.
 * No state mutation; expired, cleared or unrelated leases return zero. */
int EspNativeSpriteRenderer_blastShakeOffsets(uint32_t nowMs,
                                               int8_t* outX, int8_t* outY);

#ifdef __cplusplus
}
#endif

#endif
