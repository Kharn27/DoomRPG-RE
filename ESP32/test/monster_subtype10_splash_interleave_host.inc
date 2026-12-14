#include "esp_native_gameplay_monster_position.h"
#include "esp_entity_def_type_catalog.h"
/* Appended only to the host copy of the real MonsterCombat translation
 * unit. Inject a previous direct-death presentation lease (not a direct
 * attack), then execute the real splash transaction and its rollback.
 * No production hook, no renderer or attack legality claim. */
#include <assert.h>

void hostDeathClock(unsigned now);
void hostDeathAudio(unsigned mode);
unsigned hostDeathCues(void);
int hostOriginalDrop(uint32_t roll,uint8_t sub,int32_t parm,int* type,int* subtype);

static void interleaveExact(const EspNativeGameplayMonsterStateSnapshot* monsters,
                            const EspNativeGameplayMonsterDropSnapshot* drops,
                            const EspNativeGameplayPlayerState* player,
                            const Random_t* rng,
                            const MonsterCombatOwner* owner) {
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds;
    EspNativeGameplayPlayerState ps;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&!memcmp(monsters,&ms,sizeof ms));
    assert(EspNativeGameplayMonsterDrop_snapshot(&ds)&&!memcmp(drops,&ds,sizeof ds));
    assert(EspNativeGameplayPlayerState_snapshot(&ps)&&!memcmp(player,&ps,sizeof ps));
    assert(!memcmp(rng,EspNativeProcessRng_live(),sizeof *rng));
    assert(!memcmp(owner,&combatOwner,sizeof *owner));
}

