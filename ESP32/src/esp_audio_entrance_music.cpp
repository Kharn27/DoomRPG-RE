#include <Arduino.h>
#include <SD.h>
#include <driver/dac.h>
#include <driver/timer.h>
#include <driver/i2s.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>
#include <freertos/queue.h>
#include "esp_audio_pdm_mix.h"
#include "esp_audio_pdm_flash_range.h"
#include "esp_sd_audio_gate.h"
#include <atomic>
#include <esp_attr.h>
#include <esp_heap_caps.h>
#include <esp_intr_alloc.h>
#include <esp_ipc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdlib.h>
#ifndef DOOMRPG_PERF_DUALCORE_DAC
#define DOOMRPG_PERF_DUALCORE_DAC 0
#endif
#include <esp_timer.h>
#include <soc/rtc_io_reg.h>
#include <soc/soc.h>
#include <xtensa/core-macros.h>
#include <stdint.h>
#include <stdio.h>

#include "esp_audio_entrance_adpcm.h"
#include "esp_audio_native_pcm.h"
#include "esp_audio_entrance_heap_guard.h"
#include "esp_audio_pickup_modal_gate.h"
#include "esp_audio_clock_guard.h"
#include "esp_native_sfx_pcm_mix.h"
#include "esp_native_sfx_window.h"
#include "esp_native_sfx_wav.h"
#include "esp_asset_pack.h"
#include "esp_audio_loading_route.h" /* explicit map track, one SD producer */
#include "esp_audio_track_volume.h" /* Junction-only producer-side attenuation */
#include "esp_audio_entrance_music.h"
#include "esp_native_audio_intent.h"
#include "esp_native_monster_ambience.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_hub.h"
#include "esp_native_gameplay_password.h" /* session music volume preset owner */
#include "esp_native_gameplay_transition_handoff.h"
#include "esp_player_view_state.h"
#include "native_intro_clock.h" /* native ST_INTRO active/exit boundary */

/* AUDIO-R2a: native SD music, not a desktop player.
 * SD WAV IMA-ADPCM or PCM16 mono, 22050 Hz, one bounded producer.
 * PCM16 production routes use experimental exclusive I2S0 PDM/DMA.
 * Remaining IMA/SFX-only routes and runner retain the DAC8 timer.
 * Both reuse scratch and main-task SD ownership; no SD from ISR.
 */
