#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_root_state.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "DoomCanvas.h"
#include "Menu.h"
#include "esp_native_menu_state.h"
#include "Render.h"

#include "native_main_menu_160x120_layout.h"
#include "native_main_menu_touch.h"
#include "native_main_menu_model.h"
#include "native_main_menu_present.h"
#include "native_main_menu_touch_layout.h"
#include "esp_uac_menu_preview.h"
#include "esp_uac_bmp32.h"
#include "native_sprite_lru_cache.h"
#include "native_wall_lru_cache.h"
#include "platform_touch_events.h"
#include "esp_native_gameplay_save_ui.h"
#include "platform_video_config.h"
#include "platform_video_c_bridge.h"

/* Keep ESP-IDF's stdbool macros after DoomRPG's legacy boolean enum. */
#include <esp_heap_caps.h>

static DoomRPG_t* touchDoomRpg = NULL;
static uint32_t selectionHashes[DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT];
static uint32_t tapCount = 0U;
static uint32_t selectionCount = 0U;
static uint32_t confirmCount = 0U;
static uint32_t missCount = 0U;
static int touchPrepared = 0;
static int touchActive = 0;

static uint32_t heap8Free(void) {
    return (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);
}

static uint32_t largest8Block(void) {
    return (uint32_t)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
}

static void cardRect(int item,
                     int* left,
                     int* top,
                     int* right,
                     int* bottom) {
    DoomRPG_esp32IndustrialMainCardRect(item, left, top, right, bottom);
}

static int findHitItem(int logicalX, int logicalY) {
    int i;
    for (i = 0; i < DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT; ++i) {
        int left;
        int top;
        int right;
        int bottom;
        cardRect(i, &left, &top, &right, &bottom);
        if (logicalX >= left && logicalX <= right &&
            logicalY >= top && logicalY <= bottom) {
            return i;
        }
    }
    return -1;
}

int DoomRPG_esp32MainMenuTouchPrepare(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    int i;

    touchActive = 0;
    touchPrepared = 0;
    touchDoomRpg = NULL;
    PlatformInput_setTapCallback(NULL);
    memset(selectionHashes, 0, sizeof(selectionHashes));

    if (!DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg) ||
        EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN ||
        EspNativeRootOwners_live()->menuSystem->numItems != DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT ||
        DOOMRPG_CANVAS_WIDTH != DOOMRPG_LOGICAL_WIDTH ||
        DOOMRPG_CANVAS_HEIGHT != DOOMRPG_LOGICAL_HEIGHT) {
        printf("[MENUTOUCH] FAILED prepare dashboard/model boundary\n");
        return 0;
    }

    for (i = 0; i < DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT; ++i) {
        int left;
        int top;
        int right;
        int bottom;
        cardRect(i, &left, &top, &right, &bottom);
        printf("[MENUTOUCH] ZONE item=%d logical=x%d..%d y%d..%d physical=x%d..%d y%d..%d text=\"%s\"\n",
               i,
               left,
               right,
               top,
               bottom,
               left * DOOMRPG_INTEGER_SCALE,
               ((right + 1) * DOOMRPG_INTEGER_SCALE) - 1,
               top * DOOMRPG_INTEGER_SCALE,
               ((bottom + 1) * DOOMRPG_INTEGER_SCALE) - 1,
               EspNativeRootOwners_live()->menuSystem->items[i].textField);
    }

    touchDoomRpg = doomRpg;
    touchPrepared = 1;
    tapCount = 0U;
    selectionCount = 0U;
    confirmCount = 0U;
    missCount = 0U;

    printf("[MENUTOUCH] PREPARED dashboard=split-logo-left+rail-right cursorPatchBytes=0 targetLogical=54x24 targetPhysical=108x48\n");
    return 1;
}

