#include "esp_loading_art.h"
#include "esp_asset_pack.h"
#include "esp_native_font_sd.h"
#include <Arduino.h>
#include <SD.h>
#include <esp_heap_caps.h>
#include <stdint.h>

namespace {
uint32_t crcUpdate(uint32_t crc, const uint8_t* p, unsigned n) {
    while (n--) {
        crc ^= *p++;
        for (unsigned bit=0; bit<8; ++bit)
            crc = (crc >> 1) ^ (0xedb88320U & (0U-(crc & 1U)));
    }
    return crc;
}
bool openExact(File& file, const char* path, unsigned bytes) {
    file = SD.open(path, FILE_READ);
    return file && !file.isDirectory() && file.size() == bytes;
}
}

extern "C" void EspLoadingArt_release(uint16_t* strip) {
    if (strip) heap_caps_free(strip);
}

extern "C" int EspLoadingArt_begin(uint16_t* fb, uint16_t** strip) {
    if (!fb || !strip || *strip) return 0;
    if (!EspAssetPack_musicSdSafe()) {
        Serial.printf("[LOADART] FALLBACK reason=sd-owned\n");
        return 0;
    }
    EspNativeFontSd_suspend();
    const unsigned before = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    uint16_t* lit = static_cast<uint16_t*>(heap_caps_malloc(
        ESP_LOADING_ART_BAR_BYTES, MALLOC_CAP_8BIT | MALLOC_CAP_INTERNAL));
    if (!lit || heap_caps_get_free_size(MALLOC_CAP_8BIT) < 32768U ||
        heap_caps_get_largest_free_block(MALLOC_CAP_8BIT) < 16384U) {
        EspLoadingArt_release(lit);
        Serial.printf("[LOADART] FALLBACK reason=heap heap8=%u\n", before);
        return 0;
    }

    /* Read/validate the entire small lit strip first, so missing or invalid
     * bar never dirties the background. Close before opening the frame. */
    File bar;
    bool ok = openExact(bar, "/doomrpg/img/loading_160_bar_on.rgb565",
                        ESP_LOADING_ART_BAR_BYTES);
    if (ok) {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(lit);
        ok = bar.read(bytes, ESP_LOADING_ART_BAR_BYTES) == ESP_LOADING_ART_BAR_BYTES &&
             (crcUpdate(0xffffffffU, bytes, ESP_LOADING_ART_BAR_BYTES)^0xffffffffU)
                 == ESP_LOADING_ART_BAR_CRC;
    }
    if (bar) bar.close();
    if (!ok) {
        EspLoadingArt_release(lit);
        Serial.printf("[LOADART] FALLBACK reason=bar-size-io-crc\n");
        return 0;
    }

    File frame;
    ok = openExact(frame, "/doomrpg/img/loading_160_frame.rgb565",
                   ESP_LOADING_ART_FRAME_BYTES);
    uint8_t row[ESP_LOADING_ART_W * 2];
    uint32_t crc = 0xffffffffU;
    unsigned rows = 0;
    for (unsigned y=0; ok && y<ESP_LOADING_ART_H; ++y) {
        ok = frame.read(row, sizeof(row)) == sizeof(row);
        if (!ok) break;
        crc = crcUpdate(crc, row, sizeof(row));
        for (unsigned x=0; x<ESP_LOADING_ART_W; ++x) {
            const uint16_t p = static_cast<uint16_t>(row[2*x] |
                                   (static_cast<unsigned>(row[2*x+1]) << 8));
            if (p != 0xf81fU) fb[y*ESP_LOADING_ART_W+x] = p;
        }
        ++rows;
    }
    if (frame) frame.close();
    ok = ok && rows == ESP_LOADING_ART_H &&
         (crc^0xffffffffU) == ESP_LOADING_ART_FRAME_CRC;
    if (!ok) {
        EspLoadingArt_release(lit);
        Serial.printf("[LOADART] FALLBACK reason=frame-size-io-crc rows=%u\n", rows);
        return rows ? -1 : 0;
    }
    *strip = lit;
    Serial.printf("[LOADART] ACTIVE rows=%u bytes=%u scratch=320 retained=%u heap8=%u->%u\n",
                  rows, ESP_LOADING_ART_FRAME_BYTES+ESP_LOADING_ART_BAR_BYTES,
                  ESP_LOADING_ART_BAR_BYTES, before,
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
    return 1;
}