namespace {
constexpr char kPrimary[]="/doomrpg/music/opl/M_STALKS.wav";
constexpr char kRootFallback[]="/M_STALKS.wav";
constexpr char kJunctionPrimary[]="/doomrpg/music/opl/M_DEAD.wav";
constexpr char kJunctionFallback[]="/M_DEAD.wav";
constexpr char kSector1Primary[]="/doomrpg/music/opl/M_E1M3.wav";
constexpr char kSector1Fallback[]="/M_E1M3.wav";
constexpr char kInterPrimary[]="/doomrpg/music/opl/M_INTER.wav";
constexpr char kInterFallback[]="/M_INTER.wav";
constexpr char kIntroPrimary[]="/doomrpg/music/opl/M_IN_CIT.wav";
constexpr char kIntroFallback[]="/M_IN_CIT.wav";
constexpr char kMenuPrimary[]="/doomrpg/music/opl/M_DM2TTL.wav";
constexpr char kMenuFallback[]="/M_DM2TTL.wav";
constexpr uint32_t kRate=22050U;
constexpr uint32_t kTimerDiv=2U;
constexpr uint32_t kTimerAlarm=1814U;    /* 80MHz /2 /1814 ≈ 22050.72Hz */
constexpr uint32_t kRingCapacity=16384U; /* 743ms @22050; 8-bit internal RAM */
constexpr uint32_t kRingMask=kRingCapacity-1U;
constexpr uint32_t kPrimeFrames=8192U;  /* 371ms preflight reserve */
constexpr uint32_t kResumeFrames=4096U; /* 186ms refill before restart */
constexpr uint32_t kMaxSilentFrames=8U*kRate; /* 8s -> fail closed */
constexpr uint32_t kHeaderBytes=512U;
constexpr uint32_t kMaxBlockBytes=1024U;
constexpr uint32_t kMaxBlockSamples=2041U;
/* Normally two small SD/ADPCM blocks per safe main-task service. When a
 * lengthy monster visual leaves less than half the ring, four blocks can
 * restore 370ms of headroom in ONE service (4082 frames was not quite
 * enough to meet the 4096-frame underrun recovery threshold). */
constexpr uint32_t kNormalRefillBlocks=2U;
constexpr uint32_t kCatchUpRefillBlocks=4U;
static_assert(kCatchUpRefillBlocks*kMaxBlockSamples<kRingCapacity,
              "catch-up must fit into half the single native ring");
/* I4: tiny safety margin measured on CYD. /32 -> /33 (intro ~-0.27dB),
 * /14 -> /15 (Entrance ~-0.60dB), both BEFORE the original soft knee.
 * Preserve the legacy /14, /32 pure decoder ABI for host reference tests. */
constexpr uint16_t kIntroGainDiv=33U;
constexpr uint16_t kEntranceGainDiv=15U;
/* Conservative initial title gain: same headroom as validated intro. */
constexpr uint16_t kMenuGainDiv=33U;
constexpr uint32_t kMenuTailStopFrames=256U; /* ~11ms graceful drain guard */
constexpr uint32_t kHashFrames=4096U;      /* first music frames, producer==ISR */
constexpr uint32_t kFnvBasis=2166136261U;
constexpr timer_group_t kGroup=TIMER_GROUP_1;
constexpr timer_idx_t kTimer=TIMER_1;
static_assert((kRingCapacity&(kRingCapacity-1U))==0U,"ring power of two");
static_assert(kPrimeFrames+kMaxBlockSamples<kRingCapacity,"prime + block");

enum MusicPhase : uint8_t {
    kSilent=0U, kPrime=1U, kClock=2U, kPlay=3U
};

/* ISR shared variables. Consume/writer are monotonic; ring is SPSC. */
static volatile uint32_t phase=kSilent;
/* P7f: publish lifecycle on Core1 before the remote IRQ reads ring/state. */
static volatile uint32_t rd;
static volatile uint32_t wr;
static volatile uint32_t clockTicks;
static volatile uint32_t playedFrames;
static volatile uint32_t underruns;   /* actual DAC midpoint frames after starvation */
static volatile uint32_t recoveryStarts;
static volatile uint32_t recovering;
static volatile uint32_t silentStreak;
static volatile uint32_t maxSilentStreak;
static volatile uint32_t prevCycle;
static volatile uint32_t maxGapCycles;
static volatile uint32_t gapsOver90us;
static volatile uint32_t maxIsrCycles;
/* Distinguish known-good synthesis, actual ring consumption and DAC writes.
 * ISR writes only small volatile counters and registers; no printing/SD. */
static volatile uint32_t ringConsumed;
static volatile uint32_t consumedMin;
static volatile uint32_t consumedMax;
static volatile uint32_t consumedNonMid;
static volatile uint32_t consumedOver8;
static volatile uint32_t consumedOver16;
static volatile uint32_t consumedPrefixFnv;
static volatile uint32_t dacWrittenMin;
static volatile uint32_t dacWrittenMax;
static uint8_t* ring;

/* Single game-loop owner. These buffers do NOT occupy the audio ISR stack. */
static uint8_t raw[kMaxBlockBytes];
alignas(int32_t) static uint8_t decoded[kMaxBlockSamples];
/* Reuse decoded[] as 2040-byte PCM16 SD scratch, never concurrently with IMA. */
constexpr uint32_t kPcm16ChunkFrames=1020U,kPcm16RefillFrames=2040U;
static_assert(kPcm16ChunkFrames*2U<=sizeof(decoded),"PCM16 reuse");
static File musicFile;
static EspEntranceAdpcmWav wav={};
static const char* path=nullptr;
static const char* failure="none";
static bool attempted;
static bool activeIntroTrack;
// Immutable while the boot-only Core0 worker is live; cleared after join.
static bool bootCreditsAudio;
static bool activeSfxOnly; /* same ring, midpoint producer, no SD WAV */
static bool activePcm16;
static uint64_t pcm16ReadUs,pcm16ProduceUs,pcm16Bytes;
static uint32_t pcm16MaxProduceUs,pcm16Refills,pcm16Clipped;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
static uint8_t cydPdmRouteMap;
#endif
static bool activeMenuTrack; /* same one SD File/ring, title session */
static EspAudioLoadingTrack activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;
static bool menuSessionLatched; /* one attempt per title-session, survives submenus */
static bool introPrestartWindow; /* main-task only, prior to ST_INTRO clock arm */
static bool intermissionPrestartWindow; /* bounded synchronous stats pre-present */
static bool intermissionHeapRetry; /* one post-presentation retry, main-task only */
static bool fileOpen;
static bool timerInit;
static bool callbackAdded;
static int callbackCore=-1;
static volatile int32_t irqClockCore=-1,irqPlayCore=-1;
/* Modulo-2^32 measured callback body cycles (not full driver ISR cost). */
static volatile uint32_t irqBodyCycles;
static bool dacEnabled;
static uint32_t blocksRead;
static uint32_t producedInLoop;
static uint32_t loops;
static uint32_t reads;
static uint32_t maxReadUs;
static uint32_t slowReadCount;
static uint32_t minBuffered;
static uint32_t heapBefore;
static int64_t clockStartUs;
static uint32_t playStartMs;
static uint32_t nextReportMs;
static uint32_t lastFrameAtMs;
static uint32_t lastFrameSeen;
static bool firstSignalReported;
/* PCM16 / DAC8 statistics gathered exclusively on the game-loop producer. */
static int16_t pcmMin;
static int16_t pcmMax;
static uint32_t pcmNonZero;
static uint32_t gainLimited;
static uint32_t producedDacMin;
static uint32_t producedDacMax;
static uint32_t producedNonMid;
static uint32_t producedFrames;
static uint32_t publishedPrefixFnv;
static uint32_t pumpCalls;
static uint32_t pumpBlockReads;
/* Producer-side timing only; no ISR cost, no serial in the refill path. */
static uint32_t catchUpBursts;
static uint32_t lastMusicPublishMs;
static uint32_t maxMusicPublishGapMs;
static uint32_t publishGapsOver500Ms;
/* SFX-P1: one brief PCM16 effect, directly overlaid onto the existing
 * not-yet-consumed music ring. No second timer, ISR edits or WAV allocation. */
static uint32_t sfxSeenSequence;
static uint32_t sfxBusyUntil;
static uint32_t sfxPlayedCount;
static uint32_t sfxRejectedCount;
constexpr uint32_t kSfxLeadFrames=1024U; /* ~46ms collision guard */
constexpr uint32_t kSfxMinLead=128U;
constexpr uint32_t kSfxReadBytes=512U;
/* P2: bounded continuation for 5045, whose 17640 output samples exceed
 * one 16384-byte ring. The PAK entry is only immutable offsets, not a lease. */
struct FireSfxVoice {
    EspAssetPackEntry entry;
    uint32_t start,output,next,srcIndex,srcPhase,readCount;
    uint32_t clippedLow,clippedHigh;
    bool active;
};
static FireSfxVoice fireSfx={};
static uint32_t sfxDeferredSequence;
constexpr uint8_t kGenericSfxVoiceCount=3U;
struct GenericSfxVoice {
    EspAssetPackEntry entry;
    uint32_t start,output,next,sourceFrames,dataOffset,sourceIndex,phase,reads;
    uint16_t id;
    bool active;
};
static GenericSfxVoice genericSfx[kGenericSfxVoiceCount]={};
#include "esp_audio_pdm_gameplay.h"
#include "esp_audio_pdm_runtime.h"


static bool IRAM_ATTR onAudioTick(void*) {
    const uint32_t mode=__atomic_load_n(&phase,__ATOMIC_ACQUIRE);
    if (mode==kClock) {
        /* R2f: account for *all* real timer interrupts, including time
         * spent rendering before the game loop polls calibration. A capped
         * count divided by a delayed wall clock creates false FAIL-CLOCK. */
        const uint32_t ticks=__atomic_load_n(&clockTicks,__ATOMIC_RELAXED);
        if (ticks==0U) irqClockCore=xPortGetCoreID();
        if (ticks!=UINT32_MAX) __atomic_store_n(&clockTicks,ticks+1U,__ATOMIC_RELEASE);
    } else if (mode==kPlay) {
        const uint32_t start=xthal_get_ccount();
        if (playedFrames==0U) irqPlayCore=xPortGetCoreID();
        const uint32_t prev=prevCycle;
        if (prev!=0U) {
            const uint32_t gap=start-prev;
            if (gap>maxGapCycles) maxGapCycles=gap;
            if (gap>22000U) ++gapsOver90us;
        }
        prevCycle=start;
        const uint32_t r=__atomic_load_n(&rd,__ATOMIC_RELAXED);
        const uint32_t w=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
        uint32_t code=128U;
        /* Real music starts at sample zero; no 440Hz hardware witness.
         * When starved, hold the DAC midpoint until the ring is primed
         * again. Neither the read pointer nor clock is reset on resume. */
        if (recovering && w-r>=kResumeFrames) recovering=0U;
        if (!recovering && r!=w && ring!=nullptr) {
            code=__atomic_load_n(&ring[r&kRingMask],__ATOMIC_RELAXED);
            __atomic_store_n(&rd,r+1U,__ATOMIC_RELEASE);
            const uint32_t count=ringConsumed;
            if (count<kHashFrames)
                consumedPrefixFnv=(consumedPrefixFnv^(uint8_t)code)*16777619U;
            ringConsumed=count+1U;
            if (code<consumedMin) consumedMin=code;
            if (code>consumedMax) consumedMax=code;
            if (code!=128U) ++consumedNonMid;
            if (code<120U||code>136U) ++consumedOver8;
            if (code<112U||code>144U) ++consumedOver16;
            silentStreak=0U;
        } else {
            if (!recovering) { recovering=1U; ++recoveryStarts; }
            ++underruns;
            ++silentStreak;
            if (silentStreak>maxSilentStreak)
                maxSilentStreak=silentStreak;
        }
        if (code<dacWrittenMin) dacWrittenMin=code;
        if (code>dacWrittenMax) dacWrittenMax=code;
        REG_SET_FIELD(RTC_IO_PAD_DAC2_REG,RTC_IO_PDAC2_DAC,code);
        __atomic_store_n(&playedFrames,playedFrames+1U,__ATOMIC_RELEASE);
        const uint32_t cost=xthal_get_ccount()-start;
        irqBodyCycles+=cost;
        if (cost>maxIsrCycles) maxIsrCycles=cost;
    }
    return false;
}
static uint32_t queued() {
    return __atomic_load_n(&wr,__ATOMIC_ACQUIRE)-
           __atomic_load_n(&rd,__ATOMIC_ACQUIRE);
}
/* Route/gain stay on the main-task producer, never in ISR. */
static const char* activeTrackName() {
    if (bootCreditsAudio) return "BOOT_CREDITS";
    if (activeSfxOnly) return "SFX_ONLY";
    if (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) return "INTERMISSION";
    if (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E2M2) return "SECTOR2";
    if (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M2) return "SECTOR3";
    return activeIntroTrack ? "INTRO" :
           (activeMenuTrack ? "MENU" :
            (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_DEAD
                 ? "JUNCTION" :
             (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M3
                 ? "SECTOR1" : "ENTRANCE")));
}
static uint16_t activeGainDiv() {
    /* Start conservatively at the existing menu gain; no unmeasured boost. */
    if (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) return kMenuGainDiv;
    return activeIntroTrack ? kIntroGainDiv :
           (activeMenuTrack ? kMenuGainDiv : kEntranceGainDiv);
}
/* Printed on game loop only, never on the 22.05kHz interrupt. */
static void signalReport(const char* at) {
    printf("[ENTRANCEMUSIC] SIGNAL at=%s ringConsumed=%u "
           "isrRingMinMax=%u..%u isrNon128=%u isrOver8=%u "
           "isrOver16=%u dacWrittenMinMax=%u..%u "
           "pcm16MinMax=%d..%d pcm16NonZero=%u softKneeFrames=%u "
           "masterVolume=%u "
           "publishedDacMinMax=%u..%u publishedNon128=%u "
           "producerFrames=%u prefix4096Published=%08x "
           "prefix4096Consumed=%08x queued=%u underruns=%u "
           "recoveryStarts=%u recovering=%u maxSilentFrames=%u\n",
           at,(unsigned)ringConsumed,
           (unsigned)consumedMin,(unsigned)consumedMax,
           (unsigned)consumedNonMid,(unsigned)consumedOver8,
           (unsigned)consumedOver16,
           (unsigned)dacWrittenMin,(unsigned)dacWrittenMax,
           (int)pcmMin,(int)pcmMax,(unsigned)pcmNonZero,
           (unsigned)gainLimited,
           (unsigned)EspNativeAudioIntent_musicVolumePercent(),
           (unsigned)producedDacMin,(unsigned)producedDacMax,
           (unsigned)producedNonMid,(unsigned)producedFrames,
           (unsigned)publishedPrefixFnv,(unsigned)consumedPrefixFnv,
           (unsigned)queued(),(unsigned)underruns,
           (unsigned)recoveryStarts,(unsigned)recovering,
           (unsigned)maxSilentStreak);
    if (activePcm16) printf("[PCM16] LEVEL at=%s gainPct=175 clipped=%u produced=%u\n",
        at,(unsigned)pcm16Clipped,(unsigned)producedFrames);
}
/* Allocate/free the *existing* TG1T1 interrupt on the chosen CPU. IDF
 * v4.4.7 timer_isr_callback_add registers on the current CPU; remove
 * disables the source and frees its handle on that same CPU. The system
 * IPC task is used only at track start/stop, never for ongoing audio. */
struct P7DacRoute {
    esp_err_t result;
    int core;
    unsigned stackFree;
};
static void p7DacAdd(void* arg) {
    P7DacRoute* route=static_cast<P7DacRoute*>(arg);
    route->core=xPortGetCoreID();
    route->result=timer_isr_callback_add(kGroup,kTimer,onAudioTick,nullptr,
        ESP_INTR_FLAG_IRAM|ESP_INTR_FLAG_LEVEL1);
    route->stackFree=(unsigned)uxTaskGetStackHighWaterMark(nullptr);
}
static void p7DacRemove(void* arg) {
    P7DacRoute* route=static_cast<P7DacRoute*>(arg);
    route->core=xPortGetCoreID();
    route->result=timer_isr_callback_remove(kGroup,kTimer);
    route->stackFree=(unsigned)uxTaskGetStackHighWaterMark(nullptr);
}
static bool p7DacInstall() {
    const int owner=xPortGetCoreID();
    int target=owner;
#if DOOMRPG_PERF_DUALCORE_DAC
    if (owner==1 && !activeIntroTrack && !activeMenuTrack &&
        (activeSfxOnly || activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_DEFERRED
        ) &&
        activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER)
        target=0;
#endif
    P7DacRoute route={ESP_FAIL,-1,0U};
    esp_err_t ipc=ESP_OK;
    if (target!=owner) {
        ipc=esp_ipc_call_blocking((uint32_t)target,p7DacAdd,&route);
        if (ipc!=ESP_OK || route.result!=ESP_OK) {
            /* No successful remote handle: driver masks the source on add
             * failure. Try the original owner once, before clock starts. */
            if (route.result==ESP_OK) abort();
            printf("[P7F] FALLBACK target=%d ipc=%d add=%d\n",
                   target,(int)ipc,(int)route.result);
            target=owner;
            route={ESP_FAIL,-1,0U};
            p7DacAdd(&route);
        }
    } else p7DacAdd(&route);
    if (route.result!=ESP_OK) return false;
    if (route.core!=target) abort();
    callbackCore=route.core;
    callbackAdded=true;
    printf("[P7F] INSTALL owner=%d irq=%d ipc=%u stackFreeB=%u heap8=%u tasks=%u\n",
           owner,callbackCore,(unsigned)(callbackCore!=owner),
           route.stackFree,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
           (unsigned)uxTaskGetNumberOfTasks());
    return true;
}
static void p7DacUninstall() {
    if (!callbackAdded) return;
    if (callbackCore<0 || callbackCore>1) abort();
    /* Caller has published silent and paused TG1T1. Pause and source mask
     * use the same driver spinlock as timer_isr_default; the blocking IPC
     * then removes the callback on its own CPU before ring/file free. */
    if (timer_disable_intr(kGroup,kTimer)!=ESP_OK) abort();
    P7DacRoute route={ESP_FAIL,-1,0U};
    const int owner=xPortGetCoreID();
    const esp_err_t ipc=callbackCore!=owner ?
        esp_ipc_call_blocking((uint32_t)callbackCore,p7DacRemove,&route) :
        (p7DacRemove(&route),ESP_OK);
    if (ipc!=ESP_OK || route.result!=ESP_OK || route.core!=callbackCore)
        abort(); /* never deinit or free a possibly live IRQ/ring */
    printf("[P7F] REMOVE owner=%d irq=%d ipc=%u stackFreeB=%u tasks=%u\n",
           owner,route.core,(unsigned)(route.core!=owner),route.stackFree,
           (unsigned)uxTaskGetNumberOfTasks());
    callbackAdded=false;
    callbackCore=-1;
}
static void p7DacReport(const char* at) {
    if (!callbackAdded) return;
    printf("[P7F] %s irq=%d clockCore=%d playCore=%d frames=%u bodyCycles32=%u tasks=%u\n",
           at,callbackCore,(int)irqClockCore,(int)irqPlayCore,
           (unsigned)__atomic_load_n(&playedFrames,__ATOMIC_ACQUIRE),
           (unsigned)irqBodyCycles,(unsigned)uxTaskGetNumberOfTasks());
}

static void closeMusic(const char* reason) {
    __atomic_store_n(&phase,(uint32_t)kSilent,__ATOMIC_RELEASE);
    const bool wasRuntime=runtimeTask!=nullptr;
    if(wasRuntime)runtimeJoin();
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    const bool wasPdm=pdm.installed||wasRuntime;
    if(!wasRuntime&&pdm.installed){pdmReport("FINAL");pdmStop();}
#endif
    fireSfx.active=false;
    for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
        genericSfx[i].active=false;
    sfxDeferredSequence=0U;
    /* No SFX from a prior track may replay across EXIT/LOAD/MENU.
     * These explicit discards never count as PCM playback failures. */
    sfxSeenSequence=EspNativeAudioIntent_count();
    EspNativeAudioIntent_discardThrough(sfxSeenSequence);
    if (timerInit && timer_pause(kGroup,kTimer)!=ESP_OK) abort();
    p7DacReport("FINAL");
    p7DacUninstall();
    if (timerInit) (void)timer_deinit(kGroup,kTimer);
    timerInit=false;
    if (playedFrames>0U) signalReport("FINAL");
    // A successful boot handoff retains the PDM transport, not DAC bias.
    // The old SD worker is already joined. Do not touch its routed GPIO.
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if (runtimeParkedQueue) {
        dacEnabled=false;
        printf(bootCreditsAudio?"[CREDITSMUSIC] HANDOFF backend=PDM driver=ON worker=joined\n":
            "[MENUMUSIC] HANDOFF backend=PDM driver=ON worker=joined\n");
    } else
#endif
    {
        if (dacEnabled) {
            (void)dac_output_voltage(DAC_CHANNEL_2,128U);
            (void)dac_output_disable(DAC_CHANNEL_2);
        }
        dacEnabled=false;
    }
    if (fileOpen) musicFile.close();
    fileOpen=false;
    if (ring) heap_caps_free(ring);
    ring=nullptr;
    printf("[ENTRANCEMUSIC] FINAL reason=%s path=%s frames=%u "
           "loops=%u underruns=%u maxGapCycles=%u gapsOver90us=%u "
           "maxIsrCycles=%u recoveries=%u maxSilentFrames=%u "
           "reads=%u maxSdReadUs=%u pumpCalls=%u pumpReads=%u "
           "slowReadsOver20ms=%u catchUpBursts=%u "
           "maxPublishGapMs=%u gapsOver500Ms=%u "
           "heap8Before=%u heap8After=%u "
           "largest8=%u timer=OFF dacPad=%s file=CLOSED\n",
           reason,path?path:"none",(unsigned)playedFrames,
           (unsigned)loops,(unsigned)underruns,(unsigned)maxGapCycles,
           (unsigned)gapsOver90us,(unsigned)maxIsrCycles,
           (unsigned)recoveryStarts,(unsigned)maxSilentStreak,
           (unsigned)reads,(unsigned)maxReadUs,
           (unsigned)pumpCalls,(unsigned)pumpBlockReads,
           (unsigned)slowReadCount,(unsigned)catchUpBursts,
           (unsigned)maxMusicPublishGapMs,(unsigned)publishGapsOver500Ms,
           (unsigned)heapBefore,
           (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
           (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
           dacEnabled?"ON":"OFF");
    EspNativeAudioIntentStats audit={};
    EspNativeAudioIntent_getStats(&audit);
    printf("[AUDIOINTENT] AUDIT reason=%s queueOverflow=%u "
           "consumerCursorGap=%u audibleSfxDropped=%u "
           "consumed=%u handoffDiscarded=%u pending=%u "
           "sfxPlayedTrack=%u sfxRejectedTrack=%u\n",
           reason,(unsigned)audit.queueOverflow,
           (unsigned)audit.consumerCursorGap,
           (unsigned)audit.audibleSfxDropped,
           (unsigned)audit.consumed,(unsigned)audit.handoffDiscarded,
           (unsigned)audit.pending,(unsigned)sfxPlayedCount,
           (unsigned)sfxRejectedCount);
    if (activePcm16) printf("[PCM16] FINAL bytes=%llu readUs=%llu produceUs=%llu refills=%u maxProduceUs=%u consumed=%u gainPct=175 clipped=%u produced=%u\n",
        (unsigned long long)pcm16Bytes,(unsigned long long)pcm16ReadUs,
        (unsigned long long)pcm16ProduceUs,(unsigned)pcm16Refills,
        (unsigned)pcm16MaxProduceUs,(unsigned)ringConsumed,(unsigned)pcm16Clipped,(unsigned)producedFrames);
    if(wasRuntime)printf("[PDM-CORE0] CLEAN heapBefore=%u heapAfter=%u task=JOINED pin=RELEASED file=CLOSED gate=OFF\n",
        (unsigned)heapBefore,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(wasPdm)printf("[PDM-GAME] CLEAN heapBefore=%u heapAfter=%u driver=%s pin=%s file=CLOSED\n",
        (unsigned)heapBefore,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        runtimeParkedQueue?"ON":"OFF",runtimeParkedQueue?"RETAINED":"DETACHED");
#endif
    activePcm16=false;
    activeSfxOnly=false;
}
/* A single compressed block per main-loop iteration, <=1024 bytes.
 * One decoding operation yields at most 2041 DAC samples. The renderer,
 * PAK owner and SD music File all live on the SAME task. */
static bool refillNativePcm16() {
    const uint32_t start=__atomic_load_n(&wr,__ATOMIC_RELAXED);
    const uint32_t reader=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t q=start-reader;
    if (!ring || !fileOpen || q>kRingCapacity || producedInLoop>wav.sampleFrames) {
        failure="pcm16_owner_bounds";return false;
    }
    if (kRingCapacity-q<kMaxBlockSamples) return true;
    if (producedInLoop==wav.sampleFrames) {
        if (activeMenuTrack) return true;
        if (!musicFile.seek(wav.dataOffset)) {failure="pcm16_rewind";return false;}
        producedInLoop=0U;blocksRead=0U;++loops;
    }
    const uint32_t available=wav.sampleFrames-producedInLoop;
    const uint32_t samples=available<kPcm16RefillFrames?available:kPcm16RefillFrames;
    const uint8_t masterVolume=EspNativeAudioIntent_musicVolumePercent();
    if (masterVolume>100U) {failure="invalid_volume";return false;}
    uint8_t volume=EspAudioTrackVolume_effectivePercent(activeGameplayTrack,masterVolume);
    const int64_t refillStart=esp_timer_get_time();
    uint32_t clipped=0U;
    for (uint32_t done=0;done<samples;) {
        const uint32_t left=samples-done;
        const uint32_t count=left<kPcm16ChunkFrames?left:kPcm16ChunkFrames;
        const int64_t readStart=esp_timer_get_time();
        const int got=musicFile.read(decoded,count*2U);
        const uint32_t elapsedUs=(uint32_t)(esp_timer_get_time()-readStart);
        ++reads;pcm16ReadUs+=elapsedUs;
        if (elapsedUs>maxReadUs) maxReadUs=elapsedUs;
        if (elapsedUs>20000U) ++slowReadCount;
        if (got!=(int)(count*2U)) {failure="pcm16_sd_short_read";return false;}
        pcm16Bytes+=count*2U;
        for (uint32_t i=0;i<count;++i) {
            const int16_t pcm=(int16_t)EspNativeMusicPcm_u16(decoded+i*2U);
            if (pcm<pcmMin) pcmMin=pcm;
            if (pcm>pcmMax) pcmMax=pcm;
            if (pcm!=0) ++pcmNonZero;
            const uint32_t frame=loops==0U && producedInLoop<4410U?producedInLoop+done+i:4410U;
            const uint8_t code=EspNativeMusicPcm_scale16(pcm,frame,volume,&clipped);
            __atomic_store_n(&ring[(start+done+i)&kRingMask],code,__ATOMIC_RELAXED);
        }
        done+=count;
    }
    // Both exact reads succeeded; only now count and publish the free window.
    pcm16Clipped+=clipped;
    for (uint32_t i=0;i<samples;++i) {
        const uint8_t code=ring[(start+i)&kRingMask];
        if (code<producedDacMin) producedDacMin=code;
        if (code>producedDacMax) producedDacMax=code;
        if (code!=128U) ++producedNonMid;
        if (producedFrames<kHashFrames)
            publishedPrefixFnv=(publishedPrefixFnv^code)*16777619U;
        ++producedFrames;
    }
    __atomic_store_n(&wr,start+samples,__ATOMIC_RELEASE);
    producedInLoop+=samples;++blocksRead;
    const uint32_t cost=(uint32_t)(esp_timer_get_time()-refillStart);
    pcm16ProduceUs+=cost;++pcm16Refills;
    if(cost>pcm16MaxProduceUs) pcm16MaxProduceUs=cost;
    if (phase==kPlay) {
        const uint32_t now=millis();
        if (lastMusicPublishMs!=0U) {
            const uint32_t gap=now-lastMusicPublishMs;
            if (gap>maxMusicPublishGapMs) maxMusicPublishGapMs=gap;
            if (gap>500U) ++publishGapsOver500Ms;
        }
        lastMusicPublishMs=now;
    }
    return true;
}
static bool refill() {
    if (activePcm16 && !activeSfxOnly) return refillNativePcm16();
    const uint32_t q=queued();
    if (q>kRingCapacity) { failure="ring_bounds";return false; }
    uint32_t samples;
    if (activeSfxOnly) {
        if (kRingCapacity-q<kMaxBlockSamples) return true;
        samples=kMaxBlockSamples;
        memset(decoded,128,samples);
        pcmMin=0; pcmMax=0;
    } else {
    if (!fileOpen) { failure="music_source_closed";return false; }
    if (kRingCapacity-q<wav.samplesPerBlock) return true;
    if (producedInLoop==wav.sampleFrames) {
        /* Title has a finite end. Other music keeps its original loop. */
        if (activeMenuTrack) return true;
        if (!musicFile.seek(wav.dataOffset)) {
            failure="rewind_failed";return false;
        }
        blocksRead=0U;
        producedInLoop=0U;
        ++loops;
    }
    const uint32_t maxBlocks=wav.dataBytes/wav.blockAlign;
    if (blocksRead>=maxBlocks) {
        failure="fact_data_mismatch";return false;
    }
    const int64_t beginUs=esp_timer_get_time();
    const int got=musicFile.read(raw,wav.blockAlign);
    const int64_t elapsedUs=esp_timer_get_time()-beginUs;
    if (elapsedUs>(int64_t)maxReadUs) maxReadUs=(uint32_t)elapsedUs;
    if (elapsedUs>20000LL) ++slowReadCount;
    ++reads;
    if (got!=(int)wav.blockAlign) {
        failure="sd_short_read";return false;
    }
    const uint32_t available=wav.sampleFrames-producedInLoop;
    samples=available<wav.samplesPerBlock?
                           available:wav.samplesPerBlock;
    const uint32_t fadeFrame=(loops==0U)?producedInLoop:4410U;
    EspEntranceAdpcmDecodeStats stats={};
    const uint16_t gainDiv=activeGainDiv();
    if (!EspEntranceAdpcm_decodeBlockObservedGain(raw,wav.blockAlign,
        wav.samplesPerBlock,decoded,kMaxBlockSamples,fadeFrame,
        gainDiv,&stats)) {
        failure="adpcm_decode";return false;
    }
    if (stats.minPcm<pcmMin) pcmMin=stats.minPcm;
    if (stats.maxPcm>pcmMax) pcmMax=stats.maxPcm;
    pcmNonZero+=stats.nonZeroPcm;
    gainLimited+=stats.gainLimited;
    if (blocksRead==0U && loops==0U) {
        printf("[ENTRANCEMUSIC] BLOCK0 predictor=%d stepIndex=%u "
               "pcm16MinMax=%d..%d dacFirst=%u dacLast=%u "
               "softKneeFrames=%u gainDiv=%u peakCodes=112 track=%s\n",
               (int)(int16_t)EspEntranceAdpcm_u16(raw),
               (unsigned)raw[2],(int)stats.minPcm,(int)stats.maxPcm,
               (unsigned)decoded[0],(unsigned)decoded[samples-1U],
               (unsigned)stats.gainLimited,(unsigned)gainDiv,
               activeTrackName());
    }
    }
    const uint32_t start=__atomic_load_n(&wr,__ATOMIC_RELAXED);
    const uint8_t masterVolume=EspNativeAudioIntent_musicVolumePercent();
    if (masterVolume>100U) {failure="invalid_volume";return false;}
    /* Track trim is composited with the user's global music volume once
     * per decoded block, not in the DAC ISR. Only Junction/M_DEAD gets 85%.
     * Intro, menu and Entrance retain byte-identical DAC output. */
    uint8_t volume=EspAudioTrackVolume_effectivePercent(
        activeGameplayTrack,masterVolume);
    for (uint32_t i=0U;i<samples;i++) {
        /* Main-loop only: never run volume scaling in the 22050Hz ISR. */
        const int32_t diff=(int32_t)decoded[i]-128;
        const uint8_t code=(uint8_t)(128+(diff*(int32_t)volume)/100);
        __atomic_store_n(&ring[(start+i)&kRingMask],code,__ATOMIC_RELAXED);
        if (code<producedDacMin) producedDacMin=code;
        if (code>producedDacMax) producedDacMax=code;
        if (code!=128U) ++producedNonMid;
        if (producedFrames<kHashFrames)
            publishedPrefixFnv=(publishedPrefixFnv^code)*16777619U;
        ++producedFrames;
    }
    __atomic_store_n(&wr,start+samples,__ATOMIC_RELEASE);
    if (phase==kPlay) {
        const uint32_t publishedAtMs=millis();
        if (lastMusicPublishMs!=0U) {
            const uint32_t gapMs=publishedAtMs-lastMusicPublishMs;
            if (gapMs>maxMusicPublishGapMs) maxMusicPublishGapMs=gapMs;
            if (gapMs>500U) ++publishGapsOver500Ms;
        }
        lastMusicPublishMs=publishedAtMs;
    }
    if (!activeSfxOnly) {
        producedInLoop+=samples;
        ++blocksRead;
    }
    return true;
}
/* SFX-P1: emit one actual original short PCM effect immediately after its
 * native gameplay intent. All reads happen here in the producer task, when
 * gameplay has closed its PAK lease. The 16KiB ring is shared with music:
 * overlay at rd+1024 (~46ms), NOT at wr (+~740ms latency).
 * Fail closed when the entire short SFX cannot fit ahead of the reader.
 * More SFX codecs, long effects, overlap, priorities and STOP_ALL belong to
 * later milestones, not this first real audible test. */
/* P2: Fire Ext WAV 5045, pure PCM16 PAK flash. Allocate nothing.
 * A short slice is mixed only into the future writer-published DAC bytes.
 * The main loop continues until all 17640 samples have been mixed. */
static void mixFireSfx() {
    if (!fireSfx.active || EspAssetPack_isOpen()) return;
    const uint32_t reader=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t writer=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
    const uint32_t at=fireSfx.start+fireSfx.next;
    const uint32_t available=(int32_t)(writer-at)>0?writer-at:0U;
    const uint32_t remain=fireSfx.output-fireSfx.next;
    const uint32_t budget=available<remain?available:remain;
    if ((int32_t)(at-reader)<(int32_t)kSfxMinLead) {
        fireSfx.active=false;
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP2] PARTIAL id=5045 reason=reader-caught-up totalMixed=%u\n",
               (unsigned)fireSfx.next);
        return;
    }
    if (budget==0U) return;
    if (!EspAssetPack_isMapFlashActive() ||
        !EspAssetPack_isResident() ||
        !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        fireSfx.active=false;
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP2] PARTIAL id=5045 reason=pak-unavailable totalMixed=%u\n",
               (unsigned)fireSfx.next);
        return;
    }
    uint8_t chunk[kSfxReadBytes];
    uint32_t cachedStart=UINT32_MAX,cachedFrames=0U,done=0U,reads=0U;
    const int64_t begun=esp_timer_get_time();
    const char* failure=nullptr;
    for (uint32_t i=0U;i<budget;i++) {
        if ((i&63U)==0U &&
            (int32_t)((fireSfx.start+fireSfx.next+i)-
                __atomic_load_n(&rd,__ATOMIC_ACQUIRE))<
                (int32_t)kSfxMinLead) {
            failure="reader-caught-up";break;
        }
        if (fireSfx.srcIndex>=6400U) {
            failure="source-bounds";break;
        }
        if (cachedStart==UINT32_MAX ||
            fireSfx.srcIndex<cachedStart ||
            fireSfx.srcIndex>=cachedStart+cachedFrames) {
            cachedStart=fireSfx.srcIndex;
            const uint32_t left=6400U-fireSfx.srcIndex;
            cachedFrames=left<(kSfxReadBytes/2U)?
                left:(kSfxReadBytes/2U);
            if (!EspAssetPack_readRange(&fireSfx.entry,
                    44U+fireSfx.srcIndex*2U,
                    chunk,cachedFrames*2U)) {
                failure="flash-read";break;
            }
            ++reads;
            if ((int32_t)((fireSfx.start+fireSfx.next+i)-
                    __atomic_load_n(&rd,__ATOMIC_ACQUIRE))<
                    (int32_t)kSfxMinLead) {
                failure="reader-caught-up";break;
            }
        }
        const int16_t pcm=EspNativeSfxPcm_le16(
            chunk+(fireSfx.srcIndex-cachedStart)*2U);
        const uint32_t slot=(fireSfx.start+fireSfx.next+i)&kRingMask;
        const int32_t unclamped=EspNativeSfxPcm_unclampedCode(
            __atomic_load_n(&ring[slot],__ATOMIC_RELAXED),pcm,5045U);
        if (unclamped<16) ++fireSfx.clippedLow;
        else if (unclamped>240) ++fireSfx.clippedHigh;
        __atomic_store_n(&ring[slot],EspNativeSfxPcm_mixGain(
            __atomic_load_n(&ring[slot],__ATOMIC_RELAXED),pcm,5045U),__ATOMIC_RELAXED);
        ++done;
        fireSfx.srcPhase+=8000U;
        if (fireSfx.srcPhase>=kRate) {
            fireSfx.srcPhase-=kRate;
            ++fireSfx.srcIndex;
        }
    }
    EspAssetPack_close();
    fireSfx.next+=done;
    fireSfx.readCount+=reads;
    const bool complete=failure==nullptr && fireSfx.next==fireSfx.output;
    if (complete) {
        fireSfx.active=false;
        ++sfxPlayedCount;
    } else if (failure!=nullptr) {
        fireSfx.active=false;
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
    }
    printf("[SFXP2] %s id=5045 format=PCM16-mono-8000 "
           "outputFrames=%u mixed=%u totalMixed=%u gainDiv=%u "
           "readCalls=%u mixUs=%lld musicRing=shared heapAlloc=0%s%s\n",
           failure!=nullptr?"PARTIAL":complete?"MIX":"CHUNK",
           (unsigned)fireSfx.output,(unsigned)done,
           (unsigned)fireSfx.next,
           (unsigned)EspNativeSfxPcm_gainDiv(5045U),
           (unsigned)fireSfx.readCount,
           (long long)(esp_timer_get_time()-begun),
           failure!=nullptr?" reason=":"",
           failure!=nullptr?failure:"");
    if (complete || failure!=nullptr) {
        printf("[SFXGAIN] id=5045 mixed=%u clippedLow=%u "
               "clippedHigh=%u limits=16..240 source=producer-precise\n",
               (unsigned)fireSfx.next,(unsigned)fireSfx.clippedLow,
               (unsigned)fireSfx.clippedHigh);
    }
}
static void startFireSfx(uint32_t reader,uint32_t writer) {
    if (writer-reader>kRingCapacity ||
        writer-reader<kSfxLeadFrames+kSfxMinLead ||
        !EspAssetPack_isMapFlashActive() ||
        !EspAssetPack_isResident() ||
        !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP2] DROP id=5045 reason=pak-or-ring-not-ready\n");
        return;
    }
    EspAssetPackEntry entry={};
    EspNativeSfxWavInfo meta={};
    uint8_t header[512];
    bool valid=EspAssetPack_findEntry("5045.wav",&entry)!=0 &&
               (entry.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)==0U &&
               entry.size>=44U;
    if (valid) {
        const uint32_t count=entry.size<sizeof(header)?
                             entry.size:(uint32_t)sizeof(header);
        valid=EspAssetPack_readRange(&entry,0U,header,count)!=0 &&
              EspNativeSfxWav_probe(header,count,entry.size,&meta)==
                  ESP_NATIVE_SFX_WAV_PCM &&
              meta.formatTag==1U && meta.channels==1U &&
              meta.sampleRate==8000U && meta.bitsPerSample==16U &&
              meta.blockAlign==2U && meta.dataOffset==44U &&
              meta.sampleFrames==6400U && meta.dataBytes==12800U &&
              EspNativeSfxPcm_outputFrames(meta.sampleFrames,kRate)==17640U;
    }
    if (valid) {
        fireSfx.entry=entry;
        fireSfx.start=reader+kSfxLeadFrames;
        fireSfx.output=17640U;
        fireSfx.next=0U;
        fireSfx.srcIndex=0U;
        fireSfx.srcPhase=0U;
        fireSfx.readCount=0U;
        fireSfx.clippedLow=0U;
        fireSfx.clippedHigh=0U;
        fireSfx.active=true;
        sfxBusyUntil=fireSfx.start+fireSfx.output;
    } else {
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP2] DROP id=5045 reason=invalid-original-pcm\n");
    }
    EspAssetPack_close();
}

