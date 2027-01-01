#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdlib.h>
#include "esp_native_root_state.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "esp_native_process_rng_owner.h"
#include "DoomCanvas.h"
#include "Menu.h"
#include "Render.h"
#include <esp_timer.h>

#include "doomrpg_log.h"
#include "esp_asset_pack.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_events.h"
#include "esp_map_automap_state.h"
#include "esp_map_runtime.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_hud_refresh_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "esp_map_ui_intent.h"
#include "esp_native_first_frame.h"
#include "esp_native_bsp_visibility.h"
#include "esp_native_door_animator.h"
#include "esp_native_door_sfx.h"
#include "esp_native_gameplay_action.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_automap.h"
#include "esp_native_gameplay_controls.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_facing_label.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_gameplay_hub.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_input.h"
#include "esp_perf_game_p1.h"
#include "esp_native_gameplay_level_up.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_pass_turn.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_gameplay_password.h"
#include "esp_native_gameplay_store.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_select.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_gameplay_transition.h"
#include "esp_native_gameplay_weapon_control.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"
#include "esp_player_fresh_map_state.h"
#include "esp_player_initial_tile.h"
#include "esp_player_orientation_state.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_facing_state.h"
#include "esp_audio_entrance_music.h" /* title prestart before menu present */
#include "native_intro_clock.h"
#include "native_main_menu_model.h"
#include "native_main_menu_present.h"
#include "native_main_menu_start_action.h"
#include "native_main_menu_touch_layout.h"
#include "esp_uac_menu_preview.h"
#include "platform_touch_events.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "esp_res60_locomotion_policy.h"
#endif

typedef struct EspNativeResidentGameplayState_s {
    uint32_t taps;
    uint32_t actions;
    uint32_t turns;
    uint32_t moves;
    uint32_t selects;
    uint32_t dialogs;
    uint32_t dialogResumes;
    uint32_t dialogCancels;
    uint32_t blocked;
    uint32_t deferred;
    uint32_t selectRefused;
    uint8_t active;
    uint8_t failed;
    uint8_t checkpointResumeArmed;
    /* Short synchronous owner lease for first WORLD top-bar present. */
    uint8_t firstWorldPresentArmed;
    uint8_t modeFlags;
    uint8_t exitRequested;
} EspNativeResidentGameplayState;

static EspNativeResidentGameplayState gameplayState;

#define RESIDENT_MODE_AUTOMAP 0x01U

static int automapActive(void) {
    return (gameplayState.modeFlags & RESIDENT_MODE_AUTOMAP) != 0U;
}

static void disableGameplay(const char* reason) {
    if (EspNativeGameplayControls_isActive()) {
        (void)EspNativeGameplayControls_restore(1, NULL);
    }
    EspNativeGameplayHub_reset();
    EspNativeGameplayDialog_reset();
    EspNativeGameplayLevelUp_reset();
    EspNativeGameplayPassword_reset();
    EspNativeGameplayStore_reset();
    gameplayState.failed = 1U;
    gameplayState.active = 0U;
    PlatformInput_setTapCallback(NULL);
    printf("[RESIDENTGAMEPLAY] FAILED reason=%s\n",
           reason != NULL ? reason : "unknown");
}

static int ensureCollisionCatalog(void) {
    EspAssetPackEntry entityDefs;
    int ok = 0;

    if (EspEntityDefTypeCatalog_isReady()) return 1;
    if (EspAssetPack_isOpen()) return 0;
    memset(&entityDefs, 0, sizeof(entityDefs));

    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    if (EspAssetPack_findEntry("/entities.db", &entityDefs) &&
        (entityDefs.flags & ESP_ASSET_PACK_FLAG_DIRECTORY) == 0U &&
        EspEntityDefTypeCatalog_buildFromPackEntry(&entityDefs)) {
        ok = 1;
    }
    EspAssetPack_close();
    return ok && EspEntityDefTypeCatalog_isReady() && !EspAssetPack_isOpen();
}

static void onGameplayTap(int16_t screenX,
                          int16_t screenY,
                          uint16_t pressure,
                          uint16_t rawX,
                          uint16_t rawY) {
    EspNativeGameplayTouchHit hit;
    EspNativeGameplayInputStatus status;
    EspNativeGameplayControlsStats feedbackStats;
    int logicalX;
    int logicalY;

    (void)pressure;
    (void)rawX;
    (void)rawY;

    if (!gameplayState.active || gameplayState.failed) return;
    if (screenX < 0 || screenY < 0) return;

    logicalX = screenX / DOOMRPG_INTEGER_SCALE;
    logicalY = screenY / DOOMRPG_INTEGER_SCALE;

    if (EspNativeGameplayPlayerDeath_isActive()) {
        ++gameplayState.taps;
        if (EspNativeGameplayPlayerDeath_isMenuReady()) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
            if (!EspNativeGameplayPlayerDeath_handlePhysicalTap(screenX,screenY)) {
#else
            if (!EspNativeGameplayPlayerDeath_handleTap(logicalX, logicalY)) {
#endif
                printf("[DEATHMENU] TAP-IGNORED tap=%u logical=%d,%d queued=no\n",
                       (unsigned int)gameplayState.taps,
                       logicalX,
                       logicalY);
            }
        }
        else {
            printf("[PLAYERDEATH] INPUT-BLOCK tap=%u logical=%d,%d owner=ST_DYING queued=no\n",
                   (unsigned int)gameplayState.taps,
                   logicalX,
                   logicalY);
        }
        return;
    }
    if (logicalX < 0 || logicalX >= DOOMRPG_LOGICAL_WIDTH ||
        logicalY < 0 || logicalY >= DOOMRPG_LOGICAL_HEIGHT) {
        return;
    }

    if (EspNativeGameplayEventChain_isWaiting()) {
        ++gameplayState.taps;
        printf("[SCRIPTWAIT] INPUT-BLOCK logical=%d,%d queued=no worldMutation=no\n",
               logicalX, logicalY);
        return;
    }

    if (EspNativeGameplayLevelUp_isActive()) {
        ++gameplayState.taps;
        if (EspNativeGameplayLevelUp_requestDismiss(logicalX, logicalY)) {
            printf("[RESIDENTGAMEPLAY] LEVELUP-TAP tap=%u logical=%d,%d dismiss=requested source=fresh-fullscreen worldAction=no feedback=none\n",
                   (unsigned int)gameplayState.taps,
                   logicalX,
                   logicalY);
        }
        else {
            printf("[RESIDENTGAMEPLAY] LEVELUP-TAP-IGNORED tap=%u logical=%d,%d reason=already-pending-or-inactive dismiss=no worldAction=no feedback=none\n",
                   (unsigned int)gameplayState.taps,
                   logicalX,
                   logicalY);
        }
        return;
    }

    /* Legacy ST_COMBAT owns input until the monster sequence reaches stage 2.
     * Do not buffer a world action behind the animation: a tap made while the
     * enemy is attacking is intentionally discarded. */
    if (EspNativeGameplayMonsterAttackVisual_isBusy() ||
        EspNativeGameplayMonsterActiveSequence_isBusy()) {
        ++gameplayState.taps;
        EspPerfGameP1_inputBlockedCombat();
        printf("[RESIDENTGAMEPLAY] COMBAT-INPUT-BLOCK tap=%u logical=%d,%d owner=monster-turn-or-attack queued=no feedback=none\n",
               (unsigned int)gameplayState.taps,
               logicalX,
               logicalY);
        return;
    }

    /*
     * EV_OPENSTORE is a modal event. Its native vendor UI owns all taps
     * directly until it closes; never classify a shop tap as world movement
     * or SELECT, and do not allocate a touch-feedback overlay.
     */
    if (EspNativeGameplayStore_isActive() ||
        EspNativeGameplayStore_closePending()) {
        int storeTap;
        ++gameplayState.taps;
        storeTap=EspNativeGameplayStore_handleTap(logicalX,logicalY);
        if (storeTap<0) {
            disableGameplay("store-touch-paint");
            return;
        }
        printf("[RESIDENTGAMEPLAY] STORE-TAP tap=%u logical=%d,%d result=%d worldAction=no queued=no\n",
               (unsigned)gameplayState.taps,logicalX,logicalY,storeTap);
        return;
    }

    /*
     * EV_PASSWORD owns its explicit 3x4 keypad. Keep raw logical taps out of
     * the normal 12-zone gameplay map, and keep the submitted modal blocked
     * until the resident service has consumed its continuation result.
     */
    if (EspNativeGameplayPassword_isActive()) {
        EspNativeGameplayPasswordTapStatus passwordStatus;

        ++gameplayState.taps;
        passwordStatus =
            EspNativeGameplayPassword_handleTap(logicalX, logicalY);
        if (passwordStatus == ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_INVALID) {
            disableGameplay("password-touch");
            return;
        }
        if (passwordStatus != ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_IGNORED) {
            printf("[RESIDENTGAMEPLAY] PASSWORD-TAP tap=%u logical=%d,%d status=%d modal=%s feedback=keypad-only\n",
                   (unsigned int)gameplayState.taps,
                   logicalX,
                   logicalY,
                   (int)passwordStatus,
                   passwordStatus == ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_SUBMITTED
                       ? "submitted"
                       : "active");
        }
        return;
    }
    if (EspNativeGameplayPassword_hasPendingCompletion()) {
        return;
    }

    /*
     * Dialog owns the whole touch surface. Apart from its visible Back card
     * (only when the original opcode allows cancellation), a tap means the same
     * semantic SELECT that the legacy HIT key used: first finish the current
     * typewriter page, then advance/page/resume on later taps. Keep this route
     * separate from the world/HUB hit map so no movement, weapon or menu action
     * can leak through while dialog is active. Deliberately skip the normal
     * zone-flash overlay here: a full-screen feedback rectangle would be noisy
     * and would consume the bounded edit owner for no gameplay value.
     */
    if (EspNativeGameplayDialog_isActive()) {
        memset(&hit, 0, sizeof(hit));
        hit.action = EspNativeGameplayDialog_tapAction(logicalX, logicalY);
        if (hit.action == ESP_NATIVE_GAMEPLAY_ACTION_NONE) return;
        hit.zone = hit.action == ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN
            ? ESP_NATIVE_GAMEPLAY_ZONE_MENU : ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
        hit.left = 0U;
        hit.top = 0U;
        hit.right = (uint8_t)(DOOMRPG_LOGICAL_WIDTH - 1);
        hit.bottom = (uint8_t)(DOOMRPG_LOGICAL_HEIGHT - 1);

        ++gameplayState.taps;
        status = EspNativeGameplayInput_route(&hit, logicalX, logicalY);
        if (status == ESP_NATIVE_GAMEPLAY_INPUT_OK) {
#if DOOMRPG_PERF_GAME_P1
            EspPerfGameP1_inputAccepted(EspNativeGameplayInput_peek()->sequence,
                                         (uint64_t)esp_timer_get_time());
#endif
            printf("[RESIDENTGAMEPLAY] QUEUE tap=%u action=%s zone=%u logical=%d,%d context=DIALOG tapDomain=owned-screen feedback=none\n",
                   (unsigned int)gameplayState.taps,
                   EspNativeGameplayInput_actionName(hit.action),
                   (unsigned int)hit.zone,
                   logicalX,
                   logicalY);
        }
        else if (status == ESP_NATIVE_GAMEPLAY_INPUT_BUSY) {
            EspPerfGameP1_inputBusy();
            printf("[RESIDENTGAMEPLAY] BUSY tap=%u action=%s context=DIALOG pending=1\n",
                   (unsigned int)gameplayState.taps,
                   EspNativeGameplayInput_actionName(hit.action));
        }
        return;
    }

    status = EspNativeGameplayInput_classify(logicalX, logicalY, &hit);
    if (status != ESP_NATIVE_GAMEPLAY_INPUT_OK) return;

    ++gameplayState.taps;
    status = EspNativeGameplayInput_route(&hit, logicalX, logicalY);
    if (status == ESP_NATIVE_GAMEPLAY_INPUT_OK) {
#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_inputAccepted(EspNativeGameplayInput_peek()->sequence,
                                     (uint64_t)esp_timer_get_time());
#endif
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        /* A camera frame is the visible acknowledgement for locomotion.
         * Never paint a journal that would force two full LCD transfers
         * before dispatch. A previously active lease follows the old path. */
        if(EspRes60Locomotion_cameraFeedback(hit.action,
                EspNativeGameplaySession_hdGameplayInventory()!=NULL &&
                EspNativeResidentGameplay_turnLampWorld() &&
                !EspNativeGameplayPresentGate_isArmed(),
                EspNativeGameplayControls_isActive())){
            printf("[RESIDENTGAMEPLAY] QUEUE tap=%u action=%s zone=%u logical=%d,%d context=WORLD feedback=camera noPrePresent=1\n",
                   (unsigned)gameplayState.taps,
                   EspNativeGameplayInput_actionName(hit.action),
                   (unsigned)hit.zone,logicalX,logicalY);
            return;
        }
#endif
        /* Replace any prior touch pixel lease before drawing a new one.
         * World input is already admitted; no time-based cooldown. */
        if (EspNativeGameplayControls_isActive() &&
            !EspNativeGameplayControls_restore(0, NULL)) {
            disableGameplay("touch-feedback-replace");
            return;
        }
        memset(&feedbackStats, 0, sizeof(feedbackStats));
        if (!EspNativeGameplayControls_begin(&hit, &feedbackStats)) {
            /* Feedback is cosmetic. The semantic input is already queued and
             * must remain serviceable even if its reversible overlay cannot be
             * represented (for example after a future larger modal target). */
            (void)EspNativeGameplayControls_restore(0, NULL);
            printf("[TOUCHFEEDBACK] SKIP tap=%u action=%s zone=%u logical=%d,%d reason=overlay-unavailable inputQueued=yes fatal=no\n",
                   (unsigned int)gameplayState.taps,
                   EspNativeGameplayInput_actionName(hit.action),
                   (unsigned int)hit.zone,
                   logicalX,
                   logicalY);
            return;
        }
        if (!Esp32PlatformVideo_present()) {
            (void)EspNativeGameplayControls_restore(0, NULL);
            disableGameplay("touch-feedback-present");
            return;
        }
        printf("[RESIDENTGAMEPLAY] QUEUE tap=%u action=%s zone=%u logical=%d,%d context=%s\n",
               (unsigned int)gameplayState.taps,
               EspNativeGameplayInput_actionName(hit.action),
               (unsigned int)hit.zone,
               logicalX,
               logicalY,
               EspNativeGameplayHub_isActive()
                   ? "HUB"
                   : (EspNativeGameplayDialog_isActive()
                          ? "DIALOG"
                          : (automapActive() ? "AUTOMAP" : "WORLD")));
        DRPG_LOGT("[TOUCHFEEDBACK] FLASH zone=%u action=%s edits=%u hold=%ums frame=%08x->%08x style=semantic-neon-double-ring+vector-glyph\n",
               (unsigned int)feedbackStats.zone,
               EspNativeGameplayInput_actionName(feedbackStats.action),
               (unsigned int)feedbackStats.edits,
               (unsigned int)ESP_NATIVE_GAMEPLAY_FEEDBACK_MS,
               (unsigned int)feedbackStats.baselineFNV,
               (unsigned int)feedbackStats.overlayFNV);
    }
    else if (status == ESP_NATIVE_GAMEPLAY_INPUT_BUSY) {
        EspPerfGameP1_inputBusy();
        printf("[RESIDENTGAMEPLAY] BUSY tap=%u action=%s pending=1\n",
               (unsigned int)gameplayState.taps,
               EspNativeGameplayInput_actionName(hit.action));
    }
}

