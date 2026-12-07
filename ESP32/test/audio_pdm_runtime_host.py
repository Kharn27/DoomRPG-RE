#!/usr/bin/env python3
"""P8a: assert real production ownership and join order; not hardware proof."""
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"src"
worker=(src/"esp_audio_pdm_runtime.h").read_text()
audio=(src/"esp_audio_entrance_music.cpp").read_text()
pack=(src/"esp_asset_pack.cpp").read_text()
session=(src/"esp_native_gameplay_session.c").read_text()
def body(s, sig):
    start=s.index(sig)
    a=s.index("{",start)
    n=1
    for i in range(a+1,len(s)):
        if s[i]=="{": n+=1
        elif s[i]=="}":
            n-=1
            if not n:return s[start:i+1]
    raise AssertionError(sig)
def worker_boundary(s):
    for sig in ("static bool runtimeMusic(","static bool runtimeReadBlock(","static bool runtimeRefill(","static void runtimeMix(","static void runtimeWorker("):
        w=body(s,sig)
        assert "EspNativeAudioIntent_" not in w
        assert "EspAssetPack_" not in w
        assert "EspNativeGameplay" not in w
    w=body(s,"static void runtimeWorker(")
    assert "dmaCount=4U" in w and "xPortGetCoreID()!=0" in w
    assert w.index("i2s_driver_uninstall(")<w.index("runtimeState.store(ok?RuntimeDone:RuntimeFailed")
    j=body(s,"static void runtimeJoin(")
    assert j.index("eTaskGetState(runtimeTask)!=eSuspended")<j.index("vTaskDelete(runtimeTask)")
    assert j.index("vTaskDelete(runtimeTask)")<j.index("EspSdAudioGate::stop()")<j.index("EspAssetPack_pdmUnpin(")
    p=body(s,"static bool runtimePoll(")
    assert p.index("xQueueSend(runtimeMailbox")<p.index("EspNativeAudioIntent_acknowledgeThrough")
    assert "uxQueueSpacesAvailable(runtimeMailbox)" in p
    assert "EspSdAudioGate::Guard guard" in body(s,"static bool runtimeMusic(")
    assert "EspSdAudioGate::Guard guard" in body(s,"static bool runtimeRefill(")
    assert w.index("heap_caps_free(reserve.bytes);reserve.bytes=nullptr;",w.index("i2s_driver_uninstall("))<w.index("runtimeState.store(ok?RuntimeDone:RuntimeFailed")
    assert "reserve.count<=2U?5U:0U" in body(s,"static bool runtimeMusic(")
    assert "EspSdAudioGate::requestRefill(reserve.count<=2U)" in body(s,"static bool runtimeMusic(")
    assert "EspPdmFlash_read" in body(s,"static void runtimeMix(")
    assert "xTaskCreatePinnedToCore(runtimeWorker,\"pdm_game\",4096U,nullptr,2,&runtimeTask,0)" in body(s,"static bool runtimeBegin(")
# P9d: both production routes use one wide accumulation per block, followed
# by one final limiter, with no voice-local saturation or new PCM allocation.
coop=(src/"esp_audio_pdm_gameplay.h").read_text()
for source,sig in ((worker,"static void runtimeMix("),(coop,"static void pdmMixVoices(")):
    m=body(source,sig)
    assert m.count("EspPdmMix_widen(decoded,kPdmFrames)")==1
    assert m.count("EspPdmMix_finish(decoded,kPdmFrames,")==1
    assert m.index("EspPdmMix_widen(")<m.index("EspPdmMix_accumulate(")<m.index("EspPdmMix_finish(")
    assert "EspPdmMix_add(" not in m and "malloc(" not in m
    assert "if(!any)return;" in m
assert "static_assert(4U*kPdmFrames<=sizeof(decoded)" in coop
assert "alignas(int32_t) static uint8_t decoded[kMaxBlockSamples];" in audio
worker_boundary(worker)
for mutant in (worker.replace("runtimeMix(voices);","EspNativeAudioIntent_count();runtimeMix(voices);",1),
               worker.replace("EspAssetPack_pdmUnpin(runtimePin)","false",1),
               worker.replace("EspSdAudioGate::Guard guard(n?0U:waitMs);","/* missing SD arbitration */",1)):
    try:worker_boundary(mutant)
    except (AssertionError,ValueError):pass
    else:raise AssertionError("ownership regression accepted")