/* Generic original monster/player effects: three independent PCM16 voices.
 * All 92 original PAK WAV IDs use the same validated 8k->22050 converter.
 * Long SFX stream in <=1024 published samples at a time, no heap/ISR I/O. */
static bool startGenericSfx(uint16_t id) {
    if (id<5042U || id>5138U || !EspAssetPack_isMapFlashActive() ||
        !EspAssetPack_isResident() || EspAssetPack_isOpen()) return false;
    GenericSfxVoice* v=nullptr;
    for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
        if (!genericSfx[i].active) { v=&genericSfx[i];break; }
    if (v==nullptr) {
        printf("[SFXGEN] DROP id=%u reason=three-voices-busy\n",(unsigned)id);
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();return false;
    }
    const uint32_t rdNow=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t wrNow=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
    if (wrNow-rdNow>kRingCapacity ||
        wrNow-rdNow<kSfxLeadFrames+kSfxMinLead) {
        printf("[SFXGEN] DROP id=%u reason=ring-not-ready queued=%u\n",
               (unsigned)id,(unsigned)(wrNow-rdNow));
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();return false;
    }
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();return false;
    }
    char filename[16];
    (void)snprintf(filename,sizeof(filename),"%04u.wav",(unsigned)id);
    EspAssetPackEntry entry={};
    EspNativeSfxWavInfo meta={};
    uint8_t header[512];
    bool valid=EspAssetPack_findEntry(filename,&entry)!=0 &&
               (entry.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)==0U &&
               entry.size>=44U;
    if (valid) {
        const uint32_t bytes=entry.size<sizeof(header)?
                             entry.size:(uint32_t)sizeof(header);
        valid=EspAssetPack_readRange(&entry,0U,header,bytes)!=0 &&
              EspNativeSfxWav_probe(header,bytes,entry.size,&meta)==
                  ESP_NATIVE_SFX_WAV_PCM &&
              meta.formatTag==1U && meta.channels==1U &&
              meta.sampleRate==8000U && meta.bitsPerSample==16U &&
              meta.blockAlign==2U && meta.dataOffset>=44U &&
              meta.dataBytes==meta.sampleFrames*2U;
    }
    EspAssetPack_close();
    const uint32_t output=valid?
        EspNativeSfxPcm_outputFrames(meta.sampleFrames,kRate):0U;
    if (!valid || output==0U) {
        printf("[SFXGEN] DROP id=%u reason=invalid-original-pcm\n",
               (unsigned)id);
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();return false;
    }
    *v=GenericSfxVoice{};
    v->entry=entry;
    v->start=rdNow+kSfxLeadFrames;
    v->sourceFrames=meta.sampleFrames;
    v->dataOffset=meta.dataOffset;
    v->output=output;
    v->id=id;
    v->active=true;
    printf("[SFXGEN] START id=%u sourceFrames=%u outputFrames=%u "
           "voice=%u ring=shared heapAlloc=0 verified-flash=yes\n",
           (unsigned)id,(unsigned)v->sourceFrames,(unsigned)v->output,
           (unsigned)(v-genericSfx));
    return true;
}

static void mixGenericSfx(GenericSfxVoice* v) {
    if (v==nullptr || !v->active || EspAssetPack_isOpen()) return;
    const uint32_t rdNow=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t wrNow=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
    const uint32_t first=v->start+v->next;
    if ((int32_t)(first-rdNow)<(int32_t)kSfxMinLead) {
        printf("[SFXGEN] DROP id=%u reason=reader-caught-up mixed=%u/%u\n",
               (unsigned)v->id,(unsigned)v->next,(unsigned)v->output);
        v->active=false;++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();return;
    }
    /* AUDIO #382: consume the entire ALREADY-published future window.
     * The former 8192-frame slice stranded ready samples over long turns.
     * Existing per-64-frame live reader guard below still fails closed. */
    const uint32_t n=EspNativeSfxPcm_publishedSpan(
        first,wrNow,v->output-v->next,kRingCapacity);
    if (n==0U) return;
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return;
    uint8_t scratch[kSfxReadBytes];
    uint32_t cachedIndex=UINT32_MAX, cachedFrames=0U,done=0U;
    const char* failed=nullptr;
    for (;done<n;++done) {
        if ((done&63U)==0U &&
            (int32_t)((first+done)-
                __atomic_load_n(&rd,__ATOMIC_ACQUIRE))<
                    (int32_t)kSfxMinLead) {
            failed="reader-caught-up";break;
        }
        if (v->sourceIndex>=v->sourceFrames) {
            failed="source-bounds";break;
        }
        if (cachedIndex==UINT32_MAX ||
            v->sourceIndex<cachedIndex ||
            v->sourceIndex>=cachedIndex+cachedFrames) {
            cachedIndex=v->sourceIndex;
            const uint32_t left=v->sourceFrames-cachedIndex;
            cachedFrames=left<kSfxReadBytes/2U?left:kSfxReadBytes/2U;
            if (!EspAssetPack_readRange(&v->entry,
                    v->dataOffset+cachedIndex*2U,
                    scratch,cachedFrames*2U)) {
                failed="flash-read";break;
            }
            ++v->reads;
            if ((int32_t)((first+done)-
                    __atomic_load_n(&rd,__ATOMIC_ACQUIRE))<
                    (int32_t)kSfxMinLead) {
                failed="reader-caught-up";break;
            }
        }
        const int16_t pcm=EspNativeSfxPcm_le16(
            scratch+(v->sourceIndex-cachedIndex)*2U);
        const uint32_t slot=(first+done)&kRingMask;
        __atomic_store_n(&ring[slot],EspNativeSfxPcm_mixGain(
            __atomic_load_n(&ring[slot],__ATOMIC_RELAXED),pcm,v->id),__ATOMIC_RELAXED);
        v->phase+=8000U;
        if (v->phase>=kRate) {
            v->phase-=kRate;
            ++v->sourceIndex;
        }
    }
    EspAssetPack_close();
    v->next+=done;
    if (failed!=nullptr) {
        printf("[SFXGEN] DROP id=%u reason=%s mixed=%u/%u\n",
               (unsigned)v->id,failed,(unsigned)v->next,
               (unsigned)v->output);
        v->active=false;++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
    } else if (v->next==v->output) {
        printf("[SFXGEN] END id=%u outputFrames=%u reads=%u "
               "timer=unchanged heapAlloc=0\n",
               (unsigned)v->id,(unsigned)v->next,(unsigned)v->reads);
        v->active=false;++sfxPlayedCount;
    }
}