static int renderCurrent(Render_t* render,
                         uint8_t angle,
                         const char* reason) {
    EspNativeGameplayFrameStats frame;

    /* Legacy checkFacingEntity() runs whenever a settled world view changes.
     * Keep this as derived presentation state: a failed label refresh must not
     * invalidate an otherwise healthy gameplay frame. */
    if (!EspNativeGameplayFacingLabel_refresh(
            reason != NULL ? reason : "WORLD-REDRAW")) {
        printf("[FACINGLABEL] DEFER reason=%s worldRender=continue\n",
               reason != NULL ? reason : "WORLD-REDRAW");
    }

    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(render, angle, &frame)) {
        printf("[RESIDENTGAMEPLAY] RENDER-FAILED reason=%s angle=%u\n",
               reason != NULL ? reason : "action",
               (unsigned int)angle);
        return 0;
    }

    /* Only the resident settled WORLD publisher can acknowledge that its
     * canonical image already contains the latest committed pickups. This
     * avoids linking PlayerResources into standalone compositor host tests. */
    if (frame.active == 1U && frame.finalPresented == 1U &&
        !automapActive()) {
        EspNativeGameplayPlayerResources_noteWorldPresented();
    }

    DRPG_LOGT("[RESIDENTGAMEPLAY] FRAME reason=%s angle=%u frame=%08x sprites=%u/%u walls=%u pixels=%u totalUs=%u presented=%u controls=idle-invisible\n",
           reason != NULL ? reason : "action",
           (unsigned int)frame.angle,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.spriteDraws,
           (unsigned int)frame.spritePixels,
           (unsigned int)frame.wallDraws,
           (unsigned int)frame.wallPixels,
           (unsigned int)frame.totalMicros,
           (unsigned int)frame.finalPresented);
    return 1;
}

/* Full-screen modal owners overwrite the HUD bands. Their exit must draw
 * current PlayerState + settled camera, never the HUD captured at map entry.
 * The canonical helper keeps gameplay mutation and retained HUD untouched. */
static EspNativeGameplayHudStatus repaintLiveHudAtView(
    const EspPlayerViewState* view,
    EspNativeGameplayHudStats* outStats) {
    if (view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0 || outStats == NULL) {
        return ESP_NATIVE_GAMEPLAY_HUD_UNSUPPORTED_CONTEXT;
    }
    return EspNativeGameplayHud_repaintLive(
        EspNativeGameplayHud_view(),
        EspNativeGameplayPlayerState_view(),
        (uint8_t)view->viewAngle, outStats);
}

static int renderAutomapCurrent(Render_t* render, const char* reason);
static int closeAutomap(Render_t* render, const char* reason);

static int renderActionCurrent(Render_t* render,
                               uint8_t angle,
                               const char* reason) {
    if (automapActive()) {
        return renderAutomapCurrent(render, reason);
    }
    return renderCurrent(render, angle, reason);
}

static void serviceTurn(Render_t* render,
                        const EspNativeGameplayInputState* intent) {
    EspPlayerViewState beforeView;
    EspPlayerViewState afterView;
    EspNativeGameplayTurnState beforeTurn;
    EspNativeGameplayTurnState afterTurn;
    EspNativeGameplayDispatchResult result;
    EspNativeGameplayDispatchStatus status;

    memset(&beforeView, 0, sizeof(beforeView));
    memset(&afterView, 0, sizeof(afterView));
    memset(&beforeTurn, 0, sizeof(beforeTurn));
    memset(&afterTurn, 0, sizeof(afterTurn));
    memset(&result, 0, sizeof(result));

    status = EspNativeGameplayDispatch_prepareTurn(
        intent, &beforeView, &afterView, &beforeTurn, &afterTurn, &result);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED) {
        ++gameplayState.deferred;
        printf("[RESIDENTGAMEPLAY] TURN-DEFER action=%s status=%d\n",
               EspNativeGameplayInput_actionName(intent->action), (int)status);
        return;
    }

    status = EspNativeGameplayDispatch_commitTurn(
        &beforeView, &afterView, &beforeTurn, &afterTurn, &result);
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_OK) {
        disableGameplay("turn-commit");
        return;
    }

    /*
     * One synchronous input transaction: gameplay has already committed its
     * exact cardinal pose; only the render pose visits intermediate angles.
     * Two intermediate presents add no framebuffer, no new timer owner and no
     * gameplay turn. Failures merely skip animation; the mandatory final frame
     * below retains the original rollback and error handling.
     */
    if (!automapActive()) {
        const uint8_t clockwise =
            (uint8_t)(result.angleAfter - result.angleBefore) == 64U;
        const uint8_t counterclockwise =
            (uint8_t)(result.angleAfter - result.angleBefore) == 192U;
        const int delta = clockwise ? 64 : (counterclockwise ? -64 : 0);
        uint8_t previews = 0U;
        uint8_t step;
        uint32_t previewUs = 0U;
        uint8_t previewCount=2U, denominator=3U;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
        /* P90 on CYD: each HD preview costs ~206ms. One midpoint keeps
         * a genuine rotation image without doubling that added latency. */
        if(EspNativeGameplaySession_hdGameplayInventory()){
            previewCount=1U;denominator=2U;
        }
#endif

        for (step = 1U; step <= previewCount && delta != 0; ++step) {
            EspPlayerViewState visual = afterView;
            EspNativeGameplayFrameStats intermediate;
            const int interpolated =
                ((int)result.angleBefore + (delta * (int)step) / denominator + 256) & 255;
            visual.viewAngle = interpolated;
            visual.destAngle = interpolated;
            memset(&intermediate, 0, sizeof(intermediate));
            if (!EspNativeDynamicLineRender_renderVisualPose(
                    render, &visual, (uint8_t)afterView.viewAngle,
                    &intermediate)) {
                printf("[VIEWANIM] FALLBACK mode=rotate step=%u angle=%d completed=%u finalCardinal=required gameplayStable=yes\n",
                       (unsigned int)step, interpolated,
                       (unsigned int)previews);
                break;
            }
            ++previews;
            previewUs += intermediate.totalMicros;
            printf("[VIEWANIM] FRAME mode=rotate step=%u/%u camera=%d logical=%u rendered=yes presented=%u totalUs=%u gameplayStable=yes\n",
                   (unsigned int)step,(unsigned int)previewCount, interpolated,
                   (unsigned int)afterView.viewAngle,
                   (unsigned int)intermediate.finalPresented,
                   (unsigned int)intermediate.totalMicros);
        }
        printf("[VIEWANIM] END mode=rotate from=%u to=%u intermediates=%u previewUs=%u logicalCommit=once monsterTurn=no finalCardinal=next\n",
               (unsigned int)result.angleBefore,
               (unsigned int)result.angleAfter,
               (unsigned int)previews,
               (unsigned int)previewUs);
    }

    if (!renderActionCurrent(render, (uint8_t)afterView.viewAngle, "TURN")) {
        status = EspNativeGameplayDispatch_rollbackTurn(
            &afterView, &beforeView, &afterTurn, &beforeTurn, &result);
        if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
            !renderActionCurrent(render, (uint8_t)beforeView.viewAngle,
                                 "TURN-ROLLBACK")) {
            disableGameplay("turn-render-rollback");
            return;
        }
        printf("[RESIDENTGAMEPLAY] TURN ROLLBACK action=%s angle=%d\n",
               EspNativeGameplayInput_actionName(intent->action),
               (int)beforeView.viewAngle);
        return;
    }

    ++gameplayState.turns;
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_inputCommit(intent->sequence,
                                   (uint64_t)esp_timer_get_time());
#endif
    printf("[RESIDENTGAMEPLAY] TURN n=%u seq=%u action=%s angle=%u->%u committed=yes\n",
           (unsigned int)gameplayState.turns,
           (unsigned int)result.sequence,
           EspNativeGameplayInput_actionName(intent->action),
           (unsigned int)result.angleBefore,
           (unsigned int)result.angleAfter);
}

static void serviceMove(Render_t* render,
                        const EspNativeGameplayInputState* intent) {
    EspPlayerViewState beforeView;
    EspPlayerViewState afterView;
    EspNativeGameplayMoveResult result;
    EspNativeGameplayMoveDialogIntent moveDialog;
    EspNativeGameplayDispatchStatus status;
    const uint8_t startedInAutomap = automapActive() ? 1U : 0U;

    memset(&beforeView, 0, sizeof(beforeView));
    memset(&afterView, 0, sizeof(afterView));
    memset(&result, 0, sizeof(result));
    memset(&moveDialog, 0, sizeof(moveDialog));

    status = EspNativeGameplayDispatch_prepareMove(
        intent, &beforeView, &afterView, &result);
    if (status == ESP_NATIVE_GAMEPLAY_DISPATCH_COLLISION_BLOCKED) {
        uint8_t legacyAdvance = 0U;
        if (startedInAutomap != 0U) {
            legacyAdvance =
                (uint8_t)(EspNativeGameplayMonsterTurn_requestBlockedAutomapMove(
                              intent->sequence)
                              ? 1U
                              : 0U);
        }
        ++gameplayState.blocked;
        printf("[RESIDENTGAMEPLAY] MOVE-BLOCKED n=%u seq=%u action=%s tile=%u->%u blocker=%u type=%u context=%s legacyAdvance=%s\n",
               (unsigned int)gameplayState.blocked,
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.sourceTile,
               (unsigned int)result.destTile,
               (unsigned int)result.blockerSpriteIndex,
               (unsigned int)result.blockerType,
               startedInAutomap != 0U ? "AUTOMAP" : "WORLD",
               startedInAutomap != 0U
                   ? (legacyAdvance != 0U ? "yes" : "DEFER")
                   : "no");
        return;
    }
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED) {
        ++gameplayState.deferred;
        printf("[RESIDENTGAMEPLAY] MOVE-DEFER action=%s status=%d collision=%u\n",
               EspNativeGameplayInput_actionName(intent->action),
               (int)status,
               (unsigned int)result.collisionStatus);
        return;
    }

    status = EspNativeGameplayDispatch_commitMove(&beforeView, &afterView, &result);
    if (status == ESP_NATIVE_GAMEPLAY_DISPATCH_DEFERRED) {
        ++gameplayState.deferred;
        printf("[RESIDENTGAMEPLAY] MOVE-EVENT-DEFER n=%u seq=%u action=%s tile=%u->%u worldStable=yes gameplayActive=yes\n",
               (unsigned int)gameplayState.deferred,
               (unsigned int)result.sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.sourceTile,
               (unsigned int)result.destTile);
        return;
    }
    if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_OK) {
        disableGameplay("move-commit");
        return;
    }

    /*
     * Axial movement produces a strong perspective change per image:
     * two 1/3, 2/3 previews felt like two separate forward/back steps
     * on physical CYD (~205ms before the final paint). Use a single
     * midpoint preview for FORWARD/BACK; keep two for STRAFE (hardware UX
     * already confirmed). All previews remain presentation-only.
     */
    if (startedInAutomap == 0U) {
        const uint8_t axial =
            intent->action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD ||
            intent->action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK;
        const uint8_t denominator = axial ? 2U : 3U;
        const uint8_t previewCount = axial ? 1U : 2U;
        const char* profile = axial ? "axial-midpoint" : "strafe-thirds";
        uint8_t step;
        uint8_t previews = 0U;
        uint32_t previewUs = 0U;

        for (step = 1U; step <= previewCount; ++step) {
            EspNativeGameplayFrameStats intermediate;
            const int32_t cameraX =
                beforeView.viewX + result.deltaX * (int32_t)step / denominator;
            const int32_t cameraY =
                beforeView.viewY + result.deltaY * (int32_t)step / denominator;
            memset(&intermediate, 0, sizeof(intermediate));
            if (!EspNativeDynamicLineRender_renderVisualMove(
                    render, &beforeView, &afterView, step, denominator,
                    &intermediate)) {
                printf("[VIEWANIM] FALLBACK mode=move profile=%s seq=%u step=%u/%u camera=%d,%d completed=%u finalCardinal=required gameplayStable=yes\n",
                       profile, (unsigned int)result.sequence,
                       (unsigned int)step, (unsigned int)previewCount,
                       (int)cameraX, (int)cameraY,
                       (unsigned int)previews);
                break;
            }
            ++previews;
            previewUs += intermediate.totalMicros;
            printf("[VIEWANIM] FRAME mode=move profile=%s seq=%u step=%u/%u sample=%u/%u camera=%d,%d logical=%d,%d rendered=yes presented=%u totalUs=%u gameplayStable=yes\n",
                   profile, (unsigned int)result.sequence,
                   (unsigned int)step, (unsigned int)previewCount,
                   (unsigned int)step, (unsigned int)denominator,
                   (int)cameraX, (int)cameraY,
                   (int)afterView.viewX, (int)afterView.viewY,
                   (unsigned int)intermediate.finalPresented,
                   (unsigned int)intermediate.totalMicros);
        }
        printf("[VIEWANIM] END mode=move profile=%s seq=%u tile=%u->%u from=%d,%d to=%d,%d intermediates=%u previewUs=%u logicalCommit=once turnAdvance=unchanged finalCardinal=next\n",
               profile, (unsigned int)result.sequence,
               (unsigned int)result.sourceTile,
               (unsigned int)result.destTile,
               (int)beforeView.viewX, (int)beforeView.viewY,
               (int)afterView.viewX, (int)afterView.viewY,
               (unsigned int)previews, (unsigned int)previewUs);
    }

    if (!renderActionCurrent(render, (uint8_t)afterView.viewAngle, "MOVE")) {
        status = EspNativeGameplayDispatch_rollbackMove(
            &afterView, &beforeView, &result);
        if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
            !renderActionCurrent(render, (uint8_t)beforeView.viewAngle,
                                 "MOVE-ROLLBACK")) {
            disableGameplay("move-render-rollback");
            return;
        }
        printf("[RESIDENTGAMEPLAY] MOVE ROLLBACK action=%s pos=%d,%d\n",
               EspNativeGameplayInput_actionName(intent->action),
               (int)beforeView.viewX,
               (int)beforeView.viewY);
        return;
    }

    if (EspNativeGameplayMoveEvents_hasPendingMessage(result.sequence)) {
        if (!EspNativeGameplayMoveEvents_finishPendingMessage(result.sequence)) {
            status = EspNativeGameplayDispatch_rollbackMove(
                &afterView, &beforeView, &result);
            if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
                !renderActionCurrent(render, (uint8_t)beforeView.viewAngle,
                                     "MOVE-MESSAGE-ROLLBACK")) {
                disableGameplay("move-message-finish-rollback");
                return;
            }
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] MOVE-MESSAGE-DEFER n=%u seq=%u tile=%u->%u moveRolledBack=yes gameplayActive=yes\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)result.sequence,
                   (unsigned int)result.sourceTile,
                   (unsigned int)result.destTile);
            return;
        }
    }

    if (EspNativeGameplayMoveEvents_pendingDialog(result.sequence, &moveDialog)) {
        EspNativeGameplayDialogBeginStatus dialogStatus;

        if (startedInAutomap != 0U &&
            !closeAutomap(render, "AUTOMAP-MOVE-DIALOG")) {
            status = EspNativeGameplayDispatch_rollbackMove(
                &afterView, &beforeView, &result);
            if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
                !renderAutomapCurrent(render, "MOVE-DIALOG-CLOSE-ROLLBACK")) {
                disableGameplay("move-dialog-close-rollback");
                return;
            }
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] MOVE-DIALOG-DEFER n=%u seq=%u event=%u cmd=%u opcode=%u status=automap-close-failed moveRolledBack=yes automapRestored=yes\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)result.sequence,
                   (unsigned int)moveDialog.eventIndex,
                   (unsigned int)moveDialog.commandOffset,
                   (unsigned int)moveDialog.codeId);
            return;
        }

        dialogStatus = EspNativeGameplayNotePrefix_beginDialog(
                moveDialog.eventIndex,
                moveDialog.commandOffset,
                moveDialog.runFlags);
        if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
            int rollbackPresented = 0;
            status = EspNativeGameplayDispatch_rollbackMove(
                &afterView, &beforeView, &result);
            if (status == ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK) {
                if (startedInAutomap != 0U) {
                    gameplayState.modeFlags =
                        (uint8_t)(gameplayState.modeFlags |
                                  RESIDENT_MODE_AUTOMAP);
                    rollbackPresented =
                        renderAutomapCurrent(render, "MOVE-DIALOG-ROLLBACK");
                }
                else {
                    rollbackPresented =
                        renderCurrent(render, (uint8_t)beforeView.viewAngle,
                                      "MOVE-DIALOG-ROLLBACK");
                }
            }
            if (status != ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK ||
                !rollbackPresented) {
                disableGameplay("move-dialog-open-rollback");
                return;
            }
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] MOVE-DIALOG-DEFER n=%u seq=%u event=%u cmd=%u opcode=%u status=%s moveRolledBack=yes gameplayActive=yes\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)result.sequence,
                   (unsigned int)moveDialog.eventIndex,
                   (unsigned int)moveDialog.commandOffset,
                   (unsigned int)moveDialog.codeId,
                   EspNativeGameplayDialog_beginStatusName(dialogStatus));
            return;
        }
        if (!EspNativeGameplayMoveEvents_finishPendingDialog(result.sequence)) {
            disableGameplay("move-dialog-finish-lease");
            return;
        }
        ++gameplayState.moves;
        ++gameplayState.dialogs;
        if (startedInAutomap == 0U) {
            uint16_t uncovered = 0U;
            if (!EspNativeGameplayAutomap_uncoverAt(
                    afterView.destX, afterView.destY, &uncovered)) {
                disableGameplay("automap-uncover-move-dialog");
                return;
            }
            DRPG_LOGT("[AUTOMAP] UNCOVER reason=MOVE-DIALOG tile=%u mutated=%u state=ready\n",
                   (unsigned int)result.destTile,
                   (unsigned int)uncovered);
        }
