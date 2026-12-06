#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <Arduino.h>
#include "cyd_test_lazy_case.h"
#include <esp_heap_caps.h>
#include <string.h>
#include "cyd_test_live.h"
#include "esp_audio_entrance_music.h"
#include "esp_map_script_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

extern "C" int EspNativeGameplaySave_cydTestGc380Roundtrip(
    const EspMapSpriteTopologyMonsterSnapshot*,uint32_t,uint8_t,int*);
namespace {
struct Context {
    CydTestLive live;
    EspMapSpriteTopologyMonsterSnapshot topology;
    uint32_t player,script,drops,heapBefore;
    int32_t x,y,angle;
    int soundBefore;
    uint8_t phase;
    bool soundOwned,unsafe;
};
static Context* contextOwner;
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.live.owns)return CYD_TEST_FAIL;
    c=Context{};
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return CydTestLive_begin(&c.live,6U,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    const auto status=c.phase==0U?CydTestLive_poll(&c.live):CydTestLive_pollResume(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    if(!v||v->targetMapId!=6U||!EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||EspNativeGameplayInput_peek()->pending)
        return CYD_TEST_FAIL;
    if(c.phase==0U){
        c.x=v->viewX;c.y=v->viewY;c.angle=v->viewAngle;
        c.player=EspNativeGameplayPlayerState_fingerprint();
        c.script=EspMapScriptState_fingerprint();
        c.drops=EspNativeGameplayMonsterDrop_fingerprint();
        if(!EspMapSpriteTopology_snapshotMonsters(&c.topology)||
           c.topology.count!=140U||c.topology.recordBytes!=5U)return CYD_TEST_FAIL;
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();
        c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        int clean=0;
        const int ok=EspNativeGameplaySave_cydTestGc380Roundtrip(&c.topology,c.player,1U,&clean);
        c.unsafe=!clean;
        if(!ok||!clean)return CYD_TEST_FAIL;
        c.live.active=0U;
        c.phase=1U;
        return CYD_TEST_AGAIN;
    }
    if(v->viewX!=c.x||v->viewY!=c.y||v->viewAngle!=c.angle||
       EspNativeGameplayPlayerState_fingerprint()!=c.player||
       EspMapScriptState_fingerprint()!=c.script||
       EspNativeGameplayMonsterDrop_fingerprint()!=c.drops||
       !EspNativeGameplaySession_isActive()||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return CYD_TEST_FAIL;
    int clean=0;
    const int ok=EspNativeGameplaySave_cydTestGc380Roundtrip(&c.topology,c.player,2U,&clean);
    c.unsafe=!clean;
    if(!ok||!clean)return CYD_TEST_FAIL;
    c.phase=2U;
    Serial.println("[CYDTEST] GC380-RELOAD PASS map=6 version=12 saveLoadSave=1 topologyBytes=816 exact=1 player=exact script=exact drops=exact pose=exact immutable=1 userIO=0");
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.live);
    bool soundRestored=true;
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&
            EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const bool exact=after==c.heapBefore;
    // Run after the existing storage and reload suites have separately paid
    // their documented cold costs (200 B and 444 B). Never widen global guards.
    const bool ok=released&&!c.unsafe&&soundRestored&&exact;
    Serial.printf("[CYDTEST] GC380-OWNER map=6 idle=%u soundRestored=%u heapBefore=%lu heapAfter=%lu exact=%u\n",
        (unsigned)ok,(unsigned)soundRestored,(unsigned long)c.heapBefore,
        (unsigned long)after,(unsigned)exact);
    return ok;
}
}
CYD_TEST_LAZY_CALLBACKS(gc380ReloadLazy, Context, contextOwner, setup, step, teardown)
extern const CydTestSuite cydTestGc380ReloadSuite={
    "save_topology_reload",1U,60000U,gc380ReloadLazy_setup,gc380ReloadLazy_step,gc380ReloadLazy_teardown,
    "SAVE TOPO RELOAD",CYD_TEST_LIVE_GAMEPLAY,NULL
};
#endif
