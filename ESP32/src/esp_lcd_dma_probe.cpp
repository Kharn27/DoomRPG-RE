#if defined(DOOMRPG_PERF_LCD_DMA_P3) && DOOMRPG_PERF_LCD_DMA_P3
#include "esp_lcd_dma_probe.h"
#include "esp_lcd_dma_probe_core.h"
#include "esp_audio_entrance_music.h"
#include "esp_audio_entrance_heap_guard.h"
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <driver/spi_master.h>
#include <esp_heap_caps.h>
#include <esp32-hal-cpu.h>
#include <soc/spi_reg.h>
#include <cstring>

#if !defined(CONFIG_IDF_TARGET_ESP32) || !defined(USE_HSPI_PORT) || \
    !defined(ILI9341_2_DRIVER) || defined(TFT_PARALLEL_8_BIT) || \
    defined(SPI_18BIT_DRIVER) || defined(CGRAM_OFFSET) || \
    defined(TFT_SDA_READ) || TFT_MOSI != 13 || TFT_SCLK != 14 || \
    TFT_CS != 15 || TFT_DC != 2 || TFT_MISO != -1
#error "P3 requires exact write-only classic CYD HSPI wiring"
#endif

namespace {
using namespace EspLcdDmaCore;
constexpr uint32_t kMinHeap = 50000, kMinLargest = 24576;
constexpr uint32_t kLiveHeap = ESP_AUDIO_MUSIC_POST_MIN_HEAP8 + 512u;
constexpr uint32_t kLiveLargest = ESP_AUDIO_MUSIC_POST_MIN_LARGEST8;
constexpr uint32_t kStackFloor = 1536;
constexpr uint32_t kSamples = 24;
constexpr uint32_t kClock = 40000000;
constexpr uint32_t kBudget = 4096; // measured P2 3488B; no permanent reservation
constexpr spi_host_device_t kHost = SPI2_HOST;

uint32_t free8() { return heap_caps_get_free_size(MALLOC_CAP_8BIT); }
uint32_t largest8() { return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT); }
uint32_t dmaFree() { return heap_caps_get_free_size(MALLOC_CAP_DMA); }
uint32_t fnv(const uint16_t* fb) {
    const auto* p = reinterpret_cast<const uint8_t*>(fb);
    uint32_t h = 2166136261u;
    for (unsigned i = 0; i < 38400; ++i) h = (h ^ p[i]) * 16777619u;
    return h;
}

// Never free a descriptor, DMA buffer or switch owners if completion is unknown.
// This is an explicit terminal diagnostic, not an automatic reboot loop.
[[noreturn]] void stopUnsafe(const char* stage, esp_err_t err) {
    Serial.printf("[LCDP3] FATAL stage=%s err=%d owner=unresolved no-reuse=1\n",
                  stage, (int)err);
    Serial.flush();
    for (;;) delay(1000);
}

struct Transport {
    spi_device_handle_t dev;
    spi_transaction_t trans{};
    bool pending = false;
    unsigned blocked = 0, late = 0;
    esp_err_t error = ESP_OK;

    explicit Transport(spi_device_handle_t d) : dev(d) {}

    bool submit() {
        if (pending) stopUnsafe("double-submit", ESP_ERR_INVALID_STATE);
        const esp_err_t ret = spi_device_queue_trans(dev, &trans, pdMS_TO_TICKS(100));
        if (ret != ESP_OK) {
            error = ret;
            // Documented validation/allocation/queue-full errors occur before
            // acceptance. An unexpected state error may be ambiguous.
            if (ret != ESP_ERR_NO_MEM && ret != ESP_ERR_INVALID_ARG &&
                ret != ESP_ERR_TIMEOUT) stopUnsafe("queue", ret);
            return false;
        }
        pending = true;
        return true;
    }

    bool queue(const uint32_t* data, unsigned bytes) {
        if (pending) stopUnsafe("descriptor-reuse", ESP_ERR_INVALID_STATE);
        trans = spi_transaction_t{};
        trans.length = bytes * 8u;
        trans.tx_buffer = data;
        return submit();
    }