#if DOOMRPG_PERF_GAME_P1
        EspPerfGameP1_inputCommit(intent->sequence,
                                   (uint64_t)esp_timer_get_time());
#endif
        printf("[RESIDENTGAMEPLAY] MOVE-DIALOG n=%u seq=%u action=%s tile=%u->%u event=%u cmd=%u opcode=%u active=yes back=%s pauseScript=yes skipTurn=yes continuation=preflighted committed=yes\n",
               (unsigned int)gameplayState.dialogs,
               (unsigned int)result.sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.sourceTile,
               (unsigned int)result.destTile,
               (unsigned int)moveDialog.eventIndex,
               (unsigned int)moveDialog.commandOffset,
               (unsigned int)moveDialog.codeId,
               moveDialog.codeId == ESP_MAP_OPCODE_DIALOG ? "yes" : "no");
        return;
    }

    if (startedInAutomap == 0U) {
        uint16_t uncovered = 0U;
        if (!EspNativeGameplayAutomap_uncoverAt(
                afterView.destX, afterView.destY, &uncovered)) {
            disableGameplay("automap-uncover-move");
            return;
        }
        DRPG_LOGT("[AUTOMAP] UNCOVER reason=MOVE tile=%u mutated=%u state=ready\n",
               (unsigned int)result.destTile,
               (unsigned int)uncovered);
    }
    ++gameplayState.moves;
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_inputCommit(intent->sequence,
                                   (uint64_t)esp_timer_get_time());
#endif
    printf("[RESIDENTGAMEPLAY] MOVE n=%u seq=%u action=%s tile=%u->%u delta=%d,%d pos=%d,%d moveEvents=door15/16+message4+force24+enter-dialog8/26-live-other-deferred committed=yes\n",
           (unsigned int)gameplayState.moves,
           (unsigned int)result.sequence,
           EspNativeGameplayInput_actionName(intent->action),
           (unsigned int)result.sourceTile,
           (unsigned int)result.destTile,
           (int)result.deltaX,
           (int)result.deltaY,
           (int)afterView.viewX,
           (int)afterView.viewY);
}

static void serviceWeaponControl(Render_t* render,
                                 const EspNativeGameplayInputState* intent) {
    EspNativeGameplayWeaponControlResult result;
    EspNativeGameplayWeaponControlStatus status;
    EspNativeGameplayPlayerState before;
    EspNativeGameplayPlayerState after;
    const EspPlayerViewState* view;
    uint32_t fnvAfter;

    memset(&result, 0, sizeof(result));
    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    status = EspNativeGameplayWeaponControl_prepare(intent, &result);

    if (status == ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_UNCHANGED) {
        printf("[WEAPONCONTROL] UNCHANGED seq=%u action=%s weapon=%u weapons=%04x inspected=%u reason=no-other-owned-usable mutation=no turn=no\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.weaponBefore,
               (unsigned int)result.weapons,
               (unsigned int)result.inspected);
        return;
    }
    if (status != ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_PREPARED ||
        !EspNativeGameplayPlayerState_snapshot(&before)) {
        ++gameplayState.deferred;
        printf("[WEAPONCONTROL] DEFER seq=%u action=%s status=%s mutation=no turn=no\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action),
               EspNativeGameplayWeaponControl_statusName(status));
        return;
    }

    after = before;
    if (after.weapon != result.weaponBefore ||
        result.weaponAfter >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT) {
        ++gameplayState.deferred;
        printf("[WEAPONCONTROL] DEFER seq=%u action=%s reason=stale-player-state expected=%u actual=%u mutation=no turn=no\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.weaponBefore,
               (unsigned int)after.weapon);
        return;
    }
    after.weapon = result.weaponAfter;
    if (!EspNativeGameplayPlayerState_restore(&after)) {
        disableGameplay("weapon-control-commit");
        return;
    }

    view = EspPlayerView_view();
    if (view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0 ||
        !renderCurrent(render, (uint8_t)view->viewAngle, "WEAPON-CYCLE")) {
        if (!EspNativeGameplayPlayerState_restore(&before)) {
            disableGameplay("weapon-control-rollback-state");
            return;
        }
        view = EspPlayerView_view();
        if (view == NULL || view->active != 1U ||
            !renderCurrent(render, (uint8_t)view->viewAngle,
                           "WEAPON-CYCLE-ROLLBACK")) {
            disableGameplay("weapon-control-render-rollback");
            return;
        }
        printf("[WEAPONCONTROL] ROLLBACK seq=%u action=%s weapon=%u->%u playerFNV=%08x restored=yes turn=no\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action),
               (unsigned int)result.weaponBefore,
               (unsigned int)result.weaponAfter,
               (unsigned int)result.playerFNVBefore);
        return;
    }

    fnvAfter = EspNativeGameplayPlayerState_fingerprint();
    printf("[WEAPONCONTROL] COMMIT seq=%u action=%s weapon=%u->%u weapons=%04x ammoType=%u ammo=%u inspected=%u playerFNV=%08x->%08x redraw=yes turn=no rollback=closed\n",
           (unsigned int)intent->sequence,
           EspNativeGameplayInput_actionName(intent->action),
           (unsigned int)result.weaponBefore,
           (unsigned int)result.weaponAfter,
           (unsigned int)result.weapons,
           (unsigned int)result.ammoTypeAfter,
           (unsigned int)result.ammoAfter,
           (unsigned int)result.inspected,
           (unsigned int)result.playerFNVBefore,
           (unsigned int)fnvAfter);
}

static void logDeferredSelectEvent(uint16_t eventIndex) {
    uint32_t value;
    EspMapEventRef ref;
    EspMapEventDescriptor descriptor;
    uint32_t offset;

    if (!EspMapRuntime_getEvent(eventIndex, &value)) {
        printf("[ACTIONTRACE] event=%u unavailable\n",
               (unsigned int)eventIndex);
        return;
    }
    ref.index = eventIndex;
    ref.tileIndex = (uint16_t)(value & ESP_MAP_EVENT_TILE_MASK);
    ref.value = value;
    memset(&descriptor, 0, sizeof(descriptor));
    if (!EspMapEvents_describe(&ref, &descriptor)) {
        printf("[ACTIONTRACE] event=%u tile=%u describe=failed\n",
               (unsigned int)eventIndex,
               (unsigned int)ref.tileIndex);
        return;
    }

    printf("[ACTIONTRACE] event=%u tile=%u commands=%u firstGlobal=%u raw-sequence",
           (unsigned int)eventIndex,
           (unsigned int)descriptor.tileIndex,
           (unsigned int)descriptor.commandCount,
           (unsigned int)descriptor.firstCommandIndex);
    for (offset = 0U; offset < descriptor.commandCount; ++offset) {
        EspMapByteCode command;
        if (!EspMapEvents_getCommand(&descriptor, offset, &command)) {
            printf(" off%u=READFAIL", (unsigned int)offset);
            continue;
        }
        printf(" off%u=id%u/a1=%08x/a2=%08x",
               (unsigned int)offset,
               (unsigned int)command.id,
               (unsigned int)command.arg1,
               (unsigned int)command.arg2);
    }
    printf("\n");
}

#define LEGACY_REGULAR_DOOR_FLAG 0x00000004UL
#define LEGACY_SECRET_XP 5U
#define LEGACY_SECRET_SOUND 5133U
#define LEGACY_KEY_REQUIRED_SOUND 5065U

static const char* keyRequiredMessage(uint8_t keyId) {
    switch (keyId) {
    case 0U: return "Need Green Key";
    case 1U: return "Need Yellow Key";
    case 2U: return "Need Blue Key";
    case 3U: return "Need Red Key";
    default: return NULL;
    }
}

static int classifySecretDoorBatch(
    const EspNativeGameplayActionResult* result,
    uint8_t* outFoundSecret) {
    uint8_t i;

    if (outFoundSecret != NULL) *outFoundSecret = 0U;
    if (result == NULL || outFoundSecret == NULL ||
        result->doorCount == 0U ||
        result->doorCount > ESP_NATIVE_GAMEPLAY_ACTION_MAX_DOOR_COMMANDS) {
        return 0;
    }

    for (i = 0U; i < result->doorCount; ++i) {
        EspMapLine line;
        if (!EspMapRuntime_getLine(result->doors[i].lineIndex, &line)) {
            return 0;
        }
        if ((line.flags & LEGACY_REGULAR_DOOR_FLAG) == 0U) {
            *outFoundSecret = 1U;
        }
    }
    return 1;
}

