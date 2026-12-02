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
#include <esp_timer.h>
#include "esp_audio_entrance_music.h"
#include "esp_bsp_reader.h"
#include "esp_map_catalog.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_status_message.h"
#include "esp_hud_refresh_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "esp_player_spawn_state.h"
#include "esp_player_fresh_map_state.h"
#include "esp_player_initial_tile.h"
#include "esp_player_orientation_state.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_facing_state.h"
#include "esp_script_pose.h"
#include "esp_map_event_filter.h"
#include "esp_native_dynamic_line_render.h"

enum { DOCTOR = 1, STORE = 0, JUNCTION = 9 };
static EspNativeGameplayPlayerState originalPlayer;
static EspMapScriptStateSnapshot originalScript, beforeScript, afterScript;
static Random_t originalRng;
static uint32_t world[4];
static uint8_t phase, captured, passes, terminal;
static uint8_t p2Active, p2Case, p2Stage, p2Map;
static uint32_t p2WaitStart, p2Audio;
static uint8_t p3eActive, p3eMapIndex, p3eStage;
static uint16_t p3eCursor, p3eRaw, p3eFrames, p3eTargets, p3eReplaced, p3eChanged;
static uint32_t p3eStarted;
static uint16_t p3eTotalRaw, p3eTotalDest, p3eTotalTargets;
/* Only diagnostic BSS: cumulative FIFO audit at the new map boundary. */
static EspNativeAudioIntentStats p3fAudioBefore;
static uint32_t p3fAudioStart;
static uint16_t p2NoteBefore;
static EspNativeGameplayPlayerState p2Expected;
static EspBspInventory p2Inventory;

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


/* Explicit diagnostic-only map bootstrap. Reuse production resident/spawn/
 * session owners without running an exit event, SAVE route or filesystem write.
 * Yield to the real coordinator until it activates the newly configured map. */
static uint32_t probeMs(void) { return (uint32_t)(esp_timer_get_time() / 1000LL); }

static void resetProbeSession(void) {
    EspNativeGameplaySessionCoordinator_reset();
    EspMapResidentLifecycle_resetAll();
}

/* P3h: actual Reactor header entry. Original PAK event 4, tile 229:
 * both fresh tile dispatches select only global83 (FORCEMESSAGE, empty
 * string 2). They clear the status fallback; no script/world mutation.
 * Check the real durable owners, never synthesize pending-bit completion. */
static int p3hValidateReactor(const EspPlayerSpawnState* spawn,
                              const uint32_t before[4]) {
    const EspPlayerInitialTileState* entry=EspPlayerInitialTile_view();
    const EspPlayerFinishRotationTileState* rotation=EspPlayerFinishRotationTile_view();
    const EspPlayerViewState* view=EspPlayerView_view();
    const EspPlayerFacingState* facing=EspPlayerFacing_view();
    const EspMapStatusMessageState* status=EspNativeGameplayStatusMessage_view();
    EspMapEventRef ref;
    EspMapEventDescriptor desc;
    EspMapByteCode code;
    uint32_t after[4];
    uint8_t state=255U;
    if (spawn->targetMapId!=12U || spawn->tileIndex!=229U ||
        spawn->angle!=192U || spawn->overrideUsed ||
        spawn->spawnSource!=ESP_PLAYER_SPAWN_SOURCE_HEADER ||
        !entry || !rotation || !view || !facing || !status ||
        !EspHudPostLoadClear_isReady() ||
        entry->tileIndex!=229U || rotation->tileIndex!=229U ||
        !entry->eventFound || !rotation->eventFound ||
        entry->eventIndex!=4U || rotation->eventIndex!=4U ||
        entry->inputFlags!=0x4000040fUL || rotation->inputFlags!=0x40000400UL ||
        entry->eligibleCommands!=1U || entry->executedCommands!=1U ||
        rotation->eligibleCommands!=1U || rotation->executedCommands!=1U ||
        entry->removedCommands || rotation->removedCommands ||
        entry->eventBlocked || rotation->eventBlocked ||
        view->tileEnterPending || view->facingRefreshPending ||
        view->playerSetupPending || view->hudRefreshPending ||
        view->viewX!=352 || view->viewY!=480 || view->viewAngle!=192 ||
        view->destX!=352 || view->destY!=480 || view->destAngle!=192 ||
        facing->targetMapId!=12U || EspMapStatusMessage_isActive(status) ||
        !EspMapEvents_findByTile(229U,&ref) || ref.index!=4U ||
        !EspMapEvents_describe(&ref,&desc) || desc.firstCommandIndex!=82U ||
        desc.commandCount!=3U || !EspMapEvents_getCommand(&desc,1U,&code) ||
        code.id!=24U || code.arg1!=2U || code.arg2!=0xe0000000UL ||
        !EspMapScriptState_getEventState(4U,&state) || state!=0U ||
        !snapshotWorld(after) || memcmp(before,after,sizeof(after)) ||
        !scriptEquals(&beforeScript) || EspAssetPack_isOpen()) return 0;
    printf("[GC-SCRIPT-P3H] ENTRY PASS map=12 tile=229 angle=192 event=4 global=83 initial=1 rotation=1 flags=4000040f/40000400 string=2 empty=yes state=0 script=exact world=exact facing=real hudClear=real override=no\n");
    return 1;
}

