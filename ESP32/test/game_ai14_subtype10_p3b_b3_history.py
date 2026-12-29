"""P3b-b3: exact inverse of bookkeeping-only death-origin additions."""
import hashlib

PAIRS = [
  [
    "#include \"esp_native_gameplay_monster_combat.h\"\n#include \"esp_native_subtype10_death_origin.h\"\n",
    "#include \"esp_native_gameplay_monster_combat.h\"\n"
  ],
  [
    "    uint8_t corpseBits[MONSTER_CORPSE_BITS_BYTES];\n    EspNativeSubtype10DeathOrigins deathOrigins;\n",
    "    uint8_t corpseBits[MONSTER_CORPSE_BITS_BYTES];\n"
  ],
  [
    "/* Same sorted monster roster as MonsterState. Both direct and splash\n * rollback snapshots copy the entire MonsterCombatOwner, including origin.\n * Reset/reconstruction zeroes provenance (checkpoint has no such field). */\n_Static_assert(sizeof(EspNativeSubtype10DeathOrigins) == 25U,\n               \"death origin must fit 100 records in 25 bytes\");\n\nstatic int deathOriginOrdinal(const EspNativeGameplayMonsterRecord* record,\n                              uint16_t* ordinal) {\n    const EspNativeGameplayMonsterView* view =\n        EspNativeGameplayMonsterState_view();\n    if (!record || !ordinal || !view || !view->records ||\n        !combatOwner.view.active || view->count == 0U ||\n        view->count > ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||\n        view->sourceArenaFNV1a != combatOwner.view.sourceArenaFNV1a ||\n        EspNativeGameplayMonsterState_find(record->spriteIndex) != record)\n        return 0;\n    *ordinal = (uint16_t)(record - view->records);\n    return *ordinal < view->count;\n}\n\nstatic void recordDeathOrigin(const EspNativeGameplayMonsterRecord* record,\n                              EspNativeSubtype10DeathOrigin origin) {\n    uint16_t ordinal;\n    if (deathOriginOrdinal(record, &ordinal))\n        (void)EspNativeSubtype10DeathOrigin_write(\n            &combatOwner.deathOrigins, ordinal, origin);\n}\n\nEspNativeSubtype10DeathOrigin EspNativeGameplayMonsterCombat_deathOrigin(\n    uint16_t spriteIndex) {\n    const EspNativeGameplayMonsterRecord* record =\n        EspNativeGameplayMonsterState_find(spriteIndex);\n    uint16_t ordinal;\n    if (!deathOriginOrdinal(record, &ordinal))\n        return ESP_SUBTYPE10_DEATH_INVALID;\n    return EspNativeSubtype10DeathOrigin_classify(\n        &combatOwner.deathOrigins, ordinal, record->alive);\n}\n\nstatic void expirePain(void) {",
    "static void expirePain(void) {"
  ],
  [
    "            target->alive = 0U;\n            recordDeathOrigin(target, deathBlast ? ESP_SUBTYPE10_DEATH_SPECIAL :\n                (gib ? ESP_SUBTYPE10_DEATH_GIB : ESP_SUBTYPE10_DEATH_NORMAL));\n",
    "            target->alive = 0U;\n"
  ],
  [
    "            monster->alive = 0U;\n            recordDeathOrigin(monster, ESP_SUBTYPE10_DEATH_NORMAL);\n",
    "            monster->alive = 0U;\n"
  ]
]