static void serviceSelect(DoomRPG_t* doomRpg,
                          Render_t* render,
                          const EspNativeGameplayInputState* intent) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayActionResult result;
    EspNativeGameplayActionStatus status;
    const uint8_t startedInAutomap = automapActive() ? 1U : 0U;

    memset(&result, 0, sizeof(result));
    if (doomRpg == NULL || view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0) {
        disableGameplay("select-unsettled-view");
        return;
    }

    status = EspNativeGameplayTransition_executeSelect(intent, &result);
    printf("[ACTION] SELECT seq=%u status=%s tile=%u event=%u eligible=%u unsupported=%u\n",
           (unsigned int)intent->sequence,
           EspNativeGameplayAction_statusName(status),
           (unsigned int)result.frontTile,
           (unsigned int)result.eventIndex,
           (unsigned int)result.eligibleCount,
           (unsigned int)result.unsupportedCodeId);

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_KEY_REQUIRED) {
        const char* message = keyRequiredMessage(result.requiredKeyId);
        if (message == NULL || result.keyCheckPresent != 1U ||
            result.requiredKeyMask == 0U ||
            !EspNativeGameplayActionEngine_queueTextFeedback(
                ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_STATUS_TEXT,
                message, 0U)) {
            ++gameplayState.deferred;
            printf("[CHECKKEY] DEFER seq=%u event=%u cmd=%u keyId=%u mask=%02x reason=feedback-or-contract mutation=no\n",
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset,
                   (unsigned int)result.requiredKeyId,
                   (unsigned int)result.requiredKeyMask);
            return;
        }
        ++gameplayState.selects;
        printf("[CHECKKEY] BLOCK seq=%u event=%u cmd=%u keyId=%u mask=%02x message=\"%s\" sound=%u-deferred continuation=paused worldMutation=no removedMutation=no turnAdvance=deferred\n",
               (unsigned int)intent->sequence,
               (unsigned int)result.eventIndex,
               (unsigned int)result.commandOffset,
               (unsigned int)result.requiredKeyId,
               (unsigned int)result.requiredKeyMask,
               message,
               (unsigned int)LEGACY_KEY_REQUIRED_SOUND);
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_CHAIN_READY) {
        EspNativeGameplayDialogResumeResult chain;
        EspNativeGameplayDialogResumeStatus chainStatus;
        if ((result.codeId == 23U || result.codeId == ESP_MAP_OPCODE_GIVEMAP) && startedInAutomap &&
            !closeAutomap(render, "AUTOMAP-SELECT-SCRIPT")) {
            ++gameplayState.deferred;
            return;
        }
        memset(&chain, 0, sizeof(chain));
        chainStatus = EspNativeGameplayEventChain_execute(
            result.eventIndex,
            result.commandOffset,
            ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS,
            &chain);
        if (chainStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED) {
            ++gameplayState.selects;
            return; /* Dialog/WAIT already owns presentation and continuation. */
        }
        if (chainStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            chainStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] SELECT-CHAIN-DEFER n=%u seq=%u event=%u cmd=%u opcode=%u status=%s mutation=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset,
                   (unsigned int)result.codeId,
                   EspNativeGameplayDialog_resumeStatusName(chainStatus));
            if (result.codeId == 23U || result.codeId == ESP_MAP_OPCODE_GIVEMAP) {
                if (startedInAutomap != 0U) {
                    gameplayState.modeFlags =
                        (uint8_t)(gameplayState.modeFlags | RESIDENT_MODE_AUTOMAP);
                    if (!renderAutomapCurrent(render, "SCRIPT-BEGIN-ROLLBACK")) {
                        disableGameplay("script-begin-automap-rollback");
                    }
                }
                else if (!renderCurrent(render, (uint8_t)view->viewAngle,
                                        "SCRIPT-BEGIN-ROLLBACK")) {
                    disableGameplay("script-begin-rollback-render");
                }
            }
            return;
        }
        if (!renderActionCurrent(render, (uint8_t)view->viewAngle,
                                 "SELECT-CHAIN")) {
            if (chainStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
                chain.rollbackAvailable != 0U &&
                EspNativeGameplayEventChain_rollbackDialogResume(&chain) &&
                renderActionCurrent(render, (uint8_t)view->viewAngle,
                                    "SELECT-CHAIN-ROLLBACK")) {
                printf("[RESIDENTGAMEPLAY] SELECT-CHAIN ROLLBACK seq=%u event=%u restored=yes\n",
                       (unsigned int)intent->sequence,
                       (unsigned int)result.eventIndex);
                return;
            }
            disableGameplay("select-chain-render");
            return;
        }
        ++gameplayState.selects;
        if ((result.codeId == 23U || result.codeId == ESP_MAP_OPCODE_GIVEMAP) &&
            chainStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            !EspNativeGameplayEventChain_commit(&chain)) {
            disableGameplay("script-select-commit");
            return;
        }
        printf("[RESIDENTGAMEPLAY] SELECT-CHAIN n=%u seq=%u event=%u startCmd=%u entryOpcode=%u finalOpcode=%u mutation=%u redraw=yes rollback=closed turnAdvance=deferred\n",
               (unsigned int)gameplayState.selects,
               (unsigned int)intent->sequence,
               (unsigned int)result.eventIndex,
               (unsigned int)result.commandOffset,
               (unsigned int)result.codeId,
               (unsigned int)(chainStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                                  ? chain.codeId : 0U),
               (unsigned int)(chainStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                                  ? chain.mutated : 0U));
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_STORE_READY) {
        if (startedInAutomap != 0U &&
            !closeAutomap(render, "AUTOMAP-SELECT-STORE")) {
            ++gameplayState.deferred;
            printf("[STORE] DEFER seq=%u event=%u reason=automap-close mutation=no\n",
                   (unsigned)intent->sequence,(unsigned)result.eventIndex);
            return;
        }
        if (!EspNativeGameplayStore_begin(result.storeId,
                                          result.eventIndex,
                                          result.commandOffset)) {
            ++gameplayState.deferred;
            printf("[STORE] DEFER seq=%u event=%u vendor=%u reason=modal-open mutation=no\n",
                   (unsigned)intent->sequence,(unsigned)result.eventIndex,
                   (unsigned)result.storeId);
            if (startedInAutomap != 0U) {
                gameplayState.modeFlags=(uint8_t)(
                    gameplayState.modeFlags | RESIDENT_MODE_AUTOMAP);
                if (!renderAutomapCurrent(render,"SELECT-STORE-ROLLBACK"))
                    disableGameplay("store-automap-rollback");
            }
            return;
        }
        ++gameplayState.selects;
        printf("[RESIDENTGAMEPLAY] SELECT-STORE n=%u seq=%u event=%u cmd=%u vendor=%u active=yes pauseScript=yes skipTurn=yes mutation=no\n",
               (unsigned)gameplayState.selects,(unsigned)intent->sequence,
               (unsigned)result.eventIndex,(unsigned)result.commandOffset,
               (unsigned)result.storeId);
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_PASSWORD_READY) {
        EspNativeGameplayPasswordBeginStatus passwordStatus;

        if (startedInAutomap != 0U &&
            !closeAutomap(render, "AUTOMAP-SELECT-PASSWORD")) {
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] SELECT-PASSWORD-DEFER n=%u seq=%u event=%u cmd=%u status=automap-close-failed mutation=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset);
            return;
        }

        passwordStatus = EspNativeGameplayPassword_begin(
                result.eventIndex,
                result.commandOffset,
                ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS);
        if (passwordStatus != ESP_NATIVE_GAMEPLAY_PASSWORD_BEGIN_OK) {
            if (startedInAutomap != 0U) {
                gameplayState.modeFlags =
                    (uint8_t)(gameplayState.modeFlags | RESIDENT_MODE_AUTOMAP);
                if (!renderAutomapCurrent(render, "SELECT-PASSWORD-ROLLBACK")) {
                    disableGameplay("select-password-automap-rollback");
                    return;
                }
            }
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] SELECT-PASSWORD-DEFER n=%u seq=%u event=%u cmd=%u status=%s mutation=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset,
                   EspNativeGameplayPassword_beginStatusName(passwordStatus));
            return;
        }
        ++gameplayState.selects;
        printf("[RESIDENTGAMEPLAY] SELECT-PASSWORD select=%u seq=%u event=%u cmd=%u active=yes keypad=0-9+DEL+VALID pauseScript=yes skipTurn=yes continuation=preflighted\n",
               (unsigned int)gameplayState.selects,
               (unsigned int)intent->sequence,
               (unsigned int)result.eventIndex,
               (unsigned int)result.commandOffset);
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_DIALOG_READY) {
        EspNativeGameplayDialogBeginStatus dialogStatus;

        if (startedInAutomap != 0U &&
            !closeAutomap(render, "AUTOMAP-SELECT-DIALOG")) {
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] SELECT-DIALOG-DEFER n=%u seq=%u event=%u cmd=%u status=automap-close-failed mutation=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset);
            return;
        }

        dialogStatus = EspNativeGameplayNotePrefix_beginDialog(
                result.eventIndex,
                result.commandOffset,
                ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS);
        if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
            if (startedInAutomap != 0U) {
                gameplayState.modeFlags =
                    (uint8_t)(gameplayState.modeFlags | RESIDENT_MODE_AUTOMAP);
                if (!renderAutomapCurrent(render, "SELECT-DIALOG-ROLLBACK")) {
                    disableGameplay("select-dialog-automap-rollback");
                    return;
                }
            }
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] SELECT-DIALOG-DEFER n=%u seq=%u event=%u cmd=%u status=%s mutation=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.commandOffset,
                   EspNativeGameplayDialog_beginStatusName(dialogStatus));
            return;
        }
        ++gameplayState.selects;
        ++gameplayState.dialogs;
        printf("[RESIDENTGAMEPLAY] SELECT-DIALOG n=%u seq=%u event=%u cmd=%u active=yes pauseScript=yes skipTurn=yes continuation=preflighted worldMutation=no\n",
               (unsigned int)gameplayState.dialogs,
               (unsigned int)intent->sequence,
               (unsigned int)result.eventIndex,
               (unsigned int)result.commandOffset);
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_DOOR_OK) {
        EspNativeGameplayPlayerState playerBefore;
        EspNativeGameplayPlayerXpResult secretXp;
        Random_t randomBefore;
        uint8_t foundSecret = 0U;
        uint8_t playerCaptured = 0U;
        uint8_t secretFeedbackQueued = 0U;
        const uint8_t transitionDoor =
            EspNativeGameplayTransition_isWaitingDoor() ? 1U : 0U;

        memset(&playerBefore, 0, sizeof(playerBefore));
        memset(&secretXp, 0, sizeof(secretXp));

        if (transitionDoor == 0U &&
            !classifySecretDoorBatch(&result, &foundSecret)) {
            if (!EspNativeGameplayAction_rollbackSelect(&result)) {
                disableGameplay("select-door-secret-classify-rollback");
                return;
            }
            ++gameplayState.deferred;
            printf("[SECRET] DEFER event=%u doors=%u reason=line-classification mutation=rolled-back\n",
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.doorCount);
            return;
        }

        if (foundSecret != 0U) {
            if (!EspNativeGameplayPlayerState_snapshot(&playerBefore)) {
                if (!EspNativeGameplayAction_rollbackSelect(&result)) {
                    disableGameplay("select-door-secret-player-snapshot-rollback");
                    return;
                }
                ++gameplayState.deferred;
                printf("[SECRET] DEFER event=%u doors=%u reason=player-snapshot mutation=rolled-back\n",
                       (unsigned int)result.eventIndex,
                       (unsigned int)result.doorCount);
                return;
            }
            playerCaptured = 1U;
            randomBefore = (*EspNativeProcessRng_live());

            if (!EspNativeGameplayPlayerState_applyXp(
                    doomRpg, LEGACY_SECRET_XP, &secretXp) ||
                !EspNativeGameplayActionEngine_queueTextFeedback(
                    ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,
                    "Found Secret!", 0U)) {
                (*EspNativeProcessRng_live()) = randomBefore;
                if (!EspNativeGameplayPlayerState_restore(&playerBefore) ||
                    !EspNativeGameplayAction_rollbackSelect(&result)) {
                    disableGameplay("select-door-secret-reward-rollback");
                    return;
                }
                ++gameplayState.deferred;
                printf("[SECRET] DEFER event=%u doors=%u reason=reward-owner mutation=rolled-back\n",
                       (unsigned int)result.eventIndex,
                       (unsigned int)result.doorCount);
                return;
            }
            secretFeedbackQueued = 1U;
        }

        /* Stage only accepted 0->1 SELECT cues. The actual audio publication
         * waits for the FIRST successfully presented animation image, not the
         * full four-frame settle; no early cue on failed first frame. */
        EspNativeDoorSfx_stageSelectOpenings(&result);
        if (!renderActionCurrent(render, (uint8_t)view->viewAngle,
                                 "SELECT-DOOR")) {
            EspNativeDoorSfx_cancelSelect();
            int feedbackRestored = 1;
            int playerRestored = 1;
            int actionRestored;
            int transitionOwnerReset = 1;
            int rollbackRendered = 0;
            if (secretFeedbackQueued != 0U) {
                feedbackRestored =
                    EspNativeGameplayActionEngine_cancelQueuedFeedback(
                        ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT);
            }
            if (playerCaptured != 0U) {
                (*EspNativeProcessRng_live()) = randomBefore;
                playerRestored =
                    EspNativeGameplayPlayerState_restore(&playerBefore);
            }

            /*
             * A CHANGEMAP door is staged before this shared render. If the
             * render fails and the line/script mutation is rolled back, the
             * transition owner must be aborted as part of the same rollback;
             * otherwise waitingDoor survives with a world state that no
             * longer matches its staged door result and the exit cannot be
             * retried.
             */
            actionRestored = EspNativeGameplayAction_rollbackSelect(&result);
            if (actionRestored && transitionDoor != 0U) {
                transitionOwnerReset =
                    EspNativeGameplayTransition_abortDoor(
                        intent->sequence, result.eventIndex, result.lineIndex);
            }
            if (actionRestored && transitionOwnerReset) {
                rollbackRendered =
                    renderActionCurrent(render, (uint8_t)view->viewAngle,
                                        "SELECT-DOOR-ROLLBACK");
            }
            if (!feedbackRestored || !playerRestored || !actionRestored ||
                !transitionOwnerReset || !rollbackRendered) {
                disableGameplay("select-door-render-rollback");
                return;
            }
            printf("[RESIDENTGAMEPLAY] SELECT ROLLBACK seq=%u doors=%u firstLine=%u secret=%u xpRestored=%s rngRestored=%s transitionOwner=%s restored=yes\n",
                   (unsigned int)intent->sequence,
                   (unsigned int)result.doorCount,
                   (unsigned int)result.lineIndex,
                   (unsigned int)foundSecret,
                   foundSecret ? "yes" : "n/a",
                   foundSecret ? "yes" : "n/a",
                   transitionDoor ? "aborted" : "n/a");
            return;
        }

        ++gameplayState.selects;

        if (transitionDoor != 0U) {
            EspNativeGameplayTransitionStatus transitionStatus =
                EspNativeGameplayTransition_finishDoor(
                    intent->sequence, result.eventIndex, result.lineIndex);
            if (transitionStatus != ESP_NATIVE_GAMEPLAY_TRANSITION_WAIT_STATS &&
                transitionStatus != ESP_NATIVE_GAMEPLAY_TRANSITION_HANDOFF_READY) {
                EspNativeDoorSfx_cancelSelect();
                const int rolledBack =
                    EspNativeGameplayAction_rollbackSelect(&result);
                const int ownerReset =
                    EspNativeGameplayTransition_abortDoor(
                        intent->sequence, result.eventIndex, result.lineIndex);
                if (!rolledBack || !ownerReset ||
                    !renderActionCurrent(render, (uint8_t)view->viewAngle,
                                         "SELECT-CHANGEMAP-ROLLBACK")) {
                    disableGameplay("select-changemap-door-finish");
                    return;
                }
                ++gameplayState.deferred;
                printf("[NATIVECHANGEMAP] ROLLBACK seq=%u event=%u line=%u reason=door-finish status=%s restored=yes\n",
                       (unsigned int)intent->sequence,
                       (unsigned int)result.eventIndex,
                       (unsigned int)result.lineIndex,
                       EspNativeGameplayTransition_statusName(transitionStatus));
                return;
            }
        }

        {
            uint8_t doorIndex;
            printf("[ACTION] DOOR-BATCH event=%u count=%u status=OK",
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.doorCount);
            for (doorIndex = 0U; doorIndex < result.doorCount; ++doorIndex) {
                const EspNativeGameplayActionDoorStep* step =
                    &result.doors[doorIndex];
                printf(" [%u]line=%u/op=%u/open=%u->%u/removed=%u->%u",
                       (unsigned int)doorIndex,
                       (unsigned int)step->lineIndex,
                       (unsigned int)step->codeId,
                       (unsigned int)step->openBefore,
                       (unsigned int)step->openAfter,
                       (unsigned int)step->removedBefore,
                       (unsigned int)step->removedAfter);
            }
            printf("\n");
        }
        if (foundSecret != 0U) {
            printf("[SECRET] FOUND event=%u doors=%u xp=%u level=%u->%u levelUps=%u rngCalls=%u playerFNV=%08x->%08x message=\"Found Secret!\" sound=%u-deferred commit=yes\n",
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.doorCount,
                   (unsigned int)secretXp.xpApplied,
                   (unsigned int)secretXp.levelBefore,
                   (unsigned int)secretXp.levelAfter,
                   (unsigned int)secretXp.levelUps,
                   (unsigned int)secretXp.rngCalls,
                   (unsigned int)secretXp.stateFNVBefore,
                   (unsigned int)secretXp.stateFNVAfter,
                   (unsigned int)LEGACY_SECRET_SOUND);
        }
        if (result.keyCheckPresent != 0U) {
            printf("[CHECKKEY] PASS seq=%u event=%u keyId=%u mask=%02x continuation=door-batch doors=%u mutation=door-only\n",
                   (unsigned int)intent->sequence,
                   (unsigned int)result.eventIndex,
                   (unsigned int)result.requiredKeyId,
                   (unsigned int)result.requiredKeyMask,
                   (unsigned int)result.doorCount);
        }
        if (transitionDoor == 0U &&
            !EspNativeGameplayMonsterTurn_requestSelectDoor(intent->sequence)) {
            EspNativeDoorSfx_cancelSelect();
            disableGameplay("select-door-monster-turn-request");
            return;
        }

        /* Keep previous late commit for CLOSE and unanimated opens, but do
         * not repeat an OPEN already emitted at its first visual frame. */
        EspNativeDoorSfx_finishSelect(&result);

        printf("[RESIDENTGAMEPLAY] SELECT n=%u seq=%u doors=%u firstDoor=%u committed=yes redraw=yes collision=live animation=bounded-batch secret=%s sound=%s entityRelink=deferred turnAdvance=%s\n",
               (unsigned int)gameplayState.selects,
               (unsigned int)intent->sequence,
               (unsigned int)result.doorCount,
               (unsigned int)result.lineIndex,
               foundSecret ? "found+5xp" :
                   (transitionDoor ? "transition-no-secret" : "no"),
               foundSecret ? "5133-deferred" :
                   (transitionDoor ? "5068-transition-deferred" : "door-deferred"),
               transitionDoor ? "transition-owned" : "SELECT_DOOR-requested");
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_DOOR_LOCKED ||
        status == ESP_NATIVE_GAMEPLAY_ACTION_DOOR_ALREADY_TARGET) {
        ++gameplayState.selectRefused;
        printf("[ACTION] DOOR line=%u opcode=%u status=%s open=%u->%u locked=%u mutation=no broadFallback=deferred\n",
               (unsigned int)result.lineIndex,
               (unsigned int)result.codeId,
               EspNativeGameplayAction_statusName(status),
               (unsigned int)result.openBefore,
               (unsigned int)result.openAfter,
               (unsigned int)result.locked);
        printf("[RESIDENTGAMEPLAY] SELECT-REFUSED n=%u seq=%u status=%s worldStable=yes turnAdvance=no\n",
               (unsigned int)gameplayState.selectRefused,
               (unsigned int)intent->sequence,
               EspNativeGameplayAction_statusName(status));
        return;
    }

    if (status == ESP_NATIVE_GAMEPLAY_ACTION_NO_EVENT ||
        status == ESP_NATIVE_GAMEPLAY_ACTION_NO_ELIGIBLE ||
        status == ESP_NATIVE_GAMEPLAY_ACTION_UNSUPPORTED_EVENT ||
        status == ESP_NATIVE_GAMEPLAY_ACTION_COMPLEX_EVENT) {
        if (status == ESP_NATIVE_GAMEPLAY_ACTION_UNSUPPORTED_EVENT ||
            status == ESP_NATIVE_GAMEPLAY_ACTION_COMPLEX_EVENT) {
            logDeferredSelectEvent(result.eventIndex);
        }
        ++gameplayState.deferred;
        printf("[RESIDENTGAMEPLAY] SELECT-DEFER n=%u seq=%u status=%s unsupported=%u entity/otherSemantics=deferred mutation=no\n",
               (unsigned int)gameplayState.deferred,
               (unsigned int)intent->sequence,
               EspNativeGameplayAction_statusName(status),
               (unsigned int)result.unsupportedCodeId);
        return;
    }

    disableGameplay(EspNativeGameplayAction_statusName(status));
}

