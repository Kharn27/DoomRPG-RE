/* One serialized radius transaction uses the existing common death journal
 * and birth catalog. The caller already owns HP, XP, drop, combat and RNG
 * before-images. Spatial receipts are the only additional mutable inverse. */
typedef struct {
    EspNativeSubtype10Subtype7Journal history;
    EspNativeSubtype7BirthBatch births;
    EspNativeSubtype7SpatialJournal spatial[ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY];
    EspNativeGameplayMonsterRecord blastRoot;
    uint8_t spatialCount, batchReady, haveBlastRoot;
} RadiusDeaths;

static RadiusDeaths radiusDeaths;

static int resetRadiusDeaths(void) {
    if (radiusDeaths.history.open || radiusDeaths.spatialCount) return 0;
    memset(&radiusDeaths, 0, sizeof radiusDeaths);
    return 1;
}

static void rememberSplashRoot(const EspNativeGameplayMonsterRecord* before) {
    radiusDeaths.blastRoot = *before;
    radiusDeaths.haveBlastRoot = 1U;
}

/* Authenticate the ORIGINAL before-image, not the live partially damaged
 * roster. On a direct death blast the root was already dead at snapshot time;
 * only the copied root row and its origin need the direct before-image.
 * No live owner is touched by this temporary read-only baseline. */
static int radiusBaseline(int rollback) {
    const EspNativeGameplayMonsterView* live=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    if (!live || live->sourceArenaFNV1a!=splashRollback.monsters.sourceArenaFNV1a ||
        live->count!=splashRollback.monsters.count ||
        !EspNativeGameplayMonsterPosition_borrow(live->sourceArenaFNV1a,&positions))
        return 0;
    EspNativeGameplayMonsterView baseline=*live;
    baseline.records=splashRollback.monsters.records;
    baseline.stateFNV1a=splashRollback.monsters.stateFNV1a;
    const EspNativeSubtype10DeathOrigins* origins=&splashRollback.combat.deathOrigins;
    int ordinal=-1;
    EspNativeGameplayMonsterRecord stagedRoot;
    if (radiusDeaths.haveBlastRoot) {
        ordinal=EspNativeMonsterLifecycle_ordinal(&baseline,radiusDeaths.blastRoot.spriteIndex);
        if (ordinal<0 || baseline.records[ordinal].alive ||
            !radiusDeaths.blastRoot.alive) return 0;
        stagedRoot=splashRollback.monsters.records[ordinal];
        splashRollback.monsters.records[ordinal]=radiusDeaths.blastRoot;
        origins=&combatRollbackOwner.deathOrigins;
    }
    const int ok=rollback?
        EspNativeSubtype10World_rollbackSubtype7(&radiusDeaths.history,&baseline,positions,origins):
        EspNativeSubtype10World_beginDeathJournal(&baseline,positions,origins,&radiusDeaths.history);
    if (ordinal>=0) splashRollback.monsters.records[ordinal]=stagedRoot;
    return ok;
}

/* Ordinary deaths between family receipts stay in the same journal, using
 * their original already-selected RNG words. Never publish a partial batch. */
static int flushRadiusHistory(void) {
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const uint16_t* observed=NULL;
    uint32_t observedCount=0U;
    if (splashHistoryInvalid) return 0;
    if (!splashHistoryCount) return 1;
    if (!monsters || monsters->sourceArenaFNV1a!=splashHistoryArena ||
        !EspNativeGameplayMonsterPosition_borrow(splashHistoryArena,&positions) ||
        !EspNativeGameplayMonsterActivation_currentOrder(splashHistoryArena,&observed,&observedCount) ||
        !EspNativeSubtype10World_extendCommittedDeaths(&radiusDeaths.history,
            splashHistory,splashHistoryCount,monsters,positions,&combatOwner.deathOrigins,
            observed,observedCount)) return 0;
    clearSplashHistory();
    return 1;
}

static int beginRadiusFamily(const EspNativeGameplayMonsterRecord* before) {
    if (!before || !before->alive ||
        radiusDeaths.spatialCount>=ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY) return 0;
    if (!radiusDeaths.history.open) {
        if (!radiusBaseline(0)) return 0;
        if (!EspNativeSubtype7BirthBatch_begin(&radiusDeaths.births)) return 0;
        radiusDeaths.batchReady=1U;
    }
    return radiusDeaths.batchReady &&
        EspNativeSubtype7BirthBatch_pending(&radiusDeaths.births,before->spriteIndex)==1 &&
        flushRadiusHistory();
}