void hostDeathInterleaveRun(DoomRPG_t* runtime,const char* map) {
    const EspNativeGameplayMonsterView* view=EspNativeGameplayMonsterState_view();
    uint16_t pair[2]={MONSTER_NO_SPRITE,MONSTER_NO_SPRITE};
    unsigned found=0;
    for(unsigned i=0;i<view->count&&found<2U;++i){
        const EspNativeGameplayMonsterRecord* m=&view->records[i];
        uint8_t type,sub;
        uint16_t link,order;
        if(m->alive!=1U||specialDeath(m->subtype))continue;
        assert(EspMapSpriteTopology_getEntityBase(m->spriteIndex,&type,&sub,&link,&order));
        if(type==MONSTER_TYPE_ENEMY&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))
            pair[found++]=m->spriteIndex;
    }
    if(found!=2U){
        printf("[SUBTYPE10-P3B-B4F-B5E-INTERLEAVE] NO_PAIR map=%s eligible=%u provider=INVALID\n",map,found);
        return;
    }
    hostDeathClock(12345U);
    assert(syncOwner());
    MonsterCombatOwner originalOwner=combatOwner;
    EspNativeGameplayMonsterStateSnapshot originalMonsters,seededMonsters;
    EspNativeGameplayMonsterDropSnapshot originalDrops,committedDrops;
    EspNativeGameplayPlayerState originalPlayer,seededPlayer,expectedPlayer;
    Random_t originalRng=*EspNativeProcessRng_live(),seededRng={0},expectedRng;
    assert(EspNativeGameplayMonsterState_snapshot(&originalMonsters));
    assert(EspNativeGameplayMonsterDrop_snapshot(&originalDrops));
    assert(EspNativeGameplayPlayerState_snapshot(&originalPlayer));
    const EspNativeGameplayMonsterRecord second=*EspNativeGameplayMonsterState_find(pair[1]);
    const uint32_t xp=EspNativeGameplayCombatMath_monsterExp(&second);
    int32_t parm;
    assert(EspEntityDefTypeCatalog_getParm(second.defTile,&parm));
    for(unsigned gib=0;gib<2U;++gib){
        for(unsigned variant=0;variant<2U;++variant){
            hostDeathClock(12345U);
            hostDeathAudio(1U);
            seededPlayer=originalPlayer;
            seededPlayer.currentXP=0U;
            seededPlayer.nextLevelXP=1000000U;
            seededPlayer.xpGained=0U;
            assert(EspNativeGameplayPlayerState_restore(&seededPlayer));
            EspNativeGameplayMonsterRecord* first=EspNativeGameplayMonsterState_findMutable(pair[0]);
            assert(first&&first->alive==1U);
            applyPain(first,255,255,NULL,NULL);
            assert(p1Health(first->param1)==0U);
            first->alive=0U;
            recordDeathOrigin(first,gib?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL);
            setGibbed(pair[0],0);
            setCorpseReady(pair[0],0);
            combatOwner.deathSpriteIndex=pair[0];
            combatOwner.deathUntilMs=12345U+MONSTER_DEATH_MS;
            combatOwner.deathFinalGib=(uint8_t)gib;
            combatOwner.view.currentMonsterFNV1a=currentMonsterFNV();
            hostDeathClock(12346U);
            uint8_t visual;
            assert(EspMapSpriteTopology_getVisualState(pair[0],&visual)&&(visual&0x8fU)==4U);
            MonsterCombatOwner seededOwner=combatOwner;
            assert(EspNativeGameplayMonsterState_snapshot(&seededMonsters));
            seededRng.randTable[0]=7U;
            seededRng.randTable[1]=variant?255U:0U;
            seededRng.randTable[2]=1U;
            *EspNativeProcessRng_live()=seededRng;
            expectedRng=seededRng;
            expectedRng.nextRand=5;
            EspNativeGameplaySplashHit hit={pair[1],255U,255U};
            assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,81U));
            assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,81U));
            assert(gibbed(pair[0])==(int)gib&&corpseReady(pair[0])==!gib);
            assert(EspNativeGameplayMonsterCombat_deathOrigin(pair[0])==
                   (gib?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL));
            assert(combatOwner.deathSpriteIndex==pair[1]&&!combatOwner.deathFinalGib);
            assert(!hostDeathCues());
            assert(!EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,81U));
            interleaveExact(&seededMonsters,&originalDrops,&seededPlayer,&seededRng,&seededOwner);
            assert(!EspNativeGameplayMonsterCombat_splashSequenceArmed(81U)&&!hostDeathCues());
            assert(EspMapSpriteTopology_getVisualState(pair[0],&visual)&&(visual&0x8fU)==4U);

            assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,82U));
            assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,82U));
            assert(EspNativeGameplayMonsterCombat_commitSplashSequence(82U));
            assert(EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(82U));
            assert(!EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(82U)&&hostDeathCues()==1U);
            assert(!memcmp(EspNativeProcessRng_live(),&expectedRng,sizeof expectedRng));
            expectedPlayer=seededPlayer;
            expectedPlayer.currentXP+=xp;expectedPlayer.xpGained+=xp;
            assert(!memcmp(EspNativeGameplayPlayerState_view(),&expectedPlayer,sizeof expectedPlayer));
            assert(EspNativeGameplayMonsterState_find(pair[1])->alive==0U);
            assert(EspNativeGameplayMonsterCombat_deathOrigin(pair[1])==ESP_SUBTYPE10_DEATH_NORMAL);
            assert(EspNativeGameplayMonsterDrop_snapshot(&committedDrops));
            int type,sub;
            unsigned expectedDrop=(unsigned)hostOriginalDrop(variant?0x1ffU:0x100U,second.subtype,parm,&type,&sub);
            assert(committedDrops.spawnSerial==originalDrops.spawnSerial+expectedDrop);
            if(expectedDrop){
                const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(pair[1]);
                const EspNativeGameplayMonsterDropRecord* item=&committedDrops.records[originalDrops.nextSlot];
                assert(pos&&item->active&&!item->taken&&item->tileIndex==pos->tileIndex);
                assert(item->worldX==pos->worldX&&item->worldY==pos->worldY);
                assert(item->type==type&&item->subtype==sub);
            }
            assert(EspMapSpriteTopology_getVisualState(pair[0],&visual));
            assert(gib?(visual&0x80U)!=0U:(visual&0x8fU)==2U);
            hostDeathClock(12595U);
            assert(EspMapSpriteTopology_getVisualState(pair[1],&visual)&&(visual&0x8fU)==4U);
            hostDeathClock(12596U);
            assert(EspMapSpriteTopology_getVisualState(pair[1],&visual)&&(visual&0x8fU)==2U);
            assert(gibbed(pair[0])==(int)gib&&corpseReady(pair[0])==!gib);
            assert(combatOwner.deathSpriteIndex==MONSTER_NO_SPRITE);
            /* Explicit fixture teardown; not a production raise or LOAD. */
            assert(EspNativeGameplayMonsterState_restoreInPlace(&originalMonsters));
            assert(EspNativeGameplayMonsterDrop_restore(&originalDrops));
            assert(EspNativeGameplayPlayerState_restore(&originalPlayer));
            *EspNativeProcessRng_live()=originalRng;
            combatOwner=originalOwner;
            interleaveExact(&originalMonsters,&originalDrops,&originalPlayer,&originalRng,&originalOwner);
        }
    }
    hostDeathClock(12345U);
    hostDeathAudio(0U);
    printf("[SUBTYPE10-P3B-B4F-B5E-INTERLEAVE] PASS map=%s first=%u second=%u cases=4 gib=2 normal=2 rollback=4 previousLease=controlled provider=INVALID\n",
           map,(unsigned)pair[0],(unsigned)pair[1]);
}