static void serviceDialogAction(Render_t* render,
                                const EspNativeGameplayInputState* intent) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeResult resume;
    EspNativeGameplayDialogInputStatus inputStatus;
    EspNativeGameplayDialogResumeStatus resumeStatus;

    memset(&close, 0, sizeof(close));
    memset(&resume, 0, sizeof(resume));
    if (render == NULL || intent == NULL || view == NULL ||
        view->active != 1U || view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0 ||
        !EspNativeGameplayDialog_isActive()) {
        disableGameplay("dialog-action-context");
        return;
    }

    inputStatus = EspNativeGameplayDialog_handleAction(intent->action, &close);
    if (inputStatus == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_INVALID) {
        disableGameplay("dialog-input");
        return;
    }
    if (inputStatus == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_IGNORED) {
        printf("[RESIDENTGAMEPLAY] DIALOG-IGNORE seq=%u action=%s active=yes\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action));
        return;
    }
    if (inputStatus == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN) {
        printf("[RESIDENTGAMEPLAY] DIALOG-INPUT seq=%u action=%s active=yes redraw=dialog-only\n",
               (unsigned int)intent->sequence,
               EspNativeGameplayInput_actionName(intent->action));
        return;
    }

    if (inputStatus == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_CANCEL) {
        if (!renderCurrent(render, (uint8_t)view->viewAngle, "DIALOG-CANCEL")) {
            disableGameplay("dialog-cancel-render");
            return;
        }
        ++gameplayState.dialogCancels;
        printf("[RESIDENTGAMEPLAY] DIALOG-CANCEL n=%u seq=%u event=%u resume=no stateMutation=no turnAdvance=no\n",
               (unsigned int)gameplayState.dialogCancels,
               (unsigned int)intent->sequence,
               (unsigned int)close.sourceEventIndex);
        return;
    }

    if (inputStatus == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_STANDALONE) {
        if (!renderCurrent(render, (uint8_t)view->viewAngle,
                           "DIALOG-STANDALONE-CLOSE")) {
            disableGameplay("dialog-standalone-close-render");
            return;
        }
        ++gameplayState.dialogResumes;
        printf("[RESIDENTGAMEPLAY] DIALOG-STANDALONE-CLOSE n=%u seq=%u event=%u resume=no stateMutation=no redraw=yes turnAdvance=no dialog=closed\n",
               (unsigned int)gameplayState.dialogResumes,
               (unsigned int)intent->sequence,
               (unsigned int)close.sourceEventIndex);
        return;
    }

    if (inputStatus != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME) {
        disableGameplay("dialog-input-status");
        return;
    }

    resumeStatus = EspNativeGameplayEventChain_resumeDialog(&close, &resume);
    if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED) {
        ++gameplayState.dialogResumes;
        return;
    }
    if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
        resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
        printf("[RESIDENTGAMEPLAY] DIALOG-RESUME-FAILED seq=%u event=%u offset=%u status=%s\n",
               (unsigned int)intent->sequence,
               (unsigned int)close.sourceEventIndex,
               (unsigned int)close.resumeCommandOffset,
               EspNativeGameplayDialog_resumeStatusName(resumeStatus));
        disableGameplay("dialog-resume");
        return;
    }

    if (!renderCurrent(render, (uint8_t)view->viewAngle, "DIALOG-RESUME")) {
        if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            resume.rollbackAvailable != 0U &&
            EspNativeGameplayEventChain_rollbackDialogResume(&resume) &&
            renderCurrent(render, (uint8_t)view->viewAngle,
                          "DIALOG-RESUME-ROLLBACK")) {
            printf("[RESIDENTGAMEPLAY] DIALOG ROLLBACK seq=%u event=%u opcode=%u restored=yes\n",
                   (unsigned int)intent->sequence,
                   (unsigned int)close.sourceEventIndex,
                   (unsigned int)resume.codeId);
            return;
        }
        disableGameplay("dialog-resume-render-rollback");
        return;
    }

    ++gameplayState.dialogResumes;
    if (!EspNativeGameplayEventChain_commit(&resume)) {
        disableGameplay("dialog-chain-commit");
        return;
    }
    printf("[RESIDENTGAMEPLAY] DIALOG-RESUME n=%u seq=%u event=%u offset=%u opcode=%u stateMutation=%u redraw=yes turnAdvance=deferred dialog=closed\n",
           (unsigned int)gameplayState.dialogResumes,
           (unsigned int)intent->sequence,
           (unsigned int)close.sourceEventIndex,
           (unsigned int)close.resumeCommandOffset,
           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                              ? resume.codeId
                              : 0U),
           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                              ? resume.mutated
                              : 0U));
}

static void servicePasswordCompletion(
    Render_t* render,
    const EspNativeGameplayPasswordCompletion* completion) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayHudStats hudStats;
    EspNativeGameplayHudStatus hudStatus;
    EspNativeGameplayDialogResumeResult resume;
    EspNativeGameplayDialogResumeStatus resumeStatus =
        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;
    EspNativeGameplayDialogBeginStatus dialogStatus =
        ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    const int resumeIntoDialog =
        completion != NULL && completion->correct != 0U &&
        completion->close.resumeHasCommand != 0U &&
        (completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG ||
         completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG_NO_BACK) &&
        completion->resumeDialogOffset != UINT8_MAX;
    const int resumeHasPrefix =
        resumeIntoDialog &&
        completion->close.resumeCommandOffset <
            completion->resumeDialogOffset;
    int feedbackQueued = 0;

    memset(&hudStats, 0, sizeof(hudStats));
    memset(&resume, 0, sizeof(resume));
    if (render == NULL || completion == NULL || completion->pending != 1U ||
        view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0) {
        disableGameplay("password-completion-context");
        return;
    }

    /*
     * The keypad is intentionally a full-screen modal and therefore overwrites
     * both 20-row HUD bands. The gameplay frame compositor preserves those bands
     * by design, so reconstruct them from the current PlayerState and settled
     * camera before any world redraw. This is presentation-only: no dirty
     * intent is consumed and no HUD/player owner is mutated.
     */
    hudStatus = repaintLiveHudAtView(view, &hudStats);
    if (hudStatus != ESP_NATIVE_GAMEPLAY_HUD_OK) {
        printf("[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE-FAILED event=%u status=%d mutation=no\n",
               (unsigned int)completion->close.sourceEventIndex,
               (int)hudStatus);
        disableGameplay("password-hud-repaint");
        return;
    }
    printf("[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE event=%u pixels=%u reads=%u bytes=%u exactSource=live-PlayerState+settled-view dirtyConsume=no\n",
           (unsigned int)completion->close.sourceEventIndex,
           (unsigned int)hudStats.pixelsWritten,
           (unsigned int)hudStats.packReads,
           (unsigned int)hudStats.bytesRead);

    if (completion->correct != 0U) {
        feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(
            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,
            "Correct code!", 0U);

        if (resumeIntoDialog) {
            if (resumeHasPrefix) {
                resumeStatus = EspNativeGameplayEventChain_executeRange(
                    completion->close.sourceEventIndex,
                    completion->close.resumeCommandOffset,
                    completion->resumeDialogOffset,
                    completion->close.runFlags,
                    &resume);
                if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
                    resumeStatus !=
                        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
                    printf("[RESIDENTGAMEPLAY] PASSWORD-PREFIX-FAILED event=%u start=%u end=%u status=%s\n",
                           (unsigned int)completion->close.sourceEventIndex,
                           (unsigned int)completion->close.resumeCommandOffset,
                           (unsigned int)completion->resumeDialogOffset,
                           EspNativeGameplayDialog_resumeStatusName(
                               resumeStatus));
                    disableGameplay("password-prefix-resume");
                    return;
                }
            }
        }
        else {
            resumeStatus =
                EspNativeGameplayEventChain_resumeDialog(&completion->close, &resume);
            if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
                resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
                printf("[RESIDENTGAMEPLAY] PASSWORD-RESUME-FAILED event=%u offset=%u status=%s\n",
                       (unsigned int)completion->close.sourceEventIndex,
                       (unsigned int)completion->close.resumeCommandOffset,
                       EspNativeGameplayDialog_resumeStatusName(resumeStatus));
                disableGameplay("password-resume");
                return;
            }
        }
    }
    else if (completion->hadInput != 0U) {
        feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(
            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,
            "Invalid code!", 0U);
    }

    if (!renderCurrent(render, (uint8_t)view->viewAngle,
                       completion->correct != 0U
                           ? "PASSWORD-CORRECT"
                           : "PASSWORD-INVALID")) {
        if (completion->correct != 0U &&
            resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            resume.rollbackAvailable != 0U &&
            EspNativeGameplayEventChain_rollbackDialogResume(&resume) &&
            renderCurrent(render, (uint8_t)view->viewAngle,
                          resumeIntoDialog
                              ? "PASSWORD-PREFIX-ROLLBACK"
                              : "PASSWORD-RESUME-ROLLBACK")) {
            printf("[RESIDENTGAMEPLAY] PASSWORD ROLLBACK event=%u opcode=%u prefix=%s restored=yes\n",
                   (unsigned int)completion->close.sourceEventIndex,
                   (unsigned int)resume.codeId,
                   resumeIntoDialog ? "yes" : "no");
            return;
        }
        disableGameplay("password-render-rollback");
        return;
    }

    if (resumeIntoDialog) {
        dialogStatus = EspNativeGameplayEventChain_beginDialogCommand(
            completion->close.sourceEventIndex,
            completion->resumeDialogOffset,
            completion->close.runFlags);
        if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
            int rollbackOk = 1;
            if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
                resume.rollbackAvailable != 0U) {
                rollbackOk =
                    EspNativeGameplayEventChain_rollbackDialogResume(&resume);
            }
            if (rollbackOk &&
                renderCurrent(render, (uint8_t)view->viewAngle,
                              "PASSWORD-DIALOG-ROLLBACK")) {
                printf("[RESIDENTGAMEPLAY] PASSWORD-DIALOG-DEFER event=%u cmd=%u opcode=%u status=%s prefixMutation=%u rollback=yes worldRedrawn=yes\n",
                       (unsigned int)completion->close.sourceEventIndex,
                       (unsigned int)completion->resumeDialogOffset,
                       (unsigned int)completion->close.resumeCodeId,
                       EspNativeGameplayDialog_beginStatusName(dialogStatus),
                       (unsigned int)resume.mutated);
                return;
            }
            disableGameplay("password-dialog-open");
            return;
        }

        if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            !EspNativeGameplayEventChain_commit(&resume)) {
            disableGameplay("password-chain-commit");
            return;
        }

        ++gameplayState.dialogs;
        printf("[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=correct continuation=%s opcode=%u cmd=%u prefixMutation=%u redraw=yes message=%s dialogActive=yes back=%s turnAdvance=deferred\n",
               (unsigned int)completion->close.sourceEventIndex,
               (unsigned int)completion->enteredLength,
               (unsigned int)completion->expectedLength,
               resumeHasPrefix ? "sync-prefix+dialog-open" : "dialog-open",
               (unsigned int)completion->close.resumeCodeId,
               (unsigned int)completion->resumeDialogOffset,
               (unsigned int)resume.mutated,
               feedbackQueued ? "queued" : "none",
               completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG
                   ? "yes" : "no");
        return;
    }

    if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
        !EspNativeGameplayEventChain_commit(&resume)) {
        disableGameplay("password-chain-commit");
        return;
    }

    printf("[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=%s continuation=%s opcode=%u mutation=%u redraw=yes message=%s turnAdvance=deferred\n",
           (unsigned int)completion->close.sourceEventIndex,
           (unsigned int)completion->enteredLength,
           (unsigned int)completion->expectedLength,
           completion->correct != 0U ? "correct" : "invalid",
           completion->correct != 0U
               ? (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                      ? "executed"
                      : "empty")
               : "blocked",
           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                              ? resume.codeId
                              : 0U),
           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK
                              ? resume.mutated
                              : 0U),
           feedbackQueued ? "queued" : "none");
}