int DoomRPG_esp32MainMenuTouchActivate(struct DoomRPG_s* doomRpgBase,
                                       uint32_t initialFramebufferFNV) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    uint32_t currentHash;

    if (!touchPrepared || doomRpg == NULL || doomRpg != touchDoomRpg ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg)) {
        printf("[MENUTOUCH] FAILED activate prepared=%d sameDoom=%d safe=%d\n",
               touchPrepared,
               doomRpg == touchDoomRpg,
               DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg));
        return 0;
    }

    if (EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN ||
        EspNativeRootOwners_live()->menuSystem->selectedIndex != 0) {
        printf("[MENUTOUCH] FAILED activate menu=%d selected=%d\n",
               EspNativeRootOwners_live()->menuSystem->menu,
               EspNativeRootOwners_live()->menuSystem->selectedIndex);
        return 0;
    }

    currentHash = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    if (currentHash == 0U || currentHash != initialFramebufferFNV) {
        printf("[MENUTOUCH] FAILED activate framebuffer=%08x supplied=%08x\n",
               (unsigned int)currentHash,
               (unsigned int)initialFramebufferFNV);
        return 0;
    }

    memset(selectionHashes, 0, sizeof(selectionHashes));
    selectionHashes[0] = currentHash;
    touchActive = 1;
    PlatformInput_setTapCallback(DoomRPG_esp32MainMenuTouchOnTap);
    /* No allocation here: the first physical MENU_MAIN present follows
     * the strict root heap/FNV checks and prepares UAC-120 at that point. */
    EspUacMenuPreview_armDefault();

    printf("[MENUTOUCH] READY physical=%dx%d logical=%dx%d scale=%d selected=0 initialFNV=%08x cursorPatchBytes=0 releaseDebounce=50ms\n",
           DOOMRPG_PHYSICAL_WIDTH,
           DOOMRPG_PHYSICAL_HEIGHT,
           DOOMRPG_LOGICAL_WIDTH,
           DOOMRPG_LOGICAL_HEIGHT,
           DOOMRPG_INTEGER_SCALE,
           (unsigned int)currentHash);
    printf("[MENUTOUCH] READY idle cards neutral; first tap arms red card; second released tap on same card confirms\n");
    return 1;
}

int DoomRPG_esp32MainMenuTouchIsActive(void) {
    return touchActive;
}

/* Query ONLY the proven main-menu selection owner, not an independent index. */
int EspUacMenuPreview_selectedIndex(void) {
    if (!touchActive || EspNativeRootOwners_live()->menuSystem == NULL ||
        EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN) return -1;
    return EspNativeRootOwners_live()->menuSystem->selectedIndex;
}

int DoomRPG_esp32MainMenuTouchArmSelected(int itemIndex) {
    uint32_t heapBefore;
    uint32_t heapAfter;
    uint32_t largestBefore;
    uint32_t largestAfter;
    uint32_t frameHash = 0U;

    if (!touchActive || touchDoomRpg == NULL ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(touchDoomRpg) ||
        EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN ||
        EspNativeRootOwners_live()->menuSystem->selectedIndex != itemIndex ||
        itemIndex < 0 ||
        itemIndex >= DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT) {
        printf("[MENUTOUCH] FAILED arm item=%d active=%d selected=%d\n",
               itemIndex,
               touchActive,
               touchDoomRpg != NULL && EspNativeRootOwners_live()->menuSystem != NULL
                   ? EspNativeRootOwners_live()->menuSystem->selectedIndex : -999);
        return 0;
    }

    heapBefore = heap8Free();
    largestBefore = largest8Block();

    if (!DoomRPG_esp32MainMenuPaintDashboardSelection(
            touchDoomRpg, itemIndex, 1, &frameHash)) {
        printf("[MENUTOUCH] FAILED arm repaint item=%d\n", itemIndex);
        return 0;
    }

    heapAfter = heap8Free();
    largestAfter = largest8Block();
    if (heapAfter != heapBefore || largestAfter != largestBefore ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(touchDoomRpg)) {
        printf("[MENUTOUCH] FAILED arm invariant item=%d heap8=%u->%u largest8=%u->%u\n",
               itemIndex,
               (unsigned int)heapBefore,
               (unsigned int)heapAfter,
               (unsigned int)largestBefore,
               (unsigned int)largestAfter);
        return 0;
    }

    memset(selectionHashes, 0, sizeof(selectionHashes));
    selectionHashes[itemIndex] = frameHash;
    (void)Esp32PlatformVideo_present();
    printf("[MENUTOUCH] ARM-VISUAL item=%d framebufferFNV=%08x style=doom-red-single-border allocation=no\n",
           itemIndex,
           (unsigned int)frameHash);
    return 1;
}

uint32_t DoomRPG_esp32MainMenuSelectionFramebufferFNV(int itemIndex) {
    if (itemIndex < 0 ||
        itemIndex >= DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT) {
        return 0U;
    }
    return selectionHashes[itemIndex];
}

