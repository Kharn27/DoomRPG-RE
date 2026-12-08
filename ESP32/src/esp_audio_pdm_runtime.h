/* P8a: actual resident PCM music, separate Core0 producer. Included once
 * in esp_audio_entrance_music.cpp. Core1 alone owns world/PAK/intent FIFO.
 * The existing File is handed to the worker after header validation and
 * returned before close. Immutable flash ranges are pinned until join.
 * P8c: four raw PCM blocks of read-ahead, no mixed/SFX ring, raw PAK
 * access or gameplay call on Core0. Allocation is per-worker and guarded. */
enum PdmRuntimeState : uint32_t { RuntimeIdle,RuntimeStarting,RuntimePlaying,RuntimeDone,RuntimeFailed };
struct PdmRuntimeCue {
    EspPdmFlashRange pcm;
    uint32_t frames;
    uint16_t id;
    bool stopAll;
};
struct PdmRuntimeVoice {
    PdmRuntimeCue cue;
    uint32_t source,phase,next,output;
    bool active;
};
struct PdmRuntimeStats {
    uint32_t submitted,txEvents,overflow,dmaErrors,shortWrites,sdWaitMiss;
    uint32_t maxGapUs,maxReadUs,maxLockUs,maxWriteUs,stackHwm,clipped,musicLimited,mixLimited,mixOverRange;
    uint32_t heapDriver,largestDMA,rawPeak,musicPeak,loops;
    uint32_t reserveBytes,reserveDeferred,reserveEmpty,reserveRefills,maxRefillUs,musicReads;
    // Worker-owned cumulative reasons; no per-rejection UART on Core0.
    uint32_t sfxDropBusy,sfxDropOutput,sfxDropBounds,sfxDropFlash;
    uint16_t sfxLastBusy,sfxLastOutput,sfxLastBounds,sfxLastFlash;
};
static PdmRuntimeStats runtimeStats{};
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
static bool runtimeLastStopOk=false; // Core1 only, terminal witness after join
#endif
static TaskHandle_t runtimeTask=nullptr;
static QueueHandle_t runtimeMailbox=nullptr;
static uint32_t runtimePin=0;
static bool runtimeGate=false;
// Only the installed zero-fed I2S transport survives the boot handoff.
// Core1 accesses this queue only after the previous Core0 task is joined.
static QueueHandle_t runtimeParkedQueue=nullptr;
static std::atomic<bool> runtimeKeepOutput{false};
static void runtimeReleaseParkedOnCore0(void*) {
    if(gpio_reset_pin(kPdmPin)!=ESP_OK ||
       gpio_set_direction(kPdmPin,GPIO_MODE_INPUT)!=ESP_OK ||
       gpio_set_pull_mode(kPdmPin,GPIO_FLOATING)!=ESP_OK ||
       i2s_driver_uninstall(kPdmPort)!=ESP_OK)abort();
}
static void runtimeReleaseParked(){
    if(!runtimeParkedQueue)return;
    if(esp_ipc_call_blocking(0,runtimeReleaseParkedOnCore0,nullptr)!=ESP_OK)abort();
    runtimeParkedQueue=nullptr;
    printf("[PDM-BOOT] RELEASE driver=OFF\n");
}
static bool runtimeNonWorld(){return bootCreditsAudio||activeMenuTrack||activeIntroTrack;}
static std::atomic<uint32_t> runtimeState{RuntimeIdle},runtimeVolume{100U};
static std::atomic<bool> runtimeStopRequested{false};
// Core1 owns the modal lease; Core0 alone owns the PCM cursors and ACK.
// ResumeRequested also cancels a timed-out request. No second acquire
// can succeed until Core0 has acknowledged Running again.
enum PdmModalState : uint32_t { ModalRunning,ModalPauseRequested,ModalPaused,ModalResumeRequested };
static std::atomic<uint32_t> runtimeModalState{ModalRunning};
static std::atomic<uint32_t> runtimeModalSilent{0U},runtimeModalZero{0U};
static std::atomic<bool> runtimeModalExact{false};
static bool runtimeModalOwner=false; // Core1 only; survives SOUND OFF, not session replacement
static EspPdmModalWitness runtimeModalFrozen{}; // published by release ACK, immutable until next ACK

