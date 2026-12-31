#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "Render.h"

#include <esp_timer.h>
#include "esp_perf_game_p1.h"

#include "esp_asset_pack.h"
#include "doomrpg_log.h"
#include "esp_native_first_frame.h"
#include "esp_native_raster_contract.h"
#include "esp_native_gameplay_frame.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_native_gameplay_frame_hd.h"
#include "esp_native_gameplay_session.h"
#endif

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_audio_entrance_music.h"
#include "esp_perf_move_visibility.h"
#endif
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_gib_fx.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_hud_direction.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_plane_renderer.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_subtype10_frame_collection.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"

#define HUD_ROWS ESP_NATIVE_RASTER_CLASSIC_HUD_ROWS
#define HUD_BAND_PIXELS (DOOMRPG_LOGICAL_WIDTH * HUD_ROWS)
#define BOTTOM_HUD_Y (DOOMRPG_LOGICAL_HEIGHT - HUD_ROWS)
#define WORLD_Y HUD_ROWS
#define WORLD_ROWS (DOOMRPG_LOGICAL_HEIGHT - (HUD_ROWS * 2U))
#define WORLD_PIXELS (DOOMRPG_LOGICAL_WIDTH * WORLD_ROWS)

typedef struct GameplayFrameScratch_s {
    EspNativeGameplayFrameStats stats;
    EspNativeSpriteStats sprites;
    EspNativeGameplayWeaponStats weapon;
    EspNativeGameplayHudDirectionStats hud;
    EspNativeFirstFrameState world;
    uint8_t busy;
    uint8_t reserved[3];
} GameplayFrameScratch;

/* Single gameplay service, non-reentrant by contract. The scratch is permanent
 * bounded BSS so repeated MOVE/TURN rendering does not deepen loopTask stack.
 * Pixel payload lives only in the shared framebuffer; the gameplay world route
 * no longer allocates or copies a temporary HUD save.
 *
 * Storage/cache activation is deliberately NOT owned here. A frame compositor
 * must be deterministic whether the PAK is in normal or resident lease mode;
 * the generic gameplay session owns the proven cold/warm/large-cache lifecycle.
 */
static GameplayFrameScratch frameScratch;

#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE
/* At most 48 settled publishes over the whole process. No new framebuffer,
 * asset read, map-state mutation or heap owner. Startup prime is explicitly
 * distinguishable by the READY line in Serial and the seq ordinal. */
static uint8_t ra2bFrameWitnessCount;
#define RA2B_MAX_FRAME_WITNESSES 48U
#endif
/* PR236 B probe uses the real ESP32 flash driver. Host-only fixtures link
 * the frame compositor without any physical partition and must not depend
 * on its metrics; this guard also avoids adding fixture mock state. */
#if defined(ARDUINO_ARCH_ESP32) && DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
static uint8_t spriteFlashProfileFrames = 0U;
#endif

static uint32_t fnv1aUpdate(uint32_t hash, const void* data, uint32_t bytes) {
    const uint8_t* p = (const uint8_t*)data;
    if (p == NULL && bytes != 0U) return 0U;
    /* Byte-exact FNV-1a; no alignment assumption or speculative tail load.
     * Unroll the hot framebuffer walk, retaining every multiply and byte. */
    while (bytes >= 8U) {
        hash = (hash ^ p[0]) * 16777619U;
        hash = (hash ^ p[1]) * 16777619U;
        hash = (hash ^ p[2]) * 16777619U;
        hash = (hash ^ p[3]) * 16777619U;
        hash = (hash ^ p[4]) * 16777619U;
        hash = (hash ^ p[5]) * 16777619U;
        hash = (hash ^ p[6]) * 16777619U;
        hash = (hash ^ p[7]) * 16777619U;
        p += 8U;
        bytes -= 8U;
    }
    while (bytes != 0U) {
        hash = (hash ^ *p++) * 16777619U;
        --bytes;
    }
    return hash;
}

static uint32_t fnv1a(const void* data, uint32_t bytes) {
    return fnv1aUpdate(2166136261U, data, bytes);
}

static uint32_t elapsedMicros(int64_t start) {
    int64_t elapsed = esp_timer_get_time() - start;
    if (elapsed <= 0) return 0U;
    if ((uint64_t)elapsed > UINT32_MAX) return UINT32_MAX;
    return (uint32_t)elapsed;
}

static uint32_t frameFNV(void) {
    const void* framebuffer = Esp32PlatformVideo_framebuffer();
    const size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    const size_t expected = (size_t)DOOMRPG_LOGICAL_WIDTH *
                            (size_t)DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
    if (framebuffer == NULL || bytes != expected) return 0U;
    return fnv1a(framebuffer, (uint32_t)bytes);
}