static int stageRadiusFamily(EspNativeGameplayMonsterRecord* target,
    const EspNativeGameplayMonsterDropSpawnPlan* drop,uint32_t dropRoll) {
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const EspPlayerViewState* view=EspPlayerView_view();
    uint8_t classification=0U;
    if (!target || !target->alive || !drop || !monsters || !view ||
        !radiusDeaths.history.open || !radiusDeaths.batchReady ||
        radiusDeaths.spatialCount>=ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY ||
        (drop->outcome!=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN &&
         drop->outcome!=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NONE) ||
        drop->sourceArenaFNV1a!=monsters->sourceArenaFNV1a || drop->dropRoll!=dropRoll ||
        view->destX<0 || view->destY<0 || view->destX>=2048 || view->destY>=2048 ||
        !EspNativeGameplayMonsterPosition_borrow(monsters->sourceArenaFNV1a,&positions) ||
        !EspNativeSubtype10World_deferSubtype7Placement(&radiusDeaths.history,
            target->spriteIndex,dropRoll,monsters,positions,&combatOwner.deathOrigins,
            &classification)) return 0;
    target->alive=0U;
    recordDeathOrigin(target,ESP_SUBTYPE10_DEATH_SPECIAL);
    if (drop->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN &&
        !EspNativeGameplayMonsterDrop_commit(drop)) return 0;
    EspNativeSubtype7SpatialJournal* receipt=&radiusDeaths.spatial[radiusDeaths.spatialCount];
    const uint16_t playerTile=(uint16_t)((view->destY>>6)*32+(view->destX>>6));
    const EspNativeSubtype7JointResult result=EspNativeSubtype7World_stagePrepared(
        target->spriteIndex,playerTile,&radiusDeaths.history,&radiusDeaths.births,
        &combatOwner.deathOrigins,receipt);
    if (result==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED ||
        result==ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED) ++radiusDeaths.spatialCount;
    if (result!=ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED) return 0;
    printf("[MONSTERRADIUS] FAMILY-STAGED sprite=%u count=%u\n",
        (unsigned)target->spriteIndex,(unsigned)radiusDeaths.spatialCount);
    return 1;
}

static int rollbackRadiusSpatial(void) {
    if (radiusDeaths.batchReady) {
        EspNativeSubtype7Catalog actual;
        if (!EspNativeSubtype7Owner_snapshot(&actual)) return 0;
        if (memcmp(&actual,&radiusDeaths.births.owner.before,sizeof actual) &&
            (!EspNativeSubtype7BirthBatch_rollback(&radiusDeaths.births) ||
             !EspNativeSubtype7Owner_snapshot(&actual) ||
             memcmp(&actual,&radiusDeaths.births.owner.before,sizeof actual))) return 0;
    }
    while (radiusDeaths.spatialCount) {
        const unsigned last=radiusDeaths.spatialCount-1U;
        if (EspNativeSubtype7Spatial_undo(&radiusDeaths.spatial[last])!=
            ESP_NATIVE_SUBTYPE7_JOINT_RESTORED) return 0;
        --radiusDeaths.spatialCount;
    }
    return 1;
}

static int rollbackRadiusHistory(void) {
    if (radiusDeaths.spatialCount) return 0;
    if (radiusDeaths.history.open) {
        if (radiusDeaths.history.reserved) {
            if (!radiusBaseline(1)) return 0;
        } else if (!EspNativeSubtype10World_abortSubtype7(&radiusDeaths.history)) return 0;
    }
    return resetRadiusDeaths();
}

static int prepareRadiusCommit(void) {
    if (!radiusDeaths.history.open) return 1;
    return radiusDeaths.spatialCount && flushRadiusHistory() &&
        EspNativeSubtype7World_canCommitPrepared(&radiusDeaths.history,&radiusDeaths.births,
            &combatOwner.deathOrigins);
}

static int commitRadiusDeaths(void) {
    if (!radiusDeaths.history.open) return 1; /* unchanged ordinary path */
    if (!prepareRadiusCommit() ||
        EspNativeSubtype7World_commitPrepared(&radiusDeaths.history,&radiusDeaths.births,
            &combatOwner.deathOrigins)!=ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED) return 0;
    printf("[MONSTERRADIUS] FAMILY-COMMIT count=%u history=sealed\n",
        (unsigned)radiusDeaths.spatialCount);
    radiusDeaths.spatialCount=0U;
    if (!resetRadiusDeaths()) return 0;
    projectCommittedCorpseTrims(EspNativeGameplayMonsterState_view());
    return 1;
}
