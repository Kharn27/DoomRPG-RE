#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DoomRPG.h"
#include "Render.h"
#include "esp_native_trig.h"
#include "esp_render_geometry_primitives.h"
#include "esp_native_dynamic_clip.h"
#include <esp_timer.h>

#include "esp_asset_pack.h"
#include "doomrpg_log.h"
#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_bsp_visibility.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_perf_move_visibility.h"
#endif
#include "esp_native_sprite_visual_legacy.h"
#include "esp_native_graphics_catalog.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_revival_fx.h"
#include "esp_native_subtype10_frame_collection.h"
#include "esp_native_fire_visual.h"
#include "esp_native_ambient_sprite.h"
#include "esp_native_sprite_mask.h"
#include "esp_native_sprite_variant.h"
#include "esp_native_first_frame.h"
#include "esp_player_view_state.h"
#include "platform_video_config.h"
#if DOOMRPG_RES60_P43_BILLBOARDS
#include "esp_res60_billboard.h"
#include "esp_res60_billboard_raster.h"
#if DOOMRPG_RES60_P44_SHARED_SPRITES
#include "esp_res60_sprite_depth_blocks.h"
#endif
#if defined(ARDUINO) && defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER && defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_native_dynamic_line_render.h"
#endif
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include "esp_native_gameplay_player_resources.h"
#endif
#include "esp_res60_oriented_raster.h"
#endif

#define MAP_HEADER 16U
#define PALETTE_HEADER 4U
#define TEXEL_HEADER 4U
#define PAIR_BYTES 8U
#define SHAPE_HEADER 12U
#define MAX_VISIBLE_SPRITES 64U
#define MAX_DIM 64
#define MAX_MASK 512U
#define MAX_TEXELS 2048U
#define SCREEN_W 160
#define SCREEN_H 80

#define VISUAL_MASK 0x0001fe00UL
#define HIDDEN 0x00010000UL
#define TILE 0x00040000UL
#define CROSS 0x04000000UL
#define SKIP_RESOURCE 0x20000000UL
#define FIXED_ANIM 0x80000000UL
#define SORT_BIAS 0x01000000UL
#define FLIP_HORIZONTAL 0x02000000UL
#define TWO_SIDED 0x08000000UL
#define ORIENT_NORTH 0x00080000UL
#define ORIENT_SOUTH 0x00100000UL
#define ORIENT_EAST 0x00200000UL
#define ORIENT_WEST 0x00400000UL
#define ORIENT_MASK 0x00780000UL
#define ENEMY_TYPE 1U
#define RENDER_MODE_NORMAL 0U
#define RENDER_MODE_ADD 7U
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#ifndef DOOMRPG_PERF_NEAR_LOAD
#define DOOMRPG_PERF_NEAR_LOAD 1
#endif
#endif

/* A single reusable trace profile selects one immutable map sprite index.
 * Observe values already read by production: no extra gameplay getters, state,
 * buffers, activation, or RNG calls. INFO/bringup omit this instrumentation. */
#if defined(DOOMRPG_ESP32_TRACE_SPRITE)
#define TRACE_SPRITE(index, ...) do { \
    if ((uint32_t)(index) == (uint32_t)DOOMRPG_ESP32_TRACE_SPRITE) \
        printf(__VA_ARGS__); \
} while (0)
#else
#define TRACE_SPRITE(index, ...) do { } while (0)
#endif

typedef struct Sources_s {
    EspAssetPackEntry mappings;
    EspAssetPackEntry palettes;
    EspAssetPackEntry bitshapes;
    EspAssetPackEntry wtexels;
    EspAssetPackEntry stexels;
    uint32_t texelPairs;
    uint32_t bitShapePairs;
    uint32_t textureIds;
    uint32_t spriteIds;
    uint32_t spritePairBase;
    uint32_t spriteIdBase;
    uint32_t paletteEntries;
    uint32_t wallBytes;
    uint32_t spriteBytes;
} Sources;

typedef struct Frame_s {
    uint16_t logical;
    uint16_t actual;
    uint32_t texelOffset;
    int xMin;
    int xMax;
    int yMin;
    int yMax;
    int width;
    int height;
    int pitch;
    uint32_t maskBytes;
    uint32_t active;
    uint32_t packedBytes;
    uint16_t palette[16];
    uint16_t prefix[MAX_DIM + 1];
    uint8_t mask[MAX_MASK];
    uint8_t texels[MAX_TEXELS];
} Frame;

typedef struct Order_s {
    uint16_t index;
    uint16_t logical;
    uint32_t info;
    int32_t sortZ;
} Order;

typedef struct Scratch_s {
    int viewCos_;
    int viewSin_;
    int viewTransX;
    int viewSin;
    int viewCos;
    int viewTransY;
    int viewX;
    int viewY;
    int viewZ;
    int screenLeft;
    int screenTop;
    int screenRight;
    int screenBottom;
    short* pixels;
    int columnScale[SCREEN_W];
} Scratch;

/* Sprite projection/clipping uses local Line_t values, so this transactional
 * frame snapshot must never carry the retired Render_t::tmpLine. Keep the
 * heap-allocated scratch bounded on both 32-bit CYD and 64-bit host. */
_Static_assert(sizeof(Scratch) <= 740U,
               "sprite frame scratch must not retain desktop tmpLine");

typedef struct PersistentDropOrder_s {
    uint8_t slot;
    uint8_t reserved[3];
    int32_t sortZ;
} PersistentDropOrder;

typedef struct SpriteWorkspace_s {
    Frame frame;
    Order order[MAX_VISIBLE_SPRITES];
    PersistentDropOrder dropOrder[ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS];
    uint32_t seenLogical[8];
    EspNativeBspVisibilityState visibility;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    uint8_t rejected[ESP_NATIVE_BSP_REJECT_MEMO_BYTES];
#endif
} SpriteWorkspace;

typedef struct TransientWorldBatch_s {
    EspNativeSpriteTransient single;
    const EspNativeSpriteTransient* items;
    uint16_t logical;
    uint8_t animation;
    uint8_t count;
    uint8_t active;
    uint8_t blastShakeArmed;
    uint32_t blastStartedMs;
} TransientWorldBatch;

static TransientWorldBatch transientWorldBatch;
static uint8_t scratchOwnerLogged;

/* P2j: bounded diagnostic, one in sixteen successful render attempts.
 * No extra reads or geometry operations. All state is renderer-private;
 * timing is disabled before publishing stats or returning to gameplay. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#ifndef DOOMRPG_PERF_SPRITE_SAMPLE
#define DOOMRPG_PERF_SPRITE_SAMPLE 1
#endif
#if DOOMRPG_PERF_SPRITE_SAMPLE
static struct {
    uint32_t ordinal, readUs, readCalls, loadUs, loadCalls, spanUs, spanCalls;
    uint32_t nearLoadsAvoided, clipPayloadsAvoided, boundsUs, boundsCalls, wallPayloadsAvoided;
    uint8_t active;
} spritePerf;
#define P2J_START(name) const int64_t name = spritePerf.active ? esp_timer_get_time() : 0LL
#define P2J_ACCUM(name, field, calls) do { if (spritePerf.active) { \
    spritePerf.field += (uint32_t)(esp_timer_get_time() - (name)); \
    ++spritePerf.calls; } } while (0)
#define P2J_STAMP(name) do { if (spritePerf.active) (name) = esp_timer_get_time(); } while (0)
#else
#define P2J_START(name) do { } while (0)
#define P2J_ACCUM(name, field, calls) do { } while (0)
#define P2J_STAMP(name) do { } while (0)
#endif
#else
#define P2J_START(name) do { } while (0)
#define P2J_ACCUM(name, field, calls) do { } while (0)
#define P2J_STAMP(name) do { } while (0)
#endif

/* Bounded per-phase and per-object timing belongs to TRACE only.
 * Production INFO must not spend its first gameplay frames on timing/Serial. */
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
static uint8_t spritePhaseSampleCount;
#endif

/* Additional bounded breakdown of the map-wide admission scan. Timers
 * touch only already-executed operations, keep semantic access intact,
 * and are disabled after the same first 16 successful sprite renders. */
typedef struct SpriteOrderProbe_s {
    uint32_t recordUs;
    uint32_t leafQueryUs;
    uint32_t records;
    uint32_t hidden;
    uint32_t queried;
} SpriteOrderProbe;

static uint16_t le16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint32_t fnv(uint32_t h, const void* data, uint32_t n) {
    const uint8_t* p = (const uint8_t*)data;
    uint32_t i;
    for (i = 0U; i < n; ++i) {
        h ^= p[i];
        h *= 16777619U;
    }
    return h;
}

/* Keep the same source-palette conversion as the hardware-proven wall/base
 * sprite path. This milestone changes dependency ownership/order only. */
static uint16_t source565(uint16_t c) {
    return (uint16_t)(((c & 0x001fU) << 11) |
                      (c & 0x07e0U) |
                      ((c & 0xf800U) >> 11));
}

/* Renderer-owned presentation clock and visible candidates. No frame loop. */
static uint32_t ambientSampleMs, ambientPresentedMs;
static uint8_t ambientCandidates, ambientFastCandidates, ambientRapidCandidates;
static uint8_t ambientSuspended;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
static EspNativeSubtype10TerminalWitness subtype10Terminal, subtype10TerminalFrame;
static uint32_t subtype10LastSettledSampleMs;
void EspNativeSpriteRenderer_cydTestResetSubtype10Terminal(void) {
    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));
    memset(&subtype10TerminalFrame, 0, sizeof(subtype10TerminalFrame));
}
int EspNativeSpriteRenderer_cydTestStageSubtype10Terminal(uint16_t sprite) {
    EspMapSprite raw;
    uint8_t visual;
    uint32_t info;
    if (subtype10Terminal.active || !subtype10LastSettledSampleMs ||
        !EspMapRuntime_getMapSprite(sprite, &raw) ||
        !EspMapSpriteTopology_getVisualState(sprite, &visual) ||
        (visual & 0x80U)) return 0;
    info = (raw.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);
    const uint8_t before = EspNativeAmbientSprite_frame(info, 1U, 10U,
        sprite, subtype10LastSettledSampleMs);
    if (before != 0U && before != 3U) return 0;
    const uint32_t now = (uint32_t)(esp_timer_get_time()/1000LL);
    memset(&subtype10Terminal, 0, sizeof(subtype10Terminal));
    if (!EspNativeSubtype10Terminal_arrive(&subtype10Terminal.state,
        before, (uint8_t)(sprite & 255U), now)) return 0;
    subtype10Terminal.sprite = sprite;
    subtype10Terminal.beforePose = before;
    subtype10Terminal.initialPose = subtype10Terminal.state.pose;
    subtype10Terminal.sourceMs = subtype10LastSettledSampleMs;
    subtype10Terminal.startedMs = now;
    subtype10Terminal.active = 1U;
    return 1;
}
void EspNativeSpriteRenderer_cydTestCommitSubtype10Terminal(uint16_t sprite) {
    if (subtype10Terminal.active && subtype10Terminal.sprite == sprite)
        subtype10Terminal.committed = 1U;
}
void EspNativeSpriteRenderer_cydTestRollbackSubtype10Terminal(uint16_t sprite) {
    if (subtype10Terminal.active && !subtype10Terminal.committed &&
        subtype10Terminal.sprite == sprite)
        EspNativeSpriteRenderer_cydTestResetSubtype10Terminal();
}
int EspNativeSpriteRenderer_cydTestSubtype10Terminal(
    EspNativeSubtype10TerminalWitness* out) {
    if (!out || !subtype10Terminal.active || !subtype10Terminal.committed)
        return 0;
    *out = subtype10Terminal;
    return 1;
}
#endif
int EspNativeSpriteRenderer_ambientDue(uint32_t now) {
    return !ambientSuspended &&
           (EspNativeFirstFrame_indicatorDue(now) ||
            EspNativeAmbientSprite_due(now, ambientPresentedMs,
                                       ambientFastCandidates,
                                       ambientRapidCandidates,
                                       ambientCandidates));
}
void EspNativeSpriteRenderer_suspendAmbient(void) {
    ambientSuspended=1U;
    ambientCandidates=0U; ambientFastCandidates=0U; ambientRapidCandidates=0U;
}
void EspNativeSpriteRenderer_resetAmbient(void) {
    EspNativeSpriteRenderer_suspendAmbient();
    ambientSampleMs=0U; ambientPresentedMs=0U;
    ambientSuspended=0U;
}
static uint8_t spriteRenderMode(uint16_t logical) {
    return (logical == 136U || logical == 137U || logical == 144U)
               ? RENDER_MODE_ADD
               : RENDER_MODE_NORMAL;
}

int EspNativeSpriteRenderer_armTransient(uint16_t logical,
                                         uint8_t animation,
                                         int16_t worldX,
                                         int16_t worldY) {
    transientWorldBatch.single.worldX = worldX;
    transientWorldBatch.single.worldY = worldY;
    return EspNativeSpriteRenderer_armTransientBatch(
        logical, animation, &transientWorldBatch.single, 1U);
}

int EspNativeSpriteRenderer_armTransientBatch(
    uint16_t logical,
    uint8_t animation,
    const EspNativeSpriteTransient* items,
    uint8_t count) {
    if (logical >= 256U || animation > 7U || items == NULL || count == 0U ||
        count > 16U ||
        EspNativeGraphicsCatalog_findSprite(logical) == NULL) {
        return 0;
    }
    /* Every type-1 blast wave starts its own original 200ms shake.
     * The clock belongs to this transient lease; later phases never restart it. */
    if (logical == 180U && animation == 0U) {
        transientWorldBatch.blastStartedMs =
            (uint32_t)(esp_timer_get_time() / 1000LL);
        transientWorldBatch.blastShakeArmed = 1U;
    } else if (logical != 180U || transientWorldBatch.active == 0U ||
               transientWorldBatch.logical != 180U) {
        transientWorldBatch.blastShakeArmed = 0U;
    }
    transientWorldBatch.items = items;
    transientWorldBatch.logical = logical;
    transientWorldBatch.animation = animation;
    transientWorldBatch.count = count;
    transientWorldBatch.active = 1U;
    return 1;
}

void EspNativeSpriteRenderer_clearTransient(void) {
    memset(&transientWorldBatch, 0, sizeof(transientWorldBatch));
}

/* Legacy startShake(200,2,0): visual-only [-2,+1] per axis.
 * Sample at composition start; no extra present or gameplay RNG draws. */
int EspNativeSpriteRenderer_blastShakeOffsets(uint32_t nowMs,
                                               int8_t* outX, int8_t* outY) {
    uint32_t age, visual;
    if (outX == NULL || outY == NULL ||
        transientWorldBatch.active == 0U ||
        transientWorldBatch.logical != 180U ||
        transientWorldBatch.blastShakeArmed == 0U) return 0;
    age = nowMs - transientWorldBatch.blastStartedMs;
    if (age >= 200U) return 0;
    visual = (transientWorldBatch.blastStartedMs * 0x9e3779b9U) ^
             (age * 0x85ebca6bU) ^
             ((uint32_t)transientWorldBatch.animation * 0xc2b2ae35U);
    visual ^= visual >> 16;
    visual *= 0x7feb352dU;
    visual ^= visual >> 15;
    *outX = (int8_t)((int)(visual & 3U) - 2);
    *outY = (int8_t)((int)((visual >> 8) & 3U) - 2);
    return 1;
}

static uint16_t glowFor(uint16_t logical) {
    if (logical == 135U || logical == 140U) return 136U;
    if (logical == 131U) return 144U;
    return 0U;
}

static int isLegacyCrossLogical(uint16_t logical) {
    return logical >= 82U && logical <= 90U && (logical & 1U) == 0U;
}

static int readRange(const EspAssetPackEntry* entry,
                     uint32_t offset,
                     void* destination,
                     uint32_t bytes,
                     EspNativeSpriteStats* stats) {
    if (entry == NULL || destination == NULL || stats == NULL ||
        offset > entry->size || bytes > entry->size - offset) {
        return 0;
    }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_START(readStart);
#endif
    if (!EspAssetPack_readRange(entry, offset, destination, bytes)) return 0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_ACCUM(readStart, readUs, readCalls);
#endif
    ++stats->packReads;
    return 1;
}

static void saveScratch(Render_t* render, Scratch* scratch) {
    memset(scratch, 0, sizeof(*scratch));
    scratch->viewCos_ = render->viewCos_;
    scratch->viewSin_ = render->viewSin_;
    scratch->viewTransX = render->viewTransX;
    scratch->viewSin = render->viewSin;
    scratch->viewCos = render->viewCos;
    scratch->viewTransY = render->viewTransY;
    scratch->viewX = render->viewX;
    scratch->viewY = render->viewY;
    scratch->viewZ = render->viewZ;
    scratch->screenLeft = render->screenLeft;
    scratch->screenTop = render->screenTop;
    scratch->screenRight = render->screenRight;
    scratch->screenBottom = render->screenBottom;
    scratch->pixels = render->pixels;
    memcpy(scratch->columnScale, render->columnScale,
           sizeof(scratch->columnScale));
}

