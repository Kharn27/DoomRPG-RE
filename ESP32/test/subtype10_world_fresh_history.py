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

# B5m-c2b2 exact joint publication delta, before the capture inverse.
JOINT_EDITS = [
    [
        "#include \"esp_native_gameplay_monster_turn.h\"\n",
        "#include \"esp_native_gameplay_monster_turn.h\"\n#include \"esp_native_subtype10_world.h\"\n"
    ],
    [
        "static int captureVisible(uint16_t spriteIndex,uint8_t subtype,uint16_t tileIndex){",
        "/* Check the old gate without ensure, reset, copying its image or invoking\n * consumers. Dead historical members may still belong to its prefix. */\nstatic int captureGateValid(uint32_t arena,const EspNativeGameplayMonsterView* monsters){\n    if(activationOwner.active>1U||\n       activationOwner.sourceArenaFNV1a!=(activationOwner.active?arena:0U)||\n       activationOwner.activeOrderCount>MONSTER_ACTIVATION_MAX_ORDER||\n       activationOwner.activatedCount!=activationOwner.activeOrderCount||\n       soundRestoreBaseline>activationOwner.activeOrderCount||\n       (!activationOwner.active&&(activationOwner.activeOrderCount||\n         activationOwner.deferredCount||activationOwner.selectionActive||\n         activationOwner.filtered.active||activationOwner.actualAttackProbesSeen||\n         activationOwner.deliveredAttackProbes)))return 0;\n    uint16_t bits=0U;\n    for(uint16_t s=0U;s<MONSTER_ACTIVATION_MAX_SPRITES;++s)\n        if(isActivated(s))++bits;\n    if(bits!=activationOwner.activeOrderCount)return 0;\n    for(uint16_t i=0U;i<MONSTER_ACTIVATION_MAX_ORDER;++i){\n        const uint16_t sprite=activationOwner.activeOrder[i];\n        if(i>=activationOwner.activeOrderCount){\n            if(sprite)return 0;\n            continue;\n        }\n        if(!isActivated(sprite)||EspNativeMonsterLifecycle_ordinal(monsters,sprite)<0)return 0;\n        for(uint16_t j=0U;j<i;++j)if(activationOwner.activeOrder[j]==sprite)return 0;\n    }\n    return 1;\n}\n\nint EspNativeGameplayMonsterActivation_commitCapture(\n    EspNativeMonsterActivationCapture* capture,uint32_t ticket,\n    const EspNativeGameplayMonsterView* monsters,\n    const EspNativeGameplayMonsterPositionView* positions,\n    const EspNativeSubtype10DeathOrigins* origins){\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    if(!EspNativeGameplayMonsterActivation_readCapture(capture,ticket)||\n       !runtime||!monsters||monsters->sourceArenaFNV1a!=capture->arena||\n       !EspNativeMonsterLifecycle_roster(monsters)||\n       !captureGateValid(capture->arena,monsters))return 0;\n    uint16_t newMembers=0U;\n    for(uint16_t i=0U;i<capture->count;++i){\n        const uint16_t sprite=capture->sprites[i];\n        if(sprite>=runtime->mapSpriteCount||sprite>=MONSTER_ACTIVATION_MAX_SPRITES||\n           EspNativeMonsterLifecycle_ordinal(monsters,sprite)<0)return 0;\n        if(!isActivated(sprite))++newMembers;\n    }\n    const uint16_t first=activationOwner.activeOrderCount;\n    const uint16_t available=(uint16_t)(MONSTER_ACTIVATION_MAX_ORDER-first);\n    const uint16_t deferred=newMembers>available?(uint16_t)(newMembers-available):0U;\n    if(activationOwner.deferredCount>UINT32_MAX-deferred)return 0;\n    /* This is the final fallible call. It rejects the complete batch before\n     * writing, including duplicates, UNKNOWN, dead or inconsistent owners.\n     * Its success proves the final roster and position identities for logs. */\n    const EspNativeSubtype10LivingResult result=EspNativeSubtype10World_commitActivationBatch(\n        capture->sprites,capture->count,monsters,positions,origins);\n    if(result==ESP_SUBTYPE10_LIVING_INVALID)return 0;\n\n    /* Serialized joint publication: no fallible call, observer or audit\n     * callback between the world write and completion of the old gate.\n     * Cold gate initialization matches resetForArena's private state;\n     * emit diagnostic/audit effects only after both owners are committed. */\n    const int cold=!activationOwner.active&&capture->count!=0U;\n    if(cold){\n        memset(&activationOwner,0,sizeof activationOwner);\n        activationOwner.sourceArenaFNV1a=capture->arena;\n        activationOwner.filtered.lastAttackerSpriteIndex=MONSTER_ACTIVATION_NO_SPRITE;\n        activationOwner.selectedSprite=MONSTER_ACTIVATION_NO_SPRITE;\n        activationOwner.active=1U;\n    }\n    for(uint16_t i=0U;i<capture->count;++i){\n        const uint16_t sprite=capture->sprites[i];\n        if(isActivated(sprite)||activationOwner.activeOrderCount==MONSTER_ACTIVATION_MAX_ORDER)continue;\n        activationOwner.activeBits[sprite>>3U]|=(uint8_t)(1U<<(sprite&7U));\n        activationOwner.activeOrder[activationOwner.activeOrderCount++]=sprite;\n        ++activationOwner.activatedCount;\n    }\n    activationOwner.deferredCount+=deferred;\n    const uint16_t captured=capture->count;\n    captureOwner=NULL;\n    memset(capture,0,sizeof *capture);\n#if defined(ARDUINO) && defined(DOOMRPG_ESP32)\n    if(cold||activationOwner.activeOrderCount!=first||result==ESP_SUBTYPE10_LIVING_COMMITTED)\n        EspRedrawAudit_event(ESP_REDRAW_ACTIVATION);\n#endif\n    /* Final authoritative metadata, not reconstructed observation-time tile. */\n    for(uint16_t i=first;i<activationOwner.activeOrderCount;++i){\n        const uint16_t sprite=activationOwner.activeOrder[i];\n        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);\n        printf(\"[MONSTERACT] ACTIVE sprite=%u subtype=%u tile=%u activeCount=%u activationOrder=%u source=transaction-final\\\\n\",\n            (unsigned)sprite,(unsigned)monsters->records[ordinal].subtype,\n            (unsigned)positions->records[ordinal].tileIndex,(unsigned)(i+1U),(unsigned)i);\n    }\n    printf(\"[MONSTERACT] CAPTURE-COMMIT observed=%u gateAdded=%u gateDeferred=%u world=%u cold=%u\\\\n\",\n        (unsigned)captured,(unsigned)(activationOwner.activeOrderCount-first),\n        (unsigned)deferred,(unsigned)result,(unsigned)cold);\n    return 1;\n}\n\nstatic int captureVisible(uint16_t spriteIndex,uint8_t subtype,uint16_t tileIndex){"
    ]
]