static uint32_t viewportFNV(void) {
    const uint16_t* framebuffer =
        (const uint16_t*)Esp32PlatformVideo_framebuffer();
    if (framebuffer == NULL ||
        Esp32PlatformVideo_framebufferSizeBytes() !=
            (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                sizeof(uint16_t)) {
        return 0U;
    }
    return fnv1a(framebuffer + WORLD_Y * DOOMRPG_LOGICAL_WIDTH,
                 WORLD_PIXELS * (uint32_t)sizeof(uint16_t));
}

static uint32_t hudBandsFNV(void) {
    const uint16_t* framebuffer =
        (const uint16_t*)Esp32PlatformVideo_framebuffer();
    uint32_t hash = 2166136261U;
    if (framebuffer == NULL ||
        Esp32PlatformVideo_framebufferSizeBytes() !=
            (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                sizeof(uint16_t)) {
        return 0U;
    }
    hash = fnv1aUpdate(hash, framebuffer,
                       HUD_BAND_PIXELS * (uint32_t)sizeof(uint16_t));
    return fnv1aUpdate(
        hash,
        framebuffer + BOTTOM_HUD_Y * DOOMRPG_LOGICAL_WIDTH,
        HUD_BAND_PIXELS * (uint32_t)sizeof(uint16_t));
}

/* The historical fixed Junction pose deliberately required one mode7 object
 * and a glow. A normal resident-map view may contain neither. Production accepts
 * a non-strict result only when every map sprite is classified and every admitted
 * base/glow is fully accounted for. Unsupported/deferred work remains fail-closed.
 */
static int spriteViewAccountingComplete(const EspNativeSpriteStats* sprites) {
    uint32_t classified;
    uint32_t basesFinished;
    uint32_t glowsFinished;

    if (sprites == NULL || sprites->objects == 0U ||
        sprites->unsupported != 0U || sprites->glowDeferred != 0U) {
        return 0;
    }

    classified = sprites->hidden + sprites->bspRejected +
                 sprites->bspCandidates;
    basesFinished = sprites->draws + sprites->nearCulled +
                    sprites->clipCulled;
    glowsFinished = sprites->glowDraws + sprites->glowNearCulled +
                    sprites->glowClipCulled;

    return classified == sprites->objects &&
           sprites->mode0Objects + sprites->mode7Objects ==
               sprites->bspCandidates &&
           basesFinished == sprites->bspCandidates &&
           glowsFinished == sprites->glowCompanions;
}

static int renderComposedImpl(
    struct Render_s* renderBase,
    const EspPlayerViewState* view,
    uint8_t angle,
    int preview,
    int publish,
    EspNativeSubtype10FrameCollection* collection,
    EspNativeGameplayFrameStats* outStats) {
    Render_t* render = (Render_t*)renderBase;
    const EspNativePlaneRenderStats* planes;
    const EspNativeGameplayHudState* hudState;
    const EspNativeGameplayHudState* weaponHud;
    EspNativeGameplayHudState liveHud;
    const EspNativeGameplayPlayerState* livePlayer;
    EspNativeGameplayFrameStats* stats = &frameScratch.stats;
    EspNativeSpriteStats* sprites = &frameScratch.sprites;
    EspNativeGameplayWeaponStats* weapon = &frameScratch.weapon;
    EspNativeGameplayHudDirectionStats* hud = &frameScratch.hud;
    EspNativeFirstFrameState* world = &frameScratch.world;
    EspAssetPackResidentStats spriteStorageBefore;
    EspAssetPackResidentStats spriteStorageAfter;
#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE
    EspAssetPackResidentStats ra2bBefore;
    uint32_t ra2bSdBefore = 0U;
    uint32_t ra2bFlashBefore = 0U;
#endif
    uint32_t renderBeforeSpritesFNV;
    uint32_t renderAfterSpritesFNV;
    uint32_t hudAfterWorldFNV;
#if defined(ARDUINO_ARCH_ESP32) && DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    uint32_t flashReadBefore = 0U;
    uint32_t flashReadDuringSprites = 0U;
#endif
    int64_t totalStart;
    int64_t phaseStart;
    int strictSpriteWitness;
    uint8_t painShakeStep = 0U;
    uint8_t painShakePainted = 0U;
    uint32_t painVisualSampleMs = 0U;
    int8_t blastDx = 0, blastDy = 0;
    int blastShake;
    int ok = 0;

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspPerfMoveVisibility_frameStarted(preview);
#endif
    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (frameScratch.busy) return 0;
    if (render == NULL || outStats == NULL || view == NULL ||
        view->active != 1U || view->destAngle != view->viewAngle ||
        (angle & 63U) != 0U ||
        (!preview && view->viewAngle != (int32_t)angle) ||
        render->framebuffer != Esp32PlatformVideo_framebuffer() ||
        DOOMRPG_VIEWPORT_X != 0 || DOOMRPG_VIEWPORT_Y != 20 ||
        render->screenWidth != 160 || render->screenHeight != 80 ||
        EspAssetPack_isOpen() || EspNativeGameplayPresentGate_isArmed()) {
        return 0;
    }

    frameScratch.busy = 1U;
    memset(stats, 0, sizeof(*stats));
    memset(sprites, 0, sizeof(*sprites));
    memset(weapon, 0, sizeof(*weapon));
    memset(hud, 0, sizeof(*hud));
    memset(world, 0, sizeof(*world));
    memset(&spriteStorageBefore, 0, sizeof(spriteStorageBefore));
    memset(&spriteStorageAfter, 0, sizeof(spriteStorageAfter));
#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE
    memset(&ra2bBefore, 0, sizeof(ra2bBefore));
    EspAssetPack_residentGetStats(&ra2bBefore);
    ra2bSdBefore = EspAssetPack_ra2bSdRangeMicros();
    ra2bFlashBefore = EspAssetPack_mapFlashRuntimeReadMicros();
#endif
    totalStart = esp_timer_get_time();
    blastShake = EspNativeSpriteRenderer_blastShakeOffsets(
        (uint32_t)(totalStart / 1000LL), &blastDx, &blastDy);

    stats->frameBeforeFNV = frameFNV();
    stats->viewportBeforeFNV = viewportFNV();
    stats->hudBandsBeforeFNV = hudBandsFNV();
    if (stats->frameBeforeFNV == 0U || stats->viewportBeforeFNV == 0U ||
        stats->hudBandsBeforeFNV == 0U) {
        printf("[TURNFRAME] DIAG fail=PRE_WORLD_FNV frame=%08x viewport=%08x hud=%08x\n",
               (unsigned int)stats->frameBeforeFNV,
               (unsigned int)stats->viewportBeforeFNV,
               (unsigned int)stats->hudBandsBeforeFNV);
        goto done;
    }

    phaseStart = esp_timer_get_time();
    EspNativePlaneRenderer_reset();
    if (EspNativeFirstFrame_renderGameplayViewport(render, view, world) !=
        ESP_NATIVE_FIRST_FRAME_OK) {
        printf("[TURNFRAME] DIAG fail=WORLD_RENDER player=%d,%d angle=%d\n",
               (int)view->viewX,
               (int)view->viewY,
               (int)view->viewAngle);
        goto done;
    }
    stats->worldMicros = elapsedMicros(phaseStart);
    stats->worldRouteNoPresent = 1U;

    stats->worldFrameFNV = world->frameAfterFNV;
    stats->viewportAfterWorldFNV = viewportFNV();
    stats->wallDraws = world->wallDraws;
    stats->wallPixels = world->pixelsDrawn;
    hudAfterWorldFNV = hudBandsFNV();
    planes = EspNativePlaneRenderer_view();

    if (planes == NULL || world->presented != 0U || world->rendered != 1U) {
        printf("[TURNFRAME] DIAG fail=WORLD_POST planes=%s rendered=%u presented=%u\n",
               planes != NULL ? "yes" : "no",
               (unsigned int)world->rendered,
               (unsigned int)world->presented);
        goto done;
    }
    stats->planePixels = planes->pixelsRendered;
    if (hudAfterWorldFNV != stats->hudBandsBeforeFNV) {
        printf("[TURNFRAME] DIAG fail=HUD_AFTER_WORLD before=%08x after=%08x\n",
               (unsigned int)stats->hudBandsBeforeFNV,
               (unsigned int)hudAfterWorldFNV);
        goto done;
    }

    EspAssetPack_residentGetStats(&spriteStorageBefore);
#if defined(ARDUINO_ARCH_ESP32) && DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    flashReadBefore = EspAssetPack_mapFlashRuntimeReadMicros();
#endif
    phaseStart = esp_timer_get_time();
    renderBeforeSpritesFNV = fnv1a(render, (uint32_t)sizeof(*render));
    strictSpriteWitness = collection != NULL
        ? EspNativeSpriteRenderer_renderCollected(render, collection, sprites)
        : (preview
            ? EspNativeSpriteRenderer_renderVisual(render, view, sprites)
            : EspNativeSpriteRenderer_render(render, sprites));
    renderAfterSpritesFNV = fnv1a(render, (uint32_t)sizeof(*render));
    stats->spriteMicros = elapsedMicros(phaseStart);
#if defined(ARDUINO_ARCH_ESP32) && DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    flashReadDuringSprites =
        EspAssetPack_mapFlashRuntimeReadMicros() - flashReadBefore;
#endif
    EspAssetPack_residentGetStats(&spriteStorageAfter);
#if defined(ARDUINO_ARCH_ESP32) && DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    if (spriteFlashProfileFrames < 16U && EspAssetPack_isMapFlashActive()) {
        ++spriteFlashProfileFrames;
        printf("[SPRITEFLASH] sample=%u preview=%u spriteUs=%u flashReadUs=%u otherUs=%u reads=%u bytes=%u backing=raw-partition\n",
               (unsigned int)spriteFlashProfileFrames,
               (unsigned int)preview,
               (unsigned int)stats->spriteMicros,
               (unsigned int)flashReadDuringSprites,
               (unsigned int)(stats->spriteMicros >= flashReadDuringSprites
                                  ? stats->spriteMicros - flashReadDuringSprites
                                  : 0U),
               (unsigned int)(spriteStorageAfter.physicalReads -
                              spriteStorageBefore.physicalReads),
               (unsigned int)(spriteStorageAfter.physicalBytes -
                              spriteStorageBefore.physicalBytes));
    }
#endif
    DRPG_LOGT("[SPRITEPROFILE] us=%u logicalReads=%u frameLoads=%u glowLoads=%u unique=%u frameBytes=%u glowBytes=%u physicalReads=%u physicalBytes=%u range=%uH/%uM/%uS/%uB entry=%uH/%uM resident=%u cache=%u/%u entries=%u/%u large=%u\n",
           (unsigned int)stats->spriteMicros,
           (unsigned int)sprites->packReads,
           (unsigned int)sprites->frameLoads,
           (unsigned int)sprites->glowFrameLoads,
           (unsigned int)sprites->uniqueLogical,
           (unsigned int)sprites->frameBytes,
           (unsigned int)sprites->glowFrameBytes,
           (unsigned int)(spriteStorageAfter.physicalReads -
                          spriteStorageBefore.physicalReads),
           (unsigned int)(spriteStorageAfter.physicalBytes -
                          spriteStorageBefore.physicalBytes),
           (unsigned int)(spriteStorageAfter.rangeCacheHits -
                          spriteStorageBefore.rangeCacheHits),
           (unsigned int)(spriteStorageAfter.rangeCacheMisses -
                          spriteStorageBefore.rangeCacheMisses),
           (unsigned int)(spriteStorageAfter.rangeCacheStores -
                          spriteStorageBefore.rangeCacheStores),
           (unsigned int)(spriteStorageAfter.rangeCacheBypasses -
                          spriteStorageBefore.rangeCacheBypasses),
           (unsigned int)(spriteStorageAfter.entryCacheHits -
                          spriteStorageBefore.entryCacheHits),
           (unsigned int)(spriteStorageAfter.entryCacheMisses -
                          spriteStorageBefore.entryCacheMisses),
           (unsigned int)spriteStorageAfter.ready,
           (unsigned int)spriteStorageAfter.rangeCacheBytesUsed,
           (unsigned int)spriteStorageAfter.rangeCacheCapacityBytes,
           (unsigned int)spriteStorageAfter.rangeCacheEntries,
           (unsigned int)spriteStorageAfter.rangeCacheEntryCapacity,
           (unsigned int)spriteStorageAfter.largeRangeEntries);
    if (!strictSpriteWitness) {
        if (collection != NULL || !spriteViewAccountingComplete(sprites) ||
            renderAfterSpritesFNV != renderBeforeSpritesFNV ||
            EspAssetPack_isOpen()) {
            printf("[TURNFRAME] DIAG fail=SPRITES strict=no complete=%s renderStable=%s pack=%u objects=%u hidden=%u rejected=%u candidates=%u unsupported=%u modes=%u/%u base=%u+%u+%u glows=%u:%u+%u+%u deferred=%u depth=%u/%u/%u/%u/%u/%u order=%08x reads=%u\n",
                   spriteViewAccountingComplete(sprites) ? "yes" : "no",
                   renderAfterSpritesFNV == renderBeforeSpritesFNV ? "yes" : "no",
                   (unsigned int)EspAssetPack_isOpen(),
                   (unsigned int)sprites->objects,
                   (unsigned int)sprites->hidden,
                   (unsigned int)sprites->bspRejected,
                   (unsigned int)sprites->bspCandidates,
                   (unsigned int)sprites->unsupported,
                   (unsigned int)sprites->mode0Objects,
                   (unsigned int)sprites->mode7Objects,
                   (unsigned int)sprites->draws,
                   (unsigned int)sprites->nearCulled,
                   (unsigned int)sprites->clipCulled,
                   (unsigned int)sprites->glowCompanions,
                   (unsigned int)sprites->glowDraws,
                   (unsigned int)sprites->glowNearCulled,
                   (unsigned int)sprites->glowClipCulled,
                   (unsigned int)sprites->glowDeferred,
                   (unsigned int)sprites->depthNodes,
                   (unsigned int)sprites->depthLeaves,
                   (unsigned int)sprites->depthNodeCulled,
                   (unsigned int)sprites->depthLines,
                   (unsigned int)sprites->depthBackfaceCulled,
                   (unsigned int)sprites->depthClipCulled,
                   (unsigned int)sprites->orderFNV1a,
                   (unsigned int)sprites->packReads);
            goto done;
        }
    }
    else if (renderAfterSpritesFNV != renderBeforeSpritesFNV) {
        printf("[TURNFRAME] DIAG fail=SPRITE_RENDER_SCRATCH strict=yes\n");
        goto done;
    }

    stats->spriteDraws = sprites->draws;
    stats->spritePixels = sprites->pixelsDrawn;
    stats->glowDraws = sprites->glowDraws;
    stats->glowPixels = sprites->glowPixels;
    stats->spritePackReads = sprites->packReads;

    /* First-person weapon is a separate screen-space layer in the original
     * compositor.  Use the already-owned compact HUD model for its immutable
     * weapon selection/presence bits; never consult or mutate legacy Player_t. */
    hudState = EspNativeGameplayHud_view();
    if (hudState == NULL || hudState->active != 1U || hudState->painted != 1U) {
        printf("[TURNFRAME] DIAG fail=WEAPON_MODEL hud=%s active=%u painted=%u\n",
               hudState != NULL ? "yes" : "no",
               hudState != NULL ? (unsigned int)hudState->active : 0U,
               hudState != NULL ? (unsigned int)hudState->painted : 0U);
        goto done;
    }

    /* A saved game's initial HUD may predate in-session weapon selection.
     * Render the actual native PlayerState weapon, not the initial HUD copy.
     * Pre-session cache prime can still use its original immutable HUD model. */
    livePlayer = EspNativeGameplayPlayerState_view();
    weaponHud = hudState;
    if (livePlayer != NULL && livePlayer->active == 1U) {
        if (!EspNativeGameplayHud_snapshotLive(
                hudState, livePlayer, angle, &liveHud)) {
            printf("[TURNFRAME] DIAG fail=WEAPON_LIVE_STATE weapon=%u\n",
                   (unsigned int)livePlayer->weapon);
            goto done;
        }
        weaponHud = &liveHud;
    }
    if (!EspNativeGameplayWeapon_render(render,
                                        weaponHud->model.weapon,
                                        weaponHud->model.weaponsPresent,
                                        weapon) ||
        EspAssetPack_isOpen() ||
        fnv1a(render, (uint32_t)sizeof(*render)) != renderAfterSpritesFNV ||
        (weaponHud->model.weaponsPresent != 0U && weapon->drawn != 1U) ||
        (weaponHud->model.weaponsPresent == 0U && weapon->skipped != 1U)) {
        printf("[TURNFRAME] DIAG fail=WEAPON weapon=%u present=%u drawn=%u skipped=%u pack=%u renderStable=%s\n",
               (unsigned int)weaponHud->model.weapon,
               (unsigned int)weaponHud->model.weaponsPresent,
               (unsigned int)weapon->drawn,
               (unsigned int)weapon->skipped,
               (unsigned int)EspAssetPack_isOpen(),
               fnv1a(render, (uint32_t)sizeof(*render)) == renderAfterSpritesFNV
                   ? "yes" : "no");
        goto done;
    }

    /* Historical field name retained for the 104-byte stats ABI. It now means
     * the completed world-sprite + first-person-weapon viewport. */
    /* DoomCanvas_drawRGB shifts the projected world and Combat_drawWeapon,
     * but Hud_drawEffects stays anchored to the screen. Shift the finished
     * 160x80 viewport BEFORE HudDirection paints HUD/arrow; all immutable
     * render geometry and combat RNG remain unchanged. */
    {
        int8_t dx, dy;
        painVisualSampleMs = DoomRPG_GetUpTimeMS();
        if (blastShake) {
            if (!EspNativePlayerPainVisual_shiftViewport(
                    (uint16_t*)Esp32PlatformVideo_framebuffer(),
                    DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
                    blastDx, blastDy)) goto done;
            printf("[BLASTSHAKE] PAINT durationMs=200 dx=%d dy=%d owner=type1-transient hud=stable rng=visual-only\n",
                   (int)blastDx, (int)blastDy);
        } else if (EspNativePlayerPainVisual_shakeOffsets(
                painVisualSampleMs, &dx, &dy, &painShakeStep)) {
            if (!EspNativePlayerPainVisual_shiftViewport(
                    (uint16_t*)Esp32PlatformVideo_framebuffer(),
                    DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT, dx, dy)) {
                printf("[PLAYERPAINSHAKE] FAILED framebuffer contract\n");
                goto done;
            }
            painShakePainted = 1U;
        }
    }
    stats->viewportAfterSpritesFNV = viewportFNV();

    stats->temporaryHudBytes = 0U;
    stats->hudBandsRestoredFNV = hudBandsFNV();
    if (stats->hudBandsRestoredFNV != stats->hudBandsBeforeFNV) {
        printf("[TURNFRAME] DIAG fail=HUD_AFTER_WEAPON before=%08x after=%08x\n",
               (unsigned int)stats->hudBandsBeforeFNV,
               (unsigned int)stats->hudBandsRestoredFNV);
        goto done;
    }

    phaseStart = esp_timer_get_time();
    if (!EspNativeGameplayHudDirection_render(angle, hud)) {
        printf("[TURNFRAME] DIAG fail=HUD_DIRECTION angle=%u\n",
               (unsigned int)angle);
        goto done;
    }
    /* Hud_drawEffects source: a continuous 2px RGB #BB0000 contour
     * until painTime+500ms, independent of the old three-pulse transient.
     * Paint after the screen-anchored n.bmp arrow and only inside 3D view. */
    if (EspNativePlayerPainVisual_isActive(painVisualSampleMs) &&
        !EspNativePlayerPainVisual_paintBorder(
            (uint16_t*)Esp32PlatformVideo_framebuffer(),
            DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
            painVisualSampleMs)) {
        printf("[PLAYERPAINFX] FAILED source-border contract\n");
        goto done;
    }
    stats->hudMicros = elapsedMicros(phaseStart);
    stats->hudPackReads = hud->packReads;
    stats->hudPixels = hud->pixelsWritten;
    stats->hudBandsAfterFNV = hudBandsFNV();
    stats->angle = angle;
    stats->frameAfterFNV = frameFNV();
    if (stats->frameAfterFNV == 0U || stats->viewportAfterSpritesFNV == 0U ||
        stats->hudBandsAfterFNV == 0U) {
        printf("[TURNFRAME] DIAG fail=POST_HUD_FNV frame=%08x viewport=%08x hud=%08x\n",
               (unsigned int)stats->frameAfterFNV,
               (unsigned int)stats->viewportAfterSpritesFNV,
               (unsigned int)stats->hudBandsAfterFNV);
        goto done;
    }

    if (publish) {
        phaseStart = esp_timer_get_time();
        /*
         * Monster movement/attack and door-settle owners can request a
         * canonical 3D frame while AUTOMAP still owns the visible surface.
         * Keep their real world/sprite accounting, but NEVER present those
         * pixels over the map. The resident automap owner re-composes and
         * publishes its current view instead. This is also true after a
         * blocked movement's monster turn: gameplay cadence is unchanged.
         *
         * A failed automap repaint fails this render transaction closed;
         * callers retain their existing rollback/recovery contract.
         * No second framebuffer and no new mutable screen owner.
         */
        if (EspNativeResidentGameplay_isAutomapActive()) {
            const int dynamicScoped =
                EspNativeDynamicLineRender_pauseForAutomap();
            const int mapPresented = EspNativeResidentGameplay_redrawAutomap(
                renderBase, "WORLD-COMPOSITOR");
            EspNativeDynamicLineRender_resumeFromAutomap(dynamicScoped);
            if (!mapPresented) {
                printf("[TURNFRAME] DIAG fail=AUTOMAP-OWNED-PRESENT\n");
                goto done;
            }
            stats->frameAfterFNV = frameFNV();
            stats->hudBandsAfterFNV = hudBandsFNV();
            if (stats->frameAfterFNV == 0U ||
                stats->hudBandsAfterFNV == 0U) {
                printf("[TURNFRAME] DIAG fail=AUTOMAP-OWNED-FNV\n");
                goto done;
            }
            DRPG_LOGT("[TURNFRAME] AUTOMAP-OWNED visible=automap worldRaster=not-presented frame=%08x gameplayMutation=no\n",
                      (unsigned int)stats->frameAfterFNV);
        }
        else {
            int candidatePresent = 0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            if (!preview && !blastShake && !painShakePainted &&
                view->viewX == view->destX && view->viewY == view->destY &&
                view->viewAngle == view->destAngle)
                candidatePresent = EspNativeGameplayGibFx_presentFreshWorldCandidate(
                    DoomRPG_GetUpTimeMS());
#endif
            if (candidatePresent < 0) goto done;
            if (candidatePresent == 0) {
                if (!preview) EspNativeGameplayActionEngine_markFreshFrame();
                /* Both settled frames and movement previews replace icon pixels. */
                EspPickupMini_markFreshFrame();
                if (!Esp32PlatformVideo_present()) {
                    printf("[TURNFRAME] DIAG fail=PRESENT\n");
                    goto done;
                }
            }
            if (painShakePainted != 0U) {
                (void)EspNativePlayerPainVisual_shakeComposed(painShakeStep);
            }
        }
        stats->presentMicros = elapsedMicros(phaseStart);
        stats->finalPresented = 1U;
    }
    stats->active = 1U;
    ok = 1;

done:
    if (EspAssetPack_isOpen()) EspAssetPack_close();
    stats->totalMicros = elapsedMicros(totalStart);
    if (!ok) stats->active = 0U;
    *outStats = *stats;
    EspPerfGameP1_frame(stats->totalMicros, stats->presentMicros,
                         (uint8_t)preview, (uint8_t)publish,
                         stats->finalPresented);
    frameScratch.busy = 0U;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    /* AUDIO-R2d cooperative main-task inter-frame refill. Renderer and PAK
     * have completed/released ownership above. Never read SD during raster
     * or the TFT present, and never in the timer ISR. Metrics were frozen
     * above before servicing audio; gameplay state and frame FNV untouched. */
    if (ok && publish) EspEntranceMusic_pumpGameplay();
#endif
#if defined(DOOMRPG_RA2B_CAPTURE) && DOOMRPG_RA2B_CAPTURE
    /* Full logical 160x120 RGB565 FNV already computed by the normal frame
     * compositor. Log only successful, settled, non-automap published poses.
     * Deliberately log AFTER totalMicros measurement and physical present:
     * serial baud rate is not included in measured raster/PAK time. */
    if (ok && publish && !preview &&
        ra2bFrameWitnessCount < RA2B_MAX_FRAME_WITNESSES &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        view->viewX == view->destX && view->viewY == view->destY &&
        view->viewAngle == view->destAngle &&
        (view->viewAngle & 63) == 0) {
        EspAssetPackResidentStats ra2bAfter;
        const uint32_t sdAfter = EspAssetPack_ra2bSdRangeMicros();
        const uint32_t flashAfter = EspAssetPack_mapFlashRuntimeReadMicros();
        EspAssetPack_residentGetStats(&ra2bAfter);
        ++ra2bFrameWitnessCount;
        printf("[RA2B] FRAME v=1 seq=%u map=%u x=%d y=%d angle=%u "
               "full=%08x viewport=%08x world=%08x hud=%08x "
               "walls=%u wallPixels=%u planes=%u sprites=%u "
               "glows=%u worldUs=%u spriteUs=%u hudUs=%u "
               "presentUs=%u totalUs=%u reads=%u bytes=%u "
               "rangeHit=%u rangeMiss=%u backing=%s sdRangeUs=%u flashReadUs=%u\n",
               (unsigned int)ra2bFrameWitnessCount,
               (unsigned int)view->targetMapId,
               (int)view->viewX, (int)view->viewY,
               (unsigned int)angle,
               (unsigned int)stats->frameAfterFNV,
               (unsigned int)stats->viewportAfterSpritesFNV,
               (unsigned int)stats->worldFrameFNV,
               (unsigned int)stats->hudBandsAfterFNV,
               (unsigned int)stats->wallDraws,
               (unsigned int)stats->wallPixels,
               (unsigned int)stats->planePixels,
               (unsigned int)stats->spritePixels,
               (unsigned int)stats->glowPixels,
               (unsigned int)stats->worldMicros,
               (unsigned int)stats->spriteMicros,
               (unsigned int)stats->hudMicros,
               (unsigned int)stats->presentMicros,
               (unsigned int)stats->totalMicros,
               (unsigned int)(ra2bAfter.physicalReads - ra2bBefore.physicalReads),
               (unsigned int)(ra2bAfter.physicalBytes - ra2bBefore.physicalBytes),
               (unsigned int)(ra2bAfter.rangeCacheHits - ra2bBefore.rangeCacheHits),
               (unsigned int)(ra2bAfter.rangeCacheMisses - ra2bBefore.rangeCacheMisses),
               EspAssetPack_isMapFlashActive() ? "flash" : "sd",
               (unsigned int)(sdAfter - ra2bSdBefore),
               (unsigned int)(flashAfter - ra2bFlashBefore));
    }
    /* FIRE-VIS-P2 witness: log only after a physical LCD presentation,
         * never for an unpublished preview, AUTOMAP substitution or a
         * culled/fixed fire. Include published MOVE/TURN previews too. 48 samples cap Serial/latency perturbation.
         * Render sample and post-audio-pump observation differ from physical\n         * present time. Log after the transaction, not inside raster/audio. */
    if (ok && publish && !EspNativeResidentGameplay_isAutomapActive() &&
        sprites->fireRasterCount != 0U) {
            static uint8_t firePresentedLogCount;
            static uint16_t firePriorIndex = UINT16_MAX;
            static uint32_t firePriorSampleMs;
            static uint8_t firePriorPhase;
            if (firePresentedLogCount < 48U) {
                uint32_t steps = 0U;
                const uint32_t sample = sprites->fireSampleMs;
                const uint32_t stagger =
                    (uint32_t)(sprites->fireSampleIndex & 255U) * 8U;
                const uint32_t presentMs =
                    (uint32_t)(esp_timer_get_time() / 1000LL);
                if (firePriorIndex == sprites->fireSampleIndex) {
                    const uint32_t currTick = (sample + stagger) / 250U;
                    const uint32_t prevTick =
                        (firePriorSampleMs + stagger) / 250U;
                    if (sample >= firePriorSampleMs &&
                        currTick >= prevTick) steps = currTick - prevTick;
                }
                printf("[FIREVIS-P2] PRESENT n=%u sprite=%u logical=%u phase=%u actual=%u sampleMs=%u observedMs=%u phaseSteps=%u previousPhase=%u visible=%u preview=%u settled=%u spriteUs=%u presentUs=%u pakReads=%u\n",
                       (unsigned int)(firePresentedLogCount + 1U),
                       (unsigned int)sprites->fireSampleIndex,
                       (unsigned int)sprites->fireSampleLogical,
                       (unsigned int)sprites->fireSamplePhase,
                       (unsigned int)sprites->fireSampleActual,
                       (unsigned int)sample,
                       (unsigned int)presentMs,
                       (unsigned int)steps,
                       (unsigned int)(firePriorIndex ==
                                      sprites->fireSampleIndex
                                      ? firePriorPhase : 255U),
                       (unsigned int)sprites->fireRasterCount,
                       (unsigned int)preview,
                       (unsigned int)(view->viewX == view->destX &&
                                      view->viewY == view->destY &&
                                      view->viewAngle == view->destAngle),
                       (unsigned int)stats->spriteMicros,
                       (unsigned int)stats->presentMicros,
                       (unsigned int)stats->spritePackReads);
                firePriorIndex = sprites->fireSampleIndex;
                firePriorSampleMs = sample;
                firePriorPhase = sprites->fireSamplePhase;
                ++firePresentedLogCount;
            }
        }
#endif
    return ok;
}

static int renderComposed(
    struct Render_s* renderBase,
    const EspPlayerViewState* view,
    uint8_t angle,
    int preview,
    int publish,
    EspNativeGameplayFrameStats* outStats) {
    return renderComposedImpl(renderBase, view, angle, preview, publish,
                              NULL, outStats);
}

int EspNativeGameplayFrame_composeCollectedBase(
    struct Render_s* render, uint8_t angle,
    EspNativeSubtype10FrameCollection* collection,
    EspNativeGameplayFrameStats* outStats) {
    const EspPlayerViewState* view = EspPlayerView_view();
    int ok = 0;
    if (outStats) memset(outStats, 0, sizeof(*outStats));
    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&
        view && view->active == 1U &&
        view->viewX == view->destX && view->viewY == view->destY &&
        view->viewAngle == (int32_t)angle && view->destAngle == view->viewAngle &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        !EspNativePlayerPainVisual_isActive(DoomRPG_GetUpTimeMS()))
        ok = renderComposedImpl(render, view, angle, 0, 0, collection, outStats);
    if (!ok) EspNativeSubtype10FrameCollection_invalidate(collection);
    return ok;
}