static void restoreScratch(Render_t* render, const Scratch* scratch) {
    render->viewCos_ = scratch->viewCos_;
    render->viewSin_ = scratch->viewSin_;
    render->viewTransX = scratch->viewTransX;
    render->viewSin = scratch->viewSin;
    render->viewCos = scratch->viewCos;
    render->viewTransY = scratch->viewTransY;
    render->viewX = scratch->viewX;
    render->viewY = scratch->viewY;
    render->viewZ = scratch->viewZ;
    render->screenLeft = scratch->screenLeft;
    render->screenTop = scratch->screenTop;
    render->screenRight = scratch->screenRight;
    render->screenBottom = scratch->screenBottom;
    render->pixels = scratch->pixels;
    memcpy(render->columnScale, scratch->columnScale,
           sizeof(scratch->columnScale));
}

static int scratchMatches(const Render_t* render, const Scratch* scratch) {
    return render != NULL && scratch != NULL &&
           render->viewCos_ == scratch->viewCos_ &&
           render->viewSin_ == scratch->viewSin_ &&
           render->viewTransX == scratch->viewTransX &&
           render->viewSin == scratch->viewSin &&
           render->viewCos == scratch->viewCos &&
           render->viewTransY == scratch->viewTransY &&
           render->viewX == scratch->viewX &&
           render->viewY == scratch->viewY &&
           render->viewZ == scratch->viewZ &&
           render->screenLeft == scratch->screenLeft &&
           render->screenTop == scratch->screenTop &&
           render->screenRight == scratch->screenRight &&
           render->screenBottom == scratch->screenBottom &&
           render->pixels == scratch->pixels &&
           memcmp(render->columnScale, scratch->columnScale,
                  sizeof(scratch->columnScale)) == 0;
}

static int setupDrawView(Render_t* render,
                         const EspPlayerViewState* view,
                         const EspNativeBspVisibilityState* visibility) {
    int sin_;
    int cos_;
    int viewX;
    int viewY;

    if (render == NULL || view == NULL || visibility == NULL ||
        render->framebuffer == NULL || render->columnScale == NULL ||
        render->screenWidth != SCREEN_W || render->screenHeight != SCREEN_H ||
        DOOMRPG_VIEWPORT_X != 0 || DOOMRPG_VIEWPORT_Y != 20) {
        return 0;
    }

    {
        const int32_t* const trig = EspNativeTrig_view();
        if (trig == NULL) return 0;
        sin_ = trig[view->viewAngle & 255];
        cos_ = trig[(view->viewAngle + 64) & 255];
    }
    viewX = view->viewX - ((16 * cos_) >> 16);
    viewY = view->viewY + ((16 * sin_) >> 16);

    render->viewX = viewX;
    render->viewY = viewY;
    render->viewZ = view->viewZ;
    render->viewCos_ = cos_;
    render->viewSin_ = -sin_;
    render->viewTransX = -((viewX * render->viewCos_) +
                           (viewY * render->viewSin_));
    render->viewSin = sin_;
    render->viewCos = cos_;
    render->viewTransY = -((viewX * render->viewSin) +
                           (viewY * render->viewCos));
    render->pixels = (short*)&render->framebuffer[
        render->pitch * DOOMRPG_VIEWPORT_Y +
        DOOMRPG_VIEWPORT_X * (int)sizeof(short)];
    render->screenLeft = 0;
    render->screenTop = 0;
    render->screenRight = SCREEN_W;
    render->screenBottom = SCREEN_H;
    memcpy(render->columnScale, visibility->columnScale,
           sizeof(visibility->columnScale));
    return 1;
}

static int initSources(Sources* sources, EspNativeSpriteStats* stats) {
    uint8_t mappingHeader[16];
    uint8_t paletteHeader[4];
    uint8_t wallHeader[4];
    uint8_t spriteHeader[4];
    uint32_t paletteBytes;
    uint32_t textureIdBase;
    uint64_t expected;

    memset(sources, 0, sizeof(*sources));
    if (!EspAssetPack_findEntry("mappings.bin", &sources->mappings) ||
        !EspAssetPack_findEntry("palettes.bin", &sources->palettes) ||
        !EspAssetPack_findEntry("bitshapes.bin", &sources->bitshapes) ||
        !EspAssetPack_findEntry("wtexels.bin", &sources->wtexels) ||
        !EspAssetPack_findEntry("stexels.bin", &sources->stexels) ||
        !readRange(&sources->mappings, 0U, mappingHeader,
                   sizeof(mappingHeader), stats) ||
        !readRange(&sources->palettes, 0U, paletteHeader,
                   sizeof(paletteHeader), stats) ||
        !readRange(&sources->wtexels, 0U, wallHeader,
                   sizeof(wallHeader), stats) ||
        !readRange(&sources->stexels, 0U, spriteHeader,
                   sizeof(spriteHeader), stats)) {
        return 0;
    }

    sources->texelPairs = le32(mappingHeader);
    sources->bitShapePairs = le32(mappingHeader + 4U);
    sources->textureIds = le32(mappingHeader + 8U);
    sources->spriteIds = le32(mappingHeader + 12U);
    paletteBytes = le32(paletteHeader);
    sources->wallBytes = le32(wallHeader);
    sources->spriteBytes = le32(spriteHeader);
    sources->spritePairBase = MAP_HEADER + sources->texelPairs * PAIR_BYTES;
    textureIdBase = sources->spritePairBase +
                    sources->bitShapePairs * PAIR_BYTES;
    sources->spriteIdBase = textureIdBase + sources->textureIds * 2U;
    expected = (uint64_t)sources->spriteIdBase +
               (uint64_t)sources->spriteIds * 2U;

    if (sources->texelPairs == 0U || sources->bitShapePairs == 0U ||
        sources->spriteIds == 0U || sources->texelPairs > 4096U ||
        sources->bitShapePairs > 4096U || sources->spriteIds > 4096U ||
        expected != sources->mappings.size || (paletteBytes & 1U) != 0U ||
        paletteBytes + PALETTE_HEADER != sources->palettes.size ||
        sources->wallBytes + TEXEL_HEADER != sources->wtexels.size ||
        sources->spriteBytes + TEXEL_HEADER != sources->stexels.size ||
        sources->wallBytes > UINT32_MAX / 2U) {
        return 0;
    }

    sources->paletteEntries = paletteBytes / 2U;
    return 1;
}

typedef struct FrameLocation_s {
    uint32_t shapeOffset;
    uint32_t paletteOffset;
} FrameLocation;

/* Bounds are sufficient for geometry; payload is needed only to rasterize. */
static int loadFrameBounds(const Sources* sources, uint16_t logical,
                           uint32_t animation, Frame* frame,
                           FrameLocation* location,
                           EspNativeSpriteStats* stats) {
    uint8_t idBytes[2];
    uint8_t pair[8];
    uint8_t header[12];
    uint32_t actual;
    uint32_t shapeOffset;
    int32_t sourceOffset;
    int32_t paletteOffset;

    if (logical >= sources->spriteIds || logical >= 256U ||
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        /* The preview owns no active graphics catalog. The immutable
         * BSP resource bitset admits only original map sprite IDs.
         * All mapping, palette, bitshape and texel bounds below remain
         * unchanged and are read from the current validated PAK. */
        (!EspNativeGraphicsCatalog_isReady()
            ? !EspMapRuntime_spriteRequired(logical)
            : EspNativeGraphicsCatalog_findSprite(logical) == NULL)) {
#else
        EspNativeGraphicsCatalog_findSprite(logical) == NULL) {
#endif
        return 0;
    }

    /* P3m: bounds-only admission needs the scalar header, not payload.
     * A successful payload read overwrites every live mask/texel byte,
     * prefix[0..width] and all 16 palette entries before any consumer.
     * Failure is never drawable; unused array tails are not observable. */
    memset(frame, 0, offsetof(Frame, palette));
    if (!readRange(&sources->mappings,
                   sources->spriteIdBase + (uint32_t)logical * 2U,
                   idBytes, sizeof(idBytes), stats)) {
        return 0;
    }

    actual = (uint32_t)le16(idBytes) + animation;
    if (actual >= sources->bitShapePairs || actual > UINT16_MAX ||
        !readRange(&sources->mappings,
                   sources->spritePairBase + actual * PAIR_BYTES,
                   pair, sizeof(pair), stats)) {
        return 0;
    }

    sourceOffset = (int32_t)le32(pair);
    paletteOffset = (int32_t)le32(pair + 4U);
    if (sourceOffset < 0 || paletteOffset < 0 ||
        (uint32_t)paletteOffset > sources->paletteEntries ||
        16U > sources->paletteEntries - (uint32_t)paletteOffset) {
        return 0;
    }

    shapeOffset = TEXEL_HEADER + (uint32_t)sourceOffset;
    if (!readRange(&sources->bitshapes, shapeOffset, header,
                   sizeof(header), stats)) {
        return 0;
    }

    frame->logical = logical;
    frame->actual = (uint16_t)actual;
    frame->texelOffset = le32(header);
    frame->xMin = header[8];
    frame->xMax = header[9];
    frame->yMin = header[10];
    frame->yMax = header[11];
    if (frame->xMax < frame->xMin || frame->yMax < frame->yMin) return 0;

    frame->width = frame->xMax - frame->xMin + 1;
    frame->height = frame->yMax - frame->yMin + 1;
    frame->pitch = (frame->height + 7) / 8;
    if (frame->width <= 0 || frame->width > MAX_DIM ||
        frame->height <= 0 || frame->height > MAX_DIM) {
        return 0;
    }

    frame->maskBytes = (uint32_t)frame->width * (uint32_t)frame->pitch;
    if (frame->maskBytes == 0U || frame->maskBytes > MAX_MASK) return 0;
    location->shapeOffset = shapeOffset;
    location->paletteOffset = (uint32_t)paletteOffset;
    return 1;
}

static int loadFramePayload(const Sources* sources, int glow, Frame* frame,
                            const FrameLocation* location,
                            uint32_t seenLogical[8],
                            EspNativeSpriteStats* stats) {
    uint8_t palette[32];
    uint32_t maskOffset, x, active = 0U, base, relative;
    uint32_t spriteTexelOffset, p, loadedBytes;
    const uint16_t logical = frame->logical;

    if (!readRange(&sources->palettes,
                   PALETTE_HEADER + location->paletteOffset * 2U,
                   palette, sizeof(palette), stats)) return 0;
    maskOffset = location->shapeOffset + SHAPE_HEADER;
    if (!readRange(&sources->bitshapes, maskOffset, frame->mask,
                   frame->maskBytes, stats)) {
        return 0;
    }

    frame->prefix[0] = 0U;
    for (x = 0U; x < (uint32_t)frame->width; ++x) {
        const uint8_t* column = frame->mask + x * (uint32_t)frame->pitch;
        active += EspNativeSpriteMask_countColumn(
            column, (unsigned)frame->height);
        frame->prefix[x + 1U] = (uint16_t)active;
    }

    frame->active = active;
    frame->packedBytes = ((active + 1U) & ~1U) / 2U;
    if (frame->packedBytes == 0U || frame->packedBytes > MAX_TEXELS) return 0;

    base = sources->wallBytes * 2U;
    if (frame->texelOffset < base ||
        ((frame->texelOffset - base) & 1U) != 0U) {
        return 0;
    }
    relative = frame->texelOffset - base;
    spriteTexelOffset = TEXEL_HEADER + relative / 2U;
    if (!readRange(&sources->stexels, spriteTexelOffset, frame->texels,
                   frame->packedBytes, stats)) {
        return 0;
    }

    for (p = 0U; p < 16U; ++p) {
        frame->palette[p] = source565(le16(palette + p * 2U));
    }

    loadedBytes = frame->maskBytes + frame->packedBytes;
    if (glow) {
        ++stats->glowFrameLoads;
        stats->glowFrameBytes += loadedBytes;
        if (loadedBytes > stats->glowMaxFrameBytes) {
            stats->glowMaxFrameBytes = loadedBytes;
        }
    }
    else {
        uint32_t word;
        uint32_t bit;
        ++stats->frameLoads;
        stats->frameBytes += loadedBytes;
        if (loadedBytes > stats->maxFrameBytes) stats->maxFrameBytes = loadedBytes;
        word = (uint32_t)logical >> 5;
        bit = 1U << ((uint32_t)logical & 31U);
        if ((seenLogical[word] & bit) == 0U) {
            seenLogical[word] |= bit;
            ++stats->uniqueLogical;
        }
    }
    return 1;
}

static int loadFrame(const Sources* sources,
                     uint16_t logical,
                     uint32_t animation,
                     int glow,
                     Frame* frame,
                     uint32_t seenLogical[8],
                     EspNativeSpriteStats* stats) {
    FrameLocation location;
    return loadFrameBounds(sources, logical, animation, frame, &location, stats) &&
           loadFramePayload(sources, glow, frame, &location, seenLogical, stats);
}

/* Per-render lease metadata only. The optional lookup is lazy: no extra
 * PAK reads for maps/poses without a drawable alternate-weapon zombie.
 * Never retain an entry or a payload across PAK close/map replacement. */
typedef struct VariantContext_s {
    EspAssetPackEntry entry;
    EspNativeSpriteVariantInfo info;
    uint8_t status; /* 0 untried, 1 valid, 2 absent/incompatible */
} VariantContext;

typedef struct VariantReadContext_s {
    const EspAssetPackEntry* entry;
    EspNativeSpriteStats* stats;
} VariantReadContext;

static int readVariant(void* context, uint32_t offset, void* dst,
                       uint32_t bytes) {
    VariantReadContext* c = (VariantReadContext*)context;
    return readRange(c->entry, offset, dst, bytes, c->stats);
}

static int loadVariantPayload(VariantContext* variants,
                              EspNativeSpriteVariantId variant,
                              uint32_t animation, Frame* frame,
                              uint32_t seenLogical[8],
                              EspNativeSpriteStats* stats) {
    VariantReadContext c;
    uint32_t loadedBytes, word, bit;
    if (variants == NULL || variant != ESP_NATIVE_SPRITE_VARIANT_SHOTGUN_GUY)
        return 0;
    c.entry = &variants->entry;
    c.stats = stats;
    if (variants->status == 0U) {
        variants->status = 2U;
        if (EspAssetPack_findEntry(EspNativeSpriteVariant_entryName(variant),
                                   &variants->entry) &&
            variants->entry.flags == 0U &&
            EspNativeSpriteVariant_open(readVariant, &c, variants->entry.size,
                                        17U, 7U, &variants->info)) {
            variants->status = 1U;
        }
    }
    if (variants->status != 1U) return 0;
    if (!EspNativeSpriteVariant_readFrame(
            &variants->info, readVariant, &c, animation,
            (uint8_t)frame->xMin, (uint8_t)frame->yMin,
            (uint8_t)frame->width, (uint8_t)frame->height,
            frame->mask, sizeof(frame->mask),
            frame->texels, sizeof(frame->texels), frame->palette,
            frame->prefix, &frame->active, &frame->packedBytes)) {
        variants->status = 2U;
        return 0;
    }
    /* Same base-frame accounting. The original logical/actual identity and
     * bounds are untouched; only this frame's immutable payload differs. */
    loadedBytes = frame->maskBytes + frame->packedBytes;
    ++stats->frameLoads;
    stats->frameBytes += loadedBytes;
    if (loadedBytes > stats->maxFrameBytes) stats->maxFrameBytes = loadedBytes;
    word = (uint32_t)frame->logical >> 5U;
    bit = 1U << ((uint32_t)frame->logical & 31U);
    if ((seenLogical[word] & bit) == 0U) {
        seenLogical[word] |= bit;
        ++stats->uniqueLogical;
    }
    return 1;
}

static int loadMapFramePayload(const Sources* sources, int glow, Frame* frame,
                               const FrameLocation* location,
                               uint32_t seenLogical[8], EspNativeSpriteStats* stats,
                               VariantContext* variants,
                               EspNativeSpriteVariantId variant,
                               uint32_t animation, uint8_t* usedVariant) {
    if (!glow && variant != ESP_NATIVE_SPRITE_VARIANT_ORIGINAL &&
        loadVariantPayload(variants, variant, animation, frame, seenLogical, stats)) {
        *usedVariant = 1U;
        return 1;
    }
    /* Original bounds were already admitted. Reload ALL live payload bytes
     * on absent/incompatible variant, even after a partial variant read. */
    return loadFramePayload(sources, glow, frame, location, seenLogical, stats);
}

static int loadMapFrame(const Sources* sources, uint16_t logical,
                        uint32_t animation, int glow, Frame* frame,
                        uint32_t seenLogical[8], EspNativeSpriteStats* stats,
                        VariantContext* variants, EspNativeSpriteVariantId variant,
                        uint8_t* usedVariant) {
    FrameLocation location;
    if (variant == ESP_NATIVE_SPRITE_VARIANT_ORIGINAL)
        return loadFrame(sources, logical, animation, glow, frame, seenLogical, stats);
    return loadFrameBounds(sources, logical, animation, frame, &location, stats) &&
        loadMapFramePayload(sources, glow, frame, &location, seenLogical, stats,
                            variants, variant, animation, usedVariant);
}

#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
/* Capped raster witnesses, not gameplay state and not an LCD-present claim.
 * At most one line per weapon/pose/fallback class per boot (21 bits). */
