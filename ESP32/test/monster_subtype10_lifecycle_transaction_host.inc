/* b5i: actual servicePending and splash journal composition with a scoped
 * host-only DROP preparation adapter. No installed owner or raise hook.
 * The existing combat TUs own HP/XP/ammo/RNG/pool rollback. The harness
 * owns the candidate staged image and publishes only after verified commit.
 * It never changes production visual projection for candidate trim. */
#include "esp_native_monster_lifecycle.h"
#include "esp_native_subtype10_reservation.h"
#include "esp_native_subtype10_raise.h"
#include "esp_native_subtype10_raise_publication.h"
#include "esp_native_subtype10_pending.h"
#include "esp_native_subtype10_close.h"
#include "esp_native_subtype10_turn_consumer.h"
#include "esp_native_subtype10_world.h"
static struct {
    EspNativeMonsterLifecycle committed,staged;
    const EspNativeGameplayMonsterPositionView* positions;
    unsigned active,prepares,classified,spawns,blocked,spentNoItem,gibQueries;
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
/* Called before origin, XP/death sound and the drop word, not from the
 * post-consequence drop adapter. No installed owner or synthetic RNG. */
static int hostLifecycleEffectiveGib(const EspNativeGameplayMonsterRecord* before,int fresh){
    if(!lifeTx.active)return fresh;
    uint8_t effective=99U;
    assert(before&&before->alive==1U);
    assert(EspNativeMonsterLifecycle_deathGib(&lifeTx.staged,lifeMonsters(),before->spriteIndex,(unsigned)fresh,&effective));
    ++lifeTx.gibQueries;
    return effective;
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
    lifeTx.prepares=lifeTx.classified=lifeTx.spawns=lifeTx.blocked=lifeTx.spentNoItem=lifeTx.gibQueries=0U;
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
    int ordinal=EspNativeMonsterLifecycle_ordinal(lifeMonsters(),target->spriteIndex);
    assert(ordinal>=0);
    unsigned history=EspNativeMonsterLifecycle_gibHistory(&lifeTx.committed,(uint16_t)ordinal);
    unsigned spent=EspNativeMonsterDropOnce_raw(&lifeTx.committed.drops,(uint16_t)ordinal)==ESP_NATIVE_DROP_ONCE_SPENT;
    uint8_t base;
    assert(EspMapSpriteTopology_getVisualStateBase(target->spriteIndex,&base));
    direct.gib=history;direct.baseHide=base&0x80U;
    direct.dropBefore=*pool;direct.failMask=mode==1U?1U:0U;direct.rejectDrop=mode==2U?1U:0U;
    hostDeathClock(12345U);hostDeathAudio(2U);
    Random_t rng={0};rng.randTable[0]=17U;rng.randTable[1]=34U;rng.randTable[2]=7U;
    lifeSeedWord(&rng,3U-history,roll);*EspNativeProcessRng_live()=rng;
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
    assert(direct.calls==2U&&direct.rolls==1U&&lifeTx.prepares==1U&&lifeTx.gibQueries==1U&&lifeTx.classified==!spent);
    assert(lifeTx.blocked==spent);
    assert(!direct.weaponArmed&&!direct.fxArmed);
    if(mode){
        assert(!hostDeathCues()&&!direct.texts&&direct.fxCanceled==1U);
        interleaveExact(&ms,pool,&ps,&rng,&rejected);
        assert(EspNativeGameplayMonsterCombat_view()&&!combatOwner.view.pending);
    }else{
        Random_t expected=rng;expected.nextRand=7U-history;
        assert(!memcmp(&expected,EspNativeProcessRng_live(),sizeof expected));
        assert(hostDeathCues()==2U&&direct.texts==1U);
        directCheckRecords(&ms,target->spriteIndex);
        unsigned count=0;while(count<3U&&deathSounds[target->subtype][count])++count;
        assert(count&&hostDeathCueId(1U)==(history?5091U:deathSounds[target->subtype][7U%count]));
        assert(hostDeathCuePriority(1U)==(history?3U:5U));
        if(spent){
            EspNativeGameplayMonsterDropSnapshot unchanged;
            assert(EspNativeGameplayMonsterDrop_snapshot(&unchanged)&&!memcmp(pool,&unchanged,sizeof unchanged));
        }else directCheckDrop(pool,target,roll);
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
    hostDeathClock(12600U);hostDeathAudio(2U);
    int ordinal=EspNativeMonsterLifecycle_ordinal(lifeMonsters(),sprite);
    assert(ordinal>=0);
    const unsigned history=EspNativeMonsterLifecycle_gibHistory(&lifeTx.committed,(uint16_t)ordinal);
    const uint8_t subtype=lifeMonsters()->records[ordinal].subtype;
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds,pool;
    EspNativeGameplayPlayerState ps;
    Random_t rng={0},expected;
    MonsterCombatOwner before=combatOwner;
    rng.randTable[0]=7U;lifeSeedWord(&rng,1U-history,0x1ffU);
    rng.randTable[5U-history]=7U;lifeSeedWord(&rng,6U-history,0x1ffU);
    *EspNativeProcessRng_live()=rng;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&EspNativeGameplayMonsterDrop_snapshot(&ds)&&
           EspNativeGameplayPlayerState_snapshot(&ps));
    const uint32_t sequence=abort?94U:95U;
    lifeBegin();
    assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,sequence));
    EspNativeGameplaySplashHit hit={sprite,255U,255U};
    assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,sequence));
    assert(lifeTx.prepares==1U&&lifeTx.gibQueries==1U&&lifeTx.blocked==1U&&!lifeTx.classified&&!lifeTx.spawns);
    assert(combatOwner.deathFinalGib==history);
    assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==(history?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL));
    assert(EspNativeGameplayMonsterDrop_snapshot(&pool)&&!memcmp(&pool,&ds,sizeof pool));
    unsigned wave=1U;
    if(other!=MONSTER_NO_SPRITE){
        EspNativeGameplaySplashHit second={other,255U,255U};
        assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&second,1U,sequence));
        assert(lifeTx.prepares==2U&&lifeTx.gibQueries==2U&&lifeTx.blocked==1U&&lifeTx.classified==1U&&lifeTx.spawns==1U);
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
        unsigned count=0;while(count<3U&&deathSounds[subtype][count])++count;
        assert(count&&hostDeathCueId(0U)==(history?5091U:deathSounds[subtype][7U%count]));
        assert(hostDeathCuePriority(0U)==(history?3U:5U));
        expected=rng;expected.nextRand=5U*wave-history;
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

/* b5j: controlled same-cell position fixture over four real source monsters.
 * The actual position owner is mutated and restored; no claim of legal
 * movement, topology relink, reservations or production trim wiring.
 * Project only the candidate CORPSE->HIDDEN delta into the existing private
 * splash journal, after native presentation lease settlement. The existing
 * hidden visual bit is not death provenance. */
static void lifePileProject(const EspNativeMonsterLifecycle* previous){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    for(uint16_t i=0;i<m->count;++i){
        if(EspNativeMonsterLifecycle_raw(previous,i)!=ESP_NATIVE_MONSTER_FATE_CORPSE||
           EspNativeMonsterLifecycle_raw(&lifeTx.staged,i)!=ESP_NATIVE_MONSTER_FATE_HIDDEN)continue;
        uint16_t sprite=m->records[i].spriteIndex;
        assert(!m->records[i].alive&&corpseReady(sprite)&&!gibbed(sprite));
        assert(combatOwner.deathSpriteIndex!=sprite);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_NORMAL);
        setCorpseReady(sprite,0);setGibbed(sprite,1);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_NORMAL);
    }
}
static void lifePileCheck(const uint16_t* sprites,unsigned count,unsigned headExcluded,
                          unsigned settled){
    for(unsigned j=0;j<count;++j){
        int ordinal=EspNativeMonsterLifecycle_ordinal(lifeMonsters(),sprites[j]);
        assert(ordinal>=0);
        unsigned hidden=j+2U<count&&!(headExcluded&&j==0U);
        unsigned fate=hidden?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE;
        assert(EspNativeMonsterLifecycle_raw(&lifeTx.staged,(uint16_t)ordinal)==fate);
        uint8_t visual;
        assert(EspMapSpriteTopology_getVisualState(sprites[j],&visual));
        assert(hidden?(visual&0x80U)!=0U:
               (visual&0x8fU)==((settled||j+1U<count)?2U:4U));
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprites[j])==ESP_SUBTYPE10_DEATH_NORMAL);
    }
}

/* b5k: actual B5j death/provenance and ordered lifecycle, controlled
 * caster position view and typed occupancy leaf. No legal cast or
 * provider admission. Keep the reservation image outside combat journal. */
typedef struct LifeReservationTypes_s {
    uint16_t tile;
    uint32_t types;
    unsigned available,calls;
} LifeReservationTypes;
static int lifeReservationTypes(void* opaque,uint16_t tile,uint32_t* types){
    LifeReservationTypes* c=opaque;
    assert(tile==c->tile&&types);
    ++c->calls;
    if(!c->available)return 0;
    *types=c->types;return 1;
}
/* Occupancy witness that changes only on authenticated commit recheck.
 * This is not a provider implementation; it injects a technical refusal. */