static void mixPendingSfxOne() {
    if (phase!=kPlay || ring==nullptr) return;
    if (fireSfx.active) mixFireSfx();
    for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
        if (genericSfx[i].active) mixGenericSfx(&genericSfx[i]);
    EspNativeAudioIntent next={};
    if (!EspNativeAudioIntent_nextAfter(sfxSeenSequence,&next)) return;
    const EspNativeAudioIntent* intent=&next;
    const uint16_t id=intent->resourceId;
    if ((intent->flags&ESP_NATIVE_AUDIO_STOP_ALL_FLAG)!=0U) {
        EspNativeAudioIntent_noteConsumerGap(sfxSeenSequence,intent->sequence);
        sfxSeenSequence=intent->sequence;
        EspNativeAudioIntent_acknowledgeThrough(sfxSeenSequence);
        fireSfx.active=false;
        for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
            genericSfx[i].active=false;
        if (activeSfxOnly) {
            /* No music to preserve. Clear only future published samples,
             * outside the ISR lead guard; never rewrite consumed slots. */
            const uint32_t reader=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
            const uint32_t writer=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
            if (writer-reader<=kRingCapacity) {
                for (uint32_t at=reader+kSfxLeadFrames;
                     (int32_t)(writer-at)>0; ++at) {
                    const uint32_t live=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
                    if ((int32_t)(at-live)<(int32_t)kSfxLeadFrames) continue;
                    __atomic_store_n(&ring[at&kRingMask],128U,__ATOMIC_RELAXED);
                }
            }
            sfxBusyUntil=reader+kSfxLeadFrames;
        }
        return;
    }
    if (id!=5045U && id!=5046U && id!=5060U && id!=5057U) {
        if (EspAssetPack_isOpen()) return;
        EspNativeAudioIntent_noteConsumerGap(sfxSeenSequence,intent->sequence);
        sfxSeenSequence=intent->sequence;
        EspNativeAudioIntent_acknowledgeThrough(sfxSeenSequence);
        if (startGenericSfx(id))
            for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
                if (genericSfx[i].active) mixGenericSfx(&genericSfx[i]);
        return;
    }
    if (EspAssetPack_isOpen()) {
        if (sfxDeferredSequence!=intent->sequence) {
            sfxDeferredSequence=intent->sequence;
            printf("[SFXP2] DEFER id=%u reason=pack-lease-open\n",
                   (unsigned)id);
        }
        return;
    }
    sfxDeferredSequence=0U;
    EspNativeAudioIntent_noteConsumerGap(sfxSeenSequence,intent->sequence);
    sfxSeenSequence=intent->sequence;
    EspNativeAudioIntent_acknowledgeThrough(sfxSeenSequence);
    const uint32_t reader=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t writer=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
    if (id==5045U) {
        if (fireSfx.active || (int32_t)(sfxBusyUntil-reader)>0) {
            /* Previously this rejected back-to-back effects outright. */
            if (startGenericSfx(id))
                for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
                    if (genericSfx[i].active && genericSfx[i].id==id)
                        mixGenericSfx(&genericSfx[i]);
        } else {
            startFireSfx(reader,writer);
            mixFireSfx();
        }
        return;
    }
    if (fireSfx.active || (int32_t)(sfxBusyUntil-reader)>0) {
        /* Use the common progressive voice instead of losing a pistol/pickup
         * sound while the previous one-shot still occupies the music ring. */
        if (startGenericSfx(id))
            for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
                if (genericSfx[i].active && genericSfx[i].id==id)
                    mixGenericSfx(&genericSfx[i]);
        return;
    }
    if (writer-reader>kRingCapacity || !EspAssetPack_isMapFlashActive() ||
        !EspAssetPack_isResident() || EspAssetPack_isOpen()) {
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP1] DROP id=%u reason=pack-lease-or-ring-not-ready\n",
               (unsigned)id);
        return;
    }
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP1] DROP id=%u reason=pak-open-failed\n",(unsigned)id);
        return;
    }
    char filename[16];
    (void)snprintf(filename,sizeof(filename),"%04u.wav",(unsigned)id);
    EspAssetPackEntry entry={};
    EspNativeSfxWavInfo meta={};
    uint8_t header[512];
    bool valid=EspAssetPack_findEntry(filename,&entry)!=0 &&
               (entry.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)==0U &&
               entry.size>=44U;
    if (valid) {
        const uint32_t count=entry.size<sizeof(header)?
                             entry.size:(uint32_t)sizeof(header);
        valid=EspAssetPack_readRange(&entry,0U,header,count)!=0 &&
              EspNativeSfxWav_probe(header,count,entry.size,&meta)==
                  ESP_NATIVE_SFX_WAV_PCM &&
              meta.formatTag==1U && meta.channels==1U &&
              meta.sampleRate==8000U && meta.bitsPerSample==16U &&
              meta.blockAlign==2U && meta.dataOffset==44U &&
              meta.dataBytes==meta.sampleFrames*2U;
    }
    const uint32_t output=valid?
        EspNativeSfxPcm_outputFrames(meta.sampleFrames,kRate):0U;
    if (!valid || output==0U ||
        output+kSfxLeadFrames>kRingCapacity ||
        writer-reader<output+kSfxLeadFrames) {
        EspAssetPack_close();
        /* The music ring is often only 11-12k queued after a drawn frame;
         * 5046 needs 12490 frames including guard. This was the repeated
         * real-CYD 'not-entirely-buffered' pistol loss. Progressive voice
         * is already committed and streams the same original PCM in place. */
        if (valid && output!=0U && startGenericSfx(id)) {
            printf("[SFXP1] STREAM-FALLBACK id=%u queued=%u required=%u "
                   "reason=not-entirely-buffered loss=no\n",
                   (unsigned)id,(unsigned)(writer-reader),
                   (unsigned)(output+kSfxLeadFrames));
            for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
                if (genericSfx[i].active && genericSfx[i].id==id)
                    mixGenericSfx(&genericSfx[i]);
            return;
        }
        ++sfxRejectedCount; EspNativeAudioIntent_notePlaybackDrop();
        printf("[SFXP1] DROP id=%u reason=%s sourceFrames=%u "
               "outputFrames=%u queued=%u\n",
               (unsigned)id,valid?"progressive-unavailable":"invalid-pcm16",
               (unsigned)meta.sampleFrames,(unsigned)output,
               (unsigned)(writer-reader));
        return;
    }
    const uint32_t start=reader+kSfxLeadFrames;
    uint8_t chunk[kSfxReadBytes];
    uint32_t cachedStart=UINT32_MAX;
    uint32_t cachedFrames=0U;
    uint32_t srcIndex=0U;
    uint32_t srcPhase=0U;
    uint32_t mixed=0U;
    uint32_t cacheReads=0U;
    uint32_t clippedLow=0U,clippedHigh=0U;
    int16_t srcMin=32767,srcMax=-32768;
    const int64_t begun=esp_timer_get_time();
    const char* failed=nullptr;
    for (uint32_t i=0U;i<output;i++) {
        /* ISR only reads increasing absolute indices. Keep ahead of it
         * while the main task visits flash; never write a live DAC byte. */
        if ((i&63U)==0U) {
            const uint32_t liveRead=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
            if ((int32_t)((start+i)-liveRead)<(int32_t)kSfxMinLead) {
                failed="reader-caught-up";
                break;
            }
        }
        if (srcIndex>=meta.sampleFrames) {
            failed="source-bounds";
            break;
        }
        if (cachedStart==UINT32_MAX ||
            srcIndex<cachedStart ||
            srcIndex>=cachedStart+cachedFrames) {
            cachedStart=srcIndex;
            const uint32_t left=meta.sampleFrames-srcIndex;
            cachedFrames=left<(kSfxReadBytes/2U)?
                         left:(kSfxReadBytes/2U);
            if (!EspAssetPack_readRange(&entry,
                    meta.dataOffset+srcIndex*2U,
                    chunk,cachedFrames*2U)) {
                failed="flash-range-read";
                break;
            }
            ++cacheReads;
            if ((int32_t)((start+i)-
                    __atomic_load_n(&rd,__ATOMIC_ACQUIRE))<
                    (int32_t)kSfxMinLead) {
                failed="reader-caught-up";break;
            }
        }
        const int16_t pcm=EspNativeSfxPcm_le16(
            chunk+(srcIndex-cachedStart)*2U);
        if (pcm<srcMin) srcMin=pcm;
        if (pcm>srcMax) srcMax=pcm;
        const uint32_t slot=(start+i)&kRingMask;
        const int32_t unclamped=EspNativeSfxPcm_unclampedCode(
            __atomic_load_n(&ring[slot],__ATOMIC_RELAXED),pcm,id);
        if (unclamped<16) ++clippedLow;
        else if (unclamped>240) ++clippedHigh;
        __atomic_store_n(&ring[slot],EspNativeSfxPcm_mixGain(
            __atomic_load_n(&ring[slot],__ATOMIC_RELAXED),pcm,id),__ATOMIC_RELAXED);
        ++mixed;
        srcPhase+=8000U;
        if (srcPhase>=kRate) {
            srcPhase-=kRate;
            ++srcIndex;
        }
    }
    EspAssetPack_close();
    if (mixed!=0U) sfxBusyUntil=start+mixed;
    if (failed!=nullptr || mixed!=output) {
        ++sfxRejectedCount;
        EspNativeAudioIntent_notePlaybackDrop();
    } else {
        ++sfxPlayedCount;
    }
    printf("[SFXP1] %s id=%u name=%s source=verified-flash-pak "
           "format=PCM16-mono-8000 sampleFrames=%u outputFrames=%u "
           "mixed=%u leadFrames=%u reads=%u pcmMinMax=%d..%d "
           "mixUs=%lld channel=1 heapAlloc=0 musicRing=shared "
           "dacTimer=unchanged totalPlayed=%u rejected=%u%s%s\n",
           failed!=nullptr||mixed!=output?"PARTIAL":"MIX",
           (unsigned)id,filename,(unsigned)meta.sampleFrames,
           (unsigned)output,(unsigned)mixed,(unsigned)kSfxLeadFrames,
           (unsigned)cacheReads,(int)srcMin,(int)srcMax,
           (long long)(esp_timer_get_time()-begun),
           (unsigned)sfxPlayedCount,(unsigned)sfxRejectedCount,
           failed!=nullptr?" reason=":"",failed!=nullptr?failed:"");
    printf("[SFXGAIN] id=%u mixed=%u clippedLow=%u "
           "clippedHigh=%u limits=16..240 source=producer-precise\n",
           (unsigned)id,(unsigned)mixed,(unsigned)clippedLow,
           (unsigned)clippedHigh);
}

/* Consume a bounded batch of same-turn sound events: gunfire and a pain/death
 * cry are produced together after the committed impact, before the monster's
 * reply animation. The former one-intent-per-loop path delayed pain by one or
 * more rendered frames. No extra ISR work, SD thread or gameplay RNG. */
static void mixPendingSfx() {
    if (phase!=kPlay || ring==nullptr) return;
    for (uint8_t i=0U;i<4U;++i) {
        const uint32_t before=sfxSeenSequence;
        mixPendingSfxOne();
        if (sfxSeenSequence==before) break; /* pack lease / empty FIFO */
    }
}