int EspNativeGameplayFrame_renderTurnBase(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats) {
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(EspNativeGameplaySession_hdGameplayInventory())
        return EspNativeGameplayFrame_renderLiveHD(render,angle,1U,0U,outStats);
#endif
    return renderComposed(render, EspPlayerView_view(), angle, 0, 1, outStats);
}

/* Canonical standing pose, preview BSP: no automap or monster activation. */
int EspNativeGameplayFrame_renderAmbient(
    struct Render_s* render, EspNativeGameplayFrameStats* stats) {
    const EspPlayerViewState* v=EspPlayerView_view();
    if (stats) memset(stats,0,sizeof(*stats));
    if (!v || v->active!=1U || v->viewX!=v->destX ||
        v->viewY!=v->destY || v->viewAngle!=v->destAngle ||
        (v->viewAngle&63)!=0) return 0;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(EspNativeGameplaySession_hdGameplayInventory())
        return EspNativeGameplayFrame_renderLiveHD(render,(uint8_t)v->viewAngle,1U,1U,stats);
#endif
    return renderComposed(render,v,(uint8_t)v->viewAngle,1,1,stats);
}
int EspNativeGameplayFrame_composeTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (view == NULL || view->viewAngle != (int32_t)angle) return 0;
    /* Like camera previews, an unpublished effect background must not reveal
     * automap cells or activate monsters before its owner commits/presents. */
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(EspNativeGameplaySession_hdGameplayInventory())
        return EspNativeGameplayFrame_renderLiveHD(render,angle,0U,1U,outStats);
