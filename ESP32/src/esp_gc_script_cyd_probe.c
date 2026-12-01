/* Test-only hardware scenario. No production BSS, no save file IO. */
#if defined(DOOMRPG_GC_SCRIPT_TEST)
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "DoomRPG.h"
#include "Render.h"
#include "esp_asset_pack.h"
#include "esp_map_events.h"
#include "esp_map_script_state.h"
#include "esp_map_state.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_automap_state.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_select.h"
#include "esp_native_gameplay_store.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_facing_label.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_root_state.h"
#include "esp_player_view_state.h"
#include "platform_touch_events.h"
#include "platform_video_c_bridge.h"

enum { DOCTOR = 1, STORE = 0, JUNCTION = 9 };
static EspNativeGameplayPlayerState originalPlayer;
static EspMapScriptStateSnapshot originalScript, beforeScript, afterScript;
static Random_t originalRng;
static uint32_t world[4];
static uint8_t phase, captured, passes, terminal;

static int snapshotWorld(uint32_t out[4]) {
    const EspMapStateView* map = EspMapState_view();
    const EspMapLineStateView* lines = EspMapLineState_view();
    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();
    const EspMapAutomapStateView* automap = EspMapAutomapState_view();
    if (!map || !lines || !sprites || !automap) return 0;
    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;
    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;
    return 1;
}

static int invariants(void) {
    uint32_t now[4];
    Render_t* render = EspNativeRootOwners_live()->render;
    return render && !render->shapeData && !render->mediaTexels &&
           Esp32PlatformVideo_framebufferSizeBytes() == 38400U &&
           !EspAssetPack_isOpen() && !EspNativeGameplayDialog_isActive() &&
           !EspNativeGameplayStore_isActive() &&
           !EspNativeGameplayStore_closePending() &&
           memcmp(&originalRng, EspNativeProcessRng_live(), sizeof(originalRng)) == 0 &&
           snapshotWorld(now) && memcmp(now, world, sizeof(now)) == 0;
}

static int paint(void) {
    EspNativeGameplayFrameStats stats;
    const EspPlayerViewState* v = EspPlayerView_view();
    Render_t* render = EspNativeRootOwners_live()->render;
    if (!v || !render || v->viewAngle != v->destAngle ||
        !EspNativeGameplayFacingLabel_refresh("GC-SCRIPT-TEST")) return 0;
    memset(&stats, 0, sizeof(stats));
    return EspNativeGameplayFrame_renderTurn(render, (uint8_t)v->viewAngle, &stats) &&
           stats.finalPresented == 1U;
}

static int playerEquals(const EspNativeGameplayPlayerState* expected) {
    EspNativeGameplayPlayerState actual;
    return EspNativeGameplayPlayerState_snapshot(&actual) &&
           memcmp(expected, &actual, sizeof(actual)) == 0;
}

static int scriptEquals(const EspMapScriptStateSnapshot* expected) {
    return EspMapScriptState_snapshot(&afterScript) &&
           memcmp(expected, &afterScript, sizeof(afterScript)) == 0;
}

static int doctor(uint8_t offset, uint8_t nextState, int heal, int rollback) {
    EspNativeGameplayPlayerState before, expected;
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogInputStatus input;
    uint32_t audioBefore = EspNativeAudioIntent_count();
    unsigned clicks = 0U;
    if (!EspNativeGameplayPlayerState_snapshot(&before) ||
        !EspMapScriptState_snapshot(&beforeScript)) return 0;
    expected = before;
    if (heal) expected.param1 = (before.param1 & 0xffffff00U) |
                                  ((before.param1 >> 8U) & 255U);
    if (EspNativeGameplayNotePrefix_beginDialog(DOCTOR, offset,
            ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS) !=
            ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK || !playerEquals(&before) ||
        !scriptEquals(&beforeScript)) return 0;
    do {
        memset(&close, 0, sizeof(close));
        input = EspNativeGameplayDialog_handleAction(
            ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);
        if (++clicks > 200U) return 0;
    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||
        close.sourceEventIndex != DOCTOR || close.sourceCommandOffset != offset ||
        !playerEquals(&before) || !scriptEquals(&beforeScript)) return 0;

    memset(&result, 0, sizeof(result));
    if (EspNativeGameplayEventChain_resumeDialog(&close, &result) !=
            ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK) return 0;
    /* Event 1 is the high nibble of the first packed state byte. No remove
     * flags are set in this source event. Compare ALL other script bytes. */
    {
        uint8_t old = beforeScript.storage[0];
        beforeScript.storage[0] = (uint8_t)((old & 15U) | (nextState << 4U));
        int exact = playerEquals(&expected) && scriptEquals(&beforeScript);
        beforeScript.storage[0] = old;
        if (!exact || EspNativeAudioIntent_count() != audioBefore) {
            (void)EspNativeGameplayEventChain_rollbackDialogResume(&result);
            return 0;
        }
    }
    if (rollback) {
        return EspNativeGameplayEventChain_rollbackDialogResume(&result) &&
               playerEquals(&before) && scriptEquals(&beforeScript) &&
               EspNativeAudioIntent_count() == audioBefore && invariants();
    }
    if (!paint() || !EspNativeGameplayEventChain_commit(&result)) return 0;
    beforeScript.storage[0] = (uint8_t)((beforeScript.storage[0] & 15U) | (nextState << 4U));
    if (!playerEquals(&expected) || !scriptEquals(&beforeScript) || !invariants() ||
        EspNativeAudioIntent_count() != audioBefore + (heal ? 1U : 0U)) return 0;
    if (heal) {
        const EspNativeAudioIntent* sound = EspNativeAudioIntent_last();
        if (!sound || sound->resourceId != 5134U || sound->priority != 3U ||
            sound->flags != 0U) return 0;
    }
    printf("[GC-SCRIPT-TEST] DETAIL doctor offset=%u hp=%u->%u/%u state=%u audioDelta=%u rng=exact\n",
           (unsigned)offset, (unsigned)(before.param1 & 255U),
           (unsigned)(expected.param1 & 255U), (unsigned)((before.param1 >> 8U) & 255U),
           (unsigned)nextState, (unsigned)(EspNativeAudioIntent_count() - audioBefore));
    return 1;
}

