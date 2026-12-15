"""Exact B5m-b2 C deltas; preserve all pre-existing historical inverses."""
import hashlib

EDITS = {
    "esp_native_gameplay_monster_activation_gate.c": ("2199fc3403fc1e6699235b0b4b263d4abc89f195", [
        ("void EspNativeGameplayMonsterActivation_reset(void) {",
         "int EspNativeGameplayMonsterActivation_initialOrder(uint32_t arena,\n    const uint16_t** outSprites,uint32_t* outCount) {\n    if(!arena||!outSprites||!outCount)return 0;\n    if(!activationOwner.active){\n        if(activationOwner.sourceArenaFNV1a||activationOwner.activatedCount||\n           activationOwner.activeOrderCount||soundRestoreBaseline)return 0;\n        *outSprites=NULL;*outCount=0U;\n        return 1;\n    }\n    if(activationOwner.active!=1U||activationOwner.sourceArenaFNV1a!=arena||\n       activationOwner.selectionActive||soundRestoreBaseline||\n       activationOwner.activeOrderCount>MONSTER_ACTIVATION_MAX_ORDER||\n       activationOwner.activatedCount!=activationOwner.activeOrderCount)return 0;\n    *outSprites=activationOwner.activeOrderCount?activationOwner.activeOrder:NULL;\n    *outCount=activationOwner.activeOrderCount;\n    return 1;\n}\n\nvoid EspNativeGameplayMonsterActivation_reset(void) {"),
    ]),
    "esp_native_gameplay_monster_combat.c": ("7bc2db7af573bf94401f2fa415a8c274a82de8c2", [
        ("#include \"esp_native_subtype10_presentation.h\"\n",
         "#include \"esp_native_subtype10_presentation.h\"\n#include \"esp_native_subtype10_world.h\"\n"),
        ("static void expirePain(void) {",
         "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_freshDeathOrigins(uint32_t arena){\n    if(!arena||combatOwner.pending.active||splashSequenceActive||\n       combatOwner.view.active>1U||\n       (combatOwner.view.active==1U&&combatOwner.view.sourceArenaFNV1a!=arena)||\n       (!combatOwner.view.active&&combatOwner.view.sourceArenaFNV1a))return NULL;\n    return &combatOwner.deathOrigins;\n}\n\nstatic void expirePain(void) {"),
    ]),
    "esp_native_gameplay_session.c": ("2b10c5c6c6c37e4da6cae2c5bd2417410cb474d8", [
        ("    uint8_t checkpointResume;\n    uint8_t reserved[3];",
         "    uint8_t checkpointResume;\n    uint8_t historyAdmitted;\n    uint8_t reserved[2];"),
        ("static int settledView(const EspPlayerViewState* view) {",
         "void EspNativeGameplaySession_failMonsterHistory(void) {\n    if(!sessionState.configured||sessionState.failed)return;\n    /* First action dispatch has not been admitted. Disarm the resident input\n     * callback even when the initial world frame was already presented. */\n    EspNativeResidentGameplay_reset();\n    failSession(\"subtype10 world admission\");\n}\n\nint EspNativeGameplaySession_admitMonsterHistory(void) {\n    if(!sessionState.configured||sessionState.failed)return 0;\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();\n    if(!runtime||!topology||!EspMapRuntime_isLoaded()||\n       !EspMapSpriteTopology_isReady()||!runtime->arenaFNV1a||\n       runtime->mapSpriteCount!=topology->spriteCount||\n       (sessionState.stage!=SESSION_STAGE_GAMEPLAY&&\n        sessionState.stage!=SESSION_STAGE_ACTIVE))goto reject;\n    if(sessionState.historyAdmitted){\n        const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(runtime->arenaFNV1a);\n        if(bound&&bound->lifecycle.orderKnown==(sessionState.checkpointResume?0U:1U))\n            return 1;\n        goto reject;\n    }\n    /* Legacy admission happened after checkpoint projection adoption. An\n     * absent legacy owner is a contract failure, never a new fresh map. */\n    if(sessionState.checkpointResume||EspNativeSubtype10World_boundArena())goto reject;\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    const EspNativeGameplayMonsterPositionView* positions=NULL;\n    if(topology->enemyCount!=0U){\n        if(!monsters||monsters->count!=topology->enemyCount)goto reject;\n        positions=EspNativeGameplayMonsterPosition_view();\n        if(!positions)goto reject;\n    }\n    const EspNativeSubtype10DeathOrigins* origins=\n        EspNativeSubtype10World_freshDeathOrigins(runtime->arenaFNV1a);\n    const uint16_t* activeSprites=NULL;\n    uint32_t activeCount=0U;\n    if(!origins||!EspNativeGameplayMonsterActivation_initialOrder(runtime->arenaFNV1a,\n        &activeSprites,&activeCount)||\n       !EspNativeSubtype10World_beginFreshMap(runtime->arenaFNV1a,topology->enemyCount,\n        monsters,positions,origins,activeSprites,activeCount))goto reject;\n    sessionState.historyAdmitted=1U;\n    printf(\"[SUBTYPE10WORLD] BEGIN source=fresh-map arena=%08x monsters=%u activePrefix=%u history=known\\n\",\n           (unsigned int)runtime->arenaFNV1a,(unsigned int)topology->enemyCount,\n           (unsigned int)activeCount);\n    return 1;\nreject:\n    EspNativeGameplaySession_failMonsterHistory();\n    return 0;\n}\n\nstatic int settledView(const EspPlayerViewState* view) {"),
        ("                printf(\"[SUBTYPE10WORLD] BEGIN source=legacy-load",
         "                sessionState.historyAdmitted=1U;\n                printf(\"[SUBTYPE10WORLD] BEGIN source=legacy-load"),
        ("        if (sessionState.stage == SESSION_STAGE_ACTIVE) {\n            EspNativeResidentGameplay_service(doomRpgBase);",
         "        if (sessionState.stage == SESSION_STAGE_ACTIVE) {\n            /* The first outer service must bind history before any later\n             * resident input dispatch, even if an action gate was deferred. */\n            if(!sessionState.historyAdmitted){\n                EspNativeGameplaySession_failMonsterHistory();\n                return;\n            }\n            EspNativeResidentGameplay_service(doomRpgBase);"),
    ]),
    "esp_native_gameplay_monster_state.c": ("b8189e585db3658375ca00ecdecbc68e94a0d586", [
        ("#include \"esp_native_gameplay_monster_state.h\"\n",
         "#include \"esp_native_gameplay_monster_state.h\"\n#include \"esp_native_gameplay_session.h\"\n"),
        ("        return EspNativeGameplayActionEngine_service(doomRpg);\n    }\n\n    if (!EspNativeGameplayMonsterState_ensure(doomRpg)) return 0;\n    return EspNativeGameplayActionEngine_service(doomRpg);",
         "        if (!EspNativeGameplaySession_admitMonsterHistory()) return 0;\n        return EspNativeGameplayActionEngine_service(doomRpg);\n    }\n\n    if (!EspNativeGameplayMonsterState_ensure(doomRpg)) {\n        EspNativeGameplaySession_failMonsterHistory();\n        return 0;\n    }\n    if (!EspNativeGameplaySession_admitMonsterHistory()) return 0;\n    return EspNativeGameplayActionEngine_service(doomRpg);"),
    ]),
}