static void logVariantWitness(const EspNativeGameplayMonsterRecord* monster,
                              uint16_t logical, uint32_t animation,
                              uint8_t usedVariant, uint32_t pixels) {
    static uint32_t seen;
    uint32_t slot, bit;
    if (monster == NULL || monster->defTile != logical ||
        monster->subtype != 0U || monster->alternateAttack > 1U ||
        animation >= 7U || pixels == 0U) return;
    slot = animation + (monster->alternateAttack == 0U ? 0U :
                        (usedVariant != 0U ? 7U : 14U));
    bit = 1UL << slot;
    if ((seen & bit) != 0U) return;
    seen |= bit;
    printf("[SPRITEVARIANT] RASTER sprite=%u logical=%u weapon=%u alt=%u anim=%u alive=%u variant=%s pixels=%u rngConsumed=0\n",
           (unsigned)monster->spriteIndex, (unsigned)logical,
           monster->alternateAttack != 0U ? 3U : 2U,
           (unsigned)monster->alternateAttack, (unsigned)animation,
           (unsigned)monster->alive,
           usedVariant != 0U ? "shotgun_guy" :
           (monster->alternateAttack != 0U ? "original-fallback" : "original"),
           (unsigned)pixels);
}
#endif /* P2e normal-play witness */

#if DOOMRPG_RES60_P43_BILLBOARDS
/* Reuse the actual production loadFrameBounds/loadFramePayload decoder.
 * The existing 6144B snapshot loan owns the packed frame and sorted queue.
 * No gameplay topology, Render_t, map mutation or persistent sprite atlas. */
#include "esp_res60_billboard_queue.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_native_gameplay_session.h"
#endif
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
#include "esp_res60_tile_raster.h"
#include "esp_res60_texture_probe.h"
static uint8_t res60TileEnabled;
static uint32_t res60TileTotalPixels;
static uint16_t res60TileTarget=UINT16_MAX;
static uint8_t res60TileSuppressTarget;
static uint32_t res60TileTargetPixels;
void EspRes60Billboard_setTileTarget(uint16_t index,int suppress){
    res60TileTarget=index;res60TileSuppressTarget=(uint8_t)(suppress!=0);
    res60TileTargetPixels=0U;
}
uint32_t EspRes60Billboard_targetPixels(void){return res60TileTargetPixels;}
void EspRes60Billboard_setTileEnabled(int enabled) {
    res60TileEnabled=(uint8_t)(enabled!=0);res60TileTotalPixels=0U;
    EspRes60Billboard_setTileTarget(UINT16_MAX,0);
}
uint32_t EspRes60Billboard_tilePixels(void){return res60TileTotalPixels;}
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_res60_angle_orient.h"
typedef struct Res60Plane_s {
    EspRes60Orient cardinal;
    EspRes60AngleOrient arbitrary;
    int rotated;
    int32_t d;
} Res60Plane;
static inline int Res60Plane_basis(int32_t x,int32_t y,uint8_t angle,uint32_t info,Res60Plane* o){
    o->rotated=(angle&63U)!=0U;
    if(!o->rotated){
        if(!EspRes60Orient_basis(x,y,angle,info,&o->cardinal))return 0;
        o->d=o->cardinal.d;return 1;
    }
    EspRes60AngleBasis b;
    if(!EspRes60Angle_basis(EspNativeTrig_view(),angle,&b)||
       !EspRes60AngleOrient_basis(&b,x,y,info,&o->arbitrary))return 0;
    o->d=o->arbitrary.depth;return 1;
}
static inline int Res60Plane_visible(const Res60Plane* o,int32_t lo,int32_t hi){
    return o->rotated?EspRes60AngleOrient_visible(&o->arbitrary,lo,hi):
        EspRes60Orient_visible(&o->cardinal,lo,hi);
}
static inline int Res60Plane_paint(uint16_t* fb,size_t bytes,const Res60Plane* o,uint8_t z,
    int x,int y,unsigned w,unsigned h,unsigned pitch,const uint8_t* mask,
    const uint16_t* prefix,const uint8_t* texels,uint32_t active,uint32_t packed,
    const uint16_t* palette,unsigned mode,EspRes60BillboardRaster* st){
    if(o->rotated)return EspRes60AngleOrient_paint(fb,bytes,&o->arbitrary,z,x,y,w,h,pitch,
        mask,prefix,texels,active,packed,palette,mode,st);
    return EspRes60Orient_paint(fb,bytes,&o->cardinal,z,x,y,w,h,pitch,
        mask,prefix,texels,active,packed,palette,mode,st);
}
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
static inline int Res60Plane_tilePaint(uint16_t* fb,size_t bytes,const Res60Plane* o,
    uint8_t z,const uint8_t* texels,size_t n,const uint16_t* pal,EspRes60BillboardRaster* st){
    if(o->rotated)return EspRes60AngleTile_paint(fb,bytes,&o->arbitrary,z,texels,n,pal,st);
    return EspRes60Tile_paint(fb,bytes,&o->cardinal,z,texels,n,pal,st);
}
#endif
#else
typedef EspRes60Orient Res60Plane;
#define Res60Plane_basis EspRes60Orient_basis
#define Res60Plane_visible EspRes60Orient_visible
#define Res60Plane_paint EspRes60Orient_paint
#define Res60Plane_tilePaint EspRes60Tile_paint
#endif
typedef struct Res60BillboardScratch_s {
    Frame frame;
    Res60BillboardCandidate queue[ESP_RES60_QUEUE_CAPACITY];
} Res60BillboardScratch;
_Static_assert(sizeof(Res60BillboardCandidate)==8U,"P65c queue record budget");
_Static_assert(sizeof(Res60BillboardScratch)<=6144U,"P43 scratch budget");
static uint8_t res60CrossEnabled=1U;
static uint8_t res60AddEnabled=1U;
static uint8_t res60OrientEnabled=1U;
void EspRes60Billboard_setOrientEnabled(int enabled) {
    res60OrientEnabled=(uint8_t)(enabled!=0);
}
void EspRes60Billboard_setAddEnabled(int enabled) {
    res60AddEnabled=(uint8_t)(enabled!=0);
}
void EspRes60Billboard_setCrossEnabled(int enabled) {
    res60CrossEnabled=(uint8_t)(enabled!=0);
}
/* P80: explicit resident read of the same composed sprite API as Classic.
 * Only consumed-resource HIDDEN differences are admitted; other mutable
 * coordinates, replacement tiles and visual flags remain fail-closed. */
static int res60ReadSprite(uint32_t index,EspMapSprite* sprite,int projected,
    uint32_t* hiddenByResources) {
    if(!EspMapRuntime_getMapSpriteBase(index,sprite))return 0;
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
    if(projected){
        EspMapSprite live;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        if(EspNativeGameplaySession_hdGameplayInventory()){
            if(!EspMapRuntime_getMapSprite(index,&live))return 0;
            if(hiddenByResources && (live.info&HIDDEN) &&
               EspNativeGameplayPlayerResources_isConsumed(index))++*hiddenByResources;
            *sprite=live;
            return 1;
        }
#endif
        if(!EspMapRuntime_getMapSprite(index,&live)||
           live.x!=sprite->x||live.y!=sprite->y)return 0;
        if(live.info!=sprite->info){
            if(live.info!=(sprite->info|HIDDEN)||
               !EspNativeGameplayPlayerResources_isConsumed(index))return 0;
            if(hiddenByResources)++*hiddenByResources;
        }
        *sprite=live;
    }
#else
    (void)hiddenByResources;
    if(projected)return 0;
#endif
    return 1;
}
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
static unsigned res60ResourceType(uint32_t index) {
    uint8_t type,subtype;
    uint16_t link,order;
    if(!EspMapSpriteTopology_getEntity(index,&type,&subtype,&link,&order)||
       !(link&ESP_MAP_SPRITE_TOPOLOGY_EXISTS)||
       !(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))return 0U;
    return (type==3U||type==4U||type==5U||type==6U||type==16U)?type:0U;
}
#endif
static int res60RenderBillboards(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    EspRes60BillboardStats* out,int projected) {
    EspRes60BillboardStats result={0};
    EspNativeSpriteStats decoded={0};
    Sources sources;
    uint32_t seen[8]={0};
    unsigned count=0,batches=0,pending=0;
    Res60BillboardCandidate cursor={0};
    uint32_t crossParents=0,crossCopies=0,crossDraws=0,crossPixels=0;
    uint32_t deferredTile=0,deferredOrient=0,deferredCross=0,deferredSpecial=0,deferredOther=0;
    uint32_t addParents=0,addCandidates=0,addDraws=0,addPixels=0;
    uint32_t orientParents=0,orientCandidates=0,orientDraws=0,orientPixels=0;
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    uint32_t tileParents=0,tileCandidates=0,tileDraws=0,tilePixels=0,targetPixels=0;
    res60TileTargetPixels=0U;
#endif
    int opened=0,catalogOwned=0,ok=0;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    const int liveCatalog=projected && (EspNativeGameplaySession_isHDPriming() ||
        (EspNativeGameplaySession_isHDPrimed() || EspNativeGameplaySession_hdGameplayInventory()!=NULL)) && EspNativeGraphicsCatalog_isReady();
    const uint32_t catalogEpoch=liveCatalog?EspNativeGraphicsCatalog_textureEpoch():0U;
    if(liveCatalog && !catalogEpoch)return 0;
#endif
#if DOOMRPG_RES60_P44_SHARED_SPRITES
    const int borrowed=EspAssetPack_isOpen()!=0;
    result.sharedPak=(uint8_t)borrowed;
#endif
    const char* stage="candidate";
    /* P92h: keep verbose historical witnesses outside real live HD frames. */
#if defined(ARDUINO) && defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER && defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    const int quietLive=projected && EspNativeDynamicLineRender_isHDFrameScopeActive();
#else
    const int quietLive=0;
#endif
    if(!out)return 0;
    memset(out,0,sizeof(*out));
    if(!fb||bytes!=ESP_RES60_FRAMEBUFFER_BYTES||!scratch||scratchBytes<6144U||
       ((uintptr_t)scratch%_Alignof(Res60BillboardScratch))||
       !map||map!=EspMapRuntime_view()||!camera||camera->worldX>=2048U||
       camera->worldY>=2048U||camera->viewZ>64U||
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
       ((camera->angle&63U)&&(!liveCatalog||!EspNativeGameplaySession_hdGameplayInventory()))||
#else
       (camera->angle&63U)||
#endif
#if !DOOMRPG_RES60_P44_SHARED_SPRITES
       EspAssetPack_isOpen()||
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
       (EspNativeGraphicsCatalog_isReady()!=0)!=liveCatalog||
#else
       EspNativeGraphicsCatalog_isReady()||
#endif
       map->mapSpriteCount>UINT16_MAX)return 0;
    const uintptr_t a=(uintptr_t)scratch,b=(uintptr_t)fb;
    if((a>=b&&a-b<bytes)||(b>=a&&b-a<6144U))return 0;
    Res60BillboardScratch* work=(Res60BillboardScratch*)scratch;
#if DOOMRPG_RES60_P44_SHARED_SPRITES
    /* P92j: immutable published wall-depth summary, once per resident frame. */
    EspRes60SpriteDepthBlocks depthBlocks;
    if(projected&&!EspRes60SpriteDepthBlocks_build(&depthBlocks))return 0;
#endif
    int sourcesReady=0;
    do {
    count=0;pending=0;
    /* Admission is immutable; recount the same complete population on
     * each pass, but accumulate actual draws and decoded IO only once. */
    result.deferred=0;
    result.resourceHidden=0;
    crossParents=crossCopies=0;
    deferredTile=deferredOrient=deferredCross=deferredSpecial=deferredOther=0;
    addParents=addCandidates=orientParents=orientCandidates=0;
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    tileParents=tileCandidates=0;
#endif
#if DOOMRPG_RES60_P44_SHARED_SPRITES
    result.edgeCandidates=0;
#endif
    for(uint32_t i=0;i<map->mapSpriteCount;++i) {
        stage="candidate";
        EspMapSprite sprite;
        int x,y;
        int32_t depth,side;
        uint16_t wall,logical;
        uint8_t edge=0U;
        if(!res60ReadSprite(i,&sprite,projected,&result.resourceHidden))goto done;
        logical=(uint16_t)(sprite.info&511U);
        if(sprite.info&(HIDDEN|SKIP_RESOURCE))continue;
        const int cross=isLegacyCrossLogical(logical);
        if(sprite.info&TILE){
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
            if(res60TileEnabled){
                Res60Plane o;
                stage="tile-pose";
                if(!EspRes60Tile_poseSupported(sprite.info)||!EspMapRuntime_textureRequired(logical))goto done;
                ++tileParents;
                if(res60TileSuppressTarget&&i==res60TileTarget)continue;
                EspNativeSpriteVisual_coordinates(sprite.x,sprite.y,sprite.info,&x,&y);
                if(!Res60Plane_basis(x-(int32_t)camera->worldX,y-(int32_t)camera->worldY,
                    camera->angle,sprite.info,&o))goto done;
                const int visible=Res60Plane_visible(&o,0,63);
                if(visible<0)goto done;
                if(!visible)continue;
                depth=o.d<4?4:o.d>4096?4096:o.d;
                pending+=(unsigned)EspRes60Queue_offer(work->queue,&count,
                    (Res60BillboardCandidate){(uint16_t)i,(uint16_t)depth,0,0},batches!=0U,cursor);
                ++tileCandidates;
                continue;
            }
#endif
            ++deferredTile;++result.deferred;continue;
        }
        const int oriented=(sprite.info&ORIENT_MASK)!=0U;
        if(oriented&&(!res60OrientEnabled||cross||(sprite.info&CROSS))){++deferredOrient;++result.deferred;continue;}
        if((sprite.info&CROSS)&&!cross){++deferredCross;++result.deferred;continue;}
        if(logical>=256U){++deferredOther;++result.deferred;continue;}
        const uint8_t mode=spriteRenderMode(logical);
        if(mode!=RENDER_MODE_NORMAL&&
           !(mode==RENDER_MODE_ADD&&res60AddEnabled&&!cross)){
            ++deferredSpecial;++result.deferred;continue;
        }
        if(mode==RENDER_MODE_ADD&&!oriented)++addParents;
        if(cross&&!res60CrossEnabled){++deferredCross;++result.deferred;continue;}
        if(cross){++crossParents;logical=EspRes60Cross_resource(logical);}
        EspNativeSpriteVisual_coordinates(sprite.x,sprite.y,sprite.info,&x,&y);
        if(oriented){
#if DOOMRPG_RES60_P44_SHARED_SPRITES
            Res60Plane o;
            ++orientParents;
            stage="orient-basis";
            if(!Res60Plane_basis(x-(int32_t)camera->worldX,y-(int32_t)camera->worldY,
                camera->angle,sprite.info,&o))goto done;
            int visible=Res60Plane_visible(&o,0,255);
            if(visible<0)goto done;
            if(!visible)continue;
            stage="orient-bounds";
            if(!sourcesReady){
                if(!borrowed){
                    if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))goto done;
                    opened=1;
                }
                if(!initSources(&sources,&decoded))goto done;
                sourcesReady=1;
            }
            FrameLocation location;
            const uint32_t anim=(sprite.info&FIXED_ANIM)?EspNativeAmbientSprite_visual(sprite.info):0U;
            if(!loadFrameBounds(&sources,logical,anim,&work->frame,&location,&decoded))goto done;
            visible=Res60Plane_visible(&o,work->frame.xMin,work->frame.xMax);
            if(visible<0)goto done;
            if(!visible)continue;
            depth=o.d<4?4:o.d>4096?4096:o.d;
            /* Same bounded painter queue; oriented planes use center sort,
             * per-column true depth against walls, no billboard depth bias. */
            pending+=(unsigned)EspRes60Queue_offer(work->queue,&count,
                (Res60BillboardCandidate){(uint16_t)i,(uint16_t)depth,0,0},batches!=0U,cursor);
            ++orientCandidates;
#else
            ++deferredOrient;++result.deferred;
#endif
            continue;
        }
        /* Physical copies share the bounded queue and its far-to-near order.
         * This is RES60 depth ordering, not legacy parent-group ordering. */
        for(unsigned copy=0;copy<(cross?4U:1U);++copy) {
        int ox=0,oy=0;
        if(cross&&!EspRes60Cross_offset(copy,&ox,&oy))goto done;
        edge=0U;
        const int32_t dx=x+ox-(int32_t)camera->worldX,dy=y+oy-(int32_t)camera->worldY;
        switch(camera->angle){
        case 0:depth=dx;side=dy;break;
        case 64:depth=-dy;side=dx;break;
        case 128:depth=-dx;side=-dy;break;
        case 192:depth=dy;side=-dx;break;
        default:
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        {
            EspRes60AngleBasis b;
            int64_t d,s,q;
            if(!EspRes60Angle_basis(EspNativeTrig_view(),camera->angle,&b)||
               !EspRes60Angle_project(&b,dx,dy,&d,&s,&q))goto done;
            depth=(int32_t)(d/q);side=(int32_t)(s/q);
            if(side< -4096||side>4096)continue;
            break;
        }
#else
            goto done;
#endif
        }
        /* P43 deliberately starts with the validated P42 center-front
         * subset. Behind-center/edge-only billboards need a later full
         * bounds-based admission pass; this is not a final culling rule. */
        if(depth<20||depth>4096)continue;
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        /* P46: keep the old admitted subset, then admit edge/occlusion
         * exceptions using the actual bitshape bounds. Cheap conservative
         * header envelope avoids opening/reading wholly hidden sprites. */
        int centerFront=0;
        if(side>= -depth&&side<depth) {
            const uint32_t col=(uint32_t)((side+depth)*96/depth);
            if(!EspRes60WallMaterial_depthAt(col,&wall))goto done;
            centerFront=!wall||depth<=(int32_t)wall;
        }
        if(!centerFront) {
            int visible=projected?EspRes60SpriteDepthBlocks_visible(&depthBlocks,depth,side,0,255):
                EspRes60Billboard_visibleColumns(depth,side,0,255);
            if(visible<0)goto done;
            if(!visible)continue;
            stage="edge-bounds";
            if(!sourcesReady) {
                if(!borrowed) {
                    if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))goto done;
                    opened=1;
                }
                if(!initSources(&sources,&decoded))goto done;
                sourcesReady=1;
            }
            FrameLocation location;
            const uint32_t anim=(sprite.info&FIXED_ANIM)?
                EspNativeAmbientSprite_visual(sprite.info):0U;
            if(!loadFrameBounds(&sources,logical,anim,&work->frame,&location,&decoded)){
                printf("[RES60P65C] EDGE-BOUNDS-FAILED index=%lu logical=%u anim=%lu depth=%ld side=%ld\n",
                    (unsigned long)i,(unsigned)logical,(unsigned long)anim,(long)depth,(long)side);
                goto done;
            }
            visible=projected?EspRes60SpriteDepthBlocks_visible(&depthBlocks,depth,side,work->frame.xMin,work->frame.xMax):
                EspRes60Billboard_visibleColumns(depth,side,work->frame.xMin,work->frame.xMax);
            if(visible<0)goto done;
            if(!visible)continue;
            ++result.edgeCandidates;
            edge=1U;
        }
