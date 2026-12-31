#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "Render.h"

#include "doomrpg_log.h"
#include "esp_map_line_state.h"
#include "esp_map_line_texture_state.h"
#include "esp_map_runtime.h"
#include "esp_native_door_animator.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_native_door_sfx.h"
#include "esp_audio_entrance_music.h"
#endif
#include "esp_native_gameplay_frame.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_subtype10_frame_collection.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_render_geometry_primitives.h"
#include "esp_native_dynamic_clip.h"

#define RENDER_LINE_FLAG_REGULAR_DOOR  0x00000004UL
#define RENDER_LINE_FLAG_X_NUDGE       0x00000200UL
#define RENDER_LINE_FLAG_REVERSE_TEX   0x00008000UL
#define RENDER_LINE_FLAG_SPRITE_SPAN   0x00000002UL
#define RENDER_LINE_FLAG_OCCLUDER_ONLY 0x20000000UL

typedef struct AnimatedClipContext_s {
    int32_t builtZ1;
    int32_t builtZ2;
    int32_t desiredZ1;
    int32_t desiredZ2;
    uint16_t lineIndex;
    uint8_t valid;
    uint8_t reserved;
} AnimatedClipContext;

/*
 * The historical first-frame renderer was validated while every native line
 * was closed and therefore still rejects lineState.openCount != 0. Production
 * gameplay owns dynamic door state and now a tiny regular-door animation
 * overlay, so adapt only the renderer's read view while one complete gameplay
 * frame is being composed.
 *
 * No source/runtime data is mutated. Fully-open lines are copied from the
 * immutable arena and marked as renderer-only non-wall spans. Mutable door
 * texture variants are overlaid from EspMapLineTextureState on that copy, so
 * an EV_UNLOCK can change the red/green indicator without touching the arena.
 * During a regular legacy door animation the compact copy also receives the
 * recovered x/y displacement, while Render_clipLine receives the matching
 * transient texture z coordinates. The same scoped view is seen by world
 * raster and BSP sprite depth because both run inside renderTurn().
 */
static uint8_t dynamicFrameActive;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
int EspNativeDynamicLineRender_isHDFrameScopeActive(void){return dynamicFrameActive!=0U;}
#endif

static uint8_t dynamicAnimationFault;
static uint32_t dynamicOpenLineReads;
static uint32_t dynamicAnimatedLineReads;
static uint32_t dynamicTextureVariantReads;
static EspMapLineStateView renderLineStateView;
static AnimatedClipContext animatedClip;

/*
 * A frame's world phase uses the adapted dynamic door reads. If a monster
 * commits movement while AUTOMAP owns the screen, the real frame compositor
 * paints the automap instead of presenting its world pixels. Its nested map
 * and BSP-visibility reads must see the ordinary immutable source lines,
 * never the transient 3D door-shift/texture adapter. No extra state buffer.
 */
int EspNativeDynamicLineRender_pauseForAutomap(void) {
    if (!dynamicFrameActive) return 0;
    dynamicFrameActive = 0U;
    animatedClip.valid = 0U;
    return 1;
}

void EspNativeDynamicLineRender_resumeFromAutomap(int wasScoped) {
    if (wasScoped) dynamicFrameActive = 1U;
}

int EspMapRuntime_getLineBase(uint32_t index, EspMapLine* outLine);
const EspMapLineStateView* EspMapLineState_viewBase(void);

static void compactLineZ(const EspMapLine* line,
                         int32_t* outZ1,
                         int32_t* outZ2) {
    int32_t dx;
    int32_t dy;
    int32_t extent;

    if (outZ1 != NULL) *outZ1 = 0;
    if (outZ2 != NULL) *outZ2 = 0;
    if (line == NULL || outZ1 == NULL || outZ2 == NULL) return;

    dx = (int32_t)line->x2 - (int32_t)line->x1;
    if (dx < 0) dx = -dx;
    dy = (int32_t)line->y2 - (int32_t)line->y1;
    if (dy < 0) dy = -dy;
    extent = dx > dy ? dx : dy;

    if ((line->flags & RENDER_LINE_FLAG_REVERSE_TEX) == 0U) {
        *outZ1 = 0;
        *outZ2 = extent;
    }
    else {
        *outZ1 = extent;
        *outZ2 = 0;
    }
}

static int adjustU16(uint16_t* value, int32_t delta) {
    int32_t next;
    if (value == NULL) return 0;
    next = (int32_t)*value + delta;
    if (next < 0 || next > UINT16_MAX) return 0;
    *value = (uint16_t)next;
    return 1;
}

