/* b5i: actual servicePending and splash journal composition with a scoped
 * host-only DROP preparation adapter. No installed owner or raise hook.
 * The existing combat TUs own HP/XP/ammo/RNG/pool rollback. The harness
 * owns the candidate staged image and publishes only after verified commit.
 * It never changes production visual projection for candidate trim. */
#include "esp_native_monster_lifecycle.h"
static struct {
    EspNativeMonsterLifecycle committed,staged;
    const EspNativeGameplayMonsterPositionView* positions;
    unsigned active,prepares,classified,spawns,blocked,spentNoItem;
} lifeTx;
int EspNativeGameplayMonsterDrop_prepare(uint32_t roll,
    const EspNativeGameplayMonsterRecord* monster,EspNativeGameplayMonsterDropSpawnPlan* plan);

static int lifePosition(void* context,uint16_t sprite,int16_t* x,int16_t* y){
    const EspNativeGameplayMonsterPositionView* p=context;
    if(!p||!x||!y)return 0;
    for(uint32_t i=0;i<p->count;++i)if(p->records[i].spriteIndex==sprite){
        *x=(int16_t)p->records[i].worldX;*y=(int16_t)p->records[i].worldY;return 1;
    }
    return 0;
}
static const EspNativeGameplayMonsterView* lifeMonsters(void){
    const EspNativeGameplayMonsterView* m=EspNativeGameplayMonsterState_view();
    assert(m&&m->records&&m->count);
    return m;
}
int hostLifecycleDropPrepare(uint32_t roll,const EspNativeGameplayMonsterRecord* before,
    EspNativeGameplayMonsterDropSpawnPlan* plan){
    if(!lifeTx.active)return EspNativeGameplayMonsterDrop_prepare(roll,before,plan);
    assert(before&&before->alive==1U&&plan&&!specialDeath(before->subtype));
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    int ordinal=EspNativeMonsterLifecycle_ordinal(m,before->spriteIndex);
    assert(ordinal>=0&&m->records[ordinal].alive==0U);
    assert(m->records[ordinal].defTile==before->defTile&&m->records[ordinal].subtype==before->subtype);
    EspNativeSubtype10DeathOrigin origin=EspNativeGameplayMonsterCombat_deathOrigin(before->spriteIndex);
    assert(origin==ESP_SUBTYPE10_DEATH_NORMAL||origin==ESP_SUBTYPE10_DEATH_GIB);
    EspNativeMonsterLifecycle next;
    uint8_t classify=99U;
    unsigned prior=EspNativeMonsterDropOnce_raw(&lifeTx.staged.drops,(uint16_t)ordinal);
    assert(EspNativeMonsterLifecycle_prepareDeath(&lifeTx.staged,m,before->spriteIndex,
        origin==ESP_SUBTYPE10_DEATH_GIB,roll,lifePosition,(void*)lifeTx.positions,&next,&classify));
    assert(EspNativeMonsterLifecycle_residentValid(&next,m,lifeTx.positions));
    /* Classifier runs only when entitled. To exercise the existing real
     * no-drop plan metadata on suppressed histories, use its low-roll guard
     * without drawing another word, then preserve the actual consumed roll. */
    assert(EspNativeGameplayMonsterDrop_prepare(classify?roll:0U,before,plan));
    plan->dropRoll=roll;
    if(!classify)assert(plan->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NONE);
    ++lifeTx.prepares;lifeTx.classified+=classify;
    lifeTx.spawns+=plan->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN;
    lifeTx.spentNoItem+=classify&&plan->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NONE;
    lifeTx.blocked+=prior==ESP_NATIVE_DROP_ONCE_SPENT&&!classify&&(roll&255U)>=51U;
    lifeTx.staged=next;
    return 1;
}
static void lifeBegin(void){
    assert(!lifeTx.active&&EspNativeMonsterLifecycle_residentValid(
        &lifeTx.committed,lifeMonsters(),lifeTx.positions));
    lifeTx.staged=lifeTx.committed;
    lifeTx.prepares=lifeTx.classified=lifeTx.spawns=lifeTx.blocked=lifeTx.spentNoItem=0U;
    lifeTx.active=1U;
}
static void lifeEnd(unsigned commit){
    assert(lifeTx.active&&lifeTx.prepares);
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    if(commit){
        assert(EspNativeMonsterLifecycle_residentValid(&lifeTx.staged,m,lifeTx.positions));
        assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,lifeTx.positions));
        lifeTx.committed=lifeTx.staged;
    }else{
        assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.staged,m,lifeTx.positions));
        assert(EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,lifeTx.positions));
        lifeTx.staged=lifeTx.committed;
    }
    assert(EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,lifeTx.positions));
    lifeTx.active=0U;
}
static void lifeValidateFaults(void){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    const EspNativeGameplayMonsterPositionView* p=lifeTx.positions;
    EspNativeGameplayMonsterPositionView bad=*p;
    EspNativeGameplayMonsterPositionRecord records[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
    memcpy(records,p->records,p->count*sizeof *records);bad.records=records;
    bad.sourceArenaFNV1a^=1U;assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,&bad));
    bad.sourceArenaFNV1a=p->sourceArenaFNV1a;--bad.count;
    assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,&bad));
    bad.count=p->count;records[0].spriteIndex^=1U;
    assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,&bad));
    records[0]=p->records[0];records[0].worldX^=1U;
    assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,&bad));
    records[0]=p->records[0];records[0].tileIndex^=1U;
    assert(!EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,m,&bad));
    EspNativeMonsterLifecycle unknown;
    assert(EspNativeMonsterLifecycle_init(&unknown,m,0U));
    assert(!EspNativeMonsterLifecycle_residentValid(&unknown,m,p));
}
static void lifeSeedWord(Random_t* r,unsigned offset,uint32_t word){
    for(unsigned i=0;i<4U;++i)r->randTable[offset+i]=(uint8_t)(word>>(8U*i));
}
static void lifeDirect(DoomRPG_t* runtime,const EspNativeGameplayMonsterRecord* target,
    uint32_t roll,unsigned mode,const EspNativeGameplayMonsterDropSnapshot* pool){
    const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(target->spriteIndex);
    assert(p);
    memset(&direct,0,sizeof direct);direct.active=1U;direct.sprite=target->spriteIndex;
    direct.damage=p1Health(target->param1);direct.armorDamage=p1Armor(target->param1);
    direct.dropBefore=*pool;direct.failMask=mode==1U?1U:0U;direct.rejectDrop=mode==2U?1U:0U;
    hostDeathClock(12345U);hostDeathAudio(2U);
    Random_t rng={0};rng.randTable[0]=17U;rng.randTable[1]=34U;rng.randTable[2]=7U;
    lifeSeedWord(&rng,3U,roll);*EspNativeProcessRng_live()=rng;
    combatOwner.pending=(MonsterCombatPending){.sequence=91U,.worldDistance=4096U,
        .spriteIndex=target->spriteIndex,.tileIndex=p->tileIndex,.subtype=target->subtype,
        .distance=1U,.weapon=2U,.active=1U};
    combatOwner.view.pending=1U;combatOwner.view.pendingSpriteIndex=target->spriteIndex;
    MonsterCombatOwner rejected=combatOwner;rejected.pending.active=0U;
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayPlayerState ps;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&EspNativeGameplayPlayerState_snapshot(&ps));
    lifeBegin();
    assert(servicePending(runtime)==(mode!=2U));
    assert(direct.calls==2U&&direct.rolls==1U&&lifeTx.prepares==1U&&lifeTx.classified==1U);
    assert(!direct.weaponArmed&&!direct.fxArmed);
    if(mode){
        assert(!hostDeathCues()&&!direct.texts&&direct.fxCanceled==1U);
        interleaveExact(&ms,pool,&ps,&rng,&rejected);
        assert(EspNativeGameplayMonsterCombat_view()&&!combatOwner.view.pending);
    }else{
        Random_t expected=rng;expected.nextRand=7U;
        assert(!memcmp(&expected,EspNativeProcessRng_live(),sizeof expected));
        assert(hostDeathCues()==2U&&direct.texts==1U);
        directCheckRecords(&ms,target->spriteIndex);
        directCheckDrop(pool,target,roll);
        uint32_t xp=EspNativeGameplayCombatMath_monsterExp(target);
        ps.currentXP+=xp;ps.xpGained+=xp;--ps.ammo[1];
        assert(!memcmp(&ps,EspNativeGameplayPlayerState_view(),sizeof ps));
    }
    lifeEnd(!mode);direct.active=0U;
}
static void lifeControlledRaise(const EspNativeGameplayMonsterRecord* target){
    uint8_t visual;
    hostDeathClock(12595U);
    assert(EspMapSpriteTopology_getVisualState(target->spriteIndex,&visual)&&(visual&0x8fU)==2U);
    const EspNativeMonsterDropOnce drops=lifeTx.committed.drops;
    assert(EspNativeMonsterLifecycle_afterAuthorizedRaise(&lifeTx.committed,lifeMonsters(),target->spriteIndex));
    /* Test-only semantic raise. No occupancy, reservation, link mutation,
     * weapon18, caster action or real resurrection is being implemented. */
    EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_findMutable(target->spriteIndex);
    assert(m&&!m->alive);*m=*target;
    setCorpseReady(target->spriteIndex,0);setGibbed(target->spriteIndex,0);
    recordDeathOrigin(m,ESP_SUBTYPE10_DEATH_UNKNOWN);
    combatOwner.view.currentMonsterFNV1a=currentMonsterFNV();
    assert(!memcmp(&drops,&lifeTx.committed.drops,sizeof drops));
    assert(EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,lifeMonsters(),lifeTx.positions));
}
static uint16_t lifeOther(uint16_t sprite){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    for(uint32_t i=0;i<m->count;++i){
        const EspNativeGameplayMonsterRecord* row=&m->records[i];
        if(row->spriteIndex==sprite||!row->alive||row->subtype==1U||specialDeath(row->subtype))continue;
        uint8_t t,s;uint16_t link,order;
        assert(EspMapSpriteTopology_getEntityBase(row->spriteIndex,&t,&s,&link,&order));
        if(t==1U&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))return row->spriteIndex;
    }
    return MONSTER_NO_SPRITE;
}
static void lifeSplash(DoomRPG_t* runtime,uint16_t sprite,uint16_t other,unsigned abort){
    hostDeathClock(12600U);hostDeathAudio(1U);
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds,pool;
    EspNativeGameplayPlayerState ps;
    Random_t rng={0},expected;
    MonsterCombatOwner before=combatOwner;
    rng.randTable[0]=7U;lifeSeedWord(&rng,1U,0x1ffU);
    rng.randTable[5]=7U;lifeSeedWord(&rng,6U,0x1ffU);
    *EspNativeProcessRng_live()=rng;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&EspNativeGameplayMonsterDrop_snapshot(&ds)&&
           EspNativeGameplayPlayerState_snapshot(&ps));
    const uint32_t sequence=abort?94U:95U;
    lifeBegin();
    assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,sequence));
    EspNativeGameplaySplashHit hit={sprite,255U,255U};
    assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,sequence));
    assert(lifeTx.prepares==1U&&lifeTx.blocked==1U&&!lifeTx.classified&&!lifeTx.spawns);
    assert(EspNativeGameplayMonsterDrop_snapshot(&pool)&&!memcmp(&pool,&ds,sizeof pool));
    unsigned wave=1U;
    if(other!=MONSTER_NO_SPRITE){
        EspNativeGameplaySplashHit second={other,255U,255U};
        assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&second,1U,sequence));
        assert(lifeTx.prepares==2U&&lifeTx.blocked==1U&&lifeTx.classified==1U&&lifeTx.spawns==1U);
        assert(EspNativeGameplayMonsterDrop_snapshot(&pool)&&pool.spawnSerial==ds.spawnSerial+1U);
        assert(EspNativeGameplayMonsterDrop_view()->visibleCount==8U);
        ++wave;
    }
    assert(!hostDeathCues());
    if(abort){
        assert(!EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,sequence));
        interleaveExact(&ms,&ds,&ps,&rng,&before);
        assert(!hostDeathCues()&&!EspNativeGameplayMonsterCombat_splashSequenceArmed(sequence));
    }else{
        assert(EspNativeGameplayMonsterCombat_commitSplashSequence(sequence));
        assert(EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(sequence));
        assert(!EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(sequence)&&hostDeathCues()==wave);
        expected=rng;expected.nextRand=5U*wave;
        assert(!memcmp(&expected,EspNativeProcessRng_live(),sizeof expected));
        EspNativeGameplayMonsterStateSnapshot now;
        assert(EspNativeGameplayMonsterState_snapshot(&now)&&now.count==ms.count);
        for(unsigned i=0;i<ms.count;++i){
            EspNativeGameplayMonsterRecord row=ms.records[i];
            if(row.spriteIndex==sprite||row.spriteIndex==other){
                uint32_t xp=EspNativeGameplayCombatMath_monsterExp(&row);
                ps.currentXP+=xp;ps.xpGained+=xp;row.alive=0U;row.param1&=0xff00ff00U;
            }
            assert(!memcmp(&row,&now.records[i],sizeof row));
        }
        assert(!memcmp(&ps,EspNativeGameplayPlayerState_view(),sizeof ps));
        assert(EspNativeGameplayMonsterDrop_snapshot(&pool)&&pool.spawnSerial==ds.spawnSerial+wave-1U);
        if(wave==2U)directCheckDrop(&ds,EspNativeGameplayMonsterState_find(other),0x1ffU);
        else assert(!memcmp(&pool,&ds,sizeof pool));
    }
    lifeEnd(!abort);
}
void hostLifecycleTransaction(DoomRPG_t* runtime,uint16_t sprite,const char* map,unsigned moved){
    hostDeathClock(12345U);assert(syncOwner());
    const EspNativeGameplayMonsterRecord target=*EspNativeGameplayMonsterState_find(sprite);
    if(target.subtype==1U)return; /* excluded families already covered by b5c/b5h */
    assert(target.alive&&!specialDeath(target.subtype));
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot savedPool,fullPool,afterDirect;
    EspNativeGameplayPlayerState saved,fixture;
    Random_t savedRng=*EspNativeProcessRng_live();
    MonsterCombatOwner owner=combatOwner;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&EspNativeGameplayMonsterDrop_snapshot(&savedPool)&&
           EspNativeGameplayPlayerState_snapshot(&saved));
    memset(&lifeTx,0,sizeof lifeTx);
    lifeTx.positions=EspNativeGameplayMonsterPosition_view();
    assert(EspNativeMonsterLifecycle_init(&lifeTx.committed,lifeMonsters(),1U));
    assert(EspNativeMonsterLifecycle_activate(&lifeTx.committed,lifeMonsters(),sprite));
    uint16_t other=lifeOther(sprite);
    if(other!=MONSTER_NO_SPRITE)assert(EspNativeMonsterLifecycle_activate(&lifeTx.committed,lifeMonsters(),other));
    assert(EspNativeMonsterLifecycle_residentValid(&lifeTx.committed,lifeMonsters(),lifeTx.positions));
    lifeValidateFaults();
    /* Fill the existing real pool with ordinary source-classified drops.
     * Synthetic initial pool setup, not eight prior legitimate deaths. */
    for(unsigned i=0;i<ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS;++i){
        EspNativeGameplayMonsterDropSpawnPlan plan;
        assert(EspNativeGameplayMonsterDrop_prepare(0x1ffU,&target,&plan)&&plan.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
        assert(EspNativeGameplayMonsterDrop_commit(&plan));
    }
    assert(EspNativeGameplayMonsterDrop_snapshot(&fullPool)&&
           EspNativeGameplayMonsterDrop_view()->visibleCount==8U&&fullPool.spawnSerial==savedPool.spawnSerial+8U);
    int32_t parm;int type,sub;
    assert(EspEntityDefTypeCatalog_getParm(target.defTile,&parm));
    unsigned noItem=!hostOriginalDrop(51U,target.subtype,parm,&type,&sub);
    uint32_t roll=noItem?51U:0x1ffU;
    assert(noItem||hostOriginalDrop(roll,target.subtype,parm,&type,&sub));
    fixture=saved;fixture.currentXP=fixture.xpGained=0U;fixture.nextLevelXP=1000000U;
    fixture.weapon=2U;fixture.weapons|=1U<<2;fixture.ammo[1]=8U;
    assert(EspNativeGameplayPlayerState_restore(&fixture));
    Render_t* oldRender=EspNativeRootOwners_live()->render;EspNativeRootOwners_live()->render=&directRender;
    EspNativeMonsterLifecycle fresh=lifeTx.committed;
    lifeDirect(runtime,&target,roll,1U,&fullPool);
    assert(!memcmp(&fresh,&lifeTx.committed,sizeof fresh));
    if(!noItem){
        lifeDirect(runtime,&target,roll,2U,&fullPool);
        assert(!memcmp(&fresh,&lifeTx.committed,sizeof fresh));
    }
    lifeDirect(runtime,&target,roll,0U,&fullPool);
    assert(lifeTx.spentNoItem==noItem&&lifeTx.spawns==!noItem);
    int ordinal=EspNativeMonsterLifecycle_ordinal(lifeMonsters(),sprite);
    assert(ordinal>=0&&EspNativeMonsterDropOnce_raw(&lifeTx.committed.drops,(uint16_t)ordinal)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(EspNativeGameplayMonsterDrop_snapshot(&afterDirect)&&afterDirect.spawnSerial==fullPool.spawnSerial+!noItem);
    lifeControlledRaise(&target);
    EspNativeMonsterLifecycle raised=lifeTx.committed;
    lifeSplash(runtime,sprite,other,1U);
    assert(!memcmp(&raised,&lifeTx.committed,sizeof raised));
    EspNativeGameplayMonsterDropSnapshot check;
    assert(EspNativeGameplayMonsterDrop_snapshot(&check)&&!memcmp(&afterDirect,&check,sizeof check));
    lifeSplash(runtime,sprite,other,0U);
    assert(EspNativeMonsterDropOnce_raw(&lifeTx.committed.drops,(uint16_t)ordinal)==ESP_NATIVE_DROP_ONCE_SPENT);
    assert(!lifeTx.active);
    /* Exact fixture handback; not a native SAVE/LOAD or undo of a live turn. */
    assert(EspNativeGameplayMonsterState_restoreInPlace(&ms));
    assert(EspNativeGameplayMonsterDrop_restore(&savedPool));
    assert(EspNativeGameplayPlayerState_restore(&saved));
    *EspNativeProcessRng_live()=savedRng;combatOwner=owner;
    EspNativeRootOwners_live()->render=oldRender;hostDeathClock(12345U);hostDeathAudio(0U);
    memset(&lifeTx,0,sizeof lifeTx);
    interleaveExact(&ms,&savedPool,&saved,&savedRng,&owner);
    printf("[SUBTYPE10-P3B-B4F-B5I-TX] PASS map=%s sprite=%u subtype=%u moved=%u noItemSpend=%u directRollback=%u directCommit=1 repeatBlocked=1 splashRollback=1 splashCommit=1 overwrite=%u controlledRaise=1 fullPool=8 crossOwner=closed provider=INVALID\n",
           map,(unsigned)sprite,(unsigned)target.subtype,moved,noItem,1U+!noItem,(unsigned)(other!=MONSTER_NO_SPRITE));
}