close=body(audio,"static void closeMusic(")
assert close.index("runtimeJoin();")<close.index("musicFile.close();")
assert "residentWorker?runtimeBegin():pdmBegin()" in body(audio,"static void begin(")
assert body(session,"void EspNativeGameplaySession_reset(").index("EspEntranceMusic_stopResidentWorker();")<body(session,"void EspNativeGameplaySession_reset(").index("EspAssetPack_residentEnd()")
assert "if (pdmPinnedEpoch) return 0;" in body(pack,"int EspAssetPack_mapFlashPrepare(")
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(pack,"int EspAssetPack_sourceProbeBegin(")
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(pack,"bool readSourceProbePayload(")
for name in ("esp_native_gameplay_save.cpp","esp_native_config.cpp","esp_end_mission_flash.cpp"):
    assert "EspSdAudioGate::MainGuard" in (src/name).read_text()
print("P8a production PDM owner, bounded queue, gated SD, join-before-release structural PASS")

# P8c: compile the real bounded PCM queue and source-reader/mix path against
# deterministic SD contention. No RTOS or audio hardware claims.
import subprocess, tempfile
queue=body(worker,"struct PdmRuntimeReserve {")+";"
harness=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <atomic>
#include <algorithm>
#include <cstdio>
#include "esp_audio_pdm_mix.h"
constexpr uint32_t kPdmFrames=480U,kPdmBytes=960U;
struct {uint32_t sampleFrames=1703,dataOffset=0;} wav;
struct {unsigned pos=0,reads=0;bool seek(unsigned x){pos=x/2;return true;}
    int read(uint8_t* out,unsigned n){++reads;for(unsigned i=0;i<n/2;++i){
        if(pos>=wav.sampleFrames)return -1;
        EspPdmMix_put(out+2*i,(int16_t)(100+pos++));}return (int)n;}} musicFile;
static uint8_t decoded[kPdmBytes];
static std::atomic<uint32_t> runtimeVolume{100U};
static bool bootCreditsAudio=false,activeMenuTrack=false;
static struct {uint32_t maxReadUs=0,maxLockUs=0,maxRefillUs=0,reserveDeferred=0,reserveRefills=0,
    reserveEmpty=0,sdWaitMiss=0,loops=0,rawPeak=0,musicLimited=0,musicPeak=0;} runtimeStats;