#endif
    return renderComposed(render, view, angle, 1, 0, outStats);
}

/* Render a copy of the canonical pose with only the angle interpolated.
 * The normal cardinal frame is still mandatory and authoritative. */
int EspNativeGameplayFrame_renderVisualPose(
    struct Render_s* render,
    const struct EspPlayerViewState_s* visualBase,
    uint8_t settledAngle,
    EspNativeGameplayFrameStats* outStats) {
    const EspPlayerViewState* canonical = EspPlayerView_view();
    const EspPlayerViewState* visual = (const EspPlayerViewState*)visualBase;
    EspPlayerViewState expected;
    uint8_t difference;

    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (canonical == NULL || visual == NULL ||
        canonical->active != 1U ||
        canonical->viewAngle != (int32_t)settledAngle ||
        canonical->destAngle != canonical->viewAngle ||
        (settledAngle & 63U) != 0U ||
        visual->viewAngle < 0 || visual->viewAngle > 255 ||
        visual->destAngle != visual->viewAngle) return 0;

    difference = (uint8_t)(visual->viewAngle - canonical->viewAngle);
    if (difference == 0U ||
        (difference > 64U && difference < 192U)) return 0;

    expected = *canonical;
    expected.viewAngle = visual->viewAngle;
    expected.destAngle = visual->destAngle;
    if (memcmp(&expected, visual, sizeof(expected)) != 0) return 0;

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(EspNativeGameplaySession_hdGameplayInventory())
        return EspNativeGameplayFrame_renderLiveHDVisualPose(render,visual,settledAngle,outStats);
#endif
    return renderComposed(render, visual, settledAngle, 1, 1, outStats);
}