static int publishCurrentAutomapVisibility(Render_t* render,
                                           const char* reason) {
    EspNativeBspVisibilityState* visibility;
    uint16_t linesMutated = 0U;
    uint16_t spritesMutated = 0U;
    int ok;

    if (render == NULL) return 0;
    visibility = (EspNativeBspVisibilityState*)malloc(sizeof(*visibility));
    if (visibility == NULL) {
        printf("[AUTOMAPVIS] FAILED source=automap reason=owner-allocation bytes=%u\n",
               (unsigned int)sizeof(*visibility));
        return 0;
    }
    memset(visibility, 0, sizeof(*visibility));
    ok = EspNativeBspVisibility_build(render, visibility) &&
         EspNativeBspVisibility_publishAutomap(
             visibility, &linesMutated, &spritesMutated);
    free(visibility);
    if (!ok) {
        printf("[AUTOMAPVIS] FAILED source=automap reason=%s\n",
               reason != NULL ? reason : "frame");
        return 0;
    }
    if (linesMutated != 0U || spritesMutated != 0U) {
        printf("[AUTOMAPVIS] PUBLISH source=automap reason=%s lines+=%u sprites+=%u owner=transient-no-framebuffer\n",
               reason != NULL ? reason : "frame",
               (unsigned int)linesMutated,
               (unsigned int)spritesMutated);
    }
    return 1;
}

static int renderAutomapCurrent(Render_t* render, const char* reason) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayAutomapStats stats;
    uint16_t uncovered = 0U;
    int ok = 0;

    memset(&stats, 0, sizeof(stats));
    if (view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0 ||
        !EspNativeGameplayAutomap_uncoverAt(
            view->destX, view->destY, &uncovered) ||
        !publishCurrentAutomapVisibility(render, reason)) {
        return 0;
    }

    if (EspNativeDoorAnimator_hasPendingFrames()) {
        const EspNativeDoorAnimatorView* before = EspNativeDoorAnimator_view();
        uint32_t completedBefore =
            before != NULL ? before->completedTransitions : 0U;

        if (!EspNativeDoorAnimator_validateLineState()) {
            printf("[DOORANIM] AUTOMAP lease-canceled-before-render; presenting stable state\n");
        }

        while (EspNativeDoorAnimator_hasPendingFrames()) {
            EspNativeDoorAnimationFrame animationFrame;
            memset(&animationFrame, 0, sizeof(animationFrame));
            memset(&stats, 0, sizeof(stats));
            if (!EspNativeDoorAnimator_prepareFrame(&animationFrame)) {
                EspNativeDoorAnimator_reset();
                EspNativeGameplayMoveEvents_onFrameResult(0);
                printf("[DOORANIM] AUTOMAP FAILED reason=prepare-frame\n");
                return 0;
            }
            ok = EspNativeGameplayAutomap_render(
                view->viewX, view->viewY, (uint8_t)view->viewAngle, &stats);
            if (!EspNativeDoorAnimator_finishFrame(ok)) {
                EspNativeDoorAnimator_reset();
                EspNativeGameplayMoveEvents_onFrameResult(0);
                printf("[DOORANIM] AUTOMAP FAILED reason=finish-frame\n");
                return 0;
            }
            printf("[DOORANIM] AUTOMAP-FRAME %u/%u angle=%u lines=%u geometry=%s frame=%08x render=%s\n",
                   (unsigned int)animationFrame.ordinal,
                   (unsigned int)animationFrame.totalFrames,
                   (unsigned int)view->viewAngle,
                   (unsigned int)animationFrame.activeLines,
                   animationFrame.geometryActive != 0U ? "moving" : "stable",
                   (unsigned int)stats.frameFNV1a,
                   ok ? "ok" : "failed");
            if (!ok) {
                EspNativeGameplayMoveEvents_onFrameResult(0);
                EspNativeDoorAnimator_reset();
                return 0;
            }
        }
        EspNativeGameplayMoveEvents_onFrameResult(1);
        {
            const EspNativeDoorAnimatorView* after = EspNativeDoorAnimator_view();
            uint32_t completedAfter =
                after != NULL ? after->completedTransitions : completedBefore;
            printf("[DOORANIM] AUTOMAP-COMPLETE transitions=%u frames=%u state=stable transaction=committed\n",
                   (unsigned int)(completedAfter - completedBefore),
                   (unsigned int)ESP_NATIVE_DOOR_ANIMATION_FRAMES);
        }
    }
    else {
        ok = EspNativeGameplayAutomap_render(
            view->viewX, view->viewY, (uint8_t)view->viewAngle, &stats);
        EspNativeGameplayMoveEvents_onFrameResult(ok);
        if (!ok) return 0;
    }

    printf("[RESIDENTGAMEPLAY] AUTOMAP-FRAME reason=%s uncover=%u lines=%u visited=%u player=%u,%u frame=%08x turnAdvance=semantic\n",
           reason != NULL ? reason : "AUTOMAP",
           (unsigned int)uncovered,
           (unsigned int)stats.revealedLines,
           (unsigned int)stats.visitedCells,
           (unsigned int)stats.playerX,
           (unsigned int)stats.playerY,
           (unsigned int)stats.frameFNV1a);
    return 1;
}

static int closeAutomap(Render_t* render, const char* reason) {
    const EspPlayerViewState* view = EspPlayerView_view();
    const uint8_t previousMode = gameplayState.modeFlags;
    EspNativeGameplayHudStats hudStats;

    memset(&hudStats, 0, sizeof(hudStats));
    if (!automapActive() || render == NULL || view == NULL ||
        view->active != 1U || view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0) return 0;

    /*
     * Screen ownership must change BEFORE the world render: the composed
     * frame checks automapActive() at its final presentation boundary.
     * Keeping AUTOMAP set through renderCurrent would repaint the minimap
     * over the newly restored live HUD and leave its bottom band corrupted.
     * Restore mode on any failure and attempt to re-present the map; never
     * claim a closed modal after an unsuccessful framebuffer transaction.
     */
    gameplayState.modeFlags =
        (uint8_t)(previousMode & (uint8_t)~RESIDENT_MODE_AUTOMAP);
    if (repaintLiveHudAtView(view, &hudStats) !=
            ESP_NATIVE_GAMEPLAY_HUD_OK ||
        !renderCurrent(render, (uint8_t)view->viewAngle,
                       reason != NULL ? reason : "AUTOMAP-CLOSE")) {
        gameplayState.modeFlags = previousMode;
        if (!renderAutomapCurrent(render, "CLOSE-ROLLBACK")) {
            printf("[RESIDENTGAMEPLAY] AUTOMAP-CLOSE-RECOVER-FAILED mode=automap\n");
        }
        return 0;
    }
    EspNativeGameplayAutomap_cancelDamage();
    printf("[RESIDENTGAMEPLAY] AUTOMAP-CLOSE hudPixels=%u worldRedraw=yes mode=world turnAdvance=no\n",
           (unsigned int)hudStats.pixelsWritten);
    return 1;
}

static int restoreWorldAfterHub(Render_t* render, const char* reason) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (render == NULL || view == NULL || view->active != 1U ||
        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0) {
        return 0;
    }
    return renderCurrent(render, (uint8_t)view->viewAngle, reason);
}

void EspNativeResidentGameplay_reset(void) {
    PlatformInput_setTapCallback(NULL);
    if (EspNativeGameplayControls_isActive()) {
        (void)EspNativeGameplayControls_restore(0, NULL);
    }
    EspNativeGameplayHub_reset();
    EspNativeGameplayDialog_reset();
    EspNativeGameplayLevelUp_reset();
    EspNativeGameplayPassword_reset();
    EspNativeGameplayStore_reset();
    EspNativeGameplayFacingLabel_reset();
    EspNativeGameplayControls_reset();
    EspNativeGameplayInput_reset();
    EspNativeGameplayPlayerDeath_reset();
    EspNativeSpriteRenderer_resetAmbient();
    memset(&gameplayState,0,sizeof(gameplayState));
    EspPerfGameP1_reset();
}

int EspNativeResidentGameplay_armCheckpointResume(void) {
    if (gameplayState.active != 0U || gameplayState.failed != 0U ||
        gameplayState.checkpointResumeArmed != 0U) {
        return 0;
    }
    gameplayState.checkpointResumeArmed = 1U;
    return 1;
}

int EspNativeResidentGameplay_isActive(void) {
    return gameplayState.active != 0U && gameplayState.failed == 0U;
}

int EspNativeResidentGameplay_ownsWorldPresent(void) {
    /* The initial map presenter runs before touch/turn activation. Never
     * grant this right to MENU_MAIN, SAVESLOTS, INTRO or loading screens. */
    return gameplayState.failed == 0U &&
           (gameplayState.active != 0U ||
            gameplayState.firstWorldPresentArmed != 0U);
}

/* Physical busy lamp is a presentation-only consumer of the actual combat
 * input lock. Never borrow the HUD of a full-screen modal. */
int EspNativeResidentGameplay_turnLampWorld(void) {
    return EspNativeResidentGameplay_isActive() &&
           !gameplayState.exitRequested && !automapActive() &&
           !EspNativeGameplayPlayerDeath_isActive() &&
           !EspNativeGameplayLevelUp_isActive() &&
           !EspNativeGameplayTransition_isWaitingStats() &&
           !EspNativeTransitionPresentation_isLoadingActive() &&
           !EspNativeGameplayHub_isActive() &&
           !EspNativeGameplayDialog_isActive() &&
           !EspNativeGameplayPassword_isActive() &&
           !EspNativeGameplayPassword_hasPendingCompletion() &&
           !EspNativeGameplayStore_isActive() &&
           !EspNativeGameplayStore_closePending() &&
           !EspNativeGameplaySave_mainSelectorActive() &&
           !EspNativeGameplaySave_slotSelectorActive() &&
           !EspNativeGameplayEventChain_isWaiting();
}

/* Pickup is world-visible during script WAIT, unlike the busy lamp. */
int EspNativeResidentGameplay_pickupWorldPresent(void) {
    return EspNativeResidentGameplay_ownsWorldPresent() &&
           !gameplayState.exitRequested && !automapActive() &&
           !EspNativeGameplayPlayerDeath_isActive() &&
           !EspNativeGameplayLevelUp_isActive() &&
           !EspNativeGameplayTransition_isWaitingStats() &&
           !EspNativeTransitionPresentation_isLoadingActive() &&
           !EspNativeGameplayHub_isActive() &&
           !EspNativeGameplayDialog_isActive() &&
           !EspNativeGameplayPassword_isActive() &&
           !EspNativeGameplayPassword_hasPendingCompletion() &&
           !EspNativeGameplayStore_isActive() &&
           !EspNativeGameplayStore_closePending() &&
           !EspNativeGameplaySave_mainSelectorActive() &&
           !EspNativeGameplaySave_slotSelectorActive();
}

int EspNativeResidentGameplay_turnLampBusy(void) {
    return EspNativeGameplayMonsterAttackVisual_isBusy() ||
           EspNativeGameplayMonsterActiveSequence_isBusy();
}

int EspNativeResidentGameplay_isAutomapActive(void) {
    return EspNativeResidentGameplay_isActive() && automapActive();
}

int EspNativeResidentGameplay_requestExitToMenu(void) {
    const EspNativeGameplayHubView* hub = EspNativeGameplayHub_view();
    if (!EspNativeResidentGameplay_isActive() ||
        !EspNativeGameplaySession_isActive() ||
        !EspNativeGameplaySession_canService() || EspAssetPack_isOpen() ||
        hub == NULL || !hub->active ||
        hub->page != ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM ||
        gameplayState.exitRequested) {
        return 0;
    }
    gameplayState.exitRequested = 1U;
    return 1;
}

/* The dead player cannot open HUB/SYS. Reuse the *same* outer-loop
 * teardown, but only when the native death menu actually owns input. */
int EspNativeResidentGameplay_requestExitToMenuFromDeath(void) {
    if (!EspNativeResidentGameplay_isActive() ||
        !EspNativeGameplaySession_isActive() ||
        !EspNativeGameplaySession_canService() ||
        !EspNativeGameplayPlayerDeath_isMenuReady() ||
        EspAssetPack_isOpen() || gameplayState.exitRequested) {
        return 0;
    }
    gameplayState.exitRequested = 1U;
    printf("[DEATHMENU] MAIN-EXIT queued=outer-loop saveWrite=no\n");
    return 1;
}