static int applyAnimatedLine(uint32_t index,
                             EspMapLine* line,
                             int16_t displacement) {
    EspMapLine source;
    int32_t desiredZ1;
    int32_t desiredZ2;
    int32_t builtZ1;
    int32_t builtZ2;
    int32_t delta = (int32_t)displacement;

    if (line == NULL || delta < 0 ||
        delta > (int32_t)(ESP_NATIVE_DOOR_ANIMATION_MOVING_FRAMES *
                          ESP_NATIVE_DOOR_ANIMATION_STEP) ||
        (line->flags & RENDER_LINE_FLAG_REGULAR_DOOR) == 0U) {
        return 0;
    }

    source = *line;
    compactLineZ(&source, &desiredZ1, &desiredZ2);

    /*
     * Exact DoomCanvas_updatePlayerAnimDoors() regular-door branch:
     * flags&512 chooses y1, otherwise x1, and vert2.z retracts by the same
     * amount.  flags&8 belongs only to the separate non-regular/secret-door
     * family and must not rotate a regular line in x/y.
     */
    if ((source.flags & RENDER_LINE_FLAG_X_NUDGE) != 0U) {
        if (!adjustU16(&line->y1, delta)) return 0;
    }
    else {
        if (!adjustU16(&line->x1, delta)) return 0;
    }
    desiredZ2 -= delta;

    compactLineZ(line, &builtZ1, &builtZ2);
    animatedClip.builtZ1 = builtZ1;
    animatedClip.builtZ2 = builtZ2;
    animatedClip.desiredZ1 = desiredZ1;
    animatedClip.desiredZ2 = desiredZ2;
    animatedClip.lineIndex = (uint16_t)index;
    animatedClip.valid = 1U;
    return 1;
}

static int resolveDynamicTexture(uint32_t index,
                                 uint16_t sourceTexture,
                                 uint16_t* outTexture) {
    const EspMapLineTextureStateView* state = EspMapLineTextureState_view();
    uint8_t texture10;

    if (outTexture == NULL || state == NULL || state->texture10Bits == NULL ||
        index >= state->lineCount) {
        return 0;
    }

    if (sourceTexture != ESP_MAP_LINE_TEXTURE_LOCKED &&
        sourceTexture != ESP_MAP_LINE_TEXTURE_UNLOCKED) {
        *outTexture = sourceTexture;
        return 1;
    }

    texture10 = (uint8_t)((state->texture10Bits[index >> 3] >>
                           (index & 7U)) & 1U);
    *outTexture = texture10 != 0U ? ESP_MAP_LINE_TEXTURE_UNLOCKED
                                  : ESP_MAP_LINE_TEXTURE_LOCKED;
    return 1;
}

int EspMapRuntime_getLine(uint32_t index, EspMapLine* outLine) {
    uint8_t open;
    uint16_t effectiveTexture;
    int16_t displacement;

    animatedClip.valid = 0U;
    if (!EspMapRuntime_getLineBase(index, outLine)) return 0;
    if (!dynamicFrameActive) return 1;
    if (!EspMapLineState_getOpen(index, &open)) return 0;

    if (EspMapLineTextureState_isReady()) {
        /* The immutable source line is already in outLine. Do not call
         * EspMapLineTextureState_getEffectiveTexture() here: that getter reads
         * EspMapRuntime_getLine(), which is this very wrapped boundary during a
         * dynamic frame and would recurse until the loopTask stack canary. */
        if (!resolveDynamicTexture(index, outLine->texture, &effectiveTexture)) {
            dynamicAnimationFault = 1U;
            return 0;
        }
        if (outLine->texture != effectiveTexture) {
            outLine->texture = effectiveTexture;
            ++dynamicTextureVariantReads;
        }
    }

    if (EspNativeDoorAnimator_getLineDisplacement(index, &displacement)) {
        if (!applyAnimatedLine(index, outLine, displacement)) {
            dynamicAnimationFault = 1U;
            return 0;
        }
        ++dynamicAnimatedLineReads;
        return 1;
    }

    if (open == 0U) return 1;
    outLine->flags &= ~RENDER_LINE_FLAG_OCCLUDER_ONLY;
    outLine->flags |= RENDER_LINE_FLAG_SPRITE_SPAN;
    ++dynamicOpenLineReads;
    return 1;
}