static bool startClock() {
    timer_config_t cfg={};
    cfg.divider=kTimerDiv;
    cfg.counter_dir=TIMER_COUNT_UP;
    cfg.counter_en=TIMER_PAUSE;
    cfg.alarm_en=TIMER_ALARM_EN;
    cfg.auto_reload=TIMER_AUTORELOAD_EN;
    cfg.intr_type=TIMER_INTR_LEVEL;
    if (timer_init(kGroup,kTimer,&cfg)!=ESP_OK) {
        failure="timer_init";return false;
    }
    timerInit=true;
    if (timer_set_counter_value(kGroup,kTimer,0ULL)!=ESP_OK ||
        timer_set_alarm_value(kGroup,kTimer,kTimerAlarm)!=ESP_OK ||
        timer_enable_intr(kGroup,kTimer)!=ESP_OK) {
        failure="timer_config";return false;
    }
    irqClockCore=-1;
    irqPlayCore=-1;
    irqBodyCycles=0U;
    __atomic_store_n(&clockTicks,0U,__ATOMIC_RELAXED);
    if (!p7DacInstall()) {
        failure="timer_callback";return false;
    }
    __atomic_store_n(&phase,(uint32_t)kClock,__ATOMIC_RELEASE);
    clockStartUs=esp_timer_get_time();
    if (timer_start(kGroup,kTimer)!=ESP_OK) {
        failure="clock_start";return false;
    }
    printf("[ENTRANCEMUSIC] PREFLIGHT timer=TG1T1 dacStream=OFF dacPad=%s "
           "targetHz=22050 clockDiv=2 alarm=1814 ringQueued=%u "
           "guard=20900..23200\n",dacEnabled?"ON":"OFF",
           (unsigned)queued());
    return true;
}
static bool startPlaying() {
    /* First DAC tick consumes the already-primed SD music directly. */
    if (dac_output_enable(DAC_CHANNEL_2)!=ESP_OK) {
        failure="dac_enable";return false;
    }
    dacEnabled=true;
    if (dac_output_voltage(DAC_CHANNEL_2,128U)!=ESP_OK ||
        timer_set_counter_value(kGroup,kTimer,0ULL)!=ESP_OK) {
        failure="dac_midpoint";return false;
    }
    playedFrames=0U;
    underruns=0U;
    recoveryStarts=0U;
    recovering=0U;
    silentStreak=0U;
    maxSilentStreak=0U;
    ringConsumed=0U;
    consumedMin=255U;
    consumedMax=0U;
    consumedNonMid=0U;
    consumedOver8=0U;
    consumedOver16=0U;
    consumedPrefixFnv=kFnvBasis;
    dacWrittenMin=255U;
    dacWrittenMax=0U;
    firstSignalReported=false;
    prevCycle=0U;
    maxGapCycles=0U;
    gapsOver90us=0U;
    maxIsrCycles=0U;
    __atomic_store_n(&phase,(uint32_t)kPlay,__ATOMIC_RELEASE);
    lastMusicPublishMs=0U; /* ignore 1s clock-calibration prestart gap */
    playStartMs=millis();
    nextReportMs=playStartMs+10000U;
    lastFrameAtMs=playStartMs;
    lastFrameSeen=0U;
    if (timer_start(kGroup,kTimer)!=ESP_OK) {
        failure="timer_play";return false;
    }
    if (activeSfxOnly) {
        printf("[SFXONLY] PLAY track=none requested=%s source=midpoint-ring file=CLOSED "
               "ring=%u primed=%u backend=timer-DAC2 irq=%d heap8=%u\n",
               EspAudioLoadingRoute_trackName(activeGameplayTrack),
               (unsigned)kRingCapacity,(unsigned)queued(),callbackCore,
               (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
        return true;
    }
    if (activePcm16) {
        printf("[ENTRANCEMUSIC] PLAY path=%s backend=timer-DAC2 format=PCM_S16LE monoHz=22050 ring=%u primed=%u dacPeakCodes=112 quantizer=linear-rounded-clamped gainPct=175 track=%s masterVolume=%u heap8=%u largest8=%u scratchReuse=2040\n",
            path,(unsigned)kRingCapacity,(unsigned)queued(),activeTrackName(),
            (unsigned)EspNativeAudioIntent_musicVolumePercent(),
            (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
            (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
        return true;
    }
    printf("[ENTRANCEMUSIC] PLAY path=%s backend=timer-DAC2 "
           "format=IMA-ADPCM monoHz=22050 ring=%u primed=%u "
           "dacPeakCodes=112 gainDiv=%u track=%s softKneeAt=96 masterVolume=%u witness=none source=SD-ring "
           "dacEnabled=yes gpio25=untouched noI2S=yes noPSRAM=yes "
           "trackVolumePct=%u effectiveVolumePct=%u\n",
           path,(unsigned)kRingCapacity,(unsigned)queued(),
           (unsigned)activeGainDiv(),
           activeTrackName(),
           (unsigned)EspNativeAudioIntent_musicVolumePercent(),
           (unsigned)(
               EspAudioTrackVolume_trackPercent(activeGameplayTrack)),
           (unsigned)(
               EspAudioTrackVolume_effectivePercent(
                   activeGameplayTrack,EspNativeAudioIntent_musicVolumePercent())));
    return true;
}
static void begin(bool intro,bool menu,EspAudioLoadingTrack gameplayTrack) {
    attempted=true;
    activeIntroTrack=intro;
    activeMenuTrack=!intro&&menu;
    activeGameplayTrack=(!intro&&!menu) ? gameplayTrack :
                        ESP_AUDIO_LOADING_TRACK_DEFERRED;
    const bool allowSfxOnly=!intro && !menu &&
        gameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER;
    activeSfxOnly=allowSfxOnly && gameplayTrack==ESP_AUDIO_LOADING_TRACK_DEFERRED;
    activePcm16=false;
    pcm16ReadUs=pcm16ProduceUs=pcm16Bytes=0U;
    pcm16MaxProduceUs=pcm16Refills=pcm16Clipped=0U;
    failure="none";
    heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const uint32_t largest=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    if (!EspAudioMusic_heapBeforeRingOk(heapBefore,largest)) {
        // Only a resource-free preflight rejection may earn a second attempt.
        if(intermissionPrestartWindow&&gameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER)
            intermissionHeapRetry=true;
        printf("[ENTRANCEMUSIC] SILENT reason=heap_guard "
               "heap8=%u largest8=%u\n",
               (unsigned)heapBefore,(unsigned)largest);
        return;
    }
    /* One reader (or none), one ring, one DAC timer. */
    if (!activeSfxOnly) {
    const char* requested=activeIntroTrack?kIntroPrimary:
                          (activeMenuTrack?kMenuPrimary:
                           (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_DEAD
                                ? kJunctionPrimary:kPrimary));
    const char* fallback=activeIntroTrack?kIntroFallback:
                         (activeMenuTrack?kMenuFallback:
                          (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_DEAD
                                ? kJunctionFallback:kRootFallback));
    /* Sector 1 joins the existing SD/IMA producer, not a second engine.
     * Keep intro/menu/Entrance/Junction path selection byte-identical. */
    if (!activeIntroTrack && !activeMenuTrack &&
        activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M3) {
        requested=kSector1Primary;
        fallback=kSector1Fallback;
    }
    if (!activeIntroTrack && !activeMenuTrack &&
        activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) {
        requested=kInterPrimary;
        fallback=kInterFallback;
    }
    // Only the three explicitly requested gameplay/intro routes change.
    if (activeIntroTrack) {requested="/doomrpg/music/pcm/M_IN_CIT.wav";activePcm16=true;}
    else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_STALKS) {
        requested="/doomrpg/music/pcm/M_STALKS.wav";activePcm16=true;
    } else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M3) {
        requested="/doomrpg/music/pcm/M_E1M3.wav";activePcm16=true;
    } else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E2M2) {
        requested="/doomrpg/music/pcm/M_E2M2.wav";activePcm16=true;
    } else if (!activeMenuTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_E1M2) {
        requested="/doomrpg/music/pcm/M_E1M2.wav";activePcm16=true;
    }
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(cydPdmRouteMap!=0U)
#endif
    {
    // Remaining explicitly assigned music owners now have PCM16 masters.
    if (activeMenuTrack) {requested="/doomrpg/music/pcm/M_DM2TTL.wav";activePcm16=true;}
    else if (!activeIntroTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_DEAD) {
        requested="/doomrpg/music/pcm/M_DEAD.wav";activePcm16=true;
    } else if (!activeIntroTrack && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) {
        requested="/doomrpg/music/pcm/M_INTER.wav";activePcm16=true;
    }
    }
    if (bootCreditsAudio) {requested="/doomrpg/music/pcm/M_DOOM.wav";activePcm16=true;}
    if (activePcm16) fallback=requested; // no implicit cross-codec fallback
    printf("[ENTRANCEMUSIC] OPEN path=%s fallback=%s "
           "expected=%s\n",requested,fallback,activePcm16?"WAV-PCM16-mono-22050":"WAV-IMA-ADPCM-mono-22050");
    path=requested;
    musicFile=SD.open(requested,FILE_READ);
    if (!musicFile && !activePcm16) {
        path=fallback;
        musicFile=SD.open(fallback,FILE_READ);
    }
    if (!musicFile) {
        printf("[ENTRANCEMUSIC] SILENT reason=missing_file "
               "gameplay=unaffected sfxFallback=%u\n",(unsigned)allowSfxOnly);
        if (!allowSfxOnly) return;
        activeSfxOnly=true;
    } else {
    fileOpen=true;
    const uint32_t fileBytes=(uint32_t)musicFile.size();
    uint8_t header[kHeaderBytes];
    const uint32_t n=fileBytes<kHeaderBytes?fileBytes:kHeaderBytes;
    const int got=musicFile.read(header,n);
    if (activePcm16) {
        EspNativeMusicPcmWav pcm={};
        if (got!=(int)n || !EspNativeMusicPcm_parse(header,n,fileBytes,&pcm,16U) ||
            !musicFile.seek(pcm.offset)) {
            printf("[AUDIO-NATIVE] REJECT reason=invalid_pcm_wav path=%s\n",path);
            musicFile.close();fileOpen=false;
            activePcm16=false;
            if (!allowSfxOnly) return;
            activeSfxOnly=true;
        } else {
            wav.dataOffset=pcm.offset;wav.dataBytes=pcm.frames*2U;wav.sampleFrames=pcm.frames;
            wav.blockAlign=2U;wav.samplesPerBlock=kPcm16RefillFrames;
            printf("[PCM16] WAV_OK frames=%u offset=%u dataBytes=%u\n",
                (unsigned)pcm.frames,(unsigned)pcm.offset,(unsigned)wav.dataBytes);
        }
    } else
    if (got!=(int)n ||
        !EspEntranceAdpcm_parse(header,n,fileBytes,&wav) ||
        !musicFile.seek(wav.dataOffset)) {
        printf("[ENTRANCEMUSIC] SILENT reason=invalid_wav path=%s "
               "fileBytes=%u headerRead=%d "
               "expected=IMA-ADPCM-mono-22050\n",
               path,(unsigned)fileBytes,got);
        musicFile.close();
        fileOpen=false;
        if (!allowSfxOnly) return;
        activeSfxOnly=true;
    } else {
    printf("[ENTRANCEMUSIC] WAV_OK path=%s frames=%u "
           "durationMs=%u dataBytes=%u dataOffset=%u "
           "blockAlign=%u samplesPerBlock=%u\n",
           path,(unsigned)wav.sampleFrames,
           (unsigned)((uint64_t)wav.sampleFrames*1000ULL/kRate),
           (unsigned)wav.dataBytes,(unsigned)wav.dataOffset,
           (unsigned)wav.blockAlign,(unsigned)wav.samplesPerBlock);
    }
    }
    }
    if (activeSfxOnly) {
        activePcm16=false;
        printf("[SFXONLY] ROUTE requested=%s reason=%s file=CLOSED source=midpoint-ring\n",
               EspAudioLoadingRoute_trackName(activeGameplayTrack),
               gameplayTrack==ESP_AUDIO_LOADING_TRACK_DEFERRED?"unassigned":"missing-or-invalid");
        path="none";
        wav={};
    }

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(cydPdmRouteMap!=0U)
#endif
    if(activePcm16&&fileOpen) {
        // Exclusive PDM owner: no legacy ring allocation or timer preflight.
        producedInLoop=loops=reads=playedFrames=underruns=0U;
        sfxSeenSequence=EspNativeAudioIntent_count();
        EspNativeAudioIntent_discardThrough(sfxSeenSequence);
        sfxPlayedCount=sfxRejectedCount=sfxDeferredSequence=0U;
        fireSfx.active=false;for(auto& v:genericSfx)v.active=false;
        // The boot owner also uses the existing worker, without a world pin.
        const bool residentWorker=runtimeNonWorld()||
            (EspAssetPack_isResident()&&EspAssetPack_isMapFlashActive());
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if(!residentWorker||!runtimeBegin()){closeMusic("FAIL-PDM-ADMISSION");return;}
#else
        if(!(residentWorker?runtimeBegin():pdmBegin())){closeMusic("FAIL-PDM-ADMISSION");return;}
#endif
        __atomic_store_n(&phase,(uint32_t)kPlay,__ATOMIC_RELEASE);
        return;
    }
    ring=(uint8_t*)heap_caps_malloc(
        kRingCapacity,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
    const uint32_t postRingHeap8=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const uint32_t postRingLargest8=
        heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    if (!EspAudioMusic_heapAfterRingOk(ring!=nullptr,postRingHeap8,
                                      postRingLargest8)) {
        /* Keep the failure fail-closed, but expose whether the internal ring
         * allocation or the conservative post-ring reserve was rejected.
         * A restored V11 LOAD retains more memory than a fresh session. */
        printf("[ENTRANCEMUSIC] HEAP-POST-REJECT ring=%u "
               "before=%u after=%u largestBefore=%u largestAfter=%u "
               "minAfter=%u minLargest=%u\n",
               (unsigned)(ring!=nullptr),(unsigned)heapBefore,
               (unsigned)postRingHeap8,(unsigned)largest,
               (unsigned)postRingLargest8,
               (unsigned)ESP_AUDIO_MUSIC_POST_MIN_HEAP8,
               (unsigned)ESP_AUDIO_MUSIC_POST_MIN_LARGEST8);
        closeMusic("FAIL-HEAP");
        return;
    }
    __atomic_store_n(&rd,0U,__ATOMIC_RELEASE);
    __atomic_store_n(&wr,0U,__ATOMIC_RELEASE);
    blocksRead=0U;
    producedInLoop=0U;
    loops=0U;
    reads=0U;
    maxReadUs=0U;
    slowReadCount=0U;
    minBuffered=kRingCapacity;
    pcmMin=32767;
    pcmMax=-32768;
    pcmNonZero=0U;
    gainLimited=0U;
    producedDacMin=255U;
    producedDacMax=0U;
    producedNonMid=0U;
    producedFrames=0U;
    publishedPrefixFnv=kFnvBasis;
    pumpCalls=0U;
    pumpBlockReads=0U;
    catchUpBursts=0U;
    lastMusicPublishMs=0U;
    maxMusicPublishGapMs=0U;
    publishGapsOver500Ms=0U;
    sfxBusyUntil=0U;
    fireSfx.active=false;
    for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
        genericSfx[i].active=false;
    sfxSeenSequence=EspNativeAudioIntent_count();
    EspNativeAudioIntent_discardThrough(sfxSeenSequence);
    sfxDeferredSequence=0U;
    sfxPlayedCount=0U;
    sfxRejectedCount=0U;
    playedFrames=0U;
    underruns=0U;
    __atomic_store_n(&phase,(uint32_t)kPrime,__ATOMIC_RELEASE);
    printf("[ENTRANCEMUSIC] PRIMING ringBytes=%u targetFrames=%u "
           "heap8=%u largest8=%u\n",
           (unsigned)kRingCapacity,(unsigned)kPrimeFrames,
           (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
           (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
}
} // namespace

int EspEntranceMusic_startBootCredits(void) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if (bootCreditsAudio || phase!=kSilent || ring || fileOpen || timerInit ||
        EspAssetPack_isOpen() || !EspNativeAudioIntent_isSoundEnabled()) {
        printf("[CREDITSMUSIC] PRESTART ready=0 reason=owner_or_sound\n");
        return 0;
    }
    bootCreditsAudio=true;
    begin(false,true,ESP_AUDIO_LOADING_TRACK_DEFERRED);
    const int ready=(phase==kPlay && runtimeTask!=nullptr);
    if (!ready) {
        if (fileOpen || ring || timerInit || runtimeTask) closeMusic("CREDITS_ADMISSION");
        bootCreditsAudio=false;activeMenuTrack=false;attempted=false;
    }
    printf("[CREDITSMUSIC] PRESTART ready=%d path=M_DOOM.wav\n",ready);
    return ready;
#else
    return 0;
#endif
}
int EspEntranceMusic_serviceBootCredits(void) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if (bootCreditsAudio && phase==kPlay &&
        (!EspNativeAudioIntent_isSoundEnabled() || !runtimePoll(false))) {
        closeMusic("CREDITS_STREAM_STOP");
        bootCreditsAudio=false;activeMenuTrack=false;attempted=false;
    }
    return bootCreditsAudio && phase==kPlay;
#else
    return 0;
#endif
}
void EspEntranceMusic_handoffBootCredits(void) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(bootCreditsAudio&&runtimeTask&&EspNativeAudioIntent_isSoundEnabled())
        runtimeKeepOutput=true;
#endif
    EspEntranceMusic_stopBootCredits();
}
void EspEntranceMusic_releaseBootOutput(void) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(!runtimeTask&&runtimeParkedQueue){
        runtimeReleaseParked();
        EspEntranceMusic_syncIdleOutput();
    }
#endif
}
void EspEntranceMusic_stopBootCredits(void) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if (bootCreditsAudio) {
        closeMusic("CREDITS_HANDOFF");
        bootCreditsAudio=false;activeMenuTrack=false;attempted=false;
        printf("[CREDITSMUSIC] STOP worker=joined file=closed\n");
    }
#endif
}
int EspEntranceMusic_prestartMenuBeforeFirstFrame(void) {
    /* Called by boot/exit owners AFTER native MENU_MAIN model creation
     * and BEFORE the first physical title frame. One SD reader; fail closed.
     * Never defer a missed prestart to an unexpected later menu repaint. */
    if (EspAssetPack_isOpen() || Esp32IntroClock_isActive()) {
        printf("[MENUMUSIC] PRESTART ready=0 reason=owner_busy beforeMenuPresent=1\n");
        return 0;
    }
    if (phase!=kSilent || ring!=nullptr || timerInit || fileOpen)
        closeMusic("MENU_ENTRY_REPLACE_PRIOR");
    attempted=false;
    activeIntroTrack=false;
    activeMenuTrack=false;
    menuSessionLatched=true;
    if (!EspNativeAudioIntent_isSoundEnabled()) {
        attempted=true;
        printf("[MENUMUSIC] PRESTART ready=0 reason=SOUND_OFF beforeMenuPresent=1\n");
        return 0;
    }
    // Do the read-only verification BEFORE starting the SD music worker.
    // After EXIT, the world lease was released; HELP should still use flash.
    const uint32_t verifyStart=millis();
    const int flashReady=EspAssetPack_prepareMenuReadOnly();
    printf("[MENU-PAK] READONLY backing=%s elapsedMs=%u world=none writes=0\n",
        flashReady?"flash":"sd",(unsigned)(millis()-verifyStart));
    const uint32_t startMs=millis();
    while ((uint32_t)(millis()-startMs)<1800U) {
        EspEntranceMusic_service(false,true);
        if (phase==kPlay) break;
        if (phase==kSilent && attempted) break;
        delay(1);
    }
    const int ready=(phase==kPlay && activeMenuTrack) ? 1 : 0;
    EspEntranceMusic_releaseBootOutput(); // unused parked driver on admission failure
    if (!ready && (ring!=nullptr || fileOpen || timerInit))
        closeMusic("MENU_PRESTART_TIMEOUT");
    if (!ready) attempted=true;
    printf("[MENUMUSIC] PRESTART ready=%d elapsedMs=%u beforeMenuPresent=1 "
           "phase=%u queued=%u ringBytes=%u source=one-SD-owner\n",
           ready,(unsigned)(millis()-startMs),(unsigned)phase,
           (unsigned)(ring!=nullptr?queued():0U),
           (unsigned)(ring!=nullptr?kRingCapacity:0U));
    return ready;
}