    bool drain() {
        if (!pending) stopUnsafe("drain-without-submit", ESP_ERR_INVALID_STATE);
        spi_transaction_t* got = nullptr;
        esp_err_t ret = spi_device_get_trans_result(dev, &got, 0);
        if (ret == ESP_ERR_TIMEOUT) {
            ++blocked;
            ret = spi_device_get_trans_result(dev, &got, pdMS_TO_TICKS(100));
        }
        bool timely = true;
        if (ret == ESP_ERR_TIMEOUT) {
            ++late;
            timely = false;
            ret = spi_device_get_trans_result(dev, &got, pdMS_TO_TICKS(250));
        }
        if (ret != ESP_OK || got != &trans)
            stopUnsafe("completion", ret == ESP_OK ? ESP_ERR_INVALID_STATE : ret);
        pending = false;
        if (!timely) error = ESP_ERR_TIMEOUT;
        return timely;
    }

    bool small(bool data, const uint8_t* bytes, unsigned count) {
        if (pending || count == 0 || count > 4)
            stopUnsafe("command-ownership", ESP_ERR_INVALID_ARG);
        digitalWrite(TFT_DC, data ? HIGH : LOW);
        trans = spi_transaction_t{};
        trans.flags = SPI_TRANS_USE_TXDATA;
        trans.length = count * 8u;
        memcpy(trans.tx_data, bytes, count);
        return submit() && drain();
    }

    bool window() {
        const uint8_t ca = 0x2a, pa = 0x2b, wr = 0x2c;
        const uint8_t cols[] = {0, 0, 1, 63}, rows[] = {0, 0, 0, 239};
        if (!small(false, &ca, 1) || !small(true, cols, 4) ||
            !small(false, &pa, 1) || !small(true, rows, 4) ||
            !small(false, &wr, 1)) return false;
        digitalWrite(TFT_DC, HIGH);
        return true;
    }
};

__attribute__((noinline)) uint32_t legacy(TFT_eSPI& lcd, const uint16_t* fb,
                                         uint32_t& reg) {
    uint16_t row[320];
    const uint32_t t = micros();
    lcd.startWrite();
    lcd.setAddrWindow(0, 0, 320, 240);
    reg = READ_PERI_REG(SPI_CLOCK_REG(2));
    for (unsigned y = 0; y < 120; ++y) {
        for (unsigned x = 0; x < 160; ++x)
            row[2*x] = row[2*x+1] = fb[160*y+x];
        lcd.pushPixels(row, 320);
        lcd.pushPixels(row, 320);
    }
    lcd.endWrite();
    return micros()-t;
}


struct Work {
    uint32_t beforeQ=0, afterQ=0, us=0;
    int result=0;
    bool called=false;
    void run() {
        if (called) stopUnsafe("audio-work-repeated", ESP_ERR_INVALID_STATE);
        called=true;
        const uint32_t t=micros();
        result=EspEntranceMusic_lcdDmaRefillOne(&beforeQ,&afterQ);
        us=micros()-t;
    }
};

struct Result {
    Stats stats;
    uint32_t initUs=0, releaseUs=0, scanUs=0, windowUs=0;
    uint32_t live8=0, liveLargest=0, liveDma=0;
    uint32_t actualHz=0, restoreHz=0;
    unsigned blocked=0, late=0;
    int init=-1, add=-1, error=0;
    bool used=false, repaint=false;
    const char* reject="none";
};

/* Exclusive single-frame lease. On every returning path Arduino owns SPI2.
 * Invalidate TFT's address cache before detaching, even if prior frame was
 * a partial HUD/lamp update. No extra pixels sent in this step. */
