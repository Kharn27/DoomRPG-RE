#ifndef ESP_NATIVE_GAMEPLAY_SAVE_UI_H
#define ESP_NATIVE_GAMEPLAY_SAVE_UI_H

#include <stdint.h>

#include "esp_map_save_route.h"
#include "esp_save_resume.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Authoritative SYS row owned by the native checkpoint UI.
 * 0 = SAVE, 1 = LOAD, 2 = EXIT TO MENU.
 *
 * Touch routing must consult this owner instead of mirroring its own cursor:
 * physical controls can move the status cursor before a direct touch select.
 */
uint8_t EspNativeGameplaySave_statusCursor(void);
int EspNativeGameplaySave_mainSelectorActive(void);
int EspNativeGameplaySave_mainSelectorReady(void);
int EspNativeGameplaySave_mainSelectorBegin(void);
int EspNativeGameplaySave_mainSelectorTap(int logicalX, int logicalY);
int EspNativeGameplaySave_mainSelectorTapPhysical(int physicalX,int physicalY);
void EspNativeGameplaySave_mainSelectorReject(void);
void EspNativeGameplaySave_mainSelectorFinish(void);
int EspNativeGameplaySave_slotSelectorActive(void);
int EspNativeGameplaySave_artSelectorActive(void);
void EspNativeGameplaySave_serviceArt(uint32_t now);
/* Returns 0=not claimed, 1=consumed, 2=dispatch SELECT. */
int EspNativeGameplaySave_touchSlot(int logicalX, int logicalY);

/* One layout contract for painting and touch: 24 logical pixels = 48 physical
 * pixels per row historically; upper HUB tabs now free room to enlarge
 * the three system rows. Slot-selector coordinates remain unchanged. */
enum {
    ESP_NATIVE_SYS_SAVE = 0,
    ESP_NATIVE_SYS_LOAD = 1,
    ESP_NATIVE_SYS_EXIT = 2,
    ESP_NATIVE_SYS_COUNT = 3,
    ESP_NATIVE_SYS_BUTTON_LEFT = 16,
    ESP_NATIVE_SYS_BUTTON_RIGHT = 143,
    ESP_NATIVE_SYS_BUTTON_TOP = 27,
    ESP_NATIVE_SYS_BUTTON_HEIGHT = 28,
    ESP_NATIVE_SYS_BUTTON_GAP = 3
};

/* Shared checkpoint entry points used by both HUB -> SYS and MENU_MAIN.
 * Load rebuilds the native resident world and arms a resumed gameplay session. */
int EspNativeGameplaySave_hasReadableCheckpoint(void);
/* Synchronous replacement outcome. RESUME_PENDING still requires session
 * priming and successful world/HUD publication; not a playable-session proof. */
typedef enum EspNativeSaveLoadResult_e {
    ESP_NATIVE_SAVE_LOAD_REJECTED = 0,
    ESP_NATIVE_SAVE_LOAD_FAILED_AFTER_RESET,
    ESP_NATIVE_SAVE_LOAD_RESUME_PENDING
} EspNativeSaveLoadResult;
EspNativeSaveLoadResult EspNativeGameplaySave_loadCheckpointResult(void);
/* Legacy boolean means synchronous admission ONLY, never a playable proof. */
int EspNativeGameplaySave_loadCheckpoint(void);

/* Last admitted resume receipt; rejected synchronous requests do not replace
 * it. Only the session's completed final-world boundary may publish it.
 * Failure/reset cancels a pending receipt exactly once, not a published one. */
EspSaveResumeState EspNativeGameplaySave_resumeOutcome(void);
int EspNativeGameplaySave_publishResume(void);
void EspNativeGameplaySave_abortResume(const char* reason);
/* Outer-loop only, after composed session consumers have unwound.
 * A failed resume is consumed once by the existing menu teardown owner. */
void EspNativeGameplaySave_pollRecovery(uint32_t now);
int EspNativeGameplaySave_takeRecovery(void);

/*
 * Durable in-memory legacy EV_SAVEGAME return route.
 *
 * This owner is deliberately outside the map/session reset lifetime: a
 * SAVEGAME immediately followed by CHANGEMAP must survive destruction of the
 * source transition/input owner. The checkpoint format does not yet serialize
 * this route, but the SAVE subsystem owns the live copy so later save work can
 * consume it without retaining a source-map string ref.
 */
int EspNativeGameplaySave_adoptTransitionRoute(
    const EspMapSaveRouteState* route);
const EspMapSaveRouteState* EspNativeGameplaySave_transitionRoute(void);
void EspNativeGameplaySave_clearTransitionRoute(void);

#ifdef __cplusplus
}
#endif

#endif