void DoomRPG_esp32MainMenuTouchRebaseFrame(int selectedIndex,
                                           uint32_t framebufferFNV) {
    memset(selectionHashes, 0, sizeof(selectionHashes));
    if (selectedIndex >= 0 &&
        selectedIndex < DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT) {
        selectionHashes[selectedIndex] = framebufferFNV;
    }
}

void DoomRPG_esp32MainMenuTouchOnTap(int16_t screenX,
                                     int16_t screenY,
                                     uint16_t pressure,
                                     uint16_t rawX,
                                     uint16_t rawY) {
    EspNativeMenuState_t* menuSystem;
    Render_t* render;
    int logicalX;
    int logicalY;
    int hit;
    int selectedBefore;
    uint32_t hashBefore;
    uint32_t hashAfter = 0U;
    uint32_t heapBefore;
    uint32_t heapAfter;
    uint32_t largestBefore;
    uint32_t largestAfter;

    if (!touchActive || touchDoomRpg == NULL) return;

    menuSystem = EspNativeRootOwners_live()->menuSystem;
    render = EspNativeRootOwners_live()->render;

    if (!DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(touchDoomRpg) ||
        menuSystem->menu != MENU_MAIN ||
        menuSystem->selectedIndex < 0 ||
        menuSystem->selectedIndex >= DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT) {
        printf("[MENUTOUCH] FAILED runtime boundary menu=%d selected=%d shapeData=%p mediaTexels=%p\n",
               menuSystem != NULL ? menuSystem->menu : -999,
               menuSystem != NULL ? menuSystem->selectedIndex : -999,
               render != NULL ? (void*)render->shapeData : NULL,
               render != NULL ? (void*)render->mediaTexels : NULL);
        touchActive = 0;
        PlatformInput_setTapCallback(NULL);
        return;
    }

    logicalX = screenX / DOOMRPG_INTEGER_SCALE;
    logicalY = screenY / DOOMRPG_INTEGER_SCALE;
    hit = findHitItem(logicalX, logicalY);
    selectedBefore = menuSystem->selectedIndex;
    hashBefore = DoomRPG_esp32MainMenuFramebufferHash(render);
    tapCount++;

    printf("[MENUTOUCH] TAP n=%u raw=%u,%u pressure=%u physical=%d,%d logical=%d,%d hit=%d selectedBefore=%d\n",
           (unsigned int)tapCount,
           rawX,
           rawY,
           pressure,
           screenX,
           screenY,
           logicalX,
           logicalY,
           hit,
           selectedBefore);

    if (hit < 0) {
        missCount++;
        printf("[MENUTOUCH] MISS taps=%u misses=%u framebufferFNV=%08x\n",
               (unsigned int)tapCount,
               (unsigned int)missCount,
               (unsigned int)hashBefore);
        return;
    }

    if (hit == selectedBefore) {
        confirmCount++;
        printf("[MENUTOUCH] CONFIRM item=%d text=\"%s\" count=%u framebufferFNV=%08x action=deferred\n",
               hit,
               menuSystem->items[hit].textField,
               (unsigned int)confirmCount,
               (unsigned int)hashBefore);
        printf("[MENUTOUCH] CONFIRM routed to final menu-action gate\n");
        return;
    }

    heapBefore = heap8Free();
    largestBefore = largest8Block();
    menuSystem->selectedIndex = hit;

    if (!DoomRPG_esp32MainMenuPaintDashboardSelection(
            touchDoomRpg, hit, 1, &hashAfter)) {
        menuSystem->selectedIndex = selectedBefore;
        printf("[MENUTOUCH] FAILED selection repaint %d->%d\n",
               selectedBefore,
               hit);
        return;
    }

    heapAfter = heap8Free();
    largestAfter = largest8Block();

    memset(selectionHashes, 0, sizeof(selectionHashes));
    selectionHashes[hit] = hashAfter;

    printf("[MENUTOUCH] SELECT %d->%d text=\"%s\" framebufferFNV=%08x heap8=%u->%u largest8=%u->%u style=armed-card\n",
           selectedBefore,
           hit,
           menuSystem->items[hit].textField,
           (unsigned int)hashAfter,
           (unsigned int)heapBefore,
           (unsigned int)heapAfter,
           (unsigned int)largestBefore,
           (unsigned int)largestAfter);

    if (hashAfter == 0U || hashAfter == hashBefore ||
        heapAfter != heapBefore ||
        largestAfter != largestBefore ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(touchDoomRpg)) {
        printf("[MENUTOUCH] FAILED selection invariant before=%08x after=%08x heapDelta=%d largestDelta=%d\n",
               (unsigned int)hashBefore,
               (unsigned int)hashAfter,
               (int)heapBefore - (int)heapAfter,
               (int)largestBefore - (int)largestAfter);
        return;
    }

    selectionCount++;
    (void)Esp32PlatformVideo_present();
    printf("[MENUTOUCH] READY selection=%d selections=%u confirms=%u misses=%u noSceneRerender=yes noSDRead=yes\n",
           hit,
           (unsigned int)selectionCount,
           (unsigned int)confirmCount,
           (unsigned int)missCount);
}