static int lifeLateOccupation(void* opaque,uint16_t tile,uint32_t* types){
    LifeReservationTypes* c=opaque;
    if(!lifeReservationTypes(opaque,tile,types))return 0;
    if(c->calls>1U)*types=1U<<9U;
    return 1;
}
static uint16_t lifeReservationCaster(const uint16_t* victims,unsigned count){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    for(uint16_t i=0;i<m->count;++i){
        const EspNativeGameplayMonsterRecord* row=&m->records[i];
        if(row->subtype!=10U||!row->alive)continue;
        unsigned victim=0;
        for(unsigned j=0;j<count;++j)victim|=row->spriteIndex==victims[j];
        if(victim)continue;
        uint8_t type,sub;uint16_t link,order;
        assert(EspMapSpriteTopology_getEntityBase(row->spriteIndex,&type,&sub,&link,&order));
        if(type==1U&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))return row->spriteIndex;
    }
    return MONSTER_NO_SPRITE;
}
static EspNativeSubtype10CorpseResult lifeReservationPrepare(
    const EspNativeSubtype10Reservations* before,const EspNativeMonsterLifecycle* lifecycle,
    uint16_t caster,uint16_t victim,uint8_t special,unsigned playerBlocks,
    LifeReservationTypes* types,const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10Reservations* out,uint16_t* selected){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    EspNativeGameplayMonsterPositionView view=*lifeTx.positions;
    EspNativeGameplayMonsterPositionRecord rows[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
    memcpy(rows,view.records,view.count*sizeof *rows);view.records=rows;
    int ci=EspNativeMonsterLifecycle_ordinal(m,caster),vi=EspNativeMonsterLifecycle_ordinal(m,victim);
    assert(ci>=0&&vi>=0);
    rows[ci].worldX=(uint16_t)(rows[vi].worldX==2016U?rows[vi].worldX-64U:rows[vi].worldX+64U);
    rows[ci].worldY=rows[vi].worldY;
    rows[ci].tileIndex=(uint16_t)((rows[ci].worldY>>6U)*32U+(rows[ci].worldX>>6U));
    EspNativeMonsterLifecycle life=*lifecycle;
    assert(EspNativeMonsterLifecycle_activate(&life,m,caster));
    types->tile=rows[vi].tileIndex;
    return EspNativeSubtype10Reservations_prepare(before,&life,m,&view,origins,caster,special,
        (int16_t)rows[playerBlocks?vi:ci].worldX,(int16_t)rows[playerBlocks?vi:ci].worldY,
        lifeReservationTypes,types,out,selected);
}
static void lifeReservationReject(
    const EspNativeSubtype10Reservations* before,const EspNativeMonsterLifecycle* lifecycle,
    uint16_t caster,uint16_t victim,uint8_t special,unsigned playerBlocks,
    LifeReservationTypes* types,const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10CorpseResult expected,unsigned calls){
    EspNativeSubtype10Reservations out,unchanged;
    memset(&out,0xa5,sizeof out);unchanged=out;
    uint16_t selected=UINT16_MAX;types->calls=0;
    assert(lifeReservationPrepare(before,lifecycle,caster,victim,special,playerBlocks,types,origins,&out,&selected)==expected);
    assert(selected==UINT16_MAX&&!memcmp(&out,&unchanged,sizeof out)&&types->calls==calls);
}
static void lifeReservationAfterPile(const EspNativeSubtype10Reservations* reserved,
    uint16_t caster,const uint16_t* sprites,unsigned empty){
    const EspNativeMonsterLifecycle* life=&lifeTx.staged;
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    assert(EspNativeSubtype10Reservations_valid(reserved,life,m,lifeTx.positions,&combatOwner.deathOrigins));
    int first=EspNativeMonsterLifecycle_ordinal(m,sprites[0]);
    assert(first>=0&&EspNativeSubtype10Reservations_raw(reserved,(uint16_t)first));
    assert(EspNativeMonsterLifecycle_raw(life,(uint16_t)first)==
        (empty?ESP_NATIVE_MONSTER_FATE_CORPSE:ESP_NATIVE_MONSTER_FATE_HIDDEN));
    LifeReservationTypes types={0,0,1,0};
    lifeReservationReject(reserved,life,caster,sprites[0],84U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_NONE,0U);
    lifeReservationReject(reserved,life,caster,sprites[0],83U,1,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_NONE,0U);
    types.types=1U<<9U;
    lifeReservationReject(reserved,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_NONE,2U);
    types.available=0U;
    lifeReservationReject(reserved,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_INVALID,1U);
    types.available=1U;types.types=1U<<3U;types.calls=0U;
    EspNativeSubtype10Reservations a,b;
    uint16_t selected=UINT16_MAX;
    assert(lifeReservationPrepare(reserved,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,&a,&selected)==ESP_SUBTYPE10_CORPSE_FOUND);
    assert(selected==sprites[2]&&types.calls==1U);
    assert(lifeReservationPrepare(&a,life,caster,sprites[0],0U,0,&types,&combatOwner.deathOrigins,&b,&selected)==ESP_SUBTYPE10_CORPSE_FOUND);
    assert(selected==sprites[3]&&types.calls==2U);
    lifeReservationReject(&b,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_NONE,0U);
    EspNativeSubtype10DeathOrigins bad=combatOwner.deathOrigins;
    int ordinal=EspNativeMonsterLifecycle_ordinal(m,sprites[2]);assert(ordinal>=0);
    assert(EspNativeSubtype10DeathOrigin_write(&bad,(uint16_t)ordinal,ESP_SUBTYPE10_DEATH_UNKNOWN));
    lifeReservationReject(reserved,life,caster,sprites[0],83U,0,&types,&bad,ESP_SUBTYPE10_CORPSE_INVALID,0U);
    assert(EspNativeSubtype10DeathOrigin_write(&bad,(uint16_t)ordinal,ESP_SUBTYPE10_DEATH_GIB));
    lifeReservationReject(reserved,life,caster,sprites[0],83U,0,&types,&bad,ESP_SUBTYPE10_CORPSE_INVALID,0U);
    a=*reserved;a.arena^=1U;
    lifeReservationReject(&a,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_INVALID,0U);
    a=*reserved;a.bits[ESP_SUBTYPE10_RESERVATION_BYTES-1U]|=0x80U;
    lifeReservationReject(&a,life,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,ESP_SUBTYPE10_CORPSE_INVALID,0U);
    /* Both extra claims are only staged; rejected or abandoned publication
     * leaves the committed first target bit unchanged. */
    assert(EspNativeSubtype10Reservations_raw(reserved,(uint16_t)first));
    assert(!EspNativeSubtype10Reservations_raw(reserved,(uint16_t)ordinal));
}


/* b5l-a: real native MonsterState and prior death journal after commit.
 * External coordinator publishes only the logical stage, then restores
 * exact bytes. A controlled pile has no matching raw relink; no live
 * topology, activation or trimmed-live projection is claimed here. */
/* The stage2 caller has already composed a real native record and raw
 * topology reinsert. Run direct and splash independently from that same
 * raised image. Restore the entire fixture after each accepted journal. */
static void lifeRepeatDeath(DoomRPG_t* runtime,uint16_t target,unsigned hidden,const char* map){
    const EspNativeGameplayMonsterRecord raised=*EspNativeGameplayMonsterState_find(target);
    const EspNativeMonsterLifecycle raisedLife=lifeTx.committed;
    const MonsterCombatOwner raisedOwner=combatOwner;
    const Random_t raisedRng=*EspNativeProcessRng_live();
    EspNativeGameplayMonsterStateSnapshot monsters;
    EspNativeGameplayMonsterDropSnapshot drops;
    EspNativeGameplayPlayerState player,fixture;
    assert(EspNativeGameplayMonsterState_snapshot(&monsters)&&
           EspNativeGameplayMonsterDrop_snapshot(&drops)&&EspNativeGameplayPlayerState_snapshot(&player));
    int ordinal=EspNativeMonsterLifecycle_ordinal(lifeMonsters(),target);
    assert(ordinal>=0&&EspNativeMonsterLifecycle_gibHistory(&raisedLife,(uint16_t)ordinal)==hidden);
    assert(EspNativeMonsterDropOnce_raw(&raisedLife.drops,(uint16_t)ordinal)==ESP_NATIVE_DROP_ONCE_SPENT);
    fixture=player;fixture.currentXP=fixture.xpGained=0U;fixture.nextLevelXP=1000000U;
    fixture.weapon=2U;fixture.weapons|=1U<<2;fixture.ammo[1]=8U;
    Render_t* oldRender=EspNativeRootOwners_live()->render;EspNativeRootOwners_live()->render=&directRender;
    for(unsigned path=0;path<2U;++path){
        assert(EspNativeGameplayPlayerState_restore(&fixture));
        if(!path)lifeDirect(runtime,&raised,0x1ffU,1U,&drops);
        else lifeSplash(runtime,target,MONSTER_NO_SPRITE,1U);
        assert(!memcmp(&raisedLife,&lifeTx.committed,sizeof raisedLife));
        assert(EspNativeGameplayMonsterCombat_deathOrigin(target)==ESP_SUBTYPE10_DEATH_ALIVE);
        if(!path)lifeDirect(runtime,&raised,0x1ffU,0U,&drops);
        else lifeSplash(runtime,target,MONSTER_NO_SPRITE,0U);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(target)==(hidden?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL));
        assert(EspNativeMonsterLifecycle_raw(&lifeTx.committed,(uint16_t)ordinal)==
            (hidden?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE));
        assert(!memcmp(&lifeTx.committed.drops,&raisedLife.drops,sizeof raisedLife.drops));
        assert(lifeTx.committed.activeCount+1U==raisedLife.activeCount&&
               EspNativeMonsterLifecycle_activeIndex(&lifeTx.committed,(uint16_t)ordinal)<0&&
               !memcmp(lifeTx.committed.activeOrdinals,raisedLife.activeOrdinals,lifeTx.committed.activeCount));
        if(hidden){
            /* Historical gib cannot trim an unrelated corpse. */
            for(uint16_t i=0;i<lifeMonsters()->count;++i)if(i!=(uint16_t)ordinal)
                assert(EspNativeMonsterLifecycle_raw(&lifeTx.committed,i)==EspNativeMonsterLifecycle_raw(&raisedLife,i));
        }
        lifePileProject(&raisedLife);
        uint8_t visual;
        hostDeathClock((path?12600U:12345U)+249U);
        assert(EspMapSpriteTopology_getVisualState(target,&visual)&&(visual&0x0fU)==4U);
        hostDeathClock((path?12600U:12345U)+250U);
        assert(EspMapSpriteTopology_getVisualState(target,&visual));
        assert(hidden?(visual&0x80U)!=0U:(visual&0x8fU)==2U);
        assert(gibbed(target)==(int)hidden&&corpseReady(target)==!hidden);
        assert(EspNativeGameplayMonsterState_restoreInPlace(&monsters)&&EspNativeGameplayMonsterDrop_restore(&drops)&&
               EspNativeGameplayPlayerState_restore(&player));
        *EspNativeProcessRng_live()=raisedRng;combatOwner=raisedOwner;
        lifeTx.committed=lifeTx.staged=raisedLife;
        interleaveExact(&monsters,&drops,&player,&raisedRng,&raisedOwner);
        assert(EspNativeMonsterLifecycle_residentValid(&raisedLife,lifeMonsters(),lifeTx.positions));
    }
    EspNativeRootOwners_live()->render=oldRender;
    hostDeathClock(12595U);
    printf("[SUBTYPE10-P3B-B4F-B5LB3B-REDEATH] PASS map=%s target=%u historicalGib=%u direct=1 splash=1 rollback=2 directBytes=%u splashBytes=%u soundPriority=%u dropOnce=exact provider=INVALID\n",
           map,(unsigned)target,hidden,7U-hidden,5U-hidden,hidden?3U:5U);
}
static void lifeRaiseStage(DoomRPG_t* runtime,const EspNativeSubtype10Reservations* reserved,
                           uint16_t caster,uint16_t target,unsigned hidden,const char* map,
                           const EspNativeSubtype10Pending* pending,
                           const EspNativeGameplayMonsterTurnView* turn,
                           const EspNativeGameplayMonsterRetaliationView* ret){
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    EspNativeMonsterLifecycle life=lifeTx.committed;
    assert(EspNativeMonsterLifecycle_activate(&life,m,caster));
    int ordinal=EspNativeMonsterLifecycle_ordinal(m,target);
    assert(ordinal>=0);
    const EspNativeGameplayMonsterPositionRecord* pos=&lifeTx.positions->records[ordinal];
    int16_t px=(int16_t)(pos->worldX==2016U?pos->worldX-64U:pos->worldX+64U);
    int16_t py=(int16_t)pos->worldY;
    uint16_t tile=pos->tileIndex;
    LifeReservationTypes types={tile,1U<<9U,1U,0U};
    const MonsterCombatOwner savedOwner=combatOwner;
    const Random_t savedRng=*EspNativeProcessRng_live();
    const EspNativeMonsterLifecycle savedLife=lifeTx.committed;
    EspNativeGameplayMonsterStateSnapshot before,after;
    EspNativeGameplayMonsterDropSnapshot drops;
    EspNativeGameplayPlayerState player;
    EspNativeGameplayMonsterPositionSnapshot positions,check;
    assert(EspNativeGameplayMonsterState_snapshot(&before)&&EspNativeGameplayMonsterDrop_snapshot(&drops)&&
           EspNativeGameplayPlayerState_snapshot(&player)&&EspNativeGameplayMonsterPosition_snapshot(&positions));
    const unsigned cues=hostDeathCues();
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    assert(topology&&topology->storageBytes<=7U*1024U);
    const EspMapSpriteTopologyView topologyBefore=*topology;
    uint8_t topologyBytes[7U*1024U];
    memcpy(topologyBytes,topology->storage,topology->storageBytes);
    uint8_t type,sub;uint16_t link,order;
    assert(EspMapSpriteTopology_getEntityBase(target,&type,&sub,&link,&order));
    const unsigned spatial=(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile;
    EspMapSpriteTopologyMonsterReinsert reinsert,unchangedLink;
    memset(&reinsert,0xa5,sizeof reinsert);unchangedLink=reinsert;
    assert(!EspMapSpriteTopology_prepareMonsterReinsert(target,(uint16_t)((link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)^1U),&reinsert));
    assert(!memcmp(&reinsert,&unchangedLink,sizeof reinsert));
    assert(EspMapSpriteTopology_getEntity(target,&type,&sub,&link,&order));
    assert(type==1U&&!(link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))&&!order);
    EspNativeSubtype10RaiseStage stage,unchanged;
    memset(&stage,0xa5,sizeof stage);unchanged=stage;
    assert(EspNativeSubtype10Raise_prepare(&life,reserved,&combatOwner.deathOrigins,m,lifeTx.positions,
        caster,target,tile,px,py,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_BLOCKED);
    assert(types.calls==1U&&!memcmp(&stage,&unchanged,sizeof stage));
    types.calls=0U;types.types=0U;
    assert(EspNativeSubtype10Raise_prepare(&life,reserved,&combatOwner.deathOrigins,m,lifeTx.positions,
        caster,target,tile,(int16_t)pos->worldX,(int16_t)pos->worldY,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_BLOCKED);
    assert(!types.calls&&!memcmp(&stage,&unchanged,sizeof stage));
    types.available=0U;
    assert(EspNativeSubtype10Raise_prepare(&life,reserved,&combatOwner.deathOrigins,m,lifeTx.positions,
        caster,target,tile,px,py,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_INVALID);
    assert(types.calls==1U&&!memcmp(&stage,&unchanged,sizeof stage));
    types.available=1U;types.calls=0U;
    assert(EspNativeSubtype10Raise_prepare(&life,reserved,&combatOwner.deathOrigins,m,lifeTx.positions,
        caster,target,(uint16_t)(tile^1U),px,py,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_INVALID);
    EspNativeSubtype10Reservations missing=*reserved;
    missing.bits[(unsigned)ordinal>>3U]&=(uint8_t)~(1U<<((unsigned)ordinal&7U));
    assert(EspNativeSubtype10Raise_prepare(&life,&missing,&combatOwner.deathOrigins,m,lifeTx.positions,
        caster,target,tile,px,py,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_INVALID);
    assert(!types.calls&&!memcmp(&stage,&unchanged,sizeof stage));
    interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
    assert(EspNativeSubtype10Reservations_raw(reserved,(uint16_t)ordinal));
    assert(pending->caster==caster&&pending->target==target&&pending->tile==tile);
    const EspNativeSubtype10Pending pendingBefore=*pending;
    const EspNativeGameplayMonsterTurnView turnBefore=*turn;
    const EspNativeGameplayMonsterRetaliationView retBefore=*ret;
    unsigned guardedCommits=0U,guardedRejects=0U;
    for(unsigned abort=1U;;--abort){
        types.calls=0U;
        assert(EspNativeSubtype10Raise_prepare(&life,reserved,&combatOwner.deathOrigins,m,lifeTx.positions,
            caster,target,tile,px,py,lifeReservationTypes,&types,&stage)==ESP_SUBTYPE10_RAISE_READY);
        assert(types.calls==1U&&stage.retainTrimHidden==hidden&&stage.linkTile==tile);
        assert(!memcmp(&stage.lifecycle.drops,&life.drops,sizeof life.drops));
        assert(EspNativeMonsterLifecycle_gibHistory(&stage.lifecycle,(uint16_t)ordinal)==hidden);
        assert(!memcmp(stage.lifecycle.entityGib,life.entityGib,sizeof life.entityGib));
        assert(!EspNativeSubtype10Reservations_raw(&stage.reservations,(uint16_t)ordinal));
        assert(EspNativeSubtype10Inactive_index(&stage.lifecycle.inactive,target)<0);
        assert(stage.lifecycle.activeCount==life.activeCount+1U&&
               stage.lifecycle.activeOrdinals[stage.lifecycle.activeCount-1U]==(uint8_t)ordinal&&
               !memcmp(stage.lifecycle.activeOrdinals,life.activeOrdinals,life.activeCount));
        EspNativeGameplayMonsterRecord* live=EspNativeGameplayMonsterState_findMutable(target);
        assert(live&&!memcmp(live,&stage.before,sizeof *live));
        assert(p1Health(stage.after.param1)==p1MaxHealth(stage.before.param1)&&
               p1Armor(stage.after.param1)==p1MaxArmor(stage.before.param1));
        if(spatial){
            assert(!EspMapSpriteTopology_prepareMonsterRaiseReinsert(target,stage.linkTile,2U,&reinsert));
            assert(EspMapSpriteTopology_prepareMonsterRaiseReinsert(target,stage.linkTile,stage.retainTrimHidden,&reinsert));
            assert(reinsert.visualMode==1U+hidden);
            assert(reinsert.visualAfter==((reinsert.visualBefore&0xf0U)|(hidden?0x80U:0U)));
            assert(reinsert.serialBefore==topologyBefore.nextLinkOrder&&
                   reinsert.serialAfter==topologyBefore.nextLinkOrder+1U&&
                   reinsert.beforeFNV==topologyBefore.stateFNV1a);
            EspMapSpriteTopologyMonsterReinsert forged=reinsert;
            forged.afterFNV^=1U;
            assert(!EspMapSpriteTopology_commitMonsterReinsert(&forged));
            assert(!EspMapSpriteTopology_rollbackMonsterReinsert(&reinsert));
            assert(!memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                   !memcmp(topologyBytes,topology->storage,topology->storageBytes));
            /* The combined publication leaf must reconstruct both plans
             * from current independent owners before the first write. */
            EspNativeSubtype10RaisePublication publication,poison;
            memset(&publication,0xa5,sizeof publication);poison=publication;
            types.types=1U<<9U;
            assert(EspNativeSubtype10RaisePublication_prepare(&life,reserved,&combatOwner.deathOrigins,m,
                lifeTx.positions,caster,target,tile,px,py,lifeReservationTypes,&types,&publication)==ESP_SUBTYPE10_RAISE_BLOCKED);
            assert(!memcmp(&publication,&poison,sizeof publication));
            types.types=0U;types.available=0U;
            assert(EspNativeSubtype10RaisePublication_prepare(&life,reserved,&combatOwner.deathOrigins,m,
                lifeTx.positions,caster,target,tile,px,py,lifeReservationTypes,&types,&publication)==ESP_SUBTYPE10_RAISE_INVALID);
            assert(!memcmp(&publication,&poison,sizeof publication));
            types.available=1U;
            assert(EspNativeSubtype10RaisePublication_prepare(&life,reserved,&combatOwner.deathOrigins,m,
                lifeTx.positions,caster,target,tile,px,py,lifeReservationTypes,&types,&publication)==ESP_SUBTYPE10_RAISE_READY);
            assert(!memcmp(&publication.reinsert,&reinsert,sizeof reinsert));
            assert(!memcmp(&publication.logical.lifecycle,&stage.lifecycle,sizeof stage.lifecycle)&&
                   !memcmp(&publication.logical.after,&stage.after,sizeof stage.after));
            for(unsigned fault=0;fault<9U;++fault){
                EspNativeSubtype10RaisePublication bad=publication;
                uint16_t pendingCaster=caster,pendingTarget=target;
                const EspNativeSubtype10Reservations* currentClaims=reserved;
                int16_t playerX=px,playerY=py;
                types.types=0U;
                switch(fault){
                    case 0:bad.logical.after.param1^=1U;break;
                    case 1:bad.logical.lifecycle.entityGib[(unsigned)ordinal>>3U]^=(uint8_t)(1U<<((unsigned)ordinal&7U));break;
                    case 2:bad.logical.reservations.bits[(unsigned)ordinal>>3U]^=(uint8_t)(1U<<((unsigned)ordinal&7U));break;
                    case 3:bad.reinsert.afterFNV^=1U;break;
                    case 4:pendingCaster=target;break;
                    case 5:pendingTarget=caster;break;
                    case 6:currentClaims=&missing;break;
                    case 7:types.types=1U<<9U;break;
                    case 8:playerX=(int16_t)pos->worldX;playerY=(int16_t)pos->worldY;break;
                }
                assert(!EspNativeSubtype10RaisePublication_commitReinsert(&bad,&life,currentClaims,
                    &combatOwner.deathOrigins,m,lifeTx.positions,pendingCaster,pendingTarget,tile,
                    playerX,playerY,lifeReservationTypes,&types));
                assert(!memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                       !memcmp(topologyBytes,topology->storage,topology->storageBytes));
                interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
                ++guardedRejects;
            }
            /* B5l-c2b1: same actual resident record/origins and canonical
             * topology, but temporary candidate lifecycle/claims owners.
             * Keep the historical c2a witness independently intact. */
            EspNativeMonsterLifecycle coreLife=life;
            EspNativeSubtype10Reservations coreClaims=*reserved;
            EspNativeSubtype10RaiseJournal journal={0};
            const EspNativeSubtype10RaiseJournal emptyJournal={0};
            unsigned coreRejects=0U;
            for(unsigned fault=0;fault<4U;++fault){
                EspNativeSubtype10RaisePublication bad=publication;
                uint16_t actualTarget=target;
                types.types=0U;
                if(fault==0U)bad.logical.after.param1^=1U;
                if(fault==1U)actualTarget=caster;
                if(fault==2U)types.types=1U<<9U;
                if(fault==3U)coreClaims=missing;
                const EspNativeSubtype10Reservations claimsBefore=coreClaims;
                assert(!EspNativeSubtype10RaisePublication_commitOwners(&bad,&coreLife,&coreClaims,
                    &combatOwner.deathOrigins,lifeTx.positions,caster,actualTarget,tile,
                    px,py,lifeReservationTypes,&types,&journal));
                assert(!memcmp(&coreLife,&life,sizeof life)&&
                       !memcmp(&coreClaims,&claimsBefore,sizeof coreClaims)&&
                       !memcmp(&journal,&emptyJournal,sizeof journal)&&
                       !memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                       !memcmp(topologyBytes,topology->storage,topology->storageBytes));
                interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
                coreClaims=*reserved;
                ++coreRejects;
            }
            /* Resolve the exact producer slot captured before the later
             * pile trim. No re-selection or range test at stage2. */
            unsigned pendingRejects=0U;
            EspNativeSubtype10RaisePublication pendingImage,pendingPoison;
            memset(&pendingImage,0xa5,sizeof pendingImage);pendingPoison=pendingImage;
            types.types=1U<<9U;
            assert(EspNativeSubtype10Pending_prepare(pending,turn,ret,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,
                &pendingImage)==ESP_SUBTYPE10_RAISE_BLOCKED);
            assert(!memcmp(&pendingImage,&pendingPoison,sizeof pendingImage));
            types.types=0U;
            assert(EspNativeSubtype10Pending_prepare(pending,turn,ret,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,
                &pendingImage)==ESP_SUBTYPE10_RAISE_READY);
            assert(EspNativeSubtype10RaisePublication_same(&publication,&pendingImage));
            for(unsigned fault=0;fault<9U;++fault){
                EspNativeSubtype10Pending bad=*pending;
                EspNativeGameplayMonsterTurnView badTurn=*turn;
                EspNativeGameplayMonsterRetaliationView badRet=*ret;
                EspNativeSubtype10RaisePublication badImage=pendingImage;
                switch(fault){
                    case 0:bad.weapon=15U;break;
                    case 1:++badTurn.attackProbes;break;
                    case 2:++badTurn.noAttackTurns;break;
                    case 3:badTurn.lastAttackerSpriteIndex=target;break;
                    case 4:badRet.lastResolvedProbe=pending->probe;break;
                    case 5:badRet.observedAttackProbes=pending->probe;break;
                    case 6:bad.arena^=1U;break;
                    case 7:bad.roster^=1U;break;
                    case 8:badImage.target=caster;break;
                }
                assert(!EspNativeSubtype10Pending_commitOwners(&bad,&badTurn,&badRet,&badImage,
                    &coreLife,&coreClaims,&combatOwner.deathOrigins,lifeTx.positions,px,py,
                    lifeReservationTypes,&types,&journal));
                assert(!memcmp(&coreLife,&life,sizeof life)&&!memcmp(&coreClaims,reserved,sizeof coreClaims)&&
                       !memcmp(&journal,&emptyJournal,sizeof journal)&&
                       !memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                       !memcmp(topologyBytes,topology->storage,topology->storageBytes));
                interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
                ++pendingRejects;
            }
            assert(EspNativeSubtype10Pending_commitOwners(pending,turn,ret,&pendingImage,
                &coreLife,&coreClaims,&combatOwner.deathOrigins,lifeTx.positions,px,py,
                lifeReservationTypes,&types,&journal));
            assert(!memcmp(live,&stage.after,sizeof *live)&&
                   !memcmp(&coreLife,&stage.lifecycle,sizeof coreLife)&&
                   !memcmp(&coreClaims,&stage.reservations,sizeof coreClaims)&&
                   !memcmp(&combatOwner.deathOrigins,&stage.origins,sizeof stage.origins)&&
                   EspNativeSubtype10Reservations_valid(&coreClaims,&coreLife,m,lifeTx.positions,&combatOwner.deathOrigins));
            assert(topology->stateFNV1a==publication.reinsert.afterFNV&&
                   topology->nextLinkOrder==publication.reinsert.serialAfter);
            assert(!EspNativeSubtype10RaisePublication_commitOwners(&publication,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,caster,target,tile,
                px,py,lifeReservationTypes,&types,&journal));
            ++coreRejects;
            /* An unexpected owner change cannot be silently overwritten by
             * the inverse. Restore the injected fault, then abort exactly. */
            live->param2^=1U;
            assert(!EspNativeSubtype10RaisePublication_rollbackOwners(&journal));
            assert(live->param2==(stage.after.param2^1U)&&
                   topology->stateFNV1a==publication.reinsert.afterFNV);
            live->param2^=1U;
            ++coreRejects;
            assert(EspNativeSubtype10RaisePublication_rollbackOwners(&journal));
            assert(!EspNativeSubtype10RaisePublication_rollbackOwners(&journal));
            ++coreRejects;
            assert(!memcmp(&coreLife,&life,sizeof life)&&
                   !memcmp(&coreClaims,reserved,sizeof coreClaims)&&
                   !memcmp(&journal,&emptyJournal,sizeof journal)&&
                   !memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                   !memcmp(topologyBytes,topology->storage,topology->storageBytes));
            interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
            assert(EspNativeSubtype10Reservations_valid(&coreClaims,&coreLife,m,lifeTx.positions,&combatOwner.deathOrigins));
            assert(!memcmp(pending,&pendingBefore,sizeof pendingBefore)&&
                   !memcmp(turn,&turnBefore,sizeof turnBefore)&&!memcmp(ret,&retBefore,sizeof retBefore));
            printf("[SUBTYPE10-P3B-B4F-B5LC2B2-PENDING] PASS map=%s target=%u trimmed=%u attempt=%u commit=1 rejects=%u blocked=1 rollback=exact cursor=retained provider=INVALID\n",
                   map,(unsigned)target,hidden,abort,pendingRejects);
            /* B5l-c2c1 terminal outcomes from the same real world snapshot.
             * Producer/consumer are controlled owner views. Effects are
             * still intents: no HUD/audio/facing service runs in this leaf. */
            EspNativeSubtype10Pending closePending=*pending;
            EspNativeGameplayMonsterRetaliationView closeRet=*ret;
            EspNativeSubtype10CloseIntent closeEffect={0};
            const EspNativeSubtype10CloseIntent noEffect={0};
            unsigned closeRejects=0U;
            for(unsigned fault=0;fault<4U;++fault){
                EspNativeSubtype10Pending badPending=*pending;
                EspNativeGameplayMonsterRetaliationView badRet=*ret;
                EspNativeSubtype10CloseIntent badEffect={0};
                types.types=0U;types.available=1U;types.calls=0U;
                EspNativeSubtype10TileTypes read=lifeReservationTypes;
                if(fault==0U)types.available=0U;
                if(fault==1U)read=lifeLateOccupation;
                if(fault==2U)badRet.lastResolvedProbe=pending->probe;
                if(fault==3U)badEffect.message=ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED;
                const EspNativeSubtype10Pending priorPending=badPending;
                const EspNativeGameplayMonsterRetaliationView priorRet=badRet;
                const EspNativeSubtype10CloseIntent priorEffect=badEffect;
                assert(EspNativeSubtype10Close_resolve(&badPending,turn,&badRet,&coreLife,&coreClaims,
                    &combatOwner.deathOrigins,lifeTx.positions,px,py,read,&types,&badEffect)==ESP_SUBTYPE10_CLOSE_INVALID);
                if(fault==1U)assert(types.calls==2U);
                assert(!memcmp(&badPending,&priorPending,sizeof badPending)&&
                       !memcmp(&badRet,&priorRet,sizeof badRet)&&!memcmp(&badEffect,&priorEffect,sizeof badEffect)&&
                       !memcmp(&coreLife,&life,sizeof life)&&!memcmp(&coreClaims,reserved,sizeof coreClaims)&&
                       !memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                       !memcmp(topologyBytes,topology->storage,topology->storageBytes));
                interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
                ++closeRejects;
            }
            types.available=1U;types.calls=0U;types.types=1U<<9U;
            assert(EspNativeSubtype10Close_resolve(&closePending,turn,&closeRet,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,&closeEffect)==ESP_SUBTYPE10_CLOSE_BLOCKED);
            assert(types.calls==1U&&closeEffect.arena==pending->arena&&closeEffect.probe==pending->probe&&
                   closeEffect.caster==caster&&closeEffect.target==target&&
                   closeEffect.message==ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED&&!closeEffect.refreshFacing&&!closeEffect.offerSight);
            const EspNativeSubtype10Pending emptyPending={0};
            EspNativeGameplayMonsterRetaliationView expectedRet=*ret;
            expectedRet.observedAttackProbes=expectedRet.lastResolvedProbe=pending->probe;
            expectedRet.lastAttackerSpriteIndex=caster;++expectedRet.committedAttacks;
            assert(!memcmp(&closePending,&emptyPending,sizeof closePending)&&!memcmp(&closeRet,&expectedRet,sizeof closeRet)&&
                   !memcmp(&coreLife,&life,sizeof life)&&!memcmp(&coreClaims,reserved,sizeof coreClaims)&&
                   !memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                   !memcmp(topologyBytes,topology->storage,topology->storageBytes));
            interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
            /* Replaying a consumed pending is refused even with a free effect
             * slot. Keep the actual emitted blocked intent unchanged. */
            const EspNativeSubtype10CloseIntent blockedEffect=closeEffect;
            closeEffect=noEffect;
            assert(EspNativeSubtype10Close_resolve(&closePending,turn,&closeRet,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,&closeEffect)==ESP_SUBTYPE10_CLOSE_INVALID);
            assert(!memcmp(&closeEffect,&noEffect,sizeof closeEffect)&&!memcmp(&closeRet,&expectedRet,sizeof closeRet));
            assert(blockedEffect.message==ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED);
            ++closeRejects;
            /* Independent success branch: reset only controlled producer
             * and consumer fixture; blocked did not alter any world owner. */
            closePending=*pending;closeRet=*ret;types.types=0U;types.calls=0U;
            assert(EspNativeSubtype10Close_resolve(&closePending,turn,&closeRet,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,&closeEffect)==ESP_SUBTYPE10_CLOSE_RAISED);
            assert(types.calls==2U&&closeEffect.arena==pending->arena&&closeEffect.probe==pending->probe&&
                   closeEffect.target==target&&closeEffect.caster==caster&&
                   closeEffect.message==ESP_SUBTYPE10_CLOSE_MESSAGE_REVIVED&&closeEffect.refreshFacing==1U&&closeEffect.offerSight==1U);
            assert(!memcmp(&closePending,&emptyPending,sizeof closePending)&&!memcmp(&closeRet,&expectedRet,sizeof closeRet)&&
                   !memcmp(&coreLife,&stage.lifecycle,sizeof coreLife)&&!memcmp(&coreClaims,&stage.reservations,sizeof coreClaims)&&
                   !memcmp(&combatOwner.deathOrigins,&stage.origins,sizeof stage.origins)&&!memcmp(live,&stage.after,sizeof *live)&&
                   topology->stateFNV1a==publication.reinsert.afterFNV&&
                   EspNativeSubtype10Reservations_valid(&coreClaims,&coreLife,m,lifeTx.positions,&combatOwner.deathOrigins));
            const EspNativeSubtype10CloseIntent raisedEffect=closeEffect;
            assert(EspNativeSubtype10Close_resolve(&closePending,turn,&closeRet,&coreLife,&coreClaims,
                &combatOwner.deathOrigins,lifeTx.positions,px,py,lifeReservationTypes,&types,&closeEffect)==ESP_SUBTYPE10_CLOSE_INVALID);
            assert(!memcmp(&closeEffect,&raisedEffect,sizeof closeEffect)&&!memcmp(&closeRet,&expectedRet,sizeof closeRet));
            ++closeRejects;
            assert(!memcmp(&savedRng,EspNativeProcessRng_live(),sizeof savedRng)&&hostDeathCues()==cues);
            /* Preserve c2c1 witness, then independently run real combat
             * presentation closure from the identical before image. */
            assert(EspNativeGameplayMonsterState_restoreInPlace(&before));
            combatOwner=savedOwner;coreLife=life;coreClaims=*reserved;
            assert(EspMapSpriteTopology_rollbackMonsterReinsert(&publication.reinsert));
            interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
            EspNativeSubtype10SightCandidate sight={0},expectedSight={0};
            const EspNativeSubtype10SightCandidate noSight={0};
            const uint32_t priorHoldMs=painSoundHoldUntilMs;
            const uint16_t priorHoldSprite=painSoundHoldSprite;
            const EspNativeGameplayMonsterRecord* offered=EspNativeGameplayMonsterState_find(target);
            assert(offered&&!offered->alive);
            /* Independent oracle for exact field1/priority selection. */
            if(EspNativeMonsterSfx_lookup(offered->mType,1U)){
                expectedSight.arena=m->sourceArenaFNV1a;expectedSight.sprite=target;
                expectedSight.subtype=offered->subtype;expectedSight.mType=offered->mType;
            }
            unsigned sightChecks=0U;
            for(uint16_t j=0;j<m->count;++j){
                const EspNativeGameplayMonsterRecord* prior=&m->records[j];
                if(!EspNativeMonsterSfx_lookup(prior->mType,1U))continue;
                EspNativeSubtype10SightCandidate previous={m->sourceArenaFNV1a,prior->spriteIndex,prior->subtype,prior->mType};
                EspNativeSubtype10SightCandidate chosen;
                assert(subtype10SightOffer(m,&previous,offered,&chosen));
                const EspNativeSubtype10SightCandidate* want=
                    expectedSight.arena&&offered->subtype>prior->subtype?&expectedSight:&previous;
                assert(!memcmp(&chosen,want,sizeof chosen));
                ++sightChecks;
            }
            assert(sightChecks);
            /* Independent consumer views: the raw producer, activation
             * delivery, visual completion and scheduler pause are separate.
             * These are controlled views, not installed resident owners. */
            const EspNativeSubtype10TurnPause pause={pending->arena,pending->turn,pending->probe,caster,0U};
            EspNativeGameplayMonsterTurnView delivered=*turn;
            EspNativeGameplayMonsterAttackVisualView visual={0};
            visual.sourceArenaFNV1a=pause.arena;visual.active=1U;
            visual.observedAttackProbes=visual.completedProbe=pause.probe;
            visual.activeSpriteIndex=UINT16_MAX;
            closePending=*pending;closeRet=*ret;closeEffect=noEffect;
            types.types=1U<<9U;types.calls=0U;
            unsigned consumerRejects=0U;
            for(unsigned fault=0;fault<9U;++fault){
                EspNativeGameplayMonsterTurnView rawBad=*turn,deliveredBad=delivered;
                EspNativeGameplayMonsterAttackVisualView visualBad=visual;
                EspNativeSubtype10TurnPause pauseBad=pause;
                int complete=1;
                switch(fault){
                    case 0: --deliveredBad.attackProbes;break;
                    case 1: ++rawBad.attackProbes;break;
                    case 2: ++deliveredBad.noAttackTurns;break;
                    case 3: deliveredBad.lastAttackerSpriteIndex=target;break;
                    case 4: visualBad.sourceArenaFNV1a^=1U;break;
                    case 5: --visualBad.completedProbe;break;
                    case 6: visualBad.activeProbe=pause.probe;break;
                    case 7: complete=0;break;
                    case 8: pauseBad.caster=target;break;
                }
                assert(EspNativeSubtype10TurnConsumer_close(&pauseBad,&rawBad,&deliveredBad,&visualBad,complete,
                    &closePending,&closeRet,&coreLife,&coreClaims,lifeTx.positions,px,py,
                    lifeReservationTypes,&types,&sight,&closeEffect)==ESP_SUBTYPE10_CLOSE_INVALID);
                assert(!types.calls&&!memcmp(&closePending,pending,sizeof closePending)&&
                    !memcmp(&closeRet,ret,sizeof closeRet)&&!memcmp(&coreLife,&life,sizeof coreLife)&&
                    !memcmp(&coreClaims,reserved,sizeof coreClaims)&&!memcmp(&closeEffect,&noEffect,sizeof closeEffect)&&
                    !memcmp(&sight,&noSight,sizeof sight));
                interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
                ++consumerRejects;
            }
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect));
            /* BLOCKED must not alter any presentation owner or sight slot. */
            assert(EspNativeSubtype10TurnConsumer_close(&pause,turn,&delivered,&visual,1,
                &closePending,&closeRet,&coreLife,&coreClaims,lifeTx.positions,px,py,
                lifeReservationTypes,&types,&sight,&closeEffect)==ESP_SUBTYPE10_CLOSE_BLOCKED);
            assert(!memcmp(&sight,&noSight,sizeof sight)&&!memcmp(&closeEffect,&blockedEffect,sizeof closeEffect)&&
                   !memcmp(&closeRet,&expectedRet,sizeof closeRet)&&!memcmp(&closePending,&emptyPending,sizeof closePending)&&
                   !memcmp(&coreLife,&life,sizeof life)&&!memcmp(&coreClaims,reserved,sizeof coreClaims));
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect));
            EspNativeSubtype10CloseIntent ack=closeEffect;
            ack.target=caster;
            assert(!EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(!memcmp(&closeEffect,&blockedEffect,sizeof closeEffect));
            ack=closeEffect;
            /* Model an independent successful HUD handoff, not actual HUD IO. */
            assert(EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(!EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect));
            consumerRejects+=2U;
            interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
            /* Inject still-live target leases, not elapsed timers: syncOwner
             * must not settle them during its projection reads. */
            combatOwner.deathSpriteIndex=target;combatOwner.deathUntilMs=20000U;combatOwner.deathFinalGib=0U;
            combatOwner.view.painSpriteIndex=target;combatOwner.painUntilMs=20000U;
            painSoundHoldSprite=target;painSoundHoldUntilMs=20000U;
            const MonsterCombatOwner leasedOwner=combatOwner;
            closePending=*pending;closeRet=*ret;closeEffect=noEffect;types.types=0U;types.calls=0U;
            sight.arena=m->sourceArenaFNV1a^1U;sight.sprite=target;
            const EspNativeSubtype10SightCandidate staleSight=sight;
            assert(EspNativeGameplayMonsterCombat_closeSubtype10(&closePending,turn,&closeRet,
                &coreLife,&coreClaims,lifeTx.positions,px,py,lifeReservationTypes,&types,
                &sight,&closeEffect)==ESP_SUBTYPE10_CLOSE_INVALID);
            assert(!types.calls&&!memcmp(&sight,&staleSight,sizeof sight)&&
                   !memcmp(&closePending,pending,sizeof closePending)&&!memcmp(&closeRet,ret,sizeof closeRet)&&
                   !memcmp(&closeEffect,&noEffect,sizeof closeEffect)&&
                   painSoundHoldSprite==target&&painSoundHoldUntilMs==20000U);
            interleaveExact(&before,&drops,&player,&savedRng,&leasedOwner);
            sight=noSight;
            assert(EspNativeSubtype10TurnConsumer_close(&pause,turn,&delivered,&visual,1,
                &closePending,&closeRet,&coreLife,&coreClaims,lifeTx.positions,px,py,
                lifeReservationTypes,&types,&sight,&closeEffect)==ESP_SUBTYPE10_CLOSE_RAISED);
            MonsterCombatOwner expectedOwner=leasedOwner;
            expectedOwner.deathOrigins=stage.origins;
            expectedOwner.gibbedBits[target>>3U]&=(uint8_t)~(1U<<(target&7U));
            expectedOwner.corpseBits[target>>3U]&=(uint8_t)~(1U<<(target&7U));
            expectedOwner.deathSpriteIndex=expectedOwner.view.painSpriteIndex=MONSTER_NO_SPRITE;
            expectedOwner.deathUntilMs=expectedOwner.painUntilMs=0U;expectedOwner.deathFinalGib=0U;
            expectedOwner.view.currentMonsterFNV1a=currentMonsterFNV();expectedOwner.visualRedrawPending=1U;
            EspNativeSubtype10CloseIntent expectedEffect=raisedEffect;expectedEffect.offerSight=0U;
            assert(!memcmp(&combatOwner,&expectedOwner,sizeof combatOwner)&&
                   painSoundHoldSprite==MONSTER_NO_SPRITE&&!painSoundHoldUntilMs&&
                   !memcmp(&closeEffect,&expectedEffect,sizeof closeEffect)&&!memcmp(&sight,&expectedSight,sizeof sight)&&
                   !memcmp(&closeRet,&expectedRet,sizeof closeRet)&&!memcmp(&closePending,&emptyPending,sizeof closePending)&&
                   !memcmp(&coreLife,&stage.lifecycle,sizeof coreLife)&&!memcmp(&coreClaims,&stage.reservations,sizeof coreClaims));
            uint8_t raisedVisual;
            assert(EspMapSpriteTopology_getVisualState(target,&raisedVisual)&&
                   (raisedVisual&0x8fU)==(hidden?0x80U:0U));
            assert(!memcmp(&savedRng,EspNativeProcessRng_live(),sizeof savedRng)&&hostDeathCues()==cues);
            printf("[SUBTYPE10-P3B-B4F-B5LC2C2-PRESENT] PASS map=%s target=%u trimmed=%u attempt=%u raised=1 blocked=1 rejects=1 sightChecks=%u leases=cleared rng=exact provider=INVALID\n",
                   map,(unsigned)target,hidden,abort,sightChecks);
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect));
            ack=closeEffect;ack.refreshFacing=0U;
            assert(!EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(!memcmp(&closeEffect,&expectedEffect,sizeof closeEffect));
            ack=closeEffect;
            assert(EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(!EspNativeSubtype10TurnConsumer_ack(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect,&ack));
            assert(EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&closeRet,&closePending,&closeEffect));
            EspNativeGameplayMonsterRetaliationView wrongRet=closeRet;
            ++wrongRet.lastResolvedProbe;
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&wrongRet,&closePending,&closeEffect));
            wrongRet=closeRet;wrongRet.lastAttackerSpriteIndex=target;
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&delivered,&wrongRet,&closePending,&closeEffect));
            EspNativeGameplayMonsterTurnView later=delivered;++later.attackProbes;
            assert(!EspNativeSubtype10TurnConsumer_canResume(&pause,turn,&later,&closeRet,&closePending,&closeEffect));
            consumerRejects+=5U;
            assert(consumerRejects==16U&&!memcmp(&sight,&expectedSight,sizeof sight)&&
                !memcmp(&savedRng,EspNativeProcessRng_live(),sizeof savedRng)&&hostDeathCues()==cues);
            printf("[SUBTYPE10-P3B-B4F-B5LC2C3A-CONSUMER] PASS map=%s target=%u trimmed=%u attempt=%u closed=2 ack=2 rejects=%u resume=exact rng=exact provider=INVALID\n",
                   map,(unsigned)target,hidden,abort,consumerRejects);
            painSoundHoldSprite=priorHoldSprite;painSoundHoldUntilMs=priorHoldMs;
            /* Explicit fixture teardown of a CLOSED transaction, not a
             * production rollback API. Preserve all earlier c2a witnesses. */
            assert(EspNativeGameplayMonsterState_restoreInPlace(&before));
            combatOwner=savedOwner;
            coreLife=life;coreClaims=*reserved;
            assert(EspMapSpriteTopology_rollbackMonsterReinsert(&publication.reinsert));
            assert(!memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
                   !memcmp(topologyBytes,topology->storage,topology->storageBytes));
            interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
            assert(!memcmp(turn,&turnBefore,sizeof turnBefore)&&!memcmp(ret,&retBefore,sizeof retBefore)&&
                   !memcmp(pending,&pendingBefore,sizeof pendingBefore));
            printf("[SUBTYPE10-P3B-B4F-B5LC2C1-CLOSE] PASS map=%s target=%u trimmed=%u attempt=%u raised=1 blocked=1 rejects=%u claimBlocked=retained cursor=closed effects=intent rng=exact provider=INVALID\n",
                   map,(unsigned)target,hidden,abort,closeRejects);
            assert(coreRejects==7U);
            printf("[SUBTYPE10-P3B-B4F-B5LC2B1-CORE] PASS map=%s target=%u trimmed=%u attempt=%u commit=1 rejects=%u rollback=exact pending=deferred provider=INVALID\n",
                   map,(unsigned)target,hidden,abort,coreRejects);
            types.types=0U;
            assert(EspNativeSubtype10RaisePublication_commitReinsert(&publication,&life,reserved,
                &combatOwner.deathOrigins,m,lifeTx.positions,caster,target,tile,px,py,lifeReservationTypes,&types));
            ++guardedCommits;
            assert(!EspNativeSubtype10RaisePublication_commitReinsert(&publication,&life,reserved,
                &combatOwner.deathOrigins,m,lifeTx.positions,caster,target,tile,px,py,lifeReservationTypes,&types));
            ++guardedRejects;
            assert(!EspMapSpriteTopology_commitMonsterReinsert(&reinsert));
            assert(topology->nextLinkOrder==reinsert.serialAfter&&topology->stateFNV1a==reinsert.afterFNV);
            assert(topology->linkedCount==topologyBefore.linkedCount);
            assert(topology->hiddenCount==topologyBefore.hiddenCount+!!(reinsert.visualAfter&0x80U)-!!(reinsert.visualBefore&0x80U));
            assert(EspMapSpriteTopology_getEntity(target,&type,&sub,&link,&order));
            assert(!(link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))&&!order);
        }
        *live=stage.after;
        combatOwner.deathOrigins=stage.origins;
        combatOwner.view.currentMonsterFNV1a=currentMonsterFNV();
        /* Clear the obsolete corpse presentation on raise. Persistent
         * legacy entity gib history is NOT represented by this transient
         * bitset; the canonical sprite visual is committed by topology. */
        setCorpseReady(target,0);setGibbed(target,0);
        lifeTx.committed=stage.lifecycle;
        if(spatial){
            assert(EspMapSpriteTopology_getEntity(target,&type,&sub,&link,&order));
            assert(type==1U&&sub==stage.after.subtype&&
                   (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))==
                       (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)&&
                   (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile&&order==reinsert.serialAfter);
            /* Only the target visual byte, two order bytes and serial
             * may change. The serial lives in the view. */
            size_t offset=(size_t)(topology->linkOrdersLE-topology->storage)+2U*target;
            size_t vo=(size_t)(topology->visualStates-topology->storage)+target;
            for(size_t j=0;j<topology->storageBytes;++j)
                if(j!=offset&&j!=offset+1U&&j!=vo)assert(topology->storage[j]==topologyBytes[j]);
            uint8_t visual,base;
            assert(EspMapSpriteTopology_getVisualStateBase(target,&base)&&base==reinsert.visualAfter);
            assert(EspMapSpriteTopology_getVisualState(target,&visual)&&(visual&0x8fU)==(hidden?0x80U:0U));
            assert(EspNativeGameplayMonsterCombat_deathOrigin(target)==ESP_SUBTYPE10_DEATH_ALIVE);
            assert(!gibbed(target)&&!corpseReady(target));
            /* Pain overlay must not unhide a logically live trimmed target. */
            const MonsterCombatOwner raisedOwner=combatOwner;
            combatOwner.view.painSpriteIndex=target;combatOwner.painUntilMs=13000U;
            assert(EspMapSpriteTopology_getVisualState(target,&visual)&&(visual&0x80U)==(hidden?0x80U:0U));
            combatOwner=raisedOwner;
        }
        assert(EspNativeSubtype10Reservations_valid(&stage.reservations,&lifeTx.committed,m,lifeTx.positions,&combatOwner.deathOrigins));
        assert(EspNativeGameplayMonsterState_snapshot(&after)&&after.count==before.count);
        for(unsigned i=0;i<before.count;++i)
            assert(!memcmp(&after.records[i],i==(unsigned)ordinal?&stage.after:&before.records[i],sizeof stage.after));
        assert(EspNativeGameplayMonsterPosition_snapshot(&check)&&!memcmp(&positions,&check,sizeof check));
        EspNativeGameplayMonsterDropSnapshot now;
        EspNativeGameplayPlayerState ps;
        assert(EspNativeGameplayMonsterDrop_snapshot(&now)&&!memcmp(&drops,&now,sizeof now));
        assert(EspNativeGameplayPlayerState_snapshot(&ps)&&!memcmp(&player,&ps,sizeof ps));
        assert(!memcmp(&savedRng,EspNativeProcessRng_live(),sizeof savedRng)&&hostDeathCues()==cues);
        /* Exercise real combat journal bodies only on the accepted,
         * spatially composed raise. The host still owns all publication. */
        if(!abort&&spatial)lifeRepeatDeath(runtime,target,hidden,map);
        /* First pass simulates technical publication rejection; second is
         * logical acceptance followed by explicit host fixture teardown. */
        assert(EspNativeGameplayMonsterState_restoreInPlace(&before));
        combatOwner=savedOwner;lifeTx.committed=savedLife;
        if(spatial){
            EspMapSpriteTopologyMonsterReinsert forged=reinsert;
            forged.beforeFNV^=1U;
            assert(!EspMapSpriteTopology_rollbackMonsterReinsert(&forged));
            assert(EspMapSpriteTopology_rollbackMonsterReinsert(&reinsert));
            assert(!EspMapSpriteTopology_rollbackMonsterReinsert(&reinsert));
        }
        assert(!memcmp(&topologyBefore,topology,sizeof topologyBefore)&&
               !memcmp(topologyBytes,topology->storage,topology->storageBytes));
        interleaveExact(&before,&drops,&player,&savedRng,&savedOwner);
        assert(EspNativeSubtype10Reservations_valid(reserved,&savedLife,m,lifeTx.positions,&combatOwner.deathOrigins));
        if(!abort)break;
    }
    assert(guardedCommits==2U*spatial&&guardedRejects==20U*spatial);
    printf("[SUBTYPE10-P3B-B4F-B5LC2A-PREFLIGHT] %s map=%s target=%u trimmed=%u commits=%u rejects=%u topologyRollback=exact provider=INVALID\n",
           spatial?"PASS":"TILE_MISMATCH",map,(unsigned)target,hidden,guardedCommits,guardedRejects);
    printf("[SUBTYPE10-P3B-B4F-B5LB2-VISUAL] %s map=%s target=%u trimmed=%u canonicalVisual=%u liveLink=%u painPreservesHide=%u rollback=%u entityGibHistory=deferred provider=INVALID\n",
           spatial?"PASS":"TILE_MISMATCH",map,(unsigned)target,hidden,spatial,spatial,spatial,spatial);
    printf("[SUBTYPE10-P3B-B4F-B5LB1-LINK] %s map=%s target=%u trimmed=%u reinsert=%u rollback=%u normalVisual=%u trimmedLiveVisual=deferred provider=INVALID\n",
           spatial?"PASS":"TILE_MISMATCH",map,(unsigned)target,hidden,spatial,spatial,spatial&&!hidden);
    printf("[SUBTYPE10-P3B-B4F-B5LA-RAISE] PASS map=%s caster=%u target=%u trimmed=%u blocked=2 invalid=3 logicalRollback=1 logicalCommit=1 dropOnce=exact rng=untouched topology=deferred provider=INVALID\n",
           map,(unsigned)caster,(unsigned)target,hidden);
}

