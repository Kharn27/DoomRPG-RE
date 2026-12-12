#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_wire.h"
#include <Arduino.h>
#include <SD.h>
#include <driver/i2s.h>
#include <driver/dac.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include "cyd_test_runner.h"
#include "cyd_test_live.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_resident_gameplay.h"
#include "esp_map_events.h"
#include "esp_map_line_state.h"
#include "esp_map_topology_query.h"
#include "platform_video_c_bridge.h"
#include "esp_audio_entrance_music.h"
#include "esp_audio_native_pcm.h"
#include "esp_audio_pdm_mix.h"
#include "esp_sd_audio_gate.h"
#include "esp_native_font_sd.h"
#include "esp_asset_pack.h"
#include "esp_audio_pdm_flash_range.h"
#include "esp_native_sfx_wav.h"
#include "esp_native_sfx_pcm_mix.h"

namespace {
constexpr i2s_port_t port=I2S_NUM_0;
constexpr gpio_num_t pin=GPIO_NUM_26;
constexpr uint32_t rate=22050U, frames=480U, bytes=960U, baselineCount=10U, compactCount=4U;
constexpr uint32_t gapLimit(uint32_t count) { return (count-1U)*frames*1000000ULL/rate; }
constexpr uint32_t blocks=550U, stackBytes=4096U, burstUs=450000U;
constexpr char track[]="/doomrpg/music/pcm/M_STALKS.wav";
enum State : unsigned { Idle, Starting, Playing, Done, Failed };
std::atomic<unsigned> state{Idle};
std::atomic<bool> stop{false};
TaskHandle_t task=nullptr;
QueueHandle_t mailbox=nullptr;
struct Cue { EspPdmFlashRange pcm; uint32_t frames,hash; uint16_t id,index; };
struct Voice { Cue cue; uint32_t source,phase,next,output,cacheAt,cacheCount,hash; bool active; };
struct Context {
    uint32_t heapBefore,heapTask,heapOpen,heapDriver,largest8,largestDMA;
    uint32_t sourceFrames,submitted,txEvents,txBytes,overflow,errors,shortWrites,dmaCount;
    uint32_t maxGapUs,maxReadUs,maxLockUs,maxWriteUs,stackHwm,elapsedMs,workerCore;
    uint32_t mainBursts,mainReads,mainMaxBusyUs,mainMaxLockUs,mainFNV,fnv;
    Cue cues[2];
    EspAssetPackEntry mainEntry;
    uint32_t queued,started,completed,matched,mixed,clipped,flashReads,mainFlashReads,mainFlashFNV,musicPeak;
    uint32_t musicLimited,rawPeak,fontReads,fontFNV;
    uint32_t pinEpoch,leaseCycles,pinRefusals,liveTurns,liveMoves;
    uint16_t gainPct;
    uint8_t fontSource;
    bool mainOK,workerOK,flashOwned,leaseOpen;
    alignas(4) uint8_t block[bytes];
};
Context ctx{};
// Separate runner-only resident lease. Only two explicitly queued rotations
// in each pinned Junction/Entrance case are serviced while the worker is live.
struct ResidentContext { CydTestLive live; uint32_t playerFNV,epoch,rootHeap; uint8_t map; bool started,baseline,activeCase,activeDone; uint16_t fixtureTile,fixtureSprite; uint32_t fixtureSeq; };
ResidentContext resident{};
static_assert(sizeof(Context)<2048U,"runner-only bounded workspace");
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
uint32_t larger8(){return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
uint32_t largerDMA(){return heap_caps_get_largest_free_block(MALLOC_CAP_DMA);}
void maxOf(uint32_t& v,uint32_t n){if(n>v)v=n;}
bool lockSD(uint32_t& maxWait) {
    const int64_t t=esp_timer_get_time();
    const bool ok=EspSdAudioGate::take(40U);
    maxOf(maxWait,(uint32_t)(esp_timer_get_time()-t));
    return ok;
}
void unlockSD(){EspSdAudioGate::give();}
bool drainEvents(QueueHandle_t q,bool measured) {
    i2s_event_t e{};
    for(unsigned n=0;n<40U&&xQueueReceive(q,&e,0)==pdTRUE;++n) {
        if(e.type==I2S_EVENT_DMA_ERROR)++ctx.errors;
        if(!measured)continue;
        if(e.type==I2S_EVENT_TX_Q_OVF)++ctx.overflow;
        if(e.type==I2S_EVENT_TX_DONE) {
            if(e.size!=bytes)++ctx.errors;
            ++ctx.txEvents;ctx.txBytes+=(uint32_t)e.size;
        }
    }
    return !ctx.errors&&!ctx.overflow;
}
bool writeBlock() {
    size_t written=0;
    const int64_t t=esp_timer_get_time();
    const esp_err_t e=i2s_write(port,ctx.block,bytes,&written,pdMS_TO_TICKS(40));
    maxOf(ctx.maxWriteUs,(uint32_t)(esp_timer_get_time()-t));
    if(written!=bytes)++ctx.shortWrites;
    return e==ESP_OK&&written==bytes;
}
uint32_t hashBytes(uint32_t hash,const uint8_t* p,uint32_t n) {
    for(uint32_t i=0;i<n;++i)hash=(hash^p[i])*16777619U;
    return hash;
}
// Main only: validate real PAK PCM header and independently hash full payload.
bool makeCue(const char* name,uint16_t id,uint16_t index,Cue& cue) {
    EspAssetPackEntry e{};EspNativeSfxWavInfo w{};
    uint8_t scratch[512];
    if(!EspAssetPack_findEntry(name,&e)||e.size<44U||
       (e.flags&ESP_ASSET_PACK_FLAG_DIRECTORY))return false;
    const uint32_t n=e.size<sizeof(scratch)?e.size:sizeof(scratch);
    if(!EspAssetPack_readRange(&e,0,scratch,n)||
       EspNativeSfxWav_probe(scratch,n,e.size,&w)!=ESP_NATIVE_SFX_WAV_PCM||
       w.formatTag!=1U||w.channels!=1U||w.sampleRate!=8000U||w.bitsPerSample!=16U||
       w.blockAlign!=2U||!w.sampleFrames||w.sampleFrames>32000U||
       w.dataBytes!=w.sampleFrames*2U||
       !EspAssetPack_cydPdmFlashRange(name,w.dataOffset,w.dataBytes,&cue.pcm))return false;
    cue.frames=w.sampleFrames;cue.id=id;cue.index=index;cue.hash=2166136261U;
    for(uint32_t at=0;at<w.dataBytes;) {
        const uint32_t left=w.dataBytes-at, len=left<sizeof(scratch)?left:sizeof(scratch);
        if(!EspAssetPack_readRange(&e,w.dataOffset+at,scratch,len))return false;
        cue.hash=hashBytes(cue.hash,scratch,len);at+=len;
    }
    if(index==0U)ctx.mainEntry=e;
    return true;
}
// Worker only: one bounded voice, persistent 512-byte range window,
// nearest-neighbor 8k -> 22050; each source byte hashed exactly once.
bool mixVoice(Voice& v,uint8_t* sfx) {
    if(!v.active) {
        Cue c{};
        if(xQueueReceive(mailbox,&c,0)!=pdTRUE)return true;
        if(c.index!=ctx.started||c.index>=2U||!c.frames||c.frames>32000U||
           c.pcm.bytes!=c.frames*2U)return false;
        v=Voice{};v.cue=c;v.output=EspNativeSfxPcm_outputFrames(c.frames,rate);
        if(!v.output)return false;
        v.hash=2166136261U;v.active=true;++ctx.started;
    }
    for(uint32_t i=0;i<frames&&v.next<v.output;++i) {
        if(v.source>=v.cue.frames)return false;
        if(!v.cacheCount||v.source-v.cacheAt>=v.cacheCount) {
            v.cacheAt=v.source;
            const uint32_t left=v.cue.frames-v.source;
            v.cacheCount=left<256U?left:256U;
            if(!EspPdmFlash_read(v.cue.pcm,v.cacheAt*2U,sfx,v.cacheCount*2U))return false;
            v.hash=hashBytes(v.hash,sfx,v.cacheCount*2U);++ctx.flashReads;
        }
        uint8_t* p=ctx.block+i*2U;
        const int16_t original=EspPdmMix_get(p);
        const int16_t result=EspPdmMix_add(original,
            EspPdmMix_get(sfx+(v.source-v.cacheAt)*2U),
            EspNativeSfxPcm_gainDiv(v.cue.id),&ctx.clipped);
        EspPdmMix_put(p,result);if(original!=result)++ctx.mixed;
        ++v.next;v.phase+=8000U;
        if(v.phase>=rate){v.phase-=rate;++v.source;}
    }
    if(v.next==v.output) {
        if(v.hash!=v.cue.hash)return false;
        ++ctx.matched;++ctx.completed;v.active=false;
    }
    return true;
}
// All music File, I2S install/write/uninstall and PCM scratch ownership
// are on core0. No native PAK, intent, renderer or gameplay calls here.
void worker(void*) {
    ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
    const char* reason="open";
    bool installed=false,routed=false,ok=false;
    QueueHandle_t q=nullptr;
    {
    File music;
    EspNativeMusicPcmWav wav{};
    ctx.workerCore=(uint32_t)xPortGetCoreID();
    do {
        if(ctx.workerCore!=0U||stop.load(std::memory_order_acquire))break;
        if(!lockSD(ctx.maxLockUs))break;
        music=SD.open(track,FILE_READ);
        bool valid=false;
        if(music) {
            const uint32_t size=(uint32_t)music.size();
            const uint32_t n=size<512U?size:512U;
            valid=music.read(ctx.block,n)==n&&
                EspNativeMusicPcm_parse(ctx.block,n,size,&wav,16U)&&
                wav.frames>=blocks*frames&&music.seek(wav.offset);
        }
        unlockSD();
        if(!valid)break;
        ctx.sourceFrames=wav.frames;
        ctx.heapOpen=heap8();
        reason="install";
        i2s_config_t cfg{};
        cfg.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);
        cfg.sample_rate=rate;cfg.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
        cfg.channel_format=I2S_CHANNEL_FMT_ONLY_LEFT;
        cfg.communication_format=I2S_COMM_FORMAT_STAND_I2S;
        cfg.dma_buf_count=ctx.dmaCount;cfg.dma_buf_len=frames;
        cfg.tx_desc_auto_clear=true;cfg.use_apll=false;
        if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK||rtc_gpio_deinit(pin)!=ESP_OK)break;
        if(i2s_driver_install(port,&cfg,40,&q)!=ESP_OK)break;
        installed=true;
        ctx.heapDriver=heap8();ctx.largest8=larger8();ctx.largestDMA=largerDMA();
        reason="heap_guard";
        if(!q||ctx.heapDriver<46080U||ctx.largest8<16384U||ctx.largestDMA<16384U)break;
        reason="prime";
        memset(ctx.block,0,bytes);
        bool prime=true;
        for(unsigned n=0;n<ctx.dmaCount;++n)
            if(!writeBlock()||!drainEvents(q,false)){prime=false;break;}
        if(!prime||!drainEvents(q,false))break;
        i2s_pin_config_t pins{};
        pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;
        pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;pins.data_out_num=pin;
        routed=true;
        if(i2s_set_pin(port,&pins)!=ESP_OK)break;
        ctx.maxWriteUs=0;ctx.fnv=2166136261U;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-WORKER-BEGIN PASS core=%u rate=22050 gain=%u dmaCount=%u dmaFrames=480 stackBytes=4096 heapBefore=%u heapTask=%u heapOpen=%u heapDriver=%u largest8=%u largestDMA=%u sourceFrames=%u\n", "[CYDTEST] W1 1038 %u %u %u %u %u %u %u %u %u %u !\n"),
            (unsigned)ctx.workerCore,(unsigned)ctx.gainPct,(unsigned)ctx.dmaCount,(unsigned)ctx.heapBefore,(unsigned)ctx.heapTask,
            (unsigned)ctx.heapOpen,(unsigned)ctx.heapDriver,(unsigned)ctx.largest8,
            (unsigned)ctx.largestDMA,(unsigned)ctx.sourceFrames);
        const uint32_t start=millis();
        int64_t prior=esp_timer_get_time();
        state.store(Playing,std::memory_order_release);
        reason="stream";
        bool stream=true;
        Voice voice{};
        // Use the existing worker stack headroom, not permanent runner BSS.
        alignas(4) uint8_t sfx[512];
        for(unsigned b=0;b<blocks;++b) {
            if(stop.load(std::memory_order_acquire)||!drainEvents(q,true)||
               !lockSD(ctx.maxLockUs)){stream=false;break;}
            const int64_t t=esp_timer_get_time();
            const bool read=music.read(ctx.block,bytes)==bytes;
            maxOf(ctx.maxReadUs,(uint32_t)(esp_timer_get_time()-t));
            unlockSD();
            if(!read){stream=false;break;}
            for(unsigned n=0;n<bytes;++n)ctx.fnv=(ctx.fnv^ctx.block[n])*16777619U;
            for(unsigned n=0;n<frames;++n) {
                uint8_t* p=ctx.block+n*2U;
                const uint32_t f=ctx.submitted+n, left=blocks*frames-1U-f;
                const int16_t raw=EspPdmMix_get(p);
                maxOf(ctx.rawPeak,EspPdmMix_abs(raw));
                int16_t v=EspPdmMix_musicGain(raw,f,100U,ctx.gainPct,&ctx.musicLimited);
                if(left<2205U)v=(int16_t)((int32_t)v*(int32_t)left/2205);
                EspPdmMix_put(p,v);
                maxOf(ctx.musicPeak,(uint32_t)(v<0?-(int32_t)v:v));
            }
            if(!mixVoice(voice,sfx)){stream=false;break;}
            EspPdmMix_monoPairs(ctx.block,frames);
            if(!writeBlock()||!drainEvents(q,true)){stream=false;break;}
            ctx.submitted+=frames;
            const int64_t now=esp_timer_get_time();
            maxOf(ctx.maxGapUs,(uint32_t)(now-prior));prior=now;
        }
        if(!stream||voice.active||ctx.completed!=2U||ctx.matched!=2U||!ctx.mixed)break;
        reason="drain";
        memset(ctx.block,0,bytes);
        bool tail=true;
        for(unsigned n=0;n<ctx.dmaCount+1U;++n) {
            if(stop.load(std::memory_order_acquire)||!writeBlock()||!drainEvents(q,true)){tail=false;break;}
        }
        ctx.elapsedMs=millis()-start;
        if(!tail||ctx.submitted!=blocks*frames||ctx.txBytes<ctx.submitted*2U||
           ctx.elapsedMs<11700U||ctx.elapsedMs>13500U||ctx.maxGapUs>=gapLimit(ctx.dmaCount))break;
        ok=true;
    } while(false);
    if(routed && (gpio_reset_pin(pin)!=ESP_OK||gpio_set_direction(pin,GPIO_MODE_INPUT)!=ESP_OK||
       gpio_set_pull_mode(pin,GPIO_FLOATING)!=ESP_OK))abort();
    if(installed&&i2s_driver_uninstall(port)!=ESP_OK)abort();
    if(music) {
        if(!EspSdAudioGate::take(1500U))abort();
        music.close();unlockSD();
    }
    } // destroy local File before signaling completion
    if(!ok)Serial.printf("[CYDTEST] PDM-WORKER-FAIL reason=%s overflow=%u dmaErrors=%u shortWrites=%u heapBefore=%u heapTask=%u heapOpen=%u heapDriver=%u largest8=%u largestDMA=%u\n",
        reason,(unsigned)ctx.overflow,(unsigned)ctx.errors,(unsigned)ctx.shortWrites,
        (unsigned)ctx.heapBefore,(unsigned)ctx.heapTask,(unsigned)ctx.heapOpen,(unsigned)ctx.heapDriver,
        (unsigned)ctx.largest8,(unsigned)ctx.largestDMA);
    ctx.stackHwm=(uint32_t)uxTaskGetStackHighWaterMark(nullptr);
    ctx.workerOK=ok&&ctx.stackHwm>=512U;
    state.store(ctx.workerOK?Done:Failed,std::memory_order_release);
    vTaskSuspend(nullptr);
    abort();
}
CydTestResult startWorker() {
    if(ctx.dmaCount!=baselineCount&&ctx.dmaCount!=compactCount)return CYD_TEST_FAIL;
    stop.store(false);state.store(Starting);
    mailbox=xQueueCreate(2U,sizeof(Cue));
    if(!mailbox)return CYD_TEST_FAIL;
    if(!EspSdAudioGate::start())return CYD_TEST_FAIL;
    if(xTaskCreatePinnedToCore(worker,"pdm_probe",stackBytes,nullptr,2,&task,0)!=pdPASS)
        return CYD_TEST_FAIL;
    ctx.heapTask=heap8();
    xTaskNotifyGive(task);
    return CYD_TEST_PASS;
}
CydTestResult setup(void*,uint8_t id) {
    if(id!=1U||task||EspSdAudioGate::active()||mailbox||state.load()!=Idle||xPortGetCoreID()!=1||
       !CydTestLive_idle()||!EspEntranceMusic_cydNativeIdle()||EspAssetPack_isOpen()||
       EspAssetPack_isSourceProbeActive()||EspAssetPack_isResident()||EspAssetPack_isMapFlashActive())return CYD_TEST_FAIL;
    ctx=Context{};ctx.mainOK=true;ctx.dmaCount=baselineCount;ctx.gainPct=100U;ctx.heapBefore=heap8();
    if(ctx.heapBefore<61440U||largerDMA()<24576U)return CYD_TEST_FAIL;
    // All flash staging and PAK lookup precede worker creation; no erase or
    // lease closure until join. No resident cache allocation in this probe.
    ctx.flashOwned=true;
    if(!EspAssetPack_mapFlashPrepare(1U)||!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return CYD_TEST_FAIL;
    ctx.leaseOpen=true;
    if(!makeCue("5063.wav",5063U,0U,ctx.cues[0])||!makeCue("5045.wav",5045U,1U,ctx.cues[1]))return CYD_TEST_FAIL;
    return startWorker();
}
// Core1 only: actual input classifier, dispatcher and rendered rotation.
 // No movement, menus, physical input or gameplay audio service admitted.
__attribute__((noinline)) bool liveTurn() {
    if(!ctx.pinEpoch||(resident.map!=9U&&resident.map!=1U)||ctx.liveTurns>=2U||
       state.load(std::memory_order_acquire)!=Playing||
       EspAssetPack_isOpen()||!EspAssetPack_cydPdmPinValid(ctx.pinEpoch))return false;
    const auto* v=EspPlayerView_view();
    const bool left=ctx.liveTurns==0U;
    const uint8_t from=left?64U:128U,to=left?128U:64U;
    const uint8_t action=left?ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT;
    EspNativeGameplayPlayerState before{},after{};
    if(!v||v->targetMapId!=resident.map||v->viewAngle!=from||v->destAngle!=from||
       !EspNativeGameplayPlayerState_snapshot(&before))return false;
    const int32_t x=v->viewX,y=v->viewY;
    // No additional monster snapshot allocation; hash actual records on Core1.
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const uint32_t count=resident.map==1U?30U:0U;
    if(count&&(!monsters||monsters->count!=count||!monsters->records))return false;
    const uint32_t recordsBefore=count?hashBytes(2166136261U,
        reinterpret_cast<const uint8_t*>(monsters->records),
        count*sizeof(*monsters->records)):0U;
    const uint32_t posBefore=count?EspNativeGameplayMonsterPosition_fingerprint():0U;
    if(count&&!posBefore)return false;
    const uint32_t activeBefore=EspNativeGameplayMonsterActivation_count();
    if(activeBefore>count)return false;
    const auto* fb=static_cast<const uint8_t*>(Esp32PlatformVideo_framebuffer());
    const size_t size=Esp32PlatformVideo_framebufferSizeBytes();
    if(!fb||size!=38400U)return false;
    const uint32_t previous=hashBytes(2166136261U,fb,(uint32_t)size);
    uint32_t seq=0;
    const int64_t start=esp_timer_get_time();
    if(!CydTestLive_queueWorldTap(&resident.live,left?26:133,59,action,&seq)||
       CydTestLive_service(&resident.live)!=CYD_TEST_PASS)return false;
    const uint32_t us=(uint32_t)(esp_timer_get_time()-start);
    v=EspPlayerView_view();
    const auto* turn=EspNativeGameplayDispatch_view();
    const uint32_t frame=hashBytes(2166136261U,fb,(uint32_t)size);
    if(state.load(std::memory_order_acquire)!=Playing||!v||!turn||
       v->targetMapId!=resident.map||v->viewX!=x||v->viewY!=y||
       v->viewAngle!=to||v->destAngle!=to||turn->destAngle!=to||
       turn->sequence!=seq||turn->lastAction!=action||
       EspNativeGameplayInput_peek()->pending||frame==previous||
       !EspNativeGameplayPlayerState_snapshot(&after)||memcmp(&before,&after,sizeof(before))||
       !CydTestFixture_matchesResidentRuntime(&resident.live.source)||
       EspAssetPack_isOpen()||!EspAssetPack_cydPdmPinValid(ctx.pinEpoch)||
       !EspEntranceMusic_cydNativeIdle()||heap8()<46080U||largerDMA()<16384U)return false;
    monsters=EspNativeGameplayMonsterState_view();
    const uint32_t activeAfter=EspNativeGameplayMonsterActivation_count();
    if(activeAfter<activeBefore||activeAfter>count||
       (count&&(!monsters||monsters->count!=count||!monsters->records||
          hashBytes(2166136261U,reinterpret_cast<const uint8_t*>(monsters->records),
          count*sizeof(*monsters->records))!=recordsBefore||
          EspNativeGameplayMonsterPosition_fingerprint()!=posBefore)))return false;
    ++ctx.liveTurns;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-LIVE-TURN PASS step=%u seq=%u angle=%u frameFNV=%08x beforeFNV=%08x us=%u heap=%u epoch=%u playing=1 position=stable player=exact immutable=1 queue=empty closed=1 map=%u monsters=%u monsterStable=1 activeBefore=%u activeAfter=%u\n", "[CYDTEST] W1 1039 %u %u %u %08x %08x %u %u %u %u %u %u %u !\n"),
        (unsigned)ctx.liveTurns,(unsigned)seq,(unsigned)to,(unsigned)frame,(unsigned)previous,
        (unsigned)us,(unsigned)heap8(),(unsigned)ctx.pinEpoch,
        (unsigned)resident.map,(unsigned)count,(unsigned)activeBefore,(unsigned)activeAfter);
    return true;
}
// P7l: use the actual Entrance start, then establish a reviewed fixture
// with the production MOVE path BEFORE the worker or flash pin exists.
// BSP CRC 623f34e4: 904 owns EV_CLOSELINE(258), 872/840 have no
// events or linked entities (840's raw sprite 137 is decoration).
constexpr uint16_t entranceSpawn=904U, moveOrigin=872U, moveNeighbor=840U;
bool emptyMoveTile(uint16_t tile) {
    EspMapEventRef event{};
    EspMapTopologyEntityRef entity{};
    return tile<1024U&&!EspMapEvents_findByTile(tile,&event)&&
        EspMapTopologyQuery_findLinkedOnTile(tile,0xffffU,&entity)==0;
}
// Only the known, already-closed entrance line is admitted in the
// pre-worker setup; this is NOT an exception to the live movement guard.
bool knownFixtureExit() {
    EspMapEventRef ref{};
    EspMapEventDescriptor desc{};
    EspMapByteCode code{};
    EspMapTopologyEntityRef entity{};
    uint8_t open=1U;
    return EspMapEvents_findByTile(entranceSpawn,&ref)&&
        EspMapEvents_describe(&ref,&desc)&&desc.commandCount==1U&&
        desc.firstCommandIndex==262U&&EspMapEvents_getCommand(&desc,0U,&code)&&
        code.id==ESP_MAP_OPCODE_CLOSELINE&&code.arg1==258U&&code.arg2==176U&&
        EspMapLineState_getOpen(258U,&open)&&!open&&
        EspMapTopologyQuery_findLinkedOnTile(entranceSpawn,0xffffU,&entity)==0;
}
// Keep full dispatch planning records out of the stack frame that
// survives the substantially deeper coordinator/render call.
__attribute__((noinline)) bool planFixtureMove(uint8_t action,uint16_t src,
                                               uint16_t dst,bool setup) {
    EspNativeGameplayInputState probe{};
    EspNativeGameplayMoveResult plan{};
    EspPlayerViewState before{},after{};
    probe.action=action;probe.active=1;probe.pending=1;probe.sequence=1;
    const auto status=EspNativeGameplayDispatch_prepareMove(&probe,&before,&after,&plan);
    const bool clear=status==ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED&&
        plan.sourceTile==src&&plan.destTile==dst&&
        (setup?knownFixtureExit():emptyMoveTile(src))&&emptyMoveTile(dst);
    if(!clear)Serial.printf("[CYDTEST] PDM-MOVE-PLAN-REFUSED setup=%u action=%u from=%u to=%u plannedFrom=%u plannedTo=%u dispatch=%u collision=%u\n",
        (unsigned)setup,(unsigned)action,(unsigned)src,(unsigned)dst,
        (unsigned)plan.sourceTile,(unsigned)plan.destTile,(unsigned)status,(unsigned)plan.collisionStatus);
    return clear;
}
__attribute__((noinline)) bool fixtureMove(bool setup) {
    const unsigned expectedState=setup?Idle:Playing;
    if(resident.map!=1U||state.load(std::memory_order_acquire)!=expectedState||
       (setup?(task||ctx.pinEpoch||EspSdAudioGate::active()):(!ctx.pinEpoch||ctx.liveMoves>=2U||
         !EspAssetPack_cydPdmPinValid(ctx.pinEpoch)))||
       EspAssetPack_isOpen()||!EspNativeResidentGameplay_turnLampWorld()||
       EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayMonsterActivation_count()!=0U)return false;
    const bool outward=ctx.liveMoves==0U;
    const uint16_t src=setup?entranceSpawn:(outward?moveOrigin:moveNeighbor);
    const uint16_t dst=setup?moveOrigin:(outward?moveNeighbor:moveOrigin);
    const uint8_t angle=setup?64U:128U;
    const uint8_t action=setup?ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
        (outward?ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT);
    const auto* v=EspPlayerView_view();
    const auto* resources=EspNativeGameplayPlayerResources_view();
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* lines=EspMapLineState_view();
    if(!v||v->targetMapId!=1U||v->viewAngle!=angle||v->destAngle!=angle||
       !resources||resources->fatal||resources->pendingMove||!lines||
       !monsters||monsters->count!=30U||!monsters->records)return false;
    const uint32_t consumed=resources->consumedCount;
    const uint32_t player=EspNativeGameplayPlayerState_fingerprint();
    const uint32_t monsterPos=EspNativeGameplayMonsterPosition_fingerprint();
    const uint32_t lineFNV=lines->stateFNV1a;
    const uint32_t monsterRecords=hashBytes(2166136261U,
        reinterpret_cast<const uint8_t*>(monsters->records),
        monsters->count*sizeof(*monsters->records));
    if(!monsterPos||!planFixtureMove(action,src,dst,setup))return false;
    const int64_t start=esp_timer_get_time();
    uint32_t seq=0;
    if(!CydTestLive_queueWorldTap(&resident.live,setup?79:(outward?133:26),32,action,&seq)||
       CydTestLive_service(&resident.live)!=CYD_TEST_PASS)return false;
    const uint32_t us=(uint32_t)(esp_timer_get_time()-start);
    v=EspPlayerView_view();resources=EspNativeGameplayPlayerResources_view();
    monsters=EspNativeGameplayMonsterState_view();lines=EspMapLineState_view();
    if(!v||v->targetMapId!=1U||v->viewAngle!=angle||v->destAngle!=angle||
       v->viewX!=(int32_t)((dst%32U)*64U+32U)||v->viewY!=(int32_t)((dst/32U)*64U+32U)||
       v->destX!=v->viewX||v->destY!=v->viewY||
       !resources||resources->pendingMove||resources->fatal||resources->consumedCount!=consumed||
       EspNativeGameplayPlayerState_fingerprint()!=player||!lines||lines->stateFNV1a!=lineFNV||
       !monsters||monsters->count!=30U||!monsters->records||
       hashBytes(2166136261U,reinterpret_cast<const uint8_t*>(monsters->records),
          monsters->count*sizeof(*monsters->records))!=monsterRecords||
       EspNativeGameplayMonsterPosition_fingerprint()!=monsterPos||
       EspNativeGameplayMonsterActivation_count()!=0U||
       !EspNativeResidentGameplay_turnLampWorld()||EspNativeResidentGameplay_turnLampBusy()||
       EspNativeGameplayInput_peek()->pending||!CydTestFixture_matchesResidentRuntime(&resident.live.source)||
       EspAssetPack_isOpen()||(!setup&&!EspAssetPack_cydPdmPinValid(ctx.pinEpoch))||
       !EspEntranceMusic_cydNativeIdle()||state.load(std::memory_order_acquire)!=expectedState||
       heap8()<46080U||largerDMA()<16384U)return false;
    if(setup) {
        // Check the actual next cardinal step using native dispatch while
        // still facing north and before charging the audio worker.
        if(!planFixtureMove(ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD,moveOrigin,moveNeighbor,false))return false;
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-FIXTURE PASS map=1 seq=%u from=904 to=872 next=840 angle=64 worker=idle sourceCommand=262 opcode=16 line=258 lineStable=1 player=exact monsterStable=1 active=0 preflight=1 closed=1 us=%u heap=%u\n", "[CYDTEST] W1 1040 %u %u %u !\n"),
            (unsigned)seq,(unsigned)us,(unsigned)heap8());
        return true;
    }
    ++ctx.liveMoves;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-LIVE-MOVE PASS step=%u seq=%u map=1 action=%u from=%u to=%u x=%d y=%d us=%u heap=%u epoch=%u playing=1 player=exact monsterStable=1 active=0 empty=1 events=0 closed=1 lineStable=1\n", "[CYDTEST] W1 1041 %u %u %u %u %u %d %d %u %u %u !\n"),
        (unsigned)ctx.liveMoves,(unsigned)seq,(unsigned)action,(unsigned)src,(unsigned)dst,
        (int)v->viewX,(int)v->viewY,(unsigned)us,(unsigned)heap8(),(unsigned)ctx.pinEpoch);
    return true;
}
bool liveMove() {
    if(fixtureMove(false))return true;
    Serial.printf("[CYDTEST] PDM-LIVE-MOVE-REFUSED map=1 step=%u reason=fixture-or-action-invariant\n",
        (unsigned)ctx.liveMoves+1U);
    return false;
}
// P7o: short original Junction-destroyed spawn route; no pose, activation,
// RNG or save injection. All mutation belongs to the normal coordinator.
constexpr uint8_t activeMap=10U;
constexpr uint16_t activeSpawn=665U;
constexpr uint32_t activeMonsterCount=44U;
__attribute__((noinline)) bool activeBoundary(unsigned expected) {
    const auto* v=EspPlayerView_view();
    const auto* resources=EspNativeGameplayPlayerResources_view();
    return state.load(std::memory_order_acquire)==expected&&v&&v->targetMapId==activeMap&&
        resources&&!resources->fatal&&EspNativeGameplayPlayerState_health()>0U&&
        EspNativeResidentGameplay_turnLampWorld()&&!EspAssetPack_isOpen()&&
        EspEntranceMusic_cydNativeIdle()&&heap8()>=46080U&&largerDMA()>=16384U&&
        (expected==Playing?EspAssetPack_cydPdmPinValid(ctx.pinEpoch):(!task&&!ctx.pinEpoch&&!EspSdAudioGate::active()));
}
__attribute__((noinline)) bool activeSettled() {
    const auto* resources=EspNativeGameplayPlayerResources_view();
    const auto* turn=EspNativeGameplayMonsterTurn_view();
    const auto* ret=EspNativeGameplayMonsterRetaliation_view();
    return resources&&!resources->pendingMove&&!EspNativeResidentGameplay_turnLampBusy()&&
        !EspNativeGameplayInput_peek()->pending&&EspPickupMini_moveFrameQuiet()&&turn&&
        (!turn->attackProbes||(ret&&ret->lastResolvedProbe==turn->attackProbes));
}
uint16_t activeTile() {
    const auto* v=EspPlayerView_view();
    if(!v||v->viewX<0||v->viewY<0||v->viewX>=2048||v->viewY>=2048||
       v->viewX%64!=32||v->viewY%64!=32||v->viewX!=v->destX||v->viewY!=v->destY)return 0xffffU;
    return (uint16_t)((v->viewY/64)*32+v->viewX/64);
}
__attribute__((noinline)) bool activeAction(uint8_t action,int x,int y,unsigned expected,uint32_t& seq) {
    if(!activeBoundary(expected)||!activeSettled()||
       !CydTestLive_queueWorldTap(&resident.live,x,y,action,&seq))return false;
    const uint32_t start=millis();
    do {
        if(CydTestLive_service(&resident.live)!=CYD_TEST_PASS||!activeBoundary(expected))return false;
        if(activeSettled())return CydTestFixture_matchesResidentRuntime(&resident.live.source);
        vTaskDelay(1);
    } while(millis()-start<3500U);
    return false;
}
__attribute__((noinline)) bool planActiveMove(uint16_t src,uint16_t dst) {
    EspNativeGameplayInputState probe{};EspNativeGameplayMoveResult plan{};
    EspPlayerViewState before{},after{};
    probe.action=ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD;probe.active=1;probe.pending=1;probe.sequence=1;
    return EspNativeGameplayDispatch_prepareMove(&probe,&before,&after,&plan)==ESP_NATIVE_GAMEPLAY_DISPATCH_PREPARED&&
        plan.sourceTile==src&&plan.destTile==dst;
}
// Source /junction_destroyed.bsp CRC 04cf8f8a, spawn665, dir128.
// Event21/command104 is CLOSELINE42 arg2=208, already closed.
// The north corridor tiles633/601 have no events. Raw sprite179 is
// unhidden enemy subtype4 at tile503; geometric visibility is a candidate,
// never evidence of actual BSP renderer activation.
bool activeSpawnExit() {
    EspMapEventRef ref{};EspMapEventDescriptor d{};EspMapByteCode code{};
    uint8_t open=1;
    return EspMapEvents_findByTile(activeSpawn,&ref)&&ref.index==21U&&
        EspMapEvents_describe(&ref,&d)&&d.firstCommandIndex==104U&&d.commandCount==1U&&
        EspMapEvents_getCommand(&d,0,&code)&&code.id==ESP_MAP_OPCODE_CLOSELINE&&
        code.arg1==42U&&code.arg2==208U&&EspMapLineState_getOpen(42U,&open)&&!open;
}
__attribute__((noinline)) bool captureActiveFixture(unsigned steps,uint32_t seq) {
    const auto* monsters=EspNativeGameplayMonsterState_view();
    const auto* v=EspPlayerView_view();
    const unsigned count=EspNativeGameplayMonsterActivation_count();
    uint16_t sprite=0xffffU;
    if(!v||!count||count>activeMonsterCount||!monsters||monsters->count!=activeMonsterCount||
       !EspNativeGameplayMonsterActivation_getOrdered(0,&sprite)||
       !EspNativeGameplayMonsterActivation_isActive(sprite))return false;
    const auto* first=EspNativeGameplayMonsterState_find(sprite);
    if(!first||!first->alive||first->subtype>=14U||first->subtype==10U||
       heap8()<61440U||largerDMA()<24576U||uxTaskGetStackHighWaterMark(nullptr)<1024U||
       !activeBoundary(Idle)||!activeSettled()||
       !CydTestFixture_matchesResidentRuntime(&resident.live.source)) {
        Serial.printf("[CYDTEST] PDM-ACTIVE-ADMISSION-REFUSED map=10 sprite=%u heap=%u largestDMA=%u runnerHwm=%u\n",
            (unsigned)sprite,(unsigned)heap8(),(unsigned)largerDMA(),(unsigned)uxTaskGetStackHighWaterMark(nullptr));
        return false;
    }
    resident.fixtureTile=activeTile();resident.fixtureSprite=sprite;resident.fixtureSeq=seq;
    resident.playerFNV=EspNativeGameplayPlayerState_fingerprint();
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-ACTIVE-FIXTURE PASS map=10 route=spawn-north-v1 steps=%u seq=%u tile=%u angle=%u active=%u sprite=%u monsters=%u playerFNV=%08x heap=%u worker=idle immutable=1 closed=1\n", "[CYDTEST] W1 1042 %u %u %u %u %u %u %u %08x %u !\n"),
        steps,(unsigned)seq,(unsigned)resident.fixtureTile,(unsigned)v->viewAngle,count,
        (unsigned)sprite,(unsigned)monsters->count,(unsigned)resident.playerFNV,(unsigned)heap8());
    return true;
}
__attribute__((noinline)) bool prepareActiveFixture() {
    struct Hop {uint16_t from,to;uint8_t action,angle;};
    static constexpr Hop route[]={{665,665,4,64},{665,633,1,64},{633,601,1,64}};
    if(!activeBoundary(Idle)||!activeSettled()||activeTile()!=activeSpawn||
       EspPlayerView_view()->viewAngle!=128U||EspPlayerView_view()->destAngle!=128U)return false;
    // The true fresh-map renderer may already have activated a monster.
    // Accept that evidence, not an injected activation or arbitrary pose.
    if(EspNativeGameplayMonsterActivation_count())
        return captureActiveFixture(0U,EspNativeGameplayInput_peek()->sequence);
    for(unsigned i=0;i<sizeof(route)/sizeof(route[0]);++i) {
        const auto& hop=route[i];uint32_t seq=0;
        if(activeTile()!=hop.from||
           (hop.action==1U&&(!planActiveMove(hop.from,hop.to)||
             !(hop.from==activeSpawn?activeSpawnExit():emptyMoveTile(hop.from))||
             !emptyMoveTile(hop.to)))) {
            Serial.printf("[CYDTEST] PDM-ACTIVE-PATH-REFUSED map=10 step=%u tile=%u action=%u\n",i+1U,(unsigned)activeTile(),(unsigned)hop.action);
            return false;
        }
        if(!activeAction(hop.action,hop.action==4U?133:79,hop.action==1U?32:59,Idle,seq)||
           activeTile()!=hop.to||EspPlayerView_view()->viewAngle!=hop.angle||
           EspPlayerView_view()->destAngle!=hop.angle) {
            Serial.printf("[CYDTEST] PDM-ACTIVE-PATH-REFUSED map=10 step=%u reason=action-or-settle\n",i+1U);
            return false;
        }
        resident.playerFNV=EspNativeGameplayPlayerState_fingerprint();
        const unsigned count=EspNativeGameplayMonsterActivation_count();
        if(count)return captureActiveFixture(i+1U,seq);
    }
    Serial.println("[CYDTEST] PDM-ACTIVE-FIXTURE-REFUSED map=10 reason=no-render-activation-on-reviewed-route");
    return false;
}
__attribute__((noinline)) bool liveActiveTurn() {
    if(!resident.activeCase||resident.activeDone||!activeBoundary(Playing)||!activeSettled()||
       activeTile()!=resident.fixtureTile||!EspNativeGameplayMonsterActivation_isActive(resident.fixtureSprite))return false;
    const auto* turn=EspNativeGameplayMonsterTurn_view();
    const auto* v=EspPlayerView_view();
    const auto* lines=EspMapLineState_view();
    if(!turn||!v||!lines)return false;
    const unsigned scheduled=turn->scheduledTurns,attacks=turn->attackProbes,angle=v->viewAngle;
    const unsigned count=EspNativeGameplayMonsterActivation_count();
    const uint32_t pos=EspNativeGameplayMonsterPosition_fingerprint(),line=lines->stateFNV1a;
    const unsigned hp=EspNativeGameplayPlayerState_health();
    const int64_t start=esp_timer_get_time();uint32_t seq=0;
    if(!pos||!count||!activeAction(ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN,79,10,Playing,seq)) {
        Serial.println("[CYDTEST] PDM-ACTIVE-TURN-REFUSED map=10 reason=action-or-settle");return false;
    }
    turn=EspNativeGameplayMonsterTurn_view();v=EspPlayerView_view();lines=EspMapLineState_view();
    const uint32_t afterPos=EspNativeGameplayMonsterPosition_fingerprint();
    const auto* ret=EspNativeGameplayMonsterRetaliation_view();
    const auto* visual=EspNativeGameplayMonsterAttackVisual_view();
    if(!turn||!v||!lines||seq<=resident.fixtureSeq||activeTile()!=resident.fixtureTile||
       v->viewAngle!=angle||v->destAngle!=angle||lines->stateFNV1a!=line||
       turn->scheduledTurns!=scheduled+1U||turn->lastReason!=ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN||
       turn->attackProbes<attacks||!afterPos||(afterPos==pos&&turn->attackProbes==attacks)||
       EspNativeGameplayMonsterActivation_count()<count||EspNativeGameplayMonsterActivation_count()>activeMonsterCount||
       (turn->attackProbes>attacks&&(!ret||!visual||ret->lastResolvedProbe!=turn->attackProbes||
         !EspNativeGameplayMonsterAttackVisual_isProbeComplete(turn->attackProbes)))||
       EspNativeGameplayPlayerState_health()>hp||uxTaskGetStackHighWaterMark(nullptr)<1024U) {
        Serial.printf("[CYDTEST] PDM-ACTIVE-TURN-REFUSED map=10 reason=postcondition seq=%u hp=%u heap=%u runnerHwm=%u\n",
            (unsigned)seq,(unsigned)EspNativeGameplayPlayerState_health(),(unsigned)heap8(),(unsigned)uxTaskGetStackHighWaterMark(nullptr));return false;
    }
    resident.playerFNV=EspNativeGameplayPlayerState_fingerprint();resident.activeDone=true;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-ACTIVE-TURN PASS map=10 seq=%u tile=%u angle=%u sprite=%u activeBefore=%u activeAfter=%u scheduledBefore=%u scheduledAfter=%u attacksBefore=%u attacksAfter=%u posBefore=%08x posAfter=%08x hpBefore=%u hpAfter=%u playerFNV=%08x epoch=%u us=%u heap=%u playing=1 immutable=1 closed=1 settled=1 resolved=%u\n", "[CYDTEST] W1 1043 %u %u %u %u %u %u %u %u %u %u %08x %08x %u %u %08x %u %u %u %u !\n"),
        (unsigned)seq,(unsigned)resident.fixtureTile,angle,(unsigned)resident.fixtureSprite,count,
        (unsigned)EspNativeGameplayMonsterActivation_count(),scheduled,(unsigned)turn->scheduledTurns,attacks,(unsigned)turn->attackProbes,
        (unsigned)pos,(unsigned)afterPos,hp,(unsigned)EspNativeGameplayPlayerState_health(),(unsigned)resident.playerFNV,(unsigned)ctx.pinEpoch,
        (unsigned)(esp_timer_get_time()-start),(unsigned)heap8(),(unsigned)(ret?ret->lastResolvedProbe:0U));
    return true;
}

