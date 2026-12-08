#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "esp_audio_entrance_music.h"
#include "esp_sd_audio_gate.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_player_state.h"
#include <cstring>

namespace {
// Independent SD manifest: exact original deployed PCM master frame counts.
// Test the actual production route, not a forced codec or alternate WAV.
struct Route {uint8_t map;const char* path;uint32_t frames;uint8_t volume;};
constexpr Route routes[]={
    {9U,"/doomrpg/music/pcm/M_DEAD.wav",5822598U,75U},
    {1U,"/doomrpg/music/pcm/M_STALKS.wav",6455296U,100U},
    {3U,"/doomrpg/music/pcm/M_E2M2.wav",3403776U,100U},
    {2U,"/doomrpg/music/pcm/M_E1M3.wav",6060288U,100U}
};
struct Context {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    uint32_t started,heapBefore,coldAfter,rootBefore,retained;
    uint8_t id;
    bool audioOwned,playing,sfxSent,coldDone,cleanupUnsafe,completed;
    bool modalTested,modalPaused;
    uint32_t modalAt;
    EspPdmModalWitness modalBefore;
};
static Context* ctxOwner;
static bool coldExamined=false;
constexpr uint32_t listenMs=20000U,cueMs=15000U,minFrames=420000U;
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
// Exact observed candidates only; never a range or a warm-case allowance.
constexpr bool coldRetention(uint32_t before,uint32_t after) {
    return after<before&&(before-after==28U||before-after==472U||
        before-after==476U||before-after==480U);
}
CydTestResult fail(const char* reason,const Context& c) {
    Serial.printf("[CYDTEST] PDM-ROUTE FAIL case=%u reason=%s\n",(unsigned)c.id,reason);
    return CYD_TEST_FAIL;
}
CydTestResult setup(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id<1U||id>4U||!EspEntranceMusic_cydNativeIdle())return CYD_TEST_FAIL;
    c=Context{};c.id=id;c.rootBefore=heap8();
    return CydTestLive_begin(&c.live,routes[id-1U].map,millis())?CYD_TEST_PASS:fail("session_begin",c);
}
CydTestResult step(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    const auto& route=routes[c.id-1U];
    if(!c.playing) {
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(!EspNativeAudioIntent_isSoundEnabled()||EspNativeAudioIntent_musicVolumePercent()!=100U||
           !EspNativeGameplayPlayerState_snapshot(&c.player))return fail("settings_or_player",c);
        c.heapBefore=heap8();
        if(c.coldDone&&c.heapBefore!=c.coldAfter){c.cleanupUnsafe=true;return fail("cold_baseline_drift",c);}
        // No WAV yet: the same logical owner must be idempotent and must
        // not leave a pause attached to the worker which starts next.
        if(!EspNativeAudioIntent_setSoundEnabled(0))return fail("modal_mute",c);
        const bool muteModal=EspEntranceMusic_modalPause()&&EspEntranceMusic_modalPause()&&
           EspEntranceMusic_modalSdReady()&&EspEntranceMusic_modalResume()&&
           EspEntranceMusic_modalResume()&&!EspEntranceMusic_modalSdReady();
        const bool soundRestored=EspNativeAudioIntent_setSoundEnabled(1)!=0;
        if(!muteModal||!soundRestored)return fail("modal_no_wav",c);
        Serial.println("[CYDTEST] PDM-MODAL SOUND-OFF PASS noWav=1 settingsRestored=1");
        if(!EspEntranceMusic_cydPdmRouteArm(route.map))return fail("arm",c);
        c.audioOwned=true;
        if(!EspEntranceMusic_prestartGameplayBeforeFirstFrame(route.map))return fail("admission",c);
        if(!EspEntranceMusic_cydPdmRoutePlaying(route.path,route.frames))return fail("source_or_worker",c);
        c.started=millis();c.playing=true;
        Serial.printf("[CYDTEST] PDM-ROUTE BEGIN PASS case=%u map=%u path=%s sourceFrames=%u heapBefore=%u heapPlay=%u\n",
            (unsigned)c.id,(unsigned)route.map,route.path,(unsigned)route.frames,(unsigned)c.heapBefore,(unsigned)heap8());
        return CYD_TEST_AGAIN;
    }
    if(!EspEntranceMusic_cydPdmRoutePoll()||!EspEntranceMusic_cydPdmRoutePlaying(route.path,route.frames))return fail("transport",c);
    const uint32_t elapsed=millis()-c.started;
    // Exercise both admitted reserve sizes and the zero-reserve direct path
    // inside the existing AUDIO NATIVE route cases. No new profile or save.
    if(!c.modalTested&&elapsed>=2000U){
        if(!c.modalPaused){
            {EspSdAudioGate::MainGuard guard;
             if(EspEntranceMusic_modalPause()||EspEntranceMusic_modalSdReady())return fail("modal_locked_admission",c);}
            if(!EspEntranceMusic_modalPause()||!EspEntranceMusic_modalPause()||
               !EspEntranceMusic_modalWitness(&c.modalBefore))return fail("modal_ack",c);
            c.modalAt=millis();c.modalPaused=true;
            return CYD_TEST_AGAIN;
        }
        if(millis()-c.modalAt<220U)return CYD_TEST_AGAIN;
        // Move the existing one-cue check into the frozen interval in case
        // 1. Other routes keep their historical mid-stream cue timing.
        if(c.id==1U&&!c.sfxSent){
            if(!EspNativeAudioIntent_publish(5063U,0U,0U))return fail("modal_sfx_publish",c);
            c.sfxSent=true;
            return CYD_TEST_AGAIN;
        }
        if(c.id==1U&&millis()-c.modalAt<900U)return CYD_TEST_AGAIN;
        EspPdmModalWitness after{};
        const auto& b=c.modalBefore;
        const bool same=EspEntranceMusic_modalWitness(&after)&&
            b.source==after.source&&b.play==after.play&&b.head==after.head&&
            b.queued==after.queued&&b.reads==after.reads&&b.loops==after.loops&&b.pcmFNV==after.pcmFNV&&
            after.silentBlocks>b.silentBlocks&&after.zeroBlocks>b.zeroBlocks&&
            (c.id!=1U||after.silentBlocks-b.silentBlocks>after.zeroBlocks-b.zeroBlocks);
        const bool resumed=EspEntranceMusic_modalResume()&&EspEntranceMusic_modalResume()&&
            !EspEntranceMusic_modalSdReady();
        Serial.printf("[CYDTEST] PDM-MODAL %s case=%u reads=%u->%u play=%u->%u queue=%u->%u silent=%u zero=%u\n",
            same&&resumed?"PASS":"FAIL",(unsigned)c.id,(unsigned)b.reads,(unsigned)after.reads,
            (unsigned)b.play,(unsigned)after.play,(unsigned)b.queued,(unsigned)after.queued,
            (unsigned)(after.silentBlocks-b.silentBlocks),(unsigned)(after.zeroBlocks-b.zeroBlocks));
        if(!same||!resumed)return fail("modal_witness",c);
        c.modalTested=true;c.modalPaused=false;
    }
    if(!c.sfxSent&&elapsed>=cueMs) {
        if(!EspNativeAudioIntent_publish(5063U,0U,0U))return fail("sfx_publish",c);
        c.sfxSent=true;
    }
    if(elapsed<listenMs)return CYD_TEST_AGAIN;
    EspNativeGameplayPlayerState after{};
    if(!c.sfxSent||!EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&c.player,sizeof(after))||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return fail("world_witness",c);
    EspPdmRouteCydResult v{};
    const bool stopped=EspEntranceMusic_cydPdmRouteFinish(&v)!=0;
    c.audioOwned=!EspEntranceMusic_cydNativeIdle();
    // A deleted task may be reclaimed by the idle task after the join.
    // Wait a bounded interval before classifying a cold retained allocation.
    const uint32_t settle=millis();
    while(heap8()<c.heapBefore&&millis()-settle<500U)vTaskDelay(1);
    const uint32_t afterHeap=heap8();
    const bool cold=c.id==1U&&!coldExamined&&!c.coldDone;
    // FULL97 already initialized SAVE and LOAD UI owners before this route.
    // 28 B is a new cold candidate, not a proven driver/RTOS allocation.
    // The same mandatory full replay must return exactly to the new baseline.
    const bool memory=afterHeap==c.heapBefore||(cold&&coldRetention(c.heapBefore,afterHeap));
    if(!memory)c.cleanupUnsafe=true;
    const bool stream=stopped&&!c.audioOwned&&v.submitted>=minFrames&&v.txEvents+4U>=v.submitted/480U&&
        !v.overflow&&!v.dmaErrors&&!v.shortWrites&&!v.sdWaitMiss&&v.maxGapUs<=65306U&&
        v.stackHwm>=1024U&&v.rawPeak&&v.musicPeak&&v.mixed==1U&&!v.rejected&&v.effectiveVolume==route.volume;
    Serial.printf("[CYDTEST] PDM-ROUTE STREAM %s case=%u map=%u frames=%u tx=%u overflow=%u dmaErrors=%u shortWrites=%u sdWaitMiss=%u maxGapUs=%u stackHwm=%u rawPeak=%u musicPeak=%u mixed=%u rejected=%u volume=%u heapBefore=%u heapAfter=%u immutable=1 player=exact listenMs=%u\n",
        stream&&memory?"PASS":"FAIL",(unsigned)c.id,(unsigned)route.map,(unsigned)v.submitted,(unsigned)v.txEvents,
        (unsigned)v.overflow,(unsigned)v.dmaErrors,(unsigned)v.shortWrites,(unsigned)v.sdWaitMiss,
        (unsigned)v.maxGapUs,(unsigned)v.stackHwm,(unsigned)v.rawPeak,(unsigned)v.musicPeak,
        (unsigned)v.mixed,(unsigned)v.rejected,(unsigned)v.effectiveVolume,(unsigned)c.heapBefore,(unsigned)afterHeap,(unsigned)elapsed);
    if(!stream||!memory)return fail(stream?"heap_witness":"stream_witness",c);
    if(cold&&afterHeap!=c.heapBefore) {
        c.coldDone=true;c.coldAfter=afterHeap;c.playing=false;c.sfxSent=false;c.modalTested=false;
        c.retained=c.heapBefore-afterHeap;
        Serial.printf("[CYDTEST] PDM-ROUTE COLD retained=%u recheck=required\n",(unsigned)(c.heapBefore-afterHeap));
        return CYD_TEST_AGAIN;
    }
    if(c.coldDone)Serial.printf("[CYDTEST] PDM-ROUTE COLD REPLAY PASS baseline=%u after=%u\n",(unsigned)c.coldAfter,(unsigned)afterHeap);
    c.completed=true;
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    if(c.modalPaused)(void)EspEntranceMusic_modalResume();
    const int audio=c.audioOwned?EspEntranceMusic_cydNativeRelease():EspEntranceMusic_cydNativeIdle();
    const bool audioMemory=!c.cleanupUnsafe&&(!c.audioOwned||heap8()==c.heapBefore)&&
        (!c.coldDone||c.completed);
    const int live=CydTestLive_release(&c.live);
    const uint32_t rootAfter=heap8();
    // Context is still owned by the lazy wrapper on both sides of this witness.
    // No additional world retention is permitted after a completed playback.
    const bool memory=audioMemory&&(!c.completed||
        (c.rootBefore>=c.retained&&rootAfter==c.rootBefore-c.retained));
    Serial.printf("[CYDTEST] PDM-ROUTE CLEAN case=%u audioIdle=%u worldIdle=%u memory=%u rootBefore=%u rootAfter=%u retained=%u\n",
        (unsigned)c.id,(unsigned)audio,(unsigned)live,(unsigned)memory,
        (unsigned)c.rootBefore,(unsigned)rootAfter,(unsigned)c.retained);
    if(audio&&live&&memory&&c.completed&&c.id==1U)coldExamined=true;
    return audio&&live&&memory;
}
}
CYD_TEST_LAZY_CALLBACKS(ctxLazy, Context, ctxOwner, setup, step, teardown)
extern const CydTestSuite cydTestAudioNativeSuite={
    "audio_native",4U,60000U,ctxLazy_setup,ctxLazy_step,ctxLazy_teardown,"AUDIO NATIVE",CYD_TEST_LIVE_GAMEPLAY,NULL
};
#endif