def restore_pre_subtype10_p3b_b3(name, data):
    if name != "esp_native_gameplay_monster_combat.c":
        return data
    from native_immediate_revival_history import restore_pre_native_immediate_revival
    data = restore_pre_native_immediate_revival(name, data)
    from subtype10_world_fresh_history import restore_pre_subtype10_world_fresh
    data = restore_pre_subtype10_world_fresh(name, data)
    # Exact inverse of b5l-c2c2 presentation and sight offer. The frozen
    # c2c1 combat TU must be recovered before all earlier inverse layers.
    for new in (
        "#include \"esp_native_subtype10_presentation.h\"\n#include \"esp_native_monster_sfx_table.h\"\n",
        "/* Game_activate's original sight selection: mType addresses the sound\n * matrix, subtype supplies priority, equal priority retains the first.\n * No RNG even for one variant. This is separate from the existing\n * first-visible audio cohorts and does not change their private RNG. */\nstatic int subtype10SightOffer(const EspNativeGameplayMonsterView* monsters,\n    const EspNativeSubtype10SightCandidate* before,\n    const EspNativeGameplayMonsterRecord* offered,EspNativeSubtype10SightCandidate* out){\n    const EspNativeSubtype10SightCandidate empty={0};\n    if(!monsters||!monsters->sourceArenaFNV1a||!before||!offered||!out||\n       offered->subtype>=14U||offered->mType>=14U)return 0;\n    if(memcmp(before,&empty,sizeof empty)){\n        const int i=EspNativeMonsterLifecycle_ordinal(monsters,before->sprite);\n        if(i<0||before->arena!=monsters->sourceArenaFNV1a||\n           before->subtype>=14U||before->mType>=14U||\n           monsters->records[i].subtype!=before->subtype||\n           monsters->records[i].mType!=before->mType||\n           !EspNativeMonsterSfx_lookup(before->mType,1U))return 0;\n    }\n    *out=*before;\n    if(EspNativeMonsterSfx_lookup(offered->mType,1U)&&\n       (!before->arena||offered->subtype>before->subtype)){\n        out->arena=monsters->sourceArenaFNV1a;\n        out->sprite=offered->spriteIndex;\n        out->subtype=offered->subtype;out->mType=offered->mType;\n    }\n    return 1;\n}\n\nEspNativeSubtype10CloseResult EspNativeGameplayMonsterCombat_closeSubtype10(\n    EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* turn,\n    EspNativeGameplayMonsterRetaliationView* ret,EspNativeMonsterLifecycle* life,\n    EspNativeSubtype10Reservations* claims,const EspNativeGameplayMonsterPositionView* positions,\n    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context,\n    EspNativeSubtype10SightCandidate* sight,EspNativeSubtype10CloseIntent* effect){\n    /* Never initialize/reset an owner here. Player attack/splash transactions\n     * must have settled before an enemy cast can own this boundary. */\n    if(!sight||!EspNativeSubtype10Pending_current(pending,turn,ret,claims)||\n       combatOwner.view.active!=1U||combatOwner.view.sourceArenaFNV1a!=pending->arena||\n       combatOwner.pending.active||splashSequenceActive)return ESP_SUBTYPE10_CLOSE_INVALID;\n    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();\n    const EspNativeGameplayMonsterRecord* target=EspNativeGameplayMonsterState_find(pending->target);\n    EspNativeSubtype10SightCandidate nextSight;\n    if(!target||target->alive||!subtype10SightOffer(monsters,sight,target,&nextSight))\n        return ESP_SUBTYPE10_CLOSE_INVALID;\n    const EspNativeSubtype10CloseResult result=EspNativeSubtype10Close_resolve(\n        pending,turn,ret,life,claims,&combatOwner.deathOrigins,positions,\n        playerX,playerY,readTypes,context,effect);\n    if(result!=ESP_SUBTYPE10_CLOSE_RAISED)return result;\n    /* All fallible work completed. Clear ONLY obsolete target presentation.\n     * Historical gib/DROP-ONCE lives in lifecycle; raw hidden-live visual\n     * remains canonical topology. Do not disturb other monsters' leases. */\n    const uint16_t sprite=effect->target;\n    setCorpseReady(sprite,0);setGibbed(sprite,0);\n    if(combatOwner.deathSpriteIndex==sprite){\n        combatOwner.deathSpriteIndex=MONSTER_NO_SPRITE;\n        combatOwner.deathUntilMs=0U;combatOwner.deathFinalGib=0U;\n    }\n    if(combatOwner.view.painSpriteIndex==sprite){\n        combatOwner.view.painSpriteIndex=MONSTER_NO_SPRITE;combatOwner.painUntilMs=0U;\n    }\n    if(painSoundHoldSprite==sprite){\n        painSoundHoldSprite=MONSTER_NO_SPRITE;painSoundHoldUntilMs=0U;\n    }\n    combatOwner.view.currentMonsterFNV1a=currentMonsterFNV();\n    combatOwner.visualRedrawPending=1U;\n    *sight=nextSight;effect->offerSight=0U;\n    return result;\n}\n\n",
    ):
        new = new.encode("utf-8")
        assert data.count(new) == 1, (name, "P3b-b5l-c2c2 inverse drift")
        data = data.replace(new, b"", 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "cbede464996bcc6071a5f84c7510caf3ad55c4c3", "P3b-b5l-c2c1 parent blob drift"
    # Exact inverse of b5g direct post-render drop rejection. Preserve the
    # frozen b5f combat TU before reversing the older changes.
    for new, old in reversed([
  [
    "    int dropMaterialized = 0;\n    int directDropRejected = 0;\n    int hitFxArmed = 0;\n",
    "    int dropMaterialized = 0;\n    int hitFxArmed = 0;\n"
  ],
  [
    "    memset(&frame, 0, sizeof(frame));\n    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                           (uint8_t)view->viewAngle,\n                                           &frame) ||\n        (pending.weapon == 4U && frame.finalPresented == 0U)) {\n        goto direct_render_rollback;\n    }\n\n    /*\n     * Attack frame succeeded, but ordinary death is still provisional\n     * until its prepared drop commits. The pool is materialized only now;\n     * render failure never needs to undo a slot. The serialized resident\n     * owner does not change arena or admit another writer during the render.\n     */\n",
    "    memset(&frame, 0, sizeof(frame));\n    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                           (uint8_t)view->viewAngle,\n                                           &frame) ||\n        (pending.weapon == 4U && frame.finalPresented == 0U)) {\n        *target = targetBefore;\n        (*EspNativeProcessRng_live()) = randomBefore;\n        (void)EspNativeGameplayPlayerState_restore(&playerBefore);\n        combatOwner = combatRollbackOwner;\n        combatOwner.pending.active = 0U;\n        EspNativeGameplayWeapon_cancelAttack();\n        if (hitFxArmed) {\n            (void)EspNativeGameplayHitFeedback_cancel(pending.sequence);\n            hitFxArmed = 0;\n        }\n        memset(&frame, 0, sizeof(frame));\n        if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                               (uint8_t)view->viewAngle,\n                                               &frame)) {\n            printf(\"[MONSTERCOMBAT] FAILED seq=%u sprite=%u reason=render+rollback-render rngRollback=yes playerRollback=yes monsterRollback=yes\\n\",\n                   (unsigned int)pending.sequence,\n                   (unsigned int)pending.spriteIndex);\n            return 0;\n        }\n        printf(\"[MONSTERCOMBAT] ROLLBACK seq=%u sprite=%u rng=yes player=yes monster=yes frame=%08x\\n\",\n               (unsigned int)pending.sequence,\n               (unsigned int)pending.spriteIndex,\n               (unsigned int)frame.frameAfterFNV);\n        return 1;\n    }\n\n    /*\n     * Attack-frame render succeeded: gameplay rollback is now closed. The\n     * legacy drop pool is materialized only now so a failed attack-frame render\n     * never has to roll back a dynamic slot. No other gameplay service can\n     * modify this serialized owner during the synchronous frame render.\n     */\n"
  ],
  [
    "            /* In the current resident arena the Drop owner rejects an\n             * invalid plan before writing its slot. Restore the direct\n             * journal and recover the frame before reporting failure. */\n            directDropRejected = 1;\n            printf(\"[MONSTERDROP] FAILED seq=%u sprite=%u reason=post-render-commit rollback=direct-journal\\n\",\n                   (unsigned int)pending.sequence,\n                   (unsigned int)pending.spriteIndex);\n            goto direct_render_rollback;\n",
    "            printf(\"[MONSTERDROP] FAILED seq=%u sprite=%u reason=post-render-commit fatal=yes\\n\",\n                   (unsigned int)pending.sequence,\n                   (unsigned int)pending.spriteIndex);\n            return 0;\n"
  ],
  [
    "\ndirect_render_rollback:\n    *target = targetBefore;\n    (*EspNativeProcessRng_live()) = randomBefore;\n    (void)EspNativeGameplayPlayerState_restore(&playerBefore);\n    combatOwner = combatRollbackOwner;\n    combatOwner.pending.active = 0U;\n    EspNativeGameplayWeapon_cancelAttack();\n    if (hitFxArmed) {\n        (void)EspNativeGameplayHitFeedback_cancel(pending.sequence);\n        hitFxArmed = 0;\n    }\n    memset(&frame, 0, sizeof(frame));\n    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,\n                                           (uint8_t)view->viewAngle,\n                                           &frame)) {\n        printf(\"[MONSTERCOMBAT] FAILED seq=%u sprite=%u reason=render+rollback-render rngRollback=yes playerRollback=yes monsterRollback=yes\\n\",\n               (unsigned int)pending.sequence,\n               (unsigned int)pending.spriteIndex);\n        return 0;\n    }\n    printf(\"[MONSTERCOMBAT] ROLLBACK seq=%u sprite=%u rng=yes player=yes monster=yes frame=%08x\\n\",\n           (unsigned int)pending.sequence,\n           (unsigned int)pending.spriteIndex,\n           (unsigned int)frame.frameAfterFNV);\n    /* A rejected prepared drop is an owner-contract failure. Even if\n     * the recovery frame succeeds, retain the previous fail-closed status. */\n    return directDropRejected ? 0 : 1;\n\ndeath_blast_failed:\n",
    "\ndeath_blast_failed:\n"
  ]
]):
        new, old = new.encode("utf-8"), old.encode("utf-8")
        assert data.count(new) == 1, (name, "P3b-b5g inverse drift")
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "715e43bedc3de1fb0ed746fe72a11e2c65a21e1e", "P3b-b5f parent blob drift"
    # Exact inverse of b5e pending-gib/splash correction; preserve the
    # independently frozen b5d blob before reversing the older changes.
    new = "            if (combatOwner.deathSpriteIndex != MONSTER_NO_SPRITE &&\n                combatOwner.deathSpriteIndex != before.spriteIndex) {\n                /* A new splash death replaces the single presentation lease.\n                 * Settle the previous death according to its committed fate,\n                 * exactly as the direct path does, not always as a corpse. */\n                const uint16_t previous = combatOwner.deathSpriteIndex;\n                const int wasGib = combatOwner.deathFinalGib != 0U;\n                setGibbed(previous, wasGib);\n                setCorpseReady(previous, !wasGib);\n            }\n".encode("utf-8")
    old = "            if (combatOwner.deathSpriteIndex != MONSTER_NO_SPRITE &&\n                combatOwner.deathSpriteIndex != before.spriteIndex) {\n                setCorpseReady(combatOwner.deathSpriteIndex, 1);\n            }\n".encode("utf-8")
    assert data.count(new) == 1, (name, "P3b-b5e inverse drift")
    data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "c8d8cae7be601bceda7c64f20a1512c9534929b9", "P3b-b5d parent blob drift"
    for new, old in reversed(PAIRS):
        new, old = new.encode("utf-8"), old.encode("utf-8")
        assert data.count(new) == 1, (name, "P3b-b3 inverse drift")
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == "ee0f80ef793662ea45013f7bf07a4155b5215e4d", "P3b-b3 parent blob drift"
    return data