/* P3g: real Sector7 original initial tile, not a bypass or synthetic event.
 * Independent source identities from the PAK, plus public render projection
 * and checkpoint owner shape. No SD SAVE is issued by the test. */
static int p3gValidateSector7(uint32_t linkedBefore) {
    static const uint16_t sprites[]={307,318,346,319,331,308,320,321,333,343,330,281};
    static const uint8_t replacements[]={17,18,19,17,19,17,18,17,19,17,18,17};
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    const EspPlayerInitialTileState* entry=EspPlayerInitialTile_view();
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    EspMapSpriteTopologyMonsterSnapshot checkpoint;
    EspMapEventRef ref;
    EspMapEventDescriptor desc;
    uint8_t eventState=0U;
    unsigned i, markerCount=0U;
    if (!top || !entry || !runtime || runtime->arenaFNV1a!=0xcec370ddU ||
        entry->tileIndex!=764U || entry->eventIndex!=53U ||
        entry->eligibleCommands!=14U || entry->executedCommands!=14U ||
        entry->removedCommands || linkedBefore<12U ||
        top->linkedCount!=linkedBefore-12U ||
        !EspMapScriptState_getEventState(53U,&eventState) || eventState!=1U ||
        !EspMapEvents_findByTile(764U,&ref) || ref.index!=53U ||
        !EspMapEvents_describe(&ref,&desc) || desc.firstCommandIndex!=219U ||
        desc.commandCount!=17U ||
        !EspMapSpriteTopology_snapshotMonsters(&checkpoint)) return 0;
    for (i=0U;i<12U;++i) {
        EspMapSprite sprite;
        EspMapByteCode code;
        uint8_t type,subtype,visual;
        uint16_t state,order;
        if (!EspMapEvents_getCommand(&desc,3U+i,&code) ||
            code.id!=34U || (code.arg1>>13U)!=replacements[i] ||
            !EspMapRuntime_getMapSprite(sprites[i],&sprite) ||
            !EspMapSpriteTopology_getEntity(sprites[i],&type,&subtype,&state,&order) ||
            !EspMapSpriteTopology_getVisualState(sprites[i],&visual) ||
            type!=2U || subtype!=0U || order || visual!=2U ||
            (state & ESP_MAP_SPRITE_TOPOLOGY_LINKED) ||
            (state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=(code.arg1&1023U) ||
            (state>>ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT)!=(unsigned)(replacements[i]-16U) ||
            sprite.info!=(0x80000400UL|replacements[i])) return 0;
        printf("[GC-SCRIPT-P3G] CORPSE PASS event=53 offset=%u global=%u sprite=%u tile=%u graphic=%u info=%08lx link=%04x order=0 visual=2\n",
               3U+i,222U+i,(unsigned)sprites[i],(unsigned)(state&1023U),
               (unsigned)replacements[i],(unsigned long)sprite.info,(unsigned)state);
    }
    for (i=0U;i<checkpoint.count;++i)
        if (checkpoint.records[i].linkState & ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)
            ++markerCount;
    if (markerCount!=12U || checkpoint.count!=85U) return 0;
    printf("[GC-SCRIPT-P3G] SPAWN PASS map=8 event=53 executed=14 corpse=12 state=0->1 linked=%lu->%lu topology=%08lx checkpointMarkers=12 checkpointBytes=%u saveFileIO=none\n",
           (unsigned long)linkedBefore,(unsigned long)top->linkedCount,
           (unsigned long)top->stateFNV1a,(unsigned)sizeof(checkpoint));
    return 1;
}

static int p2Load(uint8_t mapId, uint32_t crc, uint8_t preview) {
    const char* name = EspMapCatalog_nameForId(mapId);
    EspMapResidentSnapshot resident;
    EspPlayerSpawnState spawn;
    EspNativeGameplaySessionConfig config = {30,30,0,20,8,2,1,1};
    uint8_t code = 0, offset = 0;
    int inventoryOk;
    uint32_t linkedBefore=0U, reactorBefore[4];
    printf("[GC-SCRIPT-P2-CYD] LOAD map=%u source=original-PAK fresh-test-only\n", (unsigned)mapId);
    EspEntranceMusic_stopBeforeLoading();
    PlatformInput_setTapCallback(NULL);
    if (!name || !EspAssetPack_sourceProbeBegin(name)) return 0;
    inventoryOk = EspBspReader_inventoryPackEntry(name, &p2Inventory);
    EspAssetPack_sourceProbeEnd();
    if (!inventoryOk || p2Inventory.crc32 != crc ||
        p2Inventory.crc32 != p2Inventory.expectedCrc32 ||
        p2Inventory.sourceBytes != p2Inventory.consumedBytes ||
        p2Inventory.trailingBytes != 0U || EspAssetPack_isOpen()) return 0;

    resetProbeSession();
    EspPlayerView_reset();
    EspHudRefresh_reset();
    EspPlayerFreshMap_reset();
    EspPlayerInitialTile_reset();
    EspPlayerOrientation_reset();
    EspPlayerFinishRotationTile_reset();
    EspPlayerFacing_reset();
    EspHudPostLoadClear_reset();
    EspNativeGameplayDispatch_reset();
    EspNativeGameplayPlayerState_resetFresh();
    if (!EspAssetPack_mapFlashPrepare(mapId) ||
        EspMapResidentLifecycle_loadFromEmpty(name, &p2Inventory, &resident) != ESP_MAP_RESIDENT_OK) {
        printf("[GC-SCRIPT-P2-CYD] LOAD-FAIL resident map=%u\n", (unsigned)mapId);
        return 0;
    }
    if (EspPlayerSpawn_prepareInitial(mapId, &p2Inventory, 0U, 0U, &spawn) != ESP_PLAYER_SPAWN_OK ||
        EspPlayerView_applySpawn(&spawn) != ESP_PLAYER_VIEW_APPLY_OK ||
        EspHudRefresh_routePostSpawn() != ESP_HUD_REFRESH_OK ||
        EspPlayerFreshMap_route(probeMs(), 0U) != ESP_PLAYER_FRESH_MAP_OK) {
        printf("[GC-SCRIPT-P2-CYD] LOAD-FAIL header-setup map=%u\n",(unsigned)mapId);
        return 0;
    }
    if (preview && mapId==8U) {
        const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
        if (!top) return 0;
        linkedBefore=top->linkedCount;
    }
    if (preview && mapId==12U &&
        (!snapshotWorld(reactorBefore) || !EspMapScriptState_snapshot(&beforeScript)))
        return 0;
    if (EspPlayerInitialTile_route(0U,0U,&code,&offset) != ESP_PLAYER_INITIAL_TILE_OK ||
        EspPlayerOrientation_route() != ESP_PLAYER_ORIENTATION_OK ||
        EspPlayerFinishRotationTile_route(0U,0U,&code,&offset) != ESP_PLAYER_FINISH_ROTATION_TILE_OK ||
        EspPlayerFacing_route() != ESP_PLAYER_FACING_OK ||
        EspHudPostLoadClear_route() != ESP_HUD_POST_LOAD_CLEAR_OK) {
        printf("[GC-SCRIPT-P2-CYD] LOAD-FAIL spawn map=%u opcode=%u offset=%u\n",
               (unsigned)mapId,(unsigned)code,(unsigned)offset);
        return 0;
    }
    if (preview && mapId==8U) {
        if (!p3gValidateSector7(linkedBefore)) {
            printf("[GC-SCRIPT-P3G] SPAWN FAIL map=8 reason=original-entry-or-projection\n");
            return 0;
        }
    } else if (preview && mapId==12U) {
        if (!p3hValidateReactor(&spawn,reactorBefore)) {
            printf("[GC-SCRIPT-P3H] ENTRY FAIL map=12 reason=original-entry-or-owner\n");
            return 0;
        }
    } else {
        EspNativeGameplayStatusMessage_reset();
    }
    if (!EspNativeGameplayDispatch_adoptView() ||
        !EspNativeGameplaySession_configure(&config)) return 0;
    p2Map = mapId;
    EspNativeAudioIntent_getStats(&p3fAudioBefore);
    p3fAudioStart = 0U;
    captured = 0U;
    p2Stage = 1U;
    return 1;
}

/* These three original spawn views activate monsters on hardware. Let
 * the normal main-loop audio owner finish clock preflight and its first
 * sight cue before running the fast script cases. No forced SFX or SD
 * operations here. Sector5's existing reserve rejection is not waived. */
static int p3fAudioGate(uint8_t map) {
    EspNativeAudioIntentStats now;
    uint32_t elapsed;
    int ok;
    if (map!=3U && map!=10U && map!=8U) return 1;
    if (!EspNativeAudioIntent_isSoundEnabled()) {
        printf("[GC-SCRIPT-P3F] AUDIO FAIL map=%u reason=SOUND_OFF\n",(unsigned)map);
        return -1;
    }
    if (!p3fAudioStart) p3fAudioStart=probeMs();
    elapsed=probeMs()-p3fAudioStart;
    if (elapsed<4000U) return 0;
    EspNativeAudioIntent_getStats(&now);
    ok=now.consumed>p3fAudioBefore.consumed &&
       now.handoffDiscarded==p3fAudioBefore.handoffDiscarded &&
       now.audibleSfxDropped==p3fAudioBefore.audibleSfxDropped &&
       now.consumerCursorGap==p3fAudioBefore.consumerCursorGap &&
       now.queueOverflow==p3fAudioBefore.queueOverflow && !now.pending;
    printf("[GC-SCRIPT-P3F] AUDIO %s map=%u elapsed=%lu consumedDelta=%lu discardedDelta=%lu dropDelta=%lu pending=%u witness=consumer-ack-not-DAC\n",
           ok?"PASS":"FAIL",(unsigned)map,(unsigned long)elapsed,
           (unsigned long)(now.consumed-p3fAudioBefore.consumed),
           (unsigned long)(now.handoffDiscarded-p3fAudioBefore.handoffDiscarded),
           (unsigned long)(now.audibleSfxDropped-p3fAudioBefore.audibleSfxDropped),
           (unsigned)now.pending);
    return ok?1:-1;
}

typedef struct {
    const char* name;
    uint32_t crc;
    uint16_t tile, event, first, waitMs;
    uint8_t map, count, state, finalState, offset, modal, second;
    uint8_t resource, initial, finalValue, gate, refusal, note;
} P2Case;

/* resource: 0 none, 1 armor, 2 credits, 3 HP.  Seed only RAM. */
static const P2Case p2Cases[] = {
    {"sector2-intro",0xf39f0256U,461,29,67,1000,3,13,0,1,0,0,3,0,0,0,0,0,1},
    {"sector2-armor-refused",0xf39f0256U,461,29,67,0,3,13,1,1,5,0,0,1,9,9,1,1,0},
    {"sector2-armor-paid",0xf39f0256U,461,29,67,0,3,13,1,2,5,10,0,1,15,5,1,0,1},
    {"sector5-credit-refused",0x58fbefaeU,382,26,74,0,6,18,2,2,4,0,0,2,19,19,1,1,0},
    {"sector5-credit-paid",0x58fbefaeU,382,26,74,0,6,18,2,3,4,5,0,2,31,11,1,0,0},
    {"sector5-credit-grant",0x58fbefaeU,382,26,74,500,6,18,5,6,12,12,15,2,11,31,0,0,0},
    {"junction-destroyed-heal",0x04cf8f8aU,839,44,155,300,10,14,1,2,2,2,6,3,18,30,0,0,0}
};

static void p2ExpectedState(uint16_t event, uint8_t state) {
    unsigned shift = 4U * (event & 1U);
    beforeScript.storage[event >> 1U] =
        (uint8_t)((beforeScript.storage[event >> 1U] & ~(15U << shift)) | (state << shift));
}

static void p2ExpectedRemoved(uint16_t global) {
    beforeScript.storage[beforeScript.eventStateBytes + (global >> 3U)] |=
        (uint8_t)(1U << (global & 7U));
}

static void p2Resource(EspNativeGameplayPlayerState* player, uint8_t resource, uint8_t value) {
    if (resource == 1U) player->param1 = (player->param1 & 0xff00ffffU) | ((uint32_t)value << 16U);
    if (resource == 2U) player->credits = value;
    if (resource == 3U) player->param1 = (player->param1 & 0xffffff00U) | value;
}

static int p2Close(const P2Case* c, uint8_t offset, int standalone,
                   EspNativeGameplayDialogResumeStatus expected) {
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogInputStatus input;
    unsigned clicks = 0;
    do {
        memset(&close, 0, sizeof(close));
        input = EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close);
        if (++clicks > 200U) return 0;
    } while (input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    printf("[GC-SCRIPT-P2-CYD] CLOSE event=%u offset=%u input=%u expectedResume=%u packOpen=%u\n",
           (unsigned)c->event,(unsigned)offset,(unsigned)input,
           (unsigned)expected,(unsigned)EspAssetPack_isOpen());
    if (standalone) return input == ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_STANDALONE && paint();
    if (input != ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME ||
        close.sourceEventIndex != c->event || close.sourceCommandOffset != offset) return 0;
    if (EspNativeGameplayEventChain_resumeDialog(&close,&result) != expected) return 0;
    if (expected == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED)
        return EspNativeGameplayEventChain_isWaiting();
    return paint() && EspNativeGameplayEventChain_commit(&result);
}

static int p2Restore(void) {
    if (!captured) return 0;
    EspNativeGameplayDialog_reset();
    EspNativeGameplayEventChain_reset();
    EspNativeGameplayNotePrefix_reset();
    if (!EspNativeGameplayPlayerState_restore(&originalPlayer) ||
        !EspMapScriptState_restore(&originalScript) ||
        !playerEquals(&originalPlayer) || !scriptEquals(&originalScript) || !invariants()) return 0;
    captured = 0U;
    return 1;
}

extern int EspGcScriptP3_cases(uint8_t map);
extern int EspGcScriptP3_pose(uint8_t map, uint16_t tile, uint8_t angle, uint8_t loadMap);

static int p3Campaign(void) {
    static const uint8_t maps[]={7U,8U,12U};
    static const uint32_t crcs[]={0x867c5466U,0x2ab2d682U,0x982c391dU};
    unsigned i, passes=0, posePasses=0;
    int ok=1;
    printf("[GC-SCRIPT-P3-CYD] BEGIN real-BSP cursor-only no-effects no-save\n");
    EspEntranceMusic_stopBeforeLoading();
    PlatformInput_setTapCallback(NULL);
    resetProbeSession();
    EspNativeGameplayDispatch_reset();
    EspPlayerView_reset();
    for (i=0;i<sizeof(maps)/sizeof(maps[0]);++i) {
        const char* name=EspMapCatalog_nameForId(maps[i]);
        int inv, loaded;
        if (!name || !EspAssetPack_sourceProbeBegin(name)) { ok=0; break; }
        inv=EspBspReader_inventoryPackEntry(name,&p2Inventory);
        EspAssetPack_sourceProbeEnd();
        if (!inv || p2Inventory.crc32!=crcs[i] ||
            p2Inventory.crc32!=p2Inventory.expectedCrc32 ||
            p2Inventory.sourceBytes!=p2Inventory.consumedBytes ||
            p2Inventory.trailingBytes || EspAssetPack_isOpen() ||
            !EspAssetPack_mapFlashPrepare(maps[i]) ||
            !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) { ok=0; break; }
        loaded=EspMapRuntime_loadPackEntry(name,&p2Inventory);
        EspAssetPack_close();
        if (!loaded || !EspMapScriptState_buildFromRuntime() ||
            !EspGcScriptP3_cases(maps[i]) || EspAssetPack_isOpen()) { ok=0; break; }
        ++passes;
        if (maps[i]!=7U) {
            if (!EspGcScriptP3_pose(maps[i],p2Inventory.spawnIndex,p2Inventory.spawnDirection,
                                    p2Inventory.loadMapId)) { ok=0; break; }
            ++posePasses;
        }
        EspMapScriptState_reset();
        EspMapRuntime_reset();
    }
    EspMapScriptState_reset();
    EspMapRuntime_reset();
    if (EspAssetPack_isOpen()) { EspAssetPack_close(); ok=0; }
    printf("[GC-SCRIPT-P3-CYD] SUMMARY %s maps=%u/3 cases=cursor-only effects=not-dispatched saveFileIO=none input=parked reboot-required\n",
           ok&&passes==3U?"PASS":"FAIL",passes);
    printf("[GC-SCRIPT-P3D] SUMMARY %s maps=%u/2 pose=real effects=arrival-deferred saveFileIO=none\n",
           ok&&posePasses==2U?"PASS":"FAIL",posePasses);
    EspNativeGameplayDispatch_reset();
    EspPlayerView_reset();
    return ok&&passes==3U&&posePasses==2U;
}

/* P3e: actual resident session, real LCD preview, no destination effects.
 * A later script owner must decide when to publish arrival/touch/turn.
 * Never route GOTO through ordinary MOVE, or manufacture a source EXIT. */
static int p3eArrival(const EspScriptPoseTransaction* tx,
                      uint16_t* eventIndex, unsigned* eligible, uint8_t* gate) {
    EspMapEventRef ref;
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan plan;
    uint8_t flags, state;
    unsigned off;
    const uint16_t tile = (uint16_t)(((uint32_t)tx->afterView.viewY >> 6U)*32U +
                                    ((uint32_t)tx->afterView.viewX >> 6U));
    const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();
    *eventIndex = UINT16_MAX; *eligible = 0U; *gate = 0U;
    uint16_t expected=UINT16_MAX;
    /* Independent target witnesses from the original PAK census (P3a). */
    switch (tx->operand) {
    case 0x00800109U: expected=0U; break;
    case 0x00801c07U: expected=65U; break;
    case 0x00800115U: expected=1U; break;
    case 0x00401510U: expected=30U; break;
    case 0x00401d1eU: expected=37U; break;
    case 0x00400518U: expected=2U; break;
    default: break;
    }
    if (!player || tx->intent.arrivalRunFlags !=
        (tx->afterView.targetMapId==8U?0x8000040fU:0x1000040fU) ||
        !EspMapState_getTileFlags(tile, &flags)) return 0;
    *gate = (flags & ESP_MAP_TILE_EVENTS) != 0U;
    if (!EspMapEvents_findByTile(tile, &ref)) return !*gate && expected==UINT16_MAX;
    *eventIndex = ref.index;
    if (ref.index!=expected) return 0;
    if (!*gate) return 1;
    if (!EspMapEvents_describe(&ref,&descriptor) ||
        !EspMapScriptState_getEventState(ref.index,&state) ||
        !EspMapEventFilter_prepare(&descriptor,state,0U,tx->intent.arrivalRunFlags,
                                   player->keys,&plan)) return 0;
    for (off=0;off<descriptor.commandCount;++off) {
        EspMapEventCommandFilterResult filtered;
        uint8_t removed;
        if (!EspMapScriptState_isCommandRemoved(descriptor.firstCommandIndex+off,&removed) ||
            !EspMapEventFilter_evaluate(&descriptor,&plan,off,removed,&filtered)) return 0;
        if (filtered.decision==ESP_MAP_EVENT_COMMAND_ELIGIBLE) ++*eligible;
    }
    return 1;
}

static int p3ePaint(uint32_t* viewport) {
    EspNativeGameplayFrameStats stats;
    Render_t* render=EspNativeRootOwners_live()->render;
    if (!render || !EspNativeDynamicLineRender_renderAmbient(render,&stats) ||
        !stats.active || !stats.finalPresented || !stats.viewportAfterSpritesFNV ||
        !stats.frameAfterFNV || EspAssetPack_isOpen()) return 0;
    *viewport=stats.viewportAfterSpritesFNV;
    return 1;
}

static int p3eSame(const EspPlayerViewState* view,
                   const EspNativeGameplayTurnState* turn) {
    return EspPlayerView_view() && EspNativeGameplayDispatch_view() &&
           !memcmp(view,EspPlayerView_view(),sizeof(*view)) &&
           !memcmp(turn,EspNativeGameplayDispatch_view(),sizeof(*turn));
}

static int p3eFinish(int ok,const char* why) {
    EspEntranceMusic_stopBeforeLoading();
    PlatformInput_setTapCallback(NULL);
    resetProbeSession();
    EspNativeGameplayDispatch_reset();
    EspPlayerView_reset();
    if (EspAssetPack_isOpen()) { EspAssetPack_close(); ok=0; }
    printf("[GC-SCRIPT-P3E] SUMMARY %s maps=%u/2 reason=%s cursor=%u raw=%u destinations=%u targetEvents=%u presentations=%u currentRaw=%u currentDestinations=%u realLCD=preview fixture=sector7-live-entry/reactor-live-entry arrival=classified-only saveFileIO=none input=parked reboot-required\n",
           ok?"PASS":"FAIL",(unsigned)p3eMapIndex,why,(unsigned)p3eCursor,
           (unsigned)p3eTotalRaw,(unsigned)p3eTotalDest,(unsigned)p3eTotalTargets,
           (unsigned)(3U*p3eTotalDest),(unsigned)p3eRaw,(unsigned)p3eFrames);
    p3eActive=0U;
    terminal=1U;
    return 1;
}

static int p3eService(void) {
    static const uint8_t maps[]={8U,12U};
    static const uint32_t crcs[]={0x2ab2d682U,0x982c391dU};
    const uint8_t map=maps[p3eMapIndex];
    const EspMapRuntimeView* runtime;
    EspScriptPoseTransaction tx;
    EspMapByteCode bc;
    uint32_t beforeFNV,destFNV,restoredFNV,operand;
    uint16_t eventIndex,global;
    unsigned eligible;
    uint8_t gate;
    int painted,rolled;
    if (p3eStage==0U) {
        printf("[GC-SCRIPT-P3E] LOAD map=%u mode=original-live-entry\n",(unsigned)map);
        if (!p2Load(map,crcs[p3eMapIndex],1U)) return p3eFinish(0,"map-bootstrap");
        p3eStarted=probeMs();
        p3eStage=1U;
        return 1;
    }
    if (p3eStage==1U) {
        if (EspNativeGameplaySession_hasFailed() || !EspNativeGameplaySession_canService() ||
            probeMs()-p3eStarted>20000U) return p3eFinish(0,"session-prime");
        if (!EspNativeGameplaySession_isActive()) return 0;
        PlatformInput_setTapCallback(NULL);
        {
            int gateResult=p3fAudioGate(map);
            if (gateResult<0) return p3eFinish(0,"initial-audio");
            if (!gateResult) return 1;
        }
        if (!EspNativeGameplayPlayerState_snapshot(&originalPlayer) ||
            !EspMapScriptState_snapshot(&beforeScript) ||
            !snapshotWorld(world)) return p3eFinish(0,"baseline");
        originalRng=*EspNativeProcessRng_live();
        p3eCursor=p3eRaw=p3eFrames=p3eTargets=p3eReplaced=p3eChanged=0U;
        p3eStage=2U;
    }
    PlatformInput_setTapCallback(NULL);
    runtime=EspMapRuntime_view();
    if (!runtime || runtime->sourceCrc32!=crcs[p3eMapIndex] ||
        !EspNativeGameplaySession_isActive() || !invariants())
        return p3eFinish(0,"resident-invariants");
    while (p3eCursor<runtime->byteCodeCount) {
        global=p3eCursor++;
        if (!EspMapRuntime_getByteCode(global,&bc)) return p3eFinish(0,"bytecode");
        if (bc.id!=1U) continue;
        operand=bc.arg1;
        if (!EspScriptPose_begin(&tx) || !EspScriptPose_stage(&tx,operand))
            return p3eFinish(0,"pose-stage");
        ++p3eRaw;
        /* Exact adjacent original pair: the first pending destination is never
         * presented. Other operands are exercised independently, not as a
         * pretend execution of their source scripts. */
        if (map==8U && global==86U) {
            if (operand!=0x00800108U || p3eCursor!=87U ||
                !EspMapRuntime_getByteCode(p3eCursor,&bc) || bc.id!=1U ||
                bc.arg1!=0x00801c07U || !EspScriptPose_stage(&tx,bc.arg1))
                return p3eFinish(0,"adjacent-pair");
            ++p3eCursor; ++p3eRaw; ++p3eReplaced;
            operand=bc.arg1;
        }
        if (!p3eSame(&tx.beforeView,&tx.beforeTurn) ||
            !p3ePaint(&beforeFNV) || !EspScriptPose_commit(&tx))
            return p3eFinish(0,"before-or-commit");
        painted=p3eSame(&tx.afterView,&tx.afterTurn) &&
                p3eArrival(&tx,&eventIndex,&eligible,&gate) &&
                p3ePaint(&destFNV) && p3eSame(&tx.afterView,&tx.afterTurn);
        /* Always attempt pose rollback after commit, even if render failed. */
        rolled=EspScriptPose_rollback(&tx) && p3eSame(&tx.beforeView,&tx.beforeTurn);
        if (!painted || !rolled || !p3ePaint(&restoredFNV) ||
            !invariants() || !playerEquals(&originalPlayer) ||
            !scriptEquals(&beforeScript)) return p3eFinish(0,"render-arrival-rollback");
        ++p3eFrames;
        if (eventIndex!=UINT16_MAX) ++p3eTargets;
        if (beforeFNV!=destFNV) ++p3eChanged;
        /* Animated textures/sprites can change across real wall-clock frames:
         * restoration assertion is exact pose/turn/script/player + world
         * fingerprints, not an unconditional time-dependent pixel equality. */
        printf("[GC-SCRIPT-P3E] FRAME map=%u global=%u operand=%08lx tile=%u flags=%08lx event=%u gate=%u eligible=%u viewport=%08lx/%08lx/%08lx poseRollback=exact\n",
               (unsigned)map,(unsigned)global,(unsigned long)operand,
               (unsigned)(((uint32_t)tx.afterView.viewY>>6U)*32U+((uint32_t)tx.afterView.viewX>>6U)),
               (unsigned long)tx.intent.arrivalRunFlags,(unsigned)eventIndex,
               (unsigned)gate,eligible,(unsigned long)beforeFNV,
               (unsigned long)destFNV,(unsigned long)restoredFNV);
        return 1; /* one bounded case per main-loop iteration */
    }
    if (p3eRaw!=(map==8U?15U:45U) || p3eFrames!=(map==8U?14U:45U) ||
        p3eTargets!=3U || p3eReplaced!=(map==8U?1U:0U) || !p3eChanged)
        return p3eFinish(0,"census");
    printf("[GC-SCRIPT-P3E] PASS map=%u raw=%u destinations=%u replaced=%u targetEvents=%u changedViews=%u owners=exact arrival=classified-only\n",
           (unsigned)map,(unsigned)p3eRaw,(unsigned)p3eFrames,(unsigned)p3eReplaced,
           (unsigned)p3eTargets,(unsigned)p3eChanged);
    p3eTotalRaw+=p3eRaw;
    p3eTotalDest+=p3eFrames;
    p3eTotalTargets+=p3eTargets;
    ++p3eMapIndex;
    p3eStage=0U;
    if (p3eMapIndex==2U) return p3eFinish(1,"all-original-destinations");
    return 1;
}

static int p2Finish(int ok, const char* reason) {
    if (captured && !p2Restore()) ok = 0;
    /* The terminal diagnostic must not leave the empty modal from a failed
     * input paint on screen. Best effort only; never hide a failed assertion. */
    if (!ok && EspNativeGameplaySession_isActive() && !EspAssetPack_isOpen())
        printf("[GC-SCRIPT-P2-CYD] FAIL-REDRAW result=%s\n", paint() ? "world" : "failed");
    terminal = 1U;
    printf("[GC-SCRIPT-P2-CYD] SUMMARY %s cases=%u/7 reason=%s saveFileIO=none input=parked reboot-required\n",
           ok ? "PASS" : "FAIL",(unsigned)p2Case,reason);
    if (ok && p3Campaign()) p3eActive=1U;
    return 1;
}

static int p2Service(void) {
    const P2Case* c = &p2Cases[p2Case];
    const uint32_t flags = ESP_NATIVE_GAMEPLAY_SELECT_RUN_FLAGS;
    EspNativeGameplayDialogResumeResult result;
    uint16_t noteLen = 0U;
    if (p2Map != c->map) {
        if (captured && !p2Restore()) return p2Finish(0,"restore-before-map");
        if (!p2Load(c->map,c->crc,0U)) return p2Finish(0,"map-bootstrap");
        return 1;
    }
    if (p2Stage == 1U) {
        const EspMapRuntimeView* runtime;
        if (EspNativeGameplaySession_hasFailed() || !EspNativeGameplaySession_canService())
            return p2Finish(0,"session-prime");
        if (!EspNativeGameplaySession_isActive()) return 0;
        PlatformInput_setTapCallback(NULL);
        {
            int gateResult=p3fAudioGate(c->map);
            if (gateResult<0) return p2Finish(0,"initial-audio");
            if (!gateResult) return 1;
        }
        runtime = EspMapRuntime_view();
        if (!runtime || runtime->sourceCrc32 != c->crc ||
            !EspNativeGameplayPlayerState_snapshot(&originalPlayer) ||
            !EspMapScriptState_snapshot(&originalScript) || !snapshotWorld(world))
            return p2Finish(0,"map-capture");
        originalRng = *EspNativeProcessRng_live();
        captured = 1U;
        p2Stage = 0U;
    }
    PlatformInput_setTapCallback(NULL);
    if (p2Stage == 0U) {
        EspMapEventRef ref;
        EspMapEventDescriptor descriptor;
        EspNativeGameplayPlayerState seed;
        printf("[GC-SCRIPT-P2-CYD] CASE %s map=%u event=%u\n",c->name,(unsigned)c->map,(unsigned)c->event);
        if (!EspMapEvents_findByTile(c->tile,&ref) || ref.index != c->event ||
            !EspMapEvents_describe(&ref,&descriptor) || descriptor.commandCount != c->count ||
            descriptor.firstCommandIndex != c->first ||
            !EspNativeGameplayPlayerState_snapshot(&seed) ||
            !EspMapScriptState_setEventState(c->event,c->state)) return p2Finish(0,"case-seed");
        p2Resource(&seed,c->resource,c->initial);
        if (!EspNativeGameplayPlayerState_restore(&seed) ||
            !EspMapScriptState_snapshot(&beforeScript) || !invariants()) return p2Finish(0,"case-baseline");
        p2Expected = seed;
        p2Resource(&p2Expected,c->resource,c->finalValue);
        p2Audio = EspNativeAudioIntent_count();
        (void)EspNativeGameplayNotePrefix_text(&p2NoteBefore);
        if (c->gate) {
            if (EspNativeGameplayEventChain_execute(c->event,c->offset,flags,&result) !=
                ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED ||
                !EspNativeGameplayDialog_isActive()) return p2Finish(0,"gate-open");
            if (c->resource == 1U && !c->refusal) {
                p2ExpectedState(26U,1U);
                p2ExpectedState(48U,1U);
                p2ExpectedRemoved(76U);
                if (!playerEquals(&p2Expected) || !scriptEquals(&beforeScript))
                    return p2Finish(0,"armor-prefix");
            } else if (!playerEquals(&seed) || !scriptEquals(&beforeScript))
                return p2Finish(0,"gate-prefix");
        } else if (EspNativeGameplayNotePrefix_beginDialog(c->event,c->offset,flags) !=
                   ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK ||
                   !playerEquals(&seed) || !scriptEquals(&beforeScript))
            return p2Finish(0,"dialog-open");
        if (c->waitMs) {
            if (!p2Close(c,c->modal,0,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED) ||
                !playerEquals(&p2Expected) || !scriptEquals(&beforeScript))
                return p2Finish(0,"wait-arm");
            p2WaitStart = probeMs();
            p2Stage = 2U;
            return 1;
        }
        if (!p2Close(c,c->modal,c->refusal,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK))
            return p2Finish(0,"dialog-close");
    } else if (p2Stage == 2U) {
        uint32_t elapsed;
        if (!EspNativeGameplayEventChain_serviceWait(EspNativeRootOwners_live()->render))
            return p2Finish(0,"wait-service");
        elapsed = probeMs() - p2WaitStart;
        if (elapsed > 15000U) return p2Finish(0,"wait-timeout");
        if (EspNativeGameplayEventChain_isWaiting()) return 1;
        if (elapsed < c->waitMs || !EspNativeGameplayDialog_isActive())
            return p2Finish(0,"wait-early-or-no-modal");
        printf("[GC-SCRIPT-P2-CYD] WAIT minimum=%u elapsed=%lu\n",(unsigned)c->waitMs,(unsigned long)elapsed);
        if (!p2Close(c,c->second,0,ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK))
            return p2Finish(0,"second-dialog-close");
        if (p2Case == 0U) p2ExpectedRemoved(69U);
    } else return p2Finish(0,"case-stage");
    p2ExpectedState(c->event,c->finalState);
    (void)EspNativeGameplayNotePrefix_text(&noteLen);
    if (!playerEquals(&p2Expected) || !scriptEquals(&beforeScript) || !invariants() ||
        EspNativeGameplayEventChain_isWaiting() || EspNativeAudioIntent_count() != p2Audio ||
        (c->note ? noteLen <= p2NoteBefore : noteLen != p2NoteBefore))
        return p2Finish(0,"case-invariants");
    printf("[GC-SCRIPT-P2-CYD] PASS %s state=%u resource=%u value=%u noteBytes=%u rng=exact\n",
           c->name,(unsigned)c->finalState,(unsigned)c->resource,(unsigned)c->finalValue,(unsigned)noteLen);
    p2Stage = 0U;
    if (++p2Case == sizeof(p2Cases)/sizeof(p2Cases[0])) return p2Finish(1,"all-original-closures");
    return 1;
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
    terminal = (uint8_t)!(ok && restored);
    p2Active = (uint8_t)(ok && restored);
    if (p2Active) captured = 0U;
    printf("[GC-SCRIPT-TEST] %s reason=%s restored=%s\n",
           ok && restored ? "PASS" : "FAIL", reason, restored ? "yes" : "no");
    printf("[GC-SCRIPT-TEST] SUMMARY %s cases=%u/7 map=9 saveFileIO=none rngTable=checked next=%s\n",
           ok && restored ? "PASS" : "FAIL", (unsigned)passes, p2Active ? "P2" : "parked");
    return 1;
}

int EspGcScriptTest_service(void) {
    static const char* names[] = {"rollback-injured","commit-injured",
        "dialog-state1","dialog-state2","dialog-state3","heal-at-full","store"};
    const EspPlayerViewState* view;
    int ok = 0;
    if (p3eActive) return p3eService();
    if (terminal) return 1;
    if (p2Active) return p2Service();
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
