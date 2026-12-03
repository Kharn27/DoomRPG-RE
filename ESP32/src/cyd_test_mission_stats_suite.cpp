#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include <string.h>
#include "cyd_test_live.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

namespace {
struct Context { CydTestLive live; bool unsafe; };
Context context{};
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    return CydTestLive_begin(&c.live,9U,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    const auto status=CydTestLive_poll(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    EspNativeGameplayPlayerState before{},after{};
    EspNativeGameplayMonsterDropSnapshot dropsBefore{},dropsAfter{};
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsBefore))return CYD_TEST_FAIL;
    const auto x=v->viewX,y=v->viewY;
    // Existing fixture assertions remain authoritative. Park after cleanup
    // if exact restoration cannot be proven.
    c.unsafe=true;
    if(!EspNativeGameplayPlayerResources_probeMissionStats())return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-RESOURCE PASS accepted=8 refused=4 rollbackCount=6 restored=1");
    if(!EspNativeGameplayMonsterDrop_probeMissionStats())return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-DYNAMIC PASS spawned=12 picked=11 slots=8 legacyUnknown=1 restored=1");
    v=EspPlayerView_view();
    if(!v||v->viewX!=x||v->viewY!=y||v->viewAngle!=64U||v->destAngle!=64U||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&before,&after,sizeof before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsAfter)||memcmp(&dropsBefore,&dropsAfter,sizeof dropsBefore)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return CYD_TEST_FAIL;
    c.unsafe=false;
    Serial.println("[CYDTEST] MISSION-FINAL PASS map=9 player=exact drops=exact immutable=1 queue=empty checkpoint=none");
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    const int released=CydTestLive_release(&c.live);
    const int ok=released&&!c.unsafe;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
}
extern const CydTestSuite cydTestMissionStatsSuite={
    "mission_stats",1U,60000U,setup,step,teardown,
    "MISSION STATS",CYD_TEST_LIVE_GAMEPLAY,&context
};
#endif