#else
        if(side< -depth||side>=depth)continue;
        const uint32_t col=(uint32_t)((side+depth)*96/depth);
        if(!EspRes60WallMaterial_depthAt(col,&wall))goto done;
        if(wall&&depth>(int32_t)wall)continue;
#endif
        pending+=(unsigned)EspRes60Queue_offer(work->queue,&count,
            (Res60BillboardCandidate){(uint16_t)i,(uint16_t)depth,(int16_t)side,
                (uint8_t)(edge|(copy<<1U))},batches!=0U,cursor);
        if(cross)++crossCopies;
        if(mode==RENDER_MODE_ADD)++addCandidates;
        }
    }
    stage="queue-progress";
    if(!count){
        if(pending||batches)goto done;
        break;
    }
    if(count>pending || result.candidates+pending>4U*map->mapSpriteCount)goto done;
    result.candidates+=count;
#if !DOOMRPG_RES60_P44_SHARED_SPRITES
    stage="catalog";
    if(!catalogOwned
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
       && !liveCatalog
#endif
    ){
    catalogOwned=1;
#if DOOMRPG_RES60_P34_CATALOG_WINDOWS
    if(EspNativeGraphicsCatalog_buildFromRuntimeWithScratch(scratch,2048U)
        !=ESP_NATIVE_GRAPHICS_CATALOG_OK)goto done;
#else
    if(EspNativeGraphicsCatalog_buildFromRuntime()!=ESP_NATIVE_GRAPHICS_CATALOG_OK)goto done;
#endif
    }
#endif /* !P44 */
    stage="pak";
    if(!sourcesReady) {
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        if(!borrowed)
#endif
        {
            if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))goto done;
            opened=1;
        }
        if(!initSources(&sources,&decoded))goto done;
        sourcesReady=1;
    }
    for(unsigned i=0;i<count;++i) {
        EspMapSprite sprite;
        EspRes60BillboardRaster raster;
        const Res60BillboardCandidate item=work->queue[i];
        if(!res60ReadSprite(item.index,&sprite,projected,NULL))goto done;
        const uint16_t parentLogical=(uint16_t)(sprite.info&511U);
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
        if(sprite.info&TILE){
            int x,y;Res60Plane o;
            stage="tile-payload";
            if(!res60TileEnabled||!EspRes60Tile_poseSupported(sprite.info)||
               !EspRes60TextureProbe_readTile(parentLogical,work->frame.texels,
                  sizeof(work->frame.texels),work->frame.palette))goto done;
            ++decoded.packReads;
            stage="tile-raster";
            EspNativeSpriteVisual_coordinates(sprite.x,sprite.y,sprite.info,&x,&y);
            if(!Res60Plane_basis(x-(int32_t)camera->worldX,y-(int32_t)camera->worldY,
                camera->angle,sprite.info,&o)||
               !Res60Plane_tilePaint(fb,bytes,&o,camera->viewZ,work->frame.texels,
                    sizeof(work->frame.texels),work->frame.palette,&raster))goto done;
            tilePixels+=raster.pixels;result.pixels+=raster.pixels;
            if(item.index==res60TileTarget)targetPixels+=raster.pixels;
            result.occludedColumns+=raster.occludedColumns;
            if(raster.pixels){++tileDraws;++result.draws;}
            continue;
        }
#endif
        const int cross=isLegacyCrossLogical(parentLogical);
        const uint16_t logical=cross?EspRes60Cross_resource(parentLogical):parentLogical;
        /* Static BSP pose: fixed frame bits only, no ambient/monster owner. */
        const uint32_t anim=(sprite.info&FIXED_ANIM)?
            EspNativeAmbientSprite_visual(sprite.info):0U;
        stage="bitshape";
        if(!loadFrame(&sources,logical,anim,0,&work->frame,seen,&decoded)){
            printf("[RES60P43] BITSHAPE-FAILED index=%u logical=%u anim=%lu\n",
                (unsigned)item.index,(unsigned)logical,(unsigned long)anim);
            goto done;
        }
        const Frame* f=&work->frame;
        stage="raster";
        const uint8_t mode=spriteRenderMode(logical);
        const int oriented=(sprite.info&ORIENT_MASK)!=0U;
        if(oriented){
            int x,y;Res60Plane o;
            EspNativeSpriteVisual_coordinates(sprite.x,sprite.y,sprite.info,&x,&y);
            if(!Res60Plane_basis(x-(int32_t)camera->worldX,y-(int32_t)camera->worldY,
                camera->angle,sprite.info,&o)||!Res60Plane_paint(fb,bytes,&o,camera->viewZ,
                f->xMin,f->yMin,(unsigned)f->width,(unsigned)f->height,(unsigned)f->pitch,
                f->mask,f->prefix,f->texels,f->active,f->packedBytes,f->palette,mode,&raster))goto done;
            orientPixels+=raster.pixels;if(raster.pixels)++orientDraws;
        }else if(!EspRes60Billboard_paintMode(fb,bytes,item.depth,item.side,camera->viewZ,
            f->xMin,f->yMin,(unsigned)f->width,(unsigned)f->height,(unsigned)f->pitch,
            f->mask,f->prefix,f->texels,f->active,f->packedBytes,f->palette,
            (sprite.info&FLIP_HORIZONTAL)!=0U,mode,&raster))goto done;
        if(mode==RENDER_MODE_ADD&&!oriented){addPixels+=raster.pixels;if(raster.pixels)++addDraws;}
        if(cross){crossPixels+=raster.pixels;if(raster.pixels)++crossDraws;}
        result.occludedColumns+=raster.occludedColumns;
        result.pixels+=raster.pixels;
        if(raster.pixels)++result.draws;
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
        /* Actual raster writes; no guessed BSP index or second queue. */
        if(projected&&raster.pixels>result.resourcePixels){
            const unsigned type=res60ResourceType(item.index);
            if(type){
                result.resourceIndexPlusOne=(uint32_t)item.index+1U;
                result.resourceType=type;
                result.resourcePixels=raster.pixels;
            }
        }
#endif
#if DOOMRPG_RES60_P44_SHARED_SPRITES
        if(item.edge&1U){
            result.edgePixels+=raster.pixels;
            if(raster.pixels)++result.edgeDraws;
        }
#endif
    }
    cursor=work->queue[count-1U];
    ++batches;
    }while(pending>count);
    if(batches>1U)printf("[RES60P65C] SPRITE-BATCHES candidates=%lu batches=%u capacity=%u\n",
        (unsigned long)result.candidates,batches,ESP_RES60_QUEUE_CAPACITY);
    result.frameLoads=decoded.frameLoads;result.packReads=decoded.packReads;
    ok=1;
done:
    if(opened)EspAssetPack_close();
    if(catalogOwned)EspNativeGraphicsCatalog_reset();
    if(!ok||
#if DOOMRPG_RES60_P44_SHARED_SPRITES
       (EspAssetPack_isOpen()!=0)!=borrowed||
#else
       EspAssetPack_isOpen()||
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
       (EspNativeGraphicsCatalog_isReady()!=0)!=liveCatalog ||
       (liveCatalog && EspNativeGraphicsCatalog_textureEpoch()!=catalogEpoch)){
#else
       EspNativeGraphicsCatalog_isReady()){
#endif
        printf("[RES60P43] FAIL CLOSED stage=%s\n",stage);
        return 0;
    }
    if(!quietLive&&res60CrossEnabled)printf("[RES60P52] CROSS parents=%lu admittedCopies=%lu drawnCopies=%lu pixels=%lu deferredTile=%lu deferredOrient=%lu deferredCross=%lu deferredSpecial=%lu deferredOther=%lu\n",
        (unsigned long)crossParents,(unsigned long)crossCopies,(unsigned long)crossDraws,
        (unsigned long)crossPixels,(unsigned long)deferredTile,(unsigned long)deferredOrient,
        (unsigned long)deferredCross,(unsigned long)deferredSpecial,(unsigned long)deferredOther);
    if(!quietLive&&res60AddEnabled)printf("[RES60P54] ADD parents=%lu admitted=%lu drawn=%lu pixels=%lu\n",
        (unsigned long)addParents,(unsigned long)addCandidates,(unsigned long)addDraws,(unsigned long)addPixels);
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    if(res60TileEnabled){
        res60TileTotalPixels+=tilePixels;
        res60TileTargetPixels=targetPixels;
        if(!quietLive)printf("[RES60P67] TILE parents=%lu admitted=%lu drawn=%lu pixels=%lu deferred=%lu\n",
            (unsigned long)tileParents,(unsigned long)tileCandidates,(unsigned long)tileDraws,
            (unsigned long)tilePixels,(unsigned long)deferredTile);
    }
#endif
    if(!quietLive&&res60OrientEnabled)printf("[RES60P55] ORIENT parents=%lu admitted=%lu drawn=%lu pixels=%lu\n",
        (unsigned long)orientParents,(unsigned long)orientCandidates,(unsigned long)orientDraws,(unsigned long)orientPixels);
    *out=result;
    return 1;
}
int EspRes60Billboard_render(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    EspRes60BillboardStats* out) {
    return res60RenderBillboards(fb,bytes,scratch,scratchBytes,map,camera,out,0);
}
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
static int res60RenderResidentLease(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    const EspNativeGameplayResourceMoveLease* lease,EspRes60BillboardStats* out) {
    const EspNativeGameplayPlayerResourcesView* resources=EspNativeGameplayPlayerResources_view();
    if(!map||!resources||!resources->active||resources->fatal||
       resources->sourceArenaFNV1a!=map->arenaFNV1a||
       resources->spriteCount!=map->mapSpriteCount||!EspMapSpriteTopology_isReady())return 0;
    if(lease){
        if(!EspNativeGameplayPlayerResources_matchesPendingMove(
           lease->before,lease->after,lease->checkpoint))return 0;
    }else if(resources->pendingMove)return 0;
    return res60RenderBillboards(fb,bytes,scratch,scratchBytes,map,camera,out,1);
}
int EspRes60Billboard_renderResident(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    EspRes60BillboardStats* out) {
    return res60RenderResidentLease(fb,bytes,scratch,scratchBytes,map,camera,NULL,out);
}
int EspRes60Billboard_renderResidentMove(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    const EspNativeGameplayResourceMoveLease* lease,EspRes60BillboardStats* out) {
    if(!lease)return 0;
    return res60RenderResidentLease(fb,bytes,scratch,scratchBytes,map,camera,lease,out);
}
#endif
#endif

/* Original Combat_updateProjectile() impact: source sprite 180..190
 * via Game_gsprite_allocAnim() and Game.c's sprite->info table. We reuse
 * the SAME production indexed shape decoder as 3D sprite rendering, but
 * compose its result as a bounded first-person mark because the legacy
 * impact spawns at the camera's own tile and the native near plane would
 * otherwise cull it. This screen-space choice is a CYD presentation
 * adaptation, NOT a new desktop gameplay entity or persistent gSprite. */
int EspNativeSpriteRenderer_paintPlayerImpact(
    uint16_t* framebuffer, uint32_t width, uint32_t height,
    uint16_t logical, uint8_t animation) {
    Frame* frame=NULL;
    Sources sources;
    EspNativeSpriteStats stats;
    uint32_t seenLogical[8];
    EspNativeGraphicsCatalogStatus status;
    int painted=-1;
    int opened=0;

    if (framebuffer == NULL || width != 160U || height != 120U ||
        logical < 180U || logical > 190U || animation > 2U ||
        !EspNativeGraphicsCatalog_isReady() || EspAssetPack_isOpen()) {
        return -1;
    }
    if (EspNativeGraphicsCatalog_findSprite(logical) == NULL) {
        status=EspNativeGraphicsCatalog_ensureSprite(logical);
        if (status != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
            status != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) {
            return -1;
        }
    }
    frame=(Frame*)malloc(sizeof(*frame));
    if (frame==NULL) return -1;
    memset(&sources,0,sizeof sources);
    memset(&stats,0,sizeof stats);
    memset(seenLogical,0,sizeof seenLogical);
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;
    opened=1;
    if (!initSources(&sources,&stats) ||
        !loadFrame(&sources,logical,animation,0,frame,seenLogical,&stats))
        goto done;
    painted=EspNativePlayerPainVisual_paintImpactBitshape(
        framebuffer,width,height,frame->mask,frame->maskBytes,
        frame->texels,frame->packedBytes,frame->palette,
        (int16_t)frame->xMin,(int16_t)frame->yMin,
        (uint8_t)frame->width,(uint8_t)frame->height,
        (uint8_t)frame->pitch,
        EspNativePlayerPainVisual_impactRenderMode(logical));
done:
    if (opened) EspAssetPack_close();
    free(frame);
    return painted;
}


/* Bounded nearest-neighbor fit (up OR down) of original PAK bitshape,
 * mask and RGB565 palette into a 24px canvas, preserving aspect ratio.
 * Reuses the proven loadFrame() reader; no ZIP, map-wide texels or per-tick
 * asset reads. A bad texture returns 0 (cosmetic only). */
int EspNativeSpriteRenderer_decodePickupMini(
    uint16_t logical,
    uint16_t colors[ESP_PICKUP_MINI_PIXELS],
    uint8_t opaque[ESP_PICKUP_MINI_MASK_BYTES]) {
    Frame* frame = NULL;
    Sources sources;
    EspNativeSpriteStats stats;
    uint32_t seenLogical[8];
    EspNativeGraphicsCatalogStatus status;
    uint32_t drawW, drawH, left, top, x, y, painted = 0U;
    int opened = 0, ok = 0;

    if (colors == NULL || opaque == NULL || logical >= 256U ||
        !EspNativeGraphicsCatalog_isReady() || EspAssetPack_isOpen()) return 0;
    memset(colors, 0, ESP_PICKUP_MINI_PIXELS * sizeof(uint16_t));
    memset(opaque, 0, ESP_PICKUP_MINI_MASK_BYTES);
    if (EspNativeGraphicsCatalog_findSprite(logical) == NULL) {
        status = EspNativeGraphicsCatalog_ensureSprite(logical);
        if (status != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
            status != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) return 0;
    }
    frame = (Frame*)malloc(sizeof(*frame));
    if (frame == NULL) return 0;
    memset(&sources, 0, sizeof(sources));
    memset(&stats, 0, sizeof(stats));
    memset(seenLogical, 0, sizeof(seenLogical));
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;
    opened = 1;
    if (!initSources(&sources, &stats) ||
        !loadFrame(&sources, logical, 0U, 0, frame, seenLogical, &stats))
        goto done;

    if (!EspPickupMini_fitDimensions(
            (uint32_t)frame->width, (uint32_t)frame->height,
            &drawW, &drawH)) goto done;
    left = (ESP_PICKUP_MINI_SIZE - drawW) / 2U;
    top = (ESP_PICKUP_MINI_SIZE - drawH) / 2U;
    for (x = 0U; x < drawW; ++x) {
        uint32_t sx = (x * (uint32_t)frame->width + drawW / 2U) / drawW;
        if (sx >= (uint32_t)frame->width) sx = (uint32_t)frame->width - 1U;
        for (y = 0U; y < drawH; ++y) {
            uint32_t sy = (y * (uint32_t)frame->height + drawH / 2U) / drawH;
            uint32_t row, texelIndex, pixelIndex;
            uint8_t nibble;
            if (sy >= (uint32_t)frame->height) sy = (uint32_t)frame->height - 1U;
            if ((frame->mask[sx * (uint32_t)frame->pitch + sy / 8U] &
                 (1U << (sy & 7U))) == 0U) continue;
            texelIndex = frame->prefix[sx];
            for (row = 0U; row < sy; ++row)
                if (frame->mask[sx * (uint32_t)frame->pitch + row / 8U] &
                    (1U << (row & 7U))) ++texelIndex;
            if (texelIndex >= frame->active ||
                texelIndex / 2U >= frame->packedBytes) goto done;
            nibble = frame->texels[texelIndex / 2U];
            pixelIndex = (top + y) * ESP_PICKUP_MINI_SIZE + left + x;
            /* Brighten the UI miniature only, not source textures or the
             * full-size 3D sprite. Decoding stays once per queued pickup. */
            colors[pixelIndex] = EspPickupMini_brighten565(
                frame->palette[(nibble >> ((texelIndex & 1U) * 4U)) & 15U]);
            opaque[pixelIndex >> 3U] |= (uint8_t)(1U << (pixelIndex & 7U));
            ++painted;
        }
    }
    ok = painted != 0U;
done:
    if (opened) EspAssetPack_close();
    free(frame);
    return ok;
}