void hostLifecyclePile(DoomRPG_t* runtime,const char* map){
    enum { PILE_COUNT=4 };
    uint16_t sprites[PILE_COUNT];unsigned found=0;
    const EspNativeGameplayMonsterView* m=lifeMonsters();
    for(uint16_t i=0;i<m->count&&found<PILE_COUNT;++i){
        const EspNativeGameplayMonsterRecord* row=&m->records[i];
        uint8_t type,sub;uint16_t link,order;
        if(!row->alive||row->subtype==1U||specialDeath(row->subtype))continue;
        assert(EspMapSpriteTopology_getEntityBase(row->spriteIndex,&type,&sub,&link,&order));
        if(type==1U&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))sprites[found++]=row->spriteIndex;
    }
    if(found!=PILE_COUNT){
        printf("[SUBTYPE10-P3B-B4F-B5J-PILE] NO_QUAD map=%s eligible=%u provider=INVALID\n",map,found);
        return;
    }
    hostDeathClock(12345U);assert(syncOwner());
    assert(!lifeTx.active);
    const MonsterCombatOwner savedOwner=combatOwner;
    const Random_t savedRng=*EspNativeProcessRng_live();
    /* Independent owner lifetime proof before moving the controlled pile.
     * Compare the actual private storage to the existing caller-owned
     * initialization on the real map roster. No firmware bootstrap claim. */
    const EspNativeGameplayMonsterPositionView* initialPositions=EspNativeGameplayMonsterPosition_view();
    const uint32_t arena=m->sourceArenaFNV1a;
    EspNativeMonsterLifecycle initialHistory;
    EspNativeSubtype10Reservations initialClaims;
    assert(EspNativeMonsterLifecycle_init(&initialHistory,m,1U)&&
        EspNativeSubtype10Reservations_init(&initialClaims,&initialHistory,m,initialPositions,&combatOwner.deathOrigins,1U));
    assert(!EspNativeSubtype10World_view(arena));
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,m,initialPositions,&combatOwner.deathOrigins));
    const EspNativeSubtype10World* history=EspNativeSubtype10World_view(arena);
    assert(history&&!memcmp(&history->lifecycle,&initialHistory,sizeof initialHistory)&&
        !memcmp(&history->reservations,&initialClaims,sizeof initialClaims));
    assert(!EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_LEGACY_LOAD,m,initialPositions,&combatOwner.deathOrigins));
    assert(EspNativeSubtype10World_retire(arena)&&!EspNativeSubtype10World_view(arena));
    assert(!memcmp(&combatOwner,&savedOwner,sizeof savedOwner)&&!memcmp(EspNativeProcessRng_live(),&savedRng,sizeof savedRng));
    printf("[SUBTYPE10-B5MA-WORLD-MAP] PASS map=%s roster=%u image=exact handback=exact provider=INVALID\n",map,(unsigned)m->count);
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds,pool;
    EspNativeGameplayPlayerState savedPlayer,fixture,expectedPlayer;
    EspNativeGameplayMonsterPositionSnapshot savedPositions,pilePositions,checkPositions;
    EspNativeGameplayMonsterPositionRecord before[PILE_COUNT],after[PILE_COUNT];
    EspNativeGameplayMonsterRecord victims[PILE_COUNT];
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&EspNativeGameplayMonsterDrop_snapshot(&ds)&&
           EspNativeGameplayPlayerState_snapshot(&savedPlayer)&&
           EspNativeGameplayMonsterPosition_snapshot(&savedPositions));
    for(unsigned i=0;i<PILE_COUNT;++i){
        const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(sprites[i]);
        assert(p);before[i]=*p;after[i]=before[0];after[i].spriteIndex=sprites[i];
        victims[i]=*EspNativeGameplayMonsterState_find(sprites[i]);
        assert(EspNativeGameplayMonsterPosition_commitPrepared(&before[i],&after[i]));
    }
    assert(EspNativeGameplayMonsterPosition_snapshot(&pilePositions));
    fixture=savedPlayer;fixture.currentXP=fixture.xpGained=0U;fixture.nextLevelXP=1000000U;
    Random_t rng={0},expectedRng;
    for(unsigned i=0;i<PILE_COUNT;++i){
        rng.randTable[5U*i]=7U;lifeSeedWord(&rng,5U*i+1U,0x1ffU);
    }
    expectedRng=rng;expectedRng.nextRand=5U*PILE_COUNT;
    unsigned scenarios=0,hiddenTotal=0,reservationCases=0;
    const uint16_t caster=lifeReservationCaster(sprites,PILE_COUNT);
    for(unsigned empty=0;empty<2U;++empty){
        memset(&lifeTx,0,sizeof lifeTx);lifeTx.positions=EspNativeGameplayMonsterPosition_view();
        assert(EspNativeMonsterLifecycle_init(&lifeTx.committed,lifeMonsters(),1U));
        EspNativeSubtype10Reservations freshReservation;
        assert(EspNativeSubtype10Reservations_init(&freshReservation,&lifeTx.committed,lifeMonsters(),lifeTx.positions,&combatOwner.deathOrigins,1U));
        if(empty){
            for(uint16_t i=0;i<m->count;++i)
                assert(EspNativeMonsterLifecycle_activate(&lifeTx.committed,lifeMonsters(),m->records[i].spriteIndex));
        }else{
            for(unsigned i=0;i<PILE_COUNT;++i)
                assert(EspNativeMonsterLifecycle_activate(&lifeTx.committed,lifeMonsters(),sprites[i]));
            if(!lifeTx.committed.inactive.count)continue; /* same case as empty */
        }
        assert((lifeTx.committed.inactive.count==0U)==empty);
        const EspNativeMonsterLifecycle initial=lifeTx.committed;
        for(unsigned abort=1U;;--abort){
            assert(EspNativeGameplayPlayerState_restore(&fixture));
            *EspNativeProcessRng_live()=rng;hostDeathClock(12345U);hostDeathAudio(1U);
            expectedPlayer=fixture;
            const uint32_t sequence=100U+2U*empty+abort;
            const MonsterCombatOwner initialOwner=combatOwner;
            EspNativeSubtype10Reservations reservation=freshReservation;
            EspNativeSubtype10Pending pending={0};
            EspNativeGameplayMonsterTurnView pendingTurn={0};
            EspNativeGameplayMonsterRetaliationView pendingRet={0};
            pendingTurn.sourceArenaFNV1a=pendingRet.sourceArenaFNV1a=m->sourceArenaFNV1a;
            pendingTurn.active=pendingRet.active=1U;
            pendingTurn.noAttackTurns=sequence;
            pendingTurn.attackProbes=pendingRet.observedAttackProbes=pendingRet.lastResolvedProbe=7U;
            lifeBegin();
            assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,sequence));
            for(unsigned i=0;i<PILE_COUNT;++i){
                const EspNativeMonsterLifecycle prior=lifeTx.staged;
                assert(EspNativeGameplayMonsterDrop_snapshot(&pool));
                EspNativeGameplaySplashHit hit={sprites[i],255U,255U};
                assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,sequence));
                lifePileProject(&prior);
                lifePileCheck(sprites,i+1U,empty,0U);
                if(i==0U&&caster!=MONSTER_NO_SPRITE){
                    LifeReservationTypes types={0,0,1,0};
                    EspNativeSubtype10Reservations next;
                    uint16_t selected=UINT16_MAX;
                    assert(lifeReservationPrepare(&reservation,&lifeTx.staged,caster,sprites[0],83U,0,&types,&combatOwner.deathOrigins,&next,&selected)==ESP_SUBTYPE10_CORPSE_FOUND);
                    assert(selected==sprites[0]&&types.calls==1U);
                    /* The same controlled stationary position as the
                     * historical reservation witness, but producer owns
                     * the selection, slot and sequence in one operation. */
                    EspNativeGameplayMonsterPositionView view=*lifeTx.positions;
                    EspNativeGameplayMonsterPositionRecord rows[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
                    memcpy(rows,view.records,view.count*sizeof *rows);view.records=rows;
                    int ci=EspNativeMonsterLifecycle_ordinal(m,caster);
                    int vi=EspNativeMonsterLifecycle_ordinal(m,sprites[0]);
                    assert(ci>=0&&vi>=0);
                    rows[ci].worldX=(uint16_t)(rows[vi].worldX==2016U?rows[vi].worldX-64U:rows[vi].worldX+64U);
                    rows[ci].worldY=rows[vi].worldY;
                    rows[ci].tileIndex=(uint16_t)((rows[ci].worldY>>6U)*32U+(rows[ci].worldX>>6U));
                    EspNativeMonsterLifecycle castingLife=lifeTx.staged;
                    assert(EspNativeMonsterLifecycle_activate(&castingLife,m,caster));
                    const EspNativeSubtype10Pending emptyPending={0};
                    const EspNativeGameplayMonsterTurnView idleTurn=pendingTurn;
                    const EspNativeSubtype10Reservations idleClaims=reservation;
                    types.calls=0U;
                    assert(EspNativeSubtype10Pending_arm(&pending,&pendingTurn,&pendingRet,&reservation,
                        &castingLife,m,&view,&combatOwner.deathOrigins,caster,84U,
                        (int16_t)rows[ci].worldX,(int16_t)rows[ci].worldY,lifeReservationTypes,&types)==ESP_SUBTYPE10_CORPSE_NONE);
                    assert(!types.calls&&!memcmp(&pending,&emptyPending,sizeof pending)&&
                           !memcmp(&pendingTurn,&idleTurn,sizeof pendingTurn)&&!memcmp(&reservation,&idleClaims,sizeof reservation));
                    types.available=0U;
                    assert(EspNativeSubtype10Pending_arm(&pending,&pendingTurn,&pendingRet,&reservation,
                        &castingLife,m,&view,&combatOwner.deathOrigins,caster,83U,
                        (int16_t)rows[ci].worldX,(int16_t)rows[ci].worldY,lifeReservationTypes,&types)==ESP_SUBTYPE10_CORPSE_INVALID);
                    assert(!memcmp(&pending,&emptyPending,sizeof pending)&&!memcmp(&pendingTurn,&idleTurn,sizeof pendingTurn)&&
                           !memcmp(&reservation,&idleClaims,sizeof reservation));
                    types.available=1U;types.calls=0U;
                    assert(EspNativeSubtype10Pending_arm(&pending,&pendingTurn,&pendingRet,&reservation,
                        &castingLife,m,&view,&combatOwner.deathOrigins,caster,83U,
                        (int16_t)rows[ci].worldX,(int16_t)rows[ci].worldY,lifeReservationTypes,&types)==ESP_SUBTYPE10_CORPSE_FOUND);
                    assert(types.calls==1U&&!memcmp(&reservation,&next,sizeof reservation)&&
                           pending.target==selected&&pending.caster==caster&&pending.weapon==18U&&pending.probe==8U&&
                           pendingTurn.lastAttackerSpriteIndex==caster&&pendingTurn.attackProbes==8U);
                    const EspNativeSubtype10Pending armed=pending;
                    const EspNativeGameplayMonsterTurnView armedTurn=pendingTurn;
                    assert(EspNativeSubtype10Pending_arm(&pending,&pendingTurn,&pendingRet,&reservation,
                        &castingLife,m,&view,&combatOwner.deathOrigins,caster,83U,
                        (int16_t)rows[ci].worldX,(int16_t)rows[ci].worldY,lifeReservationTypes,&types)==ESP_SUBTYPE10_CORPSE_INVALID);
                    assert(types.calls==1U&&!memcmp(&pending,&armed,sizeof pending)&&
                           !memcmp(&pendingTurn,&armedTurn,sizeof pendingTurn)&&!memcmp(&reservation,&next,sizeof reservation));
                }
                directCheckDrop(&pool,&victims[i],0x1ffU);
                unsigned xp=EspNativeGameplayCombatMath_monsterExp(&victims[i]);
                expectedPlayer.currentXP+=xp;expectedPlayer.xpGained+=xp;
                assert(!memcmp(&expectedPlayer,EspNativeGameplayPlayerState_view(),sizeof expectedPlayer));
            }
            assert(lifeTx.prepares==PILE_COUNT&&lifeTx.classified==PILE_COUNT&&lifeTx.spawns==PILE_COUNT);
            assert(!hostDeathCues()&&!memcmp(&expectedRng,EspNativeProcessRng_live(),sizeof expectedRng));
            assert(EspNativeGameplayMonsterPosition_snapshot(&checkPositions)&&
                   !memcmp(&pilePositions,&checkPositions,sizeof pilePositions));
            if(caster!=MONSTER_NO_SPRITE)lifeReservationAfterPile(&reservation,caster,sprites,empty);
            if(abort){
                EspNativeGameplaySplashHit duplicate={sprites[0],255U,255U};
                assert(!EspNativeGameplayMonsterCombat_applySplash(runtime,&duplicate,1U,sequence));
                interleaveExact(&ms,&ds,&fixture,&rng,&initialOwner);
                lifeEnd(0U);
                if(caster!=MONSTER_NO_SPRITE){
                    assert(!EspNativeSubtype10Reservations_valid(&reservation,&lifeTx.committed,lifeMonsters(),lifeTx.positions,&combatOwner.deathOrigins));
                    reservation=freshReservation;
                    memset(&pending,0,sizeof pending); /* controlled fixture teardown only */
                    assert(EspNativeSubtype10Reservations_valid(&reservation,&lifeTx.committed,lifeMonsters(),lifeTx.positions,&combatOwner.deathOrigins));
                }
                assert(!memcmp(&initial,&lifeTx.committed,sizeof initial)&&!hostDeathCues());
                assert(!EspNativeGameplayMonsterCombat_splashSequenceArmed(sequence));
                for(unsigned i=0;i<PILE_COUNT;++i){
                    uint8_t visual;
                    assert(EspMapSpriteTopology_getVisualState(sprites[i],&visual)&&
                           (visual&0x8fU)==0U);
                }
            }else{
                assert(EspNativeGameplayMonsterCombat_commitSplashSequence(sequence));
                lifeEnd(1U);
                assert(EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(sequence));
                assert(!EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(sequence)&&hostDeathCues()==PILE_COUNT);
                hostDeathClock(12594U);lifePileCheck(sprites,PILE_COUNT,empty,0U);
                hostDeathClock(12595U);lifePileCheck(sprites,PILE_COUNT,empty,1U);
                assert(EspNativeGameplayMonsterDrop_snapshot(&pool)&&pool.spawnSerial==ds.spawnSerial+PILE_COUNT);
                ++scenarios;hiddenTotal+=2U-empty;
                if(caster!=MONSTER_NO_SPRITE){
                    assert(EspNativeSubtype10Reservations_valid(&reservation,&lifeTx.committed,lifeMonsters(),lifeTx.positions,&combatOwner.deathOrigins));
                    ++reservationCases;
                    lifeRaiseStage(runtime,&reservation,caster,sprites[0],!empty,map,&pending,&pendingTurn,&pendingRet);
                }
                /* Explicit host teardown, not a legal resurrection or SAVE. */
                assert(EspNativeGameplayMonsterState_restoreInPlace(&ms));
                assert(EspNativeGameplayMonsterDrop_restore(&ds));
                assert(EspNativeGameplayPlayerState_restore(&savedPlayer));
                *EspNativeProcessRng_live()=savedRng;combatOwner=savedOwner;
                hostDeathClock(12345U);hostDeathAudio(0U);
                interleaveExact(&ms,&ds,&savedPlayer,&savedRng,&savedOwner);
                break;
            }
        }
    }
    for(unsigned i=0;i<PILE_COUNT;++i)
        assert(EspNativeGameplayMonsterPosition_rollbackPrepared(&after[i],&before[i]));
    assert(EspNativeGameplayMonsterPosition_snapshot(&checkPositions)&&
           !memcmp(&savedPositions,&checkPositions,sizeof savedPositions));
    memset(&lifeTx,0,sizeof lifeTx);
    assert(scenarios>=1U&&hiddenTotal>=1U);
    if(caster==MONSTER_NO_SPRITE)printf("[SUBTYPE10-P3B-B4F-B5K-CLAIM] NO_CASTER map=%s provider=INVALID\n",map);
    else printf("[SUBTYPE10-P3B-B4F-B5K-CLAIM] PASS map=%s caster=%u cases=%u trimPreservesClaim=yes firstEligible=yes unknown=closed rollback=external provider=INVALID\n",map,(unsigned)caster,reservationCases);
    printf("[SUBTYPE10-P3B-B4F-B5J-PILE] PASS map=%s scenarios=%u deaths=%u hidden=%u lateRollback=%u commit=%u headExcluded=1 provenance=normal positionHandback=exact provider=INVALID\n",
           map,scenarios,PILE_COUNT*scenarios,hiddenTotal,scenarios,scenarios);
}
