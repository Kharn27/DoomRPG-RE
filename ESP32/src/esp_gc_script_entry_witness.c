/* One P3h witness shared by the historical campaign and permanent runner. */
#if defined(DOOMRPG_GC_SCRIPT_TEST) || (defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER)
#include "esp_gc_script_entry_witness.h"
#include "esp_map_events.h"
#include "esp_map_state.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_automap_state.h"
#include "esp_asset_pack.h"
#include "esp_player_initial_tile.h"
#include "esp_player_finish_rotation_tile.h"
#include "esp_player_view_state.h"
#include "esp_player_facing_state.h"
#include "esp_hud_post_load_clear_state.h"
#include "esp_native_gameplay_status_message.h"
#include <stdio.h>
#include <string.h>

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

int EspGcScriptEntry_capture(EspGcScriptEntrySnapshot* before) {
    return before && snapshotWorld(before->world) &&
        EspMapScriptState_snapshot(&before->script);
}

/* P3h: actual Reactor header entry. Original PAK event 4, tile 229:
 * both fresh tile dispatches select only global83 (FORCEMESSAGE, empty
 * string 2). They clear the status fallback; no script/world mutation.
 * Check the real durable owners, never synthesize pending-bit completion. */
int EspGcScriptEntry_validateReactor(const EspPlayerSpawnState* spawn,
                              const EspGcScriptEntrySnapshot* before) {
    const EspPlayerInitialTileState* entry=EspPlayerInitialTile_view();
    const EspPlayerFinishRotationTileState* rotation=EspPlayerFinishRotationTile_view();
    const EspPlayerViewState* view=EspPlayerView_view();
    const EspPlayerFacingState* facing=EspPlayerFacing_view();
    const EspMapStatusMessageState* status=EspNativeGameplayStatusMessage_view();
    EspMapEventRef ref;
    EspMapEventDescriptor desc;
    EspMapByteCode code;
    uint32_t after[4];
    EspMapScriptStateSnapshot scriptAfter;
    uint8_t state=255U;
    if (!spawn || !before || spawn->targetMapId!=12U || spawn->tileIndex!=229U ||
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
        !snapshotWorld(after) || memcmp(before->world,after,sizeof(after)) ||
        !EspMapScriptState_snapshot(&scriptAfter) || memcmp(&before->script,&scriptAfter,sizeof(scriptAfter)) || EspAssetPack_isOpen()) return 0;
    printf("[GC-SCRIPT-P3H] ENTRY PASS map=12 tile=229 angle=192 event=4 global=83 initial=1 rotation=1 flags=4000040f/40000400 string=2 empty=yes state=0 script=exact world=exact facing=real hudClear=real override=no\n");
    return 1;
}

#endif
