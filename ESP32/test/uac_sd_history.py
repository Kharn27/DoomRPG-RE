"""UAC-SD exact historical inverses, independently matched against main 1a9779c73c9fd1a2e012ab642ad27a0f7db89f29.
Only named P3a/P3b hunks are undone; frozen older SHA witnesses are unchanged.
"""

def restore_pre_uac_sd_resident(source: str) -> str:
    edits = [
        [
            "    if (EspNativeGameplayPlayerDeath_isActive()) {\n        ++gameplayState.taps;\n        if (EspNativeGameplayPlayerDeath_isMenuReady()) {\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n            if (!EspNativeGameplayPlayerDeath_handlePhysicalTap(screenX,screenY)) {\n#else\n            if (!EspNativeGameplayPlayerDeath_handleTap(logicalX, logicalY)) {\n#endif\n                printf(\"[DEATHMENU] TAP-IGNORED tap=%u logical=%d,%d queued=no\\n\",\n                       (unsigned int)gameplayState.taps,\n                       logicalX,\n",
            "    if (EspNativeGameplayPlayerDeath_isActive()) {\n        ++gameplayState.taps;\n        if (EspNativeGameplayPlayerDeath_isMenuReady()) {\n            if (!EspNativeGameplayPlayerDeath_handleTap(logicalX, logicalY)) {\n                printf(\"[DEATHMENU] TAP-IGNORED tap=%u logical=%d,%d queued=no\\n\",\n                       (unsigned int)gameplayState.taps,\n                       logicalX,\n"
        ]
    ]
    for current, original in edits:
        assert source.count(current) == 1, ("UAC-SD resident historical drift", current[:100])
        source = source.replace(current, original, 1)
    return source

