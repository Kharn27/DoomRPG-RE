"""Exact P2a inverse for immutable historical SDL-F25/F26 source gates."""
PAIRS = {
  "esp_native_gameplay_monster_turn.c": [
    [
      "#include \"esp_native_subtype10_replay.h\"\n#include \"cyd_test_crate_rng.h\"\n#endif",
      "#include \"esp_native_subtype10_replay.h\"\n#endif"
    ],
    [
      "/* P2a: publish only the already-qualified special prefix, then transfer\n * the ordinary ranged decision to the existing movement transaction.\n * The fixture has no corpse branch and no refill. Do not admit fallback\n * or an unsupported geometry as a successful move. */\nint EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Move(\n    struct DoomRPG_s* doomRpg,uint16_t spriteIndex) {\n    EspNativeSubtype10Preview planned;\n    MonsterTurnCandidate candidate={0};\n    EspNativeGameplayMonsterRecord* m;\n    const EspPlayerViewState* v=EspPlayerView_view();\n    const EspNativeGameplayMonsterTurnView* delivered;\n    Random_t* rng=EspNativeProcessRng_live();\n    Random_t before,expected;\n    uint16_t link,order;uint8_t type,sub;\n    if(!syncOwner()||!v||!rng||\n       !CydTestCrateRng_subtype10MoveArmed(spriteIndex)||\n       !previewSubtype10Ordinary(doomRpg,spriteIndex,&planned,NULL)||\n       planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE||\n       planned.specialByte<84U||planned.aiByte<217U||planned.draws!=2U||\n       planned.weapon!=15U||planned.loops!=1U||\n       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order))\n        return 0;\n    delivered=EspNativeGameplayMonsterActivation_turnView();\n    if(!delivered||delivered->active!=1U||\n       delivered->sourceArenaFNV1a!=turnOwner.view.sourceArenaFNV1a||\n       delivered->attackProbes!=turnOwner.view.attackProbes)return 0;\n    m=EspNativeGameplayMonsterState_findMutable(spriteIndex);\n    if(!m||m->alternateAttack!=planned.alternateBefore)return 0;\n    candidate.monster=m;\n    candidate.tileIndex=(uint16_t)(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);\n    candidate.weaponId=15U;\n    before=*rng;expected=before;++expected.nextRand;\n    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;\n    if(DoomRPG_randNextByte(rng)!=planned.specialByte){\n        (void)EspNativeRngReplayGuard_finishAttackReplay(rng,&before,NULL,0);return 0;\n    }\n    if(!EspNativeRngReplayGuard_finishAttackReplay(rng,&before,&expected,1))return 0;\n    if(!retainMovementGate(spriteIndex,v,&candidate,\n         ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE,planned.aiByte))return 0;\n    m->alternateAttack=planned.alternateAfter;\n    printf(\"[SUBTYPE10] MOVE-ARM sprite=%u tile=%u special=%u ai=%u alt=%u->%u prefixBytes=1 suffix=shared-movement\\n\",\n           (unsigned)spriteIndex,(unsigned)candidate.tileIndex,(unsigned)planned.specialByte,\n           (unsigned)planned.aiByte,(unsigned)planned.alternateBefore,(unsigned)planned.alternateAfter);\n    return 1;\n}\n\n/* P1d keeps the P1b diagnostic-only producer.",
      "/* P1d keeps the P1b diagnostic-only producer."
    ]
  ],
  "esp_native_gameplay_monster_movement.c": [
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(candidate.monster->subtype==MOVE_SUBTYPE_SPECIAL_AI &&\n       !CydTestCrateRng_subtype10MovePlan(candidate.monster->spriteIndex,targetX,targetY,\n            plan.traceMask,plan.sourceTile,plan.destTile,probeRng.calls))return;\n#endif\n    positionFNVBefore = EspNativeGameplayMonsterPosition_fingerprint();\n    if (!EspNativeGameplayMonsterMovementActivation_prepareCardinalMove(",
      "    positionFNVBefore = EspNativeGameplayMonsterPosition_fingerprint();\n    if (!EspNativeGameplayMonsterMovementActivation_prepareCardinalMove("
    ],
    [
      "            (monster->subtype == MOVE_SUBTYPE_SPECIAL_AI\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n             && !CydTestCrateRng_subtype10MoveArmed(monster->spriteIndex)\n#endif\n            ) ||\n            !EspNativeGameplayMonsterActivation_isActive",
      "            monster->subtype == MOVE_SUBTYPE_SPECIAL_AI ||\n            !EspNativeGameplayMonsterActivation_isActive"
    ],
    [
      "#include \"DoomRPG.h\"\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"cyd_test_crate_rng.h\"\n#endif",
      "#include \"DoomRPG.h\""
    ]
  ],
  "esp_native_gameplay_monster_movement_publish.c": [
    [
      "        (monster->subtype == PUBLISH_MOVE_SPECIAL_AI\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n         && !CydTestCrateRng_subtype10MoveArmed(monster->spriteIndex)\n#endif\n        )) {",
      "        monster->subtype == PUBLISH_MOVE_SPECIAL_AI) {"
    ],
    [
      "#include \"DoomRPG.h\"\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"cyd_test_crate_rng.h\"\n#endif",
      "#include \"DoomRPG.h\""
    ]
  ],
  "esp_native_gameplay_monster_active_sequence.c": [
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        /* Bound P2a to the real ordered prefix through ordinal5. Later\n         * members may see a changed topology; their unrelated decisions\n         * are not part of this fixture. Do not claim a complete full turn. */\n        if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)){\n            const int ok=transactionStatus&&attackAfter==attackBefore&&\n                CydTestCrateRng_subtype10MoveCommitted(spriteIndex,committed);\n            activeSeq.turnInProgress=0U;activeSeq.pauseProbe=0U;\n            if(!ok)++activeSeq.deferredTurns;\n            EspPerfGameP1_abort();\n            printf(\"[SUBTYPE10] MOVE-PREFIX %s ordinal=%u delivered=%u suffix=not-executed\\n\",\n                   ok?\"PASS\":\"FAIL\",(unsigned)activeSeq.turnOrdinal,(unsigned)activeSeq.turnDelivered);\n            releaseDeferredDoorVisual(doomRpg,\"subtype10-move-fixture\");\n            return;\n        }\n#endif\n        if (attackAfter > attackBefore) {",
      "        if (attackAfter > attackBefore) {"
    ],
    [
      "        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI &&\n            CydTestCrateRng_subtype10MoveArmed(spriteIndex))\n            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Move(\n                doomRpg,spriteIndex) ? ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE\n                                    : ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;\n        else if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI)\n            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(",
      "        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI)\n            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack("
    ]
  ]
}
def restore_pre_subtype10_p2a(name,data):
    for new,old in PAIRS.get(name,[]):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1,(name,"P2a inverse drift")
        data=data.replace(new,old,1)
    return data
