#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "DoomRPG.h"
#include "cyd_test_crate_rng.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_subtype10_death_origin.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_map_sprite_topology.h"
#include "esp_player_view_state.h"
#include <stdio.h>
#include <string.h>

extern DoomRPG_t* doomRpg;

typedef struct CorpseWitness_s {
    uint16_t link,order;
    uint8_t visual;
} CorpseWitness;

static int witness(uint16_t sprite, CorpseWitness* out) {
    uint8_t type=0,sub=0;
    memset(out,0,sizeof *out);
    return EspMapSpriteTopology_getEntity(sprite,&type,&sub,&out->link,&out->order)&&
        type==1U&&sub==1U&&EspMapSpriteTopology_getVisualState(sprite,&out->visual);
}

static int deadProjection(uint16_t sprite,const CorpseWitness* before,unsigned pose) {
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprite);
    CorpseWitness now;
    return m&&!m->alive&&!(m->param1&255U)&&witness(sprite,&now)&&
        now.link==(before->link&~(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))&&
        !now.order&&now.visual==((before->visual&0xf0U)|pose)&&
        !EspNativeGameplayMonsterActivation_isActive(sprite)&&
        !EspNativeGameplayMonsterMovementPublish_isProjected(sprite);
}

/* P3b-b1: exercise actual native combat death/visual projection within
 * its existing cancellable splash lease. No actual barrel, render, turn,
 * audio publication or corpse selection. All owner mutations rolled back
 * synchronously before returning to the existing world/RNG census. */
int CydTestSubtype10_probeDeathProjection(void) {
    const uint16_t sprites[2]={77U,109U},tiles[2]={931U,933U};
    const uint32_t seq=0x50334231U;
    const EspPlayerViewState* v=EspPlayerView_view();
    const EspNativeGameplayMonsterCombatView* cv=EspNativeGameplayMonsterCombat_view();
    EspNativeGameplayMonsterCombatView combatBefore;
    EspNativeGameplayMonsterRecord before[2];
    EspNativeGameplaySplashHit hits[2];
    CorpseWitness rows[2],after;
    uint32_t hiddenBefore[2],hiddenAfter[2];
    unsigned i;
    int ok=0,cursor=-1,restored=0;
    if(!doomRpg||!v||v->targetMapId!=3U||v->destX!=352||v->destY!=1632||
       v->destAngle!=0||!cv||cv->pending||cv->kills||
       EspNativeGameplayMonsterActivation_count()!=1U||
       !EspNativeGameplayMonsterActivation_isActive(129U)||!CydTestCrateRng_exact(0))return 0;
    combatBefore=*cv;
    const EspNativeGameplayMonsterView* roster=EspNativeGameplayMonsterState_view();
    if(!roster||!roster->records||roster->count!=47U||
       EspNativeGameplayMonsterCombat_deathOrigin(0xffffU)!=ESP_SUBTYPE10_DEATH_INVALID)return 0;
    for(i=0;i<roster->count;++i)
        if(EspNativeGameplayMonsterCombat_deathOrigin(roster->records[i].spriteIndex)!=ESP_SUBTYPE10_DEATH_ALIVE)return 0;
    for(i=0;i<2U;++i){
        const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprites[i]);
        const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(sprites[i]);
        if(!m||!m->alive||m->subtype!=1U||!(m->param1&255U)||!p||p->tileIndex!=tiles[i]||
           EspNativeGameplayMonsterActivation_isActive(sprites[i])||
           EspNativeGameplayMonsterMovementPublish_isProjected(sprites[i])||
           !witness(sprites[i],&rows[i])||!rows[i].order||(rows[i].visual&0x80U)||
           (rows[i].link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
              (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
           (rows[i].link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=tiles[i])return 0;
        before[i]=*m;
        hits[i].spriteIndex=sprites[i];
        hits[i].healthComponent=(uint8_t)(m->param1&255U);
        hits[i].armorComponent=hits[i].healthComponent;
    }
    EspNativeProcessRng_cydTestReadHidden(hiddenBefore);
    if(!EspNativeGameplayMonsterCombat_beginSplashSequence(doomRpg,seq))return 0;
    if(!EspNativeGameplayMonsterCombat_applySplash(doomRpg,&hits[0],1U,seq)||
       !deadProjection(sprites[0],&rows[0],4U)||
       EspNativeGameplayMonsterCombat_deathOrigin(sprites[0])!=ESP_SUBTYPE10_DEATH_NORMAL||
       EspNativeGameplayMonsterCombat_deathOrigin(sprites[1])!=ESP_SUBTYPE10_DEATH_ALIVE)goto cleanup;
    if(!EspNativeGameplayMonsterCombat_applySplash(doomRpg,&hits[1],1U,seq)||
       !deadProjection(sprites[0],&rows[0],2U)||
       !deadProjection(sprites[1],&rows[1],4U)||
       EspNativeGameplayMonsterCombat_deathOrigin(sprites[0])!=ESP_SUBTYPE10_DEATH_NORMAL||
       EspNativeGameplayMonsterCombat_deathOrigin(sprites[1])!=ESP_SUBTYPE10_DEATH_NORMAL)goto cleanup;
    for(i=0;i<roster->count;++i){
        const uint16_t id=roster->records[i].spriteIndex;
        const EspNativeSubtype10DeathOrigin expected=(id==sprites[0]||id==sprites[1])?
            ESP_SUBTYPE10_DEATH_NORMAL:ESP_SUBTYPE10_DEATH_ALIVE;
        if(EspNativeGameplayMonsterCombat_deathOrigin(id)!=expected)goto cleanup;
    }
    cursor=CydTestCrateRng_next();
    cv=EspNativeGameplayMonsterCombat_view();
    if(!cv||cv->kills!=combatBefore.kills+2U||cursor<=0||cursor>=64||
       !CydTestCrateRng_exact(cursor)||
       !EspNativeGameplayMonsterCombat_splashSequenceArmed(seq))goto cleanup;
    ok=1;
cleanup:
    restored=EspNativeGameplayMonsterCombat_cancelSplashSequence(doomRpg);
    EspNativeProcessRng_cydTestReadHidden(hiddenAfter);
    if(memcmp(hiddenBefore,hiddenAfter,sizeof hiddenBefore)){
        EspNativeProcessRng_cydTestWriteHidden(hiddenBefore);
        ok=0;
    }
    cv=EspNativeGameplayMonsterCombat_view();
    if(!restored||!cv||memcmp(cv,&combatBefore,sizeof combatBefore)||
       !CydTestCrateRng_exact(0)||EspNativeGameplayMonsterCombat_splashSequenceArmed(seq))ok=0;
    for(i=0;i<2U;++i){
        const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprites[i]);
        if(!m||memcmp(m,&before[i],sizeof before[i])||
           !witness(sprites[i],&after)||memcmp(&after,&rows[i],sizeof after))ok=0;
    }
    for(i=0;i<roster->count;++i)
        if(EspNativeGameplayMonsterCombat_deathOrigin(roster->records[i].spriteIndex)!=ESP_SUBTYPE10_DEATH_ALIVE)ok=0;
    printf("[CYDTEST] SUBTYPE10-P3B-DEATH %s map=3 first=77 second=109 deaths=2 pending=4 settled=2 linked=masked cursor=%d rollback=%d rng=exact scope=splash-probe publication=no origin=normal4-normal2-normal4 roster=47 rollbackOrigin=alive47 eligibility=unqualified\n",
           ok?"PASS":"FAIL",cursor,restored);
    return ok;
}
#endif