def restore_pre_subtype10_activation_joint(data: bytes) -> bytes:
    # C2b2-R: restore the two original escaped diagnostic terminators first.
    for marker in (b"source=transaction-final", b"world=%u cold=%u"):
        corrected = marker + b"\\n"
        original = marker + b"\\\\n"
        assert data.count(corrected) == 1, "B5m-c2b2-R diagnostic delta drift"
        data = data.replace(corrected, original, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "ac9236f8f91d147ff18b5dcbf87ae231d8019728", "B5m-c2b2 activation blob drift"
    for old, new in reversed(JOINT_EDITS):
        old, new = old.encode(), new.encode()
        assert data.count(new) == 1, "B5m-c2b2 exact activation delta drift"
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "35db65d40e4813794dbc7f4146577c207448bced", "B5m-c2b1 activation blob drift"
    return data

def restore_pre_subtype10_activation_capture(data: bytes) -> bytes:
    data = restore_pre_subtype10_activation_joint(data)
    for old, new in reversed(CAPTURE_EDITS):
        old, new = old.encode(), new.encode()
        assert data.count(new) == 1, "B5m-c2b1 exact activation delta drift"
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "4754ada2cb7fcaa4717266108b259705ed5b92f6", "B5m-c2a activation blob drift"
    return data

# C2b3a: strip only the exact new pure borrow bodies before older inverses.
ROTATION_BORROWS = {
    "esp_native_gameplay_monster_position.c": ("d9c0dc2caa93eed3e3c581b6f72bbb42f7019c4f", "int EspNativeGameplayMonsterPosition_borrow(uint32_t arena,\n    const EspNativeGameplayMonsterPositionView** out) {\n    const EspMapRuntimeView* runtime=EspMapRuntime_view();\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    if(!out||!arena||!runtime||runtime->arenaFNV1a!=arena||pendingRestore)return 0;\n    if(!monsters){\n        if(positionRecords||positionView.active||positionView.records||\n           positionView.count||positionView.sourceArenaFNV1a)return 0;\n        *out=NULL;\n        return 1;\n    }\n    if(!monsters->records||!monsters->count||\n       monsters->count>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||\n       monsters->sourceArenaFNV1a!=arena||!positionRecords||\n       positionView.active!=1U||positionView.records!=positionRecords||\n       positionView.sourceArenaFNV1a!=arena||positionView.count!=monsters->count||\n       positionView.ownerBytes!=monsters->count*sizeof(*positionRecords))return 0;\n    for(uint32_t i=0U;i<monsters->count;++i)\n        if(positionRecords[i].spriteIndex!=monsters->records[i].spriteIndex)return 0;\n    if(positionView.stateFNV1a!=recordsFNV())return 0;\n    *out=&positionView;\n    return 1;\n}\n\n"),
    "esp_native_gameplay_monster_combat.c": ("c87a4363771f1807992c1030b3a000852aeae0c6", "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_quiescentDeathOrigins(uint32_t arena){\n    /* The existing borrow predicate is independent of historical contents.\n     * Do not use this route inside pending combat or splash transactions. */\n    return EspNativeSubtype10World_freshDeathOrigins(arena);\n}\n\n"),
}

def restore_pre_subtype7_merge(name: str, data: bytes) -> bytes:
    """Undo ONLY subtype7's additive branch hooks before subtype10 Git history.

    The restored source must be byte-identical to the actual imported subtype10
    parent. This is a merge provenance adapter, not a new historical baseline.
    """
    if name == "esp_native_gameplay_session.c":
        blocks = (
            b'#include "esp_native_subtype7_owner.h"\n',
            b"    EspNativeSubtype7Owner_reset();\n",
            b"""            /* Map-local identity/lifecycle only. Combat admission stays gated. */
            if (!EspNativeSubtype7Owner_admit()) {
                failSession("subtype7 lifecycle admission");
                return;
            }
""",
        )
        if blocks[0] not in data:
            assert all(block not in data for block in blocks[1:]), "subtype7 session partial-merge drift"
            return data
        for block in blocks:
            assert data.count(block) == 1, "subtype7 session exact merge drift"
            data = data.replace(block, b"", 1)
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == (
            "670647f6767fdb64a7a0e7b416b339693f10c851"
        ), "subtype7 session predecessor identity drift"
    elif name == "esp_native_gameplay_monster_state.c":
        # CYD real-hardware 2026-12-20: remove only the new re-entrant LOAD
        # action-service barrier before verifying the frozen B5m history.
        # Keep the original SHA literal and all older inverse checks strict.
        header = b'#include "esp_native_transition_presentation.h"\n'
        barrier = b"""    /* In-game LOAD may replace the entire session inside HUB SELECT. The
     * surrounding old action tick can still reach this producer once after
     * SessionCoordinator_reset(), before the new checkpoint's FIRST_FRAME.
     * Do not ensure monsters or ask the new history owner to admit an old
     * action while the loading presentation has not armed resident PAK.
     * Existing normal first-map and post-cache admission are unchanged. */
    if (!EspAssetPack_isResident() &&
        EspNativeTransitionPresentation_isLoadingActive()) {
        printf("[MONSTERSTATE] LOAD-BARRIER owner=transition phase=pre-resident admission=deferred mutation=no\\n");
        return 1;
    }

"""
        assert data.count(header) == 1, "CYD LOAD header drift"
        assert data.count(barrier) == 1, "CYD LOAD barrier drift"
        data = data.replace(header, b"", 1).replace(barrier, b"", 1)
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == (
            "c77295f74a9e170ab615b7c51025de775737fa87"
        ), "CYD LOAD original monsterState blob identity drift"
    elif name == "esp_native_gameplay_monster_position.c":
        headers = (
            b'#include "esp_native_subtype7_spatial.h"\n',
            b'#include "esp_native_subtype7_owner.h"\n',
        )
        tail = b"\n/* Subtype7 first-birth is a relocation of existing hidden records"
        if tail not in data:
            assert all(header not in data for header in headers), "subtype7 position partial-merge drift"
            return data
        assert data.count(tail) == 1, "subtype7 spatial tail drift"
        data = data[:data.index(tail)]
        for header in headers:
            assert data.count(header) == 1, "subtype7 position include drift"
            data = data.replace(header, b"", 1)
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == (
            "2139a053629346bd322d7ea4f814f528a1ba89d1"
        ), "subtype7 position predecessor identity drift"
    return data


def restore_pre_subtype10_rotation_borrows(name: str, data: bytes) -> bytes:
    if name == "esp_native_gameplay_monster_combat.c" and b"DOOMRPG_NATIVE_DEATH_TEST" in data:
        # Invert only the exact opt-in adapter delta before historical oracles.
        for old, new in (
            (b'        (void)EspNativeGameplayHitFeedback_cancel(pending.sequence);\n        hitFxArmed = 0;\n    }\n    memset(&frame, 0, sizeof(frame));\n    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                           (uint8_t)view->viewAngle,\n', b'        (void)EspNativeGameplayHitFeedback_cancel(pending.sequence);\n        hitFxArmed = 0;\n    }\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n    if (preparedNativeRecovery) {\n        printf("[NATIVE-DEATH-TEST] RECOVERY-REQUIRED seq=%u renderer=blocked\\n",\n               (unsigned)pending.sequence);\n        return 0;\n    }\n#endif\n    memset(&frame, 0, sizeof(frame));\n    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                           (uint8_t)view->viewAngle,\n'),
            (b'           (unsigned int)playerFNVAfter,\n           (unsigned int)ammoBefore,\n           (unsigned int)ammoAfter,\n           deathBlast ? "hidden+type1-blast" :\n           lethal ? (gib ? "death4->gib-hidden/250ms+unlink,gibFX-deferred"\n                         : "death4->corpse2/250ms+unlink")\n', b'           (unsigned int)playerFNVAfter,\n           (unsigned int)ammoBefore,\n           (unsigned int)ammoAfter,\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n           preparedNativeDeath ? "native-prepared-hidden" :\n#endif\n           deathBlast ? "hidden+type1-blast" :\n           lethal ? (gib ? "death4->gib-hidden/250ms+unlink,gibFX-deferred"\n                         : "death4->corpse2/250ms+unlink")\n'),
            (b'\n    if (lethal && !deathBlast)\n        recordCommittedDeathHistory(targetBefore.spriteIndex, dropRoll);\n\n    /*\n     * Queue the result text here (legacy stage-2 timing) while the already-armed\n', b'\n    if (lethal && !deathBlast)\n        recordCommittedDeathHistory(targetBefore.spriteIndex, dropRoll);\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n    }\n#endif\n\n    /*\n     * Queue the result text here (legacy stage-2 timing) while the already-armed\n'),
            (b'        if (splashLevelUpSequence != 0U) levelUpPopup = 0;\n    }\n\n    if (lethal && !deathBlast &&\n        dropPlan.outcome == ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN) {\n        if (!EspNativeGameplayMonsterDrop_commit(&dropPlan)) {\n', b'        if (splashLevelUpSequence != 0U) levelUpPopup = 0;\n    }\n\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n    if (!preparedNativeDeath) {\n#endif\n    if (lethal && !deathBlast &&\n        dropPlan.outcome == ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN) {\n        if (!EspNativeGameplayMonsterDrop_commit(&dropPlan)) {\n'),
            (b'                                           (uint8_t)view->viewAngle,\n                                           &frame) ||\n        (pending.weapon == 4U && frame.finalPresented == 0U)) {\n        goto direct_render_rollback;\n    }\n\n', b'                                           (uint8_t)view->viewAngle,\n                                           &frame) ||\n        (pending.weapon == 4U && frame.finalPresented == 0U)) {\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n        if (preparedNativeDeath) {\n            /* The logical transaction was sealed before rendering. Never\n             * undo it on a presentation failure or double-publish its owners. */\n            combatOwner.visualRedrawPending=1U;\n            EspNativeGameplayWeapon_cancelAttack();\n            printf("[NATIVE-DEATH-TEST] FRAME-RECOVERY seq=%u committed=yes\\n",\n                   (unsigned)pending.sequence);\n        } else\n#endif\n        goto direct_render_rollback;\n    }\n\n'),
            (b'                       (unsigned int)pending.spriteIndex);\n                return 1;\n            }\n            combatOwner.view.xpApplied += xp;\n            ++combatOwner.view.kills;\n            combatOwner.view.painSpriteIndex = MONSTER_NO_SPRITE;\n', b'                       (unsigned int)pending.spriteIndex);\n                return 1;\n            }\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n            if (preparedNativeDeath) {\n                const int committed=commitPreparedDirectDeath(target,&targetBefore,\n                    view,&dropPlan,dropRoll);\n                if (committed!=1) {\n                    preparedNativeRecovery=committed<0;\n                    goto direct_render_rollback;\n                }\n                dropMaterialized=dropPlan.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN;\n            }\n#endif\n            combatOwner.view.xpApplied += xp;\n            ++combatOwner.view.kills;\n            combatOwner.view.painSpriteIndex = MONSTER_NO_SPRITE;\n'),
            (b'                    setCorpseReady(previousDeathSprite, 1);\n                }\n            }\n            if (deathBlast) {\n                /* Legacy subtype8 hides immediately, gib or normal death. */\n                setGibbed(target->spriteIndex, 1);\n                setCorpseReady(target->spriteIndex, 0);\n', b'                    setCorpseReady(previousDeathSprite, 1);\n                }\n            }\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n            if (deathBlast || preparedNativeDeath) {\n#else\n            if (deathBlast) {\n#endif\n                /* Legacy subtype8 hides immediately, gib or normal death. */\n                setGibbed(target->spriteIndex, 1);\n                setCorpseReady(target->spriteIndex, 0);\n'),
            (b'                                 roll.totalDamage,\n                                 roll.totalArmorDamage,\n                                 pending.distance);\n            target->alive = 0U;\n            recordDeathOrigin(target, deathBlast ? ESP_SUBTYPE10_DEATH_SPECIAL :\n                (gib ? ESP_SUBTYPE10_DEATH_GIB : ESP_SUBTYPE10_DEATH_NORMAL));\n\n            /* One generic presentation state machine owns every ordinary\n             * monster death. Even overkill/gib deaths first render the recovered\n', b'                                 roll.totalDamage,\n                                 roll.totalArmorDamage,\n                                 pending.distance);\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n            if (!preparedNativeDeath) {\n#endif\n            target->alive = 0U;\n            recordDeathOrigin(target, deathBlast ? ESP_SUBTYPE10_DEATH_SPECIAL :\n                (gib ? ESP_SUBTYPE10_DEATH_GIB : ESP_SUBTYPE10_DEATH_NORMAL));\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n            }\n#endif\n\n            /* One generic presentation state machine owns every ordinary\n             * monster death. Even overkill/gib deaths first render the recovered\n'),
            (b'            deathBlast = EspNativeGameplayActionEngine_prepareDeathBlast(\n                target->spriteIndex, &blastPlan);\n        }\n        if (lethal && specialDeath(target->subtype) && !deathBlast) {\n            *target = targetBefore;\n            (*EspNativeProcessRng_live()) = randomBefore;\n', b'            deathBlast = EspNativeGameplayActionEngine_prepareDeathBlast(\n                target->spriteIndex, &blastPlan);\n        }\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n        preparedNativeDeath = lethal && preparedDirectDeathReady(&targetBefore);\n        if (!preparedNativeDeath)\n#endif\n        if (lethal && specialDeath(target->subtype) && !deathBlast) {\n            *target = targetBefore;\n            (*EspNativeProcessRng_live()) = randomBefore;\n'),
            (b'    int lethal = 0;\n    int gib = 0;\n    int deathBlast = 0;\n    int blastSnapshot = 0;\n    EspNativeGameplayDeathBlastPlan blastPlan = {0};\n    EspNativeGameplayDeathBlastResult blastResult = {0};\n', b'    int lethal = 0;\n    int gib = 0;\n    int deathBlast = 0;\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n    int preparedNativeDeath = 0;\n    int preparedNativeRecovery = 0;\n#endif\n    int blastSnapshot = 0;\n    EspNativeGameplayDeathBlastPlan blastPlan = {0};\n    EspNativeGameplayDeathBlastResult blastResult = {0};\n'),
            (b'    if (runtime == NULL || before == NULL || ioRngCalls == NULL ||\n        outPlan == NULL || outSound == NULL || outDropRoll == NULL ||\n        before->subtype >= MONSTER_SUBTYPE_COUNT || gib > 1U ||\n        (specialDeath(before->subtype) && before->subtype != 8U)) return 0;\n    *outSound = gib != 0U\n        ? 5091U : consumeDeathSound(runtime, before->subtype, ioRngCalls);\n    *outDropRoll = (uint32_t)DoomRPG_randNextInt(EspNativeProcessRng_live());\n', b'    if (runtime == NULL || before == NULL || ioRngCalls == NULL ||\n        outPlan == NULL || outSound == NULL || outDropRoll == NULL ||\n        before->subtype >= MONSTER_SUBTYPE_COUNT || gib > 1U ||\n        (specialDeath(before->subtype) && before->subtype != 8U\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n         && !preparedDirectDeathReady(before)\n#endif\n         )) return 0;\n    *outSound = gib != 0U\n        ? 5091U : consumeDeathSound(runtime, before->subtype, ioRngCalls);\n    *outDropRoll = (uint32_t)DoomRPG_randNextInt(EspNativeProcessRng_live());\n'),
            (b'    return deathSounds[subtype][pick % count];\n}\n\n/* MONSTER-DEATH-P1: shared post-XP, pre-drop-commit stage for the direct\n * and barrel-radius pathways. The CALLER has already applied XP (including\n * any level-up RNG), and still owns the complete world/player/RNG rollback.\n', b'    return deathSounds[subtype][pick % count];\n}\n\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n#include "esp_native_gameplay_prepared_death_test.inc"\n#endif\n\n/* MONSTER-DEATH-P1: shared post-XP, pre-drop-commit stage for the direct\n * and barrel-radius pathways. The CALLER has already applied XP (including\n * any level-up RNG), and still owns the complete world/player/RNG rollback.\n'),
            (b'#include "esp_native_subtype10_death_origin.h"\n#include "esp_native_subtype10_presentation.h"\n#include "esp_native_subtype10_world.h"\n#include "esp_native_gameplay_monster_activation.h"\n#include "esp_native_gameplay_monster_position.h"\n#include "esp_native_monster_sfx_table.h"\n', b'#include "esp_native_subtype10_death_origin.h"\n#include "esp_native_subtype10_presentation.h"\n#include "esp_native_subtype10_world.h"\n#if defined(DOOMRPG_NATIVE_DEATH_TEST) && DOOMRPG_NATIVE_DEATH_TEST\n#include "esp_native_subtype7_world.h"\n#endif\n#include "esp_native_gameplay_monster_activation.h"\n#include "esp_native_gameplay_monster_position.h"\n#include "esp_native_monster_sfx_table.h"\n'),
        ):
            assert data.count(new)==1, "native death test inverse drift"
            data=data.replace(new,old,1)
        assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()=="6ddefa875227f60bf540f0ae277a3fa6a0ba65e9"
    data = restore_pre_subtype7_merge(name, data)
    if name == "esp_native_gameplay_monster_combat.c":
        for old, new in (
            (b'    return 1;\n\nsplash_failed:', b'    if (splashSequenceActive == 0U) commitSplashDeathHistory();\n    return 1;\n\nsplash_failed:'),
            (b'            if (combatOwner.deathSpriteIndex != MONSTER_NO_SPRITE &&\n                combatOwner.deathSpriteIndex != before.spriteIndex)', b'            stageSplashDeathHistory(before.spriteIndex, dropRoll);\n            if (combatOwner.deathSpriteIndex != MONSTER_NO_SPRITE &&\n                combatOwner.deathSpriteIndex != before.spriteIndex)'),
            (b'        splashRollback.random = (*EspNativeProcessRng_live());\n        splashAudioSequence', b'        splashRollback.random = (*EspNativeProcessRng_live());\n        clearSplashHistory();\n        splashAudioSequence'),
            (b'    printf("[MONSTERRADIUS] SEQUENCE-COMMIT', b'    commitSplashDeathHistory();\n    printf("[MONSTERRADIUS] SEQUENCE-COMMIT'),
            (b'    splashSequenceActive = 1U;\n    splashSequenceNumber', b'    clearSplashHistory();\n    splashSequenceActive = 1U;\n    splashSequenceNumber'),
            (b'    combatOwner = splashRollback.combat;\n    splashSequenceActive', b'    combatOwner = splashRollback.combat;\n    clearSplashHistory();\n    splashSequenceActive'),
            (b'        /* Opening cues describe the already presented attack.', b'        stageSplashDeathHistory(targetBefore.spriteIndex, dropRoll);\n        /* Opening cues describe the already presented attack.'),
            (b'static void logFrame(const MonsterCombatPending* pending,', b'/* Capture the already-selected result, not a second RNG draw. Old\n * checkpoints deliberately keep unknown history; no receipt is fabricated. */\nstatic void stageSplashDeathHistory(uint16_t sprite,uint32_t dropRoll) {\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    const EspNativeSubtype10World* history=monsters?\n        EspNativeSubtype10World_view(monsters->sourceArenaFNV1a):NULL;\n    if(!history||!history->lifecycle.orderKnown){\n        if(splashHistoryCount)splashHistoryInvalid=1U;\n        return;\n    }\n    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);\n    if(ordinal<0||splashHistoryCount>=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||\n       (splashHistoryArena&&splashHistoryArena!=monsters->sourceArenaFNV1a)){\n        splashHistoryInvalid=1U;\n        return;\n    }\n    for(uint16_t i=0U;i<splashHistoryCount;++i)\n        if(splashHistory[i].ordinal==(uint8_t)ordinal){\n            splashHistoryInvalid=1U;\n            return;\n        }\n    splashHistoryArena=monsters->sourceArenaFNV1a;\n    splashHistory[splashHistoryCount++]=(EspNativeMonsterDeathHistoryEvent){\n        (uint8_t)ordinal,(uint8_t)dropRoll};\n}\n\nstatic void commitSplashDeathHistory(void) {\n    if(splashHistoryCount||splashHistoryInvalid){\n        const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n        const EspNativeGameplayMonsterPositionView* positions=NULL;\n        const uint16_t* observed=NULL;\n        uint32_t observedCount=0U;\n        EspNativeMonsterDeathHistoryResult result=ESP_MONSTER_DEATH_HISTORY_INVALID;\n        if(!splashHistoryInvalid&&monsters&&monsters->sourceArenaFNV1a==splashHistoryArena&&\n           EspNativeGameplayMonsterPosition_borrow(splashHistoryArena,&positions)&&\n           EspNativeGameplayMonsterActivation_initialOrder(splashHistoryArena,&observed,&observedCount))\n            result=EspNativeSubtype10World_recordCommittedDeaths(splashHistory,splashHistoryCount,\n                monsters,positions,&combatOwner.deathOrigins,observed,observedCount);\n        printf("[MONSTERHISTORY] BATCH count=%u result=%s origin=committed-radius\\n",\n            (unsigned)splashHistoryCount,result==ESP_MONSTER_DEATH_HISTORY_COMMITTED?"COMMIT":"REFUSED");\n    }\n    clearSplashHistory();\n}\n\nstatic void logFrame(const MonsterCombatPending* pending,'),
            (b'    memset(&combatRollbackOwner, 0, sizeof(combatRollbackOwner));', b'    memset(&combatRollbackOwner, 0, sizeof(combatRollbackOwner));\n    clearSplashHistory();'),
            (b'static uint32_t splashSequenceNumber;', b'static uint32_t splashSequenceNumber;\n/* Existing splash journal, not persistent history. One two-byte receipt\n * per immutable roster ordinal; never consumed before splash commit. */\nstatic EspNativeMonsterDeathHistoryEvent splashHistory[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];\nstatic uint32_t splashHistoryArena;\nstatic uint8_t splashHistoryCount, splashHistoryInvalid;\n_Static_assert(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT <= UINT8_MAX,\n               "splash receipt ordinal/count must fit in one byte");\n_Static_assert(sizeof(EspNativeMonsterDeathHistoryEvent)==2U,\n               "splash history receipt must stay compact");\n\nstatic void clearSplashHistory(void) {\n    splashHistoryArena=0U;\n    splashHistoryCount=0U;\n    splashHistoryInvalid=0U;\n}'),
        ):
            assert data.count(new)==1, "radial death history delta drift"
            data=data.replace(new,old,1)
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()=="19307f2bcd1bec3844f724fcf030def14583de5f"
        for old, new in (
            (b'#include "esp_native_subtype10_world.h"\n', b'#include "esp_native_subtype10_world.h"\n#include "esp_native_gameplay_monster_activation.h"\n#include "esp_native_gameplay_monster_position.h"\n'),
            (b'static void logFrame(const MonsterCombatPending* pending,', b'/* Generic combat owns the actual death and drop results. Publish the\n * observation only after its existing irreversible boundary. Old checkpoints\n * remain explicitly UNKNOWN; an unsupported or unmirrored prior mutation\n * leaves the history unchanged and later consumers fail their validation. */\nstatic void recordCommittedDeathHistory(uint16_t sprite,uint32_t dropRoll) {\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    const EspNativeSubtype10World* history=monsters?\n        EspNativeSubtype10World_view(monsters->sourceArenaFNV1a):NULL;\n    if(!history||!history->lifecycle.orderKnown)return;\n    const EspNativeGameplayMonsterPositionView* positions=NULL;\n    const uint16_t* observed=NULL;\n    uint32_t observedCount=0U;\n    EspNativeMonsterDeathHistoryResult result=ESP_MONSTER_DEATH_HISTORY_INVALID;\n    if(EspNativeGameplayMonsterPosition_borrow(monsters->sourceArenaFNV1a,&positions)&&\n       EspNativeGameplayMonsterActivation_initialOrder(monsters->sourceArenaFNV1a,\n           &observed,&observedCount))\n        result=EspNativeSubtype10World_recordCommittedDeath(sprite,dropRoll,\n            monsters,positions,&combatOwner.deathOrigins,observed,observedCount);\n    printf("[MONSTERHISTORY] DEATH sprite=%u result=%s origin=committed-combat\\n",\n        (unsigned)sprite,result==ESP_MONSTER_DEATH_HISTORY_COMMITTED?"COMMIT":"REFUSED");\n}\n\nstatic void logFrame(const MonsterCombatPending* pending,'),
            (b'    /*\n     * Queue the result text here (legacy stage-2 timing) while the already-armed\n', b'    if (lethal && !deathBlast)\n        recordCommittedDeathHistory(targetBefore.spriteIndex, dropRoll);\n\n    /*\n     * Queue the result text here (legacy stage-2 timing) while the already-armed\n'),
        ):
            assert data.count(new)==1, "generic death history delta drift"
            data=data.replace(new,old,1)
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()=="559b3271f13c83fc7c5dd9422eb8bcc6c0ab4aca"
    if name not in ROTATION_BORROWS:
        return data
    blob, body = ROTATION_BORROWS[name]
    body = body.encode()
    assert data.count(body) == 1, (name, "C2b3a borrow delta drift")
    data = data.replace(body, b"", 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == blob, (name, "C2b2-R blob drift")
    return data

def restore_pre_subtype10_world_fresh(name: str, data: bytes) -> bytes:
    if name == "esp_native_gameplay_session.c":
        for old, new in (
            (b'            EspNativeResidentGameplay_service(doomRpgBase);\n            return;\n        }\n\n        failSession("invalid session stage");', b'            EspNativeResidentGameplay_service(doomRpgBase);\n            /* The input body has returned from its commit or rollback. The\n             * subsequent borrow never runs inside speculative rendering. */\n            if(EspNativeResidentGameplay_isActive()&&!sessionState.failed&&\n               sessionState.stage==SESSION_STAGE_ACTIVE){\n                const uint32_t arena=EspNativeSubtype10World_boundArena();\n                reconcileMonsterHistory(arena,EspNativeSubtype10World_view(arena));\n            }\n            return;\n        }\n\n        failSession("invalid session stage");'),
            (b'    sessionState.historyAdmitted=1U;\n    printf("[SUBTYPE10WORLD] BEGIN source=fresh-map', b'    sessionState.historyAdmitted=1U;\n    sessionState.historyObservedCount=(uint8_t)activeCount;\n    printf("[SUBTYPE10WORLD] BEGIN source=fresh-map'),
            (b'        if(bound&&bound->lifecycle.orderKnown==(sessionState.checkpointResume?0U:1U))\n            return 1;', b'        if(bound&&bound->lifecycle.orderKnown==(sessionState.checkpointResume?0U:1U)){\n            if(sessionState.stage==SESSION_STAGE_ACTIVE)\n                reconcileMonsterHistory(runtime->arenaFNV1a,bound);\n            return 1;\n        }'),
            (b'int EspNativeGameplaySession_admitMonsterHistory(void) {', b'/* Import only the append-only visibility owner already published by the\n * running engine. This is a quiescent serialized boundary, not a render\n * callback; the cache avoids roster validation on every idle tick. Legacy\n * checkpoints deliberately keep unknown history. */\nstatic void reconcileMonsterHistory(uint32_t arena,const EspNativeSubtype10World* bound) {\n    if(!bound||!bound->lifecycle.orderKnown||!bound->lifecycle.drops.count)return;\n    const uint16_t* observed=NULL;\n    uint32_t count=0U;\n    if(!EspNativeGameplayMonsterActivation_initialOrder(arena,&observed,&count)||\n       count==sessionState.historyObservedCount||count>=UINT8_MAX||\n       sessionState.historyRejectedCount==(uint8_t)(count+1U))return;\n    const EspNativeSubtype10DeathOrigins* origins=EspNativeSubtype10World_quiescentDeathOrigins(arena);\n    if(!origins)return; /* pending direct or radial combat: retry after closure */\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    const EspNativeGameplayMonsterPositionView* positions=NULL;\n    if(!monsters||monsters->sourceArenaFNV1a!=arena||\n       !EspNativeGameplayMonsterPosition_borrow(arena,&positions))return;\n    EspNativeSubtype10LivingResult result=ESP_SUBTYPE10_LIVING_INVALID;\n    if(count>sessionState.historyObservedCount)\n        result=EspNativeSubtype10World_reconcileObserved(monsters,positions,origins,observed,count);\n    if(result==ESP_SUBTYPE10_LIVING_INVALID){\n        /* Refusal preserves the last proven history. No legacy input gate\n         * or turn counter changes, and no repeated scan/log at this count. */\n        sessionState.historyRejectedCount=(uint8_t)(count+1U);\n        printf("[MONSTERHISTORY] ACTIVATE observed=%u result=REFUSED history=unchanged\\n",\n            (unsigned)count);\n        return;\n    }\n    sessionState.historyObservedCount=(uint8_t)count;\n    sessionState.historyRejectedCount=0U;\n    if(result==ESP_SUBTYPE10_LIVING_COMMITTED)\n        printf("[MONSTERHISTORY] ACTIVATE observed=%u result=COMMIT active=%u\\n",\n            (unsigned)count,(unsigned)bound->lifecycle.activeCount);\n}\n\nint EspNativeGameplaySession_admitMonsterHistory(void) {'),
            (b'    uint8_t historyAdmitted;\n    uint8_t reserved[2];', b'    uint8_t historyAdmitted;\n    uint8_t historyObservedCount;\n    uint8_t historyRejectedCount; /* count + 1; zero means no refusal */'),
        ):
            assert data.count(new)==1, "quiescent observation reconciliation delta drift"
            data=data.replace(new,old,1)
        expected = ("40cf644d3e728a08c27fcd359b4a04dd8a99962b"
                    if b'#include "esp_native_subtype7_owner.h"\n' in data
                    else "310aa02462a1d6304a4b000e2bd6a90165b6fa07")
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == expected
        for old, new in (
            (b'static int settledView(const EspPlayerViewState* view) {', b'/* Admit map-owned history before the session publishes READY. The action\n * chain still authenticates the existing admission on subsequent ticks. */\nstatic int prepareMonsterHistory(DoomRPG_t* doomRpg) {\n    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();\n    if (topology == NULL || !EspMapSpriteTopology_isReady() ||\n        (!sessionState.historyAdmitted && sessionState.checkpointResume) ||\n        (!sessionState.historyAdmitted && topology->enemyCount != 0U &&\n         !EspNativeGameplayMonsterState_ensure(doomRpg))) {\n        EspNativeGameplaySession_failMonsterHistory();\n        return 0;\n    }\n    return EspNativeGameplaySession_admitMonsterHistory();\n}\n\nstatic int settledView(const EspPlayerViewState* view) {'),
            (b'            if (EspNativeResidentGameplay_isActive()) {\n                EspAssetPackResidentStats pack;', b'            if (EspNativeResidentGameplay_isActive()) {\n                if (!prepareMonsterHistory(doomRpg)) return;\n                EspAssetPackResidentStats pack;'),
        ):
            assert data.count(new) == 1, "session readiness delta drift"
            data = data.replace(new, old, 1)
        # On the combined branch, the predecessor still includes the exact
        # additive session hooks. Their inverse checks the common blob below.
        expected = ("484e6a4da5fc97b4247a0081c50e6dcc75734c31"
                    if b'#include "esp_native_subtype7_owner.h"\n' in data
                    else "670647f6767fdb64a7a0e7b416b339693f10c851")
        assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == expected
    data = restore_pre_subtype10_rotation_borrows(name, data)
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
    for name in ROTATION_BORROWS:
        restore_pre_subtype10_rotation_borrows(name, (src / name).read_bytes())
    for name in EDITS:
        restore_pre_subtype10_world_fresh(name, (src / name).read_bytes())
    combat = (src / "esp_native_gameplay_monster_combat.c").read_text()
    pending = combat[combat.index("static int servicePending("):]
    publish = "recordCommittedDeathHistory(targetBefore.spriteIndex, dropRoll);"
    assert pending.count(publish)==1 and combat.count(publish)==1
    assert pending.index("goto direct_render_rollback;", pending.index("if (lethal && !deathBlast &&")) < pending.index(publish)
    assert pending.index("if (!EspNativeGameplayFrame_renderTurn(") < pending.index(publish)
    state = (src / "esp_native_gameplay_monster_state.c").read_text()
    action = state[state.index("int EspNativeGameplayMonsterState_actionService("):state.index("void EspNativeGameplayMonsterState_actionReset(")]
    bind = "EspNativeGameplaySession_admitMonsterHistory()"
    assert action.count(bind) == 2
    assert action.index(bind) < action.index("EspNativeGameplayActionEngine_service(doomRpg)")
    assert action.index("EspNativeGameplayMonsterState_ensure(doomRpg)") < action.rindex(bind) < action.rindex("EspNativeGameplayActionEngine_service(doomRpg)")
    assert action.index("EspNativeGameplaySession_failMonsterHistory()") < action.rindex(bind)
    session = (src / "esp_native_gameplay_session.c").read_text()
    prepare = session.index("if (!prepareMonsterHistory(doomRpg)) return;")
    assert session.index("if (EspNativeResidentGameplay_isActive()) {", session.index("if (sessionState.stage == SESSION_STAGE_GAMEPLAY) {")) < prepare
    assert prepare < session.index("sessionState.stage = SESSION_STAGE_ACTIVE;") < session.index('[ENGINESESSION] READY')
    assert session.count("EspNativeSubtype10World_beginFreshMap(") == 1
    assert session.count("sessionState.historyAdmitted=1U;") == 2
    assert session.index("sessionState.checkpointResume||EspNativeSubtype10World_boundArena()") < session.index("EspNativeSubtype10World_beginFreshMap(")
    assert session.index("EspNativeGameplayMonsterActivation_initialOrder(") < session.index("EspNativeSubtype10World_beginFreshMap(")
    assert session.index("EspNativeSubtype10World_beginLegacyLoad(") < session.rindex("sessionState.historyAdmitted=1U;")
    assert session.index("if(!sessionState.historyAdmitted){") < session.rindex("EspNativeResidentGameplay_service(doomRpgBase);")
