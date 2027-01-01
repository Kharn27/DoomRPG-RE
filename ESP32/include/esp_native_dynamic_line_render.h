#ifndef DOOMRPG_ESP32_NATIVE_DYNAMIC_LINE_RENDER_H
#define DOOMRPG_ESP32_NATIVE_DYNAMIC_LINE_RENDER_H

#include <stdint.h>
#include "esp_native_gameplay_frame.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Render_s;
struct EspPlayerViewState_s;

/* RC10/RC11: explicit render-only composition owner. Scope dynamic door-line reads
 * around the *unaltered* render-only camera leaf; reject nested scopes and
 * close the scope on both success and failure. No animation frame consumed,
 * gameplay/event mutation, automap or monster activation publication. */
/* RC11: redraw and unpublished effect composition use the same scoped
 * dynamic-line view. Neither path may leak a scope or advance a turn. */
int EspNativeDynamicLineRender_renderAmbient(
    struct Render_s* render,
    EspNativeGameplayFrameStats* outStats);
int EspNativeDynamicLineRender_composeTurn(
    struct Render_s* render,
    uint8_t angle,
    EspNativeGameplayFrameStats* outStats);

/* Candidate settled WORLD raster, no LCD/door/MOVE acknowledgement.
 * No pending animation permitted. A fault invalidates the collection even
 * after successful inner raster. The transaction owner must still abort. */
int EspNativeDynamicLineRender_composeCollected(
    struct Render_s* render, uint8_t angle,
    struct EspNativeSubtype10FrameCollection_s* collection,
    EspNativeGameplayFrameStats* outStats);

int EspNativeDynamicLineRender_renderVisualPose(
    struct Render_s* render,
    const struct EspPlayerViewState_s* visual,
    uint8_t settledAngle,
    EspNativeGameplayFrameStats* outStats);
int EspNativeDynamicLineRender_renderVisualMove(
    struct Render_s* render,
    const struct EspPlayerViewState_s* before,
    const struct EspPlayerViewState_s* after,
    uint8_t step,
    uint8_t denominator,
    EspNativeGameplayFrameStats* outStats);

#if defined(DOOMRPG_RES60_P1_DIAGNOSTIC) && DOOMRPG_RES60_P1_DIAGNOSTIC
/* Alternate renderer, synchronous settled read scope. No turn, animation,
 * input or presentation ownership transferred; callback must not mutate
 * the map or any of its owners. Uses the same getLine adapter as gameplay. */
int EspNativeDynamicLineRender_runSettledReadScope(int (*compose)(void*),void* context);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
int EspNativeDynamicLineRender_isHDFrameScopeActive(void);
#endif

#endif

#ifdef __cplusplus
}
#endif
#endif