/* P4l: descending depth, newest index first on exact ties.
 * Common append/near-tail insertions stay on the tiny scalar path.
 * Dense, far-from-tail insertions use a lower bound and overlap-safe move. */
static uint32_t openOrderSlot(Order* order, uint32_t count, int32_t sortZ) {
    uint32_t position = count;
    if (count >= 8U && sortZ >= order[count - 8U].sortZ) {
        uint32_t lo = 0U, hi = count - 8U;
        while (lo < hi) {
            const uint32_t mid = lo + ((hi - lo) >> 1);
            if (order[mid].sortZ > sortZ) lo = mid + 1U;
            else hi = mid;
        }
        memmove(order + lo + 1U, order + lo,
                (count - lo) * sizeof(*order));
        return lo;
    }
    while (position > 0U && sortZ >= order[position - 1U].sortZ) {
        order[position] = order[position - 1U];
        --position;
    }
    return position;
}

static int buildOrder(Render_t* render,
                      const EspMapRuntimeView* runtime,
                      const EspNativeBspVisibilityState* visibility,
                      Order order[MAX_VISIBLE_SPRITES],
                      EspNativeSpriteStats* stats,
                      uint32_t* outCount,
                      int preview,
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
                      uint8_t* rejected,
#endif
                      SpriteOrderProbe* probe) {
    uint32_t i;
    uint32_t count = 0U;
    uint32_t hash = 2166136261U;

    if (runtime == NULL || visibility == NULL || stats == NULL ||
        outCount == NULL) {
        return 0;
    }

    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        EspMapSprite sprite;
        uint8_t visual;
        uint8_t type;
        uint8_t subtype;
        uint16_t link;
        uint16_t ordinal;
        uint32_t info;
        uint32_t id;
        uint16_t resourceLogical;
        int recoveredCross;
        uint32_t leaf = UINT32_MAX;
        uint32_t position;
        int visible;
        int visualX;
        int visualY;
        int32_t sortZ;
        const int64_t recordStarted = probe != NULL
                                          ? esp_timer_get_time() : 0LL;

        /* Normal frames first ask the compact visual owner whether the BSP
         * even admitted this sprite. Only visible candidates need immutable
         * sprite decoding or entity topology. The trace profile deliberately
         * retains its full per-index record witness. */
#if defined(DOOMRPG_ESP32_TRACE_SPRITE)
        if (!EspMapRuntime_getMapSprite(i, &sprite) ||
            !EspMapSpriteTopology_getVisualState(i, &visual) ||
            !EspMapSpriteTopology_getEntity(i, &type, &subtype, &link, &ordinal)) {
            return 0;
        }
#else
        if (!EspMapSpriteTopology_getVisualState(i, &visual)) return 0;
#endif
        if (probe != NULL) {
            probe->recordUs += (uint32_t)(esp_timer_get_time() -
                                          recordStarted);
            ++probe->records;
        }
        ++stats->objects;

#if defined(DOOMRPG_ESP32_TRACE_SPRITE)
        info = (sprite.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);
        id = info & 511U;
#else
        /* The hidden bit (0x10000) belongs entirely to the mutable visual
         * byte, never to the immutable sprite record. */
        info = ((uint32_t)visual << 9);
#endif
        TRACE_SPRITE(i, "[SPRITETRACE] STATE sprite=%u pos=%u,%u tile=%u type=%u subtype=%u linked=%u alive=%u visual=%02x info=%08x camera=%d,%d preview=%u\n",
                     (unsigned int)i, (unsigned int)sprite.x,
                     (unsigned int)sprite.y,
                     (unsigned int)(link & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),
                     (unsigned int)type, (unsigned int)subtype,
                     (unsigned int)((link & ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U),
                     (unsigned int)((link & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) != 0U),
                     (unsigned int)visual, (unsigned int)info,
                     (int)render->viewX, (int)render->viewY,
                     (unsigned int)(preview != 0));
        if ((info & HIDDEN) != 0U) {
            TRACE_SPRITE(i, "[SPRITETRACE] ADMISSION sprite=%u result=hidden\n", (unsigned int)i);
            ++stats->hidden;
            if (probe != NULL) ++probe->hidden;
            continue;
        }

        {
            const int64_t queryStarted = probe != NULL
                                               ? esp_timer_get_time() : 0LL;
            visible = preview
                ? EspNativeBspVisibility_mapSpriteVisibleReadOnly(visibility, i, &leaf)
                : EspNativeBspVisibility_mapSpriteVisible(visibility, i, &leaf);
            if (probe != NULL) {
                probe->leafQueryUs += (uint32_t)(esp_timer_get_time() -
                                                 queryStarted);
                ++probe->queried;
            }
        }
        if (!visible) {
            TRACE_SPRITE(i, "[SPRITETRACE] ADMISSION sprite=%u result=bsp-rejected leaf=%u\n", (unsigned int)i, (unsigned int)leaf);
            if (leaf == UINT32_MAX) return 0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            if (rejected != NULL &&
                runtime->mapSpriteCount <= ESP_NATIVE_BSP_REJECT_MEMO_SPRITES)
                rejected[i >> 3U] |= (uint8_t)(1U << (i & 7U));
#endif
            ++stats->bspRejected;
            continue;
        }
#if !defined(DOOMRPG_ESP32_TRACE_SPRITE)
        /* The source arena and topology have already been validated at map
         * construction. Preserve fail-closed access for every admitted
         * sprite; reject malformed leaves above instead of admitting them. */
        if (!EspMapRuntime_getMapSprite(i, &sprite) ||
            !EspMapSpriteTopology_getEntity(i, &type, &subtype, &link, &ordinal)) {
            return 0;
        }
        info = (sprite.info & ~VISUAL_MASK) | ((uint32_t)visual << 9);
        id = info & 511U;
#endif
        (void)subtype;
        (void)link;
        (void)ordinal;
        ++stats->bspCandidates;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        if (!preview && type == ENEMY_TYPE &&
            EspNativeGameplayMonsterCombat_damageBlend(
                (uint16_t)i, DoomRPG_GetUpTimeMS()))
            EspPerfMoveVisibility_noteUnsafe();
#endif
        TRACE_SPRITE(i, "[SPRITETRACE] ADMISSION sprite=%u result=candidate leaf=%u\n", (unsigned int)i, (unsigned int)leaf);

        recoveredCross = isLegacyCrossLogical((uint16_t)id);
        if (recoveredCross) info |= CROSS;
        resourceLogical = recoveredCross ? (uint16_t)(id - 1U) : (uint16_t)id;
        if ((info & (TILE | SKIP_RESOURCE)) != 0U ||
            ((info & CROSS) != 0U && !recoveredCross) ||
            EspNativeGraphicsCatalog_findSprite(resourceLogical) == NULL) {
            ++stats->unsupported;
            printf("[NATIVESPRITE] UNSUPPORTED index=%u id=%u resource=%u info=%08x leaf=%u tile=%u cross=%u orient=%06x special=%u catalog=%u\n",
                   (unsigned int)i,
                   (unsigned int)id,
                   (unsigned int)resourceLogical,
                   (unsigned int)info,
                   (unsigned int)leaf,
                   (unsigned int)((info & TILE) != 0U),
                   (unsigned int)((info & CROSS) != 0U),
                   (unsigned int)(info & ORIENT_MASK),
                   (unsigned int)((info & SKIP_RESOURCE) != 0U),
                   (unsigned int)(EspNativeGraphicsCatalog_findSprite(resourceLogical) != NULL));
            return 0;
        }
        if (count >= MAX_VISIBLE_SPRITES) {
            ++stats->unsupported;
            printf("[NATIVESPRITE] OVERFLOW visibleCandidates>%u mapSprites=%u index=%u\n",
                   (unsigned int)MAX_VISIBLE_SPRITES,
                   (unsigned int)runtime->mapSpriteCount,
                   (unsigned int)i);
            return 0;
        }

        /* Raster witnesses are recorded by drawAt(), never BSP admission. */
        if (EspNativeFireVisual_mapMode(
                spriteRenderMode(resourceLogical), type, info) ==
            RENDER_MODE_ADD) {
            ++stats->mode7Objects;
        }
        else {
            ++stats->mode0Objects;
        }

        EspNativeSpriteVisual_coordinates(sprite.x, sprite.y, info,
                                          &visualX, &visualY);
        sortZ = EspNativeSpriteVisual_sortDepth(
            visualX, visualY, info, type,
            render->viewCos_, render->viewSin_, render->viewTransX);

        position = openOrderSlot(order, count, sortZ);
        order[position].index = (uint16_t)i;
        order[position].logical = (uint16_t)id;
        order[position].info = info;
        order[position].sortZ = sortZ;
        ++count;
    }

    for (i = 0U; i < count; ++i) {
        hash = fnv(hash, &order[i].index, 2U);
        hash = fnv(hash, &order[i].sortZ, 4U);
    }
    stats->orderFNV1a = hash;
    *outCount = count;
    return 1;
}

static int spans(Render_t* render,
                 Line_t* line,
                 const Frame* frame,
                 uint8_t renderMode,
                 int glow,
                 EspNativeSpriteStats* stats) {
    int dx = line->vert2.x - line->vert1.x;
    int step;
    int dSide;
    int dTex;
    int x;
    int x2;
    int tex;
    int depth;
    int constantScale = 0;

    if (renderMode != RENDER_MODE_NORMAL && renderMode != RENDER_MODE_ADD) {
        return 0;
    }
    if (dx <= 0) return 1;
    step = (MAXINT / dx) << 1;
    dSide = (int)DoomRPG_FixedMul(line->vert2.y - line->vert1.y, step);
    dTex = (int)DoomRPG_FixedMul(line->vert2.z - line->vert1.z, step);
    x = (line->vert1.x + 65535) >> 16;
    x2 = (line->vert2.x + 65535) >> 16;
    if (x < render->screenLeft) x = render->screenLeft;
    if (x2 > render->screenRight) x2 = render->screenRight;

    {
        int offset = (x << 16) - line->vert1.x;
        tex = line->vert1.z + DoomRPG_FixedMul(offset, dTex);
        depth = line->vert1.y + DoomRPG_FixedMul(offset, dSide);
    }

    /* A camera-facing billboard has identical projected depth at
     * both ends. dSide == 0 is the exact integer recurrence criterion,
     * also covering oriented spans whose projected delta rounds to zero. */
    if (dSide == 0 && x < x2 && depth > 0)
        constantScale = (0x40000000 / depth) << 2;

    while (x < x2) {
        int scale;
        int column;
        int texelStep;

        if (depth <= 0) return 0;
        scale = dSide == 0 ? constantScale : (0x40000000 / depth) << 2;
        /* Occluded columns still advance both original recurrences. */
        column = render->columnScale[x] >= scale
            ? (int)(DoomRPG_FixedMul(tex, scale) >> 16) : 0;
        depth += dSide;
        tex += dTex;

        if (render->columnScale[x] >= scale) {
            const uint8_t* bits;
            uint32_t cursor;
            int y = 0;

            if (column < 0 || column >= frame->width) return 0;
            texelStep = scale >> 3;
            bits = frame->mask + (uint32_t)column * (uint32_t)frame->pitch;
            cursor = frame->prefix[column];

            while (y < frame->height) {
                int start;
                int length;
                int screenY;
                int pixels;
                int pitch;
                int remaining;
                int worldY;
                uint32_t texelBase;
                int64_t position;
                uint16_t* destination;

                y = EspNativeSpriteMask_runEnd(bits, y, frame->height, 0);
                if (y >= frame->height) break;

                start = y;
                texelBase = cursor;
                y = EspNativeSpriteMask_runEnd(bits, y, frame->height, 1);
                length = y - start;
                cursor += (uint32_t)length;
                worldY = (64 - (frame->yMin + start)) - render->viewZ;
                pixels = (length * depth) >> 17;
                screenY = EspNativeRenderGeometry_halfScreenHeight(render->screenHeight) - ((worldY * depth) >> 17);
                position = ((int64_t)texelBase) << 12;

                if (screenY < render->screenTop) {
                    int cut = render->screenTop - screenY;
                    position += (int64_t)texelStep * cut;
                    pixels -= cut;
                    screenY = render->screenTop;
                }
                if (screenY + pixels > render->screenBottom) {
                    pixels = render->screenBottom - screenY;
                }
                if (pixels <= 0) continue;

                pitch = render->pitch >> 1;
                destination = (uint16_t*)render->pixels + pitch * screenY + x;
                remaining = pixels;
                if (glow) ++stats->glowSpanRuns;
                else ++stats->spanRuns;

                /* P2i: the same bounded cursor proof for mode 7.
                 * Preserve the original approximate RGB565 carry, and
                 * distinguish base-mode counters from glow counters. */
                if (renderMode == RENDER_MODE_ADD &&
                    frame->packedBytes <= MAX_TEXELS &&
                    position >= 0 && texelStep >= 0 &&
                    position + (int64_t)(remaining - 1) * texelStep <
                        ((int64_t)frame->packedBytes << 13)) {
                    uint32_t pos = (uint32_t)position;
                    int left = remaining;
                    while (left-- > 0) {
                        const uint8_t packed = frame->texels[pos >> 13];
                        const uint16_t source = frame->palette[
                            (packed >> ((pos >> 10) & 4U)) & 15U];
                        const uint32_t color = (uint32_t)(source & 0xf7deU) +
                            ((uint32_t)(*destination) & 0xf7deU);
                        const uint32_t carry = color & 0x10820U;
                        *destination = (uint16_t)((color & 0xf7deU) |
                            (carry >> 1) | (carry >> 2) | (carry >> 3));
                        destination += pitch;
                        pos += (uint32_t)texelStep;
                    }
                    if (glow) stats->glowPixels += (uint32_t)remaining;
                    else {
                        stats->pixelsDrawn += (uint32_t)remaining;
                        stats->mode7Pixels += (uint32_t)remaining;
                    }
                    continue;
                }

                /* P2h: prove the entire normal opaque span in bounds
                 * once. The 32-bit cursor is safe because packedBytes is
                 * bounded to 2048 and texelStep is a nonnegative int.
                 * Keep the original loop for additive/glow and malformed
                 * ranges, including its exact partial-failure semantics. */
                if (renderMode == RENDER_MODE_NORMAL && !glow &&
                    frame->packedBytes <= MAX_TEXELS &&
                    position >= 0 && texelStep >= 0 &&
                    position + (int64_t)(remaining - 1) * texelStep <
                        ((int64_t)frame->packedBytes << 13)) {
                    uint32_t pos = (uint32_t)position;
                    int left = remaining;
                    while (left-- > 0) {
                        const uint8_t packed = frame->texels[pos >> 13];
                        *destination = frame->palette[
                            (packed >> ((pos >> 10) & 4U)) & 15U];
                        destination += pitch;
                        pos += (uint32_t)texelStep;
                    }
                    stats->pixelsDrawn += (uint32_t)remaining;
                    continue;
                }

                while (remaining-- > 0) {
                    uint32_t packedIndex;
                    uint8_t packed;
                    int shift;
                    uint16_t source;

                    if (position < 0) return 0;
                    packedIndex = (uint32_t)(position >> 13);
                    if (packedIndex >= frame->packedBytes) return 0;
                    packed = frame->texels[packedIndex];
                    shift = (int)((position >> 10) & 4);
                    source = frame->palette[(packed >> shift) & 15U];

                    if (renderMode == RENDER_MODE_NORMAL) {
                        *destination = source;
                    }
                    else {
                        uint32_t color = (uint32_t)(source & 0xf7deU) +
                                         ((uint32_t)(*destination) & 0xf7deU);
                        uint32_t carry = color & 0x10820U;
                        *destination = (uint16_t)((color & 0xf7deU) |
                                                  (carry >> 1) |
                                                  (carry >> 2) |
                                                  (carry >> 3));
                        if (!glow) ++stats->mode7Pixels;
                    }

                    destination += pitch;
                    position += texelStep;
                    if (glow) ++stats->glowPixels;
                    else ++stats->pixelsDrawn;
                }
            }

            if (cursor != frame->prefix[column + 1]) return 0;
        }
        else {
            if (glow) ++stats->glowWallOccludedColumns;
            else ++stats->wallOccludedColumns;
        }
        ++x;
    }
    return 1;
}

#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
/* P2s: same projected integer column interval and scale as spans().
 * Only constant-depth billboards qualify. Unknown/degenerate geometry
 * takes the original checked decoder and raster path. No pixels read. */
static unsigned fullyOccludedColumns(const Render_t* render,
                                     const Line_t* line) {
    int x, x2, scale;
    if (line->vert2.x <= line->vert1.x ||
        line->vert1.y <= 0 || line->vert1.y != line->vert2.y ||
        line->vert1.y < 4) return 0U;
    x = (line->vert1.x + 65535) >> 16;
    x2 = (line->vert2.x + 65535) >> 16;
    if (x < render->screenLeft) x = render->screenLeft;
    if (x2 > render->screenRight) x2 = render->screenRight;
    if (x < 0 || x2 > render->screenWidth || x >= x2) return 0U;
    scale = (0x40000000 / line->vert1.y) << 2;
    if (scale <= 0) return 0U;
    for (int c = x; c < x2; ++c) {
        /* Equality is drawable in spans(), never reject it. */
        if (render->columnScale[c] >= scale) return 0U;
    }
    return (unsigned)(x2 - x);
}