/* Consolidated main-menu tap gate / PlatformInput wrapper. */
#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>
#include <stdio.h>

#include "DoomRPG.h"
#include "DoomCanvas.h"
#include "MenuSystem.h"

#include "native_main_menu_160x120_layout.h"
#include "native_main_menu_actions.h"
#include "native_main_menu_present.h"
#include "native_main_menu_touch.h"
#include "platform_touch_events.h"
#include "platform_video_config.h"
#include "platform_video_c_bridge.h"

#ifndef DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
#define DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY 0
#endif

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
#include "platform_video_c_bridge.h"
#endif

#define MENU_TAP_GATE_LABEL_CHARS 10
#define MENU_TAP_GATE_GLYPH_ADVANCE 7
#define MENU_TAP_GATE_HAND_WIDTH 13
#define MENU_TAP_GATE_PAD_X 4
#define MENU_TAP_GATE_START_TOP_TOLERANCE 3
#define MENU_TAP_GATE_HALF_TEXT_WIDTH \
    ((MENU_TAP_GATE_LABEL_CHARS * MENU_TAP_GATE_GLYPH_ADVANCE) >> 1)
#define MENU_TAP_GATE_TEXT_X \
    ((DOOMRPG_LOGICAL_WIDTH >> 1) - MENU_TAP_GATE_HALF_TEXT_WIDTH)
#define MENU_TAP_GATE_HIT_LEFT \
    (MENU_TAP_GATE_TEXT_X - MENU_TAP_GATE_HAND_WIDTH - MENU_TAP_GATE_PAD_X)
#define MENU_TAP_GATE_HIT_RIGHT \
    (MENU_TAP_GATE_TEXT_X + \
     (MENU_TAP_GATE_LABEL_CHARS * MENU_TAP_GATE_GLYPH_ADVANCE) + \
     MENU_TAP_GATE_PAD_X)
static PlatformTapCallback downstreamTapCallback = NULL;
static int gateSelectedItem = 0;
static int lastTappedItem = -1;
/* Read-only view of the existing confirmation gate; no second arm owner. */
int EspUacMenuPreview_armedItem(void) { return lastTappedItem; }
static uint32_t gateTapCount = 0;

void PlatformInput_setTapCallbackBase(PlatformTapCallback callback);

static int gateHitItem(int16_t screenX, int16_t screenY) {
    /* The gate and the painter use exactly the same four rectangles. */
    return findHitItem(screenX / DOOMRPG_INTEGER_SCALE,
                       screenY / DOOMRPG_INTEGER_SCALE);
}

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
static void registerMainMenuHitboxOverlay(void) {
    int item;
    Esp32PlatformVideo_debugOverlayClear();
    for (item = 0; item < DOOMRPG_ESP32_MAIN_MENU_ITEM_COUNT; ++item) {
        int left, top, right, bottom;
        cardRect(item, &left, &top, &right, &bottom);
        Esp32PlatformVideo_debugOverlaySetZone(item, left, top,
                                               right, bottom);
    }
    printf("[HITBOX] MAIN split-rail overlay zones=4 target=54x24 logical framebuffer=untouched\n");
}

#endif

static void disableMainMenuTouchForTransition(void) {
    downstreamTapCallback = NULL;
    PlatformInput_setTapCallbackBase(NULL);
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    Esp32PlatformVideo_debugOverlayClear();
#endif
}

