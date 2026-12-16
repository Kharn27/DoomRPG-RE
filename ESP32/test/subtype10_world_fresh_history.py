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

# B5m-c2b1: strip only the exact capture scope additions before B5m-b2.
CAPTURE_EDITS = [
    [
        "static uint32_t soundRestoreBaseline; /* no checkpoint ABI change */",
        "static uint32_t soundRestoreBaseline; /* no checkpoint ABI change */\n/* Borrow, never a second resident observation journal. The ticket is not\n * reset on map reset, so a same-address/same-arena reuse cannot close a\n * later scope with an old receipt. No caller opens a production scope yet. */\nstatic EspNativeMonsterActivationCapture* captureOwner;\nstatic uint32_t captureTicket;\n_Static_assert(sizeof(EspNativeMonsterActivationCapture)==212U,\"capture budget\");"
    ],
    [
        "static void resetForArena(uint32_t arena) {",
        "static void resetForArena(uint32_t arena) {\n    captureOwner=NULL;"
    ],
    [
        "int EspNativeGameplayMonsterActivation_observeVisible(uint16_t spriteIndex,",
        "int EspNativeGameplayMonsterActivation_beginCapture(uint32_t arena,\n    EspNativeMonsterActivationCapture* capture){\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    if(!capture||captureOwner||captureTicket==UINT32_MAX||!arena||\n       !runtime||runtime->arenaFNV1a!=arena||\n       activationOwner.active>1U||\n       (activationOwner.active&&activationOwner.sourceArenaFNV1a!=arena)||\n       (!activationOwner.active&&activationOwner.sourceArenaFNV1a))return 0;\n    memset(capture,0,sizeof *capture);\n    capture->arena=arena;\n    capture->ticket=++captureTicket;\n    captureOwner=capture;\n    return 1;\n}\n\nconst EspNativeMonsterActivationCapture*\nEspNativeGameplayMonsterActivation_readCapture(\n    const EspNativeMonsterActivationCapture* capture,uint32_t ticket){\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    if(!capture||capture!=captureOwner||!ticket||ticket!=captureTicket||\n       capture->ticket!=ticket||!runtime||!capture->arena||\n       runtime->arenaFNV1a!=capture->arena||capture->failed||capture->reserved||\n       capture->count>ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX)return NULL;\n    return capture;\n}\n\nint EspNativeGameplayMonsterActivation_abortCapture(\n    EspNativeMonsterActivationCapture* capture,uint32_t ticket){\n    /* Exact owner may discard even a poisoned or arena-stale capture. */\n    if(!capture||capture!=captureOwner||!ticket||ticket!=captureTicket)return 0;\n    captureOwner=NULL;\n    memset(capture,0,sizeof *capture);\n    return 1;\n}\n\nstatic int captureVisible(uint16_t spriteIndex,uint8_t subtype,uint16_t tileIndex){\n    EspNativeMonsterActivationCapture* capture=captureOwner;\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    if(!EspNativeGameplayMonsterActivation_readCapture(capture,captureTicket)||\n       !runtime||spriteIndex>=runtime->mapSpriteCount||\n       spriteIndex>=MONSTER_ACTIVATION_MAX_SPRITES||subtype>=14U||tileIndex>=1024U){\n        capture->failed=1U;\n        return 0;\n    }\n    /* Include even previously observed legacy members: current active\n     * membership is a different history and may need a real reactivation. */\n    for(uint16_t i=0U;i<capture->count;++i)\n        if(capture->sprites[i]==spriteIndex)return 1;\n    if(capture->count==ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX){\n        capture->failed=1U;\n        return 0;\n    }\n    capture->sprites[capture->count++]=spriteIndex;\n    return 1;\n}\n\nint EspNativeGameplayMonsterActivation_observeVisible(uint16_t spriteIndex,"
    ],
    [
        "    uint32_t before;\n    if (!ensureArena()) return 0;",
        "    uint32_t before;\n    if(captureOwner)return captureVisible(spriteIndex,subtype,tileIndex);\n    if (!ensureArena()) return 0;"
    ],
    [
        "void EspNativeGameplayMonsterActivation_reset(void) {",
        "void EspNativeGameplayMonsterActivation_reset(void) {\n    captureOwner=NULL;"
    ],
    [
        "    if (outSnapshot == NULL || !ensureArena()) return 0;",
        "    if (captureOwner || outSnapshot == NULL || !ensureArena()) return 0;"
    ],
    [
        "    if (runtime == NULL || runtime->arenaFNV1a == 0U ||\n        !EspNativeGameplayMonsterActivation_snapshotShapeValid(",
        "    if (captureOwner || runtime == NULL || runtime->arenaFNV1a == 0U ||\n        !EspNativeGameplayMonsterActivation_snapshotShapeValid("
    ],
    [
        "    (void)EspNativeGameplayDestructibleTurn_flush();",
        "    if(captureOwner)return 0;\n    (void)EspNativeGameplayDestructibleTurn_flush();"
    ]
]

def restore_pre_subtype10_activation_capture(data: bytes) -> bytes:
    for old, new in reversed(CAPTURE_EDITS):
        old, new = old.encode(), new.encode()
        assert data.count(new) == 1, "B5m-c2b1 exact activation delta drift"
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "4754ada2cb7fcaa4717266108b259705ed5b92f6", "B5m-c2a activation blob drift"
    return data

def restore_pre_subtype10_world_fresh(name: str, data: bytes) -> bytes:
    if name == "esp_native_gameplay_monster_activation_gate.c":
        data = restore_pre_subtype10_activation_capture(data)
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
