#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "cyd_test_crate_rng.h"
#include "esp_audio_entrance_music.h"
#include "esp_map_level_exit_stats.h"
#include "esp_map_script_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

namespace {
struct Context {
    CydTestLive live;
    EspMapLevelExitStats initial;
    uint32_t heapBefore,seq,script,started;
    uint16_t tile,sprite,origin;
    uint8_t phase,shots,ammo,hp,angle;
    int soundBefore;
    bool unsafe,soundOwned,rngOwned;
};
Context context{};
bool seen=false;

bool collect(Context& c, EspMapLevelExitStats& s, unsigned dead) {
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* topology=EspMapSpriteTopology_view();
    if(!monsters||!topology||monsters->count!=30U||topology->enemyCount!=30U||
       monsters->sourceArenaFNV1a!=0xc3882516U||
       EspMapLevelExitStats_collect(1U,1U,&s)!=ESP_MAP_LEVEL_EXIT_STATS_OK||
       s.monstersTotal!=30U||s.monstersDead!=dead||s.markAllMonsters||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return false;
    unsigned logicalDead=0;
    for(unsigned i=0;i<monsters->count;++i) {
        const auto& m=monsters->records[i];
        if(!m.alive){if(m.param1&255U)return false;++logicalDead;}
    }
    return logicalDead==dead;
}
bool shoot(Context& c) {
    uint32_t seq=0;
    if(!CydTestLive_queueWorldTap(&c.live,80,59,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,&seq)||
       (c.seq&&seq!=c.seq+1U))return false;
    c.seq=seq;++c.shots;c.started=millis();return true;
}
CydTestResult setup(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_beginMonsterPair(&c.live,millis(),&c.tile,&c.sprite)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(EspNativeResidentGameplay_turnLampBusy()){
            const auto service=CydTestLive_service(&c.live);
            return service==CYD_TEST_FAIL?service:CYD_TEST_AGAIN;
        }
        const auto* v=EspPlayerView_view();
        const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
        const auto* player=EspNativeGameplayPlayerState_view();
        if(!v||v->targetMapId!=1U||!target||!target->alive||target->subtype>3U||
           !(target->param1&255U)||!player||player->weapon!=2U||player->ammo[1]!=8U||
           !EspMapScriptState_isReady()||!collect(c,c.initial,0U))return CYD_TEST_FAIL;
        c.origin=(uint16_t)((v->viewY>>6)*32+(v->viewX>>6));
        c.angle=(uint8_t)v->viewAngle;c.hp=(uint8_t)target->param1;c.ammo=player->ammo[1];
        c.script=EspMapScriptState_fingerprint();
        c.unsafe=true;c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        if(!CydTestCrateRng_begin())return CYD_TEST_FAIL;
        c.rngOwned=true;
        if(!shoot(c))return CYD_TEST_FAIL;
        c.phase=1;
        Serial.printf("[CYDTEST] MISSION-MONSTER-ARM PASS map=1 sprite=%u tile=%u seq=%lu hp=%u total=30 dead=0 ammo=8 source=bsp rng=fixture-no-refill\n",c.sprite,c.tile,(unsigned long)c.seq,c.hp);
        return CYD_TEST_AGAIN;
    }
    const auto status=CydTestLive_service(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* combat=EspNativeGameplayMonsterCombat_view();
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy()||
       (combat&&combat->pending))return CYD_TEST_AGAIN;
    const auto* v=EspPlayerView_view();
    const auto* target=EspNativeGameplayMonsterState_find(c.sprite);
    const auto* player=EspNativeGameplayPlayerState_view();
    if(!v||v->targetMapId!=1U||v->viewAngle!=c.angle||v->destAngle!=c.angle||
       v->viewX!=(int32_t)(c.origin%32U*64U+32U)||v->viewY!=(int32_t)(c.origin/32U*64U+32U)||
       !target||!player||!(player->param1&255U)||!combat||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeAudioIntent_isSoundEnabled()||
       EspMapScriptState_fingerprint()!=c.script||!CydTestCrateRng_exact(CydTestCrateRng_next()))return CYD_TEST_FAIL;
    const unsigned hp=target->param1&255U,dead=target->alive?0U:1U;
    EspMapLevelExitStats stats{};
    if(!collect(c,stats,dead)||stats.secretsFound!=c.initial.secretsFound||
       stats.secretsTotal!=c.initial.secretsTotal||combat->kills!=dead)return CYD_TEST_FAIL;
    if(c.phase==2U){
        if(!dead||hp||player->ammo[1]!=c.ammo-c.shots)return CYD_TEST_FAIL;
        Serial.printf("[CYDTEST] MISSION-MONSTER-FINAL PASS map=1 sprite=%u shots=%u total=30 dead=1 repeat=exact immutable=1 script=exact queue=empty\n",c.sprite,c.shots);
        c.phase=3;c.unsafe=false;return CYD_TEST_PASS;
    }
    if(player->ammo[1]!=c.ammo-c.shots){
        return (uint32_t)(millis()-c.started)<5000U?CYD_TEST_AGAIN:CYD_TEST_FAIL;
    }
    if(hp>=c.hp||(dead!=(hp==0U)))return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] MISSION-MONSTER-HIT PASS map=1 sprite=%u seq=%lu shot=%u hpBefore=%u hpAfter=%u dead=%u total=30 ammo=%u rngBytes=%d immutable=1 script=exact\n",c.sprite,(unsigned long)c.seq,c.shots,c.hp,hp,dead,player->ammo[1],CydTestCrateRng_next());
    c.hp=(uint8_t)hp;
    if(dead){c.phase=2;return CYD_TEST_AGAIN;}
    if(c.shots>=4U||!shoot(c))return CYD_TEST_FAIL;
    return CYD_TEST_AGAIN;
}
int teardown(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.live);
    bool rngRestored=true,soundRestored=true;
    if(c.rngOwned){rngRestored=CydTestCrateRng_restore()!=0;c.rngOwned=false;}
    if(c.soundOwned){soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;c.soundOwned=false;}
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=released&&!c.unsafe&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);
    if(ok&&c.phase==3U)seen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=1 idle=%u root=retained soundRestored=%u rngRestored=%u\n",(unsigned)ok,(unsigned)soundRestored,(unsigned)rngRestored);
    return ok;
}
}
extern const CydTestSuite cydTestMissionMonsterSuite={
    "mission_monster",1U,60000U,setup,step,teardown,
    "MISSION MONSTER",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
