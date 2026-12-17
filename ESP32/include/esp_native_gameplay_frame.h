#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_FRAME_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_FRAME_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Render_s;
struct EspPlayerViewState_s;

typedef struct EspNativeGameplayFrameStats_s {
    uint32_t frameBeforeFNV;
    uint32_t worldFrameFNV;
    uint32_t frameAfterFNV;
    uint32_t viewportBeforeFNV;
    uint32_t viewportAfterWorldFNV;
    uint32_t viewportAfterSpritesFNV;
    uint32_t hudBandsBeforeFNV;
    uint32_t hudBandsRestoredFNV;
    uint32_t hudBandsAfterFNV;
    uint32_t temporaryHudBytes;
    uint32_t wallDraws;
    uint32_t wallPixels;
    uint32_t planePixels;
    uint32_t spriteDraws;
    uint32_t spritePixels;
    uint32_t glowDraws;
    uint32_t glowPixels;
    uint32_t spritePackReads;
    uint32_t hudPackReads;
    uint32_t hudPixels;
    uint32_t worldMicros;
    uint32_t spriteMicros;
    uint32_t hudMicros;
    uint32_t presentMicros;
    uint32_t totalMicros;
    uint8_t angle;
    uint8_t worldRouteNoPresent;
    uint8_t finalPresented;
    uint8_t active;
} EspNativeGameplayFrameStats;

typedef char EspNativeGameplayFrameStats_must_be_104_bytes[
    sizeof(EspNativeGameplayFrameStats) == 104U ? 1 : -1];

/*
 * Recompose one complete current resident-map gameplay frame after a committed
 * cardinal MOVE/TURN, or while priming the gameplay session cache. Map identity
 * and pose come from EspPlayerView; no fixed Junction/Entrance fingerprint is a
 * production precondition.
 *
 * The world phase is viewport-only: pixels outside 160x80@0,20 are preserved,
 * there is no intermediate physical presentation and no temporary HUD save.
 * Map sprites/glows, the idle first-person weapon and the bounded HUD direction
 * footprint are then repainted before exactly one complete-frame presentation.
 *
 * Storage/cache policy is owned by EspNativeGameplaySession. This compositor
 * merely takes logical PAK leases through its world/sprite/weapon/HUD children,
 * so it remains valid in normal or resident PAK mode.
 */
/* Public cardinal/door facade is implemented by the native dynamic-line owner.
 * The raw Base leaf only composes/presents; it must not bypass animator,
 * movement-result publication or fail-closed scope admission. */
int EspNativeGameplayFrame_renderTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats);
int EspNativeGameplayFrame_renderTurnBase(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats);

/* The dynamic 3D door-line read scope must NOT leak into the nested full-screen
 * automap redraw. Pause only its read adaptation after the 3D raster has
 * finished, then restore the caller's scope exactly, even if map repaint fails.
 * These do not publish, present, or mutate game-world line owners. */
int EspNativeDynamicLineRender_pauseForAutomap(void);
void EspNativeDynamicLineRender_resumeFromAutomap(int wasScoped);

/* Compose the same settled cardinal frame without physical presentation or
 * fresh-world feedback, automap or monster activation publication. The caller
 * adds its overlay and owns the final present. No pre-armed PresentGate is
 * allowed, just as for
 * renderTurn(); stats.finalPresented remains zero. Dynamic-line adaptation is
 * scoped identically to visual previews, without consuming door/move events. */
/* Render-only passive tick; BSP preview prevents gameplay publication. */
int EspNativeGameplayFrame_renderAmbient(
    struct Render_s* render, EspNativeGameplayFrameStats* stats);
int EspNativeGameplayFrame_composeTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats);

/* Candidate-only definitive raster. Does not present, acknowledge pickup,
 * advance MOVE journal or consume any presentation lease. Use the scoped
 * dynamic-line facade, never this Base directly. */
struct EspNativeSubtype10FrameCollection_s;
int EspNativeGameplayFrame_composeCollectedBase(
    struct Render_s* render, uint8_t angle,
    struct EspNativeSubtype10FrameCollection_s* collection,
    EspNativeGameplayFrameStats* outStats);

/* Non-cardinal, camera-only preview over the same framebuffer; no logical
 * pose commit, gameplay fresh-frame publication or automap/monster activation. */
int EspNativeGameplayFrame_renderVisualPose(
    struct Render_s* render,
    const struct EspPlayerViewState_s* visual,
    uint8_t settledAngle,
    EspNativeGameplayFrameStats* outStats);

/*
 * MOVE-only preview: axial moves sample 1/2; strafe samples 1/3 and
 * 2/3. Only (step=1, denominator=2) and (step=1/2, denominator=3)
 * are accepted. No gameplay mutation, automap reveal, activation,
 * checkpoint change or extra framebuffer.
 */
int EspNativeGameplayFrame_renderVisualMove(
    struct Render_s* render,
    const struct EspPlayerViewState_s* before,
    const struct EspPlayerViewState_s* after,
    uint8_t step,
    uint8_t denominator,
    EspNativeGameplayFrameStats* outStats);

#ifdef __cplusplus
}
#endif

#endif
