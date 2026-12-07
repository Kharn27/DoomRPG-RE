/* Internal implementation included once by esp_audio_entrance_music.cpp
 * inside its anonymous namespace. The existing main task remains the
 * sole SD/PAK/intent owner. No extra task, PCM ring or ISR callback. */
#include "esp_audio_pdm_budget.h"
constexpr uint32_t kPdmFrames=480U,kPdmBytes=kPdmFrames*2U;
static_assert((kPdmFrames&1U)==0U,"classic mono FIFO sample pairs");
constexpr i2s_port_t kPdmPort=I2S_NUM_0;
constexpr gpio_num_t kPdmPin=GPIO_NUM_26;
static_assert(kPdmBytes<=sizeof(decoded),"reuse existing audio scratch");
static_assert(kSfxReadBytes<=sizeof(raw),"reuse SFX read scratch");
struct GameplayPdm {
    QueueHandle_t events;
    bool installed,routed;
    uint32_t dmaCount,credits,pending,submitted,txEvents,overflows,dmaErrors,shortWrites;
    uint32_t urgentPumps,budgetHits,maxDebtAfter,fullRefills;
    uint32_t catchUps,maxCredits,gapsOverReserve;
    uint32_t startMs,lastPumpMs,maxPumpGapMs,reportMs,maxReadUs,maxPumpUs,clipped;
    uint32_t heapOpen,heapDriver,largestDriver;
    uint32_t rawPeak,musicPeak,prefixFrames,prefixFNV,musicLimited;
    uint16_t musicGainPct;
    uint8_t effectiveVolume;
    uint64_t readUs,prepareUs,writeUs;
};
static GameplayPdm pdm{};
static bool pdmLive(){return pdm.installed && pdm.routed;}
static bool pdmMenuDone(){return activeMenuTrack && !pdm.pending &&
    EspPdmMix_titleDrained(wav.sampleFrames,pdm.submitted,kPdmFrames,pdm.dmaCount); }
