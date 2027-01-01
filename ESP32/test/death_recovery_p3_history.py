"""Exact inverse of P3 for frozen historical witnesses."""
import hashlib

EDITS = {
    'esp_native_startup.c': ('ad911a6cf9eb3d835f8cefce2fc046e24db71de8', '983a73830aee4834a8cca66d6fb8332c9d702744', [
        (2814, 2838, b''),
        (8901, 9033, b'static int routeInitialSpawn(DoomRPG_t* doomRpg) {\n'),
        (10483, 10953, b'    spawnStatus = EspPlayerSpawn_prepareInitial(\n        startupState.targetMapId,\n        &inventory,\n        ESP_PLAYER_SPAWN_LOAD_FRESH_MAP,\n        0U,\n        &spawn);\n'),
        (16346, 16663, b'    uint8_t targetMapId, const EspNativeGameplayPlayerState* player) {\n    if (deathRoute.queued || player == NULL || player->active != 1U ||\n'),
        (16754, 16859, b''),
        (17125, 17163, b''),
        (19412, 19471, b''),
        (19588, 19694, b''),
        (21464, 21606, b'    spawnStatus = EspPlayerSpawn_prepareInitial(\n        target, &deathRoute.inventory, ESP_PLAYER_SPAWN_LOAD_FRESH_MAP,\n        0U, &deathRoute.spawnPreflight);\n'),
        (21921, 22142, b''),
        (24149, 24236, b'    if (!routeInitialSpawn(doomRpg) ||\n'),
        (26295, 26352, b'        if (!routeInitialSpawn(doomRpg)) return;\n'),
    ]),
    'esp_native_gameplay_player_death.c': ('a39e2ba27e418e986b4766622ce6fb18625bb522', '64329142524d6982523a6f83b52735d87ace1314', [
        (2608, 2635, b''),
        (8479, 8557, b'            (row == 2 && entryCaptured != 0U) || row == 3;\n'),
        (13810, 13868, b'        report.retryEnabled=entryCaptured;\n'),
        (14918, 14938, b''),
        (15467, 15494, b''),
        (15875, 15901, b''),
        (16521, 16643, b'        view->viewX != view->destX || view->viewY != view->destY) return 0;\n'),
        (16709, 16852, b''),
        (17093, 17207, b'        printf("[DEATHROUTE] ENTRY map=%u playerFNV=%08x bytes=%u source=fresh-native-session-frame\\n",\n'),
        (17321, 17392, b'               (unsigned int)sizeof(entryPlayer));\n'),
        (19943, 20025, b'        (action == DEATH_MENU_RETRY && !entryCaptured)) return 0;\n'),
        (27206, 27367, b'            if (entryCaptured && entryMapId != 0U &&\n                EspNativeStartup_queueDeathRoute(entryMapId, &entryPlayer)) {\n'),
        (28608, 28670, b'                    ESP_MAP_ID_JUNCTION, &entryPlayer)) {\n'),
    ]),
    'esp_native_gameplay_save.cpp': ('9552ad70b51ad7b876cac3fda0204b141e35279b', 'af66e494d803e542dfcf39e9a474f4e79dc5f008', [
        (121994, 122179, b'    printf("[DEATHCOUNT] SAVE total=%lu knownEntry=%u\\n",(unsigned long)recoveryWorkspace()->deaths,(unsigned)recoveryWorkspace()->known);\n'),
        (150092, 150296, b'    printf("[DEATHCOUNT] LOAD total=%lu knownEntry=%u history=%s\\n",\n        (unsigned long)recoveryWorkspace()->deaths,(unsigned)recoveryWorkspace()->known,\n'),
        (211062, 211203, b'    bool ok=EspNativeGameplayPlayerDeath_snapshotRecovery(recoveryMap,&savedRecovery);\n'),
        (213075, 213139, b''),
        (215844, 216060, b'                           !restoredRecovery.known&&restoredRecovery.deaths==0U);\n        printf("[DEATHCOUNT] RUNNER-RELOAD %s version=%u saved=3 dirty=9 loaded=%lu entry=%s\\n",\n'),
        (216135, 216261, b'            (unsigned long)restoredRecovery.deaths,restoredRecovery.known?"known":"unknown");\n'),
    ]),
}

def restore_pre_p3(name,data):
    if name not in EDITS:return data
    current,previous,edits=EDITS[name]
    def sha(b):
        return hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest()
    if sha(data)==previous:return data
    assert sha(data)==current,(name,"P3 source drift")
    for start,end,old in reversed(edits):data=data[:start]+old+data[end:]
    assert sha(data)==previous,(name,"P3 inverse drift")
    return data