static void executeConfirmedAction(int item) {
    DoomRpgEsp32MainMenuDispatchResult result;
    /* MENU_MAIN already owns a validated process token from TouchPrepare. */
    DoomRPG_t* const doomRpg = touchActive ? touchDoomRpg : NULL;

    if (doomRpg == NULL) {
        printf("[MAINACTION] FAILED captured DoomRPG unavailable item=%d\n", item);
        return;
    }

    /* OPTIONS keeps the physical logo, never the menu-only heap cache. */
    if(item==DOOMRPG_ESP32_MAIN_MENU_ACTION_OPTIONS)
        EspUacMenuPreview_logoHandoff(1);
    const int fullChild=item==DOOMRPG_ESP32_MAIN_MENU_ACTION_HELP ||
        (item==DOOMRPG_ESP32_MAIN_MENU_ACTION_LOAD && !EspNativeGameplaySave_mainSelectorActive());
    EspUacMenuPreview_requestRootReveal(fullChild?2:0);
    /* A transition or LOAD modal must never inherit the physical SD overlay. */
    EspUacMenuPreview_reset();

    /* LOAD can fail closed while intentionally leaving MENU_MAIN active (for
     * example the hardware-tested NO SAVE feedback). Other actions leave the
     * dashboard on success, so retire its callback before changing ownership.
     */
    if (item != DOOMRPG_ESP32_MAIN_MENU_ACTION_LOAD) {
        disableMainMenuTouchForTransition();
    }

    result = DoomRPG_esp32MainMenuDispatchConfirmed(doomRpg, item);
    EspUacMenuPreview_logoHandoff(0);
    EspUacMenuPreview_requestRootReveal(0);
    if (result == DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED) {
        printf("[MAINACTION] FAILED dispatch item=%d; recovery=attempt\n", item);
        if (!DoomRPG_esp32MainMenuRecover(doomRpg, "dispatch-failed")) {
            printf("[MAINACTION] FAILED recovery item=%d state=%d menu=%d\n",
                   item,
                   EspNativeRootOwners_live()->doomCanvas != NULL
                       ? EspNativeRootOwners_live()->doomCanvas->state : -999,
                   EspNativeRootOwners_live()->menuSystem != NULL
                       ? EspNativeRootOwners_live()->menuSystem->menu : -999);
        }
    }
    else if (result == DOOMRPG_ESP32_MAIN_MENU_DISPATCH_STAY_MAIN) {
        printf("[MAINACTION] STAY item=%d owner=MENU_MAIN\n", item);
    }
    else {
        printf("[MAINACTION] COMPLETE item=%d owner=transitioned\n", item);
    }
}

static void gatedTap(int16_t screenX,
                     int16_t screenY,
                     uint16_t pressure,
                     uint16_t rawX,
                     uint16_t rawY) {
    int hit;

    if (downstreamTapCallback == NULL) {
        return;
    }

    gateTapCount++;
    if (EspNativeGameplaySave_mainSelectorActive()) {
        const int result = EspNativeGameplaySave_mainSelectorTapPhysical(screenX, screenY);
        if (result == 1) executeConfirmedAction(DOOMRPG_ESP32_MAIN_MENU_ACTION_LOAD);
        else if (result == -1 && touchActive && touchDoomRpg != NULL) {
            EspUacMenuPreview_requestRootReveal(1);
            (void)DoomRPG_esp32MainMenuRecover(touchDoomRpg, "slot-selector-back");
            EspUacMenuPreview_requestRootReveal(0);
        }
        return;
    }
    /* The original logo was a no-op tap area. Here it is the reversible
     * comparison switch: 120 -> 240 decimated -> 240 direct -> 120.
     * Disabled when LOAD's slot selector is open (handled above). */
    if (screenX >= 0 && screenX < ESP_UAC_PANEL_LEFT && screenY >= 0 && screenY < 240) {
        lastTappedItem = -1;
        (void)EspUacMenuPreview_cycle();
        (void)Esp32PlatformVideo_present();
        return;
    }
    hit = EspUacMenuPreview_mode() != 0
        ? EspUacMenu_hitPhysical(screenX, screenY)
        : gateHitItem(screenX, screenY);
    if (hit < 0) {
        const int wasArmed = lastTappedItem >= 0;
        lastTappedItem = -1;
        /* Invisible legacy rail MUST NOT accept touches behind UAC. */
        if (EspUacMenuPreview_mode() == 0)
            downstreamTapCallback(screenX, screenY, pressure, rawX, rawY);
        else if (wasArmed)
            (void)Esp32PlatformVideo_present();
        return;
    }
    if (EspUacMenuPreview_mode() != 0)
        printf("[UAC] TAP physical=%d,%d selected=%d hit=%d\n",
               screenX, screenY, gateSelectedItem, hit);

    if (hit != gateSelectedItem) {
        printf("[MENUTOUCH] GATE tap=%u SELECT-ARM current=%d hit=%d\n",
               (unsigned int)gateTapCount,
               gateSelectedItem,
               hit);
        lastTappedItem = hit;
        /* Feed the EXISTING selection/paint/hash owner a point in its
         * matching old 54x24 card. Original physical touch is logged above.
         * Never fork the MENU_MAIN model, action or double-tap contract. */
        if (EspUacMenuPreview_mode() != 0)
            downstreamTapCallback(260, (int16_t)(40 + 54 * hit),
                                  pressure, rawX, rawY);
        else
            downstreamTapCallback(screenX, screenY, pressure, rawX, rawY);
        gateSelectedItem = hit;
        return;
    }

    if (lastTappedItem == hit) {
        printf("[MENUTOUCH] GATE tap=%u CONFIRM-PASS item=%d action=native-dispatch\n",
               (unsigned int)gateTapCount,
               hit);
        lastTappedItem = -1;
        executeConfirmedAction(hit);
        return;
    }

    lastTappedItem = hit;
    if (!DoomRPG_esp32MainMenuTouchArmSelected(hit)) {
        printf("[MENUTOUCH] FAILED visible arm item=%d tap=%u\n",
               hit,
               (unsigned int)gateTapCount);
    }
    printf("[MENUTOUCH] ARM item=%d tap=%u selected=%d awaitingReleasedSecondTap=yes visual=doom-red-armed-card\n",
           hit,
           (unsigned int)gateTapCount,
           gateSelectedItem);
}