void EspNativeResidentGameplay_serviceMenuExit(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    uint32_t finalFNV = 0U;
    if (!gameplayState.exitRequested) return;
    gameplayState.exitRequested = 0U;

    /* Only the outer loop may call this: all composed session consumers must
     * have returned before their map/HUD/cache references are invalidated.
     * Legacy Hud/Combat objects are retired: native owners service those roles
     * and neither object belongs to the main-menu cleanup contract. */
    if (doomRpg == NULL || EspNativeRootOwners_live()->doomCanvas == NULL ||
        EspNativeRootOwners_live()->render == NULL ||
        EspNativeRootOwners_live()->menuSystem == NULL ||
        !EspNativeResidentGameplay_isActive() || EspAssetPack_isOpen()) {
        printf("[SYSEXIT] REFUSED reason=core-or-session-boundary teardown=no saveWrite=no\n");
        return;
    }

    PlatformInput_setTapCallback(NULL);
    /* Park the intro's post-exit startup service too; otherwise it could
     * recreate a session behind the newly painted menu. */
    Esp32IntroClock_park("exit-to-menu");
    EspAssetPack_mapFlashSetProgressCallback(NULL);
    EspNativeTransitionPresentation_reset();
    EspNativeGameplayPresentGate_cancel();
    EspNativeGameplaySessionCoordinator_reset();
    EspMapResidentLifecycle_resetAll();
    EspPlayerView_reset();
    EspHudRefresh_reset();
    EspPlayerFreshMap_reset();
    EspPlayerInitialTile_reset();
    EspPlayerOrientation_reset();
    EspPlayerFinishRotationTile_reset();
    EspPlayerFacing_reset();
    EspHudPostLoadClear_reset();
    EspNativeGameplayDispatch_reset();
    EspNativeGameplaySave_clearTransitionRoute();

    /* Reuse the existing native main-menu cleanup/model/painter. No implicit
     * checkpoint write, legacy menu router, or retained world underlay. */
    if (EspNativeGameplaySession_canService() ||
        !EspMapResidentLifecycle_isEmpty() || EspAssetPack_isResident() ||
        EspAssetPack_isOpen() ||
        !DoomRPG_esp32ReleaseMainMenuMemory(doomRpg) ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg) ||
        !DoomRPG_esp32MainMenuModelEnter(doomRpg, MENU_MAIN)) {
        PlatformInput_setTapCallback(NULL);
        printf("[SYSEXIT] FAILED reason=menu-boundary input=disabled saveWrite=no\n");
        return;
    }
    /* MENU-M1: after gameplay teardown, start the fresh title visit before
     * presenting the first main-menu frame, just like cold boot. */
    (void)EspEntranceMusic_prestartMenuBeforeFirstFrame();
    EspUacMenuPreview_requestRootReveal(1);
    const int painted = DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &finalFNV);
    EspUacMenuPreview_requestRootReveal(0);
    if (!painted &&
        !DoomRPG_esp32MainMenuRecover(doomRpg, "exit-to-menu-paint")) {
        PlatformInput_setTapCallback(NULL);
        printf("[SYSEXIT] FAILED reason=menu-present input=disabled saveWrite=no\n");
        return;
    }
    printf("[SYSEXIT] MENU-READY frame=%08x session=off resident=empty saveWrite=no checkpoint=unchanged\n",
           (unsigned int)DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render));
}

int EspNativeResidentGameplay_redrawAutomap(
    struct Render_s* render,
    const char* reason) {
    if (!EspNativeResidentGameplay_isAutomapActive() || render == NULL) return 0;
    return renderAutomapCurrent((Render_t*)render, reason);
}

int EspNativeResidentGameplay_exitAutomapForModal(
    struct Render_s* render,
    const char* reason) {
    if (!EspNativeResidentGameplay_isAutomapActive()) return 1;
    printf("[RESIDENTGAMEPLAY] AUTOMAP-MODAL-EXIT reason=%s ownership=world-before-modal turnAdvance=no\n",
           reason != NULL ? reason : "modal");
    return closeAutomap((Render_t*)render,
                        reason != NULL ? reason : "AUTOMAP-MODAL");
}

int EspNativeResidentGameplay_exitAutomapForDamage(
    struct Render_s* render,
    const char* reason) {
    if (!EspNativeResidentGameplay_isAutomapActive()) return 1;
    printf("[RESIDENTGAMEPLAY] AUTOMAP-DAMAGE-EXIT reason=%s legacyPlayerPain=yes\n",
           reason != NULL ? reason : "damage");
    return closeAutomap((Render_t*)render,
                        reason != NULL ? reason : "AUTOMAP-DAMAGE");
}

static void EspNativeResidentGameplay_serviceBody(struct DoomRPG_s* doomRpgBase);

/* Keep the public entrypoint before the real body for structural gate checks. */
void EspNativeResidentGameplay_service(struct DoomRPG_s* doomRpgBase) {
    EspNativeResidentGameplay_serviceBody(doomRpgBase);
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_inputDispatchDone((uint64_t)esp_timer_get_time());
#endif
}