int EspEntranceMusic_prestartIntroBeforeFirstFrame(void) {
    /* I3: the menu action has already finished ST_INTRO asset preparation,
     * but first frame and clock have not been armed. One synchronous bounded
     * preflight, one existing ring, one SD file, and NO concurrent SPI owner.
     * Always fail softly into the original visible intro on any fault. */
    if (!EspNativeAudioIntent_isSoundEnabled()) {
        EspEntranceMusic_releaseBootOutput();
        printf("[INTROMUSIC] PRESTART skipped reason=SOUND_OFF firstFrame=allowed\n");
        return 0;
    }
    if (EspAssetPack_isOpen() || Esp32IntroClock_isActive() ||
        phase!=kSilent || ring!=nullptr || fileOpen || timerInit) {
        EspEntranceMusic_releaseBootOutput();
        printf("[INTROMUSIC] PRESTART skipped reason=owner_not_idle firstFrame=allowed\n");
        return 0;
    }
    const uint32_t startMs=millis();
    introPrestartWindow=true;
    while ((uint32_t)(millis()-startMs)<1800U) {
        EspEntranceMusic_service(false,true);
        if (phase==kPlay) break;
        if (phase==kSilent && attempted) break; /* format/memory/file/clock */
        delay(1); /* Arduino task yields; no spin in timer ISR */
    }
    const int ready=(phase==kPlay && activeIntroTrack);
    if (!ready && (ring!=nullptr || fileOpen || timerInit))
        closeMusic("INTRO_PRESTART_TIMEOUT");
    if (!ready) EspEntranceMusic_releaseBootOutput();
    introPrestartWindow=false;
    /* Attempt latch stays true on failure: do not resume late in ST_INTRO. */
    if (!ready) attempted=true;
    printf("[INTROMUSIC] PRESTART ready=%d elapsedMs=%u firstFrame=NOT_PRESENTED "
           "phase=%u queued=%u ringBytes=%u source=one-SD-owner\n",
           ready,(unsigned)(millis()-startMs),(unsigned)phase,
           (unsigned)(ring!=nullptr?queued():0U),
           (unsigned)(ring!=nullptr?kRingCapacity:0U));
    return ready;
}

static void stopMenuBeforeAction(bool keepOutput) {
    /* Only an actual game handoff (START or confirmed saved LOAD) closes
     * the title session; HELP/OPTIONS/slot browsing keep it playing. */
    if (!menuSessionLatched && !activeMenuTrack) return;
    const int wasLive=(phase!=kSilent || ring!=nullptr ||
                       fileOpen || timerInit) ? 1 : 0;
    #if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(keepOutput&&activeMenuTrack&&runtimeTask&&EspNativeAudioIntent_isSoundEnabled())
        runtimeKeepOutput.store(true,std::memory_order_release);
#endif
    if (wasLive) closeMusic("MENU_ACTION_BEFORE_PAK");
    if (!keepOutput) EspEntranceMusic_releaseBootOutput();
    activeMenuTrack=false;
    menuSessionLatched=false;
    attempted=false;
    EspEntranceMusic_syncIdleOutput();
    printf("[MENUMUSIC] HANDOFF track=M_DM2TTL.wav active=%d "
           "sdFile=CLOSED ring=FREE timer=OFF\n",wasLive);
}

void EspEntranceMusic_stopMenuBeforeAction(void) { stopMenuBeforeAction(false); }
void EspEntranceMusic_stopMenuBeforeStart(void) { stopMenuBeforeAction(true); }

int EspEntranceMusic_prestartIntermissionBeforeFirstFrame(void) {
    /* Called only by the validated WAIT_STATS handoff, after the final
     * source door frame and before the first physical stats presentation.
     * Keep the same clock guard and single SD reader; never wait in ISR. */
    if (attempted && activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER)
        return phase==kPlay ? 1 : 0;
    intermissionHeapRetry=false;
    if (phase!=kSilent || ring!=nullptr || fileOpen || timerInit)
        closeMusic("INTERMISSION_ENTRY_REPLACE_PRIOR");
    EspEntranceMusic_syncIdleOutput();
    attempted=true;
    activeIntroTrack=false;
    activeMenuTrack=false;
    activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_M_INTER;
    menuSessionLatched=false;
    if (!EspNativeAudioIntent_isSoundEnabled() ||
        Esp32IntroClock_isActive() || EspAssetPack_isOpen() ||
        !EspAssetPack_isResident() || !EspAssetPack_musicSdSafe()) {
        printf("[INTERMUSIC] PRESTART ready=0 reason=owner_or_sound beforeStatsPresent=1\n");
        return 0;
    }
    const uint32_t startMs=millis();
    attempted=false;
    intermissionPrestartWindow=true;
    while ((uint32_t)(millis()-startMs)<1800U) {
        EspEntranceMusic_service(true,true);
        if (phase==kPlay || (phase==kSilent && attempted)) break;
        delay(1);
    }
    intermissionPrestartWindow=false;
    const int ready=(phase==kPlay &&
                     activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) ? 1 : 0;
    if (!ready && (ring!=nullptr || fileOpen || timerInit))
        closeMusic("INTERMISSION_PRESTART_TIMEOUT");
    /* Only the pre-open heap guard can arm one retry after stats artwork
     * has returned its scratch. Other admission/clock/WAV failures stay silent. */
    attempted=true;
    activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_M_INTER;
    printf("[INTERMUSIC] PRESTART ready=%d elapsedMs=%u beforeStatsPresent=1 phase=%u queued=%u ringBytes=%u\n",
           ready,(unsigned)(millis()-startMs),(unsigned)phase,
           (unsigned)(ring!=nullptr?queued():0U),
           (unsigned)(ring!=nullptr?kRingCapacity:0U));
    return ready;
}

void EspEntranceMusic_abortIntermissionPresent(void) {
    intermissionHeapRetry=false;
    if (activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER) return;
    if (phase!=kSilent || ring!=nullptr || fileOpen || timerInit)
        closeMusic("INTERMISSION_PRESENT_FAILED");
    EspEntranceMusic_syncIdleOutput();
    printf("[INTERMUSIC] ABORT reason=stats_present_failed sdFile=CLOSED ring=FREE timer=OFF\n");
}

void EspEntranceMusic_stopIntermissionAtAck(void) {
    intermissionHeapRetry=false;
    if (activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER) return;
    const int wasLive=(phase!=kSilent || ring!=nullptr || fileOpen || timerInit) ? 1 : 0;
    if (wasLive) closeMusic("INTERMISSION_ACK_BEFORE_BSP");
    /* Keep attempted/route until the existing loading boundary resets them. */
    EspEntranceMusic_syncIdleOutput();
    printf("[INTERMUSIC] ACK priorActive=%d sdFile=CLOSED ring=FREE timer=OFF\n",wasLive);
}

void EspEntranceMusic_stopBeforeLoading(void) {
    runtimeModalOwner=false; // never resume a superseded source session
    /* The next BSP/SD->flash loader owns the backing store exclusively.
     * A live source-map soundtrack must never survive into that loader. */
    const int wasLive=(phase!=kSilent || ring!=nullptr ||
                       fileOpen || timerInit) ? 1 : 0;
    if (wasLive) closeMusic("LOAD_START_BEFORE_BSP");
    attempted=false;
    activeIntroTrack=false;
    activeMenuTrack=false;
    activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;
    menuSessionLatched=false;
    introPrestartWindow=false;
    intermissionPrestartWindow=false;
    intermissionHeapRetry=false;
    EspEntranceMusic_syncIdleOutput();
    printf("[LOADAUDIO-L1] STOP_FOR_LOADING priorActive=%d "
           "sdFile=CLOSED ring=FREE timer=OFF next=deferred\n",wasLive);
}

void EspEntranceMusic_stopResidentWorker(void) {
    runtimeModalOwner=false;
    // A session reset only retires a worker owning resident world assets.
    // Intro prestart precedes IntroClock_arm -> Startup_reset -> session reset.
    // Its unpinned worker must continue until the explicit intro-exit owner.
    if(runtimeTask&&runtimePin)EspEntranceMusic_stopBeforeLoading();
    else if(runtimeTask&&activeIntroTrack)
        printf("[INTROMUSIC] RETAIN reason=resident-reset pinEpoch=0 worker=unchanged\n");
}

int EspEntranceMusic_prestartGameplayBeforeFirstFrame(uint8_t targetMapId) {
    /* Called only at the completed loading -> first visible gameplay boundary,
     * never during BSP / flash staging. Physical loading READY is still shown.
     * A target without an explicit soundtrack primes the same SFX ring. */
    const EspAudioLoadingTrack track=EspAudioLoadingRoute_forMap(targetMapId);
    const char* trackName=EspAudioLoadingRoute_trackName(track);
    if (!EspNativeAudioIntent_isSoundEnabled()) {
        printf("[LOADAUDIO-L1] PRESTART map=%u route=%s ready=0 "
               "reason=SOUND_OFF beforeWorldPresent=1\n",
               (unsigned)targetMapId,trackName);
        return 0;
    }
    const EspPlayerViewState* view=EspPlayerView_view();
    if (Esp32IntroClock_isActive() ||
        EspAssetPack_isOpen() || !EspAssetPack_isResident() ||
        !EspAssetPack_isMapFlashActive() || view==nullptr ||
        view->targetMapId!=targetMapId ||
        EspAudioLoadingRoute_forView(view->targetMapId,
                                      view->gameplayLoadMapId)!=track ||
        phase!=kSilent || ring!=nullptr || fileOpen || timerInit) {
        /* Fail closed: never reopen the soundtrack late after the world
         * appears if the READY boundary was not actually safe. */
        if (phase!=kSilent || ring!=nullptr || fileOpen || timerInit)
            closeMusic("LOAD_PRESTART_OWNER_NOT_READY");
        attempted=true;
        /* Failed map prestart must not be retried after the first world
         * present, even if the permanent music service still runs.
         * Clear a hypothetical previous intro/menu track's state too. */
        activeIntroTrack=false;
        activeMenuTrack=false;
        activeGameplayTrack=track;
        printf("[LOADAUDIO-L1] PRESTART map=%u route=%s ready=0 "
               "reason=owner_or_map_not_ready viewMap=%u bspLoadMapId=%u "
               "pakOpen=%u resident=%u flash=%u beforeWorldPresent=1\n",
               (unsigned)targetMapId,trackName,
               view!=nullptr?(unsigned)view->targetMapId:0U,
               view!=nullptr?(unsigned)view->gameplayLoadMapId:0U,
               (unsigned)EspAssetPack_isOpen(),
               (unsigned)EspAssetPack_isResident(),
               (unsigned)EspAssetPack_isMapFlashActive());
        return 0;
    }
    const uint32_t startMs=millis();
    while ((uint32_t)(millis()-startMs)<1800U) {
        /* SESSION_STAGE_ACTIVE already published by the native session;
         * only the physical frame is deferred. The existing service is the
         * unique SD producer and owns the existing 16 KiB ring. */
        EspEntranceMusic_service(true,true);
        if (phase==kPlay) break;
        if (phase==kSilent && attempted) break;
        delay(1);
    }
    const int ready=(phase==kPlay && !activeIntroTrack &&
                     !activeMenuTrack && activeGameplayTrack==track) ? 1 : 0;
    if (!ready && (ring!=nullptr || fileOpen || timerInit))
        closeMusic("LOAD_PRESTART_TIMEOUT");
    /* Failure may not cause an unexpected late restart AFTER world present. */
    if (!ready) attempted=true;
    printf("[LOADAUDIO-L1] PRESTART map=%u route=%s ready=%d "
           "elapsedMs=%u beforeWorldPresent=1 phase=%u queued=%u "
           "ringBytes=%u failClosed=%u\n",
           (unsigned)targetMapId,trackName,ready,
           (unsigned)(millis()-startMs),(unsigned)phase,
           (unsigned)(ring!=nullptr?queued():0U),
           (unsigned)(ring!=nullptr?kRingCapacity:0U),
           (unsigned)!ready);
    return ready;
}

void EspEntranceMusic_syncIdleOutput(void) {
    /* No timer or ring in menus. Hold DAC2 at the exact digital midpoint.
     * Never modify the live timer's DAC output in gameplay. */
    if (phase!=kSilent || timerInit || ring!=nullptr) return;
    const int enabled=EspNativeAudioIntent_isSoundEnabled();
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(runtimeParkedQueue){
        if(enabled)return;
        runtimeReleaseParked();
    }
#endif
    if (!enabled) {
        if (dacEnabled) {
            (void)dac_output_voltage(DAC_CHANNEL_2,128U);
            (void)dac_output_disable(DAC_CHANNEL_2);
            dacEnabled=false;
            printf("[AUDIOIDLE] OFF dacPad=OFF timer=OFF music=STOPPED\n");
        }
        return;
    }
    if (!dacEnabled) {
        if (dac_output_enable(DAC_CHANNEL_2)!=ESP_OK) {
            printf("[AUDIOIDLE] FAILED reason=dac-enable timer=OFF\n");
            return;
        }
        dacEnabled=true;
        (void)dac_output_voltage(DAC_CHANNEL_2,128U);
        printf("[AUDIOIDLE] ON dacPad=ON code=128 timer=OFF buffer=0 music=STOPPED\n");
    }
}

void EspEntranceMusic_stopIntroAtHandoff(void) {
    /* Called before the parked intro clock can start BSP/map-flash bootstrap.
     * Never interrupt a still-active ST_INTRO playback. Pure Arduino task. */
    if (!activeIntroTrack || Esp32IntroClock_isActive()) return;
    if (phase!=kSilent || ring || timerInit || fileOpen) {
        closeMusic("INTRO_EXIT_BEFORE_MAP");
    }
    if (activeIntroTrack) {
        attempted=false; /* Entrance will own the next independent track. */
        activeIntroTrack=false;
        EspEntranceMusic_syncIdleOutput();
        printf("[INTROMUSIC] HANDOFF musicClosed=yes mapLoaderMayStart=yes\n");
    }
}