static int storeCase(void) {
    EspMapEventRef ref;
    EspMapEventDescriptor descriptor;
    EspMapByteCode command;
    EspNativeGameplayPlayerState player;
    uint32_t audio = EspNativeAudioIntent_count();
    if (!EspMapEvents_findByTile(527U, &ref) || ref.index != STORE ||
        !EspMapEvents_describe(&ref, &descriptor) || descriptor.commandCount != 1U ||
        !EspMapEvents_getCommand(&descriptor, 0U, &command) ||
        command.id != 33U || command.arg1 != 0U || command.arg2 != 0x100U ||
        !EspNativeGameplayPlayerState_snapshot(&player) ||
        !EspMapScriptState_snapshot(&beforeScript) ||
        !EspNativeGameplayStore_begin((uint8_t)command.arg1, STORE, 0U) ||
        EspNativeGameplayStore_handleTap(80, 60) != 1 ||
        EspNativeGameplayStore_handleTap(60, 110) != 2) return 0;
    EspNativeGameplayStore_finishClose();
    return paint() && playerEquals(&player) && scriptEquals(&beforeScript) &&
           EspNativeAudioIntent_count() == audio && invariants();
}

static int finish(int ok, const char* reason) {
    int restored = 0;
    EspNativeGameplayDialog_reset();
    EspNativeGameplayStore_reset();
    EspNativeGameplayEventChain_reset();
    if (captured) {
        restored = EspNativeGameplayPlayerState_restore(&originalPlayer) &&
                   EspMapScriptState_restore(&originalScript) &&
                   playerEquals(&originalPlayer) && scriptEquals(&originalScript) &&
                   invariants();
    }
    terminal = 1U;
    printf("[GC-SCRIPT-TEST] %s reason=%s restored=%s\n",
           ok && restored ? "PASS" : "FAIL", reason, restored ? "yes" : "no");
    printf("[GC-SCRIPT-TEST] SUMMARY %s cases=%u/7 map=9 saveFileIO=none rngTable=checked input=parked reboot-required\n",
           ok && restored ? "PASS" : "FAIL", (unsigned)passes);
    return 1;
}

int EspGcScriptTest_service(void) {
    static const char* names[] = {"rollback-injured","commit-injured",
        "dialog-state1","dialog-state2","dialog-state3","heal-at-full","store"};
    const EspPlayerViewState* view;
    int ok = 0;
    if (terminal) return 1;
    if (!EspNativeResidentGameplay_isActive()) return 0;
    PlatformInput_setTapCallback(NULL);
    if (phase == 0U) {
        const EspMapRuntimeView* runtime = EspMapRuntime_view();
        EspMapEventRef ref;
        EspNativeGameplayPlayerState injured;
        view = EspPlayerView_view();
        printf("[GC-SCRIPT-TEST] BEGIN profile=explicit loadedMap=%u requiredMap=9 saveFileIO=none\n",
               view ? (unsigned)view->targetMapId : 0U);
        if (!view || view->targetMapId != JUNCTION || !runtime ||
            runtime->sourceCrc32 != 0x4a2c5800U || runtime->eventCount != 66U ||
            runtime->byteCodeCount != 319U || !EspMapEvents_findByTile(558U, &ref) ||
            ref.index != DOCTOR || !EspNativeGameplayPlayerState_snapshot(&originalPlayer) ||
            !EspMapScriptState_snapshot(&originalScript) || !snapshotWorld(world))
            return finish(0, "load-Junction-checkpoint");
        originalRng = *EspNativeProcessRng_live();
        captured = 1U;
        injured = originalPlayer;
        {
            uint8_t max = (uint8_t)(injured.param1 >> 8U);
            if (max < 2U) return finish(0, "invalid-max-health");
            injured.param1 = (injured.param1 & 0xffffff00U) | (max > 12U ? max - 12U : 1U);
        }
        if (!EspNativeGameplayPlayerState_restore(&injured) ||
            !EspMapScriptState_setEventState(DOCTOR, 0U) || !invariants())
            return finish(0, "seed");
        phase = 1U;
        return 1;
    }
    printf("[GC-SCRIPT-TEST] CASE %s\n", names[phase-1U]);
    switch (phase) {
    case 1: ok = doctor(0,1,1,1); break;
    case 2: ok = doctor(0,1,1,0); break;
    case 3: ok = doctor(5,2,0,0); break;
    case 4: ok = doctor(7,3,0,0); break;
    case 5: ok = doctor(9,0,0,0); break;
    case 6: ok = doctor(0,1,1,0); break;
    case 7: ok = storeCase(); break;
    default: return finish(0, "phase");
    }
    if (!ok) return finish(0, names[phase-1U]);
    ++passes;
    printf("[GC-SCRIPT-TEST] PASS %s\n", names[phase-1U]);
    if (++phase == 8U) return finish(1, "seven-cases-plus-original-snapshot-restore");
    return 1;
}
#endif