def restore_pre_subtype10_world_fresh(name: str, data: bytes) -> bytes:
    if name not in EDITS:
        return data
    blob, edits = EDITS[name]
    for old, new in reversed(edits):
        old, new = old.encode(), new.encode()
        assert data.count(new) == 1, (name, "B5m-b2 exact delta drift")
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == blob, (name, "B5m-b1 blob drift")
    return data

def check_fresh_routes(src):
    for name in EDITS:
        restore_pre_subtype10_world_fresh(name, (src / name).read_bytes())
    state = (src / "esp_native_gameplay_monster_state.c").read_text()
    action = state[state.index("int EspNativeGameplayMonsterState_actionService("):state.index("void EspNativeGameplayMonsterState_actionReset(")]
    bind = "EspNativeGameplaySession_admitMonsterHistory()"
    assert action.count(bind) == 2
    assert action.index(bind) < action.index("EspNativeGameplayActionEngine_service(doomRpg)")
    assert action.index("EspNativeGameplayMonsterState_ensure(doomRpg)") < action.rindex(bind) < action.rindex("EspNativeGameplayActionEngine_service(doomRpg)")
    assert action.index("EspNativeGameplaySession_failMonsterHistory()") < action.rindex(bind)
    session = (src / "esp_native_gameplay_session.c").read_text()
    assert session.count("EspNativeSubtype10World_beginFreshMap(") == 1
    assert session.count("sessionState.historyAdmitted=1U;") == 2
    assert session.index("sessionState.checkpointResume||EspNativeSubtype10World_boundArena()") < session.index("EspNativeSubtype10World_beginFreshMap(")
    assert session.index("EspNativeGameplayMonsterActivation_initialOrder(") < session.index("EspNativeSubtype10World_beginFreshMap(")
    assert session.index("EspNativeSubtype10World_beginLegacyLoad(") < session.rindex("sessionState.historyAdmitted=1U;")
    assert session.index("if(!sessionState.historyAdmitted){") < session.rindex("EspNativeResidentGameplay_service(doomRpgBase);")