void EspEntranceMusic_service(bool gameplayActive,bool sdReady) {
    const EspPlayerViewState* view=gameplayActive?
                                   EspPlayerView_view():nullptr;
    /* Native catalog map ID and BSP header loadMapId have separate ABI
     * meanings (Junction is catalog=9, BSP=2). Validate the exact pair
     * before selecting playback, including after a checkpoint LOAD. */
    const bool statsPresented=EspNativeGameplayTransitionHandoff_isStatsPresented()!=0;
    const bool statsAudioOwner=statsPresented||intermissionPrestartWindow;
    const EspAudioLoadingTrack mapTrack=
        gameplayActive&&sdReady&&view
            ? EspAudioLoadingRoute_forView(view->targetMapId,
                                           view->gameplayLoadMapId)
            : ESP_AUDIO_LOADING_TRACK_DEFERRED;
    const EspAudioLoadingTrack gameplayTrack=EspAudioLoadingRoute_forPresentation(
        mapTrack, (uint8_t)(statsAudioOwner&&sdReady));
    const bool configuredGameplay=
        gameplayTrack!=ESP_AUDIO_LOADING_TRACK_DEFERRED ||
        (gameplayActive && sdReady && view && !statsAudioOwner &&
         EspAssetPack_isResident() && EspAssetPack_isMapFlashActive());
    const bool intro=Esp32IntroClock_isActive()!=0||introPrestartWindow;
    const bool soundOn=EspNativeAudioIntent_isSoundEnabled()!=0;
    /* Reset inactive owners and consume muted activation ordinals without
     * publishing sounds, as before. Audible sight/idle must wait for kPlay:
     * begin() discards the old soundtrack FIFO, so publishing before it
     * silently loses the first sight cry of a newly loaded map. */
    if (!statsAudioOwner && (!gameplayActive || !sdReady || !soundOn))
        EspNativeMonsterAmbience_service(millis(),gameplayActive && sdReady,false);
    /* A title visit is an explicit owner lifetime. Do not restart when the
     * UI changes to HELP/OPTIONS/LOAD or when the finite WAV completes. */
    const bool menu=sdReady&&!gameplayActive&&!intro&&menuSessionLatched&&!statsAudioOwner;
    /* Intro, menu and configured maps share one reader/ISR/ring.
     * A different map must not inherit the previous SD music stream. */
    if ((!configuredGameplay && !intro && !menu) || !soundOn ||
        (attempted && (activeIntroTrack!=intro || activeMenuTrack!=menu ||
            (!intro && !menu && activeGameplayTrack!=gameplayTrack)))) {
        if(!configuredGameplay||intro||menu||statsAudioOwner||
           (attempted&&activeGameplayTrack!=gameplayTrack))runtimeModalOwner=false;
        if (phase!=kSilent||ring||timerInit||fileOpen)
            closeMusic(!soundOn?"SOUND_OFF":"TRACK_OR_SESSION_EXIT");
        EspEntranceMusic_syncIdleOutput(); /* SOUND ON -> 128, OFF -> disabled */
        attempted=false;
        activeIntroTrack=false;
        activeMenuTrack=false;
        activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;
        intermissionHeapRetry=false;
        if (!menu) menuSessionLatched=false;
        return;
    }
    /* Dialogs keep a logical PAK lease for glyphs. On the verified map
     * slot that lease is raw internal flash, NOT the SD bus used by music.
     * Only a genuine SD-backed lease blocks the producer. */
    if (!EspAssetPack_musicSdSafe()) return;
    // The next ordinary service visit is after successful stats presentation
    // and after the synchronous artwork draw has returned all scratch.
    // Never open a second reader; consume the retry before invoking begin().
    const bool retryIntermission=intermissionHeapRetry&&statsPresented&&
        !intermissionPrestartWindow&&attempted&&phase==kSilent&&
        activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER;
    if(retryIntermission) {
        intermissionHeapRetry=false;
        if(!ring&&!fileOpen&&!timerInit&&!runtimeTask&&!EspAssetPack_isOpen()&&
           EspAssetPack_isResident()&&soundOn) {
            attempted=false;
            printf("[INTERMUSIC] RETRY reason=preopen_heap_guard afterStatsPresent=1 heap8=%u largest8=%u\n",
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
        }
    }
    // SOUND ON while the HUB owns SD must not start a new music reader.
    // The usual session/route teardown above still has priority.
    if (runtimeModalOwner && configuredGameplay && !statsAudioOwner && !attempted) return;
    if (!attempted) {
        if (menu)
            printf("[MENUMUSIC] ROUTE track=M_DM2TTL.wav "
                   "source=SD one-reader=yes sound=ON\n");
        if (gameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER)
            printf("[INTERMUSIC] ROUTE track=M_INTER.wav owner=%s loop=yes one-reader=yes\n",
                   intermissionPrestartWindow?"prepresent-WAIT_STATS":"presented-WAIT_STATS");
        begin(intro,menu,gameplayTrack);
        if(retryIntermission)
            printf("[INTERMUSIC] RETRY-RESULT ready=%u phase=%u afterStatsPresent=1\n",
                (unsigned)(phase==kPlay),(unsigned)phase);
    }
    if (phase==kSilent) return;
    if(runtimeTask) {
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if(cydPdmRouteMap!=0U){if(!runtimePoll(true))closeMusic("FAIL-CYD-PDM-ROUTE");return;}
#endif
        if(activeMenuTrack&&runtimeState.load(std::memory_order_acquire)==RuntimeDone){
            printf("[MENUMUSIC] END_ONCE backend=PDM-CORE0 sourceFrames=%u loops=0 submitted=%u\n",
                (unsigned)wav.sampleFrames,(unsigned)runtimeStats.submitted);
            closeMusic("MENU_END_ONCE");
            EspEntranceMusic_syncIdleOutput();
        }else if(!(statsAudioOwner?runtimePoll(false):runtimeService(gameplayActive,sdReady,soundOn)))closeMusic("FAIL-PDM-CORE0");
        return;
    }
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(pdmLive()) {
        if(!pdmPump(!activeIntroTrack&&!activeMenuTrack))closeMusic("FAIL-PDM-STREAM");
        else if(pdmMenuDone()) {
            printf("[MENUMUSIC] END_ONCE backend=PDM sourceFrames=%u loops=0 submitted=%u\n",
                (unsigned)wav.sampleFrames,(unsigned)pdm.submitted);
            closeMusic("MENU_END_ONCE");
            EspEntranceMusic_syncIdleOutput();
        }
        return;
    }
#endif
    if (__atomic_load_n(&silentStreak,__ATOMIC_ACQUIRE)>kMaxSilentFrames) {
        closeMusic("FAIL-UNDERRUN-TIMEOUT");return;
    }
    /* Normal two-block producer budget. After a long gameplay transaction,
     * q<8192 needs four blocks to restore headroom and resume a starved DAC
     * in this same safe main-task visit. Menu/intro prestart unchanged. */
    const bool catchUp=phase==kPlay && !activeIntroTrack &&
                       !activeMenuTrack && queued()<kPrimeFrames;
    const uint32_t burstLimit=catchUp?
        kCatchUpRefillBlocks:kNormalRefillBlocks;
    if (catchUp) ++catchUpBursts;
    for (uint32_t burst=0U;burst<burstLimit;burst++) {
        if (!refill()) { closeMusic(failure);return; }
        if (queued()>kRingCapacity-kMaxBlockSamples) break;
    }
    if (phase==kPrime&&queued()>=kPrimeFrames) {
        if (!startClock()) closeMusic(failure);
        return;
    }
    if (phase==kClock) {
        const int64_t nowUs=esp_timer_get_time();
        const uint32_t seenTicks=__atomic_load_n(&clockTicks,__ATOMIC_ACQUIRE);
        if (seenTicks<kRate) {
            if (nowUs-clockStartUs>1500000LL)
                closeMusic("FAIL-CLOCK-TIMEOUT");
            return;
        }
        /* R2f: freeze both operands at the end of the SAME measured
         * interval. Gameplay animation may delay service hundreds of ms,
         * but the IRAM ISR keeps accumulating ticks throughout that delay.
         * Never relax the verified 20900..23200 hardware clock guard. */
        if (timer_pause(kGroup,kTimer)!=ESP_OK) {
            closeMusic("FAIL-CLOCK-PAUSE");return;
        }
        const int64_t elapsed=esp_timer_get_time()-clockStartUs;
        const uint32_t ticks=__atomic_load_n(&clockTicks,__ATOMIC_ACQUIRE);
        const uint32_t measured=EspAudioClockGuard_rate(
            ticks,elapsed>0?(uint64_t)elapsed:0ULL);
        printf("[ENTRANCEMUSIC] CLOCK measuredHz=%u ticks=%u "
               "elapsedUs=%lld guard=20900..23200 dacStream=OFF dacPad=%s sampleMode=uncapped-interval\n",
               (unsigned)measured,(unsigned)ticks,(long long)elapsed,
               dacEnabled?"ON":"OFF");
        p7DacReport("CLOCK");
        if (irqClockCore!=callbackCore) {
            closeMusic("FAIL-IRQ-CORE");return;
        }
        if (measured<20900U||measured>23200U) {
            closeMusic("FAIL-CLOCK");return;
        }
        if (!startPlaying()) closeMusic(failure);
        return;
    }
    if (phase==kPlay) {
        if (activeMenuTrack && producedInLoop==wav.sampleFrames &&
            queued()<=kMenuTailStopFrames) {
            printf("[MENUMUSIC] END_ONCE frames=%u sourceFrames=%u loops=%u "
                   "remaining=%u next=NONE\n",
                   (unsigned)playedFrames,(unsigned)wav.sampleFrames,
                   (unsigned)loops,(unsigned)queued());
            closeMusic("MENU_END_ONCE");
            /* Leave attempted=1 and menuSessionLatched=1: no restart. */
            EspEntranceMusic_syncIdleOutput();
            return;
        }
        if (!activeIntroTrack && !activeMenuTrack) {
            if (activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER) {
                /* Transport is now live and its startup discard is over.
                 * Publish the first sight immediately before mixing, not
                 * during priming/clock preflight. Existing render pump is
                 * already kPlay-gated and shares the same ordinal owner. */
                if (!statsAudioOwner) EspNativeMonsterAmbience_service(millis(),
                    gameplayActive && sdReady,
                    gameplayActive && sdReady && soundOn &&
                    !EspNativeGameplayDialog_isActive() &&
                    !EspNativeGameplayHub_isActive() &&
                    !EspNativeGameplayPassword_isActive() &&
                    !EspNativeGameplayMonsterAttackVisual_isBusy() &&
                    !EspNativeGameplayMonsterActiveSequence_isBusy());
                mixPendingSfx(); /* SFX over music or midpoint samples. */
            }
        }
        const uint32_t frames=__atomic_load_n(&playedFrames,__ATOMIC_ACQUIRE);
        const uint32_t now=millis();
        if (frames!=lastFrameSeen) {
            lastFrameSeen=frames;
            lastFrameAtMs=now;
        } else if (now-lastFrameAtMs>250U) {
            closeMusic("FAIL-TIMER-STOPPED");return;
        }
        const uint32_t count=queued();
        if (count<minBuffered) minBuffered=count;
        if (!firstSignalReported && now-playStartMs>=3000U) {
            firstSignalReported=true;
            signalReport("3s"); /* first 3 seconds are real SD music */
        }
        if ((int32_t)(now-nextReportMs)>=0) {
            nextReportMs=now+10000U;
            printf("[ENTRANCEMUSIC] STREAM elapsedMs=%u frames=%u "
                   "queued=%u minQueued=%u loops=%u underflows=%u "
                   "maxGapCycles=%u gapsOver90us=%u maxIsrCycles=%u "
                   "sdReads=%u maxReadUs=%u slowReadsOver20ms=%u "
                   "recoveries=%u maxSilentFrames=%u pumpCalls=%u pumpReads=%u "
                   "catchUpBursts=%u maxPublishGapMs=%u gapsOver500Ms=%u "
                   "heap8=%u\n",
                   (unsigned)(now-playStartMs),(unsigned)frames,
                   (unsigned)count,(unsigned)minBuffered,
                   (unsigned)loops,(unsigned)underruns,
                   (unsigned)maxGapCycles,(unsigned)gapsOver90us,
                   (unsigned)maxIsrCycles,(unsigned)reads,
                   (unsigned)maxReadUs,(unsigned)slowReadCount,
                   (unsigned)recoveryStarts,(unsigned)maxSilentStreak,
                   (unsigned)pumpCalls,(unsigned)pumpBlockReads,
                   (unsigned)catchUpBursts,(unsigned)maxMusicPublishGapMs,
                   (unsigned)publishGapsOver500Ms,
                   (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
            signalReport("STREAM");
            p7DacReport("STREAM");
        }
    }
}

/* AUDIO-R2d cooperative yield called strictly after a completed native
 * gameplay frame, once EspAssetPack has released its backing store. This
 * is still the SAME Arduino main task and the SAME SD File instance.
 * No background thread, reentrant SD access, or renderer-side buffering.
 * A busy ring means O(1) no-I/O; otherwise publish up to 4082 samples. */
int EspEntranceMusic_modalOwned(void) {
    return xPortGetCoreID()==1&&runtimeModalOwner;
}

void EspEntranceMusic_modalDiscard(void) {
    if(xPortGetCoreID()==1&&runtimeModalOwner)EspEntranceMusic_stopResidentWorker();
}

int EspEntranceMusic_modalSdReady(void) {
    if(xPortGetCoreID()!=1||!runtimeModalOwner)return 0;
    if(!runtimeTask)return !fileOpen;
    return runtimePin&&runtimeState.load(std::memory_order_acquire)==RuntimePlaying&&
        runtimeModalState.load(std::memory_order_acquire)==ModalPaused;
}

int EspEntranceMusic_modalWitness(EspPdmModalWitness* out) {
    if(!out||!EspEntranceMusic_modalSdReady()||!runtimeTask)return 0;
    *out=runtimeModalFrozen;
    out->silentBlocks=runtimeModalSilent.load(std::memory_order_relaxed);
    out->zeroBlocks=runtimeModalZero.load(std::memory_order_relaxed);
    return 1;
}

int EspEntranceMusic_modalPause(void) {
    // No wait while a main SD transaction or a PAK lease is held.
    if(xPortGetCoreID()!=1||EspSdAudioGate::mainDepth()||EspAssetPack_isOpen())return 0;
    if(runtimeModalOwner)return EspEntranceMusic_modalSdReady();
    runtimeModalOwner=true;
    if(!runtimeTask){
        printf("[AUDIO-MODAL] ADMIT source=%s sd=%u\n",fileOpen?"unsupported":"no-wav",(unsigned)!fileOpen);
        return !fileOpen;
    }
    if(!runtimePin||runtimeNonWorld()||activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER||
        runtimeState.load(std::memory_order_acquire)!=RuntimePlaying)return 0;
    uint32_t expected=ModalRunning;
    if(!runtimeModalState.compare_exchange_strong(expected,ModalPauseRequested))return 0;
    runtimeModalExact.store(false,std::memory_order_relaxed);
    const int64_t start=esp_timer_get_time();
    while(runtimeState.load(std::memory_order_acquire)==RuntimePlaying&&
          runtimeModalState.load(std::memory_order_acquire)==ModalPauseRequested&&
          esp_timer_get_time()-start<180000LL)vTaskDelay(1);
    EspPdmModalWitness v{};
    if(!EspEntranceMusic_modalWitness(&v)){
        // Cancel even if Core0 has just submitted its fade block. It must
        // acknowledge Running before another request can be admitted.
        runtimeModalState.store(ModalResumeRequested,std::memory_order_release);
        printf("[AUDIO-MODAL] TIMEOUT sd=denied us=%u\n",(unsigned)(esp_timer_get_time()-start));
        return 0;
    }
    printf("[AUDIO-MODAL] ACK core=0 us=%u source=%u play=%u head=%u queued=%u reads=%u loops=%u pcm=%08x fadeFrames=%u silent=%u zero=%u\n",
        (unsigned)(esp_timer_get_time()-start),(unsigned)v.source,(unsigned)v.play,(unsigned)v.head,
        (unsigned)v.queued,(unsigned)v.reads,(unsigned)v.loops,(unsigned)v.pcmFNV,
        (unsigned)kPdmFrames,(unsigned)v.silentBlocks,(unsigned)v.zeroBlocks);
    return 1;
}

int EspEntranceMusic_modalResume(void) {
    if(xPortGetCoreID()!=1||EspSdAudioGate::mainDepth()||EspAssetPack_isOpen())return 0;
    // A prior timed-out resume is still pending, not an idempotent success.
    if(!runtimeModalOwner&&(!runtimeTask||
        runtimeModalState.load(std::memory_order_acquire)==ModalRunning))return 1;
    runtimeModalOwner=false;
    if(!runtimeTask)return 1;
    const uint32_t state=runtimeModalState.load(std::memory_order_acquire);
    if(state==ModalRunning)return 1;
    const bool acknowledged=state==ModalPaused;
    runtimeModalState.store(ModalResumeRequested,std::memory_order_release);
    const int64_t start=esp_timer_get_time();
    while(runtimeState.load(std::memory_order_acquire)==RuntimePlaying&&
          runtimeModalState.load(std::memory_order_acquire)!=ModalRunning&&
          esp_timer_get_time()-start<180000LL)vTaskDelay(1);
    const bool running=runtimeState.load(std::memory_order_acquire)==RuntimePlaying&&
        runtimeModalState.load(std::memory_order_acquire)==ModalRunning;
    const bool exact=runtimeModalExact.load(std::memory_order_acquire);
    printf("[AUDIO-MODAL] RESUME %s us=%u cursorExact=%u acknowledged=%u silent=%u zero=%u driver=retained\n",
        running&&(!acknowledged||exact)?"PASS":"FAIL",(unsigned)(esp_timer_get_time()-start),
        (unsigned)exact,(unsigned)acknowledged,(unsigned)runtimeModalSilent.load(),(unsigned)runtimeModalZero.load());
    return running&&(!acknowledged||exact);
}

void EspEntranceMusic_pumpGameplay(void) {
    if(runtimeTask) {
        if(activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER)return;
        if(EspNativeAudioIntent_isSoundEnabled()&&EspAssetPack_musicSdSafe()) {
            EspNativeMonsterAmbience_service(millis(),true,false);
            if(!runtimePoll(true))closeMusic("FAIL-PDM-CORE0-PUMP");
        }
        return;
    }
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(pdmLive()) {
        if(EspNativeAudioIntent_isSoundEnabled()&&EspAssetPack_musicSdSafe()) {
            EspNativeMonsterAmbience_service(millis(),true,false);
            if(!pdmPump(true))closeMusic("FAIL-PDM-PUMP");
        }
        return;
    }
#endif
    if (phase!=kPlay || (!fileOpen && !activeSfxOnly) || ring==nullptr ||
        !EspNativeAudioIntent_isSoundEnabled()) return;
    if (activeMenuTrack) return; /* menu never pumps from gameplay frame */
    if (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) return;
    if (!EspAssetPack_musicSdSafe()) return;
    /* First visual activation occurs inside BSP sprite raster, including
     * the FIRST door-opening frame. That frame has now been presented and
     * the PAK lease released. Publish the sight intent HERE, before the
     * next 3 door frames and before monster-turn dispatch; the main-loop
     * service otherwise arrives too late (after the entire door/AI batch).
     * idleAllowed=0: no ambient idle selection, world mutation, or gameplay
     * RNG draw. The existing service remains the non-render fallback. */
    EspNativeMonsterAmbience_service(millis(),true,false);
    /* Music first. If a heavyweight monster turn consumed the reserve,
     * allow four blocks (<=4082 compressed SD bytes) in this safe frame
     * boundary, otherwise keep the existing two. No second SD/PAK owner,
     * no additional ring bytes, never called from the ISR or raster. */
    if (queued()<=kRingCapacity-kMaxBlockSamples) {
        ++pumpCalls;
        const uint32_t before=reads;
        const bool catchUp=queued()<kPrimeFrames;
        const uint32_t burstLimit=catchUp?
            kCatchUpRefillBlocks:kNormalRefillBlocks;
        if (catchUp) ++catchUpBursts;
        for (uint32_t burst=0U;burst<burstLimit;burst++) {
            if (!refill()) {
                closeMusic(failure);
                break;
            }
            if (queued()>kRingCapacity-kMaxBlockSamples) break;
        }
        pumpBlockReads+=reads-before;
    }
    /* Mix on freshly published future samples, or on the existing ring if
     * it was already full. In particular sight is still emitted after the
     * first confirmed door frame, not at the end of the animation. Unlike
     * the prior early return, a full ring must not starve active SFX. */
    if (phase==kPlay) mixPendingSfx();
}

/* AUDIO-PICKUP #419. The committed first-weapon pickup has published
 * 5060, but has NOT yet opened its standalone dialog's long-lived PAK lease.
 * Mix the complete PCM into already published music bytes in this one Arduino
 * task, or leave the FIFO untouched for the ordinary consumer after close.
 * No new ring, SD handle, cached waveform, ISR work or dialog ownership. */
int EspEntranceMusic_handoffPickupBeforeModal(uint32_t pickupSequence) {
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(runtimeTask) {
        if(EspNativeAudioIntent_isSoundEnabled()&&!EspAssetPack_isOpen()&&!runtimePoll(true))closeMusic("FAIL-PDM-CORE0-PICKUP");
        return 0; // progressive cue; never claim whole-waveform handoff
    }
    if(pdmLive()) {
        // Admit the cue before the modal lease; no claim that its entire
        // waveform was queued. The progressive voice continues on flash.
        if(EspNativeAudioIntent_isSoundEnabled()&&EspAssetPack_musicSdSafe()&&!EspAssetPack_isOpen()) {
            if(!pdmPump(true))closeMusic("FAIL-PDM-PICKUP");
        }
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=pdm_progressive\n",(unsigned)pickupSequence);
        return 0;
    }
#endif
    EspNativeAudioIntent next={};
    if (pickupSequence==0U || phase!=kPlay || (!fileOpen && !activeSfxOnly) ||
        ring==nullptr || activeIntroTrack || activeMenuTrack ||
        (activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_DEFERRED && !activeSfxOnly) ||
        activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER ||
        !EspNativeAudioIntent_isSoundEnabled() ||
        EspAssetPack_isOpen() || !EspAssetPack_musicSdSafe() ||
        !EspAssetPack_isMapFlashActive() || !EspAssetPack_isResident()) {
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=owner-not-ready fifo=retained\n",
               (unsigned)pickupSequence);
        return 0;
    }
    if (!EspNativeAudioIntent_nextAfter(sfxSeenSequence,&next) ||
        next.sequence!=pickupSequence ||
        (next.resourceId!=5060U && next.resourceId!=5057U) ||
        next.flags!=0U || sfxSeenSequence==UINT32_MAX ||
        next.sequence!=sfxSeenSequence+1U) {
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=fifo-order fifo=retained\n",
               (unsigned)pickupSequence);
        return 0;
    }

    /* Original 5060 pickup: 3520 frames -> 9702 DAC frames.
     * Original 5057 weapon-ready: 4320 frames -> 11907 DAC frames.
     * Both fit within this same 16KiB ring + 1024-frame guard. Validate
     * the ACTUAL PAK header/length for either cue; no fixed WAV buffer. */
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=pak-open fifo=retained\n",
               (unsigned)pickupSequence);
        return 0;
    }
    char filename[16];
    (void)snprintf(filename,sizeof(filename),"%04u.wav",
                   (unsigned)next.resourceId);
    EspAssetPackEntry entry={};
    EspNativeSfxWavInfo meta={};
    uint8_t header[512];
    bool valid=EspAssetPack_findEntry(filename,&entry)!=0 &&
               (entry.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)==0U &&
               entry.size>=44U;
    if (valid) {
        const uint32_t size=entry.size<sizeof(header)?
                            entry.size:(uint32_t)sizeof(header);
        valid=EspAssetPack_readRange(&entry,0U,header,size)!=0 &&
              EspNativeSfxWav_probe(header,size,entry.size,&meta)==
                  ESP_NATIVE_SFX_WAV_PCM &&
              meta.formatTag==1U && meta.channels==1U &&
              meta.sampleRate==8000U && meta.bitsPerSample==16U &&
              meta.blockAlign==2U && meta.dataOffset==44U &&
              meta.dataBytes==meta.sampleFrames*2U;
    }
    EspAssetPack_close();
    const uint32_t output=valid?
        EspNativeSfxPcm_outputFrames(meta.sampleFrames,kRate):0U;
    if (!valid || output==0U ||
        output>kRingCapacity-kSfxLeadFrames) {
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=pcm-contract fifo=retained\n",
               (unsigned)pickupSequence);
        return 0;
    }

    /* Fill only the one existing music ring, at most four 2041-frame ADPCM
     * blocks; a failing producer closes its owner and leaves no second path.
     * Never touch a PAK lease while the SD music file is refilled. */
    const uint32_t required=output+kSfxLeadFrames;
    uint32_t refills=0U;
    while (phase==kPlay && refills<kCatchUpRefillBlocks &&
           queued()<required &&
           queued()<=kRingCapacity-kMaxBlockSamples) {
        const uint32_t before=queued();
        if (!refill()) {
            closeMusic(failure);
            printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=music-refill fifo=session-owned\n",
                   (unsigned)pickupSequence);
            return 0;
        }
        ++refills;
        if (queued()<=before) break;
    }

    const uint32_t reader=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    const uint32_t writer=__atomic_load_n(&wr,__ATOMIC_ACQUIRE);
    bool voicesIdle=!fireSfx.active &&
                    (int32_t)(sfxBusyUntil-reader)<=0;
    for (uint8_t i=0U;i<kGenericSfxVoiceCount;++i)
        if (genericSfx[i].active) voicesIdle=false;
    const EspAudioPickupModalGate gate={
        &next,pickupSequence,sfxSeenSequence,reader,writer,
        kRingCapacity,output,kSfxLeadFrames,
        (uint8_t)(phase==kPlay && ring!=nullptr && (fileOpen || activeSfxOnly)),
        (uint8_t)(!EspAssetPack_isOpen() && EspAssetPack_musicSdSafe()),
        (uint8_t)voicesIdle
    };
    if (!EspAudioPickupModal_canMix(&gate)) {
        printf("[AUDIOPICKUP] HANDOFF seq=%u status=DEFER reason=ring-or-voice "
               "queued=%u required=%u voiceIdle=%u refills=%u fifo=retained\n",
               (unsigned)pickupSequence,(unsigned)(writer-reader),
               (unsigned)required,(unsigned)voicesIdle,(unsigned)refills);
        return 0;
    }

    const uint32_t playedBefore=sfxPlayedCount;
    const uint32_t rejectedBefore=sfxRejectedCount;
    /* Existing owner validates and mixes 5060 or 5057 in place,
     * ACKing once only.
     * This call cannot fall back to a streaming voice: the complete PCM
     * and collision guard have already passed the real ring preflight. */
    mixPendingSfxOne();
    const int mixed=sfxSeenSequence==pickupSequence &&
                    sfxPlayedCount==playedBefore+1U &&
                    sfxRejectedCount==rejectedBefore;
    printf("[AUDIOPICKUP] HANDOFF seq=%u id=%u status=%s mixedBeforeModal=%u "
           "ack=%u frames=%u refills=%u packClosed=%u\n",
           (unsigned)pickupSequence,(unsigned)next.resourceId,
           mixed?"MIXED":"PARTIAL",
           (unsigned)mixed,(unsigned)(sfxSeenSequence==pickupSequence),
           (unsigned)output,(unsigned)refills,
           (unsigned)!EspAssetPack_isOpen());
    return mixed;
}