static int64_t esp_timer_get_time(){static int64_t t=0;return ++t;}
static void runtimeMax(uint32_t& a,uint32_t b){if(b>a)a=b;}
namespace EspSdAudioGate {
static bool blocked=false;
static unsigned lastWait=0;
static bool urgent=false;
static unsigned level=0;
static void publishReserve(unsigned blocks,bool available){level=available?blocks+1U:0U;}
static void requestRefill(bool needed){urgent=needed;}
struct Guard {bool ok;explicit Guard(unsigned ms):ok(!blocked){lastWait=ms;}
    explicit operator bool() const{return ok;} };
}
"""+queue+"\n"+body(worker,"static bool runtimeReadBlock(")+"\n"+body(worker,"static bool runtimeRefill(")+"\n"+body(worker,"static bool runtimeMusic(")+r"""
int main(){
    uint8_t storage[4*kPdmBytes];
    PdmRuntimeReserve r;r.bytes=storage;
    assert(runtimeRefill(r,4,40)&&r.count==4&&r.play==0);
    const auto reads=musicFile.reads;
    EspSdAudioGate::blocked=true;
    for(unsigned i=0;i<4;++i){
        assert(runtimeMusic(r)&&r.count==3-i&&runtimeStats.sdWaitMiss==0);
        assert(EspSdAudioGate::lastWait==(i<2?0U:5U));
        assert(EspSdAudioGate::urgent==(i>=1));
        assert(EspSdAudioGate::level==4-i);
    }
    assert(r.play==217&&runtimeStats.loops==1&&musicFile.reads==reads);
    const auto play=r.play,source=r.source;
    assert(runtimeMusic(r)&&runtimeStats.sdWaitMiss==1&&runtimeStats.reserveEmpty==1);
    assert(r.play==play&&r.source==source&&EspSdAudioGate::lastWait==5);
    for(auto byte:decoded)assert(byte==0);
    EspSdAudioGate::blocked=false;
    assert(runtimeMusic(r)&&r.count==1&&r.play==697);
    assert(EspPdmMix_get(decoded)==(100+217)*250/100);
    assert(runtimeMusic(r)&&r.count==2&&r.play==1177);
    assert(runtimeMusic(r)&&r.count==3&&r.play==1657&&!EspSdAudioGate::urgent);
    assert(runtimeMusic(r)&&r.count==3&&r.play==434&&runtimeStats.loops==2);
    // Expanded source reserve preserves the same byte order and wrap rules.
    uint8_t expanded[8*kPdmBytes]; PdmRuntimeReserve e;e.bytes=expanded;e.capacity=8;
    musicFile.pos=0;runtimeStats.sdWaitMiss=0;runtimeStats.reserveEmpty=0;runtimeStats.loops=0;
    assert(runtimeRefill(e,8,40)&&e.count==8&&e.play==0);
    EspSdAudioGate::blocked=true;
    for(unsigned i=0;i<8;++i){
        assert(runtimeMusic(e)&&e.count==7-i&&runtimeStats.sdWaitMiss==0);
        assert(EspSdAudioGate::level==8-i);
    }
    assert(e.play==434&&runtimeStats.loops==2);
    assert(runtimeMusic(e)&&runtimeStats.sdWaitMiss==1&&runtimeStats.reserveEmpty==1);
    EspSdAudioGate::blocked=false;
    assert(runtimeMusic(e)&&e.count==1&&e.play==914);
    // Fallback is explicit and retains source cursor on denied lock.
    PdmRuntimeReserve noReserve;musicFile.pos=0;
    EspSdAudioGate::blocked=true;
    assert(runtimeMusic(noReserve)&&!noReserve.play&&!noReserve.source);
    EspSdAudioGate::blocked=false;
    assert(runtimeMusic(noReserve)&&noReserve.play==480&&noReserve.source==480);
    // Title finite reader: last partial block is padded, never rewinds.
    activeMenuTrack=true;musicFile.pos=0;
    PdmRuntimeReserve title;title.bytes=storage;
    runtimeStats.loops=0;
    assert(runtimeRefill(title,4,40)&&title.source==wav.sampleFrames);
    for(unsigned i=0;i<4;++i)assert(runtimeMusic(title));
    assert(title.play==wav.sampleFrames&&runtimeStats.loops==0);
    for(unsigned i=(wav.sampleFrames%kPdmFrames)*2U;i<kPdmBytes;++i)assert(decoded[i]==0);
    assert(runtimeMusic(title)&&runtimeStats.loops==0);
    for(auto byte:decoded)assert(byte==0);
    puts("P8c raw lookahead and finite Core0 title padding/order PASS");
}
"""
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"reserve.cpp";p.write_text(harness)
    exe=Path(d)/"reserve"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-I",str(src),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)

# WAIT_STATS uses exactly the same compact worker and never publishes world
# effects while the stats owner holds the source resident map.
begin=body(audio,"static void begin(")
route=begin[begin.index("const bool residentWorker="):begin.index("if(!(residentWorker?")]
assert "M_INTER" not in route and "EspAssetPack_isResident()" in route
assert "statsAudioOwner?runtimePoll(false):runtimeService" in audio
assert "runtimePoll(false)" in body(audio,"uint32_t EspEntranceMusic_pumpIntermissionPreview(")
assert body(audio,"void EspEntranceMusic_stopIntermissionAtAck(").index("closeMusic(")<body(audio,"void EspEntranceMusic_stopIntermissionAtAck(").index("EspEntranceMusic_syncIdleOutput")
gate=(src/"esp_sd_audio_gate.h").read_text()
assert "while(needsRefill()" in gate and "pdMS_TO_TICKS(30U)+1U" in gate
print("P8d production stats route and urgent checkpoint ownership PASS")
# Compile the actual ordinary-crate publication gate, with a spy consumer.
action=(src/"esp_native_gameplay_action_engine.c").read_text()
start=action.index("if (barrelExplosionArmed == 0U && crateWeapon != NULL &&",action.index("/* P8d: original weapon resource"))
clause=body(action[start:],"if (barrelExplosionArmed")
fixture=r"""
#include <cassert>
#include <cstdint>
#include <cstddef>
struct W{unsigned resourceId;};
static W axe{5044}, pistol{5046}, shotgun{5047}, mute{0};
static unsigned published=0, pumped=0, last=0;
constexpr unsigned ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_INVALID=0;
static int EspNativeAudioIntent_publish(uint16_t id,unsigned flags,unsigned priority){
    assert(flags==0&&priority==3);++published;last=id;return 1;
}
static void EspEntranceMusic_pumpGameplay(){++pumped;}
static void attempt(const W* crateWeapon,unsigned crateOutcome,unsigned barrelExplosionArmed)
"""+ "{"+clause+"}"+r"""
int main(){
 attempt(&axe,1,0);assert(published==1&&pumped==1&&last==5044);
 attempt(&pistol,1,0);assert(published==2&&pumped==2&&last==5046);
 attempt(&shotgun,1,0);assert(published==3&&pumped==3&&last==5047);
 attempt(&axe,0,0);attempt(&axe,1,1);attempt(nullptr,1,0);attempt(&mute,1,0);
 assert(published==3&&pumped==3);
}
"""
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"crate.cpp";p.write_text(fixture)
    exe=Path(d)/"crate"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("P8d actual crate cue: axe/pistol/shotgun, invalid/trapped/null/mute exclusions PASS")

# Every normal V12 mutation opens a measured prefill window; byte-exact
# verification and historical promotion / rollback expressions remain.
save=(src/"esp_native_gameplay_save.cpp").read_text()
write=body(save,"bool writeExactCurrent(")
assert write.count("sdTransaction.prepareWrite();")==9
assert write.count("sdTransaction.finishWrite(")==9
commit=body(save,"bool commitRecordAtomicCurrent(")
assert commit.count("sdTransaction.prepareWrite();")==5
assert commit.count("sdTransaction.finishWrite(")==7
assert "while((level=reserveStatus())" in gate and "pdMS_TO_TICKS(80U)+1U" in gate
print("P8e pre-write reserve publication and FAT operation timing boundaries PASS")

# P1f: boot-only Core0 audio uses the same worker but no world pin/cue.
credits=(src/"esp_native_boot_credits.cpp").read_text()
assert 'if (!runtimeNonWorld())' in body(worker,"static bool runtimeBegin(")
assert 'if (!runtimeNonWorld()) runtimeMix(voices);' in body(worker,"static void runtimeWorker(")
assert 'if(runtimeNonWorld()||!effects||' in body(worker,"static bool runtimePoll(")
assert 'M_DOOM.wav' in body(audio,"static void begin(")
start=body(credits,"bool EspNativeBootCredits_begin(")
assert start.index("EspEntranceMusic_startBootCredits()")<start.index("allocateCache()")
assert start.index("EspEntranceMusic_stopBootCredits()")<start.rindex("allocateCache()")
end=body(credits,"void finish(")
assert end.index("EspEntranceMusic_stopBootCredits()")<end.index("releaseCache()")<end.index("EspNativeBootLegalsSd_close()")
assert "EspSdAudioGate::Guard guard" in body(credits,"bool readPixels(")
assert "EspSdAudioGate::Guard" not in body(credits,"bool draw(")
print("P1f boot credits audio/cache priority and shared SD ownership PASS")

# P9a: the registry's four native-audio cases now exercise the same resident
# runtime, with independent path/frame witnesses and post-join observations.
suite=(src/"cyd_test_audio_native_suite.cpp").read_text()
assert "EspEntranceMusic_prestartGameplayBeforeFirstFrame(route.map)" in suite
assert "EspEntranceMusic_cydNativeArm(" not in suite
assert "EspEntranceMusic_cydPdmRoutePlaying(route.path,route.frames)" in suite
assert "v.mixed==1U" in suite and "!v.sdWaitMiss" in suite
assert "v.stackHwm>=1024U" in suite and "v.submitted>=minFrames" in suite
finish=body(audio,"int EspEntranceMusic_cydPdmRouteFinish(")
assert finish.index('closeMusic("CYD_PDM_ROUTE_RELEASE")')<finish.index("out->submitted=runtimeStats.submitted")
assert "runtimeLastStopOk" in finish and "EspEntranceMusic_cydNativeRelease()" in finish
assert "if(cydPdmRouteMap!=0U)" in body(audio,"static void begin(")
assert '"audio_native",4U,60000U' in suite
print("P9a real production route TNR, strict post-join witness and unchanged registry count PASS")

# P9a2: no retired A/B diagnostic or cooperative PDM engine in runner.
assert "nativeAbTrack" not in audio and "NativeAbRefillTimer" not in audio
assert "EspEntranceMusic_cydNativeArm(" not in audio
cooperative=(src/"esp_audio_pdm_gameplay.h").read_text()
assert cooperative.index("static void pdmDrop(")<cooperative.index("#if !defined(DOOMRPG_CYD_TEST_RUNNER)")<cooperative.index("struct GameplayPdm")
assert "if(!residentWorker||!runtimeBegin())" in body(audio,"static void begin(")
print("P9a2 retired A/B instrumentation and runner-only cooperative engine exclusion PASS")

# P9a3: only the exact cold retention witnesses may provisionally rebaseline;
# warm replay must match before and after, without widening any runner guard.
assert "coldRetention(c.heapBefore,afterHeap)" in suite
assert "cold=c.id==1U&&!coldExamined&&!c.coldDone" in suite
assert "c.coldDone&&c.heapBefore!=c.coldAfter" in suite
assert "afterHeap==c.heapBefore||(cold&&" in suite
assert "c.coldDone=true;c.coldAfter=afterHeap;c.playing=false;c.sfxSent=false" in suite
assert "PDM-ROUTE COLD REPLAY PASS" in suite
print("P9a3 exact cold-candidate replay and warm heap equality PASS")

# P9a5: exercise the exact candidate predicate from the actual runner source.
# Reject all neighboring deltas, all gains, and unsigned underflow.
retention=body(suite,"constexpr bool coldRetention(")
retention_test=r"""
#include <cassert>
#include <cstdint>
""" + retention + r"""
int main() {
    for(uint32_t d=0;d<=1024;++d)
        assert(coldRetention(73000U,73000U-d)==(d==28U||d==472U||d==476U||d==480U));
    assert(!coldRetention(0U,28U));
    assert(!coldRetention(27U,0U));
    assert(coldRetention(28U,0U));
    assert(!coldRetention(73000U,73001U));
}
"""
with tempfile.TemporaryDirectory() as d:
    cpp=Path(d)/"retention.cpp";exe=Path(d)/"retention"
    cpp.write_text(retention_test)
    subprocess.run(["g++","-std=c++11","-Wall","-Wextra","-Werror",str(cpp),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
assert "(!c.coldDone||c.completed)" in suite
assert "rootAfter==c.rootBefore-c.retained" in suite
assert "if(audio&&live&&memory&&c.completed&&c.id==1U)coldExamined=true" in suite
print("P9a5 exact cold candidate, mandatory replay and post-world heap witness PASS")

# P9c: compile exact admission selector; preserve original floor and boot budget.
selector=body(worker,"static constexpr unsigned runtimeReserveCapacity(")
selection_test=r"""
#include <cassert>
#include <cstdint>
constexpr uint32_t kPdmBytes=960U;
constexpr uint32_t ESP_AUDIO_MUSIC_POST_MIN_HEAP8=46080U;
"""+selector+r"""
int main(){
  for(uint32_t heap=0;heap<=100000;++heap){
    assert(runtimeReserveCapacity(heap,true)==4);
    assert(runtimeReserveCapacity(heap,false)==(heap>=57984U?8U:4U));
  }
}
"""
with tempfile.TemporaryDirectory() as d:
    cpp=Path(d)/"selection.cpp";exe=Path(d)/"selection"
    cpp.write_text(selection_test)
    subprocess.run(["g++","-std=c++11","-Wall","-Wextra","-Werror",str(cpp),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
assert "capacity-=4U" in body(worker,"static void runtimeWorker(")
assert "ESP_AUDIO_MUSIC_POST_MIN_HEAP8+extra" in worker
assert "setReserveCapacity(reserve.bytes?reserve.capacity:4U)" in worker
assert "level<target" in body(gate,"void prepareWrite(")
assert "reserveTarget()" in body(gate,"void prepareWrite(")
print("P9c bounded 8/4/0 reserve admission, boot exclusion and capacity-aware prefill PASS")

# P9d1: retry only an unallocated pre-open heap refusal, exactly once on a
# successful WAIT_STATS presentation. Existing guard and handback remain.
b=body(audio,"static void begin(")
assert b.index("intermissionHeapRetry=true")<b.index("/* One reader (or none)")
assert "intermissionPrestartWindow&&gameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER" in b
svc=body(audio,"void EspEntranceMusic_service(")
assert "intermissionHeapRetry&&statsPresented&&" in svc
assert "!intermissionPrestartWindow&&attempted&&phase==kSilent" in svc
retry=svc[svc.index("if(retryIntermission) {"):svc.index("if (!attempted) {")]
assert retry.index("intermissionHeapRetry=false")<retry.index("attempted=false")
assert "!ring&&!fileOpen&&!timerInit&&!runtimeTask&&!EspAssetPack_isOpen()" in retry
for fn in ("abortIntermissionPresent","stopIntermissionAtAck","stopBeforeLoading"):
    assert "intermissionHeapRetry=false" in body(audio,"void EspEntranceMusic_"+fn+"(")
print("P9d1 intermission one-shot pre-open heap retry lifecycle structural PASS")

# Credits-only gain and graceful PDM drain. Verify actual route order, not
# a fake hardware continuity claim. Existing worker cleanup oracles retained.
w=body(worker,"static void runtimeWorker(")
assert "EspPdmMix_routeGain(bootCreditsAudio)" in body(worker,"static bool runtimeMusic(")
assert "EspPdmMix_routeGain(bootCreditsAudio)" in w
assert "if(ok&&(bootCreditsAudio||(activeMenuTrack&&!titleDrained&&" in w and "fadeBlocks=2U" in w
assert w.index("EspPdmMix_fadeOut(")<w.index("n<dmaCount",w.index("EspPdmMix_fadeOut("))<w.index("gpio_reset_pin(")<w.index("i2s_driver_uninstall(")
assert "ok=faded==fadeBlocks&&zeros==dmaCount" in w
assert close.index("runtimeJoin();")<close.index("if (runtimeParkedQueue)")<close.index("musicFile.close();")
assert "runtimeParkedQueue=q;" in w and "if(park)" in w
assert "QueueHandle_t q=runtimeParkedQueue;" in w and "if(!reused)" in w
assert "if(!reused){routed=true;if(i2s_set_pin" in w
assert "runtimeNonWorld()||" in begin
assert "activeMenuTrack&&EspPdmMix_titleDrained(" in w
assert "if(activeMenuTrack){memset(dst+done*2U,0" in body(worker,"static bool runtimeReadBlock(")
assert "EspEntranceMusic_handoffBootCredits();" in end
assert "EspEntranceMusic_releaseBootOutput();" in body(audio,"int EspEntranceMusic_prestartMenuBeforeFirstFrame(")
assert "EspEntranceMusic_releaseBootOutput();" in (src/"main.cpp").read_text()
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(pack,"bool readEntryAt(")
uac=(src/"esp_uac_menu_preview.cpp").read_text()
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(uac,"static int readAt(")
assert "EspSdAudioGate::MainGuard sdTransaction;" in body(uac,"static bool openBmp(")
print("CREDITS-AUDIO P2 Core0 non-world routes, parked transport, title finite drain and SD arbitration PASS")

# P3: only the pinned world worker belongs to a resident-session reset.
# Compile the actual stopResidentWorker leaf with representative owner states.
leaf=body(audio,"void EspEntranceMusic_stopResidentWorker(")
assert "runtimeTask&&runtimePin" in leaf
assert "else if(runtimeTask&&activeIntroTrack)" in leaf
assert 'closeMusic("INTRO_EXIT_BEFORE_MAP")' in body(audio,"void EspEntranceMusic_stopIntroAtHandoff(")
assert "EspNativeStartup_reset();" in body((src/"native_intro_clock.c").read_text(),"int Esp32IntroClock_arm(")
owner_fixture=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
static void* runtimeTask=nullptr;
static uint32_t runtimePin=0;
static bool activeIntroTrack=false;
static unsigned stops=0;
static void EspEntranceMusic_stopBeforeLoading(){++stops;}
"""+leaf+r"""
int main(){
    EspEntranceMusic_stopResidentWorker();assert(stops==0);
    runtimeTask=&stops;activeIntroTrack=true;
    EspEntranceMusic_stopResidentWorker();assert(stops==0);
    activeIntroTrack=false;
    EspEntranceMusic_stopResidentWorker();assert(stops==0);
    runtimePin=6;
    EspEntranceMusic_stopResidentWorker();assert(stops==1);
    runtimeTask=nullptr;runtimePin=0;
    EspEntranceMusic_stopResidentWorker();assert(stops==1);
}
"""
with tempfile.TemporaryDirectory() as d:
    p=Path(d)/"owner.cpp";p.write_text(owner_fixture)
    exe=Path(d)/"owner"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("CREDITS-AUDIO P3 resident reset cannot stop unpinned intro worker PASS")

