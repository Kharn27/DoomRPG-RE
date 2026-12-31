"""Exact P2b inverse for immutable historical SDL-F25/F26 source gates."""
PAIRS = {
  "esp_native_gameplay_monster_turn.c": [
    [
      "        !ready || aiByte<217U) return 0;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(CydTestCrateRng_subtype10MoveArmed(spriteIndex))\n        return cydTestPublishSubtype10Fallback(doomRpg,spriteIndex,sourceTile,aiByte);\n#endif\n    return probeMember(doomRpg,spriteIndex,1)==",
      "        !ready || aiByte<217U) return 0;\n    return probeMember(doomRpg,spriteIndex,1)=="
    ],
    [
      "/* P2b: only a committed native NO-MOVE prefix can admit this fallback.\n * No repeat special/alternate/AI/close draw; combat only, under P1d guard. */\nstatic int cydTestPublishSubtype10Fallback(struct DoomRPG_s* doomRpg,\n    uint16_t spriteIndex,uint16_t sourceTile,uint8_t aiByte){\n    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(spriteIndex);\n    const EspNativeGameplayPlayerState* player=EspNativeGameplayPlayerState_view();\n    const EspPlayerViewState* v=EspPlayerView_view();\n    const EspNativeGameplayMonsterTurnView* delivered=EspNativeGameplayMonsterActivation_turnView();\n    Random_t* rng=EspNativeProcessRng_live();\n    Random_t before,after;\n    MonsterTurnRoll roll;\n    EspNativeSubtype10Preview planned={0};\n    uint16_t link,order;uint8_t type,sub;\n    int32_t x,y;\n    if(!doomRpg||!m||m->subtype!=TURN_SUBTYPE_SPECIAL_AI||!m->alive||\n       !player||!p1Health(player->param1)||!v||!rng||!delivered||\n       delivered->attackProbes!=turnOwner.view.attackProbes||\n       turnOwner.movementGateWeapon!=15U||turnOwner.movementGateBarrel||\n       aiByte!=217U||!CydTestCrateRng_subtype10FallbackReady(spriteIndex)||\n       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order)||\n       type!=TURN_TYPE_ENEMY||sub!=TURN_SUBTYPE_SPECIAL_AI||!order||\n       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=\n        (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||\n       (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=sourceTile||\n       !tileCenter(sourceTile,&x,&y)||\n       !cardinalLosClear(x,y,v->destX,v->destY,spriteIndex))return 0;\n    before=*rng;\n    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;\n    const int ok=rollMonsterAttack(doomRpg,m,player,15U,1U,&roll);\n    after=*rng;*rng=before;\n    if(!EspNativeRngReplayGuard_endAttackProbe(rng,&before)||!ok||\n       roll.rngCalls!=2U||after.nextRand!=before.nextRand+2||\n       memcmp(after.randTable,before.randTable,RANDTABLESIZE))return 0;\n    planned.decision=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK;\n    planned.draws=2U;planned.weapon=15U;planned.loops=1U;\n    planned.alternateBefore=m->alternateAttack^1U;\n    planned.alternateAfter=m->alternateAttack;planned.specialByte=84U;\n    planned.aiByte=aiByte;planned.calcHit=roll.firstCalcHit;\n    planned.damage=roll.totalDamage;planned.armorDamage=roll.totalArmorDamage;\n    planned.hitLoops=roll.hitLoops;planned.missProjectileRng=(uint8_t)roll.missProjectileRngCalls;\n    turnOwner.movementGateStatus=0U;\n    ++turnOwner.view.attackProbes;\n    turnOwner.fallbackProbe=turnOwner.view.attackProbes;\n    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;\n    turnOwner.subtype10Replay.before=before;\n    turnOwner.subtype10Replay.after=after;\n    turnOwner.subtype10Replay.preview=planned;\n    turnOwner.subtype10Replay.probe=turnOwner.view.attackProbes;\n    turnOwner.subtype10Replay.sprite=spriteIndex;\n    turnOwner.subtype10Replay.playerFNV=EspNativeGameplayPlayerState_fingerprint();\n    printf(\"[SUBTYPE10] FALLBACK-ARM probe=%u sprite=%u tile=%u prefixBytes=3 remainingBytes=2 aiReroll=no tieRng=0\\n\",\n           (unsigned)turnOwner.fallbackProbe,(unsigned)spriteIndex,(unsigned)sourceTile);\n    return 1;\n}\n\n/* P1d keeps the P1b diagnostic-only producer.",
      "/* P1d keeps the P1b diagnostic-only producer."
    ]
  ],
  "esp_native_gameplay_monster_movement.c": [
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if(candidate.monster->subtype==MOVE_SUBTYPE_SPECIAL_AI &&\n           !CydTestCrateRng_subtype10NoMovePlan(candidate.monster->spriteIndex,\n              targetX,targetY,movementMaskForSubtype(candidate.monster->subtype),\n              candidate.position->tileIndex,probeRng.calls))return;\n#endif\n        EspNativeGameplayMonsterMovementPublish_captureNoMove(\n            candidate.position,(uint8_t)probeRng.calls);",
      "        EspNativeGameplayMonsterMovementPublish_captureNoMove(\n            candidate.position,(uint8_t)probeRng.calls);"
    ]
  ],
  "esp_native_gameplay_monster_active_sequence.c": [
    [
      "        if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)&&\n           (!transactionStatus||committed||attackAfter!=attackBefore+1U)){\n            const int ok=0;",
      "        if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)){\n            const int ok=transactionStatus&&attackAfter==attackBefore&&\n                CydTestCrateRng_subtype10MoveCommitted(spriteIndex,committed);"
    ],
    [
      "            if(CydTestCrateRng_subtype10MoveArmed(retaliation->lastAttackerSpriteIndex)){\n                const int ok=CydTestCrateRng_subtype10FallbackResolved(retaliation->lastAttackerSpriteIndex);\n                activeSeq.turnInProgress=0U;activeSeq.pauseProbe=0U;\n                if(!ok)++activeSeq.deferredTurns;\n                EspPerfGameP1_abort();\n                printf(\"[SUBTYPE10] FALLBACK-PREFIX %s ordinal=%u delivered=%u suffix=not-executed\\n\",\n                       ok?\"PASS\":\"FAIL\",(unsigned)activeSeq.turnOrdinal,(unsigned)activeSeq.turnDelivered);\n                releaseDeferredDoorVisual(doomRpg,\"subtype10-fallback-fixture\");\n                return;\n            }\n            if(!CydTestCrateRng_subtype10Resume(retaliation->lastAttackerSpriteIndex)){",
      "            if(!CydTestCrateRng_subtype10Resume(retaliation->lastAttackerSpriteIndex)){"
    ]
  ],
  "esp_native_gameplay_monster_retaliation.c": [
    [
      "       ((EspNativeGameplayMonsterTurn_isFallbackProbe(turn->attackProbes)?\n           aiRngCalls!=0U:(aiRngCalls!=1U||aiDecision!=subtype10Plan->preview.aiByte))||",
      "       (aiRngCalls!=1U||aiDecision!=subtype10Plan->preview.aiByte||"
    ],
    [
      "           (EspNativeGameplayMonsterTurn_isFallbackProbe(turn->attackProbes)?\n             (subtype10Plan->preview.draws!=2U||\n              !CydTestCrateRng_subtype10FallbackReady(monster->spriteIndex)):\n             subtype10Plan->preview.draws!=4U)||",
      "           EspNativeGameplayMonsterTurn_isFallbackProbe(turn->attackProbes)||"
    ],
    [
      "    const unsigned draws=EspNativeGameplayMonsterTurn_isFallbackProbe(probe)?2U:3U;\n    printf(\"[SUBTYPE10] REPLAY-CLOSE probe=%u result=%s suffix=%u prefix=retained refill=%u\\n\",\n           (unsigned)probe,ok?\"commit\":\"reject\",draws,\n           (unsigned)(plan->before.nextRand+(int)draws>=RANDTABLESIZE));",
      "    printf(\"[SUBTYPE10] REPLAY-CLOSE probe=%u result=%s suffix=3 prefix=retained refill=%u\\n\",\n           (unsigned)probe,ok?\"commit\":\"reject\",\n           (unsigned)(plan->before.nextRand+3>=RANDTABLESIZE));"
    ]
  ]
}
def restore_pre_subtype10_p2b(name,data):
    for new,old in PAIRS.get(name,[]):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1,(name,"P2b inverse drift")
        data=data.replace(new,old,1)
    return data
