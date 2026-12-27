/* Included only by MonsterCombat in the explicit qualification profile.
 * This adapter uses existing native family, placement, drop and lifecycle
 * owners. It defines no new placement, combat, RNG or presentation rules.
 * The profile must not save a newly committed unpersisted family history. */
typedef struct PreparedDirectDeathScratch_s {
    EspNativeSubtype10Subtype7Journal history;
    EspNativeSubtype7BirthBatch births;
    EspNativeSubtype7SpatialJournal spatial;
    EspNativeGameplayMonsterDropSnapshot drop;
} PreparedDirectDeathScratch;

/* Single serialized scratch owner; no heap and not nested below rendering. */
static PreparedDirectDeathScratch preparedDirectScratch;

static int preparedDirectDeathReady(const EspNativeGameplayMonsterRecord* before) {
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const EspNativeSubtype10World* history=monsters?
        EspNativeSubtype10World_view(monsters->sourceArenaFNV1a):NULL;
    EspNativeSubtype7PairState pair;
    const EspNativeGameplayMonsterRecord* root=before?
        EspNativeGameplayMonsterState_find(before->spriteIndex):NULL;
    return before && root && root->alive==1U && root->subtype==before->subtype &&
        root->defTile==before->defTile &&
        combatOwner.pending.active && combatOwner.pending.spriteIndex==root->spriteIndex &&
        history && history->lifecycle.orderKnown && !preparedDirectScratch.history.open &&
        EspNativeSubtype7Owner_find(monsters->sourceArenaFNV1a,root->spriteIndex,&pair)==ESP_NATIVE_SUBTYPE7_ROLE_PARENT &&
        !pair.flags &&
        EspNativeGameplayMonsterPosition_borrow(monsters->sourceArenaFNV1a,&positions) &&
        EspNativeSubtype10Reservations_valid(&history->reservations,&history->lifecycle,
            monsters,positions,&combatOwner.deathOrigins);
}

/* 1 sealed, 0 exact refusal, -1 recovery required. Player/HP/RNG/visual
 * inverses outside this adapter remain with servicePending's direct journal. */
static int commitPreparedDirectDeath(EspNativeGameplayMonsterRecord* target,
    const EspNativeGameplayMonsterRecord* before,const EspPlayerViewState* view,
    const EspNativeGameplayMonsterDropSpawnPlan* dropPlan,uint32_t dropRoll) {
    PreparedDirectDeathScratch* tx=&preparedDirectScratch;
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    int spatial=0,exact=1,dropChanged=0,batchReady=0;
    uint8_t classify=0U;
    if (!target || !view || !dropPlan || !preparedDirectDeathReady(before) ||
        target->spriteIndex!=before->spriteIndex ||
        (dropPlan->outcome!=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN &&
         dropPlan->outcome!=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NONE) ||
        dropPlan->sourceArenaFNV1a!=monsters->sourceArenaFNV1a || dropPlan->dropRoll!=dropRoll ||
        view->destX<0 || view->destY<0 || view->destX>=2048 || view->destY>=2048 ||
        !EspNativeGameplayMonsterPosition_borrow(monsters->sourceArenaFNV1a,&positions) ||
        !EspNativeGameplayMonsterDrop_snapshot(&tx->drop)) return 0;
    const uint16_t playerTile=(uint16_t)((view->destY>>6)*32+(view->destX>>6));
    if (!EspNativeSubtype10World_beginDeathJournal(monsters,positions,
            &combatOwner.deathOrigins,&tx->history)) return 0;
    if (!EspNativeSubtype7BirthBatch_begin(&tx->births)) goto rejected;
    batchReady=1;
    if (!EspNativeSubtype10World_deferSubtype7Placement(&tx->history,target->spriteIndex,
            dropRoll,monsters,positions,&combatOwner.deathOrigins,&classify)) goto rejected;
    target->alive=0U;
    recordDeathOrigin(target,ESP_SUBTYPE10_DEATH_SPECIAL);
    if (dropPlan->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN) {
        dropChanged=1;
        if (!EspNativeGameplayMonsterDrop_commit(dropPlan)) goto rejected;
    }
    const EspNativeSubtype7JointResult staged=EspNativeSubtype7World_stagePrepared(
        target->spriteIndex,playerTile,&tx->history,&tx->births,
        &combatOwner.deathOrigins,&tx->spatial);
    spatial=staged==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED||
        staged==ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
    if (staged!=ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED) goto rejected;
    if (EspNativeSubtype7World_commitPrepared(&tx->history,&tx->births,
            &combatOwner.deathOrigins)!=ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED) goto rejected;
    printf("[NATIVE-DEATH-TEST] COMMIT sprite=%u arena=%08x first=%u second=%u drop=%u history=sealed\n",
        (unsigned)target->spriteIndex,(unsigned)monsters->sourceArenaFNV1a,
        (unsigned)tx->spatial.topology.firstTile,(unsigned)tx->spatial.topology.secondTile,
        (unsigned)dropPlan->outcome);
    return 1;

rejected:
    if (batchReady) {
        EspNativeSubtype7Catalog actual;
        if (!EspNativeSubtype7Owner_snapshot(&actual)) exact=0;
        else if (memcmp(&actual,&tx->births.owner.before,sizeof actual)) {
            if (!EspNativeSubtype7BirthBatch_rollback(&tx->births) ||
                !EspNativeSubtype7Owner_snapshot(&actual) ||
                memcmp(&actual,&tx->births.owner.before,sizeof actual)) exact=0;
        }
    }
    if (spatial && EspNativeSubtype7Spatial_undo(&tx->spatial)!=ESP_NATIVE_SUBTYPE7_JOINT_RESTORED)
        exact=0;
    if (dropChanged && !EspNativeGameplayMonsterDrop_restore(&tx->drop)) exact=0;
    *target=*before;
    combatOwner.deathOrigins=combatRollbackOwner.deathOrigins;
    if (tx->history.open) {
        if (tx->history.reserved) {
            if (!EspNativeSubtype10World_rollbackSubtype7(&tx->history,monsters,positions,
                    &combatOwner.deathOrigins)) exact=0;
        } else if (!EspNativeSubtype10World_abortSubtype7(&tx->history)) exact=0;
    }
    printf("[NATIVE-DEATH-TEST] REFUSED sprite=%u exact=%s\n",
        (unsigned)before->spriteIndex,exact?"yes":"NO");
    return exact?0:-1;
}