int EspNativeDynamicLineRender_clipLine(struct Line_s* lineBase) {
    Line_t* line = (Line_t*)lineBase;
    if (dynamicFrameActive && animatedClip.valid != 0U && line != NULL) {
        if (line->vert1.z == animatedClip.builtZ1 &&
            line->vert2.z == animatedClip.builtZ2) {
            line->vert1.z = animatedClip.desiredZ1;
            line->vert2.z = animatedClip.desiredZ2;
        }
        else if (line->vert1.z == animatedClip.builtZ2 &&
                 line->vert2.z == animatedClip.builtZ1) {
            line->vert1.z = animatedClip.desiredZ2;
            line->vert2.z = animatedClip.desiredZ1;
        }
        else if (line->vert1.z == 0 && line->vert2.z == 0) {
            /* EspNativeBspVisibility intentionally omits texture-z because its
             * sprite-depth pass consumes only transformed x/y. The compact x/y
             * door displacement above still applies there; no z fix is needed. */
        }
        else {
            dynamicAnimationFault = 1U;
            printf("[DOORANIM] GEOMETRY-FAULT line=%u builtZ=%d,%d observedZ=%d,%d\n",
                   (unsigned int)animatedClip.lineIndex,
                   (int)animatedClip.builtZ1,
                   (int)animatedClip.builtZ2,
                   (int)line->vert1.z,
                   (int)line->vert2.z);
        }
        animatedClip.valid = 0U;
    }
    return EspNativeRenderGeometry_clipLine(line);
}

const EspMapLineStateView* EspMapLineState_view(void) {
    const EspMapLineStateView* real = EspMapLineState_viewBase();

    if (!dynamicFrameActive || real == NULL) return real;
    renderLineStateView = *real;
    /* The renderer's old zero-open gate was a fixed-pose witness, not a
     * production semantic. Per-line dynamic adaptation above owns openness. */
    renderLineStateView.openCount = 0U;
    return &renderLineStateView;
}

static int renderDynamicFrame(struct Render_s* render,
                              uint8_t angle,
                              EspNativeGameplayFrameStats* outStats,
                              const EspNativeDoorAnimationFrame* animationFrame) {
    const EspMapLineStateView* realBefore = EspMapLineState_viewBase();
    uint32_t openCount = realBefore != NULL ? realBefore->openCount : 0U;
    int ok;

    dynamicOpenLineReads = 0U;
    dynamicAnimatedLineReads = 0U;
    dynamicTextureVariantReads = 0U;
    dynamicAnimationFault = 0U;
    memset(&animatedClip, 0, sizeof(animatedClip));
    dynamicFrameActive = 1U;
    ok = EspNativeGameplayFrame_renderTurnBase(render, angle, outStats);
    dynamicFrameActive = 0U;
    animatedClip.valid = 0U;

    if (dynamicAnimationFault != 0U) ok = 0;

    if (animationFrame != NULL) {
        DRPG_LOGT("[DOORANIM] FRAME %u/%u angle=%u lines=%u geometry=%s animatedReads=%u openReads=%u textureVariants=%u frame=%08x render=%s\n",
               (unsigned int)animationFrame->ordinal,
               (unsigned int)animationFrame->totalFrames,
               (unsigned int)angle,
               (unsigned int)animationFrame->activeLines,
               animationFrame->geometryActive != 0U ? "moving" : "stable",
               (unsigned int)dynamicAnimatedLineReads,
               (unsigned int)dynamicOpenLineReads,
               (unsigned int)dynamicTextureVariantReads,
               outStats != NULL ? (unsigned int)outStats->frameAfterFNV : 0U,
               ok ? "ok" : "failed");
    }

    if (openCount != 0U || dynamicOpenLineReads != 0U ||
        dynamicAnimatedLineReads != 0U || dynamicTextureVariantReads != 0U) {
        DRPG_LOGT("[DYNAMICLINES] FRAME angle=%u open=%u adaptedReads=%u animatedReads=%u textureVariants=%u render=%s immutableRuntime=yes\n",
               (unsigned int)angle,
               (unsigned int)openCount,
               (unsigned int)dynamicOpenLineReads,
               (unsigned int)dynamicAnimatedLineReads,
               (unsigned int)dynamicTextureVariantReads,
               ok ? "ok" : "failed");
    }
    return ok;
}

/*
 * Intermediate MOVE/ROTATE previews used to bypass the dynamic-line owner,
 * unlike the final cardinal frame. Any opened door therefore tripped the
 * first-frame renderer's historical closed-only preflight and produced
 * [TURNFRAME] DIAG fail=WORLD_RENDER / [VIEWANIM] FALLBACK. Scope exactly the
 * same immutable-line adapter around each render-only preview. In particular
 * do NOT consume door animation frames or move-event publications here.
 */