#endif
static int drawWorldDropFrame(Render_t* render,
                              Frame* frame,
                              int32_t worldX,
                              int32_t worldY,
                              uint8_t renderMode,
                              EspNativeSpriteStats* stats) {
    Vertex_t center;
    Line_t line;
    int minimum;
    int maximum;

    if (render == NULL || frame == NULL || stats == NULL) return 0;
    minimum = frame->xMin - 32;
    maximum = frame->xMax - 32;
    memset(&line, 0, sizeof(line));
    memset(&center, 0, sizeof(center));
    center.x = worldX;
    center.y = worldY;
    EspNativeRenderGeometry_transformPoint(
        render->viewCos_, render->viewSin_, render->viewSin,
        render->viewCos, render->viewTransX, render->viewTransY,
        &center.x, &center.y);
    center.x -= 0x100000;
    if (center.x < 0x40000) {
        ++stats->nearCulled;
        return 1;
    }

    line.vert1 = center;
    line.vert2.x = center.x;
    line.vert2.y = center.y + (maximum << 16);
    line.vert2.z = maximum - minimum;
    line.vert1.y += minimum << 16;
    if (!EspNativeDynamicLineRender_clipLine(&line)) {
        ++stats->clipCulled;
        return 1;
    }
    EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert1.x, &line.vert1.y, &line.vert1.z);
    EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert2.x, &line.vert2.y, &line.vert2.z);
    return spans(render, &line, frame, renderMode, 0, stats);
}

static uint16_t currentPlayerTile(void) {
    const EspPlayerViewState* playerView = EspPlayerView_view();
    if (playerView == NULL || playerView->active == 0U ||
        playerView->viewX < 0 || playerView->viewY < 0 ||
        playerView->viewX >= 2048 || playerView->viewY >= 2048) {
        return UINT16_MAX;
    }
    return (uint16_t)(((uint16_t)(playerView->viewY >> 6) << 5) |
                      (uint16_t)(playerView->viewX >> 6));
}

static int buildPersistentDropOrder(
    Render_t* render,
    PersistentDropOrder order[ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS],
    uint32_t* outCount) {
    const EspNativeGameplayMonsterDropView* view =
        EspNativeGameplayMonsterDrop_view();
    const uint16_t playerTile = currentPlayerTile();
    uint32_t count = 0U;
    uint8_t slot;

    if (render == NULL || order == NULL || outCount == NULL) return 0;
    *outCount = 0U;
    if (view == NULL || view->active == 0U || view->visibleCount == 0U) {
        return 1;
    }

    for (slot = 0U; slot < ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS; ++slot) {
        const EspNativeGameplayMonsterDropRecord* drop = &view->records[slot];
        uint32_t position;
        int32_t sortZ;

        if (drop->active == 0U || drop->taken != 0U) continue;
        if (drop->tileIndex == playerTile &&
            drop->type != ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE) {
            printf("[MONSTERDROP] RENDER-CULL slot=%u tile=%u reason=player-tile pickup=pending-after-commit\n",
                   (unsigned int)slot,
                   (unsigned int)drop->tileIndex);
            continue;
        }
        if (count >= ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS) return 0;

        sortZ = (int32_t)(((int32_t)drop->worldX * render->viewCos_) +
                          ((int32_t)drop->worldY * render->viewSin_) +
                          render->viewTransX);

        position = count;
        while (position > 0U && sortZ >= order[position - 1U].sortZ) {
            order[position] = order[position - 1U];
            --position;
        }
        order[position].slot = slot;
        memset(order[position].reserved, 0, sizeof(order[position].reserved));
        order[position].sortZ = sortZ;
        ++count;
    }

    *outCount = count;
    return 1;
}

/* A native monster drop need not occur among the BSP's immutable sprite
 * requirements. Ensure its compact PAK-backed resource record BEFORE the
 * renderer opens its exclusive PAK lease. Includes checkpoint-restored drops.
 * No texels persist, and failure leaves gameplay/drop state untouched. */
static int primePersistentDropSprites(
    const PersistentDropOrder order[ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS],
    uint32_t count) {
    const EspNativeGameplayMonsterDropView* view =
        EspNativeGameplayMonsterDrop_view();
    uint32_t i;

    if (count == 0U) return 1;
    if (order == NULL || view == NULL || view->active == 0U ||
        view->records == NULL ||
        count > ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS) return 0;

    for (i = 0U; i < count; ++i) {
        const uint8_t slot = order[i].slot;
        const EspNativeGameplayMonsterDropRecord* drop;
        uint16_t logical;
        uint16_t resourceLogical;
        EspNativeGraphicsCatalogStatus status;

        if (slot >= ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS) return 0;
        drop = &view->records[slot];
        if (drop->active == 0U || drop->taken != 0U) return 0;
        logical = drop->defTile;
        resourceLogical = isLegacyCrossLogical(logical)
                            ? (uint16_t)(logical - 1U) : logical;
        if (resourceLogical >= 256U) return 0;
        if (EspNativeGraphicsCatalog_findSprite(resourceLogical) != NULL)
            continue;

        status = EspNativeGraphicsCatalog_ensureSprite(resourceLogical);
        if (status != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
            status != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) {
            printf("[MONSTERDROP] CATALOG-FAILED slot=%u defTile=%u resource=%u status=%u render=fail-closed\n",
                   (unsigned int)slot, (unsigned int)logical,
                   (unsigned int)resourceLogical, (unsigned int)status);
            return 0;
        }
        printf("[MONSTERDROP] CATALOG-PRIME slot=%u defTile=%u resource=%u status=%u backing=pak draw=pending\n",
               (unsigned int)slot, (unsigned int)logical,
               (unsigned int)resourceLogical, (unsigned int)status);
    }
    return 1;
}

static int drawPersistentDrop(Render_t* render,
                              const Sources* sources,
                              Frame* frame,
                              uint32_t seenLogical[8],
                              EspNativeSpriteStats* stats,
                              uint8_t slot) {
    static const int8_t crossOffsets[4][2] = {
        {16, 0}, {-16, 0}, {0, 16}, {0, -16}
    };
    const EspNativeGameplayMonsterDropView* view =
        EspNativeGameplayMonsterDrop_view();
    const EspNativeGameplayMonsterDropRecord* drop;
    uint16_t logical;
    uint16_t resourceLogical;
    uint32_t bspDrawsBefore;
    uint32_t bspNearBefore;
    uint32_t bspClipBefore;
    uint8_t copies;
    uint8_t i;

    if (render == NULL || sources == NULL || frame == NULL ||
        seenLogical == NULL || stats == NULL || view == NULL ||
        view->active == 0U ||
        slot >= ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS) {
        return 0;
    }
    drop = &view->records[slot];
    if (drop->active == 0U || drop->taken != 0U) return 0;

    bspDrawsBefore = stats->draws;
    bspNearBefore = stats->nearCulled;
    bspClipBefore = stats->clipCulled;

    logical = drop->defTile;
    resourceLogical =
        isLegacyCrossLogical(logical) ? (uint16_t)(logical - 1U) : logical;
    copies = isLegacyCrossLogical(logical) ? 4U : 1U;

    if (resourceLogical >= 256U ||
        EspNativeGraphicsCatalog_findSprite(resourceLogical) == NULL ||
        !loadFrame(sources, resourceLogical,
                   drop->type == ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE
                       ? 2U : 0U,
                   0, frame, seenLogical, stats)) {
        return 0;
    }

    for (i = 0U; i < copies; ++i) {
        const int32_t x = (int32_t)drop->worldX +
            (copies == 4U ? crossOffsets[i][0] : 0);
        const int32_t y = (int32_t)drop->worldY +
            (copies == 4U ? crossOffsets[i][1] : 0);
        if (!drawWorldDropFrame(render, frame, x, y,
                                spriteRenderMode(resourceLogical), stats)) {
            return 0;
        }
    }

    stats->draws = bspDrawsBefore;
    stats->nearCulled = bspNearBefore;
    stats->clipCulled = bspClipBefore;
    return 1;
}

static int drawTransientBatch(Render_t* render,
                              const Sources* sources,
                              Frame* frame,
                              uint32_t seenLogical[8],
                              EspNativeSpriteStats* stats) {
    uint8_t i;
    int minimum;
    int maximum;

    if (render == NULL || sources == NULL || frame == NULL ||
        seenLogical == NULL || stats == NULL ||
        transientWorldBatch.active == 0U ||
        transientWorldBatch.items == NULL ||
        transientWorldBatch.count == 0U) {
        return 0;
    }
    if (!loadFrame(sources,
                   transientWorldBatch.logical,
                   transientWorldBatch.animation,
                   0,
                   frame,
                   seenLogical,
                   stats)) {
        return 0;
    }

    minimum = frame->xMin - 32;
    maximum = frame->xMax - 32;
    for (i = 0U; i < transientWorldBatch.count; ++i) {
        const EspNativeSpriteTransient* item = &transientWorldBatch.items[i];
        Vertex_t center;
        Line_t line;
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
        uint32_t pixelsBefore = stats->pixelsDrawn;
#endif /* P2e normal-play witness */

        memset(&line, 0, sizeof(line));
        memset(&center, 0, sizeof(center));
        center.x = item->worldX;
        center.y = item->worldY;
        EspNativeRenderGeometry_transformPoint(
        render->viewCos_, render->viewSin_, render->viewSin,
        render->viewCos, render->viewTransX, render->viewTransY,
        &center.x, &center.y);
        center.x -= 0x100000;
        if (center.x < 0x40000) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
            printf("[NATIVESPRITE] TRANSIENT logical=%u anim=%u batch=%u/%u pos=%d,%d result=near-culled source=bounded-world-effect\n",
                   (unsigned int)transientWorldBatch.logical,
                   (unsigned int)transientWorldBatch.animation,
                   (unsigned int)(i + 1U),
                   (unsigned int)transientWorldBatch.count,
                   (int)item->worldX,
                   (int)item->worldY);
#endif /* P2e normal-play witness */
            continue;
        }

        line.vert1 = center;
        line.vert2.x = center.x;
        line.vert2.y = center.y + (maximum << 16);
        line.vert2.z = maximum - minimum;
        line.vert1.y += minimum << 16;

        if (!EspNativeDynamicLineRender_clipLine(&line)) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
            printf("[NATIVESPRITE] TRANSIENT logical=%u anim=%u batch=%u/%u pos=%d,%d result=clip-culled source=bounded-world-effect\n",
                   (unsigned int)transientWorldBatch.logical,
                   (unsigned int)transientWorldBatch.animation,
                   (unsigned int)(i + 1U),
                   (unsigned int)transientWorldBatch.count,
                   (int)item->worldX,
                   (int)item->worldY);
#endif /* P2e normal-play witness */
            continue;
        }
        EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert1.x, &line.vert1.y, &line.vert1.z);
        EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert2.x, &line.vert2.y, &line.vert2.z);
        if (!spans(render, &line, frame,
                   transientWorldBatch.logical == 204U
                       ? RENDER_MODE_ADD
                       : spriteRenderMode(transientWorldBatch.logical),
                   0, stats)) {
            return 0;
        }
        /* Transients are not immutable BSP candidates. Keep their real
         * span/pixel work in the shared diagnostics, while one frame decode is
         * shared by every simultaneous item in this bounded batch. */
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
        printf("[NATIVESPRITE] TRANSIENT logical=%u anim=%u batch=%u/%u pos=%d,%d pixels=%u accounting=out-of-bsp source=bounded-world-effect\n",
               (unsigned int)transientWorldBatch.logical,
               (unsigned int)transientWorldBatch.animation,
               (unsigned int)(i + 1U),
               (unsigned int)transientWorldBatch.count,
               (int)item->worldX,
               (int)item->worldY,
               (unsigned int)(stats->pixelsDrawn - pixelsBefore));
#endif /* P2e normal-play witness */
    }
    return 1;
}

#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
/* Only a synchronous revival preview borrows this renderer lease. */
static uint16_t revivalFxTarget = UINT16_MAX;
static uint8_t revivalFxPhase;
static uint32_t revivalFxPixels;
void EspNativeRevivalFx_begin(uint16_t sprite, uint8_t phase) {
    revivalFxTarget = phase < 3U ? sprite : UINT16_MAX;
    revivalFxPhase = phase;
    revivalFxPixels = 0U;
}
uint32_t EspNativeRevivalFx_end(void) {
    const uint32_t pixels = revivalFxPixels;
    revivalFxTarget = UINT16_MAX;
    revivalFxPixels = 0U;
    return pixels;
}

#endif