static bool pdmEvents(bool measured) {
    i2s_event_t event{};
    for(unsigned i=0;i<32U && xQueueReceive(pdm.events,&event,0)==pdTRUE;++i) {
        if(event.type==I2S_EVENT_DMA_ERROR)++pdm.dmaErrors;
        if(!measured)continue;
        if(event.type==I2S_EVENT_TX_Q_OVF) {
            ++pdm.overflows;
            // Legacy driver reports that its free-descriptor queue was full.
            // Restore its saturated credit witness even after lost EOF events.
            pdm.credits=EspPdmBudget_credit(pdm.credits,pdm.dmaCount,true);
        }
        if(event.type==I2S_EVENT_TX_DONE) {
            if(event.size!=kPdmBytes){++pdm.dmaErrors;continue;}
            ++pdm.txEvents;
            pdm.credits=EspPdmBudget_credit(pdm.credits,pdm.dmaCount,false);
        }
    }
    return pdm.dmaErrors==0U;
}
static void pdmReport(const char* at) {
    printf("[PDM-GAME] %s path=%s elapsedMs=%u submitted=%u txEvents=%u overflow=%u dmaErrors=%u shortWrites=%u pending=%u loops=%u maxPumpGapMs=%u maxPumpUs=%u maxReadUs=%u readUs=%llu prepareUs=%llu writeUs=%llu clippedMix=%u sfx=%u rejected=%u heap8=%u largest8=%u catchUps=%u maxCredits=%u gapsOverReserve=%u dmaCount=%u urgentPumps=%u budgetHits=%u maxDebtAfter=%u fullRefills=%u rawPeak=%u musicPeak=%u effectiveVolume=%u prefixFrames=%u prefixFNV=%08x musicGainPct=%u musicLimited=%u\n",
        at,path?path:"none",(unsigned)(millis()-pdm.startMs),(unsigned)pdm.submitted,
        (unsigned)pdm.txEvents,(unsigned)pdm.overflows,(unsigned)pdm.dmaErrors,(unsigned)pdm.shortWrites,
        (unsigned)pdm.pending,(unsigned)loops,(unsigned)pdm.maxPumpGapMs,(unsigned)pdm.maxPumpUs,
        (unsigned)pdm.maxReadUs,(unsigned long long)pdm.readUs,(unsigned long long)pdm.prepareUs,
        (unsigned long long)pdm.writeUs,(unsigned)pdm.clipped,(unsigned)sfxPlayedCount,(unsigned)sfxRejectedCount,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
        (unsigned)pdm.catchUps,(unsigned)pdm.maxCredits,(unsigned)pdm.gapsOverReserve,
        (unsigned)pdm.dmaCount,(unsigned)pdm.urgentPumps,(unsigned)pdm.budgetHits,
        (unsigned)pdm.maxDebtAfter,(unsigned)pdm.fullRefills,
        (unsigned)pdm.rawPeak,(unsigned)pdm.musicPeak,(unsigned)pdm.effectiveVolume,
        (unsigned)pdm.prefixFrames,(unsigned)pdm.prefixFNV,
        (unsigned)pdm.musicGainPct,(unsigned)pdm.musicLimited);
}
static void pdmStop() {
    if(pdm.routed) {
        if(gpio_reset_pin(kPdmPin)!=ESP_OK ||
           gpio_set_direction(kPdmPin,GPIO_MODE_INPUT)!=ESP_OK ||
           gpio_set_pull_mode(kPdmPin,GPIO_FLOATING)!=ESP_OK)abort();
        pdm.routed=false;
    }
    if(pdm.installed) {
        if(i2s_driver_uninstall(kPdmPort)!=ESP_OK)abort();
        pdm.installed=false;pdm.events=nullptr;
    }
}
static bool pdmBegin() {
    pdm=GameplayPdm{};pdm.prefixFNV=2166136261U;pdm.startMs=millis();
    // P7f: raise all PCM music routes, leaving the SFX gains untouched.
    // The existing bounded soft knee limits peaks before the mix.
    pdm.musicGainPct=kPdmMusicBoostPct;
    pdm.heapOpen=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    // Keep an existing title idle bias through driver allocation/priming.
    // Other cooperative routes retain their original admission sequence.
    const bool titleBias=activeMenuTrack&&dacEnabled;
    if(!titleBias){
        if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK)return false;
        dacEnabled=false;
        if(rtc_gpio_deinit(kPdmPin)!=ESP_OK)return false;
    }
    i2s_config_t config{};
    config.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);
    config.sample_rate=kRate;
    config.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
    // Classic ESP32 mono TX FIFO uses swapped 16-bit sample pairs.
    config.channel_format=I2S_CHANNEL_FMT_ONLY_LEFT;
    config.communication_format=I2S_COMM_FORMAT_STAND_I2S;
    pdm.dmaCount=EspPdmBudget_count(pdm.heapOpen);
    config.dma_buf_len=kPdmFrames;
    config.tx_desc_auto_clear=true;config.use_apll=false;
    // IDF 4.4.7 default PDM conversion; avoid broken TX-only upsample setter.
    for(;;) {
        config.dma_buf_count=pdm.dmaCount;
        if(i2s_driver_install(kPdmPort,&config,40,&pdm.events)!=ESP_OK)return false;
        pdm.installed=true;
        pdm.heapDriver=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        pdm.largestDriver=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
        if(pdm.events&&EspAudioMusic_heapAfterRingOk(pdm.installed,pdm.heapDriver,pdm.largestDriver))break;
        const uint32_t smaller=EspPdmBudget_smaller(pdm.dmaCount);
        if(!smaller)return false;
        // Never keep an expanded allocation that violates the existing guard.
        printf("[PDM-GAME] RESERVE-FALLBACK count=%u heap8=%u largest8=%u\n",
            (unsigned)pdm.dmaCount,(unsigned)pdm.heapDriver,(unsigned)pdm.largestDriver);
        pdmStop();
        pdm.dmaCount=smaller;
    }
    memset(decoded,0,kPdmBytes);
    for(unsigned i=0;i<pdm.dmaCount;++i) {
        size_t written=0;
        if(i2s_write(kPdmPort,decoded,kPdmBytes,&written,pdMS_TO_TICKS(40))!=ESP_OK ||
           written!=kPdmBytes||!pdmEvents(false))return false;
    }
    if(!pdmEvents(false))return false;
    i2s_pin_config_t pins{};
    pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;
    pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;
    pins.data_out_num=kPdmPin;
    if(titleBias){
        // No SD I/O, allocation, or log between release and routing.
        if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK)return false;
        dacEnabled=false;
        if(rtc_gpio_deinit(kPdmPin)!=ESP_OK)return false;
    }
    pdm.routed=true;
    if(i2s_set_pin(kPdmPort,&pins)!=ESP_OK)return false;
    if(titleBias)printf("[CREDITSMUSIC] TITLE-ROUTE primed=yes bias=held-until-route\n");
    pdm.startMs=millis();pdm.lastPumpMs=pdm.startMs;pdm.reportMs=pdm.startMs+10000U;
    printf("[PDM-GAME] PLAY path=%s format=PCM_S16LE rate=%u gain=%u slots=1 pairSwap=1 dmaFrames=%u dmaCount=%u dmaBytes=%u heapBefore=%u heapOpen=%u heapDriver=%u largest8=%u timer=OFF ring=NONE\n",
        path,(unsigned)kRate,(unsigned)pdm.musicGainPct,(unsigned)kPdmFrames,(unsigned)pdm.dmaCount,(unsigned)(kPdmBytes*pdm.dmaCount),
        (unsigned)heapBefore,(unsigned)pdm.heapOpen,(unsigned)pdm.heapDriver,(unsigned)pdm.largestDriver);
    return true;
}
static void pdmDrop(uint16_t id,const char* why) {
    ++sfxRejectedCount;EspNativeAudioIntent_notePlaybackDrop();
    printf("[PDM-SFX] DROP id=%u reason=%s\n",(unsigned)id,why);
}
static void pdmIntents() {
    if(activeIntroTrack||activeMenuTrack||activeGameplayTrack==ESP_AUDIO_LOADING_TRACK_M_INTER)return;
    for(unsigned n=0;n<4U;++n) {
        EspNativeAudioIntent next{};
        if(!EspNativeAudioIntent_nextAfter(sfxSeenSequence,&next))return;
        if(next.flags&ESP_NATIVE_AUDIO_STOP_ALL_FLAG) {
            for(auto& v:genericSfx)v.active=false;
        } else {
            // Do not steal a dialog/renderer lease. Leave FIFO intact.
            if(EspAssetPack_isOpen())return;
            GenericSfxVoice* voice=nullptr;
            for(auto& v:genericSfx)if(!v.active){voice=&v;break;}
            if(!voice)pdmDrop(next.resourceId,"voices_busy");
            else if(next.resourceId<5042U||next.resourceId>5138U||
                !EspAssetPack_isMapFlashActive()||!EspAssetPack_isResident()||
                !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))pdmDrop(next.resourceId,"pak_or_id");
            else {
                char name[16];snprintf(name,sizeof(name),"%04u.wav",(unsigned)next.resourceId);
                EspAssetPackEntry entry{};EspNativeSfxWavInfo meta{};
                bool valid=EspAssetPack_findEntry(name,&entry)!=0 &&
                    !(entry.flags&ESP_ASSET_PACK_FLAG_DIRECTORY)&&entry.size>=44U;
                if(valid) {
                    const uint32_t bytes=entry.size<kSfxReadBytes?entry.size:kSfxReadBytes;
                    valid=EspAssetPack_readRange(&entry,0U,raw,bytes)!=0 &&
                        EspNativeSfxWav_probe(raw,bytes,entry.size,&meta)==ESP_NATIVE_SFX_WAV_PCM &&
                        meta.formatTag==1U&&meta.channels==1U&&meta.sampleRate==8000U&&
                        meta.bitsPerSample==16U&&meta.blockAlign==2U&&meta.dataOffset>=44U&&
                        meta.dataBytes==meta.sampleFrames*2U;
                }
                EspAssetPack_close();
                const uint32_t output=valid?EspNativeSfxPcm_outputFrames(meta.sampleFrames,kRate):0U;
                if(!output)pdmDrop(next.resourceId,"invalid_pcm");
                else {
                    *voice=GenericSfxVoice{};
                    voice->entry=entry;voice->sourceFrames=meta.sampleFrames;
                    voice->dataOffset=meta.dataOffset;voice->output=output;
                    voice->id=next.resourceId;voice->active=true;
                    printf("[PDM-SFX] START id=%u frames=%u\n",(unsigned)voice->id,(unsigned)output);
                }
            }
        }
        EspNativeAudioIntent_noteConsumerGap(sfxSeenSequence,next.sequence);
        sfxSeenSequence=next.sequence;EspNativeAudioIntent_acknowledgeThrough(sfxSeenSequence);
    }
}
static void pdmMixVoices() {
    bool any=false;for(const auto& v:genericSfx)if(v.active)any=true;
    if(!any)return;
    // The verified resident flash lease is read-only and on this same task.
    // Borrow an already-open flash lease, never close it; otherwise own one.
    if(!EspAssetPack_isMapFlashActive()||!EspAssetPack_isResident()||!EspAssetPack_musicSdSafe())return;
    const bool own=!EspAssetPack_isOpen();
    if(own&&!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH))return;
    for(auto& v:genericSfx) {
        if(!v.active)continue;
        uint32_t cached=UINT32_MAX,count=0U;
        for(uint32_t i=0;i<kPdmFrames&&v.next<v.output;++i) {
            if(v.sourceIndex>=v.sourceFrames){pdmDrop(v.id,"bounds");v.active=false;break;}
            if(cached==UINT32_MAX||v.sourceIndex>=cached+count) {
                cached=v.sourceIndex;
                const uint32_t left=v.sourceFrames-cached;
                count=left<kSfxReadBytes/2U?left:kSfxReadBytes/2U;
                if(!EspAssetPack_readRange(&v.entry,v.dataOffset+cached*2U,raw,count*2U)) {
                    pdmDrop(v.id,"flash_read");v.active=false;break;
                }
                ++v.reads;
            }
            const int16_t sample=EspPdmMix_get(raw+(v.sourceIndex-cached)*2U);
            EspPdmMix_put(decoded+i*2U,EspPdmMix_add(EspPdmMix_get(decoded+i*2U),sample,
                EspNativeSfxPcm_gainDiv(v.id),&pdm.clipped));
            ++v.next;v.phase+=8000U;
            if(v.phase>=kRate){v.phase-=kRate;++v.sourceIndex;}
        }
        if(v.active&&v.next==v.output) {
            v.active=false;++sfxPlayedCount;
            printf("[PDM-SFX] END id=%u frames=%u reads=%u\n",(unsigned)v.id,(unsigned)v.next,(unsigned)v.reads);
        }
    }
    if(own)EspAssetPack_close();
}
static bool pdmPrepare() {
    const uint8_t volume=EspAudioTrackVolume_effectivePercent(activeGameplayTrack,EspNativeAudioIntent_musicVolumePercent());
    if(volume>100U||!fileOpen||!wav.sampleFrames)return false;
    pdm.effectiveVolume=volume;
    for(uint32_t done=0;done<kPdmFrames;) {
        if(producedInLoop==wav.sampleFrames) {
            // Title is finite; pad final partial block, then drain the DMA.
            if(activeMenuTrack){memset(decoded+done*2U,0,(kPdmFrames-done)*2U);break;}
            if(!musicFile.seek(wav.dataOffset))return false;
            producedInLoop=0U;++loops;
        }
        const uint32_t remaining=wav.sampleFrames-producedInLoop;
        const uint32_t need=kPdmFrames-done;
        const uint32_t n=remaining<need?remaining:need;
        const int64_t start=esp_timer_get_time();
        const int got=musicFile.read(decoded+done*2U,n*2U);
        const uint32_t us=(uint32_t)(esp_timer_get_time()-start);
        pdm.readUs+=us;if(us>pdm.maxReadUs)pdm.maxReadUs=us;++reads;
        if(got!=(int)(n*2U))return false;
        const int64_t prep=esp_timer_get_time();
        for(uint32_t i=0;i<n;++i) {
            uint8_t* out=decoded+(done+i)*2U;
            const int16_t source=EspPdmMix_get(out);
            if(pdm.prefixFrames<264000U) {
                pdm.prefixFNV=(pdm.prefixFNV^out[0])*16777619U;
                pdm.prefixFNV=(pdm.prefixFNV^out[1])*16777619U;
                ++pdm.prefixFrames;
            }
            const uint32_t rawPeak=EspPdmMix_abs(source);
            if(rawPeak>pdm.rawPeak)pdm.rawPeak=rawPeak;
            const int16_t scaled=EspPdmMix_musicGain(source,loops?2205U:producedInLoop+i,volume,
                pdm.musicGainPct,&pdm.musicLimited);
            const uint32_t musicPeak=EspPdmMix_abs(scaled);
            if(musicPeak>pdm.musicPeak)pdm.musicPeak=musicPeak;
            EspPdmMix_put(out,scaled);
        }
        pdm.prepareUs+=(uint64_t)(esp_timer_get_time()-prep);
        producedInLoop+=n;done+=n;
    }
    const int64_t prep=esp_timer_get_time();
    pdmMixVoices();
    EspPdmMix_monoPairs(decoded,kPdmFrames);
    pdm.prepareUs+=(uint64_t)(esp_timer_get_time()-prep);
    pdm.pending=kPdmBytes;
    return true;
}
static bool pdmPump(bool effects) {
    if(!pdmLive())return false;
    const int64_t started=esp_timer_get_time();
    const uint32_t now=millis(),gap=now-pdm.lastPumpMs;
    pdm.lastPumpMs=now;if(gap>pdm.maxPumpGapMs)pdm.maxPumpGapMs=gap;
    if(!pdmEvents(true))return false;
    if(gap>(pdm.dmaCount-1U)*kPdmFrames*1000U/kRate)++pdm.gapsOverReserve;
    if(pdm.credits>pdm.maxCredits)pdm.maxCredits=pdm.credits;
    if(effects)pdmIntents();
    if(pdm.credits>4U)++pdm.catchUps;
    const bool urgent=EspPdmBudget_urgent(pdm.credits,pdm.dmaCount);
    const uint32_t limit=EspPdmBudget_limit(pdm.dmaCount,urgent);
    const uint32_t budget=EspPdmBudget_us(urgent);
    if(urgent)++pdm.urgentPumps;
    const bool hadDebt=pdm.credits!=0U;
    // Same nonblocking write ownership. Only a critically depleted reserve
    // gets a 24ms soft catch-up budget; normal service remains at 12ms.
    // One SD read/mix can exceed the budget, measured at the next boundary.
    for(unsigned i=0;i<limit&&pdm.credits&&!pdmMenuDone();++i) {
        if(i && esp_timer_get_time()-started>=budget){++pdm.budgetHits;break;}
        if(!pdm.pending&&!pdmPrepare())return false;
        size_t written=0;
        const int64_t before=esp_timer_get_time();
        const esp_err_t e=i2s_write(kPdmPort,decoded+kPdmBytes-pdm.pending,pdm.pending,&written,0);
        pdm.writeUs+=(uint64_t)(esp_timer_get_time()-before);
        if(e!=ESP_OK||written>pdm.pending||(written&3U))return false;
        pdm.pending-=(uint32_t)written;
        --pdm.credits;
        if(pdm.pending){++pdm.shortWrites;break;}
        pdm.submitted+=kPdmFrames;
        if(!pdmEvents(true))return false;
    }
    if(pdm.credits>pdm.maxDebtAfter)pdm.maxDebtAfter=pdm.credits;
    if(hadDebt&&!pdm.credits&&!pdm.pending)++pdm.fullRefills;
    const uint32_t us=(uint32_t)(esp_timer_get_time()-started);
    if(us>pdm.maxPumpUs)pdm.maxPumpUs=us;
    if((int32_t)(now-pdm.reportMs)>=0){pdm.reportMs=now+10000U;pdmReport("STREAM");}
    return true;
}