/*
 * One (1/2) or two (1/3, 2/3) render-only positions along one
 * already committed cardinal step. Canonical pose must remain equal
 * to the exact prepared destination.
 */
int EspNativeGameplayFrame_renderVisualMove(
    struct Render_s* render,
    const struct EspPlayerViewState_s* beforeBase,
    const struct EspPlayerViewState_s* afterBase,
    uint8_t step,
    uint8_t denominator,
    EspNativeGameplayFrameStats* outStats) {
    const EspPlayerViewState* live = EspPlayerView_view();
    const EspPlayerViewState* before = (const EspPlayerViewState*)beforeBase;
    const EspPlayerViewState* after = (const EspPlayerViewState*)afterBase;
    EspPlayerViewState expectedBefore;
    EspPlayerViewState visual;
    int32_t dx;
    int32_t dy;

    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (before == NULL || after == NULL || live == NULL ||
        outStats == NULL ||
        !((denominator == 2U && step == 1U) ||
          (denominator == 3U && (step == 1U || step == 2U))) ||
        live->active != 1U || after->active != 1U ||
        memcmp(live, after, sizeof(*after)) != 0 ||
        after->viewX != after->destX ||
        after->viewY != after->destY ||
        after->viewAngle != after->destAngle ||
        before->viewX != before->destX ||
        before->viewY != before->destY ||
        before->viewAngle != before->destAngle ||
        (after->viewAngle & 63) != 0) {
        return 0;
    }

    dx = after->viewX - before->viewX;
    dy = after->viewY - before->viewY;
    if (!((dx == 64 || dx == -64) && dy == 0) &&
        !((dy == 64 || dy == -64) && dx == 0)) {
        return 0;
    }

    /* Only position is allowed to differ between preparation snapshots. */
    expectedBefore = *after;
    expectedBefore.viewX = before->viewX;
    expectedBefore.viewY = before->viewY;
    expectedBefore.destX = before->destX;
    expectedBefore.destY = before->destY;
    if (memcmp(&expectedBefore, before, sizeof(*before)) != 0) return 0;

    visual = *after;
    visual.viewX = before->viewX + dx * (int32_t)step / denominator;
    visual.viewY = before->viewY + dy * (int32_t)step / denominator;
    visual.destX = visual.viewX;
    visual.destY = visual.viewY;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if(EspNativeGameplaySession_hdGameplayInventory())
        return EspNativeGameplayFrame_renderLiveHDVisualMove(render,&visual,outStats);
#endif
    return renderComposed(
        render, &visual, (uint8_t)after->viewAngle, 1, 1, outStats);
}
