/* Actual splash transaction, MonsterState, PlayerState, projection and drop
 * translation units; only source lease, ActionEngine/attack visual leaves,
 * player view, clock and physical output are controlled in this host seam. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "DoomRPG.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_rng_replay_guard.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_combat_math.h"
#include "esp_native_subtype10_death_origin.h"

static DoomRPG_t root;
void hostDeathClock(unsigned now);
void hostDeathAudio(unsigned mode);
unsigned hostDeathCues(void);
int hostOriginalDrop(uint32_t roll,uint8_t sub,int32_t parm,int* type,int* subtype);

void hostDeathInit(void){
    Random_t* live=EspNativeProcessRng_live();
    memset(live,0,sizeof *live);
    for(unsigned i=0;i<RANDTABLESIZE;++i)live->randTable[i]=(uint8_t)(i*13U+7U);
    EspNativeRngReplayGuard_reset();
    EspNativeGameplayMonsterCombat_reset();
    assert(EspNativeGameplayMonsterState_ensure(&root));
    const EspNativeGameplayMonsterView* v=EspNativeGameplayMonsterState_view();
    assert(v&&v->count==EspMapSpriteTopology_view()->enemyCount&&v->rngCalls==v->count*6U);
    EspNativeRngReplayGuard_reset();
}
void hostDeathInterleaveRun(DoomRPG_t* runtime,const char* map);
void hostDirectExercise(DoomRPG_t* runtime,uint16_t sprite,const char* map,unsigned moved);
void hostLifecycleTransaction(DoomRPG_t* runtime,uint16_t sprite,const char* map,unsigned moved);
void hostLifecyclePile(DoomRPG_t* runtime,const char* map);
void hostDeathInterleave(const char* map){hostDeathInterleaveRun(&root,map);hostLifecyclePile(&root,map);}
void hostDeathFinish(void){
    EspNativeGameplayMonsterCombat_reset();
    EspNativeGameplayMonsterState_reset();
    EspNativeRngReplayGuard_reset();
}
static void checkView(uint16_t sprite,uint16_t tile,uint8_t expected,unsigned dead,unsigned moved){
    uint8_t type,sub,visual;uint16_t link,order;
    assert(EspMapSpriteTopology_getEntity(sprite,&type,&sub,&link,&order)&&type==1U);
    assert((link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile);
    assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)==!dead);
    assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_ALIVE)==!dead);
    assert(!!order==!dead);
    assert(EspMapSpriteTopology_getVisualState(sprite,&visual));
    if(dead)assert((visual&0x8fU)==expected);
    if(moved){
        EspMapSprite projected;
        assert(EspMapRuntime_getMapSprite(sprite,&projected));
        assert(projected.x==(tile%32U)*64U+32U&&projected.y==(tile/32U)*64U+32U);
        if(dead)assert((projected.info&0x81000000UL)==0x81000000UL);
    }
}
static void exact(const EspNativeGameplayMonsterStateSnapshot* monsters,
                  const EspNativeGameplayMonsterDropSnapshot* drops,
                  const EspNativeGameplayPlayerState* player,const Random_t* random){
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds;
    EspNativeGameplayPlayerState ps;
    assert(EspNativeGameplayMonsterState_snapshot(&ms)&&!memcmp(monsters,&ms,sizeof ms));
    assert(EspNativeGameplayMonsterDrop_snapshot(&ds)&&!memcmp(drops,&ds,sizeof ds));
    assert(EspNativeGameplayPlayerState_snapshot(&ps)&&!memcmp(player,&ps,sizeof ps));
    assert(!memcmp(random,EspNativeProcessRng_live(),sizeof *random));
}
void hostDeathExercise(uint16_t sprite,const char* map,unsigned moved){
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds,after;
    EspNativeGameplayPlayerState saved,fixture,expectedPlayer;
    Random_t* live=EspNativeProcessRng_live();
    Random_t savedRng=*live,start={0},expected;
    EspNativeGameplayMonsterRecord original=*EspNativeGameplayMonsterState_find(sprite);
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(sprite);
    assert(pos&&original.alive==1U);
    uint16_t tile=pos->tileIndex;
    assert(EspNativeGameplayPlayerState_snapshot(&saved));
    fixture=saved;fixture.currentXP=0U;fixture.nextLevelXP=1000000U;fixture.xpGained=0U;
    assert(EspNativeGameplayPlayerState_restore(&fixture));
    EspNativeGameplayMonsterCombat_reset();
    hostDeathClock(12345U);
    assert(EspNativeGameplayMonsterCombat_isReady());
    assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_ALIVE);
    assert(EspNativeGameplayMonsterState_snapshot(&ms));
    assert(EspNativeGameplayMonsterDrop_snapshot(&ds)&&!ds.spawnSerial);
    EspNativeGameplaySplashHit hit={sprite,255U,255U};
    unsigned special=original.subtype==7U||original.subtype==8U||original.subtype==12U||original.subtype==13U;
    unsigned spawned=0U;
    hostDeathAudio(1U);
    for(unsigned variant=0;variant<(special?1U:2U);++variant){
        /* Exact ordinary death-sound byte followed by one little-endian word.
         * roll 0x1ff gives health drop, roll 0x100 fails the low-byte gate. */
        start.randTable[0]=7U;
        start.randTable[1]=variant?255U:0U;
        start.randTable[2]=1U;
        *live=start;expected=start;expected.nextRand=5;
        int32_t parm;int type,sub;
        assert(EspEntityDefTypeCatalog_getParm(original.defTile,&parm));
        int drop=hostOriginalDrop(variant?0x1ffU:0x100U,original.subtype,parm,&type,&sub);
        assert(EspNativeGameplayMonsterCombat_beginSplashSequence(&root,11U));
        int ok=EspNativeGameplayMonsterCombat_applySplash(&root,&hit,1U,11U);
        if(special){
            assert(!ok&&!EspNativeGameplayMonsterCombat_splashSequenceArmed(11U));
            exact(&ms,&ds,&fixture,&start);
            checkView(sprite,tile,0U,0U,moved);
            break;
        }
        assert(ok&&EspNativeGameplayMonsterCombat_splashSequenceArmed(11U));
        assert(!hostDeathCues()&&!EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(11U));
        assert(!memcmp(live,&expected,sizeof expected));
        assert(EspNativeGameplayMonsterState_find(sprite)->alive==0U);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_NORMAL);
        checkView(sprite,tile,4U,1U,moved);
        assert(EspNativeGameplayMonsterDrop_snapshot(&after));
        assert(after.spawnSerial==(unsigned)drop);
        if(drop){
            assert(after.records[0].active&&!after.records[0].taken&&after.records[0].tileIndex==tile);
            assert(after.records[0].worldX==pos->worldX&&after.records[0].worldY==pos->worldY);
            assert(after.records[0].type==type&&after.records[0].subtype==sub);
        }
        /* A second wave aimed at the now-dead record must reject and restore
         * the entire original snapshot, not merely the second wave. */
        assert(!EspNativeGameplayMonsterCombat_applySplash(&root,&hit,1U,11U));
        exact(&ms,&ds,&fixture,&start);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_ALIVE);
        checkView(sprite,tile,0U,0U,moved);
        assert(!EspNativeGameplayMonsterCombat_splashSequenceArmed(11U)&&!hostDeathCues());

        assert(EspNativeGameplayMonsterCombat_beginSplashSequence(&root,12U));
        assert(EspNativeGameplayMonsterCombat_applySplash(&root,&hit,1U,12U));
        assert(EspNativeGameplayMonsterCombat_commitSplashSequence(12U));
        assert(!EspNativeGameplayMonsterCombat_commitSplashSequence(12U));
        assert(EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(12U));
        assert(!EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(12U)&&hostDeathCues()==1U);
        assert(!memcmp(live,&expected,sizeof expected));
        expectedPlayer=fixture;
        uint32_t xp=EspNativeGameplayCombatMath_monsterExp(&original);
        expectedPlayer.currentXP+=xp;expectedPlayer.xpGained+=xp;
        assert(!memcmp(EspNativeGameplayPlayerState_view(),&expectedPlayer,sizeof expectedPlayer));
        hostDeathClock(12594U);checkView(sprite,tile,4U,1U,moved);
        hostDeathClock(12595U);checkView(sprite,tile,2U,1U,moved);
        assert(EspNativeGameplayMonsterCombat_deathOrigin(sprite)==ESP_SUBTYPE10_DEATH_NORMAL);
        assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&after.spawnSerial==(unsigned)drop);
        spawned+=(unsigned)drop;
        /* Host teardown, not a production resurrection or checkpoint LOAD. */
        assert(EspNativeGameplayMonsterState_restoreInPlace(&ms));
        assert(EspNativeGameplayPlayerState_restore(&fixture));
        EspNativeGameplayMonsterCombat_reset();
        assert(EspNativeGameplayMonsterDrop_restore(&ds));
        hostDeathClock(12345U);hostDeathAudio(1U);
        assert(EspNativeGameplayMonsterCombat_isReady());
        checkView(sprite,tile,0U,0U,moved);
    }
    assert(EspNativeGameplayMonsterState_restoreInPlace(&ms));
    assert(EspNativeGameplayPlayerState_restore(&saved));
    EspNativeGameplayMonsterCombat_reset();
    *live=savedRng;
    hostDeathAudio(0U);hostDeathClock(12345U);
    if(!special){
        hostDirectExercise(&root,sprite,map,moved);
        hostLifecycleTransaction(&root,sprite,map,moved);
    }
    printf("[SUBTYPE10-P3B-B4F-B5B-TX] PASS map=%s sprite=%u subtype=%u moved=%u specialRejected=%u normalCommits=%u waveRollback=%u dropSpawns=%u provider=INVALID\n",
           map,(unsigned)sprite,(unsigned)original.subtype,moved,special,special?0U:2U,special?0U:2U,spawned);
}

