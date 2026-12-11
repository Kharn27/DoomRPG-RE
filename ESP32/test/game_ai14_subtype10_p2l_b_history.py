"""Exact P2l-b runner-only source inverses; keep all older source hashes."""
PAIRS = {
  "esp_native_gameplay_monster_movement.c": [
    [
      "    printf(\"[CYDTEST] SUBTYPE10-BLOCKED-NATIVE-CENSUS PASS open=3 blocked=1 topology=exact localPrefix=84 liveRng=0 turns=0 publication=no\\n\");\n    return 1;\n}\n\n/* P2l-b: only the real planner window owns these links. Restore before\n * publishing the no-move suffix, yielding, or touching the renderer. */\ntypedef struct CydSubtype10BlockedLinks_s {\n    EspMapSpriteTopologyRelink tx[2];\n    uint32_t fnv;\n    uint16_t nextOrder;\n    unsigned applied;\n} CydSubtype10BlockedLinks;\n\nstatic int cydSubtype10BlockedRestore(CydSubtype10BlockedLinks* lease) {\n    int ok=1;\n    for(unsigned j=lease->applied;j>0U;--j)\n        if(!EspMapSpriteTopology_rollbackPreparedRelink(&lease->tx[j-1U]))ok=0;\n    lease->applied=0U;\n    const EspMapSpriteTopologyView* t=EspMapSpriteTopology_view();\n    return ok&&t&&t->stateFNV1a==lease->fnv&&t->nextLinkOrder==lease->nextOrder;\n}\n\nstatic int cydSubtype10BlockedBegin(CydSubtype10BlockedLinks* lease) {\n    const EspMapSpriteTopologyView* t=EspMapSpriteTopology_view();\n    const EspPlayerViewState* v=EspPlayerView_view();\n    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(129U);\n    /* Both IDs were independently selected in both P2l-a physical runs.\n     * Reject if the original topology/ownership has since changed. */\n    const uint16_t blockers[2]={25U,44U}, exits[2]={839U,903U};\n    if(!t||!v||v->targetMapId!=3U||v->destX!=352||v->destY!=1632||\n       v->destAngle!=0||!pos||pos->tileIndex!=871U||pos->worldX!=480U||\n       pos->worldY!=1760U||EspNativeGameplayMonsterActivation_count()!=1U||\n       !EspNativeGameplayMonsterActivation_isActive(129U))return 0;\n    lease->fnv=t->stateFNV1a;lease->nextOrder=t->nextLinkOrder;\n    for(unsigned j=0U;j<2U;++j){\n        uint8_t type,sub,baseType,baseSub;\n        uint16_t link,order,baseLink,baseOrder;\n        const uint16_t sprite=blockers[j];\n        const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprite);\n        const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(sprite);\n        if(!m||!m->alive||!p||!EspMapSpriteTopology_getEntity(sprite,&type,&sub,&link,&order)||\n           type!=MOVE_TYPE_ENEMY||!order||\n           (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=\n             (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||\n           p->tileIndex!=(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)||\n           EspNativeGameplayMonsterActivation_isActive(sprite)||\n           EspNativeGameplayMonsterMovementPublish_isProjected(sprite)||\n           !EspMapSpriteTopology_getEntityBase(sprite,&baseType,&baseSub,&baseLink,&baseOrder)||\n           type!=baseType||sub!=baseSub||link!=baseLink||order!=baseOrder)goto reject;\n        const int dx=(int)(p->tileIndex%32U)-7,dy=(int)(p->tileIndex/32U)-27;\n        if(dx*dx+dy*dy<64||\n           !EspMapSpriteTopology_prepareRelink(sprite,exits[j],&lease->tx[j])||\n           !EspMapSpriteTopology_commitPreparedRelink(&lease->tx[j]))goto reject;\n        ++lease->applied;\n        if(!EspMapSpriteTopology_getEntity(sprite,&type,&sub,&link,&order)||\n           type!=MOVE_TYPE_ENEMY||link!=lease->tx[j].linkStateAfter||\n           order!=lease->tx[j].linkOrderAfter)goto reject;\n    }\n    return 1;\nreject:\n    if(!cydSubtype10BlockedRestore(lease))\n        printf(\"[CYDTEST] SUBTYPE10-BLOCKED-LIVE-PLAN FAIL rollback=0\\n\");\n    return 0;\n}\n#endif",
      "    printf(\"[CYDTEST] SUBTYPE10-BLOCKED-NATIVE-CENSUS PASS open=3 blocked=1 topology=exact localPrefix=84 liveRng=0 turns=0 publication=no\\n\");\n    return 1;\n}\n#endif"
    ],
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    CydSubtype10BlockedLinks blockedLease={0};\n    const int blockedFixture=CydTestCrateRng_subtype10BlockedArmed(candidate.monster->spriteIndex);\n    if(blockedFixture&&(rangedTrigger||immediateAttack||targetX!=416||targetY!=1632||\n        probeRng.calls||!CydTestCrateRng_exact(1)||!cydSubtype10BlockedBegin(&blockedLease)))return;\n#endif\n    memset(&plan, 0, sizeof(plan));\n#if DOOMRPG_PERF_GAME_P1",
      "    memset(&plan, 0, sizeof(plan));\n#if DOOMRPG_PERF_GAME_P1"
    ],
    [
      "#endif\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(blockedFixture){\n        const int restored=cydSubtype10BlockedRestore(&blockedLease);\n        const int exact=restored&&planStatus==0&&plan.sourceTile==871U&&\n            plan.traceMask==0xfb87U&&!plan.visitCount&&!plan.tieRandUsed&&\n            !plan.deltaX&&!plan.deltaY&&!probeRng.calls&&!probeRng.boundary&&\n            !memcmp(&probeRng.state,&liveRandomBefore,sizeof liveRandomBefore)&&\n            CydTestCrateRng_exact(1);\n        printf(\"[CYDTEST] SUBTYPE10-BLOCKED-LIVE-PLAN %s sprite=129 north=25 south=44 source=871 dest=871 status=%d visits=%u suffixRng=%u tieUsed=%u restored=%u\\n\",\n            exact?\"PASS\":\"FAIL\",planStatus,(unsigned)plan.visitCount,\n            (unsigned)probeRng.calls,(unsigned)plan.tieRandUsed,(unsigned)restored);\n        if(!exact)return;\n    }\n#endif\n    if (originPlaneClear != 0U || originPlaneBlocked != 0U) {",
      "#endif\n    if (originPlaneClear != 0U || originPlaneBlocked != 0U) {"
    ]
  ],
  "esp_native_gameplay_monster_movement_publish.c": [
    [
      "    result->rngCalls=calls;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(CydTestCrateRng_subtype10BlockedArmed(before->spriteIndex)){\n        if(strcmp(trigger,\"NO-IMMEDIATE-ATTACK\")!=0||boundaryPrepared||\n           !CydTestCrateRng_subtype10BlockedPublished(before->spriteIndex,calls))return 0;\n        printf(\"[CYDTEST] SUBTYPE10-BLOCKED-LIVE-PUBLISH PASS sprite=129 tile=871 suffixRng=0 tieRng=0 fallback=none move=0\\n\");\n    }\n#endif\n    printf(\"[AI14NOMOVE] COMMIT",
      "    result->rngCalls=calls;\n    printf(\"[AI14NOMOVE] COMMIT"
    ]
  ],
  "esp_native_gameplay_monster_active_sequence.c": [
    [
      "        if(CydTestCrateRng_subtype10BlockedArmed(spriteIndex)){\n            if(!transactionStatus||committed||attackAfter!=attackBefore||\n               activationCount!=1U||activeSeq.turnOrdinal!=1U||activeSeq.turnDelivered!=1U||\n               !CydTestCrateRng_subtype10BlockedDelivered(spriteIndex)){\n                ++activeSeq.deferredTurns;activeSeq.turnInProgress=0U;\n                EspPerfGameP1_abort();\n                printf(\"[CYDTEST] SUBTYPE10-BLOCKED-LIVE-COMMIT FAIL\\n\");\n                releaseDeferredDoorVisual(doomRpg,\"subtype10-blocked-fixture\");\n                return;\n            }\n            printf(\"[CYDTEST] SUBTYPE10-BLOCKED-LIVE-COMMIT PASS ordinal=1 delivered=1 memberRng=1 probes=0 movement=none\\n\");\n        }else if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)&&\n           CydTestCrateRng_subtype10PathPrefix()>=0&&transactionStatus&&",
      "        if(CydTestCrateRng_subtype10MoveArmed(spriteIndex)&&\n           CydTestCrateRng_subtype10PathPrefix()>=0&&transactionStatus&&"
    ]
  ]
}

def restore_pre_subtype10_p2l_b(name,data):
    pairs=PAIRS.get(name,[])
    # Both F25/F26 and the nested PERF-GAME history can call this inverse.
    # An already restored source must remain unchanged; partial inverse drift
    # still fails exact anchor counts and the caller's frozen blob SHA.
    if not any(new.encode() in data for new,old in pairs):
        return data
    for new,old in reversed(pairs):
        new,old=new.encode(),old.encode()
        assert data.count(new)==1,(name,"P2l-b inverse drift")
        data=data.replace(new,old,1)
    return data
