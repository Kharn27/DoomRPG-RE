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
#include "esp_native_gameplay_session.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h"

extern "C" int EspNativeGameplaySave_cydTestMissionStorage(int* clean);
extern "C" int EspNativeGameplaySave_cydTestMissionReload(EspNativeGameplayPlayerState*,EspNativeGameplayMonsterDropSnapshot*,int*,uint8_t);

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
Context storageContext{};
uint32_t storageBefore=0U;
bool storageSeen=false,storagePassed=false;
CydTestResult storageSetup(void* p,uint8_t id){
    storageBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    storagePassed=false;
    return setup(p,id);
}
CydTestResult storageStep(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U)return CYD_TEST_FAIL;
    const auto status=CydTestLive_poll(&c.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    EspNativeGameplayPlayerState before{},after{};
    EspNativeGameplayMonsterDropSnapshot dropsBefore{},dropsAfter{};
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending||!EspNativeGameplayPlayerState_snapshot(&before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsBefore))return CYD_TEST_FAIL;
    const auto x=v->viewX,y=v->viewY;
    c.unsafe=true;
    int clean=0;
    const int ok=EspNativeGameplaySave_cydTestMissionStorage(&clean);
    v=EspPlayerView_view();
    if(!clean||!v||v->viewX!=x||v->viewY!=y||v->viewAngle!=64U||v->destAngle!=64U||
       EspNativeGameplayInput_peek()->pending||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&before,&after,sizeof before)||
       !EspNativeGameplayMonsterDrop_snapshot(&dropsAfter)||memcmp(&dropsBefore,&dropsAfter,sizeof dropsBefore)||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return CYD_TEST_FAIL;
    c.unsafe=false;
    if(!ok)return CYD_TEST_FAIL;
    Serial.println("[CYDTEST] MISSION-STORAGE PASS map=9 slot=10 namespace=CYDTEST player=exact drops=exact immutable=1 queue=empty removed=1 userIO=0 load=section-only");
    storagePassed=true;
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t){
    auto& c=*static_cast<Context*>(p);
    const int released=CydTestLive_release(&c.live);
    const int ok=released&&!c.unsafe;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
int storageTeardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    const int released=CydTestLive_release(&c.live);
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    // Cold first execution still uses the shared 512/1024-byte guards.
    // Once exercised, any repeated retained byte fails closed.
    const bool plateau=!storageSeen||after==storageBefore;
    Serial.printf("[MISSION-HEAP] stage=world-release pass=%u before=%lu after=%lu repeat=%u exact=%u\n",
                  (unsigned)storagePassed,(unsigned long)storageBefore,(unsigned long)after,
                  (unsigned)storageSeen,(unsigned)(after==storageBefore));
    const int ok=released&&!c.unsafe&&plateau;
    if(ok&&storagePassed)storageSeen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained\n",(unsigned)ok);
    return ok;
}
struct ReloadContext {
    Context base;
    EspNativeGameplayPlayerState player;
    EspNativeGameplayMonsterDropSnapshot drops;
    int32_t x,y;
    uint32_t heapBefore;
    uint8_t phase;
    bool soundOwned;
    int soundBefore;
};
ReloadContext reloadContext{};
bool reloadSeen=false;
CydTestResult reloadSetup(void* p,uint8_t id){
    auto& c=*static_cast<ReloadContext*>(p);
    if(c.base.live.owns||id<1U||id>2U)return CYD_TEST_FAIL;
    c=ReloadContext{};
    c.heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    return setup(&c.base,1U);
}
CydTestResult reloadStep(void* p,uint8_t id){
    auto& c=*static_cast<ReloadContext*>(p);
    if(id<1U||id>2U)return CYD_TEST_FAIL;
    const uint8_t version=id==1U?12U:11U;
    const auto status=c.phase==0U?CydTestLive_poll(&c.base.live):CydTestLive_pollResume(&c.base.live);
    if(status!=CYD_TEST_PASS)return status;
    const auto* v=EspPlayerView_view();
    if(!v||v->targetMapId!=9U||v->viewAngle!=64U||v->destAngle!=64U||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending)return CYD_TEST_FAIL;
    if(c.phase==0U){
        c.x=v->viewX;c.y=v->viewY;
        c.base.unsafe=true;
        // Match other gameplay diagnostics: no actual audio consumer.
        // Scope the real SOUND gate to the lease; no production bypass.
        c.soundBefore=EspNativeAudioIntent_isSoundEnabled();
        c.soundOwned=true;
        if(!EspNativeAudioIntent_setSoundEnabled(0))return CYD_TEST_FAIL;
        EspEntranceMusic_stopBeforeLoading();
        int clean=0;
        if(!EspNativeGameplaySave_cydTestMissionReload(&c.player,&c.drops,&clean,version)||!clean)
            return CYD_TEST_FAIL;
        // The same diagnostic lease owns the replacement session. Poll
        // must service the real resumed coordinator, not reuse active=1.
        c.base.live.active=0U;
        c.phase=1U;
        return CYD_TEST_AGAIN;
    }
    EspNativeGameplayPlayerState player{};
    EspNativeGameplayMonsterDropSnapshot drops{};
    uint32_t count=0U,bsp=0U;
    if(v->viewX!=c.x||v->viewY!=c.y||
       !EspNativeGameplaySession_isActive()||
       EspNativeTransitionPresentation_isLoadingActive()||
       EspNativeAudioIntent_isSoundEnabled()||
       !EspNativeGameplayPlayerState_snapshot(&player)||memcmp(&player,&c.player,sizeof player)||
       !EspNativeGameplayMonsterDrop_snapshot(&drops)||memcmp(&drops,&c.drops,sizeof drops)||
       (EspNativeGameplayMonsterDrop_pickupCount(c.drops.sourceArenaFNV1a,&count)!=0)!=(version==12U)||count!=(version==12U?1U:0U)||
       !EspNativeGameplayPlayerResources_pickupCount(9U,&bsp)||bsp!=0U||
       !CydTestFixture_matchesResidentRuntime(&c.base.live.source))return CYD_TEST_FAIL;
    c.base.unsafe=false;
    c.phase=2U;
    Serial.printf("[CYDTEST] MISSION-RELOAD-ACTIVE PASS map=9 session=1 loading=0 picked=%s bsp=0 player=exact drops=exact pose=exact immutable=1 queue=empty freshFrame=skipped sound=off\n",version==12U?"1":"unknown");
    return CYD_TEST_PASS;
}
int reloadTeardown(void* p,uint8_t){
    auto& c=*static_cast<ReloadContext*>(p);
    // Close audio before map/PAK release even on failure. Restore runtime
    // SOUND setting exactly, without any config write.
    if(c.soundOwned)EspEntranceMusic_stopBeforeLoading();
    const int released=CydTestLive_release(&c.base.live);
    bool soundRestored=true;
    if(c.soundOwned){
        soundRestored=EspNativeAudioIntent_setSoundEnabled(c.soundBefore)&&
            EspNativeAudioIntent_isSoundEnabled()==c.soundBefore;
        c.soundOwned=false;
    }
    const uint32_t after=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const bool plateau=!reloadSeen||after==c.heapBefore;
    Serial.printf("[MISSION-HEAP] stage=reload-release before=%lu after=%lu repeat=%u exact=%u\n",
                  (unsigned long)c.heapBefore,(unsigned long)after,(unsigned)reloadSeen,(unsigned)(after==c.heapBefore));
    const int ok=released&&!c.base.unsafe&&plateau&&soundRestored;
    if(ok&&c.phase==2U)reloadSeen=true;
    Serial.printf("[CYDTEST] LIVE-OWNER map=9 idle=%u root=retained soundRestored=%u\n",(unsigned)ok,(unsigned)soundRestored);
    return ok;
}
}
extern const CydTestSuite cydTestMissionStatsSuite={
    "mission_stats",1U,60000U,setup,step,teardown,
    "MISSION STATS",CYD_TEST_LIVE_GAMEPLAY,&context
};
extern const CydTestSuite cydTestMissionStorageSuite={
    "mission_storage",1U,60000U,storageSetup,storageStep,storageTeardown,
    "MISSION STORAGE",CYD_TEST_LIVE_GAMEPLAY,&storageContext
};
extern const CydTestSuite cydTestMissionReloadSuite={
    "mission_reload",2U,60000U,reloadSetup,reloadStep,reloadTeardown,
    "MISSION RELOAD",CYD_TEST_LIVE_GAMEPLAY,&reloadContext
};
#endif