menu_read=body((src/"esp_uac_menu_preview.cpp").read_text(),"static int readAt(")
assert "n>4096U?4096U:n" in menu_read
assert menu_read.index("f->read(out,chunk)")<menu_read.index("sdTransaction.checkpoint();")
print("P3 title BMP read chunks release SD at complete transaction boundaries PASS")

# P4: verify menu flash admission is completed before audio starts, never
# promoting a resident owner or writing the cache. Real NOR tests are in
# mapflash_v2_recovery_host.py; keep production audio ownership checks here.
pre=body(audio,"int EspEntranceMusic_prestartMenuBeforeFirstFrame(")
assert pre.index("closeMusic(")<pre.index("EspAssetPack_prepareMenuReadOnly();")<pre.index("EspEntranceMusic_service(false,true);")
menu=body(pack,"int EspAssetPack_prepareMenuReadOnly(")
assert "mapFlashBuildSourcePlan(" in menu and "mapFlashTryBootVerified(plan)" in menu
assert "mapFlash.bootProofEligible=0U;" in menu and "mapFlash.handoffEligible=0U;" in menu
assert "EspAssetPack_mapFlashStage(" not in menu and "EspAssetPack_mapFlashPrepare(" not in menu
font=(src/"esp_native_font_sd.cpp").read_text()
read=body(font,'int EspNativeFontSd_read(')
assert "bytes>2048U?2048U:bytes" in read and read.index("EspSdAudioGate::yieldToRefill();")<read.index("EspSdAudioGate::Guard guard;")<read.index("slot->file.seek(offset)")
print("CREDITS-AUDIO P4 menu read-only flash and bounded override reads PASS")