static int beginDynamicPreview(void) {
    if (dynamicFrameActive != 0U) return 0;
    dynamicOpenLineReads = 0U;
    dynamicAnimatedLineReads = 0U;
    dynamicTextureVariantReads = 0U;
    dynamicAnimationFault = 0U;
    memset(&animatedClip, 0, sizeof(animatedClip));
    dynamicFrameActive = 1U;
    return 1;
}

static int endDynamicPreview(int rendered, const char* kind) {
    const int ok = rendered && dynamicAnimationFault == 0U;
    dynamicFrameActive = 0U;
    animatedClip.valid = 0U;
    if (!ok && (dynamicOpenLineReads != 0U ||
                dynamicAnimatedLineReads != 0U ||
                dynamicTextureVariantReads != 0U ||
                dynamicAnimationFault != 0U)) {
        printf("[DYNAMICLINES] PREVIEW-DEFER kind=%s openReads=%u animatedReads=%u textureVariants=%u fault=%u mutation=no\n",
               kind,
               (unsigned int)dynamicOpenLineReads,
               (unsigned int)dynamicAnimatedLineReads,
               (unsigned int)dynamicTextureVariantReads,
               (unsigned int)dynamicAnimationFault);
    }
    return ok;
}

#if defined(DOOMRPG_RES60_P1_DIAGNOSTIC) && DOOMRPG_RES60_P1_DIAGNOSTIC
int EspNativeDynamicLineRender_runSettledReadScope(int (*compose)(void*),void* context) {
    const EspMapRuntimeView* map=EspMapRuntime_view();
    const EspMapLineStateView* state=EspMapLineState_viewBase();
    if (!compose || !map || !map->arena || !state ||
        state->lineCount!=map->lineCount || EspNativeDoorAnimator_hasPendingFrames() ||
        !beginDynamicPreview()) return 0;
    const uint8_t* arena=map->arena;
    const uint8_t* openBits=state->openBits;
    const uint32_t arenaFNV=map->arenaFNV1a,stateFNV=state->stateFNV1a;
    const uint32_t openCount=state->openCount,lockedCount=state->lockedCount;
    const int rendered=compose(context);
    const int ok=endDynamicPreview(rendered,"res60-settled");
    map=EspMapRuntime_view();
    state=EspMapLineState_viewBase();
    return ok && dynamicAnimatedLineReads==0U && !EspNativeDoorAnimator_hasPendingFrames() &&
        map && state && map->arena==arena && map->arenaFNV1a==arenaFNV &&
        state->openBits==openBits && state->stateFNV1a==stateFNV &&
        state->openCount==openCount && state->lockedCount==lockedCount &&
        state->lineCount==map->lineCount;
}
#endif

/* Ambient is the same read-only camera path as MOVE/ROTATE previews.
 * Without this scope, EV_UNLOCK textures fall back to immutable red and any
 * opened door trips the old first-frame closed-only witness. Never bypass the
 * line-state + texture-state overlays, even for presentation-only redraws. */
int EspNativeDynamicLineRender_renderAmbient(
    struct Render_s* render,
    EspNativeGameplayFrameStats* outStats) {
    int ok;
    if (!beginDynamicPreview()) return 0;
    ok = EspNativeGameplayFrame_renderAmbient(render, outStats);
    return endDynamicPreview(ok, "ambient");
}

int EspNativeDynamicLineRender_composeTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats) {
    int ok;
    if (!beginDynamicPreview()) return 0;
    ok = EspNativeGameplayFrame_composeTurn(render, angle, outStats);
    return endDynamicPreview(ok, "compose");
}

int EspNativeDynamicLineRender_composeCollected(
    struct Render_s* render, uint8_t angle,
    EspNativeSubtype10FrameCollection* collection,
    EspNativeGameplayFrameStats* outStats) {
    int ok = 0;
    if (outStats) memset(outStats, 0, sizeof(*outStats));
    if (EspNativeSubtype10FrameCollection_canCollect(collection) &&
        !EspNativeDoorAnimator_hasPendingFrames() && beginDynamicPreview()) {
        ok = EspNativeGameplayFrame_composeCollectedBase(
            render, angle, collection, outStats);
        ok = endDynamicPreview(ok, "collected");
    }
    if (!ok) {
        if (outStats) outStats->active = 0U;
        EspNativeSubtype10FrameCollection_invalidate(collection);
    }
    return ok;
}

int EspNativeDynamicLineRender_renderVisualPose(
    struct Render_s* render,
    const struct EspPlayerViewState_s* visual,
    uint8_t settledAngle,
    EspNativeGameplayFrameStats* outStats) {
    int ok;
    if (!beginDynamicPreview()) return 0;
    ok = EspNativeGameplayFrame_renderVisualPose(
        render, visual, settledAngle, outStats);
    return endDynamicPreview(ok, "rotate");
}

