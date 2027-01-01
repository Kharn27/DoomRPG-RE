#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_FRAME_HD_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_FRAME_HD_H

#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include <stdint.h>
#include "esp_native_gameplay_frame.h"
#include "esp_bsp_reader.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_weapon.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_player_view_state.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EspNativeGameplayFrameHDReport_s {
    EspNativeGameplayWeaponStats weapon;
    EspNativeGameplayHudStats hudStats;
    uint32_t resourceHidden,resourceIndexPlusOne,resourceType,resourcePixels;
    uint32_t wallPixels,spriteDraws,spritePixels,spritePackReads;
    uint32_t rawFrameFNV;
    uint32_t worldFNV;
    uint32_t weaponWorldFNV;
    uint32_t finalFNV;
    uint32_t totalMicros;
    uint32_t presentMicros;
    uint8_t finalPresented;
} EspNativeGameplayFrameHDReport;

/* Native HD frame backend, borrowing the existing settled resident arena,
 * current player and retained HUD. P79 admission remains rootless runner
 * only; Classic world decorators and active session are not yet HD-ready.
 * No owner transfer; failure may leave partial pixels, never publish them.
 * publish=0 composes only; publish=1 uses the native public present facade. */
int EspNativeGameplayFrame_renderResidentHD(const EspBspInventory* inventory,
    uint8_t publish, EspNativeGameplayFrameHDReport* report);

/* Dedicated real-session priming, never grants a world-present or input
 * lease. Only the session's cache stages can call this compose-only route. */
int EspNativeGameplayFrame_primeSessionHD(const EspBspInventory* inventory,
    EspNativeGameplayFrameHDReport* report);

/* Rootless MOVE publication with the exact existing resource rollback lease.
 * An active event/UI lease remains rejected. Never services pickups or
 * finalizes a turn; the caller must rollback or retain transaction ownership. */
int EspNativeGameplayFrame_renderResidentMoveHD(const EspBspInventory* inventory,
    const EspPlayerViewState* before, const EspPlayerViewState* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint,
    uint8_t publish, EspNativeGameplayFrameHDReport* report);

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
int EspNativeGameplayFrame_renderLiveHD(struct Render_s*,uint8_t,uint8_t,uint8_t,EspNativeGameplayFrameStats*);
int EspNativeGameplayFrame_renderLiveHDVisualMove(struct Render_s*,const EspPlayerViewState*,EspNativeGameplayFrameStats*);
int EspNativeGameplayFrame_renderLiveHDVisualPose(struct Render_s*,const EspPlayerViewState*,uint8_t,EspNativeGameplayFrameStats*);
#endif
#ifdef __cplusplus
}
#endif
#endif
#endif
