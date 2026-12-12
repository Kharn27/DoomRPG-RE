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
#include <freertos/queue.h>
#include <cstring>
#include <new>
#include "cyd_test_runner.h"
#include "cyd_test_live.h"
#include "esp_audio_entrance_music.h"
#include "esp_audio_native_pcm.h"
#include "esp_asset_pack.h"

namespace {
constexpr i2s_port_t kPort=I2S_NUM_0;
constexpr gpio_num_t kPin=GPIO_NUM_26;
constexpr uint32_t kRate=22050U,kBlock=256U,kDmaCount=4U;
constexpr uint32_t kMusicBlocks=1034U,kFrames=kMusicBlocks*kBlock;
constexpr uint32_t kRamp=2205U,kGain=100U;
constexpr uint32_t kBytes=kBlock*4U;
constexpr char kPath[]="/doomrpg/music/pcm/M_STALKS.wav";
struct Context {
    File file;
    QueueHandle_t events;
    bool installed,pinRouted,fileOpen,passed;
    uint32_t heapBefore,dmaBefore,heapOpen,heapDriver,dmaDriver,largestDriver;
    uint32_t startMs,submitted,tail,txEvents,txBytes,overflows,dmaErrors,sourceFnv;
    uint32_t maxReadUs,maxWriteUs,nonzero;
    int16_t minSample,maxSample;
    uint64_t readUs,writeUs,prepareUs;
    alignas(4) int16_t block[kBlock*2U];
};
// This independent test runs sequentially. Do not retain its 1KiB PCM
// workspace in BSS during resident worker cases.
Context* ctx=nullptr;
static_assert(sizeof(Context)<1536U,"bounded test workspace");
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
uint32_t dma(){return heap_caps_get_free_size(MALLOC_CAP_DMA);}
CydTestResult fail(const char* why,esp_err_t err=ESP_OK) {
    Serial.printf("[CYDTEST] PDM FAIL reason=%s err=%d\n",why,(int)err);
    return CYD_TEST_FAIL;
}
bool events(Context& c,bool measured) {
    i2s_event_t e{};
    unsigned count=0;
    while(count++<32U && xQueueReceive(c.events,&e,0)==pdTRUE) {
        if(e.type==I2S_EVENT_DMA_ERROR) ++c.dmaErrors;
        if(!measured) continue;
        if(e.type==I2S_EVENT_TX_Q_OVF) ++c.overflows;
        if(e.type==I2S_EVENT_TX_DONE) {++c.txEvents;c.txBytes+=(uint32_t)e.size;}
    }
    return c.dmaErrors==0U && c.overflows==0U;
}
bool writeBlock(Context& c) {
    size_t written=0;
    const int64_t start=esp_timer_get_time();
    const esp_err_t err=i2s_write(kPort,c.block,kBytes,&written,pdMS_TO_TICKS(40));
    const uint32_t us=(uint32_t)(esp_timer_get_time()-start);
    c.writeUs+=us;
    if(us>c.maxWriteUs)c.maxWriteUs=us;
    return err==ESP_OK && written==kBytes;
}
CydTestResult setup(void*,uint8_t id) {
    if(id!=1U||ctx||
       !CydTestLive_idle()||!EspEntranceMusic_cydNativeIdle()||EspAssetPack_isOpen())
        return fail("owner_busy");
    ctx=new(std::nothrow) Context{};
    if(!ctx)return fail("workspace_alloc");
    auto& c=*ctx;
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-WORKSPACE bytes=%u lifetime=case\n", "[CYDTEST] W1 1050 %u !\n"),(unsigned)sizeof(Context));
    c.heapBefore=heap8();c.dmaBefore=dma();
    c.sourceFnv=2166136261U;c.minSample=32767;c.maxSample=-32768;
    if(c.heapBefore<61440U||c.dmaBefore<24576U)return fail("heap_pre");
    c.file=SD.open(kPath,FILE_READ);
    if(!c.file)return fail("source_open");
    c.fileOpen=true;
    uint8_t header[512];
    const uint32_t size=(uint32_t)c.file.size();
    const uint32_t n=size<sizeof(header)?size:sizeof(header);
    EspNativeMusicPcmWav wav{};
    if(c.file.read(header,n)!=(int)n||!EspNativeMusicPcm_parse(header,n,size,&wav,16U)||
       wav.frames<kFrames||!c.file.seek(wav.offset))
        return fail("source_format");
    c.heapOpen=heap8();
    i2s_config_t config{};
    config.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_TX|I2S_MODE_PDM);
    config.sample_rate=kRate;
    config.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
    // Duplicate the mono sample into both slots: no ESP32 mono pair swap.
    config.channel_format=I2S_CHANNEL_FMT_RIGHT_LEFT;
    config.communication_format=I2S_COMM_FORMAT_STAND_I2S;
    config.intr_alloc_flags=0;
    config.dma_buf_count=kDmaCount;
    config.dma_buf_len=kBlock;
    config.use_apll=false;
    config.tx_desc_auto_clear=true;
    config.fixed_mclk=0;
    // IDF 4.4.7 default PCM->PDM conversion is enabled by I2S_MODE_PDM.
    // Do NOT call i2s_set_pdm_tx_up_sample: its TX-only path gives rx->mux.
    const esp_err_t installed=i2s_driver_install(kPort,&config,24,&c.events);
    if(installed!=ESP_OK)return fail("i2s_install",installed);
    c.installed=true;c.heapDriver=heap8();c.dmaDriver=dma();
    c.largestDriver=heap_caps_get_largest_free_block(MALLOC_CAP_DMA);
    if(!c.events||c.heapDriver<46080U||c.largestDriver<16384U)return fail("heap_post");
    // Prime the running DMA with signed silence BEFORE exposing the GPIO.
    memset(c.block,0,sizeof(c.block));
    for(unsigned i=0;i<kDmaCount;++i)
        if(!writeBlock(c)||!events(c,false))return fail("prime");
    if(!events(c,false))return fail("prime_events");
    if(dac_output_disable(DAC_CHANNEL_2)!=ESP_OK||rtc_gpio_deinit(kPin)!=ESP_OK)
        return fail("dac_release");
    c.pinRouted=true; // cleanup even on partial pin configuration failure
    i2s_pin_config_t pins{};
    pins.mck_io_num=I2S_PIN_NO_CHANGE;pins.bck_io_num=I2S_PIN_NO_CHANGE;
    pins.ws_io_num=I2S_PIN_NO_CHANGE;pins.data_in_num=I2S_PIN_NO_CHANGE;
    pins.data_out_num=kPin;
    const esp_err_t routed=i2s_set_pin(kPort,&pins);
    if(routed!=ESP_OK)return fail("pdm_pin",routed);
    c.writeUs=0;c.maxWriteUs=0;c.startMs=millis();
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-BEGIN PASS sourceFrames=%u rate=%u gain=%u gpio=26 slots=2 dmaCount=%u dmaFrames=%u heapBefore=%u heapOpen=%u heapDriver=%u dmaBefore=%u dmaDriver=%u largestDMA=%u driver=legacy-idf44\n", "[CYDTEST] W1 1051 %u %u %u %u %u %u %u %u %u %u %u !\n"),
        (unsigned)wav.frames,(unsigned)kRate,(unsigned)kGain,(unsigned)kDmaCount,(unsigned)kBlock,
        (unsigned)c.heapBefore,(unsigned)c.heapOpen,(unsigned)c.heapDriver,(unsigned)c.dmaBefore,(unsigned)c.dmaDriver,(unsigned)c.largestDriver);
    return CYD_TEST_PASS;
}
CydTestResult step(void*,uint8_t) {
    if(!ctx)return fail("workspace_missing");
    auto& c=*ctx;
    if(!c.installed||!c.pinRouted||!c.fileOpen||!events(c,true))return fail("dma_event_or_owner");
    if(c.submitted<kFrames) {
        const int64_t r=esp_timer_get_time();
        const int got=c.file.read(reinterpret_cast<uint8_t*>(c.block),kBlock*2U);
        const uint32_t us=(uint32_t)(esp_timer_get_time()-r);
        c.readUs+=us;if(us>c.maxReadUs)c.maxReadUs=us;
        if(got!=(int)(kBlock*2U))return fail("source_read");
        const int64_t prep=esp_timer_get_time();
        // Hash original bytes before in-place backwards stereo expansion.
        const uint8_t* bytes=reinterpret_cast<const uint8_t*>(c.block);
        for(unsigned i=0;i<kBlock*2U;++i)c.sourceFnv=(c.sourceFnv^bytes[i])*16777619U;
        for(uint32_t i=kBlock;i>0U;--i) {
            const uint32_t n=i-1U,frame=c.submitted+n;
            int32_t x=(int32_t)c.block[n]*(int32_t)kGain/100;
            const uint32_t remaining=kFrames-1U-frame;
            const uint32_t fade=frame<kRamp?frame:(remaining<kRamp?remaining:kRamp);
            if(fade<kRamp)x=x*(int32_t)fade/(int32_t)kRamp;
            const int16_t sample=(int16_t)x;
            if(sample<c.minSample)c.minSample=sample;
            if(sample>c.maxSample)c.maxSample=sample;
            if(sample)++c.nonzero;
            c.block[n*2U]=sample;c.block[n*2U+1U]=sample;
        }
        c.prepareUs+=(uint64_t)(esp_timer_get_time()-prep);
        if(!writeBlock(c)||!events(c,true))return fail("dma_write");
        c.submitted+=kBlock;
        return CYD_TEST_AGAIN;
    }
    // A complete ring of zeros plus an extra descriptor flushes the music.
    if(c.tail<kDmaCount+1U) {
        memset(c.block,0,sizeof(c.block));
        if(!writeBlock(c)||!events(c,true))return fail("drain");
        ++c.tail;return CYD_TEST_AGAIN;
    }
    const uint32_t elapsed=millis()-c.startMs;
    if(c.submitted!=kFrames||c.txBytes<c.submitted*4U||
       c.txBytes!=c.txEvents*kBytes||elapsed<11800U||elapsed>13000U||
       !c.nonzero||c.minSample>=0||c.maxSample<=0)return fail("transport_witness");
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-STREAM PASS submitted=%u sourceBytes=%u sourceFNV=%08x txEvents=%u txBytes=%u elapsedMs=%u overflow=%u dmaErrors=%u nonzero=%u min=%d max=%d readUs=%llu prepareUs=%llu writeUs=%llu maxReadUs=%u maxWriteUs=%u drain=%u\n", "[CYDTEST] W1 1085 %u %u %08x %u %u %u %u %u %u %d %d %llu %llu %llu %u %u %u !\n"),
        (unsigned)c.submitted,(unsigned)(c.submitted*2U),(unsigned)c.sourceFnv,(unsigned)c.txEvents,(unsigned)c.txBytes,(unsigned)elapsed,
        (unsigned)c.overflows,(unsigned)c.dmaErrors,(unsigned)c.nonzero,(int)c.minSample,(int)c.maxSample,
        (unsigned long long)c.readUs,(unsigned long long)c.prepareUs,(unsigned long long)c.writeUs,
        (unsigned)c.maxReadUs,(unsigned)c.maxWriteUs,(unsigned)c.tail);
    c.passed=true;
    return CYD_TEST_PASS;
}
int teardown(void*,uint8_t) {
    if(!ctx)return EspEntranceMusic_cydNativeIdle()&&CydTestLive_idle()&&!EspAssetPack_isOpen();
    auto& c=*ctx;
    bool ok=true;
    // Stop physical switching before reclaiming DMA. Return pin to
    // high impedance, never route any clocks or DAC1 to touch GPIO25.
    if(c.pinRouted) {
        const esp_err_t g=gpio_reset_pin(kPin);
        const esp_err_t q=gpio_set_direction(kPin,GPIO_MODE_INPUT);
        const esp_err_t pull=gpio_set_pull_mode(kPin,GPIO_FLOATING);
        if(g!=ESP_OK||q!=ESP_OK||pull!=ESP_OK)ok=false;
        else c.pinRouted=false;
    }
    if(c.installed) {
        const esp_err_t e=i2s_driver_uninstall(kPort);
        if(e!=ESP_OK)ok=false;
        else {c.installed=false;c.events=nullptr;}
    }
    if(c.fileOpen){c.file.close();c.fileOpen=false;}
    const bool idle=!c.installed&&!c.pinRouted&&!c.fileOpen&&!c.file&&
        EspEntranceMusic_cydNativeIdle()&&CydTestLive_idle()&&!EspAssetPack_isOpen();
    const uint32_t after=heap8(),dmaAfter=dma();
    Serial.printf(CYD_TEST_WIRE("[CYDTEST] PDM-CLEAN idle=%u ok=%u heapBefore=%u heapAfter=%u dmaBefore=%u dmaAfter=%u\n", "[CYDTEST] W1 1052 %u %u %u %u %u %u !\n"),
        (unsigned)idle,(unsigned)ok,(unsigned)c.heapBefore,(unsigned)after,(unsigned)c.dmaBefore,(unsigned)dmaAfter);
    // Global runner retains its existing heap guard; exact deltas reported.
    const bool memory=(!c.heapBefore||after+512U>=c.heapBefore)&&(!c.dmaBefore||dmaAfter+512U>=c.dmaBefore);
    // Keep an unsafe owner intact for the runner's fail-closed parked state.
    if(!ok||!idle)return 0;
    delete ctx;ctx=nullptr;
    return memory;
}
}
extern const CydTestSuite cydTestPdmSuite={
    "audio_pdm",1U,20000U,setup,step,teardown,"AUDIO PDM",CYD_TEST_RUNTIME_ONLY,nullptr
};
#endif