static std::atomic<uint32_t> runtimeFinished{0U},runtimeRejected{0U};
static void runtimeMax(uint32_t& dst,uint32_t v){if(v>dst)dst=v;}
static void runtimeReject(uint32_t& reason,uint16_t& lastId,uint16_t id) {
    ++reason;lastId=id;runtimeRejected.fetch_add(1U);
}
static void runtimeReport(const char* at,const char* why) {
    printf("[PDM-CORE0] %s reason=%s path=%s submitted=%u txEvents=%u overflow=%u dmaErrors=%u shortWrites=%u sdWaitMiss=%u maxGapUs=%u maxReadUs=%u maxLockUs=%u maxWriteUs=%u stackHwm=%u heap8=%u largestDMA=%u clipped=%u rawPeak=%u musicPeak=%u musicLimited=%u loops=%u reserveBytes=%u reserveDeferred=%u reserveEmpty=%u reserveRefills=%u maxRefillUs=%u mixLimited=%u mixOverRange=%u sfxDropBusy=%u sfxDropOutput=%u sfxDropBounds=%u sfxDropFlash=%u sfxLastBusy=%u sfxLastOutput=%u sfxLastBounds=%u sfxLastFlash=%u\n",
        at,why,path?path:"none",(unsigned)runtimeStats.submitted,(unsigned)runtimeStats.txEvents,
        (unsigned)runtimeStats.overflow,(unsigned)runtimeStats.dmaErrors,(unsigned)runtimeStats.shortWrites,
        (unsigned)runtimeStats.sdWaitMiss,(unsigned)runtimeStats.maxGapUs,(unsigned)runtimeStats.maxReadUs,
        (unsigned)runtimeStats.maxLockUs,(unsigned)runtimeStats.maxWriteUs,(unsigned)runtimeStats.stackHwm,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned)runtimeStats.largestDMA,
        (unsigned)runtimeStats.clipped,(unsigned)runtimeStats.rawPeak,(unsigned)runtimeStats.musicPeak,
        (unsigned)runtimeStats.musicLimited,(unsigned)runtimeStats.loops,
        (unsigned)runtimeStats.reserveBytes,(unsigned)runtimeStats.reserveDeferred,
        (unsigned)runtimeStats.reserveEmpty,(unsigned)runtimeStats.reserveRefills,
        (unsigned)runtimeStats.maxRefillUs,(unsigned)runtimeStats.mixLimited,(unsigned)runtimeStats.mixOverRange,
        (unsigned)runtimeStats.sfxDropBusy,(unsigned)runtimeStats.sfxDropOutput,
        (unsigned)runtimeStats.sfxDropBounds,(unsigned)runtimeStats.sfxDropFlash,
        (unsigned)runtimeStats.sfxLastBusy,(unsigned)runtimeStats.sfxLastOutput,
        (unsigned)runtimeStats.sfxLastBounds,(unsigned)runtimeStats.sfxLastFlash);
}
static bool runtimeEvents(QueueHandle_t q,bool measured) {
    i2s_event_t e{};
    for(unsigned n=0;n<40U&&xQueueReceive(q,&e,0)==pdTRUE;++n) {
        if(e.type==I2S_EVENT_DMA_ERROR)++runtimeStats.dmaErrors;
        if(!measured)continue;
        if(e.type==I2S_EVENT_TX_Q_OVF)++runtimeStats.overflow;
        if(e.type==I2S_EVENT_TX_DONE){++runtimeStats.txEvents;if(e.size!=kPdmBytes)++runtimeStats.dmaErrors;}
    }
    return runtimeStats.dmaErrors==0;
}
static bool runtimeWrite() {
    size_t written=0;
    const int64_t t=esp_timer_get_time();
    const auto e=i2s_write(kPdmPort,decoded,kPdmBytes,&written,pdMS_TO_TICKS(40));
    runtimeMax(runtimeStats.maxWriteUs,(uint32_t)(esp_timer_get_time()-t));
    if(written!=kPdmBytes)++runtimeStats.shortWrites;
    return e==ESP_OK&&written==kPdmBytes;
}
// The queue stores source PCM, never mixed audio. A blocked SD operation
// cannot stop SFX delivery or force a 40ms wait in every 21.77ms block.
struct PdmRuntimeReserve {
    uint8_t* bytes=nullptr;
    uint32_t source=0,play=0;
    unsigned head=0,count=0;
    unsigned capacity=4U; // unchanged default, optionally 8 for admitted gameplay
    uint8_t* tail() const {return bytes+((head+count)%capacity)*kPdmBytes;}
    void push(){++count;}
    void pop(uint8_t* out){
        memcpy(out,bytes+head*kPdmBytes,kPdmBytes);
        head=(head+1U)%capacity;--count;
    }
};
// Fingerprint only initialized queued blocks, in playback order. No extra
// PCM allocation; the snapshot is taken after fade-out, before ACK.
static EspPdmModalWitness runtimeModalCapture(const PdmRuntimeReserve& r) {
    EspPdmModalWitness v{};
    v.source=r.source;v.play=r.play;v.head=r.head;v.queued=r.count;
    v.reads=runtimeStats.musicReads;v.loops=runtimeStats.loops;v.pcmFNV=2166136261U;
    for(unsigned n=0;r.bytes&&n<r.count;++n){
        const uint8_t* b=r.bytes+((r.head+n)%r.capacity)*kPdmBytes;
        for(unsigned i=0;i<kPdmBytes;++i)v.pcmFNV=(v.pcmFNV^b[i])*16777619U;
    }
    return v;
}
static bool runtimeModalSame(const EspPdmModalWitness& a,const EspPdmModalWitness& b) {
    return a.source==b.source&&a.play==b.play&&a.head==b.head&&a.queued==b.queued&&
        a.reads==b.reads&&a.loops==b.loops&&a.pcmFNV==b.pcmFNV;
}
// Expanded reserve retains an additional 4 KiB live margin beyond the
// unchanged post-admission floor. Boot credits keep their validated budget.
static constexpr unsigned runtimeReserveCapacity(uint32_t heap,bool credits) {
    return !credits&&heap>=ESP_AUDIO_MUSIC_POST_MIN_HEAP8+8U*kPdmBytes+4096U+128U?8U:4U;
}
// Only called under the shared SD gate. The source cursor is distinct from
// the audible cursor, including when a prefetched block wraps the track.
static bool runtimeReadBlock(uint8_t* dst,uint32_t& cursor) {
    const int64_t start=esp_timer_get_time();
    uint32_t done=0;
    while(done<kPdmFrames) {
        if(cursor==wav.sampleFrames) {
            if(activeMenuTrack){memset(dst+done*2U,0,(kPdmFrames-done)*2U);break;}
            if(!musicFile.seek(wav.dataOffset))return false;
            cursor=0;
        }
        const uint32_t left=wav.sampleFrames-cursor,need=kPdmFrames-done,n=left<need?left:need;
        if(!n)return false;
        ++runtimeStats.musicReads;
        if(musicFile.read(dst+done*2U,n*2U)!=(int)(n*2U))return false;
        cursor+=n;done+=n;
    }
    runtimeMax(runtimeStats.maxReadUs,(uint32_t)(esp_timer_get_time()-start));
    return true;
}
static bool runtimeRefill(PdmRuntimeReserve& reserve,unsigned limit,unsigned waitMs) {
    const int64_t start=esp_timer_get_time();
    for(unsigned n=0;n<limit&&reserve.count<reserve.capacity;++n) {
        const int64_t wait=esp_timer_get_time();
        EspSdAudioGate::Guard guard(n?0U:waitMs);
        runtimeMax(runtimeStats.maxLockUs,(uint32_t)(esp_timer_get_time()-wait));
        if(!guard){++runtimeStats.reserveDeferred;break;}
        if(!runtimeReadBlock(reserve.tail(),reserve.source))return false;
        reserve.push();++runtimeStats.reserveRefills;
    }
    runtimeMax(runtimeStats.maxRefillUs,(uint32_t)(esp_timer_get_time()-start));
    return true;
}
static bool runtimeMusic(PdmRuntimeReserve& reserve) {
    const uint32_t volume=runtimeVolume.load(std::memory_order_acquire);
    if(reserve.bytes) {
        // Request a bounded checkpoint handoff before the last two blocks
        // disappear. The main writer can never monopolize a transaction.
        EspSdAudioGate::requestRefill(reserve.count<=2U);
        if(!runtimeRefill(reserve,2U,reserve.count<=2U?5U:0U))return false;
        if(!reserve.count){
            EspSdAudioGate::publishReserve(0U,true);
            memset(decoded,0,kPdmBytes);++runtimeStats.reserveEmpty;
            ++runtimeStats.sdWaitMiss;return true;
        }
        reserve.pop(decoded);
        EspSdAudioGate::publishReserve(reserve.count,true);
        EspSdAudioGate::requestRefill(reserve.count<=2U);
    } else {
        // Explicit low-memory fallback: keep playback admitted under the
        // existing floor, but bound the lock wait to one short slice.
        const int64_t wait=esp_timer_get_time();
        EspSdAudioGate::requestRefill(true);
        EspSdAudioGate::Guard guard(5U);
        runtimeMax(runtimeStats.maxLockUs,(uint32_t)(esp_timer_get_time()-wait));
        if(!guard){memset(decoded,0,kPdmBytes);++runtimeStats.sdWaitMiss;return true;}
        if(!runtimeReadBlock(decoded,reserve.source))return false;
        EspSdAudioGate::requestRefill(false);
    }
    for(uint32_t i=0;i<kPdmFrames;++i) {
        if(reserve.play==wav.sampleFrames){
            if(activeMenuTrack){EspPdmMix_put(decoded+i*2U,0);continue;}
            reserve.play=0;++runtimeStats.loops;
        }
        uint8_t* out=decoded+i*2U;
        const int16_t source=EspPdmMix_get(out);
        runtimeMax(runtimeStats.rawPeak,EspPdmMix_abs(source));
        const int16_t scaled=EspPdmMix_musicGain(source,runtimeStats.loops?2205U:reserve.play,
            volume,EspPdmMix_routeGain(bootCreditsAudio),&runtimeStats.musicLimited);
        runtimeMax(runtimeStats.musicPeak,EspPdmMix_abs(scaled));
        EspPdmMix_put(out,scaled);++reserve.play;
    }
    return true;
}
static void runtimeMix(PdmRuntimeVoice (&voices)[kGenericSfxVoiceCount]) {
    PdmRuntimeCue c{};
    for(unsigned n=0;n<4U&&xQueueReceive(runtimeMailbox,&c,0)==pdTRUE;++n) {
        if(c.stopAll){for(auto& v:voices)v.active=false;continue;}
        PdmRuntimeVoice* voice=nullptr;
        for(auto& v:voices)if(!v.active){voice=&v;break;}
        const uint32_t output=EspNativeSfxPcm_outputFrames(c.frames,kRate);
        if(!voice){runtimeReject(runtimeStats.sfxDropBusy,runtimeStats.sfxLastBusy,c.id);continue;}
        if(!output){runtimeReject(runtimeStats.sfxDropOutput,runtimeStats.sfxLastOutput,c.id);continue;}
        *voice=PdmRuntimeVoice{};voice->cue=c;voice->output=output;voice->active=true;
    }
    bool any=false;for(const auto& v:voices)if(v.active)any=true;
    if(!any)return;
    EspPdmMix_widen(decoded,kPdmFrames);
    for(auto& v:voices) {
        if(!v.active)continue;
        uint32_t cached=UINT32_MAX,count=0;
        for(uint32_t i=0;i<kPdmFrames&&v.next<v.output;++i) {
            if(v.source>=v.cue.frames){
                v.active=false;runtimeReject(runtimeStats.sfxDropBounds,runtimeStats.sfxLastBounds,v.cue.id);break;
            }
            if(cached==UINT32_MAX||v.source-cached>=count) {
                cached=v.source;const uint32_t left=v.cue.frames-cached;
                count=left<kSfxReadBytes/2U?left:kSfxReadBytes/2U;
                if(!EspPdmFlash_read(v.cue.pcm,cached*2U,raw,count*2U)){
                    v.active=false;runtimeReject(runtimeStats.sfxDropFlash,runtimeStats.sfxLastFlash,v.cue.id);break;
                }
            }
            EspPdmMix_accumulate(decoded+i*4U,
                EspPdmMix_get(raw+(v.source-cached)*2U),EspNativeSfxPcm_gainDiv(v.cue.id));
            ++v.next;v.phase+=8000U;
            if(v.phase>=kRate){v.phase-=kRate;++v.source;}
        }
        if(v.active&&v.next==v.output){v.active=false;runtimeFinished.fetch_add(1U);}
    }
    EspPdmMix_finish(decoded,kPdmFrames,&runtimeStats.mixLimited,
        &runtimeStats.mixOverRange,&runtimeStats.clipped);
}
static void runtimeWorker(void*) {
    constexpr uint32_t dmaCount=4U;
    QueueHandle_t q=runtimeParkedQueue;
    runtimeParkedQueue=nullptr;
    const bool reused=q!=nullptr;
    bool installed=reused,routed=reused,ok=false,titleDrained=false;
    PdmRuntimeReserve reserve;
    const char* why="install";
    do {
        if(xPortGetCoreID()!=0||runtimeStopRequested.load())break;
        i2s_config_t cfg{};
        cfg.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);
        cfg.sample_rate=kRate;cfg.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
        cfg.channel_format=I2S_CHANNEL_FMT_ONLY_LEFT;
        cfg.communication_format=I2S_COMM_FORMAT_STAND_I2S;
        cfg.dma_buf_count=dmaCount;cfg.dma_buf_len=kPdmFrames;
        cfg.tx_desc_auto_clear=true;cfg.use_apll=false;
        if(!reused){
            if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK||rtc_gpio_deinit(kPdmPin)!=ESP_OK)break;
            if(i2s_driver_install(kPdmPort,&cfg,40,&q)!=ESP_OK)break;
            installed=true;
        } else if(!runtimeEvents(q,false))break;
        runtimeStats.heapDriver=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        runtimeStats.largestDMA=heap_caps_get_largest_free_block(MALLOC_CAP_DMA);
        why="heap_guard";
        if(!q||!EspAudioMusic_heapAfterRingOk(1,runtimeStats.heapDriver,
            heap_caps_get_largest_free_block(MALLOC_CAP_8BIT))||runtimeStats.largestDMA<16384U)break;
        // Keep the 45 KiB free-heap and 16 KiB contiguous floors unchanged.
        const unsigned preferred=runtimeReserveCapacity(runtimeStats.heapDriver,bootCreditsAudio);
        // Retry the original four-block allocation if the expanded one
        // cannot preserve both measured floors and its extra live margin.
        for(unsigned capacity=preferred;capacity>=4U;capacity-=4U) {
            const uint32_t reserveBytes=capacity*kPdmBytes;
            const uint32_t extra=capacity==8U?4096U:0U;
            if(heap_caps_get_free_size(MALLOC_CAP_8BIT)<ESP_AUDIO_MUSIC_POST_MIN_HEAP8+reserveBytes+extra+128U)continue;
            reserve.bytes=(uint8_t*)heap_caps_malloc(reserveBytes,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
            if(reserve.bytes&&(!EspAudioMusic_heapAfterRingOk(1,
                heap_caps_get_free_size(MALLOC_CAP_8BIT),
                heap_caps_get_largest_free_block(MALLOC_CAP_8BIT))||
                heap_caps_get_free_size(MALLOC_CAP_8BIT)<ESP_AUDIO_MUSIC_POST_MIN_HEAP8+extra||
                heap_caps_get_largest_free_block(MALLOC_CAP_DMA)<16384U)){
                heap_caps_free(reserve.bytes);reserve.bytes=nullptr;
            }
            if(reserve.bytes){reserve.capacity=capacity;break;}
        }
        runtimeStats.reserveBytes=reserve.bytes?reserve.capacity*kPdmBytes:0U;
        EspSdAudioGate::setReserveCapacity(reserve.bytes?reserve.capacity:4U);
        why="reserve-prime";
        if(reserve.bytes&&(!runtimeRefill(reserve,reserve.capacity,40U)||
            reserve.count!=reserve.capacity))break;
        EspSdAudioGate::publishReserve(reserve.count,reserve.bytes!=nullptr);
        runtimeStats.heapDriver=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        runtimeStats.largestDMA=heap_caps_get_largest_free_block(MALLOC_CAP_DMA);
        why="prime";memset(decoded,0,kPdmBytes);
        bool primed=true;
        for(unsigned n=0;n<dmaCount;++n)if(!runtimeWrite()||!runtimeEvents(q,false)){primed=false;break;}
        if(!primed||!runtimeEvents(q,false))break;
        i2s_pin_config_t pins{};
        pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;
        pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;pins.data_out_num=kPdmPin;
        if(!reused){routed=true;if(i2s_set_pin(kPdmPort,&pins)!=ESP_OK)break;}
        else printf("[PDM-BOOT] REUSE driver=ON pin=unchanged core=0\n");
        printf("[PDM-CORE0] PLAY core=0 rate=22050 gain=%u dmaCount=4 dmaFrames=480 stackBytes=4096 heapDriver=%u largestDMA=%u sourceFrames=%u pinEpoch=%u path=%s reserveBytes=%u\n",
            (unsigned)EspPdmMix_routeGain(bootCreditsAudio),(unsigned)runtimeStats.heapDriver,(unsigned)runtimeStats.largestDMA,
            (unsigned)wav.sampleFrames,(unsigned)runtimePin,path,(unsigned)runtimeStats.reserveBytes);
        runtimeStats.maxWriteUs=0;
        runtimeState.store(RuntimePlaying,std::memory_order_release);
        uint32_t reportAt=millis()+10000U;
        int64_t prior=esp_timer_get_time();
        PdmRuntimeVoice voices[kGenericSfxVoiceCount]{};
        why="stream";
        bool modalFrozen=false;
        while(!runtimeStopRequested.load(std::memory_order_acquire)) {
            if(!runtimeEvents(q,true))break;
            const uint32_t modal=runtimeModalState.load(std::memory_order_acquire);
            const bool silent=modal==ModalPaused;
            const bool fadeOut=modal==ModalPauseRequested;
            const bool fadeIn=modal==ModalResumeRequested&&modalFrozen;
            if(silent) {
                // No runtimeMusic/refill/read/seek here. Keep flash SFX and
                // the installed PDM transport alive; this is not starvation.
                memset(decoded,0,kPdmBytes);
            } else {
                if(fadeIn) {
                    const bool exact=runtimeModalSame(runtimeModalFrozen,runtimeModalCapture(reserve));
                    runtimeModalExact.store(exact,std::memory_order_release);
                    if(!exact){why="modal-cursor";break;}
                    EspSdAudioGate::publishReserve(reserve.count,reserve.bytes!=nullptr);
                }
                const uint32_t misses=runtimeStats.sdWaitMiss;
                if(!runtimeMusic(reserve))break;
                if((fadeIn||fadeOut)&&runtimeStats.sdWaitMiss!=misses){why="modal-sd-miss";break;}
                if(fadeOut||fadeIn)for(uint32_t i=0;i<kPdmFrames;++i){
                    uint8_t* sample=decoded+2U*i;
                    EspPdmMix_put(sample,EspPdmMix_fadeOut(EspPdmMix_get(sample),
                        fadeOut?i:kPdmFrames-1U-i,kPdmFrames));
                }
            }
            if (!runtimeNonWorld()) runtimeMix(voices);
            bool zero=silent;
            if(silent)for(unsigned i=0;i<kPdmBytes;++i)if(decoded[i]){zero=false;break;}
            EspPdmMix_monoPairs(decoded,kPdmFrames);
            if(!runtimeWrite()||!runtimeEvents(q,true))break;
            runtimeStats.submitted+=kPdmFrames;
            if(silent){
                runtimeModalSilent.fetch_add(1U,std::memory_order_relaxed);
                if(zero)runtimeModalZero.fetch_add(1U,std::memory_order_relaxed);
            }
            if(fadeOut){
                // All SD guards from runtimeMusic have left scope. Hide the
                // frozen reserve from SAVE prefill waiters without freeing it.
                EspSdAudioGate::requestRefill(false);
                EspSdAudioGate::publishReserve(0U,false);
                runtimeModalFrozen=runtimeModalCapture(reserve);
                modalFrozen=true;
                uint32_t expected=ModalPauseRequested;
                runtimeModalState.compare_exchange_strong(expected,ModalPaused,
                    std::memory_order_release,std::memory_order_relaxed);
            }else if(modal==ModalResumeRequested){
                modalFrozen=false;
                runtimeModalState.store(ModalRunning,std::memory_order_release);
            }
            if(activeMenuTrack&&EspPdmMix_titleDrained(wav.sampleFrames,runtimeStats.submitted,kPdmFrames,dmaCount)){
#if !defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER
                titleDrained=!bootCreditsAudio;
#endif
                ok=true;break;
            }
            const int64_t now=esp_timer_get_time();
            runtimeMax(runtimeStats.maxGapUs,(uint32_t)(now-prior));prior=now;
            if((int32_t)(millis()-reportAt)>=0){
                reportAt=millis()+10000U;runtimeStats.stackHwm=(uint32_t)uxTaskGetStackHighWaterMark(nullptr);
                runtimeReport("STREAM","live");
            }
        }
        ok=ok||runtimeStopRequested.load(std::memory_order_acquire);
        // Credits and confirmed START share the bounded non-world drain.
        // Natural title EOF already submitted a complete silent DMA reserve.
        // Gameplay/intermission join semantics remain unchanged.
        if(ok&&(bootCreditsAudio||(activeMenuTrack&&!titleDrained&&
            runtimeKeepOutput.load(std::memory_order_acquire)))){
            constexpr uint32_t fadeBlocks=2U;
            uint32_t faded=0,zeros=0;
            for(uint32_t n=0;n<fadeBlocks;++n){
                if(!runtimeEvents(q,true)||!runtimeMusic(reserve))break;
                for(uint32_t i=0;i<kPdmFrames;++i){
                    uint8_t* sample=decoded+2U*i;
                    EspPdmMix_put(sample,EspPdmMix_fadeOut(EspPdmMix_get(sample),
                        n*kPdmFrames+i,fadeBlocks*kPdmFrames));
                }
                EspPdmMix_monoPairs(decoded,kPdmFrames);
                if(!runtimeWrite()||!runtimeEvents(q,true))break;
                runtimeStats.submitted+=kPdmFrames;++faded;
            }
            // Replace the entire DMA reserve by silence before disconnect.
            memset(decoded,0,kPdmBytes);
            for(uint32_t n=0;n<dmaCount;++n){
                if(!runtimeWrite()||!runtimeEvents(q,true))break;
                runtimeStats.submitted+=kPdmFrames;++zeros;
            }
            ok=faded==fadeBlocks&&zeros==dmaCount;
            why=bootCreditsAudio?"credits-drain":"title-drain";
            printf(bootCreditsAudio?"[CREDITSMUSIC] DRAIN %s fadeBlocks=%u/2 zeroBlocks=%u/4\n":
                "[MENUMUSIC] DRAIN %s fadeBlocks=%u/2 zeroBlocks=%u/4\n",
                ok?"PASS":"FAIL",(unsigned)faded,(unsigned)zeros);
        }
    } while(false);
    EspSdAudioGate::requestRefill(false);
    EspSdAudioGate::publishReserve(0U,false);
    const bool park=ok&&installed&&routed&&(titleDrained||
        ((bootCreditsAudio||activeMenuTrack)&&runtimeKeepOutput.load(std::memory_order_acquire)));
    if(park){
        // tx_desc_auto_clear and the full zero drain keep PDM silence while
        // engine startup owns SD exclusively. No worker/file/gate survives.
        runtimeParkedQueue=q;
        printf("[PDM-BOOT] PARK driver=ON pin=unchanged silence=DMA\n");
    }else{
        if(routed&&(gpio_reset_pin(kPdmPin)!=ESP_OK||gpio_set_direction(kPdmPin,GPIO_MODE_INPUT)!=ESP_OK||
           gpio_set_pull_mode(kPdmPin,GPIO_FLOATING)!=ESP_OK))abort();
        if(installed&&i2s_driver_uninstall(kPdmPort)!=ESP_OK)abort();
    }
    if(reserve.bytes){heap_caps_free(reserve.bytes);reserve.bytes=nullptr;}
    runtimeStats.stackHwm=(uint32_t)uxTaskGetStackHighWaterMark(nullptr);
    runtimeReport("FINAL",ok?"stop":why);
    runtimeState.store(ok?RuntimeDone:RuntimeFailed,std::memory_order_release);
    vTaskSuspend(nullptr);abort();
}
// Core1 only. No worker access to native intent counters.
static void runtimeCollect() {
    sfxPlayedCount+=runtimeFinished.exchange(0U);
    const uint32_t rejected=runtimeRejected.exchange(0U);
    sfxRejectedCount+=rejected;
    for(uint32_t n=0;n<rejected;++n)EspNativeAudioIntent_notePlaybackDrop();
}
static void runtimeJoin() {
    if(runtimeTask) {
        runtimeStopRequested.store(true,std::memory_order_release);
        const uint32_t start=millis();
        while(millis()-start<2500U) {
            const uint32_t state=runtimeState.load(std::memory_order_acquire);
            if((state==RuntimeDone||state==RuntimeFailed)&&eTaskGetState(runtimeTask)==eSuspended)break;
            vTaskDelay(1);
        }
        const auto state=runtimeState.load(std::memory_order_acquire);
        if((state!=RuntimeDone&&state!=RuntimeFailed)||eTaskGetState(runtimeTask)!=eSuspended)abort();
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        runtimeLastStopOk=state==RuntimeDone;
#endif
        vTaskDelete(runtimeTask);runtimeTask=nullptr;
    }
    runtimeCollect();
    loops=runtimeStats.loops;
    if(runtimeMailbox){vQueueDelete(runtimeMailbox);runtimeMailbox=nullptr;}
    if(runtimeGate){EspSdAudioGate::stop();runtimeGate=false;}
    if(runtimePin){if(!EspAssetPack_pdmUnpin(runtimePin))abort();runtimePin=0;}
    runtimeModalState.store(ModalRunning,std::memory_order_release);
    runtimeState.store(RuntimeIdle,std::memory_order_release);
}
static bool runtimeBegin() {
    if(runtimeTask||runtimePin||runtimeGate||runtimeMailbox||xPortGetCoreID()!=1||
       !fileOpen||!wav.sampleFrames||(!runtimeNonWorld()&&!EspAssetPack_isResident())||EspAssetPack_isOpen()||
       heap_caps_get_largest_free_block(MALLOC_CAP_DMA)<24576U)return false;
    if (!runtimeNonWorld()) {
        if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return false;
        runtimePin=EspAssetPack_pdmPin();
        EspAssetPack_close();
        if(!runtimePin)return false;
    }
    runtimeStats=PdmRuntimeStats{};
    runtimeModalState.store(ModalRunning);
    runtimeModalSilent.store(0U);runtimeModalZero.store(0U);runtimeModalExact.store(false);
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    runtimeLastStopOk=false;
#endif
    runtimeFinished.store(0);runtimeRejected.store(0);
    runtimeVolume.store(EspAudioTrackVolume_effectivePercent(activeGameplayTrack,EspNativeAudioIntent_musicVolumePercent()));
    runtimeKeepOutput=false;
    runtimeStopRequested.store(false);runtimeState.store(RuntimeStarting);
    runtimeMailbox=xQueueCreate(4U,sizeof(PdmRuntimeCue));
    if(runtimeMailbox)runtimeGate=EspSdAudioGate::start();
    if(!runtimeMailbox||!runtimeGate||
       xTaskCreatePinnedToCore(runtimeWorker,"pdm_game",4096U,nullptr,2,&runtimeTask,0)!=pdPASS) {
        runtimeJoin();
        printf("[PDM-CORE0] ADMISSION-FAIL stage=task-or-gate heap8=%u\n",(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
        return false;
    }
    const uint32_t start=millis();
    while(millis()-start<1500U&&runtimeState.load(std::memory_order_acquire)==RuntimeStarting)vTaskDelay(1);
    if(runtimeState.load(std::memory_order_acquire)!=RuntimePlaying){runtimeJoin();printf("[PDM-CORE0] ADMISSION-FAIL stage=worker heap8=%u\n",(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));return false;}
    dacEnabled=false;
    return true;
}
// Core1 only: return the first failed prerequisite, or nullptr on success.
static const char* runtimeCue(uint16_t id,PdmRuntimeCue& cue) {
    if(id<5042U||id>5138U)return "runtime_id";
    if(!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return "runtime_pak_open";
    char name[16];snprintf(name,sizeof(name),"%04u.wav",(unsigned)id);
    uint8_t header[512];
    EspAssetPackEntry e{};EspNativeSfxWavInfo w{};
    const char* reason=nullptr;
    if(!EspAssetPack_findEntry(name,&e)||(e.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)||e.size<44U)
        reason="runtime_entry";
    else {
        const uint32_t n=e.size<sizeof(header)?e.size:sizeof(header);
        if(!EspAssetPack_readRange(&e,0U,header,n))reason="runtime_header_read";
        else if(EspNativeSfxWav_probe(header,n,e.size,&w)!=ESP_NATIVE_SFX_WAV_PCM||
           w.formatTag!=1U||w.channels!=1U||w.sampleRate!=8000U||w.bitsPerSample!=16U||
           w.blockAlign!=2U||!w.sampleFrames||w.dataBytes!=w.sampleFrames*2U)
            reason="runtime_pcm";
        else if(!EspAssetPack_pdmFlashRange(name,w.dataOffset,w.dataBytes,&cue.pcm))
            reason="runtime_range";
    }
    EspAssetPack_close();
    if(!reason){cue.frames=w.sampleFrames;cue.id=id;}
    return reason;
}
static bool runtimePoll(bool effects) {
    runtimeCollect();
    if(runtimeState.load(std::memory_order_acquire)!=RuntimePlaying||
       (!runtimeNonWorld()&&!EspAssetPack_pdmPinValid(runtimePin)))return false;
    runtimeVolume.store(EspAudioTrackVolume_effectivePercent(activeGameplayTrack,EspNativeAudioIntent_musicVolumePercent()),
        std::memory_order_release);
    if(runtimeNonWorld()||!effects||EspAssetPack_isSourceProbeActive())return true;
    for(unsigned n=0;n<4U&&uxQueueSpacesAvailable(runtimeMailbox);++n) {
        EspNativeAudioIntent next{};
        if(!EspNativeAudioIntent_nextAfter(sfxSeenSequence,&next))break;
        PdmRuntimeCue cue{};
        const char* rejection=nullptr;
        if(next.flags&ESP_NATIVE_AUDIO_STOP_ALL_FLAG)cue.stopAll=true;
        else {
            if(EspAssetPack_isOpen())break; // FIFO remains pending across modal lease
            rejection=runtimeCue(next.resourceId,cue);
        }
        if(!rejection) {
            if(xQueueSend(runtimeMailbox,&cue,0)!=pdTRUE)break;
            if(!cue.stopAll)printf("[PDM-CORE0] CUE seq=%u id=%u frames=%u\n",
                (unsigned)next.sequence,(unsigned)cue.id,(unsigned)cue.frames);
        } else pdmDrop(next.resourceId,rejection);
        EspNativeAudioIntent_noteConsumerGap(sfxSeenSequence,next.sequence);
        sfxSeenSequence=next.sequence;EspNativeAudioIntent_acknowledgeThrough(sfxSeenSequence);
    }
    return true;
}
static bool runtimeService(bool gameplayActive,bool sdReady,bool soundOn) {
    EspNativeMonsterAmbience_service(millis(),gameplayActive&&sdReady,
        gameplayActive&&sdReady&&soundOn&&!EspNativeGameplayDialog_isActive()&&
        !EspNativeGameplayHub_isActive()&&!EspNativeGameplayPassword_isActive()&&
        !EspNativeGameplayMonsterAttackVisual_isBusy()&&!EspNativeGameplayMonsterActiveSequence_isBusy());
    return runtimePoll(activeGameplayTrack!=ESP_AUDIO_LOADING_TRACK_M_INTER);
}