/* UAC-P1: lengthy optional SD BMP read/render must not starve the 16KiB
 * title-music ring (~743ms). This is NOT a background thread; callers are
 * already on the same Arduino task, after closing the TFT write transaction.
 * A two-handle BMP renderer + the single existing WAV reader stays inside
 * the FAT descriptor budget. No sound/file open/close or SFX dispatch here. */
/* WAIT_STATS strip boundary: same existing producer, no gameplay/SFX.
 * Called only after asset File.close or TFT.endWrite on the Arduino task. */
uint32_t EspEntranceMusic_pumpIntermissionPreview(void) {
    if(runtimeTask&&activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER) {
        if(!runtimePoll(false))closeMusic("FAIL-PDM-CORE0-INTER");
        return 0U; // autonomous worker; never read SD on Core1
    }
    if (phase!=kPlay || activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER ||
        !fileOpen || ring==nullptr || !EspAssetPack_musicSdSafe() ||
        !EspNativeAudioIntent_isSoundEnabled()) return 0U;
    const uint32_t q=queued();
    if (q>kRingCapacity || q>kRingCapacity-kMaxBlockSamples) return 0U;
    const uint32_t before=reads;
    const uint32_t limit=q<kPrimeFrames?kCatchUpRefillBlocks:kNormalRefillBlocks;
    ++pumpCalls;
    if(q<kPrimeFrames)++catchUpBursts;
    for(uint32_t burst=0U;burst<limit;++burst){
        if(!refill()){closeMusic(failure);break;}
        if(queued()>kRingCapacity-kMaxBlockSamples)break;
    }
    const uint32_t added=reads-before;
    pumpBlockReads+=added;
    return added;
}

/* Death modal: refill only, no ambient selection or gameplay/SFX dispatch. */
uint32_t EspEntranceMusic_pumpDeathPreview(void) {
    if(runtimeTask) {
        if(!runtimePoll(false))closeMusic("FAIL-PDM-CORE0-DEATH");
        return 0U;
    }
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
    if(pdmLive()) {
        if(!EspNativeAudioIntent_isSoundEnabled()||!EspAssetPack_musicSdSafe())return 0U;
        const uint32_t before=reads;
        if(!pdmPump(false))closeMusic("FAIL-PDM-DEATH");
        return reads-before;
    }
#endif
    if (phase!=kPlay || activeMenuTrack || activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER ||
        !fileOpen || ring==nullptr || !EspAssetPack_musicSdSafe() ||
        !EspNativeAudioIntent_isSoundEnabled()) return 0U;
    const uint32_t q=queued();
    if (q>kRingCapacity || q>kRingCapacity-kMaxBlockSamples) return 0U;
    const uint32_t before=reads;
    const uint32_t limit=q<kPrimeFrames?kCatchUpRefillBlocks:kNormalRefillBlocks;
    ++pumpCalls;
    if(q<kPrimeFrames)++catchUpBursts;
    for(uint32_t burst=0U;burst<limit;++burst){
        if(!refill()){closeMusic(failure);break;}
        if(queued()>kRingCapacity-kMaxBlockSamples)break;
    }
    const uint32_t added=reads-before;
    pumpBlockReads+=added;
    return added;
}

uint32_t EspEntranceMusic_pumpMenuPreview(void) {
    if (phase!=kPlay || !activeMenuTrack || !fileOpen ||
        ring==nullptr || !EspAssetPack_musicSdSafe()) return 0U;
    const uint32_t q=queued();
    if (q>kRingCapacity || q>kRingCapacity-kMaxBlockSamples) return 0U;
    const uint32_t before=reads;
    const uint32_t limit=q<kPrimeFrames?
        kCatchUpRefillBlocks:kNormalRefillBlocks;
    ++pumpCalls;
    if (q<kPrimeFrames) ++catchUpBursts;
    for (uint32_t burst=0U;burst<limit;++burst) {
        if (!refill()) { closeMusic(failure);break; }
        if (queued()>kRingCapacity-kMaxBlockSamples) break;
    }
    const uint32_t added=reads-before;
    pumpBlockReads+=added;
    return added;
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
int EspEntranceMusic_cydNativeIdle(void) {
    if (runtimeModalOwner || runtimeModalState.load()!=ModalRunning ||
        cydPdmRouteMap || runtimeTask || runtimePin || runtimeGate || runtimeMailbox ||
        runtimeState.load()!=RuntimeIdle || phase!=kSilent || ring || fileOpen || musicFile ||
        timerInit || callbackAdded || callbackCore!=-1 || dacEnabled || attempted ||
        activeIntroTrack || activeMenuTrack || activeSfxOnly ||
        activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_DEFERRED ||
        menuSessionLatched || introPrestartWindow || intermissionPrestartWindow ||
        fireSfx.active || sfxDeferredSequence) return 0;
    for (uint8_t i=0;i<kGenericSfxVoiceCount;++i) if(genericSfx[i].active)return 0;
    return 1;
}
int EspEntranceMusic_cydPdmRouteArm(uint8_t map) {
    const auto* v=EspPlayerView_view();
    if(!EspEntranceMusic_cydNativeIdle()||!v||v->targetMapId!=map||
       EspAudioLoadingRoute_forView(map,v->gameplayLoadMapId)==ESP_AUDIO_LOADING_TRACK_DEFERRED||
       !EspAssetPack_isResident()||!EspAssetPack_isMapFlashActive()||EspAssetPack_isOpen())return 0;
    cydPdmRouteMap=map;return 1;
}
int EspEntranceMusic_cydPdmRoutePlaying(const char* expectedPath,uint32_t expectedFrames) {
    const auto* v=EspPlayerView_view();
    return cydPdmRouteMap!=0U&&v&&v->targetMapId==cydPdmRouteMap&&phase==kPlay&&activePcm16&&fileOpen&&
        !activeSfxOnly&&!ring&&!timerInit&&!dacEnabled&&runtimeTask&&runtimeGate&&
        runtimeMailbox&&EspAssetPack_pdmPinValid(runtimePin)&&runtimeState.load(std::memory_order_acquire)==RuntimePlaying&&
        path&&expectedPath&&strcmp(path,expectedPath)==0&&wav.sampleFrames==expectedFrames;
}
int EspEntranceMusic_cydPdmRoutePoll(void) {
    return cydPdmRouteMap!=0U&&runtimeTask&&runtimePoll(true);
}
int EspEntranceMusic_cydPdmRouteFinish(EspPdmRouteCydResult* out) {
    if(!out||!cydPdmRouteMap||!runtimeTask)return 0;
    *out={};
    // No unsynchronized read of worker-owned counters: close joins first.
    const bool playing=runtimeState.load(std::memory_order_acquire)==RuntimePlaying;
    const uint32_t effective=runtimeVolume.load(std::memory_order_acquire);
    closeMusic("CYD_PDM_ROUTE_RELEASE");
    out->submitted=runtimeStats.submitted;out->txEvents=runtimeStats.txEvents;
    out->overflow=runtimeStats.overflow;out->dmaErrors=runtimeStats.dmaErrors;
    out->shortWrites=runtimeStats.shortWrites;out->sdWaitMiss=runtimeStats.sdWaitMiss;
    out->maxGapUs=runtimeStats.maxGapUs;out->stackHwm=runtimeStats.stackHwm;
    out->rawPeak=runtimeStats.rawPeak;out->musicPeak=runtimeStats.musicPeak;
    out->mixed=sfxPlayedCount;out->rejected=sfxRejectedCount;out->effectiveVolume=effective;
    const bool stopped=runtimeLastStopOk;
    return EspEntranceMusic_cydNativeRelease()&&playing&&stopped;
}
int EspEntranceMusic_cydNativeRelease(void) {
    runtimeModalOwner=false;
    if (!cydPdmRouteMap) return EspEntranceMusic_cydNativeIdle();
    if (phase!=kSilent || ring || fileOpen || timerInit || callbackAdded || dacEnabled)
        closeMusic("CYD_NATIVE_RELEASE");
    attempted=false;activeIntroTrack=false;activeMenuTrack=false;activeSfxOnly=false;
    activeGameplayTrack=ESP_AUDIO_LOADING_TRACK_DEFERRED;
    menuSessionLatched=false;introPrestartWindow=false;intermissionPrestartWindow=false;
    EspNativeMonsterAmbience_service(millis(),false,false);
    cydPdmRouteMap=0;
    return EspEntranceMusic_cydNativeIdle();
}
#endif