static int drawAt(Render_t* render,
                  const Sources* sources,
                  const Order* parent,
                  uint16_t logical,
                  uint8_t renderMode,
                  int glow,
                  int offsetX,
                  int offsetY,
                  Frame* frame,
                  uint32_t seenLogical[8],
                  EspNativeSpriteStats* stats,
                  uint32_t* crossAnimation, VariantContext* variants) {
    EspMapSprite sprite;
    Vertex_t center;
    Vertex_t swap;
    Line_t line;
    uint32_t animation;
    uint8_t entityType, entitySubtype;
    uint16_t entityLink, entityOrdinal;
    uint32_t rasterPixelsBefore;
    uint16_t originalPalette[16];
    uint8_t tinted = 0U;
    uint8_t usedVariant = 0U;
    const EspNativeGameplayMonsterRecord* visualMonster = NULL;
    EspNativeSpriteVariantId variant = ESP_NATIVE_SPRITE_VARIANT_ORIGINAL;
    int minimum;
    int maximum;
    int spriteX;
    int spriteY;
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
    /* P2r declaration BEGIN */
    FrameLocation deferredLocation;
    int deferredPayload = 0;
    /* P2r declaration END */
#endif
#if defined(DOOMRPG_ESP32_TRACE_SPRITE)
    uint32_t tracePixelsBefore = stats->pixelsDrawn;
#endif

    if (!EspMapRuntime_getMapSprite(parent->index, &sprite)) return 0;
    EspNativeSpriteVisual_coordinates(sprite.x, sprite.y, parent->info,
                                      &spriteX, &spriteY);
    spriteX += offsetX;
    spriteY += offsetY;

    if (!EspMapSpriteTopology_getEntity(parent->index,&entityType,
                                        &entitySubtype,&entityLink,
                                        &entityOrdinal)) return 0;
    /* Legacy Entity_initspawn: only actual non-CROSS fire map entities
     * use additive mode 7. Preserve independent glow/CROSS/transient modes,
     * resource lookup, depth, masking and draw order unchanged. */
    if (!glow) {
        renderMode = EspNativeFireVisual_mapMode(
            renderMode, entityType, parent->info);
    }
    /* Base and glow have distinct pixel counters: a cull or wall mask
     * must not claim a visible animation (including legacy CROSS copies). */
    rasterPixelsBefore = glow ? stats->glowPixels : stats->pixelsDrawn;
    animation = EspNativeAmbientSprite_frame(parent->info,entityType,
                                              entitySubtype,
                                              parent->index,ambientSampleMs);
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    const int revivalPreview = !glow && crossAnimation == NULL && entityType == ENEMY_TYPE &&
        (parent->info & ORIENT_MASK) == 0U && revivalFxTarget == parent->index;
    if (revivalPreview) animation = 2U; /* presentation-only corpse pose */
#endif
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if (!glow && entityType == 1U && entitySubtype == 10U &&
        (entityLink & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) &&
        subtype10TerminalFrame.active &&
        subtype10TerminalFrame.sprite == parent->index &&
        (animation == 0U || animation == 3U)) {
        if (!(parent->info & FIXED_ANIM))
            (void)EspNativeSubtype10Terminal_sample(
                &subtype10TerminalFrame.state, ambientSampleMs);
        animation = subtype10TerminalFrame.state.pose;
        subtype10TerminalFrame.lastSelected = 1U;
        subtype10TerminalFrame.lastSelectedMs = ambientSampleMs;
        subtype10TerminalFrame.lastPose = (uint8_t)animation;
        if (!subtype10TerminalFrame.selected) {
            subtype10TerminalFrame.selected = 1U;
            subtype10TerminalFrame.selectedMs = ambientSampleMs;
            subtype10TerminalFrame.selectedPose = (uint8_t)animation;
        }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        EspPerfMoveVisibility_noteUnsafe();
#endif
    }
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    /* Oriented geometry can depend on frame bounds: retain the full guard. */
    if ((parent->info & ORIENT_MASK) != 0U)
        EspPerfMoveVisibility_noteAmbientPhase(parent->info, entityType,
            entitySubtype, parent->index, ambientSampleMs);
#endif
    /* Project the billboard center once; its depth is independent of the
     * decoded frame bounds. Oriented sprites still require the frame. */
    if ((parent->info & ORIENT_MASK) == 0U) {
        memset(&center, 0, sizeof(center));
        center.x = spriteX;
        center.y = spriteY;
        EspNativeRenderGeometry_transformPoint(
        render->viewCos_, render->viewSin_, render->viewSin,
        render->viewCos, render->viewTransX, render->viewTransY,
        &center.x, &center.y);
        center.x -= 0x100000;
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
        /* P2q early decode rejection BEGIN */
        if (center.x < 0x40000 && crossAnimation == NULL && !glow &&
            logical < sources->spriteIds && logical < 256U &&
            EspNativeGraphicsCatalog_findSprite(logical) != NULL &&
            EspAssetPack_isMapFlashActive() && !EspAssetPack_isSourceProbeActive()) {
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=near-culled depth=%d animation=%u glow=%u\n", (unsigned int)parent->index, (unsigned int)center.x, (unsigned int)animation, (unsigned int)(glow != 0));
            ++stats->nearCulled;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            EspPerfMoveVisibility_noteAmbientNearCull(parent->info,
                entityType, ambientSampleMs);
#if DOOMRPG_PERF_SPRITE_SAMPLE
            if (spritePerf.active) ++spritePerf.nearLoadsAvoided;
#endif
#endif
            return 1;
        }
        /* P2q early decode rejection END */
#endif
    }
    /* Resolve appearance only after near admission, independent of activation,
     * attack pose, alive/dead state, grade and any gameplay RNG. CROSS and
     * companion effects never inherit the parent's weapon appearance. */
    if (!glow && crossAnimation == NULL &&
        EspNativeSpriteVariant_isZombie(logical, entityType, entitySubtype)) {
        visualMonster = EspNativeGameplayMonsterState_find(parent->index);
        variant = EspNativeSpriteVariant_select(logical, entityType,
                                                entitySubtype, visualMonster);
    }
    /* All four CROSS billboards use the same immutable logical frame and
     * one presentation clock sample. Reuse the caller-owned Frame only
     * within this four-copy group; never retain pixels or PAK offsets
     * across parents, map loads, or render calls. A frame-key mismatch
     * fails closed instead of silently rasterizing stale artwork. */
    if (crossAnimation != NULL && *crossAnimation != UINT32_MAX) {
        if (*crossAnimation != animation || frame->logical != logical) {
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=cross-frame-mismatch logical=%u animation=%u\n", (unsigned int)parent->index, (unsigned int)logical, (unsigned int)animation);
            return 0;
        }
    }
    else {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        P2J_START(loadStart);
#endif
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
        /* P2r bounds-only BEGIN */
        if (crossAnimation == NULL && !glow &&
            (parent->info & ORIENT_MASK) == 0U &&
            center.x >= 0x40000 &&
            EspAssetPack_isMapFlashActive() && !EspAssetPack_isSourceProbeActive()) {
            if (!loadFrameBounds(sources, logical, animation, frame,
                                 &deferredLocation, stats)) return 0;
            deferredPayload = 1;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
            P2J_ACCUM(loadStart, boundsUs, boundsCalls);
#endif
        } else
        /* P2r bounds-only END */
#endif
        if (!loadMapFrame(sources, logical, animation, glow,
                          frame, seenLogical, stats, variants, variant, &usedVariant)) {
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=frame-failed logical=%u animation=%u glow=%u\n", (unsigned int)parent->index, (unsigned int)logical, (unsigned int)animation, (unsigned int)(glow != 0));
            return 0;
        }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
        if (!deferredPayload)
#endif
            P2J_ACCUM(loadStart, loadUs, loadCalls);
#endif
        if (crossAnimation != NULL) *crossAnimation = animation;
    }

    minimum = frame->xMin - 32;
    maximum = frame->xMax - 32;
    memset(&line, 0, sizeof(line));
    line.vert1.z = 0;
    line.vert2.z = maximum - minimum;

    if ((parent->info & ORIENT_MASK) == 0U) {
        if (center.x < 0x40000) {
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=near-culled depth=%d animation=%u glow=%u\n", (unsigned int)parent->index, (int)center.x, (unsigned int)animation, (unsigned int)(glow != 0));
            if (glow) ++stats->glowNearCulled;
            else ++stats->nearCulled;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            EspPerfMoveVisibility_noteAmbientNearCull(parent->info,
                entityType, ambientSampleMs);
#endif
            return 1;
        }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        /* P2p: center depth cannot depend on frame bounds or animation. */
        EspPerfMoveVisibility_noteAmbientPhase(parent->info, entityType,
            entitySubtype, parent->index, ambientSampleMs);
#endif

        line.vert1 = center;
        line.vert2.x = center.x;
        line.vert2.y = center.y + (maximum << 16);
        line.vert2.z = maximum - minimum;
        line.vert1.y += minimum << 16;
    }
    else {
        const int flip = (parent->info & FLIP_HORIZONTAL) != 0U;

        if ((parent->info & ORIENT_NORTH) != 0U) {
            line.vert1.x = flip ? spriteX - minimum : spriteX + minimum;
            line.vert2.x = flip ? spriteX - maximum : spriteX + maximum;
            line.vert1.y = spriteY;
            line.vert2.y = spriteY;
        }
        else if ((parent->info & ORIENT_SOUTH) != 0U) {
            line.vert1.x = flip ? spriteX + minimum : spriteX - minimum;
            line.vert2.x = flip ? spriteX + maximum : spriteX - maximum;
            line.vert1.y = spriteY;
            line.vert2.y = spriteY;
        }
        else if ((parent->info & ORIENT_WEST) != 0U) {
            line.vert1.y = flip ? spriteY - minimum : spriteY + minimum;
            line.vert2.y = flip ? spriteY - maximum : spriteY + maximum;
            line.vert1.x = spriteX;
            line.vert2.x = spriteX;
        }
        else if ((parent->info & ORIENT_EAST) != 0U) {
            line.vert1.y = flip ? spriteY + minimum : spriteY - minimum;
            line.vert2.y = flip ? spriteY + maximum : spriteY - maximum;
            line.vert1.x = spriteX;
            line.vert2.x = spriteX;
        }
        else {
            ++stats->unsupported;
            printf("[NATIVESPRITE] UNSUPPORTED orient-combination index=%u id=%u info=%08x\n",
                   (unsigned int)parent->index,
                   (unsigned int)logical,
                   (unsigned int)parent->info);
            return 0;
        }

        if (((line.vert1.x - render->viewX) *
             (line.vert2.y - line.vert1.y)) +
            ((line.vert1.y - render->viewY) *
             (-(line.vert2.x - line.vert1.x))) <= 0) {
            if ((parent->info & TWO_SIDED) == 0U) {
                TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=backface-culled animation=%u glow=%u\n", (unsigned int)parent->index, (unsigned int)animation, (unsigned int)(glow != 0));
                if (glow) ++stats->glowClipCulled;
                else ++stats->clipCulled;
                return 1;
            }
            swap = line.vert1;
            line.vert1 = line.vert2;
            line.vert2 = swap;
        }

        EspNativeRenderGeometry_transformPoint(
            render->viewCos_, render->viewSin_, render->viewSin,
            render->viewCos, render->viewTransX, render->viewTransY,
            &line.vert1.x, &line.vert1.y);
        EspNativeRenderGeometry_transformPoint(
            render->viewCos_, render->viewSin_, render->viewSin,
            render->viewCos, render->viewTransX, render->viewTransY,
            &line.vert2.x, &line.vert2.y);
    }

    if (!EspNativeDynamicLineRender_clipLine(&line)) {
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
        /* P2r clip counter BEGIN */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        if (deferredPayload && spritePerf.active) ++spritePerf.clipPayloadsAvoided;
#endif
        /* P2r clip counter END */
#endif
        TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=clip-culled animation=%u glow=%u\n", (unsigned int)parent->index, (unsigned int)animation, (unsigned int)(glow != 0));
        if (glow) ++stats->glowClipCulled;
        else ++stats->clipCulled;
        return 1;
    }
    EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert1.x, &line.vert1.y, &line.vert1.z);
    EspNativeRenderGeometry_projectVertex(
        render->screenWidth, EspNativeRenderGeometry_fracHalfScreenWidth(render->screenWidth),
        &line.vert2.x, &line.vert2.y, &line.vert2.z);
#if defined(DOOMRPG_PERF_NEAR_LOAD) && DOOMRPG_PERF_NEAR_LOAD
    /* P2r payload BEGIN */
    if (deferredPayload) {
        /* P2s: the existing depth buffer proves all columns invisible.
         * Preserve the exact wall-occluded count and potential phase
         * guard, while avoiding palette/mask/texels and span traversal. */
        const unsigned occluded =
            (renderMode == RENDER_MODE_NORMAL || renderMode == RENDER_MODE_ADD)
            ? fullyOccludedColumns(render, &line) : 0U;
        if (occluded != 0U) {
            stats->wallOccludedColumns += occluded;
            /* spans() succeeds even with zero drawable columns. Count
             * this finished base object exactly as the original path. */
            ++stats->draws;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
            if (spritePerf.active) ++spritePerf.wallPayloadsAvoided;
#endif
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=wall-occluded columns=%u\n",
                (unsigned int)parent->index, occluded);
            return 1;
        }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        P2J_START(payloadStart);
#endif
        if (!loadMapFramePayload(sources, glow, frame, &deferredLocation,
                                 seenLogical, stats, variants, variant,
                                 animation, &usedVariant)) return 0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        P2J_ACCUM(payloadStart, loadUs, loadCalls);
#endif
    }
    /* P2r payload END */
#endif
    /* Source Render_renderSpriteObject() sets damageBlend while this monster's
     * 100ms damageBlendTime lives. Render_getSpanMode() then saturates its
     * 16-entry palette once and clears that flag before drawing the span.
     * This affects only real enemy base sprites, not glow/billboards or the
     * cached immutable resource. Restore all 32 palette bytes even if a
     * span fails, so CROSS reuse, subsequent enemies and retries are exact. */
    if (entityType == ENEMY_TYPE && glow == 0 &&
        renderMode == RENDER_MODE_NORMAL &&
        EspNativeGameplayMonsterCombat_damageBlend(
            parent->index, DoomRPG_GetUpTimeMS())) {
        unsigned int k;
        memcpy(originalPalette, frame->palette, sizeof(originalPalette));
        for (k = 0U; k < 16U; ++k) {
            frame->palette[k] =
                EspNativePlayerPainVisual_weaponColor(frame->palette[k]);
        }
        tinted = 1U;
    }
    {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        P2J_START(spanStart);
#endif
        const int drawn = spans(render, &line, frame, renderMode, glow, stats);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        P2J_ACCUM(spanStart, spanUs, spanCalls);
#endif
        if (tinted != 0U) {
            memcpy(frame->palette, originalPalette, sizeof(originalPalette));
        }
        if (!drawn) {
            TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=span-failed animation=%u glow=%u\n", (unsigned int)parent->index, (unsigned int)animation, (unsigned int)(glow != 0));
            return 0;
        }
    }
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if (revivalPreview && stats->pixelsDrawn > rasterPixelsBefore &&
        line.vert1.y == line.vert2.y && line.vert1.y > 0) {
        const int depth = line.vert1.y;
        const int scale = (0x40000000 / depth) << 2;
        const int x0 = (line.vert1.x + 65535) >> 16;
        const int x1 = (line.vert2.x + 65535) >> 16;
        const int floorY = EspNativeRenderGeometry_halfScreenHeight(render->screenHeight) -
            (int)(((int64_t)(64 - frame->yMax - render->viewZ) * depth) >> 17);
        const int height = (int)(((int64_t)46 * depth) >> 17);
        revivalFxPixels += EspNativeRevivalFx_paint((uint16_t*)render->pixels,
            render->pitch >> 1, render->screenRight, render->screenBottom,
            render->columnScale, x0, x1, floorY, height, scale, revivalFxPhase);
    }
#endif
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER /* P2e normal-play witness */
    if (visualMonster != NULL)
        logVariantWitness(visualMonster, logical, animation, usedVariant,
                          stats->pixelsDrawn - rasterPixelsBefore);
#endif /* P2e normal-play witness */
    TRACE_SPRITE(parent->index, "[SPRITETRACE] DRAW sprite=%u result=rasterized pos=%d,%d logical=%u animation=%u actual=%u glow=%u pixels=%u\n",
                 (unsigned int)parent->index, spriteX, spriteY,
                 (unsigned int)logical, (unsigned int)animation,
                 (unsigned int)frame->actual, (unsigned int)(glow != 0),
                 (unsigned int)(stats->pixelsDrawn - tracePixelsBefore));
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if (!glow && entityType == 1U && entitySubtype == 10U &&
        subtype10TerminalFrame.active &&
        subtype10TerminalFrame.sprite == parent->index &&
        subtype10TerminalFrame.lastSelected &&
        subtype10TerminalFrame.lastSelectedMs == ambientSampleMs &&
        animation == subtype10TerminalFrame.lastPose &&
        stats->pixelsDrawn > rasterPixelsBefore) {
        subtype10TerminalFrame.lastRaster = 1U;
        if (subtype10TerminalFrame.selectedMs == ambientSampleMs)
            subtype10TerminalFrame.rasterized = 1U;
    }
#endif
    if (EspNativeAmbientSprite_rasterCandidate(
            parent->info, entityType, rasterPixelsBefore,
            glow ? stats->glowPixels : stats->pixelsDrawn)) {
        ++stats->ambientCandidates;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        EspPerfMoveVisibility_noteAmbientRasterPhase(parent->info, entityType,
            entitySubtype, parent->index, ambientSampleMs);
#endif
        if (!glow && EspNativeAmbientSprite_fireEligible(
                         parent->info, entityType)) {
            /* Only completed masked pixels, never admission/near-cull,
             * count as real fire: record the first LCD witness. The native
             * 375ms ambient clock now owns ALL fast sprites including fire. */
            if (stats->fireRasterCount == 0U) {
                stats->fireSampleIndex = parent->index;
                stats->fireSampleLogical = logical;
                stats->fireSampleActual = frame->actual;
                stats->fireSamplePhase = (uint8_t)animation;
                stats->fireSampleMs = ambientSampleMs;
            }
            ++stats->fireRasterCount;
        }
        if (EspNativeAmbientSprite_fast(entityType))
            ++stats->ambientFastCandidates;
        if (EspNativeAmbientSprite_rapid(entityType,entitySubtype))
            ++stats->ambientRapidCandidates;
    }
    if (glow) ++stats->glowDraws;
    else ++stats->draws;
    return 1;
}

static int drawLegacyCross(Render_t* render,
                           const Sources* sources,
                           const Order* parent,
                           Frame* frame,
                           uint32_t seenLogical[8],
                           EspNativeSpriteStats* stats) {
    static const int8_t offsets[4][2] = {
        {16, 0}, {-16, 0}, {0, 16}, {0, -16}
    };
    uint16_t resourceLogical;
    uint32_t drawsBefore;
    uint32_t nearBefore;
    uint32_t clipBefore;
    uint32_t subDraws;
    uint32_t subNear;
    uint32_t subClip;
    uint32_t i;
    uint32_t crossAnimation = UINT32_MAX;

    if (parent == NULL || !isLegacyCrossLogical(parent->logical) ||
        (parent->info & CROSS) == 0U ||
        (parent->info & ORIENT_MASK) != 0U) {
        ++stats->unsupported;
        return 0;
    }

    resourceLogical = (uint16_t)(parent->logical - 1U);
    if (spriteRenderMode(resourceLogical) != RENDER_MODE_NORMAL ||
        glowFor(resourceLogical) != 0U ||
        EspNativeGraphicsCatalog_findSprite(resourceLogical) == NULL) {
        ++stats->unsupported;
        return 0;
    }

    drawsBefore = stats->draws;
    nearBefore = stats->nearCulled;
    clipBefore = stats->clipCulled;
    for (i = 0U; i < 4U; ++i) {
        if (!drawAt(render, sources, parent, resourceLogical,
                    RENDER_MODE_NORMAL, 0,
                    offsets[i][0], offsets[i][1],
                    frame, seenLogical, stats, &crossAnimation, NULL)) {
            return 0;
        }
    }

    subDraws = stats->draws - drawsBefore;
    subNear = stats->nearCulled - nearBefore;
    subClip = stats->clipCulled - clipBefore;

    /* Four physical billboards are one map-sprite candidate. Collapse only the
     * object accounting counters back to one logical result; pixels/spans/frame
     * loads intentionally retain the real work performed by all four copies. */
    stats->draws = drawsBefore;
    stats->nearCulled = nearBefore;
    stats->clipCulled = clipBefore;
    if (subDraws != 0U) ++stats->draws;
    else if (subNear != 0U) ++stats->nearCulled;
    else ++stats->clipCulled;

#if !defined(ARDUINO) || !defined(DOOMRPG_ESP32) || DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    printf("[NATIVESPRITE] CROSS index=%u id=%u resource=%u copies=4 draws=%u near=%u clip=%u accounting=1\n",
           (unsigned int)parent->index,
           (unsigned int)parent->logical,
           (unsigned int)resourceLogical,
           (unsigned int)subDraws,
           (unsigned int)subNear,
           (unsigned int)subClip);
#else
    (void)subClip; /* Diagnostic only; logical accounting above is unchanged. */
#endif
    return 1;
}

static int drawParentAndGlow(Render_t* render,
                             const Sources* sources,
                             const Order* parent,
                             Frame* frame,
                             uint32_t seenLogical[8],
                             EspNativeSpriteStats* stats,
                             VariantContext* variants) {
    uint16_t glowLogical;

    if ((parent->info & CROSS) != 0U) {
        return drawLegacyCross(render, sources, parent,
                               frame, seenLogical, stats);
    }

    if (!drawAt(render, sources, parent, parent->logical,
                spriteRenderMode(parent->logical), 0, 0, 0,
                frame, seenLogical, stats, NULL, variants)) {
        return 0;
    }

    glowLogical = glowFor(parent->logical);
    if (glowLogical == 0U) return 1;
    ++stats->glowCompanions;
    if (EspNativeGraphicsCatalog_findSprite(glowLogical) == NULL) {
        ++stats->glowDeferred;
        return 0;
    }
    return drawAt(render, sources, parent, glowLogical,
                  RENDER_MODE_ADD, 1, 0, 0,
                  frame, seenLogical, stats, NULL, NULL);
}