__attribute__((noinline)) void lease(TFT_eSPI& lcd, const uint16_t* fb, Work& work,
                                    Result& result, uint32_t before) {
    if (before<kMinHeap || largest8()<kMinLargest ||
        uxTaskGetStackHighWaterMark(nullptr)<kStackFloor) {
        result.reject="preflight"; return;
    }
    SPIClass& arduino=lcd.getSPIinstance();
    if (!arduino.bus()) { result.reject="no-bus"; return; }
    const uint32_t initStart=micros();
    auto* buffer=static_cast<uint32_t*>(heap_caps_malloc(kBufferBytes,MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL));
    if (!buffer) { result.reject="buffer"; result.initUs=micros()-initStart; return; }
    lcd.startWrite();
    lcd.setAddrWindow(0,0,320,240);
    const uint32_t oldHz=clockHz(getApbFrequency(),READ_PERI_REG(SPI_CLOCK_REG(2)));
    lcd.endWrite();
    if (oldHz!=kClock) {
        heap_caps_free(buffer);
        result.reject="legacy-clock"; result.initUs=micros()-initStart; return;
    }
    digitalWrite(TFT_CS,HIGH);
    arduino.end();
    spi_bus_config_t busCfg{};
    busCfg.mosi_io_num=TFT_MOSI;
    busCfg.miso_io_num=-1;
    busCfg.sclk_io_num=TFT_SCLK;
    busCfg.quadwp_io_num=-1;
    busCfg.quadhd_io_num=-1;
    busCfg.max_transfer_sz=kBufferBytes;
    spi_device_interface_config_t devCfg{};
    devCfg.clock_speed_hz=kClock;
    devCfg.mode=TFT_SPI_MODE;
    devCfg.spics_io_num=-1;
    devCfg.queue_size=1;
    devCfg.flags=SPI_DEVICE_HALFDUPLEX|SPI_DEVICE_NO_DUMMY;
    const esp_err_t init=spi_bus_initialize(kHost,&busCfg,SPI_DMA_CH_AUTO);
    result.init=init;
    if (init==ESP_ERR_INVALID_STATE) stopUnsafe("bus-already-owned",init);
    spi_device_handle_t dev=nullptr;
    const esp_err_t add=init==ESP_OK?spi_bus_add_device(kHost,&devCfg,&dev):init;
    result.add=add;
    result.live8=free8(); result.liveLargest=largest8(); result.liveDma=dmaFree();
    const uint32_t used=before>result.live8?before-result.live8:0;
    result.initUs=micros()-initStart;
    if (init!=ESP_OK || add!=ESP_OK || !dev) result.reject="init";
    else if (used>kBudget || result.live8<kLiveHeap ||
             result.liveLargest<kLiveLargest) result.reject="live-budget";
    else {
        const uint32_t start=micros();
        Transport bus(dev);
        digitalWrite(TFT_CS,LOW);
        bool ok=bus.window();
        result.actualHz=clockHz(getApbFrequency(),READ_PERI_REG(SPI_CLOCK_REG(2)));
        result.windowUs=micros()-start;
        if (ok && result.actualHz==kClock) {
            bus.blocked=0;
            ok=runWithWork(bus,[](){return micros();},fb,buffer,Mode::Batch2,
                           result.stats,[&](){
                // Existing SD owner (VSPI) does at most one useful ADPCM
                // block while the final SPI2 descriptor is outstanding.
                // Recheck the live reserve and all music/PAK permissions.
                if (free8()>=kLiveHeap && largest8()>=kLiveLargest) work.run();
            });
        } else ok=false;
        if (bus.pending) stopUnsafe("frame-pending",ESP_ERR_INVALID_STATE);
        digitalWrite(TFT_CS,HIGH);
        digitalWrite(TFT_DC,HIGH);
        result.scanUs=micros()-start;
        result.blocked=bus.blocked; result.late=bus.late; result.error=bus.error;
        result.used=ok;
        if (!ok) { result.reject="scan"; result.repaint=true; }
    }
    const uint32_t releaseStart=micros();
    digitalWrite(TFT_CS,HIGH);
    if (dev) {
        const esp_err_t err=spi_bus_remove_device(dev);
        if (err!=ESP_OK) stopUnsafe("remove-device",err);
    }
    if (init==ESP_OK) {
        const esp_err_t err=spi_bus_free(kHost);
        if (err!=ESP_OK) stopUnsafe("free-bus",err);
    }
    heap_caps_free(buffer);
    arduino.begin(TFT_SCLK,TFT_MISO,TFT_MOSI,-1);
    if (!arduino.bus()) stopUnsafe("restore-arduino",ESP_ERR_INVALID_STATE);
    arduino.setFrequency(SPI_FREQUENCY);
    pinMode(TFT_CS,OUTPUT); digitalWrite(TFT_CS,HIGH);
    pinMode(TFT_DC,OUTPUT); digitalWrite(TFT_DC,HIGH);
    result.restoreHz=clockHz(getApbFrequency(),READ_PERI_REG(SPI_CLOCK_REG(2)));
    if (result.restoreHz!=kClock) stopUnsafe("restore-clock",ESP_ERR_INVALID_STATE);
    result.releaseUs=micros()-releaseStart;
}
} // namespace