# P6 title -> START: retain only the transport, including natural EOF.
stop=body(audio,"static void stopMenuBeforeAction(")
assert stop.index("runtimeKeepOutput.store(true,std::memory_order_release)")<stop.index('closeMusic("MENU_ACTION_BEFORE_PAK")')
assert stop.index('closeMusic("MENU_ACTION_BEFORE_PAK")')<stop.index("if (!keepOutput) EspEntranceMusic_releaseBootOutput();")
assert "stopMenuBeforeAction(true)" in body(audio,"void EspEntranceMusic_stopMenuBeforeStart(")
assert "stopMenuBeforeAction(false)" in body(audio,"void EspEntranceMusic_stopMenuBeforeAction(")
assert "titleDrained=!bootCreditsAudio;" in w and "park=ok&&installed&&routed&&(titleDrained||" in w
assert "std::atomic<bool> runtimeKeepOutput" in worker
assert "if(!runtimeTask&&runtimeParkedQueue)" in body(audio,"void EspEntranceMusic_releaseBootOutput(")
intro=body(audio,"int EspEntranceMusic_prestartIntroBeforeFirstFrame(")
assert intro.count("EspEntranceMusic_releaseBootOutput();")==3
assert 'if (!ready) EspEntranceMusic_releaseBootOutput();' in intro
assert 'if(enabled)return;' in body(audio,"void EspEntranceMusic_syncIdleOutput(")
actions=(src/"native_main_menu_actions.c").read_text()
assert "EspEntranceMusic_stopMenuBeforeStart();" in actions
assert "EspEntranceMusic_releaseBootOutput(); // failed START" in actions
assert 'closeMusic("INTRO_EXIT_BEFORE_MAP")' in body(audio,"void EspEntranceMusic_stopIntroAtHandoff(")
print("CREDITS-AUDIO P6 title-to-intro transport ownership and failure cleanup PASS")
