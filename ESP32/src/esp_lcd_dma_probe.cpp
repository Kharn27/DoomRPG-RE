#if defined(DOOMRPG_PERF_LCD_DMA_P2) && DOOMRPG_PERF_LCD_DMA_P2
#include "esp_lcd_dma_probe.h"
#include "esp_lcd_dma_probe_core.h"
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
#error "P2 requires exact write-only classic CYD HSPI wiring"
#endif

namespace {
using namespace EspLcdDmaCore;
constexpr uint32_t kMinHeap = 65536, kMinLargest = 32768;
constexpr uint32_t kClock = 40000000;
constexpr uint32_t kBudget = 8192; // temporary total 8-bit heap delta admission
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
    Serial.printf("[LCDP2] FATAL stage=%s err=%d owner=unresolved no-reuse=1\n",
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

bool dmaFrame(spi_device_handle_t dev, const uint16_t* fb, uint32_t* buffer,
              Mode mode, unsigned sample, uint32_t hash) {
    Transport bus(dev);
    Stats s;
    const uint32_t t = micros();
    digitalWrite(TFT_CS, LOW);
    bool ok = bus.window();
    const uint32_t reg = READ_PERI_REG(SPI_CLOCK_REG(2));
    const uint32_t hz = clockHz(getApbFrequency(), reg);
    const uint32_t windowUs = micros()-t;
    // Do not compare at different frequencies; no pixel submit if clock differs.
    if (ok && hz == kClock) {
        bus.blocked = 0; // count only pixel queue completions
        ok = run(bus, [](){ return micros(); }, fb, buffer, mode, s);
    } else ok = false;
    if (bus.pending) stopUnsafe("frame-pending", ESP_ERR_INVALID_STATE);
    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TFT_DC, HIGH);
    const uint32_t elapsed = micros()-t;
    Serial.printf("[LCDP2] FRAME mode=%s sample=%u ok=%u hash=%08lx hz=%u reg=%08lx totalUs=%u windowUs=%u prepareUs=%u outstandingPrepUs=%u queueUs=%u waitUs=%u submitted=%u completed=%u bytes=%u blocked=%u late=%u err=%d heap8=%u dma=%u stackFreeB=%u\n",
        mode == Mode::Batch2 ? "dma-batch2" : "dma-pipe1", sample,
        (unsigned)ok, (unsigned long)hash, (unsigned)hz, (unsigned long)reg,
        (unsigned)elapsed, (unsigned)windowUs, (unsigned)s.prepareUs,
        (unsigned)s.overlapPrepareUs, (unsigned)s.queueUs, (unsigned)s.waitUs,
        s.submitted, s.completed, s.bytes, bus.blocked, bus.late, (int)bus.error,
        (unsigned)free8(), (unsigned)dmaFree(), (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    return ok;
}
} // namespace

void EspLcdDmaProbe_boot(TFT_eSPI& lcd, const uint16_t* fb) {
    // The only call site is initializeBootLegals, after synchronous endWrite.
    if (!fb || !lcd.getSwapBytes() || lcd.width() != 320 || lcd.height() != 240 ||
        (lcd.rotation != 1 && lcd.rotation != 3) ||
        free8() < kMinHeap || largest8() < kMinLargest) {
        Serial.println("[LCDP2] SKIP preflight");
        return;
    }
    SPIClass& arduino = lcd.getSPIinstance();
    if (!arduino.bus()) {
        Serial.println("[LCDP2] SKIP no-arduino-bus");
        return;
    }
    const uint32_t before = free8(), beforeDma = dmaFree(), hash = fnv(fb);
    for (unsigned n = 1; n <= 3; ++n) {
        uint32_t reg = 0;
        const uint32_t us = legacy(lcd, fb, reg);
        const uint32_t hz = clockHz(getApbFrequency(), reg);
        Serial.printf("[LCDP2] BASE sample=%u hash=%08lx hz=%u reg=%08lx us=%u bytes=153600 heap8=%u stackFreeB=%u\n",
            n, (unsigned long)hash, (unsigned)hz, (unsigned long)reg,
            (unsigned)us, (unsigned)free8(), (unsigned)uxTaskGetStackHighWaterMark(nullptr));
        if (hz != kClock) {
            Serial.println("[LCDP2] SKIP baseline-clock");
            return;
        }
    }

    auto* buffer = static_cast<uint32_t*>(heap_caps_malloc(kBufferBytes, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    if (!buffer) {
        Serial.println("[LCDP2] SKIP buffer-allocation");
        return;
    }
    // Exclusive owner handoff. No TFT API during IDF ownership.
    digitalWrite(TFT_CS, HIGH);
    arduino.end();
    spi_bus_config_t busCfg{};
    busCfg.mosi_io_num = TFT_MOSI;
    busCfg.miso_io_num = -1;
    busCfg.sclk_io_num = TFT_SCLK;
    busCfg.quadwp_io_num = -1;
    busCfg.quadhd_io_num = -1;
    busCfg.max_transfer_sz = kBufferBytes;
    spi_device_interface_config_t devCfg{};
    devCfg.clock_speed_hz = kClock; // same measured clock as P1
    devCfg.mode = TFT_SPI_MODE;
    devCfg.spics_io_num = -1; // CS/DC are explicit GPIO, hold across frame
    devCfg.queue_size = 1;
    devCfg.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_NO_DUMMY;
    const uint32_t initStart = micros();
    const esp_err_t init = spi_bus_initialize(kHost, &busCfg, SPI_DMA_CH_AUTO);
    if (init == ESP_ERR_INVALID_STATE)
        stopUnsafe("bus-already-owned", init);
    spi_device_handle_t dev = nullptr;
    const esp_err_t add = init == ESP_OK ? spi_bus_add_device(kHost, &devCfg, &dev) : init;
    const uint32_t live8 = free8(), liveDma = dmaFree();
    const uint32_t used8 = before > live8 ? before-live8 : 0;
    Serial.printf("[LCDP2] LEASE init=%d add=%d initUs=%u buffer=%u maxTransfer=%u queue=1 heap8=%u->%u dma=%u->%u used8=%u budget=%u largest8=%u\n",
        (int)init, (int)add, (unsigned)(micros()-initStart), kBufferBytes, kBufferBytes,
        (unsigned)before, (unsigned)live8, (unsigned)beforeDma, (unsigned)liveDma,
        (unsigned)used8, (unsigned)kBudget, (unsigned)largest8());

    bool ok = init == ESP_OK && add == ESP_OK && dev && used8 <= kBudget &&
              live8 >= kMinHeap && largest8() >= kMinLargest;
    unsigned frames = 0;
    if (ok) {
        // Both DMA variants use identical framebuffer and 2560B allocation.
        // Alternate order; each frame starts at a newly programmed full window.
        for (unsigned n = 1; n <= 3 && ok; ++n) {
            const Mode first = (n & 1u) ? Mode::Batch2 : Mode::Pipeline1;
            const Mode second = (n & 1u) ? Mode::Pipeline1 : Mode::Batch2;
            ok = dmaFrame(dev, fb, buffer, first, n, hash);
            if (ok) { ++frames; ok = dmaFrame(dev, fb, buffer, second, n, hash); }
            if (ok) ++frames;
        }
    }
    digitalWrite(TFT_CS, HIGH);
    const uint32_t releaseStart = micros();
    if (dev) {
        const esp_err_t err = spi_bus_remove_device(dev);
        if (err != ESP_OK) stopUnsafe("remove-device", err);
    }
    if (init == ESP_OK) {
        const esp_err_t err = spi_bus_free(kHost);
        if (err != ESP_OK) stopUnsafe("free-bus", err);
    }
    heap_caps_free(buffer);
    arduino.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, -1);
    if (!arduino.bus()) stopUnsafe("restore-arduino", ESP_ERR_INVALID_STATE);
    arduino.setFrequency(SPI_FREQUENCY);
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(TFT_DC, OUTPUT);
    digitalWrite(TFT_DC, HIGH);
    // Previous TFT baseline already invalidated its address cache by setWindow.
    // DMA sends the same full window and never changes rotation/gamma/MADCTL.
    const uint32_t restoreHz = clockHz(getApbFrequency(), READ_PERI_REG(SPI_CLOCK_REG(2)));
    if (restoreHz != kClock) stopUnsafe("restore-clock", ESP_ERR_INVALID_STATE);
    const bool unchanged = fnv(fb) == hash;
    if (!unchanged) stopUnsafe("framebuffer-changed", ESP_ERR_INVALID_STATE);
    if (!ok) { uint32_t reg; (void)legacy(lcd, fb, reg); } // safe repaint after handback
    Serial.printf("[LCDP2] RELEASE ok=%u frames=%u restoreHz=%u releaseUs=%u heap8=%u->%u dma=%u->%u largest8=%u fbUnchanged=%u swap=%u owner=arduino repaint=%u stackFreeB=%u\n",
        (unsigned)ok, frames, (unsigned)restoreHz, (unsigned)(micros()-releaseStart),
        (unsigned)before, (unsigned)free8(), (unsigned)beforeDma, (unsigned)dmaFree(),
        (unsigned)largest8(), (unsigned)unchanged, (unsigned)lcd.getSwapBytes(),
        (unsigned)!ok, (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    // Successful last DMA frame is left visible until the next ordinary legal.
}
#endif