bool EspLcdDmaProbe_gameplay(TFT_eSPI& lcd, const uint16_t* fb) {
    static uint32_t eligible=0, samples=0, lost=0;
    static bool disabled=false;
    if (!fb || !lcd.getSwapBytes() || lcd.width()!=320 || lcd.height()!=240 ||
        (lcd.rotation!=1 && lcd.rotation!=3) || samples>=kSamples ||
        !EspEntranceMusic_lcdDmaEligible()) return false;
    if ((eligible++ & 3u)!=0) return false;
    const unsigned id=++samples;
    const bool requestDma=(id&1u)==0;
    const uint32_t before=free8(), beforeDma=dmaFree(), hash=fnv(fb);
    const uint32_t start=micros();
    Result result; Work work;
    if (requestDma && !disabled) lease(lcd,fb,work,result,before);
    else if (requestDma) result.reject="disabled";
    if (!result.used) {
        uint32_t reg=0;
        const uint32_t scan=legacy(lcd,fb,reg);
        if (!result.scanUs) result.scanUs=scan;
        result.actualHz=clockHz(getApbFrequency(),reg);
        if (!result.restoreHz) result.restoreHz=result.actualHz;
    }
    // Reference path performs the same one-block work after its pixel send.
    // Safe DMA fallback must not repeat a block that ran before drain.
    if (!work.called) work.run();
    const uint32_t elapsed=micros()-start;
    // Audio close/IPC on refill failure is strictly after release.
    EspEntranceMusic_lcdDmaFinish(work.result);
    const bool unchanged=fnv(fb)==hash;
    if (!unchanged) stopUnsafe("framebuffer-changed",ESP_ERR_INVALID_STATE);
    const uint32_t after=free8();
    if (requestDma && before>after) lost+=before-after;
    if (requestDma && (lost>512u || work.result<0 ||
        result.repaint || (result.init>=0 && !result.used))) disabled=true;
    Serial.printf("[LCDP3] FRAME sample=%u requested=%s mode=%s reject=%s hash=%08lx fbUnchanged=%u hz=%u restoreHz=%u totalUs=%u initUs=%u releaseUs=%u scanUs=%u windowUs=%u prepareUs=%u queueUs=%u waitUs=%u outstandingWorkUs=%u audioUs=%u audioResult=%d qBefore=%u qAfter=%u submitted=%u completed=%u bytes=%u blocked=%u late=%u init=%d add=%d err=%d heap8=%u->%u->%u liveLargest=%u largest8=%u dma=%u->%u->%u stackFreeB=%u lost=%u disabled=%u repaint=%u owner=arduino swap=%u\n",
        id,requestDma?"dma":"legacy",result.used?"dma-batch2":"legacy",result.reject,
        (unsigned long)hash,(unsigned)unchanged,(unsigned)result.actualHz,(unsigned)result.restoreHz,
        (unsigned)elapsed,(unsigned)result.initUs,(unsigned)result.releaseUs,(unsigned)result.scanUs,
        (unsigned)result.windowUs,(unsigned)result.stats.prepareUs,(unsigned)result.stats.queueUs,
        (unsigned)result.stats.waitUs,(unsigned)result.stats.workUs,(unsigned)work.us,work.result,
        (unsigned)work.beforeQ,(unsigned)work.afterQ,result.stats.submitted,result.stats.completed,
        result.used?result.stats.bytes:kWireBytes,result.blocked,result.late,result.init,result.add,result.error,
        (unsigned)before,(unsigned)result.live8,(unsigned)after,(unsigned)result.liveLargest,
        (unsigned)largest8(),(unsigned)beforeDma,(unsigned)result.liveDma,(unsigned)dmaFree(),
        (unsigned)uxTaskGetStackHighWaterMark(nullptr),(unsigned)lost,(unsigned)disabled,
        (unsigned)result.repaint,(unsigned)lcd.getSwapBytes());
    return true;
}
#endif