/* Scoped deterministic words; real native wrapper, no refill, no hidden
 * generator access, no actual death/raise claim. */
static Random_t dropOnceSaved,dropOnceStart;
static unsigned dropOnceDraws,dropOnceActive;
void hostDropOnceBegin(uint32_t first,uint32_t second,uint32_t third){
    assert(!dropOnceActive);
    dropOnceActive=1U;dropOnceDraws=0U;
    Random_t* live=EspNativeProcessRng_live();
    dropOnceSaved=*live;
    memset(&dropOnceStart,0,sizeof dropOnceStart);
    const uint32_t words[3]={first,second,third};
    for(unsigned i=0;i<3U;++i)for(unsigned j=0;j<4U;++j)
        dropOnceStart.randTable[i*4U+j]=(uint8_t)(words[i]>>(j*8U));
    *live=dropOnceStart;
}
uint32_t hostDropOnceDraw(void){
    assert(dropOnceActive&&dropOnceDraws<3U);
    ++dropOnceDraws;
    return (uint32_t)DoomRPG_randNextInt(EspNativeProcessRng_live());
}
void hostDropOnceEnd(void){
    Random_t expected=dropOnceStart;
    expected.nextRand=12;
    assert(dropOnceActive&&dropOnceDraws==3U&&
           !memcmp(EspNativeProcessRng_live(),&expected,sizeof expected));
    *EspNativeProcessRng_live()=dropOnceSaved;
    dropOnceActive=0U;
}

