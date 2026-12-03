#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <string.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_script_state.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_process_rng_owner.h"

namespace {
/* The real combat consumes three fixture bytes; the actual process RNG
 * table is restored after map release. No refill/hidden generator mutation
 * is admitted. No crate or consumed-bit seed. */
struct CrateContext {
    CydTestLive live;
    Random_t rngBefore;
    EspNativeGameplayPlayerState expected;
    uint32_t heapBefore,seq,script,arena,started;
    uint16_t tile,sprite,origin,def;
    uint8_t angle,phase;
    int soundBefore;
    bool unsafe,soundOwned,rngOwned;
};
CrateContext context{};
bool seen=false;
bool rngExact(int next){
    const auto* rng=EspNativeProcessRng_live();
    if(!rng||rng->nextRand!=next)return false;
    for(unsigned i=0;i<RANDTABLESIZE;++i)if(rng->randTable[i]!=2U)return false;
    return true;
}
bool queue(CrateContext& c,uint8_t action,int y){
    uint32_t seq=0;
    if(!CydTestLive_queueWorldTap(&c.live,80,y,action,&seq)||
       (c.seq&&seq!=c.seq+1U))return false;
    c.seq=seq;return true;
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<CrateContext*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=CrateContext{};
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_beginCratePair(&c.live,millis(),&c.tile,&c.sprite)?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<CrateContext*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    if(!c.phase){
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        const auto* v=EspPlayerView_view();
        if(!EspNativeGameplayMonsterDrop_ensure())return CYD_TEST_FAIL;
        const auto* drops=EspNativeGameplayMonsterDrop_view();
        const auto* crates=EspNativeGameplayCrateState_view();
        uint32_t bsp=0,dynamic=0;int32_t parm=0;
        if(!v||v->targetMapId!=9U||!drops||drops->spawnSerial||!crates||crates->transformedCount||
           !EspNativeGameplayPlayerState_snapshot(&c.expected)||c.expected.weapon!=2U||
           !c.expected.ammo[1]||c.expected.credits>UINT32_MAX-5U||
           !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp||
           !EspNativeGameplayMonsterDrop_pickupCount(drops->sourceArenaFNV1a,&dynamic)||dynamic||
           EspNativeGameplayPlayerResources_isConsumed(c.sprite)||
           !EspEntityDefTypeCatalog_findTileIndex(3U,23U,&c.def)||
           !EspEntityDefTypeCatalog_getParm(c.def,&parm)||parm!=5)return CYD_TEST_FAIL;
        c.origin=(uint16_t)((v->viewY>>6)*32+(v->viewX>>6));
        c.angle=(uint8_t)v->viewAngle;c.arena=drops->sourceArenaFNV1a;
        c.script=EspMapScriptState_fingerprint();
        if(!EspMapScriptState_isReady())return CYD_TEST_FAIL;
        c.unsafe=true;
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        auto* rng=EspNativeProcessRng_live();
        if(!rng)return CYD_TEST_FAIL;
        c.rngBefore=*rng;c.rngOwned=true;
        memset(rng->randTable,2,sizeof rng->randTable);rng->nextRand=0;
        if(!queue(c,ESP_NATIVE_GAMEPLAY_ACTION_SELECT,59))return CYD_TEST_FAIL;
        --c.expected.ammo[1];
        c.started=millis();c.phase=1;
        Serial.printf("[CYDTEST] MISSION-CRATE-ARM PASS map=9 sprite=%u tile=%u seq=%lu source=bsp rng=fixture-no-refill weapon=2 bsp=0 dynamic=0\n",c.sprite,c.tile,(unsigned long)c.seq);
        return CYD_TEST_AGAIN;
    }
    const auto status=CydTestLive_service(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    if(EspNativeGameplayInput_peek()->pending||EspNativeResidentGameplay_turnLampBusy())return CYD_TEST_AGAIN;
    if(c.phase==1U&&!EspNativeGameplayCrateState_isTransformed(c.sprite)){
        if((uint32_t)(millis()-c.started)<5000U)return CYD_TEST_AGAIN;
        Serial.println("[CYDTEST] ASSERT FAIL check=crate_transform timeout=1");
        return CYD_TEST_FAIL;
    }
    const auto* v=EspPlayerView_view();
    const auto* drops=EspNativeGameplayMonsterDrop_view();
    const auto* crates=EspNativeGameplayCrateState_view();
    const auto* player=EspNativeGameplayPlayerState_view();
    const uint16_t tile=c.phase==1U||c.phase==3U?c.origin:c.tile;
    uint32_t bsp=0,dynamic=0;uint16_t def=0;
    if(!v||v->targetMapId!=9U||v->viewAngle!=c.angle||v->destAngle!=c.angle||
       v->viewX!=(int32_t)(tile%32U*64U+32U)||v->viewY!=(int32_t)(tile/32U*64U+32U)||
       v->viewX!=v->destX||v->viewY!=v->destY||
       !EspNativeResidentGameplay_turnLampWorld()||!drops||drops->spawnSerial||
       !crates||crates->transformedCount!=1U||
       !EspNativeGameplayCrateState_effectiveDefTile(c.sprite,&def)||def!=c.def||
       !player||memcmp(player,&c.expected,sizeof c.expected)||
       !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp!=(c.phase==1U?0U:1U)||
       (EspNativeGameplayPlayerResources_isConsumed(c.sprite)!=0)!=(c.phase!=1U)||
       !EspNativeGameplayMonsterDrop_pickupCount(c.arena,&dynamic)||dynamic||
       !rngExact(3)||EspNativeAudioIntent_isSoundEnabled()||
       EspMapScriptState_fingerprint()!=c.script||!CydTestFixture_matchesResidentRuntime(&c.live.source)){
        Serial.printf("[CYDTEST] ASSERT FAIL check=crate_phase phase=%u bsp=%lu dynamic=%lu rngNext=%d\n",c.phase,(unsigned long)bsp,(unsigned long)dynamic,EspNativeProcessRng_live()->nextRand);
        return CYD_TEST_FAIL;
    }
    if(c.phase==1U){
        Serial.printf("[CYDTEST] MISSION-CRATE-HIT PASS map=9 sprite=%u seq=%lu tile=%u def=%u transformed=1 bsp=0 dynamic=0 ammoDelta=1 creditDelta=0 rngBytes=3 immutable=1 script=exact\n",c.sprite,(unsigned long)c.seq,c.origin,def);
        c.expected.credits+=5U;
    }else{
        Serial.printf("[CYDTEST] MISSION-CRATE-MOVE PASS map=9 sprite=%u step=%u seq=%lu tile=%u bsp=1 dynamic=0 creditDelta=5 ammoDelta=1 consumed=1 rngBytes=3 immutable=1 script=exact queue=empty\n",c.sprite,c.phase-1U,(unsigned long)c.seq,tile);
    }
    if(c.phase==4U){c.phase=5;c.unsafe=false;return CYD_TEST_PASS;}
    if(!queue(c,c.phase==2U?ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,c.phase==2U?86:32))return CYD_TEST_FAIL;
    ++c.phase;return CYD_TEST_AGAIN;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<CrateContext*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.live);
    bool rngRestored=true,soundRestored=true;
    if(c.rngOwned){
        auto* rng=EspNativeProcessRng_live();
        rngRestored=rng&&rng->nextRand>=0&&rng->nextRand<127&&rngExact(rng->nextRand);
        if(rngRestored){*rng=c.rngBefore;rngRestored=memcmp(rng,&c.rngBefore,sizeof *rng)==0;}
        c.rngOwned=false;
    }
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const int ok=released&&!c.unsafe&&rngRestored&&soundRestored&&(!seen||after==c.heapBefore);
    if(ok&&c.phase==5U)seen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u rngRestored=%u\n",(unsigned)ok,(unsigned)soundRestored,(unsigned)rngRestored);
    return ok;
}
}
extern const CydTestSuite cydTestMissionCrateSuite={
    "mission_crate",1U,60000U,setup,step,teardown,
    "MISSION CRATE",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
