"""Reverse precisely the P1d scoped replay integration before SDL-F25/F26.

Every replacement is uniquely counted; frozen original Git hashes remain
unchanged. Unexpected bytes in other regions still fail the historic gate.
"""
PAIRS = {
  "esp_native_gameplay_monster_turn.c": [
    [
      "    return 1;\n}\n\nconst EspNativeSubtype10ReplayPlan* EspNativeGameplayMonsterTurn_cydTestReplayPlan(\n    uint32_t probe, uint16_t sprite) {\n    return turnOwner.view.active!=0U&&probe!=0U&&\n           probe==turnOwner.view.attackProbes&&probe==turnOwner.subtype10Replay.probe&&\n           sprite==turnOwner.subtype10Replay.sprite?\n           &turnOwner.subtype10Replay:NULL;\n}\n#endif\n\nEspNativeGameplayMonsterMemberProbeStatus",
      "    return 1;\n}\n#endif\n\nEspNativeGameplayMonsterMemberProbeStatus",
      1
    ],
    [
      "    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;\n    turnOwner.subtype10Replay.before=*rng;\n    turnOwner.subtype10Replay.after=afterSuffix;\n    turnOwner.subtype10Replay.preview=planned;\n    turnOwner.subtype10Replay.probe=turnOwner.view.attackProbes;\n    turnOwner.subtype10Replay.sprite=spriteIndex;\n    turnOwner.subtype10Replay.playerFNV=EspNativeGameplayPlayerState_fingerprint();\n    printf(\"[SUBTYPE10] ATTACK-ARM",
      "    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;\n    printf(\"[SUBTYPE10] ATTACK-ARM",
      1
    ],
    [
      "       !previewSubtype10Ordinary(doomRpg,spriteIndex,&planned,&afterSuffix) ||",
      "       !EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(\n           doomRpg,spriteIndex,&planned) ||",
      1
    ],
    [
      "    Random_t before, expected, afterSuffix;\n    if(!syncOwner() || rng==NULL) return 0;",
      "    Random_t before, expected;\n    if(!syncOwner() || rng==NULL) return 0;",
      1
    ],
    [
      "/* P1d keeps the P1b diagnostic-only producer. The special byte commits\n * separately; the ordinary suffix has its own persistent replay plan.\n * Movement, corpse selection and production admission remain closed. */",
      "/* P1b physical admission: real ordered producer, bounded to the already\n * qualified direct-player, no-refill ordinary attack. Special selection,\n * movement are not yet owned. The existing retaliation/pain owner maps\n * weapon15 subtype10 to logical187. Only the diagnostic lease calls\n * this leaf, so no partial subtype10 AI is admitted in normal firmware. */",
      1
    ],
    [
      "    return 1;\n}\n\nint EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(\n    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,\n    EspNativeSubtype10Preview* out) {\n    return previewSubtype10Ordinary(doomRpg,spriteIndex,out,NULL);\n}\n\nstatic int syncOwner(void) {",
      "    return 1;\n}\n\nstatic int syncOwner(void) {",
      1
    ],
    [
      "    {\n        const int end=before.nextRand+(int)out->draws;\n        const int crossed=end>=RANDTABLESIZE;\n        ok=ok&&out->draws>0U&&out->draws<=4U&&\n            rng->nextRand==(crossed?end-(RANDTABLESIZE-1):end)&&\n            (crossed?expectedAfter!=NULL:\n             memcmp(rng->randTable,before.randTable,RANDTABLESIZE)==0);\n        if(ok&&expectedAfter!=NULL)*expectedAfter=*rng;\n    }\n    *rng=before;",
      "    ok=ok&&rng->nextRand==before.nextRand+(int)out->draws&&\n        memcmp(rng->randTable,before.randTable,RANDTABLESIZE)==0;\n    *rng=before;",
      1
    ],
    [
      "       rng->nextRand>(expectedAfter!=NULL?RANDTABLESIZE-2:RANDTABLESIZE-5)||",
      "       rng->nextRand>RANDTABLESIZE-5||",
      1
    ],
    [
      "/* Public preview remains bounded and non-refilling. The diagnostic live\n * producer can additionally own an exact post-suffix state and reservation.\n * The special prefix itself may not cross the refill boundary in P1d. */\nstatic int previewSubtype10Ordinary(\n    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,\n    EspNativeSubtype10Preview* out, Random_t* expectedAfter) {",
      "/* This leaf is deliberately not yet wired to ActiveSequence. The ordinary\n * weapon is identical in both variants, but the prospective pose alternates.\n * Use the real native combat and LOS leaves; do not publish their result.\n * The no-refill admission avoids creating a hidden generator reservation\n * until the eventual live prefix transaction owns its whole continuation. */\nint EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(\n    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,\n    EspNativeSubtype10Preview* out) {",
      1
    ],
    [
      "    uint8_t movementGateBarrel;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    EspNativeSubtype10ReplayPlan subtype10Replay;\n#endif\n} MonsterTurnOwner;",
      "    uint8_t movementGateBarrel;\n} MonsterTurnOwner;",
      1
    ],
    [
      "#include \"esp_native_rng_replay_guard.h\"\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"esp_native_subtype10_replay.h\"\n#endif\n",
      "#include \"esp_native_rng_replay_guard.h\"\n",
      1
    ]
  ],
  "esp_native_gameplay_monster_retaliation.c": [
    [
      "        memcmp(EspNativeProcessRng_live(), &randomAfterRoll, sizeof(randomAfterRoll)) != 0 ||\n        !RETALIATION_CLOSE_REPLAY()) {\n        int renderChangedRng",
      "        memcmp(EspNativeProcessRng_live(), &randomAfterRoll, sizeof(randomAfterRoll)) != 0) {\n        int renderChangedRng",
      1
    ],
    [
      "        if(!RETALIATION_CLOSE_REPLAY()){\n            RETALIATION_RESTORE_RNG();\n            return;\n        }\n        dodgeQueued = EspNativeGameplayActionEngine_queueTextFeedback(",
      "        dodgeQueued = EspNativeGameplayActionEngine_queueTextFeedback(",
      1
    ],
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    /* P1d only owns the nonlethal player transaction. Do not silently\n     * admit dog/terminal death owners into the new refill contract. */\n    if(subtype10Plan!=NULL&&healthAfter==0U&&roll.hitLoops!=0U){\n        RETALIATION_RESTORE_RNG();\n        return;\n    }\n#endif\n\n    /* Attribute the impact to THIS resolved attacker, including its final",
      "    /* Attribute the impact to THIS resolved attacker, including its final",
      1
    ],
    [
      "    randomAfterRoll = (*EspNativeProcessRng_live());\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(subtype10Plan!=NULL&&\n       (aiRngCalls!=1U||aiDecision!=subtype10Plan->preview.aiByte||\n        roll.rngCalls!=2U||roll.firstCalcHit!=subtype10Plan->preview.calcHit||\n        roll.hitLoops!=subtype10Plan->preview.hitLoops||\n        roll.totalDamage!=subtype10Plan->preview.damage||\n        roll.totalArmorDamage!=subtype10Plan->preview.armorDamage||\n        roll.missProjectileRngCalls!=subtype10Plan->preview.missProjectileRng||\n        memcmp(&randomAfterRoll,&subtype10Plan->after,sizeof randomAfterRoll)!=0)){\n        RETALIATION_RESTORE_RNG();\n        return;\n    }\n#endif\n    if (dogCandidate",
      "    randomAfterRoll = (*EspNativeProcessRng_live());\n    if (dogCandidate",
      1
    ],
    [
      "RETALIATION_RESTORE_RNG();",
      "(*EspNativeProcessRng_live()) = randomBefore;",
      12
    ],
    [
      "    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    if(monster->subtype==10U){\n        uint16_t barrelSprite,barrelTile;\n        if(subtype10Plan==NULL||weaponId!=15U||loops!=1U||dogCandidate!=0U||\n           EspNativeGameplayMonsterTurn_isFallbackProbe(turn->attackProbes)||\n           EspNativeGameplayMonsterTurn_barrelTarget(turn->attackProbes,&barrelSprite,&barrelTile)||\n           monster->alternateAttack!=subtype10Plan->preview.alternateAfter||\n           playerFNVBefore!=subtype10Plan->playerFNV||\n           memcmp(&randomBefore,&subtype10Plan->before,sizeof randomBefore)!=0||\n           !EspNativeRngReplayGuard_beginAttackProbe(EspNativeProcessRng_live())){\n            rejectSubtype10Replay(turn->attackProbes,\"suffix-admission\");\n            return;\n        }\n        replayOpen=1;\n    }\n#endif\n\n    /* Replay",
      "    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();\n\n    /* Replay",
      1
    ],
    [
      "               (unsigned int)weaponId);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if(subtype10Plan!=NULL)rejectSubtype10Replay(turn->attackProbes,\"weapon-not-owned\");\n#endif\n        return;\n    }\n\n    randomBefore =",
      "               (unsigned int)weaponId);\n        return;\n    }\n\n    randomBefore =",
      1
    ],
    [
      "               (unsigned int)turn->lastAttackerSpriteIndex);\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if(subtype10Plan!=NULL)rejectSubtype10Replay(turn->attackProbes,\"attacker-not-live\");\n#endif\n        return;\n    }\n\n    /* Player_pain()",
      "               (unsigned int)turn->lastAttackerSpriteIndex);\n        return;\n    }\n\n    /* Player_pain()",
      1
    ],
    [
      "               reasonName(turn->lastReason));\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if(subtype10Plan!=NULL)rejectSubtype10Replay(turn->attackProbes,\"unsettled-player\");\n#endif\n        return;\n    }\n\n    monster = EspNativeGameplayMonsterState_find",
      "               reasonName(turn->lastReason));\n        return;\n    }\n\n    monster = EspNativeGameplayMonsterState_find",
      1
    ],
    [
      "               reasonName(turn->lastReason));\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if(subtype10Plan!=NULL)rejectSubtype10Replay(turn->attackProbes,\"not-ready\");\n#endif\n        return;\n    }\n\n    playerView = EspPlayerView_view();",
      "               reasonName(turn->lastReason));\n        return;\n    }\n\n    playerView = EspPlayerView_view();",
      1
    ],
    [
      "    retaliationView.lastAttackerSpriteIndex = turn->lastAttackerSpriteIndex;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    subtype10Plan=EspNativeGameplayMonsterTurn_cydTestReplayPlan(\n        turn->attackProbes,turn->lastAttackerSpriteIndex);\n#endif\n\n    if (doomRpg",
      "    retaliationView.lastAttackerSpriteIndex = turn->lastAttackerSpriteIndex;\n\n    if (doomRpg",
      1
    ],
    [
      "    uint8_t dogHpAfter = 0U;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    const EspNativeSubtype10ReplayPlan* subtype10Plan=NULL;\n    int replayOpen=0;\n#endif\n",
      "    uint8_t dogHpAfter = 0U;\n",
      1
    ],
    [
      "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\nuint32_t EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe(void) {\n    return rejectedSubtype10Probe;\n}\n\n/* The special prefix is already committed. Roll back only the suffix, and\n * retain the exact reserved refill for a subsequent real consumer. */\nstatic void rejectSubtype10Replay(uint32_t probe, const char* cause) {\n    rejectedSubtype10Probe=probe;\n    printf(\"[SUBTYPE10] REPLAY-REJECT probe=%u cause=%s prefix=retained\\n\",\n           (unsigned)probe,cause);\n}\nstatic void restoreRetaliationRng(const Random_t* before,\n                                  const EspNativeSubtype10ReplayPlan* plan,\n                                  int* open, uint32_t probe) {\n    Random_t* rng=EspNativeProcessRng_live();\n    int exact=1;\n    if(*open){\n        exact=EspNativeRngReplayGuard_finishAttackReplay(rng,before,NULL,0);\n        *open=0;\n    }else{\n        *rng=*before;\n    }\n    if(plan!=NULL){\n        rejectSubtype10Replay(probe,exact?\"suffix-rollback\":\"suffix-guard-failure\");\n    }\n}\nstatic int closeSubtype10Replay(const Random_t* before,\n                                 const EspNativeSubtype10ReplayPlan* plan,\n                                 int* open, uint32_t probe) {\n    int ok;\n    if(plan==NULL)return 1;\n    if(!*open)return 0;\n    *open=0;\n    ok=EspNativeRngReplayGuard_finishAttackReplay(\n        EspNativeProcessRng_live(),before,&plan->after,1);\n    printf(\"[SUBTYPE10] REPLAY-CLOSE probe=%u result=%s suffix=3 prefix=retained refill=%u\\n\",\n           (unsigned)probe,ok?\"commit\":\"reject\",\n           (unsigned)(plan->before.nextRand+3>=RANDTABLESIZE));\n    if(!ok)rejectSubtype10Replay(probe,\"suffix-close\");\n    return ok;\n}\n#define RETALIATION_RESTORE_RNG() restoreRetaliationRng(&randomBefore,subtype10Plan,&replayOpen,turn->attackProbes)\n#define RETALIATION_CLOSE_REPLAY() closeSubtype10Replay(&randomBefore,subtype10Plan,&replayOpen,turn->attackProbes)\n#else\n#define RETALIATION_RESTORE_RNG() ((*EspNativeProcessRng_live()) = randomBefore)\n#define RETALIATION_CLOSE_REPLAY() 1\n#endif\n\nvoid EspNativeGameplayMonsterRetaliation_service(struct DoomRPG_s* doomRpgBase) {",
      "void EspNativeGameplayMonsterRetaliation_service(struct DoomRPG_s* doomRpgBase) {",
      1
    ],
    [
      "        waitingVisualProbe = 0U;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        rejectedSubtype10Probe = 0U;\n#endif\n        retaliationView.sourceArenaFNV1a",
      "        waitingVisualProbe = 0U;\n        retaliationView.sourceArenaFNV1a",
      1
    ],
    [
      "    waitingVisualProbe = 0U;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n    rejectedSubtype10Probe = 0U;\n#endif\n    retaliationView.lastAttackerSpriteIndex = RETALIATION_NO_SPRITE;",
      "    waitingVisualProbe = 0U;\n    retaliationView.lastAttackerSpriteIndex = RETALIATION_NO_SPRITE;",
      1
    ],
    [
      "static uint32_t waitingVisualProbe;\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\nstatic uint32_t rejectedSubtype10Probe;\n#endif\n",
      "static uint32_t waitingVisualProbe;\n",
      1
    ],
    [
      "#include \"esp_native_gameplay_monster_turn.h\"\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"esp_native_subtype10_replay.h\"\n#endif\n",
      "#include \"esp_native_gameplay_monster_turn.h\"\n",
      1
    ]
  ],
  "esp_native_gameplay_monster_active_sequence.c": [
    [
      "            retaliation = EspNativeGameplayMonsterRetaliation_view();\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n            if(EspNativeGameplayMonsterRetaliation_cydTestRejectedProbe()==activeSeq.pauseProbe){\n                ++activeSeq.deferredTurns;\n                activeSeq.turnInProgress=0U;\n                activeSeq.pauseProbe=0U;\n                EspPerfGameP1_abort();\n                releaseDeferredDoorVisual(doomRpg,\"subtype10-suffix-rollback\");\n                return;\n            }\n#endif\n            if (retaliation == NULL ||",
      "            retaliation = EspNativeGameplayMonsterRetaliation_view();\n            if (retaliation == NULL ||",
      1
    ],
    [
      "#include \"esp_native_gameplay_monster_retaliation.h\"\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"esp_native_subtype10_replay.h\"\n#endif\n",
      "#include \"esp_native_gameplay_monster_retaliation.h\"\n",
      1
    ]
  ]
}

def restore_pre_subtype10_p1d(name, data):
    for new, old, count in PAIRS.get(name, []):
        new, old = new.encode("utf-8"), old.encode("utf-8")
        assert data.count(new) == count, (name, "P1d exact inverse drift", new[:120])
        data = data.replace(new, old)
    return data