/* Intercept only callback registration, not XPT2046 sampling. This keeps the
 * generic PlatformInput driver unaware of menu semantics. MENU_MAIN gets the
 * validated select/confirm gate; other callbacks (currently bounded Options/Help Back owners)
 * pass through unchanged.
 */
/* ARCH-RC18: explicit native facade for menu-gated registration.
 * Generic sampling remains in PlatformInput_setTapCallbackBase(). */
void PlatformInput_setTapCallback(PlatformTapCallback callback) {
    gateSelectedItem = 0;
    lastTappedItem = -1;
    gateTapCount = 0;

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    if (callback == NULL) {
        Esp32PlatformVideo_debugOverlayClear();
    }
#endif

    if (callback == DoomRPG_esp32MainMenuTouchOnTap) {
        /* The ESP32 boot path initializes MENU_MAIN directly instead of calling
         * the original MenuSystem_setMenu(), because that function also owns
         * legacy menu-map/media transitions. MenuSystem_setMenu() normally
         * establishes ST_MENU after Menu_initMenu(). Keep that state contract
         * here at the exact point where our native MENU_MAIN becomes interactive.
         * This also covers the full bring-up path; Options -> Back already arrives
         * here in ST_MENU and therefore remains a no-op. */
        if (touchActive && touchDoomRpg != NULL && EspNativeRootOwners_live()->doomCanvas != NULL &&
            EspNativeRootOwners_live()->doomCanvas->state != ST_MENU) {
            const int priorState = EspNativeRootOwners_live()->doomCanvas->state;
            EspNativeMainMenu_transitionCanvasState(EspNativeRootOwners_live()->doomCanvas, touchDoomRpg, ST_MENU);
            printf("[MENUTOUCH] STATE SYNC canvas=%d->%d source=native-MENU_MAIN activation\n",
                   priorState,
                   EspNativeRootOwners_live()->doomCanvas->state);
        }

        downstreamTapCallback = callback;
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
        registerMainMenuHitboxOverlay();
#endif
        PlatformInput_setTapCallbackBase(gatedTap);
        printf("[MENUTOUCH] GATE READY initialSelected=0 dashboard=2x2 firstTap=bright-arm secondReleasedSameTap=confirm startAction=enabled loadAction=enabled optionsAction=enabled helpAction=enabled\n");
    }
    else {
        /* The original Options/Video/Sound native callback stays active;
         * only the physical UAC overlay is retained for those subpages. */
        if(callback==NULL || !EspUacMenuPreview_optionsActive())
            EspUacMenuPreview_reset();
        downstreamTapCallback = callback;
        PlatformInput_setTapCallbackBase(callback);
    }
}