static int renderImpl(struct Render_s* renderBase,
                      const EspPlayerViewState* pose,
                      int preview,
                      EspNativeSubtype10FrameCollection* collection,
                      EspNativeSpriteStats* outStats) {
    Render_t* render = (Render_t*)renderBase;
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* view = pose;
    Scratch* saved = NULL;
    Sources sources;
    VariantContext variants = {0};
    SpriteWorkspace* workspace = NULL;
    EspNativeSpriteStats stats;
    uint32_t orderCount = 0U;
    uint32_t dropOrderCount = 0U;
    uint32_t i;
    uint32_t dropIndex = 0U;
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    SpriteOrderProbe orderProbe;
    int64_t orderScanDone = 0LL;
    int64_t profileT0 = 0LL;
    int64_t profileT1 = 0LL;
    int64_t profileT2 = 0LL;
    int64_t profileT3 = 0LL;
    int64_t profileT4 = 0LL;
    int64_t profileT5 = 0LL;
    int64_t profileT6 = 0LL;
#endif
    int opened = 0;
    int ok = 0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    int64_t j0=0LL,j1=0LL,j2=0LL,j3=0LL,j4=0LL,j5=0LL;
    spritePerf.active = 0U;
#endif

    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (render == NULL || outStats == NULL || runtime == NULL || view == NULL ||
        !EspMapSpriteTopology_isReady() ||
        !EspNativeGraphicsCatalog_isReady() || EspAssetPack_isOpen() ||
        render->screenWidth != SCREEN_W || render->columnScale == NULL ||
        render->framebuffer == NULL || runtime->nodeCount == 0U ||
        runtime->lineCount == 0U) {
        return 0;
    }

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT0 = esp_timer_get_time();
#endif
    workspace = (SpriteWorkspace*)malloc(sizeof(*workspace));
    if (workspace == NULL) return 0;
    saved = (Scratch*)malloc(sizeof(*saved));
    if (saved == NULL) {
        free(workspace);
        return 0;
    }
    /* P4a: Frame is scratch, not retained state. Every draw admits bounds
     * and loads its complete live payload before consumption (CROSS reuse
     * starts with a successful first load). Clear all other workspace bytes
     * exactly as before, including rejected/seen/visibility bookkeeping. */
    memset((uint8_t*)workspace + offsetof(SpriteWorkspace, order), 0,
           sizeof(*workspace) - offsetof(SpriteWorkspace, order));
    memset(saved, 0, sizeof(*saved));
    memset(&stats, 0, sizeof(stats));
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    memset(&orderProbe, 0, sizeof(orderProbe));
#endif
    saveScratch(render, saved);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    ++spritePerf.ordinal;
    spritePerf.active = (uint8_t)((spritePerf.ordinal & 15U) == 0U);
    if (spritePerf.active) {
        spritePerf.readUs=spritePerf.readCalls=spritePerf.loadUs=0U;
        spritePerf.loadCalls=spritePerf.spanUs=spritePerf.spanCalls=0U;
        spritePerf.nearLoadsAvoided=0U;
        spritePerf.clipPayloadsAvoided=spritePerf.boundsUs=spritePerf.boundsCalls=0U;
        spritePerf.wallPayloadsAvoided=0U;
        j0=esp_timer_get_time();
    }
#endif
    if (scratchOwnerLogged == 0U) {
        scratchOwnerLogged = 1U;
        DRPG_LOGD("[SPRITEPROFILE] STACK-OWNER scratchBytes=%u storage=heap stackScratchBytes=0 workspaceBytes=%u reason=loopTask-headroom\n",
               (unsigned int)sizeof(*saved),
               (unsigned int)sizeof(*workspace));
    }

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT1 = esp_timer_get_time();
#endif
    ambientSampleMs = (uint32_t)(esp_timer_get_time()/1000LL);
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    /* A failed frame or visual preview never publishes the sampled timer. */
    subtype10TerminalFrame = subtype10Terminal;
    subtype10TerminalFrame.lastSelected = 0U;
    subtype10TerminalFrame.lastSelectedMs = 0U;
    subtype10TerminalFrame.lastPose = 0U;
    subtype10TerminalFrame.lastRaster = 0U;
#endif
    if (!(preview
              ? EspNativeBspVisibility_buildForView(
                    render, view, &workspace->visibility)
              : EspNativeBspVisibility_build(render, &workspace->visibility)) ||
        !setupDrawView(render, view, &workspace->visibility)) {
        goto done;
    }

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT2 = esp_timer_get_time();
#endif

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if (!preview) {
        EspPerfMoveVisibility_observe(&workspace->visibility, ambientSampleMs);
        if (transientWorldBatch.active != 0U)
            EspPerfMoveVisibility_noteUnsafe();
    }
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_STAMP(j1);
#endif
    stats.depthNodes = workspace->visibility.nodes;
    stats.depthLeaves = workspace->visibility.leaves;
    stats.depthNodeCulled = workspace->visibility.nodeCull;
    stats.depthLines = workspace->visibility.lines;
    stats.depthBackfaceCulled = workspace->visibility.backfaceCull;
    stats.depthClipCulled = workspace->visibility.clipCull;
    stats.depthOccluders = workspace->visibility.occluders;
    stats.depthSpriteSpans = workspace->visibility.spriteSpans;

    if (!buildOrder(render, runtime, &workspace->visibility,
                    workspace->order, &stats, &orderCount, preview,
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
                    preview ? NULL : workspace->rejected,
#endif
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
                    spritePhaseSampleCount < 16U ? &orderProbe : NULL
#else
                    NULL
#endif
                    )) {
        goto done;
    }
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    orderScanDone = esp_timer_get_time();
#endif
    if (!buildPersistentDropOrder(render, workspace->dropOrder,
                                  &dropOrderCount) ||
        !primePersistentDropSprites(workspace->dropOrder, dropOrderCount)) {
        goto done;
    }
    if (collection != NULL) {
        /* Same definitive BSP and historical post-order query position.
         * No memo reuse after drops or transients; never publish here. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        const uint8_t* memo =
            dropOrderCount == 0U && transientWorldBatch.active == 0U
                ? workspace->rejected : NULL;
#else
        const uint8_t* memo = NULL;
#endif
        if (!EspNativeSubtype10FrameCollection_collectFinal(
                collection, &workspace->visibility, memo, NULL)) goto done;
    }
    else if (!preview && EspMapAutomapState_isReady()) {
        uint16_t linesMutated = 0U;
        uint16_t spritesMutated = 0U;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        uint16_t reused = 0U;
        /* No world changes between buildOrder and publication. Restrict
         * reuse to no-drop frames, excluding the catalog prime path too. */
        const int automapOk = EspNativeBspVisibility_publishAutomapWithRejected(
                &workspace->visibility,
                dropOrderCount == 0U && transientWorldBatch.active == 0U
                    ? workspace->rejected : NULL,
                &linesMutated, &spritesMutated, &reused);
#else
        const int automapOk = EspNativeBspVisibility_publishAutomap(
                &workspace->visibility,
                &linesMutated,
                &spritesMutated);
#endif
        if (!automapOk) {
            printf("[AUTOMAPVIS] FAILED source=world-render\n");
            goto done;
        }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
        if (spritePerf.active)
            printf("[PERFGAMEP2L] ordinal=%u rejectedReused=%u sprites=%u sample=1/16\n",
                   (unsigned)spritePerf.ordinal, (unsigned)reused,
                   (unsigned)runtime->mapSpriteCount);
#endif
        if (linesMutated != 0U || spritesMutated != 0U) {
            printf("[AUTOMAPVIS] PUBLISH source=world-render lines+=%u sprites+=%u mutation=render-derived\n",
                   (unsigned int)linesMutated,
                   (unsigned int)spritesMutated);
        }
    }
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT3 = esp_timer_get_time();
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_STAMP(j2);
#endif
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;
    opened = 1;
    if (!initSources(&sources, &stats)) goto done;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_STAMP(j3);
#endif
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT4 = esp_timer_get_time();
#endif

    i = 0U;
    dropIndex = 0U;
    while (i < orderCount || dropIndex < dropOrderCount) {
        const int drawDrop =
            dropIndex < dropOrderCount &&
            (i >= orderCount ||
             workspace->dropOrder[dropIndex].sortZ >=
                 workspace->order[i].sortZ);

        if (drawDrop) {
            if (!drawPersistentDrop(render, &sources, &workspace->frame,
                                    workspace->seenLogical, &stats,
                                    workspace->dropOrder[dropIndex].slot)) {
                goto done;
            }
            ++dropIndex;
        }
        else {
            if (!drawParentAndGlow(render, &sources, &workspace->order[i],
                                   &workspace->frame, workspace->seenLogical,
                                   &stats, &variants)) {
                goto done;
            }
            ++i;
        }
    }
    if (transientWorldBatch.active != 0U &&
        !drawTransientBatch(render, &sources, &workspace->frame,
                            workspace->seenLogical, &stats)) {
        goto done;
    }

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT5 = esp_timer_get_time();
#endif

#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_STAMP(j4);
#endif
    /* A complete frame need not contain a visible additive sprite or glow.
     * Those nonzero witnesses happened to hold on Entrance and Junction,
     * but not on every sector/camera pose. Accept only if *every* real map
     * sprite and admitted companion is accounted for without unsupported
     * resources. Missing resources and partial rasterization still fail
     * closed through the checks above and the frame compositor. */
    ok = stats.objects == runtime->mapSpriteCount &&
         stats.unsupported == 0U && stats.glowDeferred == 0U &&
         stats.hidden + stats.bspRejected + stats.bspCandidates ==
             stats.objects &&
         stats.mode0Objects + stats.mode7Objects == stats.bspCandidates &&
         stats.draws + stats.nearCulled + stats.clipCulled ==
             stats.bspCandidates &&
         stats.glowDraws + stats.glowNearCulled + stats.glowClipCulled ==
             stats.glowCompanions;
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    profileT6 = esp_timer_get_time();
#endif

done:
    if (opened || EspAssetPack_isOpen()) EspAssetPack_close();
    restoreScratch(render, saved);
    if (!scratchMatches(render, saved)) ok = 0;
    free(saved);
    free(workspace);
    if (collection == NULL && ok) {
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if (!preview) {
            subtype10LastSettledSampleMs = ambientSampleMs;
            subtype10Terminal = subtype10TerminalFrame;
        }
#endif
        ambientSuspended=0U;
        ambientPresentedMs=ambientSampleMs;
        ambientCandidates=(uint8_t)(stats.ambientCandidates!=0U);
        ambientFastCandidates=(uint8_t)(stats.ambientFastCandidates!=0U);
        ambientRapidCandidates=(uint8_t)(stats.ambientRapidCandidates!=0U);
    } else if (collection == NULL) EspNativeSpriteRenderer_suspendAmbient();
    *outStats = stats;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && DOOMRPG_PERF_SPRITE_SAMPLE
    P2J_STAMP(j5);
    if (spritePerf.active && ok) {
        /* readUs overlaps sources/load/draw; do not sum those metrics. */
        printf("[PERFGAMEP2J] ordinal=%u preview=%u candidates=%u drops=%u transient=%u visibilityUs=%u orderUs=%u sourcesUs=%u drawUs=%u tailUs=%u readCalls=%u readUs=%u mapLoadCalls=%u mapLoadUs=%u mapSpanCalls=%u mapSpanUs=%u packReads=%u pixels=%u glowPixels=%u sample=1/16\n",
            (unsigned)spritePerf.ordinal,(unsigned)preview,(unsigned)orderCount,
            (unsigned)dropOrderCount,(unsigned)transientWorldBatch.active,
            (unsigned)(j1-j0),(unsigned)(j2-j1),(unsigned)(j3-j2),
            (unsigned)(j4-j3),(unsigned)(j5-j4),
            (unsigned)spritePerf.readCalls,(unsigned)spritePerf.readUs,
            (unsigned)spritePerf.loadCalls,(unsigned)spritePerf.loadUs,
            (unsigned)spritePerf.spanCalls,(unsigned)spritePerf.spanUs,
            (unsigned)stats.packReads,(unsigned)stats.pixelsDrawn,
            (unsigned)stats.glowPixels);
        printf("[PERFGAMEP2Q] ordinal=%u preview=%u nearLoadsAvoided=%u mapLoadCalls=%u sample=1/16\n",
            (unsigned)spritePerf.ordinal, (unsigned)preview,
            (unsigned)spritePerf.nearLoadsAvoided, (unsigned)spritePerf.loadCalls);
        printf("[PERFGAMEP2R] ordinal=%u clipPayloadsAvoided=%u boundsCalls=%u boundsUs=%u sample=1/16\n",
            (unsigned)spritePerf.ordinal, (unsigned)spritePerf.clipPayloadsAvoided,
            (unsigned)spritePerf.boundsCalls, (unsigned)spritePerf.boundsUs);
        printf("[PERFGAMEP2S] ordinal=%u wallPayloadsAvoided=%u sample=1/16\n",
            (unsigned)spritePerf.ordinal, (unsigned)spritePerf.wallPayloadsAvoided);
    }
    spritePerf.active = 0U;
#endif
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    if (ok && spritePhaseSampleCount < 16U && profileT0 != 0LL &&
        profileT1 >= profileT0 && profileT2 >= profileT1 &&
        profileT3 >= profileT2 && profileT4 >= profileT3 &&
        profileT5 >= profileT4 && profileT6 >= profileT5) {
        const int64_t finished = esp_timer_get_time();
        ++spritePhaseSampleCount;
        if (orderScanDone >= profileT2 && profileT3 >= orderScanDone) {
            const uint32_t scanUs =
                (uint32_t)(orderScanDone - profileT2);
            const uint32_t recordsAndLeaves =
                orderProbe.recordUs + orderProbe.leafQueryUs;
            printf("[SPRITEORDER] sample=%u preview=%u records=%u hidden=%u queried=%u recordUs=%u leafUs=%u otherScanUs=%u scanUs=%u postScanUs=%u candidates=%u\n",
                   (unsigned int)spritePhaseSampleCount,
                   (unsigned int)preview,
                   (unsigned int)orderProbe.records,
                   (unsigned int)orderProbe.hidden,
                   (unsigned int)orderProbe.queried,
                   (unsigned int)orderProbe.recordUs,
                   (unsigned int)orderProbe.leafQueryUs,
                   (unsigned int)(scanUs >= recordsAndLeaves
                                      ? scanUs - recordsAndLeaves : 0U),
                   (unsigned int)scanUs,
                   (unsigned int)(profileT3 - orderScanDone),
                   (unsigned int)orderCount);
        }
        printf("[SPRITEPHASE] sample=%u preview=%u allocUs=%u visibilityUs=%u orderUs=%u sourcesUs=%u drawUs=%u validateUs=%u cleanupUs=%u sprites=%u drops=%u draws=%u pixels=%u\n",
               (unsigned int)spritePhaseSampleCount,
               (unsigned int)preview,
               (unsigned int)(profileT1 - profileT0),
               (unsigned int)(profileT2 - profileT1),
               (unsigned int)(profileT3 - profileT2),
               (unsigned int)(profileT4 - profileT3),
               (unsigned int)(profileT5 - profileT4),
               (unsigned int)(profileT6 - profileT5),
               (unsigned int)(finished - profileT6),
               (unsigned int)orderCount,
               (unsigned int)dropOrderCount,
               (unsigned int)stats.draws,
               (unsigned int)stats.pixelsDrawn);
    }
#endif
    return ok;
}

/* The canonical route keeps its original visibility and automap effects.
 * Intermediate camera paints skip them and never make monsters active. */
int EspNativeSpriteRenderer_render(struct Render_s* render,
                                   EspNativeSpriteStats* outStats) {
    return renderImpl(render, EspPlayerView_view(), 0, NULL, outStats);
}

int EspNativeSpriteRenderer_renderVisual(
    struct Render_s* render,
    const struct EspPlayerViewState_s* pose,
    EspNativeSpriteStats* outStats) {
    return renderImpl(render, (const EspPlayerViewState*)pose, 1, NULL, outStats);
}

int EspNativeSpriteRenderer_renderCollected(
    struct Render_s* render,
    EspNativeSubtype10FrameCollection* collection,
    EspNativeSpriteStats* outStats) {
    const EspPlayerViewState* view = EspPlayerView_view();
    const uint32_t previousSample = ambientSampleMs;
    int ok = 0;
    if (outStats) memset(outStats, 0, sizeof(*outStats));
    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&
        view && view->active == 1U &&
        view->viewX == view->destX && view->viewY == view->destY &&
        view->viewAngle == view->destAngle && (view->viewAngle & 63) == 0 &&
        transientWorldBatch.active == 0U) {
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if (subtype10Terminal.active == 0U)
#endif
            ok = renderImpl(render, view, 0, collection, outStats);
    }
    ambientSampleMs = previousSample;
    if (!ok) EspNativeSubtype10FrameCollection_invalidate(collection);
    return ok;
}
