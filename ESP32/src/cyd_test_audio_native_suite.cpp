#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include "cyd_test_live.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_audio_intent.h"
#include "esp_native_gameplay_player_state.h"
#include <cstring>

namespace {
struct Context {
    CydTestLive live;
    EspNativeGameplayPlayerState player;
    uint32_t started,heapBefore,largestBefore;
    uint8_t map,mode;
    uint32_t coldAfter,coldRetained;
    bool audioOwned,playing,sfxSent,passed,coldProbe,coldDone,cleanupUnsafe;
};
static Context* ctxOwner;
/* Only one cold observation per boot; never accept repeated loss. */
bool coldExamined=false;
constexpr uint32_t kListenMs=20000U, kCueMs=15000U, kMinFrames=420000U;
// PCM masters can be replaced; reserve the full listening interval plus ring.
constexpr uint32_t kMinPcmSourceFrames=22050U*(kListenMs/1000U)+16384U;
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
uint32_t largest8(){return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
CydTestResult fail(const char* reason,const Context& c) {
    Serial.printf("[CYDTEST] AUDIO-NATIVE FAIL map=%u mode=%u reason=%s\n",c.map,c.mode,reason);
    return CYD_TEST_FAIL;
}
CydTestResult setup(void* p,uint8_t id) {
    auto& c=*static_cast<Context*>(p);
    if(id<1U||id>4U||!EspEntranceMusic_cydNativeIdle())return CYD_TEST_FAIL;
    c=Context{};c.map=id<=2U?9U:3U;c.mode=(id&1U)?2U:1U;
    c.coldProbe=id==1U&&!coldExamined;
    return CydTestLive_begin(&c.live,c.map,millis())?CYD_TEST_PASS:fail("session_begin",c);
}
CydTestResult step(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    if(!c.playing) {
        const auto status=CydTestLive_poll(&c.live);
        if(status!=CYD_TEST_PASS)return status;
        if(!EspNativeAudioIntent_isSoundEnabled()||EspNativeAudioIntent_musicVolumePercent()!=100U||
           !EspNativeGameplayPlayerState_snapshot(&c.player))return fail("settings_or_player",c);
        c.heapBefore=heap8();c.largestBefore=largest8();
        if(c.coldDone && c.heapBefore!=c.coldAfter) {c.cleanupUnsafe=true;return fail("cold_baseline_drift",c);}
        if(!EspEntranceMusic_cydNativeArm(c.map,c.mode))return fail("audio_arm",c);
        c.audioOwned=true;
        if(!EspEntranceMusic_prestartGameplayBeforeFirstFrame(c.map))return fail("audio_admission",c);
        EspNativeMusicCydView v{};
        if(!EspEntranceMusic_cydNativeSnapshot(&v)||v.mode!=c.mode||v.effectiveVolume!=100U||
           (c.mode==1U?v.sourceFrames!=3353363U:v.sourceFrames<kMinPcmSourceFrames))return fail("source_or_play",c);
        c.started=millis();c.playing=true;
        Serial.printf("[AUDIO-NATIVE] LISTEN format=%s phase=%s durationMs=%u cueMs=%u\n",
            c.mode==2U?"PCM_S16LE":"IMA_ADPCM",c.coldProbe?"cold":"comparison",
            (unsigned)kListenMs,(unsigned)kCueMs);
        Serial.printf("%s map=%u mode=%u sourceFrames=%u heapBefore=%u heapPlay=%u largestBefore=%u largestPlay=%u volume=100 effectiveVolume=%u checkpoint=none\n",
            c.coldProbe?"[AUDIO-NATIVE] COLD-BEGIN":"[CYDTEST] AUDIO-NATIVE-BEGIN PASS",c.map,c.mode,(unsigned)v.sourceFrames,(unsigned)c.heapBefore,(unsigned)heap8(),
            (unsigned)c.largestBefore,(unsigned)largest8(),(unsigned)v.effectiveVolume);
        return CYD_TEST_AGAIN;
    }
    EspEntranceMusic_service(true,true);
    EspNativeMusicCydView v{};
    if(!EspEntranceMusic_cydNativeSnapshot(&v)||v.mode!=c.mode||v.queued>16384U||
       v.underruns||v.recoveries||v.rejected)return fail("transport",c);
    const uint32_t elapsed=millis()-c.started;
    if(!c.sfxSent&&elapsed>=kCueMs) {
        if(!EspNativeAudioIntent_publish(5063U,0U,0U))return fail("sfx_publish",c);
        c.sfxSent=true;
    }
    if(elapsed<kListenMs)return CYD_TEST_AGAIN;
    EspNativeGameplayPlayerState after{};
    if(!c.sfxSent||!v.mixed||!v.bytes||!v.refills||v.consumed<kMinFrames||v.effectiveVolume!=100U||!v.musicEnergy||v.musicMin<16U||v.musicMax>240U||
       !v.nonMid||v.produced<v.consumed||v.produced-v.consumed>16384U||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&after,&c.player,sizeof(after))||
       !CydTestFixture_matchesResidentRuntime(&c.live.source))return fail("witness",c);
    if(c.coldProbe) {
        const int idle=EspEntranceMusic_cydNativeRelease();
        c.audioOwned=false;
        const uint32_t after=heap8();
        // P3a measured exactly 480 B retained on the first owner lifetime.
        // This is a diagnostic hypothesis, NOT a generalized cleanup tolerance.
        const bool bounded=after==c.heapBefore ||
            (c.heapBefore>=480U && after==c.heapBefore-480U);
        if(!idle||!bounded) {c.cleanupUnsafe=true;return fail("cold_release_unexpected",c);}
        c.coldAfter=after;c.coldRetained=c.heapBefore-after;
        Serial.printf("[CYDTEST] AUDIO-NATIVE-COLD map=%u mode=%u heapBefore=%u heapAfter=%u retained=%u idle=1 frames=%u mixed=%u listenMs=%u recheck=required\n",
            c.map,c.mode,(unsigned)c.heapBefore,(unsigned)after,(unsigned)c.coldRetained,
            (unsigned)v.consumed,(unsigned)v.mixed,(unsigned)elapsed);
        c.coldProbe=false;c.coldDone=true;c.playing=false;c.sfxSent=false;
        return CYD_TEST_AGAIN;
    }
    Serial.printf("[CYDTEST] AUDIO-NATIVE-STREAM PASS map=%u mode=%u frames=%u nonMid=%u produced=%u queued=%u bytes=%llu readUs=%llu produceUs=%llu refills=%u maxReadUs=%u maxProduceUs=%u underruns=0 recoveries=0 mixed=%u immutable=1 player=exact musicEnergy=%llu musicMin=%u musicMax=%u effectiveVolume=%u musicPositive=%llu musicNegative=%llu listenMs=%u\n",
        c.map,c.mode,(unsigned)v.consumed,(unsigned)v.nonMid,(unsigned)v.produced,(unsigned)v.queued,
        (unsigned long long)v.bytes,(unsigned long long)v.readUs,(unsigned long long)v.produceUs,
        (unsigned)v.refills,(unsigned)v.maxReadUs,(unsigned)v.maxProduceUs,(unsigned)v.mixed,
        (unsigned long long)v.musicEnergy,(unsigned)v.musicMin,(unsigned)v.musicMax,(unsigned)v.effectiveVolume,
        (unsigned long long)v.musicPositive,(unsigned long long)v.musicNegative,(unsigned)elapsed);
    c.passed=true;
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t) {
    auto& c=*static_cast<Context*>(p);
    const int audio=c.audioOwned?EspEntranceMusic_cydNativeRelease():EspEntranceMusic_cydNativeIdle();
    const uint32_t after=heap8();
    const bool memory=!c.cleanupUnsafe && (!c.audioOwned||after==c.heapBefore) &&
        (!c.coldDone || (c.audioOwned && c.passed && c.heapBefore==c.coldAfter && after==c.coldAfter));
    if(c.coldDone&&audio&&memory)coldExamined=true;
    const int live=CydTestLive_release(&c.live);
    Serial.printf("[CYDTEST] AUDIO-NATIVE-CLEAN map=%u mode=%u audioIdle=%u worldIdle=%u heapBefore=%u heapAfter=%u exact=%u coldRetained=%u\n",
        c.map,c.mode,(unsigned)audio,(unsigned)live,(unsigned)c.heapBefore,(unsigned)after,(unsigned)memory,(unsigned)c.coldRetained);
    return audio&&live&&memory;
}
}
CYD_TEST_LAZY_CALLBACKS(ctxLazy, Context, ctxOwner, setup, step, teardown)
extern const CydTestSuite cydTestAudioNativeSuite={
    "audio_native",4U,60000U,ctxLazy_setup,ctxLazy_step,ctxLazy_teardown,"AUDIO NATIVE",CYD_TEST_LIVE_GAMEPLAY,NULL
};
#endif