int EspNativeDynamicLineRender_renderVisualMove(
    struct Render_s* render,
    const struct EspPlayerViewState_s* before,
    const struct EspPlayerViewState_s* after,
    uint8_t step,
    uint8_t denominator,
    EspNativeGameplayFrameStats* outStats) {
    int ok;
    if (!beginDynamicPreview()) return 0;
    ok = EspNativeGameplayFrame_renderVisualMove(
        render, before, after, step, denominator, outStats);
    return endDynamicPreview(ok, "move");
}

int EspNativeGameplayFrame_renderTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats) {
    int ok;

    if (dynamicFrameActive) return 0;

    if (EspNativeDoorAnimator_hasPendingFrames()) {
        const EspNativeDoorAnimatorView* before = EspNativeDoorAnimator_view();
        uint32_t completedBefore =
            before != NULL ? before->completedTransitions : 0U;

        if (!EspNativeDoorAnimator_validateLineState()) {
            printf("[DOORANIM] LEASE canceled-before-render; presenting stable state\n");
        }

        /*
         * MOVE-triggered closes deliberately split gameplay from presentation:
         * EspMapLineState is already closed for monster pathing, while the
         * animator keeps its openBefore displacement visible until the complete
         * monster turn has resolved. Render that held pose once for this caller
         * without consuming any animation frame.
         */
        if (EspNativeDoorAnimator_hasPendingFrames() &&
            EspNativeDoorAnimator_isHoldingDeferredClose()) {
            const uint8_t held =
                EspNativeDoorAnimator_deferredCloseCount();
            ok = renderDynamicFrame(render, angle, outStats, NULL);
            EspNativeGameplayMoveEvents_onFrameResult(ok);
            printf("[DOORANIM] HELD-FRAME lines=%u logical=closed visual=open angle=%u frame=%08x render=%s release=after-monster-turn\n",
                   (unsigned int)held,
                   (unsigned int)angle,
                   outStats != NULL ? (unsigned int)outStats->frameAfterFNV : 0U,
                   ok ? "ok" : "failed");
            return ok;
        }

        while (EspNativeDoorAnimator_hasPendingFrames()) {
            EspNativeDoorAnimationFrame animationFrame;
            memset(&animationFrame, 0, sizeof(animationFrame));
            if (!EspNativeDoorAnimator_prepareFrame(&animationFrame)) {
                EspNativeDoorAnimator_reset();
                EspNativeGameplayMoveEvents_onFrameResult(0);
                printf("[DOORANIM] FAILED reason=prepare-frame\n");
                return 0;
            }

            ok = renderDynamicFrame(render, angle, outStats, &animationFrame);
            if (!EspNativeDoorAnimator_finishFrame(ok)) {
                EspNativeDoorAnimator_reset();
                EspNativeGameplayMoveEvents_onFrameResult(0);
                printf("[DOORANIM] FAILED reason=finish-frame\n");
                return 0;
            }
            if (!ok) {
                EspNativeGameplayMoveEvents_onFrameResult(0);
                EspNativeDoorAnimator_reset();
                return 0;
            }

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            /*
             * Both door cues follow physical presentation, with the PAK
             * lease closed. OPEN 5063 is emitted after its first opening
             * frame; held MOVE-close 5064 is staged at MOVE commit and
             * emitted only after the first visible closing frame FOLLOWING
             * the monster turn. Other closes keep their commit timing.
             * This hook never runs on failed/held/unpresented frames.
             */
            if (animationFrame.ordinal == 1U) {
                const uint8_t opened =
                    EspNativeDoorSfx_onFirstPresentedOpeningFrame();
                const uint8_t closed =
                    EspNativeDoorSfx_onFirstPresentedHeldClosingFrame();
                if (opened != 0U || closed != 0U) {
                    EspEntranceMusic_pumpGameplay();
                }
            }
#endif
        }

        EspNativeGameplayMoveEvents_onFrameResult(1);
        {
            const EspNativeDoorAnimatorView* after = EspNativeDoorAnimator_view();
            uint32_t completedAfter =
                after != NULL ? after->completedTransitions : completedBefore;
            printf("[DOORANIM] COMPLETE transitions=%u frames=%u state=stable transaction=committed\n",
                   (unsigned int)(completedAfter - completedBefore),
                   (unsigned int)ESP_NATIVE_DOOR_ANIMATION_FRAMES);
        }
        return 1;
    }

    ok = renderDynamicFrame(render, angle, outStats, NULL);
    EspNativeGameplayMoveEvents_onFrameResult(ok);
    return ok;
}