/* Exact production prospectiveGib and the original threshold gate extracted
 * from Combat_calcParticleIntensity, adapted only for packed stat reads. */
#include "gib_predicate.inc"
void hostGibAudit(const char* map){
    const EspNativeGameplayMonsterView* v=EspNativeGameplayMonsterState_view();
    assert(v&&v->records);
    unsigned cases=0,gibs=0;
    assert(!prospectiveGib(NULL,1,1,1U));
    for(unsigned i=0;i<v->count;++i){
        const EspNativeGameplayMonsterRecord* m=&v->records[i];
        uint32_t p=m->param1;
        int total=p1Health(p)+p1Armor(p);
        int threshold=((p1MaxHealth(p)<<16)/637)>>8;
        int hits[]={0,total-1,total,total+1,total+threshold-1,total+threshold,total+threshold+1,total+threshold+32};
        for(unsigned k=0;k<sizeof hits/sizeof hits[0];++k){
            int damage=hits[k];if(damage<0)continue;
            for(unsigned split=0;split<3U;++split){
                int armorDamage=split==0U?0:split==1U?damage/2:damage;
                for(uint8_t distance=0;distance<4U;++distance){
                    int expected=originalGib(p,m->subtype,damage-armorDamage,armorDamage,distance);
                    assert(prospectiveGib(m,damage-armorDamage,armorDamage,distance)==expected);
                    ++cases;gibs+=(unsigned)expected;
                }
            }
        }
    }
    printf("[SUBTYPE10-P3B-B4F-B5D-GIB] PASS map=%s roster=%u cases=%u gib=%u scope=threshold-predicate-only provider=INVALID\n",
        map,(unsigned)v->count,cases,gibs);
}