static void EspNativeResidentGameplay_serviceBody(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    EspNativeGameplayInputState intent;
    EspNativeGameplayInputStatus inputStatus;
    EspNativeGameplayDispatchStatus dispatchStatus;
    EspNativeGameplayControlsStats feedbackStats;
    const EspNativeGameplayInputState* pending;

    if (gameplayState.failed || gameplayState.exitRequested) return;

    /* A real CHANGEMAP has finished its source-door animation and handed the
     * full 160x120 screen and the tap callback to the level-statistics owner.
     * Stop source-world input, feedback expiry, ambient redraw and any other
     * gameplay service until that one tap begins the target handoff. Neither
     * source map state nor resident allocations are reset during this pause. */
    if (EspNativeGameplayTransition_isWaitingStats()) return;

    if (!gameplayState.active) {
        const int checkpointResume =
            gameplayState.checkpointResumeArmed != 0U;
        if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL ||
            !EspNativeGameplayHud_isReady() ||
            (!EspNativeFirstFrame_isReady() && !checkpointResume
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
             && !EspNativeGameplaySession_hdGameplayInventory()
#endif
            ) ||
            (checkpointResume &&
             (!EspAssetPack_isResident() ||
              !EspAssetPack_isResidentLargeRangeEnabled() ||
              EspAssetPack_isOpen()))) {
            return;
        }
        if (!EspNativeGameplayDispatch_isReady()) {
            dispatchStatus = EspNativeGameplayDispatch_adoptView();
            if (dispatchStatus != ESP_NATIVE_GAMEPLAY_DISPATCH_OK &&
                dispatchStatus != ESP_NATIVE_GAMEPLAY_DISPATCH_ALREADY_ACTIVE) {
                printf("[RESIDENTGAMEPLAY] WAIT dispatch adopt status=%d\n",
                       (int)dispatchStatus);
                return;
            }
        }
        if (!ensureCollisionCatalog()) {
            printf("[RESIDENTGAMEPLAY] WAIT collision catalog entities.db\n");
            return;
        }

        EspNativeGameplayHub_reset();
        EspNativeGameplayDialog_reset();
        EspNativeGameplayPassword_reset();
    EspNativeGameplayStore_reset();
        EspNativeGameplayFacingLabel_reset();
        EspNativeGameplayControls_reset();
        EspNativeGameplayInput_reset();
        {
            const uint8_t resumed = gameplayState.checkpointResumeArmed;
            const EspPlayerViewState* view = EspPlayerView_view();
            uint16_t uncovered = 0U;
            if (view == NULL ||
                !EspNativeGameplayAutomap_uncoverAt(
                    view->destX, view->destY, &uncovered)) {
                printf("[RESIDENTGAMEPLAY] WAIT automap initial uncover\n");
                return;
            }
            if (!EspNativeGameplayFacingLabel_refresh("SESSION-ARM")) {
                printf("[RESIDENTGAMEPLAY] WAIT facing-label initial trace\n");
                return;
            }
            /* First-frame rendering precedes resident touch/turn activation.
             * Grant the ActionEngine compositor a narrowly scoped WORLD
             * present lease to consume the fresh facing label before the
             * first visible frame. Clear it on both success and failure; do
             * not mark gameplay active or install input before publication. */
            gameplayState.firstWorldPresentArmed = 1U;
            int presentOk;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
            if(EspNativeGameplaySession_hdGameplayInventory()){
                EspNativeGameplayFrameStats initial;
                presentOk=EspNativeGameplayFrame_renderTurn(
                    EspNativeRootOwners_live()->render,(uint8_t)view->viewAngle,&initial);
            }else
#endif
            presentOk=Esp32PlatformVideo_present();
            if (!presentOk) {
                gameplayState.firstWorldPresentArmed = 0U;
                printf("[RESIDENTGAMEPLAY] WAIT facing-label initial present\n");
                return;
            }
            gameplayState.firstWorldPresentArmed = 0U;
            gameplayState.checkpointResumeArmed = 0U;
            gameplayState.active = 1U;
            if (!EspNativeGameplayPlayerDeath_captureEntry()) {
                disableGameplay("death-sector-entry-snapshot");
                return;
            }
            EspPlayerFreshMap_beginTimer(
                (uint32_t)(esp_timer_get_time() / 1000LL));
            PlatformInput_setTapCallback(onGameplayTap);
            printf("[AUTOMAP] UNCOVER reason=SESSION-ARM mutated=%u state=ready\n",
                   (unsigned int)uncovered);
            printf("\n=== Doom RPG ESP32-native resident gameplay service ===\n");
            printf("[RESIDENTGAMEPLAY] READY map=current entry=%s touch=invisible-12-zone+120ms-feedback dispatch=TURN+MOVE+SELECT_DOOR6/15/16/17+SELECT_DIALOG8/26+PASSWORD10+PASS_TURN+MENU_HUB collision=native/entityDefs=%u moveEvents=door15/16+message4+force24+enter-dialog8/26-live-other-deferred doorAnimation=regular4frame-live password=touch-keypad-0-9+DEL+VALID menu=inventory-weapon-select-no-turn SELECT-entity/other=deferred AUTOMAP=move+turn+select-live/other-actions-deferred PASS_TURN-message=topbar-live+type10/11-touch=deferred\n",
                   resumed != 0U ? "checkpoint-resume" : "fresh-first-frame",
                   (unsigned int)EspEntityDefTypeCatalog_definitionCount());
        }
        return;
    }

    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL) {
        disableGameplay("missing-render");
        return;
    }

    if (EspNativeGameplayPlayerDeath_isActive()) {
        if (!EspNativeGameplayPlayerDeath_service(doomRpg)) {
            disableGameplay("player-death-service");
        }
        return;
    }

    if (EspNativeGameplayStore_closePending()) {
        const EspPlayerViewState* storeView = EspPlayerView_view();
        EspNativeGameplayHudStats storeHudStats;
        /* STORE paints the entire framebuffer, not only the 3D viewport.
         * Restore both bands from the live player (including purchases)
         * before renderCurrent preserves them and presents the world. */
        memset(&storeHudStats, 0, sizeof(storeHudStats));
        if (repaintLiveHudAtView(storeView, &storeHudStats) !=
                ESP_NATIVE_GAMEPLAY_HUD_OK) {
            disableGameplay("store-close-hud-repaint");
            return;
        }
        if (!renderCurrent(EspNativeRootOwners_live()->render,
                           (uint8_t)storeView->viewAngle, "STORE-CLOSE")) {
            disableGameplay("store-close-world-render");
            return;
        }
        EspNativeGameplayStore_finishClose();
        printf("[RESIDENTGAMEPLAY] STORE-CLOSE hudRepaint=yes hudPixels=%u worldRedraw=yes turnAdvance=no hud=player-state-synced\n",
               (unsigned int)storeHudStats.pixelsWritten);
        return;
    }
    if (EspNativeGameplayStore_isActive()) return;

    if (EspNativeGameplayLevelUp_isActive()) {
        EspNativeGameplayHudStats levelHudStats;
        if (!EspNativeGameplayLevelUp_isDismissPending()) return;
        memset(&levelHudStats, 0, sizeof(levelHudStats));
        {
            const EspPlayerViewState* levelView = EspPlayerView_view();
            if (levelView == NULL || levelView->active != 1U ||
                levelView->viewAngle != levelView->destAngle ||
                repaintLiveHudAtView(levelView, &levelHudStats) !=
                    ESP_NATIVE_GAMEPLAY_HUD_OK ||
                !EspNativeGameplayLevelUp_armDismissPresent() ||
                !renderCurrent(EspNativeRootOwners_live()->render,
                               (uint8_t)levelView->viewAngle,
                               "LEVELUP-CLOSE")) {
                disableGameplay("levelup-close-render");
                return;
            }
        }
        if (!EspNativeGameplayLevelUp_finishDismiss()) {
            disableGameplay("levelup-close-owner");
            return;
        }
        printf("[RESIDENTGAMEPLAY] LEVELUP-CLOSE hudRepaint=yes hudPixels=%u worldRedraw=yes fullScreenOwner=released turnAdvance=no\n",
               (unsigned int)levelHudStats.pixelsWritten);
        return;
    }

    /* The 120ms cue is cosmetic, not a dispatch cooldown. Release its
     * bounded pixel journal before any admitted action can draw/mutate.
     * Present the restored baseline even for actions that do not redraw. */
    pending = EspNativeGameplayInput_peek();
    if (EspNativeGameplayControls_isActive()) {
        const int inputReady = pending != NULL && pending->pending != 0U;
        if (!inputReady && !EspNativeGameplayControls_isExpired()) return;
        memset(&feedbackStats, 0, sizeof(feedbackStats));
        if (!EspNativeGameplayControls_restore(1, &feedbackStats)) {
            disableGameplay("touch-feedback-restore");
            return;
        }
        DRPG_LOGT("[TOUCHFEEDBACK] RESTORE zone=%u action=%s edits=%u conflicts=%u frame=%08x->%08x baselineExact=%s newerOverlayWins=yes idle=invisible\n",
               (unsigned int)feedbackStats.zone,
               EspNativeGameplayInput_actionName(feedbackStats.action),
               (unsigned int)feedbackStats.edits,
               (unsigned int)feedbackStats.conflicts,
               (unsigned int)feedbackStats.baselineFNV,
               (unsigned int)feedbackStats.restoredFNV,
               feedbackStats.baselineFNV == feedbackStats.restoredFNV
                   ? "yes" : "no");
    }

    pending = EspNativeGameplayInput_peek();
    if (EspNativeGameplayEventChain_isWaiting()) {
        if (pending != NULL && pending->pending != 0U) {
            memset(&intent, 0, sizeof(intent));
            if (EspNativeGameplayInput_consume(&intent) != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
                disableGameplay("script-wait-pending-drop");
                return;
            }
        }
        if (!EspNativeGameplayEventChain_serviceWait(EspNativeRootOwners_live()->render))
            disableGameplay("script-wait-continuation");
        return;
    }

    /* Defensive race closure: the tap callback normally rejects combat-time
     * input, but if an IRQ queued one immediately before the visual owner armed,
     * discard it rather than replaying it after combat returns to idle. */
    if (EspNativeGameplayMonsterAttackVisual_isBusy() ||
        EspNativeGameplayMonsterActiveSequence_isBusy()) {
        if (pending != NULL && pending->pending != 0U) {
            memset(&intent, 0, sizeof(intent));
            inputStatus = EspNativeGameplayInput_consume(&intent);
            if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
                disableGameplay("combat-input-discard");
                return;
            }
            printf("[RESIDENTGAMEPLAY] COMBAT-PENDING-DROP seq=%u action=%s owner=monster-turn-or-attack queued=no turnAdvance=no\n",
                   (unsigned int)intent.sequence,
                   EspNativeGameplayInput_actionName(intent.action));
        }
        return;
    }

    if ((EspNativeGameplayHub_isActive() &&
         (EspNativeGameplayDialog_isActive() ||
          EspNativeGameplayPassword_isActive() ||
          EspNativeGameplayPassword_hasPendingCompletion() ||
          automapActive())) ||
        (automapActive() &&
         (EspNativeGameplayDialog_isActive() ||
          EspNativeGameplayPassword_isActive() ||
          EspNativeGameplayPassword_hasPendingCompletion())) ||
        (EspNativeGameplayDialog_isActive() &&
         (EspNativeGameplayPassword_isActive() ||
          EspNativeGameplayPassword_hasPendingCompletion()))) {
        disableGameplay("modal-overlap");
        return;
    }

    if (EspNativeGameplayPassword_hasPendingCompletion()) {
        EspNativeGameplayPasswordCompletion completion;
        memset(&completion, 0, sizeof(completion));
        if (!EspNativeGameplayPassword_takeCompletion(&completion)) {
            disableGameplay("password-completion-consume");
            return;
        }
        servicePasswordCompletion(EspNativeRootOwners_live()->render, &completion);
        return;
    }
    if (EspNativeGameplayPassword_isActive()) {
        /* The password modal exclusively owns the framebuffer here. Animate
         * only its old-school block caret, without font/PAK I/O or world draw. */
        if (!EspNativeGameplayPassword_serviceCursor(
                (uint32_t)(esp_timer_get_time() / 1000LL))) {
            disableGameplay("password-caret-present");
        }
        return;
    }

    /*
     * Dialog input wins over the time-based typewriter after the 120-ms touch
     * feedback restores its exact framebuffer baseline. This preserves the
     * semantic state visible when the player tapped SELECT instead of letting
     * the typewriter advance first and accidentally turn a fast-forward into a
     * close/resume. With no pending input the typewriter continues normally.
     */
    if (EspNativeGameplayDialog_isActive()) {
        if (pending != NULL && pending->pending != 0U) {
            memset(&intent, 0, sizeof(intent));
            inputStatus = EspNativeGameplayInput_consume(&intent);
            if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
                disableGameplay("dialog-input-consume");
                return;
            }
            ++gameplayState.actions;
            if (intent.action == ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN) {
                printf("[RESIDENTGAMEPLAY] DIALOG-IGNORE seq=%u action=PASS_TURN reason=legacy-key14-not-dialog-select\n",
                       (unsigned int)intent.sequence);
                return;
            }
            serviceDialogAction(EspNativeRootOwners_live()->render, &intent);
            return;
        }
        if (!EspNativeGameplayDialog_tick()) {
            disableGameplay("dialog-tick");
        }
        return;
    }

    if (automapActive()) {
        /* Timer-driven repaint of the owned 160x120 map only. This is UI
         * presentation, not a player turn or a world/BSP mutation. */
        if (EspNativeGameplayAutomap_damageRedrawDue() &&
            !EspNativeGameplayPresentGate_isArmed() &&
            !EspNativeGameplayControls_isActive() &&
            !EspAssetPack_isOpen()) {
            const EspPlayerViewState* v = EspPlayerView_view();
            EspNativeGameplayAutomapStats fxStats;
            memset(&fxStats, 0, sizeof(fxStats));
            if (v == NULL || v->active != 1U ||
                v->viewAngle != v->destAngle ||
                (v->viewAngle & 63) != 0 ||
                !EspNativeGameplayAutomap_render(
                    v->viewX, v->viewY, (uint8_t)v->viewAngle, &fxStats)) {
                printf("[AUTOMAPDAMAGE] DEFER reason=map-render-failed gameplay=unchanged\n");
            }
        }
        if (pending == NULL || pending->pending == 0U) return;
        memset(&intent, 0, sizeof(intent));
        inputStatus = EspNativeGameplayInput_consume(&intent);
        if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
            disableGameplay("automap-input-consume");
            return;
        }
        ++gameplayState.actions;

        switch (intent.action) {
        case ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP:
            if (!closeAutomap(EspNativeRootOwners_live()->render, "AUTOMAP-CLOSE")) {
                disableGameplay("automap-close-render");
            }
            return;

        case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
        case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:
            serviceTurn(EspNativeRootOwners_live()->render, &intent);
            return;

        case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
        case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
        case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
        case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
            serviceMove(EspNativeRootOwners_live()->render, &intent);
            return;

        case ESP_NATIVE_GAMEPLAY_ACTION_SELECT:
            serviceSelect(doomRpg, EspNativeRootOwners_live()->render, &intent);
            return;

        case ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN: {
            /*
             * Automap is a presentation owner, not a frozen-world pause.
             * Run the SAME native tile-touch + one monster-turn producer as
             * world PASS_TURN, without closing the full-screen map.
             */
            const EspNativeGameplayPassTurnStatus passStatus =
                EspNativeGameplayPassTurn_execute(doomRpg, &intent);
            printf("[RESIDENTGAMEPLAY] AUTOMAP-PASS seq=%u status=%u turn=%s map=retained\n",
                   (unsigned int)intent.sequence,
                   (unsigned int)passStatus,
                   passStatus == ESP_NATIVE_GAMEPLAY_PASS_TURN_OK
                       ? "requested-or-lethal"
                       : "not-requested");
            if (passStatus != ESP_NATIVE_GAMEPLAY_PASS_TURN_OK)
                ++gameplayState.deferred;
            return;
        }

        default:
            printf("[RESIDENTGAMEPLAY] AUTOMAP-IGNORE seq=%u action=%s phase=move+turn+select+pass-live otherLegacyActions=deferred mutation=no turnAdvance=no\n",
                   (unsigned int)intent.sequence,
                   EspNativeGameplayInput_actionName(intent.action));
            return;
        }
    }

    /* HUB owns the input domain while active. No world action is allowed to
     * fall through this branch, including PASS_TURN, SELECT or weapon cycling. */
    if (EspNativeGameplayHub_isActive()) {
        EspNativeGameplayHubStatus hubStatus;
        if (pending == NULL || pending->pending == 0U) return;
        memset(&intent, 0, sizeof(intent));
        inputStatus = EspNativeGameplayInput_consume(&intent);
        if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
            disableGameplay("hub-input-consume");
            return;
        }
        ++gameplayState.actions;
        hubStatus = EspNativeGameplayHub_handleAction(intent.action);
        if (hubStatus == ESP_NATIVE_GAMEPLAY_HUB_ITEM_USED) {
            /* PlayerState/inventory are committed; HUB has closed and restored
             * the HUD. The original Player_useItem advances exactly one turn. */
            const int turnRequested =
                EspNativeGameplayMonsterTurn_requestPassTurn(intent.sequence);
            if (!restoreWorldAfterHub(EspNativeRootOwners_live()->render, "HUB-ITEM")) {
                disableGameplay("hub-item-world-render");
                return;
            }
            printf("[RESIDENTGAMEPLAY] HUB-ITEM seq=%u action=SELECT worldRedraw=yes consumed=one turnAdvance=%s sound=deferred\n",
                   (unsigned int)intent.sequence,
                   turnRequested ? "PASS_TURN-requested" : "DEFER-busy");
            if (!turnRequested) {
                ++gameplayState.deferred;
            }
            return;
        }
        if (hubStatus == ESP_NATIVE_GAMEPLAY_HUB_CLOSED) {
            if (!restoreWorldAfterHub(EspNativeRootOwners_live()->render, "HUB-CLOSE")) {
                disableGameplay("hub-close-world-render");
                return;
            }
            printf("[RESIDENTGAMEPLAY] HUB-CLOSE seq=%u action=%s worldRedraw=yes closeMutation=no retainedPlayerMutation=weapon-only-possible turnAdvance=no packClosed=yes\n",
                   (unsigned int)intent.sequence,
                   EspNativeGameplayInput_actionName(intent.action));
            return;
        }
        if (hubStatus == ESP_NATIVE_GAMEPLAY_HUB_REDRAWN ||
            hubStatus == ESP_NATIVE_GAMEPLAY_HUB_IGNORED ||
            hubStatus == ESP_NATIVE_GAMEPLAY_HUB_OK) {
            printf("[RESIDENTGAMEPLAY] HUB-INPUT seq=%u action=%s status=%s worldDispatch=blocked turnAdvance=no\n",
                   (unsigned int)intent.sequence,
                   EspNativeGameplayInput_actionName(intent.action),
                   EspNativeGameplayHub_statusName(hubStatus));
            return;
        }

        ++gameplayState.deferred;
        EspNativeGameplayHub_reset();
        if (!restoreWorldAfterHub(EspNativeRootOwners_live()->render, "HUB-RECOVER")) {
            disableGameplay("hub-error-world-render");
            return;
        }
        printf("[RESIDENTGAMEPLAY] HUB-RECOVER n=%u seq=%u action=%s status=%s hubClosed=yes worldRedraw=yes recoveryMutation=no retainedPlayerMutation=weapon-only-possible turnAdvance=no\n",
               (unsigned int)gameplayState.deferred,
               (unsigned int)intent.sequence,
               EspNativeGameplayInput_actionName(intent.action),
               EspNativeGameplayHub_statusName(hubStatus));
        return;
    }

    if (pending == NULL || pending->pending == 0U) {
        const uint32_t nowMs=(uint32_t)(esp_timer_get_time()/1000LL);
        /* The pickup has already committed its resource/world transaction.
         * While tapping, ordinary MOVE renders cover it for free; only an
         * actually idle WORLD view needs one cosmetic catch-up redraw. */
        if (!EspNativeGameplayControls_isActive() &&
            !EspNativeGameplayPresentGate_isArmed() &&
            !EspAssetPack_isOpen() &&
            EspNativeGameplayPlayerResources_redrawDue(nowMs)) {
            (void)EspNativeGameplayPlayerResources_flushIdle(doomRpg, nowMs);
            return;
        }
        if (!EspNativeGameplayControls_isActive() &&
            !EspNativeGameplayPresentGate_isArmed() &&
            !EspAssetPack_isOpen() &&
            EspNativeSpriteRenderer_ambientDue(nowMs)) {
            const EspPlayerViewState* v=EspPlayerView_view();
            if (v && v->active==1U &&
                v->viewX==v->destX && v->viewY==v->destY &&
                v->viewAngle==v->destAngle) {
                EspNativeGameplayFrameStats frame;
                const Random_t rngBefore=(*EspNativeProcessRng_live());
                int painted=EspNativeDynamicLineRender_renderAmbient(
                    EspNativeRootOwners_live()->render,&frame);
                int rngExact=memcmp(&rngBefore,EspNativeProcessRng_live(),
                                    sizeof(rngBefore))==0;
                if (!painted || !frame.finalPresented || !rngExact) {
                    if (!rngExact) (*EspNativeProcessRng_live())=rngBefore;
                    EspNativeSpriteRenderer_suspendAmbient();
                    printf("[AMBIENT] FAIL painted=%d presented=%u rngExact=%d suspended=yes\n",
                           painted,(unsigned int)frame.finalPresented,rngExact);
                } else {
                    DRPG_LOGD("[AMBIENT] FRAME fnv=%08x sprites=%u us=%u turn=no rngExact=yes\n",
                              (unsigned int)frame.frameAfterFNV,
                              (unsigned int)frame.spriteDraws,
                              (unsigned int)frame.totalMicros);
                }
            }
        }
        return;
    }

    memset(&intent, 0, sizeof(intent));
    inputStatus = EspNativeGameplayInput_consume(&intent);
    if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK) {
        disableGameplay("input-consume");
        return;
    }
    ++gameplayState.actions;

    switch (intent.action) {
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:
        serviceTurn(EspNativeRootOwners_live()->render, &intent);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
        serviceMove(EspNativeRootOwners_live()->render, &intent);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_SELECT:
        serviceSelect(doomRpg, EspNativeRootOwners_live()->render, &intent);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN:
        (void)EspNativeGameplayPassTurn_execute(doomRpg, &intent);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON:
    case ESP_NATIVE_GAMEPLAY_ACTION_PREV_WEAPON:
        serviceWeaponControl(EspNativeRootOwners_live()->render, &intent);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP:
        EspNativeGameplayAutomap_cancelDamage();
        gameplayState.modeFlags =
            (uint8_t)(gameplayState.modeFlags | RESIDENT_MODE_AUTOMAP);
        if (!renderAutomapCurrent(EspNativeRootOwners_live()->render, "OPEN")) {
            gameplayState.modeFlags =
                (uint8_t)(gameplayState.modeFlags &
                          (uint8_t)~RESIDENT_MODE_AUTOMAP);
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] AUTOMAP-OPEN-DEFER n=%u seq=%u mutation=visit-only-possible turnAdvance=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent.sequence);
            return;
        }
        printf("[RESIDENTGAMEPLAY] AUTOMAP-OPEN seq=%u mode=view-only worldDispatch=blocked turnAdvance=no fullScreen=yes\n",
               (unsigned int)intent.sequence);
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN:
    case ESP_NATIVE_GAMEPLAY_ACTION_WEAPON_MENU: {
        const int weaponPanel =
            intent.action == ESP_NATIVE_GAMEPLAY_ACTION_WEAPON_MENU;
        EspNativeGameplayHubStatus hubStatus =
            weaponPanel ? EspNativeGameplayHub_openWeapons()
                        : EspNativeGameplayHub_open();
        if (hubStatus == ESP_NATIVE_GAMEPLAY_HUB_OK) {
            printf("[RESIDENTGAMEPLAY] HUB-OPEN seq=%u page=%s source=%s openMutation=no turnAdvance=no worldDispatch=blocked packClosed=yes\n",
                   (unsigned int)intent.sequence,
                   weaponPanel ? "weapons" : "inventory",
                   weaponPanel ? "hud-ammo-compass" : "top-menu");
        }
        else {
            ++gameplayState.deferred;
            printf("[RESIDENTGAMEPLAY] HUB-OPEN-DEFER n=%u seq=%u status=%s mutation=no turnAdvance=no\n",
                   (unsigned int)gameplayState.deferred,
                   (unsigned int)intent.sequence,
                   EspNativeGameplayHub_statusName(hubStatus));
        }
        break;
    }

    default:
        ++gameplayState.deferred;
        printf("[RESIDENTGAMEPLAY] DEFER n=%u action=%s id=%u semantic-not-enabled\n",
               (unsigned int)gameplayState.deferred,
               EspNativeGameplayInput_actionName(intent.action),
               (unsigned int)intent.action);
        break;
    }
}