// P7m: keep the 512-byte SD/flash/font scratch and File lifetime outside
// the stack frame that enters the native gameplay/render coordinator.
__attribute__((noinline)) bool mainReadWitnesses() {
    if(!lockSD(ctx.mainMaxLockUs)){ctx.mainOK=false;return false;}
    uint8_t data[512];
    bool good=false;
    {
        File f=SD.open(ESP_ASSET_PACK_DEFAULT_PATH,FILE_READ);
        if(f) {good=f.read(data,sizeof(data))==sizeof(data);f.close();}
    }
    unlockSD();
    if(!good){ctx.mainOK=false;return false;}
    uint32_t hash=2166136261U;
    for(uint8_t v:data)hash=(hash^v)*16777619U;
    if(ctx.mainReads&&hash!=ctx.mainFNV){ctx.mainOK=false;return false;}
    ctx.mainFNV=hash;++ctx.mainReads;
    // Concurrent main-side logical flash read, distinct from worker raw range.
    // In the pinned case exercise real open/read/close ownership without
    // lending the worker a mutable PAK handle.
    if(ctx.pinEpoch) {
        if(EspAssetPack_isOpen()||!EspAssetPack_cydPdmPinValid(ctx.pinEpoch))return false;
        if(!ctx.pinRefusals) {
            if(EspAssetPack_open("/pdm-pin-negative.pak")||
               EspAssetPack_sourceProbeBegin("/junction.bsp")||
               EspAssetPack_mapFlashPrepare(9U)||
               EspAssetPack_mapFlashStage(9U)||
               EspAssetPack_residentEnd())return false;
            EspAssetPack_mapFlashDeactivate();
            if(!EspAssetPack_cydPdmPinValid(ctx.pinEpoch)||
               EspAssetPack_isOpen()||EspAssetPack_isSourceProbeActive())return false;
            ctx.pinRefusals=6U;
        }
        if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return false;
        ctx.leaseOpen=true;
    }
    const bool flashOK=EspAssetPack_readRange(&ctx.mainEntry,0U,data,64U)!=0;
    if(ctx.pinEpoch) {
        EspAssetPack_close();ctx.leaseOpen=false;
        if(!EspAssetPack_cydPdmPinValid(ctx.pinEpoch)||EspAssetPack_isOpen())return false;
        ++ctx.leaseCycles;
    }
    if(!flashOK){ctx.mainOK=false;return false;}
    hash=hashBytes(2166136261U,data,64U);
    if(ctx.mainFlashReads&&hash!=ctx.mainFlashFNV){ctx.mainOK=false;return false;}
    ctx.mainFlashFNV=hash;++ctx.mainFlashReads;
    // Real font owner, not a second raw SD probe. Its seek/read uses the
    // same gate as the music worker; hash and gameplay work stay outside it.
    if(ctx.fontSource) {
        if(!EspNativeFontSd_read(ctx.fontSource,0,data,54U)||
           hashBytes(2166136261U,data,54U)!=ctx.fontFNV){ctx.mainOK=false;return false;}
        ++ctx.fontReads;
    }
    return true;
}
__attribute__((noinline)) CydTestResult step(void*,uint8_t) {
    const unsigned s=state.load(std::memory_order_acquire);
    if(s==Failed)return CYD_TEST_FAIL;
    if(s==Done) {
        if(!ctx.workerOK||!ctx.mainOK||ctx.mainBursts<15U||ctx.mainReads!=ctx.mainBursts||
           ctx.queued!=2U||ctx.started!=2U||ctx.completed!=2U||ctx.matched!=2U||
           ctx.mainFlashReads!=ctx.mainBursts||!ctx.mixed||!ctx.musicPeak||
           (ctx.fontSource&&ctx.fontReads!=ctx.mainBursts)||
           (ctx.pinEpoch&&((resident.activeCase?!resident.activeDone:(ctx.liveTurns!=2U||(resident.map==1U&&ctx.liveMoves!=2U)))||ctx.leaseCycles!=ctx.mainBursts||ctx.pinRefusals!=6U||
             EspAssetPack_isOpen()||!EspAssetPack_cydPdmPinValid(ctx.pinEpoch)))||
           uxQueueMessagesWaiting(mailbox))
            return CYD_TEST_FAIL;
        const unsigned runnerHwm=(unsigned)uxTaskGetStackHighWaterMark(nullptr);
        if(ctx.pinEpoch&&runnerHwm<1024U) {
            Serial.printf("[CYDTEST] PDM-STACK-REFUSED map=%u runnerHwm=%u min=1024\n",(unsigned)resident.map,runnerHwm);
            return CYD_TEST_FAIL;
        }
        if(ctx.pinEpoch)Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-LEASE PASS epoch=%u cycles=%u refusals=%u closed=1 valid=1\n", "[CYDTEST] W1 1044 %u %u %u !\n"),
            (unsigned)ctx.pinEpoch,(unsigned)ctx.leaseCycles,(unsigned)ctx.pinRefusals);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-WORKER-SFX PASS sent=%u started=%u completed=%u matched=%u mixed=%u clipped=%u flashReads=%u mainFlashReads=%u musicPeak=%u mainFlashFNV=%08x rawPeak=%u musicLimited=%u fontReads=%u fontFNV=%08x\n", "[CYDTEST] W1 1045 %u %u %u %u %u %u %u %u %u %08x %u %u %u %08x !\n"),
            (unsigned)ctx.queued,(unsigned)ctx.started,(unsigned)ctx.completed,(unsigned)ctx.matched,
            (unsigned)ctx.mixed,(unsigned)ctx.clipped,(unsigned)ctx.flashReads,(unsigned)ctx.mainFlashReads,
            (unsigned)ctx.musicPeak,(unsigned)ctx.mainFlashFNV,(unsigned)ctx.rawPeak,
            (unsigned)ctx.musicLimited,(unsigned)ctx.fontReads,(unsigned)ctx.fontFNV);
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-WORKER-STREAM PASS submitted=%u txEvents=%u txBytes=%u overflow=%u dmaErrors=%u shortWrites=%u elapsedMs=%u maxGapUs=%u stackHwm=%u mainBursts=%u mainReads=%u mainMaxBusyUs=%u mainMaxLockUs=%u maxReadUs=%u maxLockUs=%u maxWriteUs=%u sourceFNV=%08x mainFNV=%08x runnerHwm=%u\n", "[CYDTEST] W1 1046 %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %08x %08x %u !\n"),
            (unsigned)ctx.submitted,(unsigned)ctx.txEvents,(unsigned)ctx.txBytes,(unsigned)ctx.overflow,
            (unsigned)ctx.errors,(unsigned)ctx.shortWrites,(unsigned)ctx.elapsedMs,(unsigned)ctx.maxGapUs,
            (unsigned)ctx.stackHwm,(unsigned)ctx.mainBursts,(unsigned)ctx.mainReads,(unsigned)ctx.mainMaxBusyUs,
            (unsigned)ctx.mainMaxLockUs,(unsigned)ctx.maxReadUs,(unsigned)ctx.maxLockUs,(unsigned)ctx.maxWriteUs,
            (unsigned)ctx.fnv,(unsigned)ctx.mainFNV,runnerHwm);
        return CYD_TEST_PASS;
    }
    if(s!=Playing){vTaskDelay(1);return CYD_TEST_AGAIN;}
    if(!mainReadWitnesses())return CYD_TEST_FAIL;
    if(ctx.mainBursts==1U||ctx.mainBursts==12U) {
        if(ctx.queued>=2U||xQueueSend(mailbox,&ctx.cues[ctx.queued],0)!=pdTRUE){ctx.mainOK=false;return CYD_TEST_FAIL;}
        ++ctx.queued;
    }
    const int64_t t=esp_timer_get_time();
    // Two actual render transactions replace part of the existing 450ms
    // CPU burst, rather than adding an unbounded competing workload.
    if(ctx.pinEpoch&&resident.activeCase&&ctx.mainBursts==3U) {
        if(!liveActiveTurn())return CYD_TEST_FAIL;
    }
    if(ctx.pinEpoch&&!resident.activeCase&&(ctx.mainBursts==3U||ctx.mainBursts==14U)) {
        if(!liveTurn())return CYD_TEST_FAIL;
    }
    if(ctx.pinEpoch&&!resident.activeCase&&resident.map==1U&&(ctx.mainBursts==6U||ctx.mainBursts==9U)) {
        if(!liveMove())return CYD_TEST_FAIL;
    }
    while(esp_timer_get_time()-t<burstUs) { asm volatile("nop"); }
    maxOf(ctx.mainMaxBusyUs,(uint32_t)(esp_timer_get_time()-t));++ctx.mainBursts;
    vTaskDelay(1);
    return CYD_TEST_AGAIN;
}
int stopWorker(bool withResident) {
    stop.store(true,std::memory_order_release);
    if(task) {
        const uint32_t t=millis();
        // An indefinitely blocked task can also appear suspended. Require
        // the terminal publication before checking the actual parked state.
        while(millis()-t<2500U) {
            const unsigned s=state.load(std::memory_order_acquire);
            if((s==Done||s==Failed)&&eTaskGetState(task)==eSuspended)break;
            vTaskDelay(1);
        }
        const unsigned s=state.load(std::memory_order_acquire);
        if((s!=Done&&s!=Failed)||eTaskGetState(task)!=eSuspended)abort();
        vTaskDelete(task);task=nullptr;
    }
    EspSdAudioGate::stop();
    if(mailbox){vQueueDelete(mailbox);mailbox=nullptr;}
    if(ctx.leaseOpen){EspAssetPack_close();ctx.leaseOpen=false;}
    if(ctx.pinEpoch) {
        // Worker is already joined. Never release the resident owner on a
        // failed pin handback.
        if(!EspAssetPack_cydPdmUnpin(ctx.pinEpoch))abort();
        ctx.pinEpoch=0U;
    }
    if(ctx.flashOwned){EspAssetPack_mapFlashDeactivate();ctx.flashOwned=false;}
    const uint32_t t=millis();
    while(ctx.heapBefore&&heap8()+512U<ctx.heapBefore&&millis()-t<500U)vTaskDelay(1);
    const uint32_t after=heap8();
    const bool owner=withResident ? (EspAssetPack_isResident()&&EspAssetPack_isMapFlashActive()) :
        (CydTestLive_idle()&&!EspAssetPack_isMapFlashActive());
    const bool idle=owner&&EspEntranceMusic_cydNativeIdle()&&!EspAssetPack_isOpen()&&
        !EspAssetPack_isSourceProbeActive()&&!task&&!EspSdAudioGate::active()&&!mailbox;
    state.store(Idle);
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-WORKER-CLEAN idle=%u heapBefore=%u heapAfter=%u\n", "[CYDTEST] W1 1047 %u %u %u !\n"),
        (unsigned)idle,(unsigned)ctx.heapBefore,(unsigned)after);
    return idle&&(!ctx.heapBefore||after+512U>=ctx.heapBefore);
}
// Historical nonresident P6 case retains its original guards and protocol.
int teardown(void*,uint8_t) { return stopWorker(false); }
CydTestResult residentSetup(void*,uint8_t id) {
    if((id<1U||id>4U)||task||EspSdAudioGate::active()||mailbox||state.load()!=Idle||xPortGetCoreID()!=1||
       resident.live.owns||!CydTestLive_idle()||!EspEntranceMusic_cydNativeIdle())return CYD_TEST_FAIL;
    ctx=Context{};ctx.mainOK=true;ctx.dmaCount=id==1U?baselineCount:compactCount;
    ctx.gainPct=id==1U?100U:kPdmMusicBoostPct;
    resident=ResidentContext{};resident.rootHeap=heap8();
    resident.map=id==4U?activeMap:(id==3U?1U:9U);resident.activeCase=id==4U;
    return CydTestLive_begin(&resident.live,resident.map,millis())?CYD_TEST_PASS:CYD_TEST_FAIL;
}
// Keep font header and cue setup out of the pre-worker fixture move frame.
__attribute__((noinline)) CydTestResult residentLaunch() {
    // First real engine SD owner witness: only Junction compact, with
    // a pre-validated font lease. Entrance keeps its tight P7e budget.
    if(resident.map==9U&&ctx.dmaCount==compactCount) {
        uint8_t header[54];uint32_t size=0;
        const uint32_t before=heap8();
        ctx.fontSource=EspNativeFontSd_probe("a.bmp",&size);
        if(ctx.fontSource!=ESP_NATIVE_FONT_SD_STANDARD||size<sizeof(header)||
           !EspNativeFontSd_read(ctx.fontSource,0,header,sizeof(header)))return CYD_TEST_FAIL;
        ctx.fontFNV=hashBytes(2166136261U,header,sizeof(header));
        ctx.heapBefore=heap8();
        Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-FONT-BASELINE source=%u bytes=54 fnv=%08x heapBefore=%u heapAfter=%u\n", "[CYDTEST] W1 1048 %u %08x %u %u !\n"),
            (unsigned)ctx.fontSource,(unsigned)ctx.fontFNV,(unsigned)before,(unsigned)ctx.heapBefore);
    }
    const uint32_t dma=largerDMA(),largest=larger8();
    if(ctx.heapBefore<61440U||dma<24576U) {
        Serial.printf("[CYDTEST] PDM-RESIDENT-REFUSED map=%u reason=preheap heapBefore=%u largest8=%u largestDMA=%u minHeap=61440 minDMA=24576\n",
            (unsigned)resident.map,(unsigned)ctx.heapBefore,(unsigned)largest,(unsigned)dma);
        return CYD_TEST_FAIL;
    }
    // Open a read-only logical lease on the actual resident flash cache.
    // No world service under this logical lease; only the pinned case
    // later admits two bounded rotations. Flash staging stays forbidden.
    if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return CYD_TEST_FAIL;
    ctx.leaseOpen=true;
    resident.epoch=EspAssetPack_verifiedFlashLeaseEpoch();
    if(!resident.epoch||!makeCue("5063.wav",5063U,0U,ctx.cues[0])||
       !makeCue("5045.wav",5045U,1U,ctx.cues[1]))return CYD_TEST_FAIL;
    // P7j: both compact maps use the pin, independent of the optional
    // synthetic font witness. Entrance does not pre-open another font.
    if(ctx.dmaCount==compactCount) {
        ctx.pinEpoch=EspAssetPack_cydPdmPin();
        if(!ctx.pinEpoch)return CYD_TEST_FAIL;
        EspAssetPack_close();ctx.leaseOpen=false;
        if(!EspAssetPack_cydPdmPinValid(ctx.pinEpoch))return CYD_TEST_FAIL;
    }
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-RESIDENT-READY PASS map=%u arenaFNV=%08lx playerFNV=%08lx epoch=%lu heapBefore=%u largest8=%u largestDMA=%u rootHeap=%u resident=1 gameplayService=paused checkpoint=none lease=%s workload=%s fixture=%u stackPolicy=%s\n", "[CYDTEST] W1 1086 %u %08lx %08lx %lu %u %u %u %u %s %s %u %s !\n"),
        (unsigned)resident.map,(unsigned long)CydTestFixture_witness(resident.map)->fnv,(unsigned long)resident.playerFNV,
        (unsigned long)resident.epoch,(unsigned)ctx.heapBefore,(unsigned)largest,(unsigned)dma,(unsigned)resident.rootHeap,ctx.pinEpoch?"pinned":"logical",ctx.pinEpoch?(resident.activeCase?"active-turn":(resident.map==1U?"turn-move-pair":"turn-pair")):"synthetic",(unsigned)(resident.activeCase?resident.fixtureTile:(resident.map==1U?moveOrigin:943U)),ctx.pinEpoch?"split-v1":"legacy");
    const auto launch=startWorker();
    if(launch!=CYD_TEST_PASS)return launch;
    resident.started=true;
    return CYD_TEST_AGAIN;
}
CydTestResult residentStep(void*,uint8_t) {
    if(!resident.started) {
        const auto s=CydTestLive_poll(&resident.live);
        if(s!=CYD_TEST_PASS)return s;
        ctx.heapBefore=heap8();
        if(!EspEntranceMusic_cydNativeIdle()||!EspAssetPack_isMapFlashActive()||
           !CydTestFixture_matchesResidentRuntime(&resident.live.source)) {
            Serial.printf("[CYDTEST] PDM-RESIDENT-REFUSED map=%u reason=owner heapBefore=%u\n",
                (unsigned)resident.map,(unsigned)ctx.heapBefore);
            return CYD_TEST_FAIL;
        }
        // Capture the immutable witness even if memory admission refuses.
        resident.playerFNV=EspNativeGameplayPlayerState_fingerprint();
        resident.baseline=true;
        if(resident.activeCase) {
            if(!prepareActiveFixture())return CYD_TEST_FAIL;
            ctx.heapBefore=heap8();
        } else if(resident.map==1U) {
            if(!fixtureMove(true)) {
                Serial.println("[CYDTEST] PDM-FIXTURE-REFUSED map=1 reason=pre-worker-native-move");
                return CYD_TEST_FAIL;
            }
            ctx.heapBefore=heap8();
        }
        return residentLaunch();
    }
    if(!EspAssetPack_isResident()||
       (ctx.pinEpoch ? !EspAssetPack_cydPdmPinValid(resident.epoch) :
        EspAssetPack_verifiedFlashLeaseEpoch()!=resident.epoch)||
       EspNativeGameplayPlayerState_fingerprint()!=resident.playerFNV)return CYD_TEST_FAIL;
    return step(nullptr,1U);
}
int residentTeardown(void*,uint8_t) {
    // Join and close the logical lease BEFORE checking or releasing the live
    // resident fixture. On partial setup failure, still release our owner.
    const bool workerClean=resident.live.active ? stopWorker(true) :
        (!task&&!EspSdAudioGate::active()&&!mailbox&&!ctx.leaseOpen&&!ctx.flashOwned&&
         state.load()==Idle&&EspEntranceMusic_cydNativeIdle());
    const bool immutable=resident.baseline&&resident.live.active&&
        CydTestFixture_matchesResidentRuntime(&resident.live.source)&&
        (resident.activeCase||EspNativeGameplayPlayerState_fingerprint()==resident.playerFNV);
    const bool worldClean=CydTestLive_release(&resident.live)!=0;
    const uint32_t after=heap8();
    const bool memory=resident.rootHeap&&after+512U>=resident.rootHeap;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-RESIDENT-CLEAN map=%u workerIdle=%u worldIdle=%u baseline=%u immutable=%u rootHeap=%u heapAfter=%u\n", "[CYDTEST] W1 1049 %u %u %u %u %u %u %u !\n"),
        (unsigned)resident.map,(unsigned)workerClean,(unsigned)worldClean,(unsigned)resident.baseline,(unsigned)immutable,
        (unsigned)resident.rootHeap,(unsigned)after);
    // A setup/stream failure remains FAIL; cleanup success is independent of
    // whether the probe reached its final assertion.
    return workerClean&&worldClean&&memory&&(!resident.baseline||immutable);
}
}
extern const CydTestSuite cydTestPdmWorkerSuite={
    "audio_pdm_worker",1U,25000U,setup,step,teardown,"AUDIO PDM CORE0",CYD_TEST_RUNTIME_ONLY,&ctx
};
extern const CydTestSuite cydTestPdmResidentSuite={
    "audio_pdm_resident",4U,60000U,residentSetup,residentStep,residentTeardown,
    "PDM RESIDENT",CYD_TEST_LIVE_GAMEPLAY,&resident
};
#endif