def restore_pre_uac_sd_death(source: str) -> str:
    # P6d shared physical selector route: exact inverse, no SHA changes.
    current = "#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n        // The shared selector owns its actual physical art/fallback hitboxes.\n        const int result = EspNativeGameplaySave_mainSelectorTapPhysical(physicalX, physicalY);\n        printf(\"[DEATHMENU] SLOT-TOUCH x=%d y=%d result=%d\\n\",physicalX,physicalY,result);\n#else\n        const int result = EspNativeGameplaySave_mainSelectorTap(logicalX, logicalY);\n#endif\n"
    original = "        const int result = EspNativeGameplaySave_mainSelectorTap(logicalX, logicalY);\n"
    assert source.count(current) == 1, "death selector physical route drift"
    source = source.replace(current, original, 1)
    # P3d cause-only changes: strict inverse before original P3a/P3b hunks.
    for current, original in [
        [
            "    deathState.preDeathCaptured = 1U;\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    deathState.reservedBarrelCause = useReservedRand ? 1U : 0U;\n#endif\n    deathState.phase",
            "    deathState.preDeathCaptured = 1U;\n    deathState.phase"
        ],
        [
            "    deathState.report[3][0]=0;\n    captureDeathCause();\n    if(!view||!EspMapCatalog_isValidId(view->targetMapId))return;",
            "    deathState.report[3][0]=0;\n    if(!view||!EspMapCatalog_isValidId(view->targetMapId))return;"
        ],
        [
            "/* The reserved-RNG death API is exclusively the barrel transaction's\n * admission boundary. Direct monster deaths must have the exact committed\n * retaliation witness, never a speculative probe or last nonlethal hit.\n * Name lookup is optional and may only use verified map-flash backing. */\nstatic void captureDeathCause(void) {\n    unsigned cause=ESP_PLAYER_DEATH_CAUSE_UNKNOWN;\n    uint16_t sprite=0xffffU, tile=0xffffU;\n    char name[17]={0};\n    if(deathState.reservedBarrelCause){\n        cause=ESP_PLAYER_DEATH_CAUSE_BARREL;\n    }else{\n        const EspNativeGameplayMonsterRetaliationView* ret=EspNativeGameplayMonsterRetaliation_view();\n        const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n        if(ret&&monsters&&ret->active&&ret->lethalCommitted==1U&&\n           ret->lastResolvedProbe==deathState.sequence&&\n           ret->observedAttackProbes==deathState.sequence&&\n           ret->sourceArenaFNV1a==monsters->sourceArenaFNV1a&&\n           ret->lastAttackerSpriteIndex!=0xffffU){\n            const EspNativeGameplayMonsterRecord* killer=\n                EspNativeGameplayMonsterState_find(ret->lastAttackerSpriteIndex);\n            if(killer&&killer->alive&&killer->subtype<14U){\n                cause=ESP_PLAYER_DEATH_CAUSE_MONSTER;\n                sprite=killer->spriteIndex;\n                tile=killer->defTile;\n                if(EspAssetPack_isMapFlashActive()&&!EspAssetPack_isOpen())\n                    (void)EspEntityDefTypeCatalog_readName(tile,name,sizeof(name));\n            }\n        }\n    }\n    EspPlayerDeath_formatCause(cause,name,deathState.report[0],deathState.report[1]);\n    printf(\"[DEATHCAUSE] SNAPSHOT seq=%u kind=%u sprite=%u defTile=%u line1=\\\"%s\\\" line2=\\\"%s\\\"\\n\",\n           (unsigned)deathState.sequence,cause,(unsigned)sprite,(unsigned)tile,\n           deathState.report[0],deathState.report[1]);\n}\n/* Snapshot only after the lethal transaction has committed, before the\n",
            "/* Snapshot only after the lethal transaction has committed, before the\n"
        ],
        [
            "    uint8_t graphical;\n    uint8_t reservedBarrelCause;\n    char report[9][13];",
            "    uint8_t graphical;\n    char report[9][13];"
        ],
        [
            "#include \"esp_map_level_exit_stats.h\"\n#include \"esp_native_gameplay_monster_retaliation.h\"\n#include \"esp_native_gameplay_monster_state.h\"\n#include \"esp_entity_def_type_catalog.h\"\n",
            "#include \"esp_map_level_exit_stats.h\"\n"
        ]
    ]:
        assert source.count(current) == 1, ("UAC P3d cause historical drift", current[:100])
        source = source.replace(current, original, 1)
    edits = [
        [
            "#include \"esp_native_gameplay_save_ui.h\"\n#include \"esp_player_view_state.h\"\n#include \"platform_video_c_bridge.h\"\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n#include \"esp_end_mission.h\"\n#include \"esp_player_fresh_map_state.h\"\n#include \"esp_map_level_exit_stats.h\"\n#endif\n\n#define DEATH_FALL_MS 750U\n#define DEATH_MENU_READY_MS 3000U\n",
            "#include \"esp_native_gameplay_save_ui.h\"\n#include \"esp_player_view_state.h\"\n#include \"platform_video_c_bridge.h\"\n\n#define DEATH_FALL_MS 750U\n#define DEATH_MENU_READY_MS 3000U\n"
        ],
        [
            "    uint8_t junctionConfirm;\n    uint8_t preDeathCaptured;\n    EspNativeGameplayPlayerState preDeathPlayer;\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    uint8_t graphical;\n    char report[9][13];\n#endif\n} EspNativeGameplayPlayerDeathState;\n\nstatic EspNativeGameplayPlayerDeathState deathState;\n",
            "    uint8_t junctionConfirm;\n    uint8_t preDeathCaptured;\n    EspNativeGameplayPlayerState preDeathPlayer;\n} EspNativeGameplayPlayerDeathState;\n\nstatic EspNativeGameplayPlayerDeathState deathState;\n"
        ],
        [
            "    return 0;\n}\n\nstatic int paintClassicDeathMenu(void) {\n    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    const size_t expected =\n        (size_t)DEATH_VIEWPORT_WIDTH * DEATH_SCREEN_HEIGHT * sizeof(uint16_t);\n",
            "    return 0;\n}\n\nstatic int paintDeathMenu(void) {\n    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();\n    const size_t expected =\n        (size_t)DEATH_VIEWPORT_WIDTH * DEATH_SCREEN_HEIGHT * sizeof(uint16_t);\n"
        ],
        [
            "    return Esp32PlatformVideo_present();\n}\n\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n/* Snapshot only after the lethal transaction has committed, before the\n * fade/selector/route can destroy the current world. No completion commit. */\nstatic void captureDeathReport(const EspPlayerViewState* view,uint32_t now,\n                               const EspNativeGameplayPlayerState* player){\n    EspPlayerLevelProgress progress;\n    EspMapLevelExitStats stats;\n    int i;\n    for(i=0;i<9;++i)strcpy(deathState.report[i],\"--\");\n    deathState.report[1][0]=0;\n    deathState.report[3][0]=0;\n    if(!view||!EspMapCatalog_isValidId(view->targetMapId))return;\n    strcpy(deathState.report[2],EspPlayerDeath_locationLine(view->targetMapId,0));\n    strcpy(deathState.report[3],EspPlayerDeath_locationLine(view->targetMapId,1));\n    if(EspMapLevelExitStats_collect(view->gameplayLoadMapId,0,&stats)==ESP_MAP_LEVEL_EXIT_STATS_OK){\n        snprintf(deathState.report[5],13,\"%u\",(unsigned)stats.monstersDead);\n        snprintf(deathState.report[6],13,\"%u/%u\",(unsigned)stats.secretsFound,(unsigned)stats.secretsTotal);\n        if(strlen(deathState.report[6])>7)strcpy(deathState.report[6],\"--\");\n    }\n    if(player&&EspPlayerFreshMap_snapshotProgress(now,&progress)&&progress.complete&&\n       progress.targetMapId==view->targetMapId&&progress.xpBaseline<=player->xpGained){\n        const unsigned long sec=progress.elapsedMs/1000U;\n        snprintf(deathState.report[4],13,\"%02lu:%02lu:%02lu\",sec/3600U,(sec/60U)%60U,sec%60U);\n        snprintf(deathState.report[8],13,\"+%lu\",(unsigned long)(player->xpGained-progress.xpBaseline));\n        if(strlen(deathState.report[8])>7)strcpy(deathState.report[8],\"--\");\n    }\n}\n#endif\nstatic int paintDeathMenu(void){\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    deathState.graphical=0;\n    /* One verified background for every catalog map. The footer preserves\n     * the existing three/four-action distinction and confirmation policy. */\n    if(EspMapCatalog_isValidId(entryMapId)){\n        EspPlayerDeathReport report;\n        int i;\n        for(i=0;i<9;++i)report.lines[i]=deathState.report[i];\n        report.loadEnabled=deathState.loadAvailable;\n        report.retryEnabled=entryCaptured;\n        report.mapId=entryMapId;\n        report.junctionEnabled=entryMapId!=ESP_MAP_ID_INTRO&&deathState.preDeathCaptured;\n        report.junctionConfirm=deathState.junctionConfirm;\n        deathState.graphical=EspPlayerDeath_present(&report)?1U:0U;\n        printf(\"[DEATHUI] REPORT mode=%s cause=%s location=%s time=%s enemies=%s secrets=%s itemsUsed=%s xp=%s load=%u retry=%u map=%u junction=%u confirm=%u\\n\",\n               deathState.graphical?\"physical\":\"classic\",report.lines[0],report.lines[2],report.lines[4],\n               report.lines[5],report.lines[6],report.lines[7],report.lines[8],\n               (unsigned)report.loadEnabled,(unsigned)report.retryEnabled,\n               (unsigned)report.mapId,(unsigned)report.junctionEnabled,(unsigned)report.junctionConfirm);\n        if(deathState.graphical)return 1;\n    }\n#endif\n    return paintClassicDeathMenu();\n}\n\nvoid EspNativeGameplayPlayerDeath_reset(void) {\n    memset(&deathState, 0, sizeof(deathState));\n    memset(&entryPlayer, 0, sizeof(entryPlayer));\n",
            "    return Esp32PlatformVideo_present();\n}\n\nvoid EspNativeGameplayPlayerDeath_reset(void) {\n    memset(&deathState, 0, sizeof(deathState));\n    memset(&entryPlayer, 0, sizeof(entryPlayer));\n"
        ],
        [
            "           deathState.phase == ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY;\n}\n\nstatic int handleDeathTap(int logicalX,int logicalY,int physicalX,int physicalY) {\n    int action;\n    if (!EspNativeGameplayPlayerDeath_isMenuReady() ||\n        deathState.menuPainted == 0U ||\n",
            "           deathState.phase == ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY;\n}\n\nint EspNativeGameplayPlayerDeath_handleTap(int logicalX, int logicalY) {\n    int action;\n    if (!EspNativeGameplayPlayerDeath_isMenuReady() ||\n        deathState.menuPainted == 0U ||\n"
        ],
        [
            "        }\n        return 1;\n    }\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    if(deathState.graphical){\n        action=EspPlayerDeath_hitPhysical(physicalX,physicalY,entryMapId);\n        printf(\"[DEATHUI] TOUCH x=%d y=%d action=%d\\n\",physicalX,physicalY,action);\n    }else\n#else\n    (void)physicalX;(void)physicalY;\n#endif\n    {\n        if (logicalX < DEATH_MENU_LEFT || logicalX > DEATH_MENU_RIGHT) return 0;\n        action = menuRowForY(logicalY);\n    }\n    if (action == 0) return 0;\n    if ((action == DEATH_MENU_LOAD && !deathState.loadAvailable) ||\n        (action == DEATH_MENU_JUNCTION &&\n",
            "        }\n        return 1;\n    }\n    if (logicalX < DEATH_MENU_LEFT || logicalX > DEATH_MENU_RIGHT) return 0;\n    action = menuRowForY(logicalY);\n    if (action == 0) return 0;\n    if ((action == DEATH_MENU_LOAD && !deathState.loadAvailable) ||\n        (action == DEATH_MENU_JUNCTION &&\n"
        ],
        [
            "    return 1;\n}\n\nint EspNativeGameplayPlayerDeath_handleTap(int logicalX,int logicalY){\n    return handleDeathTap(logicalX,logicalY,logicalX*2,logicalY*2);\n}\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\nint EspNativeGameplayPlayerDeath_handlePhysicalTap(int x,int y){\n    if(x<0||x>=320||y<0||y>=240)return 0;\n    return handleDeathTap(x/2,y/2,x,y);\n}\n#endif\n\nstatic int armDeath(struct DoomRPG_s* doomRpgBase,\n                    uint32_t sequence, uint16_t tileIndex,\n                    int useReservedRand, uint8_t reservedRand) {\n",
            "    return 1;\n}\n\nstatic int armDeath(struct DoomRPG_s* doomRpgBase,\n                    uint32_t sequence, uint16_t tileIndex,\n                    int useReservedRand, uint8_t reservedRand) {\n"
        ],
        [
            "                       (unsigned int)entryMapId);\n            } else {\n                printf(\"[DEATHMENU] REFUSED action=RETRY reason=no-safe-native-entry menu=retained\\n\");\n                if (!paintDeathMenu()) return 0;\n            }\n            return 1;\n        }\n",
            "                       (unsigned int)entryMapId);\n            } else {\n                printf(\"[DEATHMENU] REFUSED action=RETRY reason=no-safe-native-entry menu=retained\\n\");\n            }\n            return 1;\n        }\n"
        ],
        [
            "                return 1;\n            }\n            printf(\"[DEATHMENU] REFUSED action=MAIN reason=unsafe-teardown-boundary menu=retained\\n\");\n            return paintDeathMenu();\n        }\n\n    }\n\n    now = DoomRPG_GetUpTimeMS();\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    if(deathState.report[0][0]==0)\n        captureDeathReport(EspPlayerView_view(),deathState.startedMs,&deathState.preDeathPlayer);\n#endif\n    elapsed = now - deathState.startedMs;\n\n    if (elapsed >= DEATH_MENU_READY_MS) {\n",
            "                return 1;\n            }\n            printf(\"[DEATHMENU] REFUSED action=MAIN reason=unsafe-teardown-boundary menu=retained\\n\");\n            return 1;\n        }\n\n    }\n\n    now = DoomRPG_GetUpTimeMS();\n    elapsed = now - deathState.startedMs;\n\n    if (elapsed >= DEATH_MENU_READY_MS) {\n"
        ]
    ]
    for current, original in edits:
        assert source.count(current) == 1, ("UAC-SD death historical drift", current[:100])
        source = source.replace(current, original, 1)
    return source
