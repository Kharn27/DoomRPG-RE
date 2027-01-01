#include "platform_video.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lcd.h"
#endif

#include <Arduino.h>
#include <TFT_eSPI.h>

#include <algorithm>

#include "platform_video_config.h"
#include "esp_video_nearest.h"
#include "esp_res60_layout.h"
#include "esp_res60_world_probe.h"
#if DOOMRPG_RES60_P43_BILLBOARDS
#include "esp_res60_cross_tiles.h"
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
#include "esp_res60_tile_witness.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_door_animator.h"
#include "esp_map_line_state.h"
#include "esp_map_line_texture_state.h"
#endif
#endif
#if DOOMRPG_RES60_P17_HEAP_SNAPSHOT
#include "esp_res60_world_preview.h"
#endif
#if DOOMRPG_RES60_P20_COMPACT_SERIAL
#include "esp_res60_serial_policy.h"
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
#include "esp_res60_inventory_cache.h"
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
#include "esp_res60_map_lease.h"
#endif
#if DOOMRPG_RES60_P11_PROFILE
#include "esp_res60_profile.h"
extern "C" uint32_t EspRes60Profile_nowUs(void) {
    return micros();
}
#endif
#if DOOMRPG_RES60_P7_NAV
#include "esp_res60_nav.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_asset_pack.h"
#endif
#if DOOMRPG_RES60_P5_TITLE
#include "esp_res60_title_preview.h"
#endif
#if DOOMRPG_RES60_P6_MENU
#include "esp_res60_menu.h"
#endif
#if DOOMRPG_RES60_P3_WORLD
#include <esp_heap_caps.h>
#endif
#include "esp_native_backlight.h"
#include "esp_native_orientation.h"
#include "esp_uac_menu_preview.h"
#include "esp_end_mission.h"
#include "esp_load_save_ui.h"
#include "esp_level_up_ui.h"
#include "esp_arsenal_ui.h"
#include "esp_inventory_ui.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "doomrpg_log.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_controls.h"
#include "esp_native_gameplay_transition_handoff.h"
#include "esp_turn_lamp.h"
#include "esp_perf_dualcore.h"
#if !DOOMRPG_RES60_P1_DIAGNOSTIC && DOOMRPG_PERF_LCD_REGION_P2 && !DOOMRPG_ESP32_SCREEN_DIAGNOSTICS && !DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
#define LCDREG2_ACTIVE 1
#include "esp_lcd_region_exact.h"
#include <esp_heap_caps.h>
#else
#define LCDREG2_ACTIVE 0
#endif
#if LCDREG2_ACTIVE && DOOMRPG_PERF_LCD_REGION_P1
#error "P1 observation and P2 exact transport must not run together"
#endif
#if DOOMRPG_PERF_LCD_REGION_P1 && !DOOMRPG_RES60_P1_DIAGNOSTIC
#include "esp_lcd_region_audit.h"
#include <esp_heap_caps.h>
#endif
#if DOOMRPG_RES60_P1_DIAGNOSTIC && DOOMRPG_PERF_LCD_REGION_P1
#error "Classic LCD observation cannot run in RES60"
#endif
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include "cyd_test_res60.h"
#include "cyd_test_live.h"
#include <cstring>
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_redraw_audit.h"
#endif

namespace {

TFT_eSPI* platformDisplay = nullptr;
uint16_t* framebuffer = nullptr;
#if LCDREG2_ACTIVE
static_assert(DOOMRPG_LOGICAL_WIDTH==160 && DOOMRPG_LOGICAL_HEIGHT==120 &&
              DOOMRPG_INTEGER_SCALE==2, "classic CYD only");
LcdRegionPool::Cache regionExact={};
LcdRegionPool::Stats region2={};
void region2Report() {
    const auto& a=region2;
    if(!a.frames || a.frames==a.lastReport) return;
    region2.lastReport=a.frames;
    Serial.printf("[LCDREG6] batch=%u frames=%u partial=%u full=%u bytes=%u saved=%u windows=%u equalRows=%u cachedRows=%u topRows=%u topSkipped=%u force=%u planUs=%u commitUs=%u lcdUs=%u totalUs=%u partialUs=%u fullUs=%u invalid=%u valid=%08x used=%05x stateB=%u heap8=%u largest8=%u stackHwm=%u\n",
       (unsigned)(a.batch+1u),(unsigned)a.frames,(unsigned)a.partial,(unsigned)(a.frames-a.partial),
       (unsigned)a.bytes,(unsigned)(a.frames*LcdRegionExact::FrameBytes-a.bytes),
       (unsigned)a.windows,(unsigned)a.equalRows,(unsigned)a.cachedRows,(unsigned)a.topRows,(unsigned)a.topSkipped,(unsigned)a.forced,
       (unsigned)a.planUs,(unsigned)a.commitUs,(unsigned)a.lcdUs,(unsigned)a.totalUs,
       (unsigned)a.partialUs,(unsigned)a.fullUs,(unsigned)a.invalid,
       (unsigned)regionExact.valid,(unsigned)regionExact.used,(unsigned)(sizeof(regionExact)+sizeof(region2)),
       (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
       (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
       (unsigned)uxTaskGetStackHighWaterMark(nullptr));
}
void region2Invalidate() {
    if(regionExact.valid) ++region2.invalid;
    regionExact.invalidate();
    region2Report();
}
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
static_assert(DOOMRPG_LOGICAL_WIDTH==160 && DOOMRPG_LOGICAL_HEIGHT==120 &&
              DOOMRPG_INTEGER_SCALE==2, "classic CYD only");
LcdRegionAudit::Observer regionAudit={};
uint32_t regionLastReport=0;
unsigned regionReports=0;
void regionReport() {
    const auto& a=regionAudit;
    if (!a.frames || a.frames==regionLastReport || regionReports>=48) return;
    regionLastReport=a.frames; ++regionReports;
    Serial.printf("[LCDREG1] frames=%u paired=%u busy=%u actualBytes=%u rowSaved=%u bandSaved=%u busySaved=%u runs=%u bandRuns=%u scanUs=%u scanMax=%u lcdUs=%u totalUs=%u stateB=%u heap8=%u largest8=%u stackHwm=%u\n",
        (unsigned)a.frames,(unsigned)a.paired,(unsigned)a.busyFrames,
        (unsigned)(a.frames*LcdRegionAudit::FrameBytes),(unsigned)a.rowSaved,
        (unsigned)a.bandSaved,(unsigned)a.busySaved,(unsigned)a.runs,(unsigned)a.bandRuns,
        (unsigned)a.scanUs,(unsigned)a.scanMax,(unsigned)a.lcdUs,(unsigned)a.totalUs,
        (unsigned)sizeof(a),(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
        (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    Serial.printf("[LCDREG1] bands frames=%u dirty=%u,%u,%u unknown=%u,%u,%u changedFrames=%u,%u,%u unknownFrames=%u,%u,%u invDisplay=%u invRegion=%u invLamp=%u invUac=%u invEnd=%u invModal=%u invDebug=%u regionBytes=%u regionWindows=%u lampBytes=%u lampWindows=%u\n",
        (unsigned)a.frames,(unsigned)a.dirty[0],(unsigned)a.dirty[1],(unsigned)a.dirty[2],
        (unsigned)a.unknown[0],(unsigned)a.unknown[1],(unsigned)a.unknown[2],
        (unsigned)a.bandChanged[0],(unsigned)a.bandChanged[1],(unsigned)a.bandChanged[2],
        (unsigned)a.bandUnknown[0],(unsigned)a.bandUnknown[1],(unsigned)a.bandUnknown[2],
        (unsigned)a.invalidations[0],(unsigned)a.invalidations[1],(unsigned)a.invalidations[2],
        (unsigned)a.invalidations[3],(unsigned)a.invalidations[4],(unsigned)a.invalidations[5],
        (unsigned)a.invalidations[6],(unsigned)a.regionBytes,(unsigned)a.regionWindows,
        (unsigned)a.lampBytes,(unsigned)a.lampWindows);
}
#endif
#if DOOMRPG_RES60_P16_HEAP_TOPOLOGY
/* One extra byte of BSS (plus compiler alignment), no large arrays or
 * malloc. The profiler is used only AFTER the P11 time capture. */
static uint8_t res60P16WarmDumped=0U;
static void res60P16_printHeapTopology(const char* phase) {
    multi_heap_info_t before{};
    heap_caps_get_info(&before,MALLOC_CAP_8BIT);
    Serial.printf("[RES60P16] REGIONS phase=%s beforeFree=%u beforeLargest=%u beforeMin=%u freeBlocks=%u allocatedBlocks=%u totalBlocks=%u\n",
                  phase,(unsigned)before.total_free_bytes,
                  (unsigned)before.largest_free_block,
                  (unsigned)before.minimum_free_bytes,
                  (unsigned)before.free_blocks,
                  (unsigned)before.allocated_blocks,
                  (unsigned)before.total_blocks);
    /* Per-capability internal heap-region addresses, NOT a new allocator.
     * Published once after framebuffer allocation and once after first HIT. */
    heap_caps_print_heap_info(MALLOC_CAP_8BIT);
    multi_heap_info_t after{};
    heap_caps_get_info(&after,MALLOC_CAP_8BIT);
    Serial.printf("[RES60P16] OBSERVER phase=%s freeAfter=%u largestAfter=%u freeDelta=%ld largestDelta=%ld neutral=%u\n",
                  phase,(unsigned)after.total_free_bytes,
                  (unsigned)after.largest_free_block,
                  (long)after.total_free_bytes-(long)before.total_free_bytes,
                  (long)after.largest_free_block-(long)before.largest_free_block,
                  (unsigned)(after.total_free_bytes==before.total_free_bytes &&
                             after.largest_free_block==before.largest_free_block));
}
#endif

/* Physical-only overlay: snapshot the exact last presented HUD patch, not
 * the potentially newer shared framebuffer. No owner edits, heap, PAK or
 * world redraw. 6x6 logical pixels inside the AUTOMAP touch zone (128..159). */
constexpr int kLampLeft = 152, kLampTop = 2, kLampSize = 6;
static_assert(kLampLeft + kLampSize <= DOOMRPG_LOGICAL_WIDTH &&
              kLampTop + kLampSize <= 20 && DOOMRPG_INTEGER_SCALE == 2,
              "turn lamp must fit classic CYD top HUD");
uint16_t lampUnderlay[kLampSize * kLampSize];
EspTurnLampState lampState = {};
bool lampWorldFrame = false;

void turnLampWrite(bool on) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_LAMP);
#endif
    if (platformDisplay == nullptr) return;
    const int width = kLampSize * DOOMRPG_INTEGER_SCALE;
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Lamp,kLampTop,kLampSize,288);
#endif
    uint16_t row[kLampSize * DOOMRPG_INTEGER_SCALE];
    platformDisplay->startWrite();
    platformDisplay->setAddrWindow(kLampLeft * DOOMRPG_INTEGER_SCALE,
                                  kLampTop * DOOMRPG_INTEGER_SCALE,
                                  width, width);
    for (int y = 0; y < kLampSize; ++y) {
        for (int x = 0; x < kLampSize; ++x) {
            const bool edge = x == 0 || y == 0 ||
                              x == kLampSize-1 || y == kLampSize-1;
            const uint16_t color = on ? (edge ? 0x0000U : 0xF800U)
                                      : lampUnderlay[y*kLampSize+x];
            row[x*2] = row[x*2+1] = color;
        }
        for (int repeat = 0; repeat < DOOMRPG_INTEGER_SCALE; ++repeat)
            platformDisplay->pushPixels(row, width);
    }
    platformDisplay->endWrite();
}

/* Dedicated backlight LEDC channel; no RGB565 data or frame presentation is
 * ever modified by this owner. TFT_eSPI initializes active-high GPIO21. */
constexpr uint8_t kBacklightChannel = 7U;
constexpr uint32_t kBacklightFrequencyHz = 5000U;
constexpr uint8_t kBacklightResolutionBits = 8U;
bool backlightReady = false;
uint8_t backlightPercent = 100U;
uint8_t currentOrientation = ESP32_ORIENTATION_NORMAL;

#if !defined(TFT_BL) || TFT_BL != 21 || !defined(TFT_BACKLIGHT_ON)
#error "CYD backlight PWM requires active-high TFT_BL=21"
#endif

/* Two classic CYD ILI9341 batches require opposite LCD inversion.
 * Both release environments share the same native engine and framebuffer.
 * Gamma is calibrated independently for the two physical panel batches.
 * Reapply gamma and polarity after setRotation() on both boards. */
#ifndef DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
#define DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION 0
#endif
#if DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION != 0 && DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION != 1
#error "CYD alternate panel inversion flag must be 0 or 1"
#endif


constexpr size_t kPixelCount =
    static_cast<size_t>(DOOMRPG_VIDEO_BUFFER_WIDTH) * DOOMRPG_VIDEO_BUFFER_HEIGHT;
constexpr size_t kFramebufferBytes = kPixelCount * sizeof(uint16_t);

/* LCD-C1 on classic CYD FAIL (photo, 15 Nov 2026): copying both gamma
 * tables from the accepted INV-OFF panel into the INV-ON first CYD produced
 * severely washed-out cyan highlights. LCD-C2 isolates only E1 as the trial:
 * restore exact proven classic E0 bytes from merged PR #341, but retain
 * the published ILI9341_DRIVER negative E1. The accepted alternate panel
 * still writes its EXACT previous E0/E1 bytes with INV OFF. No RGB565/FB,
 * renderer, PAK, touch, gameplay, backlight or panel power changes. */
#if !DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
constexpr uint8_t kCydClassicLegacyE0Gamma[15] = {
    0x00, 0x15, 0x17, 0x07, 0x11, 0x06, 0x2b, 0x56,
    0x3c, 0x05, 0x10, 0x0f, 0x3f, 0x3f, 0x0f,
};
#else
constexpr uint8_t kCydPanelPositiveGamma[15] = {
    0x0f, 0x31, 0x2b, 0x0c, 0x0e, 0x08, 0x4e, 0xf1,
    0x37, 0x07, 0x10, 0x03, 0x0e, 0x09, 0x00,
};
#endif
constexpr uint8_t kCydPanelNegativeGamma[15] = {
    0x00, 0x0e, 0x14, 0x03, 0x11, 0x07, 0x31, 0xc1,
    0x48, 0x08, 0x0f, 0x0c, 0x31, 0x36, 0x0f,
};

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
constexpr int kDebugOverlayMaxZones = 8;

struct DebugOverlayZone {
    int16_t left;
    int16_t top;
    int16_t right;
    int16_t bottom;
    bool valid;
};

DebugOverlayZone debugOverlayZones[kDebugOverlayMaxZones]{};
int debugOverlayZoneCount = 0;
bool debugTouchValid = false;
int16_t debugTouchX = 0;
int16_t debugTouchY = 0;
#endif

uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue) {
    return static_cast<uint16_t>(((red & 0xf8) << 8) |
                                 ((green & 0xfc) << 3) | (blue >> 3));
}

void applyCydInvertedGammaProfile() {
    if (platformDisplay == nullptr) {
        return;
    }

    /* Keep power/VCOM/frame-rate, BGR, selector and the INV polarity.
     * C2 differs from merged main ONLY on classic INVON E1; second-panel
     * INV OFF gamma command stream remains byte-for-byte unchanged. */
    platformDisplay->writecommand(0xf2);
    platformDisplay->writedata(0x00);
    platformDisplay->writecommand(0x26);
    platformDisplay->writedata(0x01);

    platformDisplay->writecommand(0xe0);
#if DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
    for (size_t i = 0; i < sizeof(kCydPanelPositiveGamma); ++i) {
        platformDisplay->writedata(kCydPanelPositiveGamma[i]);
    }
#else
    for (size_t i = 0; i < sizeof(kCydClassicLegacyE0Gamma); ++i) {
        platformDisplay->writedata(kCydClassicLegacyE0Gamma[i]);
    }
#endif

    platformDisplay->writecommand(0xe1);
    for (size_t i = 0; i < sizeof(kCydPanelNegativeGamma); ++i) {
        platformDisplay->writedata(kCydPanelNegativeGamma[i]);
    }

#if DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
    platformDisplay->invertDisplay(false); /* alternative LCD INV OFF */
#else
    platformDisplay->invertDisplay(true);  /* classic calibrated LCD INV ON */
#endif
    platformDisplay->setSwapBytes(true);
}

void setPixel(int x, int y, uint16_t color) {
    if (framebuffer == nullptr || x < 0 || y < 0 ||
        x >= DOOMRPG_VIDEO_BUFFER_WIDTH || y >= DOOMRPG_VIDEO_BUFFER_HEIGHT) {
        return;
    }
    framebuffer[y * DOOMRPG_VIDEO_BUFFER_WIDTH + x] = color;
}

void fillRect(int x, int y, int width, int height, uint16_t color) {
    if (framebuffer == nullptr || width <= 0 || height <= 0) {
        return;
    }

    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(DOOMRPG_VIDEO_BUFFER_WIDTH, x + width);
    const int y1 = std::min(DOOMRPG_VIDEO_BUFFER_HEIGHT, y + height);

    for (int row = y0; row < y1; ++row) {
        std::fill(framebuffer + row * DOOMRPG_VIDEO_BUFFER_WIDTH + x0,
                  framebuffer + row * DOOMRPG_VIDEO_BUFFER_WIDTH + x1, color);
    }
}

void drawLine(int x0, int y0, int x1, int y1, uint16_t color) {
    const int dx = abs(x1 - x0);
    const int sx = x0 < x1 ? 1 : -1;
    const int dy = -abs(y1 - y0);
    const int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true) {
        setPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        const int doubled = error * 2;
        if (doubled >= dy) {
            error += dy;
            x0 += sx;
        }
        if (doubled <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
void drawDebugOverlay() {
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Debug);
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_DEBUG);
#endif
    if (platformDisplay == nullptr) {
        return;
    }

    for (int i = 0; i < debugOverlayZoneCount; ++i) {
        const DebugOverlayZone& zone = debugOverlayZones[i];
        if (!zone.valid) {
            continue;
        }

        const int x0 = zone.left * DOOMRPG_INTEGER_SCALE;
        const int y0 = zone.top * DOOMRPG_INTEGER_SCALE;
        const int x1 = ((zone.right + 1) * DOOMRPG_INTEGER_SCALE) - 1;
        const int y1 = ((zone.bottom + 1) * DOOMRPG_INTEGER_SCALE) - 1;
        const int width = x1 - x0 + 1;
        const int height = y1 - y0 + 1;

        platformDisplay->drawRect(x0, y0, width, height, TFT_RED);
        if (width > 4 && height > 4) {
            platformDisplay->drawRect(x0 + 1, y0 + 1,
                                      width - 2, height - 2, TFT_RED);
        }
    }

    if (debugTouchValid) {
        const int x0 = std::max(0, static_cast<int>(debugTouchX) - 6);
        const int x1 = std::min(DOOMRPG_PHYSICAL_WIDTH - 1,
                                static_cast<int>(debugTouchX) + 6);
        const int y0 = std::max(0, static_cast<int>(debugTouchY) - 6);
        const int y1 = std::min(DOOMRPG_PHYSICAL_HEIGHT - 1,
                                static_cast<int>(debugTouchY) + 6);

        platformDisplay->drawFastHLine(x0, debugTouchY,
                                       x1 - x0 + 1, TFT_CYAN);
        platformDisplay->drawFastVLine(debugTouchX, y0,
                                       y1 - y0 + 1, TFT_CYAN);
        platformDisplay->drawCircle(debugTouchX, debugTouchY, 3, TFT_YELLOW);
    }
}
#endif

}  // namespace

bool PlatformVideo_begin(TFT_eSPI* display) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_DISPLAY);
#endif
    platformDisplay = display;
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Display);
#endif
    if (platformDisplay == nullptr) {
        Serial.println("[VIDEO] No TFT attached");
        return false;
    }

#if DOOMRPG_RES60_P16_HEAP_TOPOLOGY
    /* Capture BEFORE calloc, do not print here: lazy UART/log initialization
     * could otherwise alter the very allocation topology under inspection. */
    multi_heap_info_t p16BeforeFramebuffer{};
    heap_caps_get_info(&p16BeforeFramebuffer,MALLOC_CAP_8BIT);
    const bool p16WasAllocated=framebuffer!=nullptr;
#endif
    if (framebuffer == nullptr) {
        framebuffer = static_cast<uint16_t*>(calloc(kPixelCount, sizeof(uint16_t)));
        if (framebuffer == nullptr) {
            Serial.printf("[VIDEO] Unable to allocate %u-byte framebuffer\n",
                          static_cast<unsigned int>(kFramebufferBytes));
            return false;
        }
    }

#if DOOMRPG_RES60_P16_HEAP_TOPOLOGY
    multi_heap_info_t p16AfterFramebuffer{};
    heap_caps_get_info(&p16AfterFramebuffer,MALLOC_CAP_8BIT);
    Serial.printf("[RES60P16] FRAMEBUFFER wasAllocated=%u bytes=%u addr=%p freeBefore=%u freeAfter=%u largestBefore=%u largestAfter=%u minBefore=%u minAfter=%u freeBlocksBefore=%u freeBlocksAfter=%u\n",
                  (unsigned)p16WasAllocated,(unsigned)kFramebufferBytes,
                  static_cast<void*>(framebuffer),
                  (unsigned)p16BeforeFramebuffer.total_free_bytes,
                  (unsigned)p16AfterFramebuffer.total_free_bytes,
                  (unsigned)p16BeforeFramebuffer.largest_free_block,
                  (unsigned)p16AfterFramebuffer.largest_free_block,
                  (unsigned)p16BeforeFramebuffer.minimum_free_bytes,
                  (unsigned)p16AfterFramebuffer.minimum_free_bytes,
                  (unsigned)p16BeforeFramebuffer.free_blocks,
                  (unsigned)p16AfterFramebuffer.free_blocks);
    res60P16_printHeapTopology("framebuffer-ready");
#endif
    applyCydInvertedGammaProfile();

    if (!backlightReady) {
        if (ledcSetup(kBacklightChannel, kBacklightFrequencyHz,
                      kBacklightResolutionBits) <= 0.0) {
            Serial.println("[BACKLIGHT] FAILED LEDC setup; video remains usable, Luminosite setting unavailable");
        } else {
            ledcAttachPin(TFT_BL, kBacklightChannel);
            ledcWrite(kBacklightChannel, 255U);
            backlightPercent = 100U;
            backlightReady = true;
            Serial.println("[BACKLIGHT] READY pin=21 active=HIGH pwm=5000Hz/8bit channel=7 percent=100 persistence=native-sd-config");
        }
    }

#if DOOMRPG_RES60_P1_DIAGNOSTIC
    Serial.printf("[VIDEO] RES60-P1 VIDEO-ONLY framebuffer %dx%d RGB565, %u bytes\n",
                  DOOMRPG_VIDEO_BUFFER_WIDTH, DOOMRPG_VIDEO_BUFFER_HEIGHT,
                  static_cast<unsigned int>(kFramebufferBytes));
    Serial.printf("[VIDEO] Physical output %dx%d fractional nearest 5/3; gameplay=NOT_STARTED\n",
                  DOOMRPG_PHYSICAL_WIDTH, DOOMRPG_PHYSICAL_HEIGHT);
#else
    Serial.printf("[VIDEO] Logical framebuffer %dx%d RGB565, %u bytes\n",
                  DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
                  static_cast<unsigned int>(kFramebufferBytes));
    Serial.printf("[VIDEO] Physical output %dx%d, integer scale %dx\n",
                  DOOMRPG_PHYSICAL_WIDTH, DOOMRPG_PHYSICAL_HEIGHT,
                  DOOMRPG_INTEGER_SCALE);
#endif
#if DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
    Serial.println("[VIDEO] CYD display profile alternate-panel inversion=off gamma=ILI9341-driver-E0E1-trial BGR=unchanged resampling=nearest framebuffer=untouched");
#else
    Serial.println("[VIDEO] CYD display profile classic inversion=on gamma=classic-E0-driver-E1-trial BGR=unchanged resampling=nearest framebuffer=untouched");
#endif
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    Serial.println("[HITBOX] Physical overlay enabled; framebuffer hashes remain untouched");
#endif
#if DOOMRPG_RES60_P17_HEAP_SNAPSHOT
    /* P17 acquisition happens once only AFTER framebuffer allocation and
     * P16 framebuffer-ready probes. This is an A/B of allocator topology.
     * Fail before showing any geometry and rollback the owned framebuffer. */
    const size_t p17LargestBefore=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    const size_t p17FreeBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    if (!EspRes60Preview_snapshotBegin()) {
        free(framebuffer);
        framebuffer=nullptr;
        Serial.println("[RES60P17] FAIL CLOSED stage=one-shot-6144B-owner");
        return false;
    }
    Serial.printf("[RES60P17] SNAPSHOT owner=HEAP bytes=6144 addr=%p framebuffer=%p heap8Before=%u heap8After=%u largest8Before=%u largest8After=%u minHeap8=%u lifecycle=once-after-framebuffer\n",
                  EspRes60Preview_snapshotAddress(),(void*)framebuffer,
                  (unsigned)p17FreeBefore,
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
                  (unsigned)p17LargestBefore,
                  (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
                  (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
#if DOOMRPG_RES60_P18_LOCAL_SNAPSHOT
    Serial.println("[RES60P18] ALIAS source=P17-heap localPerFrame=1 allocationsPerRay=0 framebuffers=1");
#endif
#endif
    return true;
}

extern "C" int Esp32Orientation_isReady(void) {
    return platformDisplay != nullptr && framebuffer != nullptr &&
           platformDisplay->width() == DOOMRPG_PHYSICAL_WIDTH &&
           platformDisplay->height() == DOOMRPG_PHYSICAL_HEIGHT;
}

extern "C" uint8_t Esp32Orientation_get(void) {
    return currentOrientation;
}

extern "C" int Esp32Orientation_set(uint8_t orientation) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_DISPLAY);
#endif
    if (!Esp32Orientation_valid(orientation) || !Esp32Orientation_isReady()) {
        Serial.printf("[ORIENTATION] REJECT requested=%u current=%u ready=%d\n",
                      (unsigned)orientation, (unsigned)currentOrientation,
                      Esp32Orientation_isReady());
        return 0;
    }
    if (orientation == currentOrientation) return 1;
    const uint8_t before = currentOrientation;
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Display);
#endif
    const uint8_t rotation = orientation == ESP32_ORIENTATION_INVERSE ? 3U : 1U;
    platformDisplay->setRotation(rotation);
    if (platformDisplay->width() != DOOMRPG_PHYSICAL_WIDTH ||
        platformDisplay->height() != DOOMRPG_PHYSICAL_HEIGHT) {
        platformDisplay->setRotation(before == ESP32_ORIENTATION_INVERSE ? 3U : 1U);
        applyCydInvertedGammaProfile();
        Serial.printf("[ORIENTATION] ROLLBACK invalid-dimensions requested=%u restored=%u\n",
                      (unsigned)orientation, (unsigned)before);
        return 0;
    }
    applyCydInvertedGammaProfile(); /* Hardware gamma/inversion remain unchanged. */
    currentOrientation = orientation; /* Input consults the same owner, never its own copy. */
    Serial.printf("[ORIENTATION] SET %s->%s rotation=%u physical=%dx%d framebuffer=untouched gamma=preserved\n",
                  before ? "INVERSE" : "NORMAL", orientation ? "INVERSE" : "NORMAL",
                  (unsigned)rotation, platformDisplay->width(), platformDisplay->height());
    return 1;
}

extern "C" int Esp32Backlight_isReady(void) {
    return backlightReady ? 1 : 0;
}

extern "C" uint8_t Esp32Backlight_percent(void) {
    return backlightPercent;
}

extern "C" int Esp32Backlight_setPercent(uint8_t percent) {
    if (!backlightReady ||
        (percent != 25U && percent != 50U &&
         percent != 75U && percent != 100U)) {
        return 0;
    }

    const uint32_t duty = ((uint32_t)percent * 255U + 50U) / 100U;
    ledcWrite(kBacklightChannel, duty);
    backlightPercent = percent;
    Serial.printf("[BACKLIGHT] SET percent=%u duty=%u/255 gpio=21 frame=untouched gameplayRng=untouched\n",
                  (unsigned int)percent, (unsigned int)duty);
    return 1;
}

uint16_t* PlatformVideo_framebuffer() {
    return framebuffer;
}

size_t PlatformVideo_framebufferSizeBytes() {
    return kFramebufferBytes;
}

void PlatformVideo_clear(uint16_t color) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_CLEAR);
#endif
    if (framebuffer == nullptr) {
        return;
    }
    std::fill(framebuffer, framebuffer + kPixelCount, color);
}

/* The ILI9341 owns the unchanged wallpaper in GRAM. Never present the
 * entire shared framebuffer during LOADING: map/priming code may overwrite
 * it while the 4-MB PAK is copied to internal flash. Region pixels must be
 * fully opaque, freshly painted by the caller (currently the 128x18 bar).
 * No SD/PAK access, heap allocation, framebuffer copy or hidden full redraw. */
bool PlatformVideo_presentRegion(int logicalLeft, int logicalTop,
                                 int logicalWidth, int logicalHeight) {
#if defined(ESP_ARSENAL_NATIVE) && ESP_ARSENAL_NATIVE
    if(EspArsenalUi_active()||EspHubHd_active())return true; // physical modal owns all LCD pixels
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_REGION);
#endif
    if (platformDisplay == nullptr || framebuffer == nullptr ||
        logicalLeft < 0 || logicalTop < 0 ||
        logicalWidth <= 0 || logicalHeight <= 0 ||
        logicalWidth > DOOMRPG_LOGICAL_WIDTH ||
        logicalHeight > DOOMRPG_LOGICAL_HEIGHT ||
        logicalLeft > DOOMRPG_LOGICAL_WIDTH - logicalWidth ||
        logicalTop > DOOMRPG_LOGICAL_HEIGHT - logicalHeight) return false;

#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Region,logicalTop,logicalHeight,
                           unsigned(logicalWidth)*unsigned(logicalHeight)*8u);
#endif
#if LCDREG2_ACTIVE
    region2Invalidate(); // every independent regional transfer is a conservative boundary
#endif
    /* A regional owner can replace the patch independently of this lamp.
     * Forget the old baseline on overlap; never restore stale HUD pixels. */
    if (!EspNativeResidentGameplay_turnLampWorld() ||
        (logicalLeft < kLampLeft+kLampSize && logicalLeft+logicalWidth > kLampLeft &&
         logicalTop < kLampTop+kLampSize && logicalTop+logicalHeight > kLampTop)) {
        lampWorldFrame = false;
        EspTurnLamp_reset(&lampState);
    }
    uint16_t outputRow[DOOMRPG_PHYSICAL_WIDTH]; /* <=640B stack; no heap */
    const int scaledWidth = logicalWidth * DOOMRPG_INTEGER_SCALE;
    platformDisplay->startWrite();
    platformDisplay->setAddrWindow(logicalLeft * DOOMRPG_INTEGER_SCALE,
                                   logicalTop * DOOMRPG_INTEGER_SCALE,
                                   scaledWidth,
                                   logicalHeight * DOOMRPG_INTEGER_SCALE);
    for (int y = logicalTop; y < logicalTop + logicalHeight; ++y) {
        const uint16_t* source = framebuffer +
            y * DOOMRPG_LOGICAL_WIDTH + logicalLeft;
        for (int x = 0; x < logicalWidth; ++x) {
            const uint16_t color = source[x];
            const int scaledX = x * DOOMRPG_INTEGER_SCALE;
            outputRow[scaledX] = color;
            outputRow[scaledX + 1] = color;
        }
        for (int repeat = 0; repeat < DOOMRPG_INTEGER_SCALE; ++repeat)
            platformDisplay->pushPixels(outputRow, scaledWidth);
    }
    platformDisplay->endWrite();
    return true;
}

void PlatformVideo_serviceTurnLamp() {
    if (!lampWorldFrame || !EspNativeResidentGameplay_turnLampWorld()) {
        /* A modal/transition owns the next paint; never restore world HUD
         * over it. Its opaque presentation replaces the physical patch. */
        lampWorldFrame = false;
        EspTurnLamp_reset(&lampState);
        return;
    }
    const int change = EspTurnLamp_update(&lampState, millis(),
                         EspNativeResidentGameplay_turnLampBusy());
    if (change != 0) turnLampWrite(change > 0);
}

/* WAIT_STATS is the only caller. The logical fallback remains untouched. */
extern "C" int EspEndMission_present(const EspEndMissionReport* report) {
    if (platformDisplay==nullptr || framebuffer==nullptr ||
        DOOMRPG_PHYSICAL_WIDTH!=ESP_EM_WIDTH || DOOMRPG_PHYSICAL_HEIGHT!=ESP_EM_HEIGHT)
        return 0;
    lampWorldFrame=false;
    EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::EndMission);
    regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspEndMission_draw(platformDisplay,report);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
#endif
    return ok;
}

extern "C" int EspPlayerDeath_present(const EspPlayerDeathReport* report) {
    if(platformDisplay==nullptr||framebuffer==nullptr||
       DOOMRPG_PHYSICAL_WIDTH!=ESP_EM_WIDTH||DOOMRPG_PHYSICAL_HEIGHT!=ESP_EM_HEIGHT)
        return 0;
    lampWorldFrame=false;
    EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::EndMission);
    regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspPlayerDeath_draw(platformDisplay,report);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
#endif
    return ok;
}

/* LEVEL UP is a physical-only presentation of the existing logical modal. */
extern "C" int EspLevelUpUi_present(const EspNativeGameplayLevelUpView* view) {
    if(!platformDisplay || !framebuffer || !view ||
       DOOMRPG_PHYSICAL_WIDTH!=ESP_LU_WIDTH || DOOMRPG_PHYSICAL_HEIGHT!=ESP_LU_HEIGHT)
        return 0;
    if(!EspNativeResidentGameplay_pickupWorldPresent())EspPickupMini_suspend();
    lampWorldFrame=false;
    EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::EndMission);
    regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspLevelUpUi_draw(platformDisplay,view);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
#endif
    return ok;
}

/* Physical LOAD owner uses the same modal invalidation boundary as UAC.
 * Caller owns fallback: any failed strip causes a complete classic redraw. */
struct RootRevealGuard {
    bool hidden;
    uint32_t started;
    explicit RootRevealGuard(bool hide):hidden(hide),started(0U) {
        if(hidden){
            started=millis();
            ledcWrite(kBacklightChannel,0U);
        }
    }
    ~RootRevealGuard(){
        if(hidden){
            const uint32_t duty=((uint32_t)backlightPercent*255U+50U)/100U;
            ledcWrite(kBacklightChannel,duty);
            Serial.printf("[MAIN-REVEAL] COMPLETE hiddenMs=%lu percent=%u duty=%u framebufferExtra=0\n",
                (unsigned long)(millis()-started),(unsigned)backlightPercent,(unsigned)duty);
        }
    }
};

extern "C" int EspLoadSave_present(const EspLoadSaveReport* report) {
    if(!platformDisplay || !framebuffer || !report)return 0;
    RootRevealGuard rootReveal(!report->pulseOnly && EspUacMenuPreview_needsRootReveal() && backlightReady);
    if(!report->pulseOnly){
    lampWorldFrame=false;
    EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Uac);
    regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    }
    const int ok=EspLoadSave_draw(platformDisplay,report);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){
        if(report->pulseOnly)EspRedrawAudit_event(ESP_REDRAW_REGION);
        else{EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
    }
#endif
    return ok;
}

extern "C" int EspArsenalUi_present(const EspNativeGameplayPlayerState* p,uint8_t focus,uint8_t prior){
    if(!platformDisplay||!framebuffer||!p)return 0;
    if(!EspNativeResidentGameplay_pickupWorldPresent())EspPickupMini_suspend();
    lampWorldFrame=false;EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Modal);regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspArsenalUi_draw(platformDisplay,p,focus,prior);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
#endif
    return ok;
}
extern "C" int EspInventoryUi_present(const EspNativeGameplayPlayerState* p,uint8_t focus,uint8_t prior,uint8_t bright){
    if(!platformDisplay||!framebuffer||!p)return 0;
    if(prior==ESP_INVENTORY_MISS){
        if(!EspNativeResidentGameplay_pickupWorldPresent())EspPickupMini_suspend();
        lampWorldFrame=false;EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
        regionAudit.invalidate(LcdRegionAudit::Modal);regionReport();
#endif
#if LCDREG2_ACTIVE
        region2Invalidate();
#endif
    }
    const int ok=EspInventoryUi_draw(platformDisplay,p,focus,prior,bright!=0);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){
        if(prior==ESP_INVENTORY_MISS){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
        else EspRedrawAudit_event(ESP_REDRAW_REGION);
    }
#endif
    return ok;
}
#if ESP_INVENTORY_NATIVE
extern "C" int EspNotebookUi_present(const uint16_t* logical,uint8_t page,uint8_t pages,uint8_t hasNotes){
    if(!platformDisplay||!framebuffer||logical!=framebuffer)return 0;
    if(!EspNativeResidentGameplay_pickupWorldPresent())EspPickupMini_suspend();
    lampWorldFrame=false;EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Modal);regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspNotebookUi_draw(platformDisplay,logical,page,pages,hasNotes!=0U);
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
    return ok;
}
extern "C" void EspHubHd_backFeedback(void){
    if(!platformDisplay||!framebuffer||!EspHubHd_active())return;
    if(!EspHubHd_drawBack(platformDisplay))return;
    const uint32_t start=millis();
    // Only the already consumed BACK action is in flight. Yield to audio
    // and FreeRTOS; do not dispatch another touch or a world turn here.
    while((uint32_t)(millis()-start)<200U){
        EspEntranceMusic_pumpGameplay();
        delay(5);
    }
    Serial.printf("[HUB-BACK] HOLD ms=%lu audio=serviced turn=no\n",(unsigned long)(millis()-start));
}
#endif
extern "C" int EspHubHd_present(const EspNativeGameplayPlayerState* p,uint8_t page,const EspHubHdSystemView* sys){
    if(!platformDisplay||!framebuffer||!p)return 0;
    if(!EspNativeResidentGameplay_pickupWorldPresent())EspPickupMini_suspend();
    lampWorldFrame=false;EspTurnLamp_replaced(&lampState);
#if DOOMRPG_PERF_LCD_REGION_P1
    regionAudit.invalidate(LcdRegionAudit::Modal);regionReport();
#endif
#if LCDREG2_ACTIVE
    region2Invalidate();
#endif
    const int ok=EspHubHd_draw(platformDisplay,p,page,sys);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(ok){EspRedrawAudit_event(ESP_REDRAW_FULL);EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);}
#endif
    return ok;
}
/* This is deliberately stronger than ownsWorldPresent (which also admits
 * initial frames) or the historical bool present. No lease is consumed here. */
static bool worldCandidateReady() {
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    return false;
#else
#if defined(ESP_ARSENAL_NATIVE) && ESP_ARSENAL_NATIVE
    if (EspArsenalUi_active() || EspHubHd_active()) return false;
#endif
    return platformDisplay != nullptr && framebuffer != nullptr &&
        platformDisplay->width() == DOOMRPG_PHYSICAL_WIDTH &&
        platformDisplay->height() == DOOMRPG_PHYSICAL_HEIGHT &&
        platformDisplay->getSwapBytes() &&
        EspNativeResidentGameplay_turnLampWorld() &&
        !EspNativeGameplayControls_isActive() &&
        !EspNativeGameplayTransitionHandoff_isStatsPresented() &&
        EspUacMenuPreview_canPresentWorld();
#endif
}

extern "C" int Esp32PlatformVideo_canPresentWorldCandidateBase(void) {
    return worldCandidateReady();
}

static bool presentImpl(Esp32PlatformVideoWorldReceipt* receipt) {
    uint16_t candidateRows = 0;
    if (receipt) {
        *receipt = ESP_WORLD_SCANOUT_NOT_ATTEMPTED;
        if (!worldCandidateReady()) return false;
    }
#if defined(ESP_ARSENAL_NATIVE) && ESP_ARSENAL_NATIVE
    if(EspArsenalUi_active()||EspHubHd_active())return true; // retain physical modal through logical feedback
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_FULL);
#endif
    if (platformDisplay == nullptr || framebuffer == nullptr) {
        return false;
    }
    lampWorldFrame = false;
    EspTurnLamp_replaced(&lampState);

#if !DOOMRPG_RES60_P1_DIAGNOSTIC
    /* Activated by the native MENU_MAIN touch owner without allocation.
     * The first present after root composition/heap/FNV validation consumes
     * this marker and chooses UAC-120 or the fail-closed classic fallback. */
    (void)EspUacMenuPreview_enterDefault();
    (void)EspUacMenuPreview_enterOptions();

    /* Hide the streamed logo + button rail until the first root frame is
     * complete. This scope also covers CLASSIC repaint on HD failure.
     * Do not change the persisted brightness, panel power or audio path. */
    RootRevealGuard rootReveal(EspUacMenuPreview_needsRootReveal() && backlightReady);

    /* Experimental UAC owns the *physical* scanout only while MENU_MAIN is
     * active. Do not briefly display the old dashboard before every UAC
     * selection (flicker/two SPI frame writes). The proven normal presenter
     * below remains entirely unchanged for classic and gameplay. */
    if (EspUacMenuPreview_mode() != 0) {
        if (receipt) return false; // never substitute a menu scanout
#if LCDREG2_ACTIVE
        region2Invalidate();
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
        regionAudit.invalidate(LcdRegionAudit::Uac);
        regionReport();
#endif
        if (EspUacMenuPreview_draw(platformDisplay, framebuffer,
                                   DOOMRPG_LOGICAL_WIDTH)) return true;
        EspUacMenuPreview_reset(); /* on any SD error, full classic repaint */
    }

#endif /* UAC physical scanout is production 160x120 only */

    uint16_t outputRow[DOOMRPG_PHYSICAL_WIDTH];
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE || DOOMRPG_RES60_P1_DIAGNOSTIC
    const uint32_t started = micros();
#endif

#if DOOMRPG_PERF_LCD_REGION_P1
    const bool regionWorld=EspNativeResidentGameplay_turnLampWorld()!=0;
    const bool regionSample=regionWorld && regionAudit.frames<LcdRegionAudit::Cap;
    LcdRegionAudit::Sample region={};
    const uint32_t regionStart=micros();
    if(regionSample) {
        region=regionAudit.observe(framebuffer,EspNativeResidentGameplay_turnLampBusy()!=0);
        region.scanUs=micros()-regionStart;
    } else if(!regionWorld) {
        regionAudit.invalidate(LcdRegionAudit::Modal);
        regionReport();
    }
    const uint32_t regionLcdStart=micros();
#endif
#if LCDREG2_ACTIVE
    const bool region2Eligible=EspNativeResidentGameplay_turnLampWorld()!=0 &&
        platformDisplay->getSwapBytes() &&
        platformDisplay->width()==DOOMRPG_PHYSICAL_WIDTH &&
        platformDisplay->height()==DOOMRPG_PHYSICAL_HEIGHT;
    const uint32_t region2Start=micros();
    const bool region2Force=region2Eligible && (receipt != nullptr || region2.forceFull());
    LcdRegionExact::Plan region2Plan={0,0,1,LcdRegionExact::FrameBytes};
    if(region2Eligible) region2Plan=regionExact.plan(framebuffer,region2Force);
    else region2Invalidate();
    const uint32_t region2Scan=micros()-region2Start;
    const uint32_t region2LcdStart=micros();
#endif
    if (receipt && !worldCandidateReady()) return false;
#if !DOOMRPG_RES60_P1_DIAGNOSTIC
    P7LcdSample lcd;
    const bool sampleLcd = EspPerfDualcore_lcdBegin(lcd);
    if (sampleLcd) lcd.last=micros();
#endif
    if (receipt) *receipt = ESP_WORLD_SCANOUT_INDETERMINATE;
    platformDisplay->startWrite();
#if LCDREG2_ACTIVE
    platformDisplay->setAddrWindow(0, 0, DOOMRPG_PHYSICAL_WIDTH,
        LcdRegionPool::runEnd(region2Plan.skip,0)*DOOMRPG_INTEGER_SCALE);
#else
    platformDisplay->setAddrWindow(0, 0, DOOMRPG_PHYSICAL_WIDTH,
                                   DOOMRPG_PHYSICAL_HEIGHT);
#endif
#if !DOOMRPG_RES60_P1_DIAGNOSTIC
    if (sampleLcd) p7LcdMark(lcd,P7LcdStage::Setup,micros());
#endif

#if DOOMRPG_RES60_P1_DIAGNOSTIC
    /* One 640-byte stack scanline, no full-size LCD staging framebuffer.
     * Both physical coordinates map to a native 192x144 source, not a
     * previously rendered 160x120 game world. */
    static_assert(DOOMRPG_VIDEO_BUFFER_WIDTH == 192 &&
                  DOOMRPG_VIDEO_BUFFER_HEIGHT == 144 &&
                  DOOMRPG_PHYSICAL_WIDTH == 320 &&
                  DOOMRPG_PHYSICAL_HEIGHT == 240,
                  "HD exact 3:5 scanline geometry");
    uint16_t previousY = UINT16_MAX;
    for (uint16_t py = 0; py < DOOMRPG_PHYSICAL_HEIGHT; ++py) {
        const uint16_t sy = EspVideoNearest_source(
            py, DOOMRPG_VIDEO_BUFFER_HEIGHT, DOOMRPG_PHYSICAL_HEIGHT);
        if (sy != previousY) {
            EspVideoNearest_expand192To320(framebuffer +
                (size_t)sy * DOOMRPG_VIDEO_BUFFER_WIDTH, outputRow);
            previousY = sy;
        }
        platformDisplay->pushPixels(outputRow, DOOMRPG_PHYSICAL_WIDTH);
        if (receipt) candidateRows += 1U;
    }
#else
    for (int sourceY = 0; sourceY < DOOMRPG_LOGICAL_HEIGHT; ++sourceY) {
#if LCDREG2_ACTIVE
        if (LcdRegionPool::omitted(region2Plan.skip,sourceY)) continue;
        if (sourceY>0 && LcdRegionPool::omitted(region2Plan.skip,sourceY-1)) {
            const unsigned end=LcdRegionPool::runEnd(region2Plan.skip,sourceY);
            platformDisplay->setAddrWindow(0,sourceY*DOOMRPG_INTEGER_SCALE,
                DOOMRPG_PHYSICAL_WIDTH,(end-sourceY)*DOOMRPG_INTEGER_SCALE);
        }
#endif
        const uint16_t* source = framebuffer + sourceY * DOOMRPG_LOGICAL_WIDTH;
        for (int sourceX = 0; sourceX < DOOMRPG_LOGICAL_WIDTH; ++sourceX) {
            const uint16_t color = source[sourceX];
            const int outputX = sourceX * DOOMRPG_INTEGER_SCALE;
            outputRow[outputX] = color;
            outputRow[outputX + 1] = color;
        }

        if (sampleLcd) p7LcdMark(lcd,P7LcdStage::Expand,micros());
        for (int repeatY = 0; repeatY < DOOMRPG_INTEGER_SCALE; ++repeatY) {
            platformDisplay->pushPixels(outputRow, DOOMRPG_PHYSICAL_WIDTH);
            if (receipt) ++candidateRows;
        }
        if (sampleLcd) p7LcdMark(lcd,P7LcdStage::Push,micros());
    }

#endif

    platformDisplay->endWrite();
    // A strict candidate never accepts a cache-elided scanout. The driver
    // returns no error status: this is an executed transport witness only.
    if (receipt && candidateRows != DOOMRPG_PHYSICAL_HEIGHT) {
#if LCDREG2_ACTIVE
        region2Invalidate();
#endif
        return false;
    }
#if LCDREG2_ACTIVE
    const uint32_t region2Lcd=micros()-region2LcdStart;
    const uint32_t region2CommitStart=micros();
    if(region2Eligible) regionExact.commit(framebuffer,region2Plan,region2Force);
    const uint32_t region2Commit=micros()-region2CommitStart;
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
    if(regionSample) region.lcdUs=micros()-regionLcdStart;
#endif
#if !DOOMRPG_RES60_P1_DIAGNOSTIC
    if (sampleLcd) {
        p7LcdMark(lcd,P7LcdStage::Close,micros());
        EspPerfDualcore_lcdEnd(lcd);
    }
#endif
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && !DOOMRPG_RES60_P1_DIAGNOSTIC
    /* The classic full RGB565 scanout completed; UAC/failed entry never
     * reaches this event. Lamp restoration remains separately observed. */
    EspRedrawAudit_event(ESP_REDRAW_FULL_COMMIT);
#endif
    /* Record only pixels actually sent in this full frame. Repaint the
     * indicator after every world present without restarting its clock. */
    lampWorldFrame = EspNativeResidentGameplay_turnLampWorld() != 0;
    if (lampWorldFrame) {
        for (int y=0; y<kLampSize; ++y)
            for (int x=0; x<kLampSize; ++x)
                lampUnderlay[y*kLampSize+x] =
                    framebuffer[(kLampTop+y)*DOOMRPG_LOGICAL_WIDTH+kLampLeft+x];
    }
    PlatformVideo_serviceTurnLamp();
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    drawDebugOverlay();
#endif

#if DOOMRPG_PERF_LCD_REGION_P1
    if(regionSample) {
        region.totalUs=micros()-regionStart;
        regionAudit.finish(region);
        if(regionAudit.frames==1 || regionAudit.frames%32==0) regionReport();
    }
#endif
#if LCDREG2_ACTIVE
    if(region2Eligible) {
        auto& a=region2;
        ++a.frames;
        const uint32_t total=micros()-region2Start;
        if(region2Plan.skip) { ++a.partial; a.partialUs+=total; }
        else a.fullUs+=total;
        a.bytes+=region2Plan.bytes; a.windows+=region2Plan.windows;
        a.equalRows+=LcdRegionExact::count(region2Plan.equal);
        a.cachedRows+=LcdRegionExact::count(regionExact.valid);
        a.topRows+=LcdRegionExact::count(regionExact.valid&LcdRegionPool::UpperMask);
        a.topSkipped+=LcdRegionExact::count(region2Plan.skip&LcdRegionPool::UpperMask);
        if(region2Force) ++a.forced;
        a.planUs+=region2Scan; a.commitUs+=region2Commit;
        a.lcdUs+=region2Lcd; a.totalUs+=total;
        if(a.frames==1 || a.frames%32==0 || a.frames==LcdRegionExact::Cap) region2Report();
        // Report the complete bounded batch BEFORE rolling its counters.
        // The physical owner/cache is independent of telemetry lifetime.
        a.finishBatch();
    }
#endif
#if DOOMRPG_RES60_P1_DIAGNOSTIC
    Serial.printf("[RES60P1] PRESENT src=192x144 dst=320x240 method=floor-nearest lineBytes=%u us=%lu\n",
                  (unsigned int)sizeof(outputRow),
                  (unsigned long)(micros() - started));
#else
    DRPG_LOGT("[VIDEO] Present 160x120 -> 320x240 exact 2x raw RGB565: %lu us\n",
              micros() - started);
#endif
    if (receipt) {
        if (!worldCandidateReady()) {
#if LCDREG2_ACTIVE
            region2Invalidate();
#endif
            return false; // pixels may already be visible; recovery required
        }
        *receipt = ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED;
    }
    return true;
}

bool PlatformVideo_present() {
    return presentImpl(nullptr);
}

Esp32PlatformVideoWorldReceipt PlatformVideo_presentWorldCandidateBase() {
    Esp32PlatformVideoWorldReceipt receipt = ESP_WORLD_SCANOUT_NOT_ATTEMPTED;
    (void)presentImpl(&receipt);
    return receipt;
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
void CydTestLcd_reset() {
#if LCDREG2_ACTIVE
    regionExact.invalidate();
    region2=LcdRegionPool::Stats{};
#endif
}
bool CydTestLcd_snapshot(CydTestLcdSnapshot& out) {
#if LCDREG2_ACTIVE
    out={region2.batch,region2.frames,region2.partial,region2.bytes,
         region2.windows,region2.forced,region2.invalid,regionExact.valid,regionExact.used};
    return true;
#else
    out={};
    return false;
#endif
}
#endif


#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
void PlatformVideo_debugOverlayClear() {
    for (int i = 0; i < kDebugOverlayMaxZones; ++i) {
        debugOverlayZones[i] = DebugOverlayZone{};
    }
    debugOverlayZoneCount = 0;
    debugTouchValid = false;
}

void PlatformVideo_debugOverlaySetZone(int index,
                                       int16_t logicalLeft,
                                       int16_t logicalTop,
                                       int16_t logicalRight,
                                       int16_t logicalBottom) {
    if (index < 0 || index >= kDebugOverlayMaxZones ||
        logicalLeft < 0 || logicalTop < 0 ||
        logicalRight < logicalLeft || logicalBottom < logicalTop ||
        logicalRight >= DOOMRPG_LOGICAL_WIDTH ||
        logicalBottom >= DOOMRPG_LOGICAL_HEIGHT) {
        Serial.printf("[HITBOX] REFUSED zone=%d logical=x%d..%d y%d..%d\n",
                      index, logicalLeft, logicalRight,
                      logicalTop, logicalBottom);
        return;
    }

    debugOverlayZones[index].left = logicalLeft;
    debugOverlayZones[index].top = logicalTop;
    debugOverlayZones[index].right = logicalRight;
    debugOverlayZones[index].bottom = logicalBottom;
    debugOverlayZones[index].valid = true;
    debugOverlayZoneCount = std::max(debugOverlayZoneCount, index + 1);
}

void PlatformVideo_debugOverlayRefresh() {
    drawDebugOverlay();
}

void PlatformVideo_debugOverlayMarkTouch(int16_t physicalX,
                                         int16_t physicalY,
                                         uint16_t pressure,
                                         uint16_t rawX,
                                         uint16_t rawY) {
    debugTouchX = physicalX;
    debugTouchY = physicalY;
    debugTouchValid = true;

    Serial.printf("[HITBOX] TOUCH raw=%u,%u pressure=%u physical=%d,%d logical=%d,%d\n",
                  rawX, rawY, pressure,
                  physicalX, physicalY,
                  physicalX / DOOMRPG_INTEGER_SCALE,
                  physicalY / DOOMRPG_INTEGER_SCALE);
    drawDebugOverlay();
}
#endif

void PlatformVideo_showTestPattern() {
#if DOOMRPG_RES60_P1_DIAGNOSTIC
    if (framebuffer == nullptr || kFramebufferBytes != 55296U) {
        Serial.println("[RES60P1] FAIL framebuffer missing or wrong footprint");
        return;
    }
    /* Genuine 192x144 pixels: quadrants, 1px checker, 1px border, diagonals.
     * No SD/PAK, gameplay raster or secondary full-screen scratch. */
    const uint32_t started = micros();
    const uint16_t red = rgb565(255, 0, 0);
    const uint16_t green = rgb565(0, 255, 0);
    const uint16_t blue = rgb565(0, 0, 255);
    const uint16_t yellow = rgb565(255, 255, 0);
    const uint16_t white = rgb565(255, 255, 255);
    const uint16_t black = rgb565(0, 0, 0);
    for (int y = 0; y < DOOMRPG_VIDEO_BUFFER_HEIGHT; ++y) {
        for (int x = 0; x < DOOMRPG_VIDEO_BUFFER_WIDTH; ++x) {
            const bool upper = y < DOOMRPG_VIDEO_BUFFER_HEIGHT / 2;
            const bool left = x < DOOMRPG_VIDEO_BUFFER_WIDTH / 2;
            uint16_t color = upper ? (left ? red : green)
                                   : (left ? blue : yellow);
            if (x >= 48 && x < 144 && y >= 48 && y < 96) {
                color = ((x + y) & 1) ? white : black;
            }
            framebuffer[(size_t)y * DOOMRPG_VIDEO_BUFFER_WIDTH + x] = color;
        }
    }
    for (int x = 0; x < DOOMRPG_VIDEO_BUFFER_WIDTH; ++x) {
        setPixel(x, 0, white);
        setPixel(x, DOOMRPG_VIDEO_BUFFER_HEIGHT - 1, white);
    }
    for (int y = 0; y < DOOMRPG_VIDEO_BUFFER_HEIGHT; ++y) {
        setPixel(0, y, white);
        setPixel(DOOMRPG_VIDEO_BUFFER_WIDTH - 1, y, white);
    }
    drawLine(0, 0, DOOMRPG_VIDEO_BUFFER_WIDTH - 1,
             DOOMRPG_VIDEO_BUFFER_HEIGHT - 1, black);
    drawLine(DOOMRPG_VIDEO_BUFFER_WIDTH - 1, 0, 0,
             DOOMRPG_VIDEO_BUFFER_HEIGHT - 1, white);
    Serial.printf("[RES60P1] RASTER src=192x144 us=%lu\n",
                  (unsigned long)(micros() - started));
    if (!PlatformVideo_present()) {
        Serial.println("[RES60P1] FAIL present");
    } else {
        Serial.printf("[RES60P1] FRAME totalUs=%lu\n",
                      (unsigned long)(micros() - started));
    }
#else
    if (framebuffer == nullptr) {
        return;
    }

    const uint16_t black = rgb565(0, 0, 0);
    const uint16_t white = rgb565(255, 255, 255);
    const uint16_t red = rgb565(255, 0, 0);
    const uint16_t green = rgb565(0, 255, 0);
    const uint16_t blue = rgb565(0, 0, 255);
    const uint16_t yellow = rgb565(255, 255, 0);
    const uint16_t cyan = rgb565(0, 255, 255);
    const uint16_t magenta = rgb565(255, 0, 255);

    PlatformVideo_clear(black);

    // Four equal 80x60 logical quadrants must become exact 160x120 physical
    // rectangles. This makes any non-integer scaling immediately visible.
    fillRect(1, 1, 79, 59, red);
    fillRect(80, 1, 79, 59, green);
    fillRect(1, 60, 79, 59, blue);
    fillRect(80, 60, 79, 59, yellow);

    // One logical pixel becomes exactly 2x2 physical pixels.
    for (int x = 0; x < DOOMRPG_LOGICAL_WIDTH; ++x) {
        setPixel(x, 0, white);
        setPixel(x, DOOMRPG_LOGICAL_HEIGHT - 1, white);
    }
    for (int y = 0; y < DOOMRPG_LOGICAL_HEIGHT; ++y) {
        setPixel(0, y, white);
        setPixel(DOOMRPG_LOGICAL_WIDTH - 1, y, white);
    }

    drawLine(0, 0, DOOMRPG_LOGICAL_WIDTH - 1,
             DOOMRPG_LOGICAL_HEIGHT - 1, cyan);
    drawLine(DOOMRPG_LOGICAL_WIDTH - 1, 0, 0,
             DOOMRPG_LOGICAL_HEIGHT - 1, magenta);

    // 10x10 logical checker blocks become 20x20 physical squares.
    for (int blockY = 0; blockY < 4; ++blockY) {
        for (int blockX = 0; blockX < 6; ++blockX) {
            const uint16_t color = ((blockX + blockY) & 1) ? white : black;
            fillRect(50 + blockX * 10, 40 + blockY * 10, 10, 10, color);
        }
    }

    PlatformVideo_present();
#endif
}

#if DOOMRPG_RES60_P2_LAYOUT
void PlatformVideo_showRes60LayoutPattern() {
    if (framebuffer == nullptr ||
        kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES) {
        Serial.println("[RES60P2] FAIL CLOSED framebuffer missing or wrong footprint");
        return;
    }
    /* Pure native 192x144 output: top 24px HUD, 96px 3D viewport REGION,
     * bottom 24px HUD. Diagnostic pixels only, NO BSP/PAK/world renderer. */
    const uint32_t started = micros();
    if (!EspRes60Layout_paintDiagnostic(framebuffer, kFramebufferBytes)) {
        Serial.println("[RES60P2] FAIL CLOSED layout raster rejected");
        return;
    }
    const uint32_t rasterUs = micros() - started;
    const uint32_t frameFNV = EspRes60Layout_fnv(framebuffer, kFramebufferBytes);
    Serial.printf("[RES60P2] RASTER src=192x144 top=24 world=192x96@y24 bottom=24 framebufferBytes=%u fnv=%08lx rasterUs=%lu\n",
                  (unsigned int)kFramebufferBytes, (unsigned long)frameFNV,
                  (unsigned long)rasterUs);
    if (!PlatformVideo_present()) {
        Serial.println("[RES60P2] FAIL CLOSED present");
        return;
    }
    Serial.printf("[RES60P2] FRAME complete totalUs=%lu world3d=NOT_STARTED hudArt=NOT_STARTED map=NOT_LOADED audio=NOT_STARTED\n",
                  (unsigned long)(micros() - started));
}
#endif

#if DOOMRPG_RES60_P3_WORLD
void PlatformVideo_showRes60WorldPreview() {
    if (framebuffer == nullptr ||
        kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES) {
        Serial.println("[RES60P3] FAIL CLOSED stage=framebuffer");
        return;
    }
    EspRes60WorldProbeReport report{};
    const uint32_t started = micros();
    if (!EspRes60WorldProbe_renderIntro(framebuffer, kFramebufferBytes,
                                        &report)) {
        Serial.printf("[RES60P3] FAIL CLOSED stage=compact-map-projection heap8=%u largest8=%u\n",
                      (unsigned int)heap_caps_get_free_size(MALLOC_CAP_8BIT),
                      (unsigned int)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
        return;
    }
    const uint32_t rasterUs = micros() - started;
    Serial.printf("[RES60P3] RASTER source=MAP_INTRO width=192 world=96 hudTop=24 hudBottom=24 lines=%lu rayTests=%lu intersections=%lu hitColumns=%lu minDepth=%lu maxDepth=%lu centerDepth=%lu centerLine=%lu fullHeightColumns=%lu wallPixels=%lu fnv=%08lx us=%lu render=FLAT_WALLS textureSamples=0 sprites=0 engine=NOT_STARTED\n",
                  (unsigned long)report.lineCount,
                  (unsigned long)report.raster.rayTests,
                  (unsigned long)report.raster.intersections,
                  (unsigned long)report.raster.visibleColumns,
                  (unsigned long)report.raster.minDepth,
                  (unsigned long)report.raster.maxDepth,
                  (unsigned long)report.raster.centerDepth,
                  (unsigned long)report.raster.centerLineIndex,
                  (unsigned long)report.raster.fullHeightColumns,
                  (unsigned long)report.raster.wallPixels,
                  (unsigned long)report.raster.frameFNV,
                  (unsigned long)rasterUs);
    if (!PlatformVideo_present()) {
        Serial.println("[RES60P3] FAIL CLOSED stage=LCD_PRESENT");
        return;
    }
    Serial.printf("[RES60P3] FRAME totalUs=%lu heap8=%u largest8=%u minHeap8=%u source=PAK mapRuntime=RELEASED audio=NOT_STARTED legacyWorld=NOT_STARTED\n",
                  (unsigned long)(micros() - started),
                  (unsigned int)heap_caps_get_free_size(MALLOC_CAP_8BIT),
                  (unsigned int)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
                  (unsigned int)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
}
#endif

#if DOOMRPG_RES60_P7_NAV
static bool renderRes60View(uint8_t turns,uint8_t position,uint32_t* presentedFNV,
                            uint16_t tile=ESP_MAP_BLOCK_CELL_COUNT,uint16_t* spawnTileOut=nullptr,
                            uint8_t mapId=ESP_MAP_ID_INTRO,uint8_t* spawnDirectionOut=nullptr) {
    if (framebuffer == nullptr ||
        kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES || turns > 3U ||
        position>=ESP_RES60_NAV_POSITION_COUNT ||
        (mapId!=ESP_MAP_ID_INTRO && mapId!=ESP_MAP_ID_JUNCTION &&
         !EspMapCatalog_isRes60SweepMap(mapId)) ||
        (mapId!=ESP_MAP_ID_INTRO&&(position!=0U||tile>ESP_MAP_BLOCK_CELL_COUNT||!DOOMRPG_RES60_P43_BILLBOARDS))) {
        Serial.println("[RES60P7] FAIL CLOSED stage=framebuffer-or-angle");
        return false;
    }
    EspRes60WorldProbeReport report{};
    const uint32_t started=micros();
    if (!(
#if DOOMRPG_RES60_P43_BILLBOARDS
        EspMapCatalog_isRes60SweepMap(mapId)?
            EspRes60WorldProbe_renderSector(framebuffer,kFramebufferBytes,turns,tile,mapId,&report):
        mapId==ESP_MAP_ID_JUNCTION?(tile<ESP_MAP_BLOCK_CELL_COUNT?
            EspRes60WorldProbe_renderJunctionTile(framebuffer,kFramebufferBytes,turns,tile,&report):
            EspRes60WorldProbe_renderJunctionQuarterTurns(framebuffer,kFramebufferBytes,turns,&report)):
        tile<ESP_MAP_BLOCK_CELL_COUNT?EspRes60WorldProbe_renderIntroTile(framebuffer,kFramebufferBytes,turns,tile,&report):
#endif
        position==0U?EspRes60WorldProbe_renderIntroQuarterTurns(framebuffer,
            kFramebufferBytes, turns, &report):EspRes60WorldProbe_renderIntroPosition(
            framebuffer,kFramebufferBytes,turns,position,&report))) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
        Serial.println("[RES60P7] FAIL CLOSED stage=compact-map-projection");
        return false;
    }
    /* P3 raw FNV is captured BEFORE P8's texture inset and P7 navigation.
     * It remains exact ed9b68c4 at spawn on the unchanged PAK. */
    if (!EspRes60Nav_paintPosition(framebuffer, kFramebufferBytes,
                           (uint8_t)(report.spawnAngle - turns * 64U),
                           turns,position) || EspAssetPack_isOpen() ||
#if DOOMRPG_RES60_P13_MAP_LEASE
        !EspRes60MapLease_isReady()) {
#else
        EspMapRuntime_isLoaded()) {
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
        Serial.println("[RES60P7] FAIL CLOSED stage=navigation-or-leases");
        return false;
    }
    const uint32_t fnv=EspRes60Layout_fnv(framebuffer,kFramebufferBytes);
#if DOOMRPG_RES60_P11_PROFILE
    /* Capture before any Serial logger; P11 is observational, and itself
     * adds micros() overhead. Do NOT compare absolute P10/P11 blindly. */
    const uint32_t preparedUs=micros()-started;
#endif
#if DOOMRPG_RES60_P10_WALL_MATERIAL
    const unsigned long wallTextureSamples=(unsigned long)report.texture.wallPixels;
#else
    const unsigned long wallTextureSamples=0UL;
#endif
#if DOOMRPG_RES60_P20_COMPACT_SERIAL
    /* P20: keep all cold evidence and all failure logs unchanged. A fully
     * cached rotation gets ONE short witness instead of seven P8-P18
     * paragraphs + RASTER. Serial at 115200 can block the input loop.
     * P11 preparedUs was captured before logging in both paths. */
    if (EspRes60Serial_compactWarm(
            (uint8_t)report.mapLeaseHit,
            (uint8_t)report.texture.cacheHit)) {
        Serial.printf("[RES60P20] WARM angle=%u turns=%u mapUs=%lu raysUs=%lu preparedUs=%lu tests=%lu rawP3FNV=%08lx fnv=%08lx p10FNV=%08lx swatchFNV=%08lx heap8=%u largest8=%u minHeap8=%u"
#if DOOMRPG_RES60_P37_WALL_COVERAGE
            " wallIds=%u wallCols=%u wallTotal=%u insetWall=%u unsupportedCols=%u textured=%lu"
#endif
#if DOOMRPG_RES60_P38_WALL_ADMISSION
            " admitted=%u"
#endif
#if DOOMRPG_RES60_P39_WALL_STREAM
            " stream=%u/%lu meta=%u streamFNV=%08lx"
#endif
#if DOOMRPG_RES60_P40_FULL_WALLS
            " fullWalls=1 swatch=OFF"
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
            " sharedWallPak=%u"
#endif
            "\n",
            (unsigned)report.spawnAngle, (unsigned)turns,
            (unsigned long)report.loadUs,
            (unsigned long)report.raster.raysUs,
            (unsigned long)preparedUs,
            (unsigned long)report.raster.rayTests,
            (unsigned long)report.raster.frameFNV,
            (unsigned long)fnv,
            (unsigned long)report.texture.wallFNV,
            (unsigned long)report.texture.sampleFNV,
            (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
            (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
            (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT)
#if DOOMRPG_RES60_P37_WALL_COVERAGE
            , (unsigned)report.wallDemand.materials,
            (unsigned)report.wallDemand.columns,
            (unsigned)report.wallDemand.pixels,
            (unsigned)report.wallDemand.insetPixels,
            (unsigned)report.wallDemand.unsupportedColumns,
            wallTextureSamples
#endif
#if DOOMRPG_RES60_P38_WALL_ADMISSION
            , (unsigned)report.texture.admittedWallIds
#endif
#if DOOMRPG_RES60_P39_WALL_STREAM
            , (unsigned)report.texture.streamReads,
            (unsigned long)report.texture.streamBytes,
            (unsigned)report.texture.streamMetadataBytes,
            (unsigned long)report.texture.streamFNV
#endif
#if DOOMRPG_RES60_P41_SHARED_WALL_PAK
            , (unsigned)report.texture.sharedWallPak
#endif
            );
    } else
#endif
    {
#if DOOMRPG_RES60_P40_FULL_WALLS
    Serial.printf("[RES60P40] FULL-WALLS source=PAK cache=%s catalog=%u catalogFNV=%08lx reads=%u bytes=%lu meta=%u columns=%lu pixels=%lu streamFNV=%08lx swatch=OFF tileBss=0\n",
        report.texture.cacheHit ? "HIT" : "MISS",
        (unsigned)report.texture.catalogCount,
        (unsigned long)report.texture.catalogFNV,
        (unsigned)report.texture.streamReads,
        (unsigned long)report.texture.readBytes,
        (unsigned)report.texture.streamMetadataBytes,
        (unsigned long)report.texture.wallColumns,
        wallTextureSamples,
        (unsigned long)report.texture.streamFNV);
#elif DOOMRPG_RES60_P8_TEXEL
    Serial.printf("[RES60P8] SWATCH source=PAK map=/intro.bsp file=wtexels.bin cache=%s logical=%u catalog=%u sourceNibble=%lu catalogFNV=%08lx texelFNV=%08lx sampleFNV=%08lx bytes=%lu inset=48x48 pixels=%lu framebuffer=192x144 worldTextureSamples=%lu\n",
        report.texture.cacheHit ? "HIT" : "MISS",
        (unsigned)report.texture.logicalId,
        (unsigned)report.texture.catalogCount,
        (unsigned long)report.texture.sourceOffsetNibbles,
        (unsigned long)report.texture.catalogFNV,
        (unsigned long)report.texture.texelFNV,
        (unsigned long)report.texture.sampleFNV,
        (unsigned long)report.texture.readBytes,
        (unsigned long)report.texture.pixels,
        wallTextureSamples);
#endif
#if DOOMRPG_RES60_P15_COMPACT_SNAPSHOT
#if DOOMRPG_RES60_P17_HEAP_SNAPSHOT
#if DOOMRPG_RES60_P62_WIDE_SNAPSHOT
    if(report.lineCount>512U)
        Serial.printf("[RES60P62] WIDE lines=%lu candidates=%lu usedBytes=%lu scratch=6144 readerCalls=%lu\n",
            (unsigned long)report.lineCount,(unsigned long)report.raster.wedgeCandidates,
            (unsigned long)(report.raster.wedgeCandidates*9U),(unsigned long)report.raster.readerCalls);
#endif
    Serial.printf("[RES60P17] COMPACT lines=%lu candidates=%lu snapshotBss=0 snapshotHeap=6144 indexBss=0 P14CombinedBss=9216 savedBss=9216 readerCalls=%lu raysUs=%lu heap8=%u largest8=%u minHeap8=%u owner=P13-immutable\n",
#else
    Serial.printf("[RES60P15] COMPACT lines=%lu candidates=%lu snapshotBss=6144 indexBss=0 P14CombinedBss=9216 savedBss=3072 readerCalls=%lu raysUs=%lu heap8=%u largest8=%u minHeap8=%u owner=P13-immutable\n",
#endif
        (unsigned long)report.lineCount,
        (unsigned long)report.raster.wedgeCandidates,
        (unsigned long)report.raster.readerCalls,
        (unsigned long)report.raster.raysUs,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
#elif DOOMRPG_RES60_P14_LINE_SNAPSHOT
    Serial.printf("[RES60P14] SNAPSHOT lines=%lu candidates=%lu bytesBss=%lu readerCalls=%lu avoidedDecodes=%lu raysUs=%lu owner=P13-immutable\n",
        (unsigned long)report.lineCount,
        (unsigned long)report.raster.wedgeCandidates,
        (unsigned long)(512U*sizeof(EspRes60PreviewLine)),
        (unsigned long)report.raster.readerCalls,
        (unsigned long)report.raster.rayTests,
        (unsigned long)report.raster.raysUs);
#endif
#if DOOMRPG_RES60_P9_WEDGE
    Serial.printf("[RES60P9] WEDGE lines=%lu candidates=%lu culled=%lu rayTests=%lu legacyRayTests=%lu rawP3FNV=%08lx\n",
        (unsigned long)report.lineCount,
        (unsigned long)report.raster.wedgeCandidates,
        (unsigned long)report.raster.wedgeRejected,
        (unsigned long)report.raster.rayTests,
        (unsigned long)(report.lineCount*ESP_RES60_WIDTH),
        (unsigned long)report.raster.frameFNV);
#endif
#if DOOMRPG_RES60_P10_WALL_MATERIAL && !DOOMRPG_RES60_P40_FULL_WALLS
    Serial.printf("[RES60P10] MATERIAL source=PAK logical=%u selected=%s visibleColumns=%u columns=%lu pixels=%lu sampleFNV=%08lx rawP3FNV=%08lx"
#if DOOMRPG_RES60_P39_WALL_STREAM
        " extraPakReads=%u"
#else
        " extraPakReads=0"
#endif
#if DOOMRPG_RES60_P37_WALL_COVERAGE
        " wallIds=%u wallCols=%u wallTotal=%u insetWall=%u unsupportedCols=%u"
#endif
#if DOOMRPG_RES60_P38_WALL_ADMISSION
        " admitted=%u"
#endif
#if DOOMRPG_RES60_P39_WALL_STREAM
        " streamBytes=%lu meta=%u streamFNV=%08lx"
#endif
        "\n",
        (unsigned)report.texture.logicalId,
        report.texture.selectedFromVisible ? "VISIBLE-RAY" : "FALLBACK-LINE",
        (unsigned)report.texture.visibleWallColumns,
        (unsigned long)report.texture.wallColumns,
        (unsigned long)report.texture.wallPixels,
        (unsigned long)report.texture.wallFNV,
        (unsigned long)report.raster.frameFNV
#if DOOMRPG_RES60_P39_WALL_STREAM
        , (unsigned)report.texture.streamReads
#endif
#if DOOMRPG_RES60_P37_WALL_COVERAGE
        , (unsigned)report.wallDemand.materials,
        (unsigned)report.wallDemand.columns,
        (unsigned)report.wallDemand.pixels,
        (unsigned)report.wallDemand.insetPixels,
        (unsigned)report.wallDemand.unsupportedColumns
#endif
#if DOOMRPG_RES60_P38_WALL_ADMISSION
        , (unsigned)report.texture.admittedWallIds
#endif
#if DOOMRPG_RES60_P39_WALL_STREAM
        , (unsigned long)report.texture.streamBytes,
        (unsigned)report.texture.streamMetadataBytes,
        (unsigned long)report.texture.streamFNV
#endif
        );
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    Serial.printf("[RES60P12] INVENTORY cache=%s crc=%08lx arenaFNV=%08lx invUs=%lu validated=pak-entry+arena\n",
        report.inventoryCacheHit ? "HIT" : "MISS",
        (unsigned long)report.mapCrc32,
        (unsigned long)report.arenaFNV,
        (unsigned long)report.inventoryUs);
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    Serial.printf("[RES60P13] MAP lease=%s crc=%08lx arenaFNV=%08lx mapUs=%lu bytesResident=%lu validated=pak-metadata+resident-arena\n",
        report.mapLeaseHit ? "HIT" : "MISS",
        (unsigned long)report.mapCrc32,
        (unsigned long)report.arenaFNV,
        (unsigned long)report.loadUs,
        (unsigned long)report.arenaBytes);
#endif
#if DOOMRPG_RES60_P11_PROFILE
    Serial.printf("[RES60P11] PROFILE angle=%u cache=%s invUs=%lu loadUs=%lu preflightUs=%lu bandUs=%lu raysUs=%lu geometryUs=%lu fillUs=%lu hashUs=%lu p3Us=%lu catalogUs=%lu texPakUs=%lu swatchUs=%lu overlayUs=%lu texUs=%lu releaseUs=%lu preparedUs=%lu rayTests=%lu overlayPixels=%lu heap8=%u instrumentation=ON\n",
        (unsigned)report.spawnAngle,
        report.texture.cacheHit ? "HIT" : "MISS",
        (unsigned long)report.inventoryUs,
        (unsigned long)report.loadUs,
        (unsigned long)report.raster.preflightUs,
        (unsigned long)report.raster.bandUs,
        (unsigned long)report.raster.raysUs,
        (unsigned long)report.raster.geometryUs,
        (unsigned long)report.raster.fillUs,
        (unsigned long)report.raster.hashUs,
        (unsigned long)report.p3Us,
        (unsigned long)report.texture.profileCatalogUs,
        (unsigned long)report.texture.profilePackUs,
        (unsigned long)report.texture.profileSwatchUs,
        (unsigned long)report.texture.profileOverlayUs,
        (unsigned long)report.textureUs,
        (unsigned long)report.releaseUs,
        (unsigned long)preparedUs,
        (unsigned long)report.raster.rayTests,
        (unsigned long)report.texture.wallPixels,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT));
#endif
    Serial.printf("[RES60P7] RASTER source=%s angle=%u turns=%u width=192 world=96 rayTests=%lu hitColumns=%lu wallPixels=%lu rawP3FNV=%08lx fnv=%08lx us=%lu textureSamples=%lu"
#if DOOMRPG_RES60_P43_BILLBOARDS
        " sprites=%lu"
#else
        " sprites=0"
#endif
        " gameplay=NOT_STARTED\n",
        mapId==ESP_MAP_ID_ITEMS?"MAP_ITEMS":mapId==ESP_MAP_ID_END_GAME?"MAP_END_GAME":
        mapId==ESP_MAP_ID_JUNCTION_DESTROYED?"MAP_JUNCTION_DESTROYED":mapId==ESP_MAP_ID_REACTOR?"MAP_REACTOR":
        mapId==ESP_MAP_ID_SECTOR_4?"MAP_SECTOR_4":mapId==ESP_MAP_ID_SECTOR_5?"MAP_SECTOR_5":mapId==ESP_MAP_ID_SECTOR_6?"MAP_SECTOR_6":mapId==ESP_MAP_ID_SECTOR_7?"MAP_SECTOR_7":mapId==ESP_MAP_ID_SECTOR_3?"MAP_SECTOR_3":mapId==ESP_MAP_ID_SECTOR_2?"MAP_SECTOR_2":
        mapId==ESP_MAP_ID_SECTOR_1?"MAP_SECTOR_1":mapId==ESP_MAP_ID_JUNCTION?"MAP_JUNCTION":"MAP_INTRO",
        (unsigned)report.spawnAngle,(unsigned)turns,
        (unsigned long)report.raster.rayTests,
        (unsigned long)report.raster.visibleColumns,
        (unsigned long)report.raster.wallPixels,
        (unsigned long)report.raster.frameFNV,(unsigned long)fnv,
        (unsigned long)(micros()-started),
        wallTextureSamples
#if DOOMRPG_RES60_P43_BILLBOARDS
        ,(unsigned long)report.billboards.draws
#endif
        );
    }
    if (!PlatformVideo_present()) {
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
        EspRes60InventoryCache_reset();
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
        EspRes60MapLease_reset();
#endif
        Serial.println("[RES60P7] FAIL CLOSED stage=LCD_PRESENT");
        return false;
    }
#if DOOMRPG_RES60_P13_MAP_LEASE
    Serial.printf("[RES60P7] FRAME totalUs=%lu heap8=%u largest8=%u minHeap8=%u mapRuntime=RETAINED pak=closed audio=NOT_STARTED\n",
#else
    Serial.printf("[RES60P7] FRAME totalUs=%lu heap8=%u largest8=%u minHeap8=%u mapRuntime=RELEASED pak=closed audio=NOT_STARTED\n",
#endif
         (unsigned long)(micros()-started),
         (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
         (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
         (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
#if DOOMRPG_RES60_P16_HEAP_TOPOLOGY
    /* Only once, after successful LCD presentation + full profile logging.
     * Any Serial perturbation cannot contaminate raysUs/preparedUs values. */
    if (!res60P16WarmDumped && report.mapLeaseHit) {
        res60P16WarmDumped=1U;
        res60P16_printHeapTopology("first-map-hit");
    }
#endif
    if(presentedFNV)*presentedFNV=fnv;
    if(spawnTileOut)*spawnTileOut=(uint16_t)((report.spawnY>>6U)*32U+(report.spawnX>>6U));
    if(spawnDirectionOut)*spawnDirectionOut=(uint8_t)(report.spawnAngle-turns*64U);
    if(tile<ESP_MAP_BLOCK_CELL_COUNT)Serial.printf("[RES60P53] TILE-VIEW tile=%u angle=%u camera=%lu,%lu fnv=%08lx\n",
        (unsigned)tile,(unsigned)report.spawnAngle,(unsigned long)report.cameraX,
        (unsigned long)report.cameraY,(unsigned long)fnv);
    Serial.printf("[RES60P48] VIEW position=%u angle=%u camera=%lu,%lu fnv=%08lx committed=yes\n",
         (unsigned)position,(unsigned)report.spawnAngle,(unsigned long)report.cameraX,
         (unsigned long)report.cameraY,(unsigned long)fnv);
    return true;
}
bool PlatformVideo_showRes60WorldPreviewPosition(uint8_t turns,uint8_t position) {
    return renderRes60View(turns,position,nullptr);
}
bool PlatformVideo_showRes60WorldPreviewQuarterTurns(uint8_t turns) {
    return PlatformVideo_showRes60WorldPreviewPosition(turns,0U);
}
/* P49 bounded opt-in diagnostic: two opposite traversal orders and exact
 * full-frame repeatability, using 144 bytes of transient hash witnesses. */
#if DOOMRPG_RES60_P43_BILLBOARDS
/* P61: sequential, independently checked new-map diagnostic. Caller loans
 * its existing witnesses/tile list; all owners released before next map. */
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
/* No new map, framebuffer or gameplay owner. Try only bounded clear
 * cardinal cameras, subtract one actual parent, replay the full view.
 * Coverage miss is distinct from a render/ownership/replay failure. */
/* P68 CYD triples frozen exactly, including camera and positive pixels. */
struct Res60P69Golden {
    uint8_t mapId; uint16_t index,logical,tile; uint8_t turn;
    uint32_t on,off;
};
static const Res60P69Golden res60P69Goldens[]={
    {3,229,48,464,2,0x7162dbbeU,0x0ab0f255U},
    {3,232,48,592,2,0xaf7108c5U,0xcfa3b0adU},
    {3,244,71,465,1,0xa4b21a92U,0x65d36348U},
    {3,245,71,561,1,0x4a39bb44U,0x536e05ffU},
    {8,144,63,266,3,0x7fb356f8U,0xa8332ff0U},
    {8,173,48,173,3,0xbe14b43dU,0xa320d862U},
    {8,174,48,205,3,0x6784e3d5U,0xbbe028c6U},
    {8,181,49,174,3,0xb25a9b7dU,0xd13eaa7eU},
    {8,182,49,206,3,0x73771839U,0xeaf8acc4U},
    {8,218,63,338,0,0x2b47c58dU,0x2e04b3a4U},
    {8,286,63,89,3,0x862f0382U,0x33d7dd31U},
    {8,317,62,124,3,0x79e78050U,0xbd1656cbU},
    {10,123,17,623,1,0xf8942e9dU,0xd5afe93cU},
    {10,124,17,655,1,0x17fe74a7U,0xf6c71fa9U},
};
static_assert(sizeof(res60P69Goldens)/sizeof(res60P69Goldens[0])==14U,"P68 proven parents");
static void res60P69Yield(){delay(1);}
/* P70: classify the actual nearest immutable occluder on each sampled
 * Reactor target ray; raw command links are evidence, not reachability. */
struct Res60P70Occlusion {
    uint32_t parent,rays,regular,scripted,sourceOpen,sourceLocked;
    uint8_t logged;
};
static bool res60P70IsDoorOpcode(uint8_t id){
    return id==ESP_MAP_OPCODE_MOVELINE||id==ESP_MAP_OPCODE_OPENLINE||
        id==ESP_MAP_OPCODE_CLOSELINE||id==ESP_MAP_OPCODE_MOVELINE2;
}
static int res60P70Blocker(uint32_t index,uint16_t tile,uint8_t turn,
    unsigned column,uint16_t wall,uint32_t target,void* context){
    auto* a=static_cast<Res60P70Occlusion*>(context);
    const auto* map=EspMapRuntime_view();
    EspMapLine line{};
    if(!a||!map||index>=map->lineCount||!wall||wall>=target||
        !EspMapRuntime_getLineBase(index,&line))return 0;
    uint32_t first=UINT32_MAX;uint8_t opcode=0;
    for(uint32_t i=0;i<map->byteCodeCount;++i){
        EspMapByteCode command{};
        if(!EspMapRuntime_getByteCode(i,&command))return 0;
        if(res60P70IsDoorOpcode(command.id)&&command.arg1==index){
            first=i;opcode=command.id;break;
        }
    }
    const bool regular=(line.flags&4U)!=0U,scripted=first!=UINT32_MAX;
    ++a->rays;
    a->regular+=regular;a->scripted+=scripted;
    a->sourceOpen+=(line.flags&ESP_MAP_LINE_FLAG_OPEN)!=0U;
    a->sourceLocked+=(line.flags&ESP_MAP_LINE_FLAG_LOCKED)!=0U;
    const uint8_t kind=regular?1U:scripted?2U:4U;
    if(!(a->logged&kind)){
        a->logged|=kind;
        Serial.printf("[RES60P70] BLOCKER parent=%lu line=%lu xy=%u,%u-%u,%u texture=%u flags=%08lx rawCommand=%lu opcode=%u tile=%u turn=%u col=%u wall=%u target=%lu\n",
            (unsigned long)a->parent,(unsigned long)index,(unsigned)line.x1,(unsigned)line.y1,
            (unsigned)line.x2,(unsigned)line.y2,(unsigned)line.texture,(unsigned long)line.flags,
            (unsigned long)first,(unsigned)opcode,(unsigned)tile,(unsigned)turn,column,
            (unsigned)wall,(unsigned long)target);
    }
    return 1;
}
static bool res60P68Witnesses(uint8_t mapId,uint8_t spawnDirection,unsigned* proved){
    if(!proved)return false;
    *proved=0;
    const EspMapRuntimeView* map=EspMapRuntime_view();
    if(!map||map->mapSpriteCount>=UINT16_MAX)return false;
    unsigned parents=0,goldenMatched=0;
    for(uint32_t index=0;index<map->mapSpriteCount;++index){
        EspMapSprite s;
        if(!EspMapRuntime_getMapSpriteBase(index,&s))return false;
        if(!(s.info&0x00040000UL)||(s.info&0x20010000UL))continue;
        ++parents;
        if(!EspRes60Tile_poseSupported(s.info))return false;
        EspRes60TileWitness candidates[ESP_RES60_TILE_WITNESS_LIMIT]={};
        unsigned n=0,attempted=0;
        if(!EspRes60TileWitness_plan(map,&s,spawnDirection,candidates,&n))return false;
        const Res60P69Golden* golden=nullptr;
        for(const auto& g:res60P69Goldens)
            if(g.mapId==mapId&&g.index==index)golden=&g;
        if(mapId!=ESP_MAP_ID_REACTOR&&!golden)return false;
        bool witnessed=false;
        for(unsigned phase=0;phase<2U&&!witnessed;++phase){
            if(phase){
                /* Never substitute a different pose for a frozen oracle. */
                if(golden)return false;
                EspRes60TileRaySearch stats{};
                Res60P70Occlusion audit{};audit.parent=index;
                if(!EspRes60TileWitness_fallbackWithAudit(map,&s,spawnDirection,candidates,&n,&stats,
                    res60P69Yield,mapId==ESP_MAP_ID_REACTOR?res60P70Blocker:nullptr,&audit))
                    return false;
                if(mapId==ESP_MAP_ID_REACTOR){
                    const bool vertical=(s.info&0x00600000UL)!=0U;
                    const uint16_t a=(uint16_t)((s.y>>6)*32U+(s.x>>6));
                    const uint16_t z=(uint16_t)(((s.y-(vertical?0U:1U))>>6)*32U+
                        ((s.x-(vertical?1U:0U))>>6));
                    uint8_t af=0,zf=0;
                    if((vertical?!s.x:!s.y)||!EspMapRuntime_getBlockCell(a,&af)||
                        !EspMapRuntime_getBlockCell(z,&zf))return false;
                    Serial.printf("[RES60P70] OCCLUSION parent=%lu rays=%lu regular=%lu scripted=%lu sourceOpen=%lu sourceLocked=%lu parentCells=%u:%u,%u:%u\n",
                        (unsigned long)index,(unsigned long)audit.rays,(unsigned long)audit.regular,
                        (unsigned long)audit.scripted,(unsigned long)audit.sourceOpen,(unsigned long)audit.sourceLocked,
                        (unsigned)a,(unsigned)af,(unsigned)z,(unsigned)zf);
                }
                Serial.printf("[RES60P69] RAY-PLAN mapId=%u index=%lu clear=%lu blocked=%lu projected=%lu occluded=%lu openOnly=%lu qualified=%lu selected=%u\n",
                    (unsigned)mapId,(unsigned long)index,(unsigned long)stats.clearCells,
                    (unsigned long)stats.blockedCells,(unsigned long)stats.projected,
                    (unsigned long)stats.occluded,(unsigned long)stats.openOnly,
                    (unsigned long)stats.qualified,n);
            }
            for(unsigned j=0;j<n&&!witnessed;++j){
            const auto pose=candidates[j];
            uint32_t on=0,off=0,replay=0;
            ++attempted;
            EspRes60Billboard_setTileTarget((uint16_t)index,0);
            bool ok=renderRes60View(pose.turn,0U,&on,pose.tile,nullptr,mapId);
            const uint32_t pixels=EspRes60Billboard_targetPixels();
            if(ok&&pixels){
                EspRes60Billboard_setTileTarget((uint16_t)index,1);
                ok=renderRes60View(pose.turn,0U,&off,pose.tile,nullptr,mapId)&&
                    EspRes60Billboard_targetPixels()==0U;
                EspRes60Billboard_setTileTarget((uint16_t)index,0);
                if(ok)ok=renderRes60View(pose.turn,0U,&replay,pose.tile,nullptr,mapId)&&
                    replay==on&&EspRes60Billboard_targetPixels()==pixels;
                if(ok&&on!=off){
                    if(golden){
                        ok=golden->logical==(s.info&511U)&&golden->tile==pose.tile&&
                            golden->turn==pose.turn&&golden->on==on&&golden->off==off&&pixels==12288U;
                        if(!ok){
                            Serial.printf("[RES60P69] GOLDEN-MISMATCH mapId=%u index=%lu expected=%08lx/%08lx actual=%08lx/%08lx\n",
                                (unsigned)mapId,(unsigned long)index,(unsigned long)golden->on,
                                (unsigned long)golden->off,(unsigned long)on,(unsigned long)off);
                            EspRes60Billboard_setTileTarget(UINT16_MAX,0);
                            return false;
                        }
                        ++goldenMatched;
                    }
                    witnessed=true;++*proved;
                    Serial.printf("[RES60P68] PARENT-PASS mapId=%u index=%lu logical=%u tile=%u turn=%u pixels=%lu on=%08lx off=%08lx replay=%08lx tried=%u/%u\n",
                        (unsigned)mapId,(unsigned long)index,(unsigned)(s.info&511U),
                        (unsigned)pose.tile,(unsigned)pose.turn,(unsigned long)pixels,
                        (unsigned long)on,(unsigned long)off,(unsigned long)replay,attempted,n);
                }
            }
            EspRes60Billboard_setTileTarget(UINT16_MAX,0);
            if(!ok||EspMapRuntime_view()!=map)return false;
            delay(20);
            }
        }
        if(golden&&!witnessed)return false;
        if(!witnessed)Serial.printf("[RES60P68] PARENT-MISS mapId=%u index=%lu logical=%u attempted=%u/%u\n",
            (unsigned)mapId,(unsigned long)index,(unsigned)(s.info&511U),attempted,n);
    }
    const unsigned expected=mapId==ESP_MAP_ID_SECTOR_2?4U:mapId==ESP_MAP_ID_SECTOR_7?8U:2U;
    Serial.printf("[RES60P68] PARENT-MAP-%s mapId=%u proved=%u/%u expected=%u\n",
        *proved==parents&&parents==expected?"PASS":"FAIL",(unsigned)mapId,*proved,parents,expected);
    const unsigned goldenExpected=mapId==ESP_MAP_ID_REACTOR?0U:expected;
    Serial.printf("[RES60P69] P68-GOLDEN-%s mapId=%u matched=%u/%u\n",
        goldenMatched==goldenExpected?"PASS":"FAIL",(unsigned)mapId,goldenMatched,goldenExpected);
    return parents==expected&&goldenMatched==goldenExpected;
}

/* P70: first actual native mutable line owner for RES60. This is a settled
 * door transaction in a disposable map lease, not a gameplay session. */
struct Res60P70DoorPose {
    uint16_t tile,line;
    uint8_t turn,column,mapId,spawnDirection,open;
    uint32_t frame,hit;
    uint16_t depth;
};
static void res60P70Camera(const Res60P70DoorPose& pose,int& x,int& y,uint8_t& angle){
    static const int8_t ox[4]={-16,0,16,0},oy[4]={0,16,0,-16};
    angle=(uint8_t)(pose.spawnDirection+pose.turn*64U);
    x=(pose.tile&31U)*64+32+ox[angle/64U];
    y=(pose.tile>>5U)*64+32+oy[angle/64U];
}
/* Read-only planning; choose a real door with a positive wall behind it.
 * Exclusion here is only a counterfactual ray, never a renderer input. */
static int res60P70FindPose(const EspMapRuntimeView* map,const EspMapLine& line,
    Res60P70DoorPose& pose){
    const int minX=std::min(line.x1,line.x2)-128,maxX=std::max(line.x1,line.x2)+128;
    const int minY=std::min(line.y1,line.y2)-128,maxY=std::max(line.y1,line.y2)+128;
    for(uint16_t tile=0;tile<1024U;++tile){
        const int cx=(tile&31U)*64+32,cy=(tile>>5U)*64+32;
        if(cx<minX||cx>maxX||cy<minY||cy>maxY)continue;
        uint8_t flags=0;
        if(!EspMapRuntime_getBlockCell(tile,&flags))return -1;
        if(flags)continue;
        pose.tile=tile;
        for(uint8_t turn=0;turn<4U;++turn){
            pose.turn=turn;int x,y;uint8_t angle;
            res60P70Camera(pose,x,y,angle);
            for(uint8_t column=95U;column<=96U;++column){
                uint16_t depth=0,behind=0;uint32_t hit,next;
                if(!EspRes60TileWitness_rayHit(map,x,y,angle,column,EspMapRuntime_getLineBase,
                    UINT32_MAX,&depth,&hit))return -1;
                if(hit!=pose.line||depth<=16U||depth>160U)continue;
                if(!EspRes60TileWitness_rayHit(map,x,y,angle,column,EspMapRuntime_getLineBase,
                    pose.line,&behind,&next))return -1;
                if(!behind||behind<=depth||next==UINT32_MAX)continue;
                uint8_t open=0;
                if(!EspMapLineState_getOpen(next,&open))return -1;
                if(open)continue;
                pose.column=column;return 1;
            }
        }
        delay(1);
    }
    return 0;
}
static int res60P70RenderDoor(void* context){
    auto& pose=*static_cast<Res60P70DoorPose*>(context);
    const auto* map=EspMapRuntime_view();
    EspMapLine base{},effective{};
    if(!map||!EspMapRuntime_getLineBase(pose.line,&base)||
        !EspMapRuntime_getLine(pose.line,&effective)||
        effective.x1!=base.x1||effective.x2!=base.x2||
        effective.y1!=base.y1||effective.y2!=base.y2||
        effective.texture!=base.texture||
        effective.flags!=(pose.open?((base.flags&~0x20000000UL)|2U):base.flags))return 0;
    int x,y;uint8_t angle;res60P70Camera(pose,x,y,angle);
    uint16_t expected=0;
    if(!EspRes60TileWitness_rayHit(map,x,y,angle,pose.column,EspMapRuntime_getLine,
        UINT32_MAX,&expected,&pose.hit)||!expected||
        (pose.open?(pose.hit==pose.line):(pose.hit!=pose.line)))return 0;
    if(!renderRes60View(pose.turn,0U,&pose.frame,pose.tile,nullptr,pose.mapId)||
        !EspRes60WallMaterial_depthAt(pose.column,&pose.depth))return 0;
    return pose.depth==expected;
}
/* Initial line owner comes from immutable flags. Compare every bit after
 * rollback rather than treating a state FNV alone as equality. */
static bool res60P70LineStateExact(const EspMapRuntimeView* map){
    if(!map||map!=EspMapRuntime_view()||!EspMapLineState_isReady())return false;
    for(uint32_t i=0;i<map->lineCount;++i){
        EspMapLine line{};uint8_t open=0,locked=0;
        if(!EspMapRuntime_getLineBase(i,&line)||!EspMapLineState_getOpen(i,&open)||
            !EspMapLineState_getLocked(i,&locked)||
            open!=((line.flags&ESP_MAP_LINE_FLAG_OPEN)!=0U)||
            locked!=((line.flags&ESP_MAP_LINE_FLAG_LOCKED)!=0U))return false;
    }
    return true;
}
/* Optional bounded evidence for the common runner. Original sweep keeps the
 * same candidate selection, rollback checks, and status semantics. */
struct Res60P70DoorEvidence {
    uint32_t map,event,offset,opcode,line,tile,turn,col;
    uint32_t depth[3],frame[3],state[2],bytes;
};
static_assert(sizeof(Res60P70DoorEvidence)==68U,"bounded P70 witness");
 /* result: 1=proof, 2=no eligible real opening command/camera, 3=failure. */
static unsigned res60P70DoorWitness(uint8_t mapId,uint8_t spawnDirection,
    Res60P70DoorEvidence* evidence=nullptr){
    const auto* map=EspMapRuntime_view();
    if(!map||map->eventCount>UINT16_MAX||EspMapLineState_isReady()||
        EspMapLineTextureState_isReady()||EspNativeDoorAnimator_hasPendingFrames()||
        EspAssetPack_isOpen())return 3U;
    const uint32_t heapBefore=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const uint32_t largestBefore=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    if(!EspMapLineState_buildFromRuntime())return 3U;
    const auto* state=EspMapLineState_viewBase();
    const uint32_t stateBefore=state?state->stateFNV1a:0U;
    const uint32_t openBefore=state?state->openCount:0U;
    const uint32_t bytes=state?state->storageBytes:0U;
    Res60P70DoorPose pose{};pose.mapId=mapId;pose.spawnDirection=spawnDirection;
    EspMapEventDescriptor chosen{};uint32_t chosenOffset=0;
    EspMapLineDoorResult planned{};
    bool found=false,valid=state&&res60P70LineStateExact(map);
    for(uint32_t i=0;i<map->eventCount&&valid&&!found;++i){
        uint32_t value=0;EspMapEventDescriptor desc{};
        if(!EspMapRuntime_getEvent(i,&value)){valid=false;break;}
        const EspMapEventRef ref{(uint16_t)i,(uint16_t)(value&ESP_MAP_EVENT_TILE_MASK),value};
        if(!EspMapEvents_describe(&ref,&desc)){valid=false;break;}
        for(uint32_t offset=0;offset<desc.commandCount&&!found;++offset){
            EspMapByteCode cmd{};
            if(!EspMapEvents_getCommand(&desc,offset,&cmd)){valid=false;break;}
            if(!res60P70IsDoorOpcode(cmd.id)||cmd.arg1>=map->lineCount)continue;
            EspMapLine line{};
            if(!EspMapRuntime_getLineBase(cmd.arg1,&line)){valid=false;break;}
            if(!(line.flags&4U)||(line.flags&0x20000002UL))continue;
            EspMapLineDoorResult plan{};
            const auto status=EspMapLineState_previewDoorCommand(&desc,offset,&plan);
            if(status==ESP_MAP_LINE_DOOR_LOCKED||status==ESP_MAP_LINE_DOOR_ALREADY_TARGET)continue;
            if(status!=ESP_MAP_LINE_DOOR_OK){valid=false;break;}
            if(plan.openBefore||!plan.openAfter)continue;
            pose.line=plan.lineIndex;
            const int candidate=res60P70FindPose(map,line,pose);
            if(candidate<0){valid=false;break;}
            if(candidate){chosen=desc;chosenOffset=offset;planned=plan;found=true;}
        }
        delay(1);
    }
    uint32_t closed=0,opened=0,replay=0,openFNV=0;
    uint16_t closedDepth=0,openDepth=0,replayDepth=0;
    bool mutated=false;
    if(valid&&found){
        valid=EspNativeDynamicLineRender_runSettledReadScope(res60P70RenderDoor,&pose)!=0;
        closed=pose.frame;closedDepth=pose.depth;
        EspMapLineDoorResult applied{};
        if(valid){
            const auto status=EspMapLineState_applyDoorCommandBase(&chosen,chosenOffset,&applied);
            mutated=applied.mutated!=0U;
            state=EspMapLineState_viewBase();
            openFNV=state?state->stateFNV1a:0U;
            valid=status==ESP_MAP_LINE_DOOR_OK&&mutated&&applied.lineIndex==pose.line&&
                applied.openBefore==0U&&applied.openAfter==1U&&state&&
                state->openCount==openBefore+1U&&openFNV!=stateBefore;
        }
        if(valid){
            pose.open=1U;
            valid=EspNativeDynamicLineRender_runSettledReadScope(res60P70RenderDoor,&pose)!=0;
            opened=pose.frame;openDepth=pose.depth;
            valid=valid&&openDepth>closedDepth&&opened!=closed;
        }
        /* Even a failed composition must restore the canonical bit. */
        const bool restored=!mutated||EspMapLineState_setOpen(pose.line,0U)!=0;
        state=EspMapLineState_viewBase();
        valid=valid&&restored&&state&&state->stateFNV1a==stateBefore&&
            state->openCount==openBefore&&res60P70LineStateExact(map);
        if(valid){
            pose.open=0U;
            valid=EspNativeDynamicLineRender_runSettledReadScope(res60P70RenderDoor,&pose)!=0;
            replay=pose.frame;replayDepth=pose.depth;
            valid=valid&&replay==closed&&replayDepth==closedDepth&&res60P70LineStateExact(map);
        }
    }
    state=EspMapLineState_viewBase();
    const bool exact=state&&state->stateFNV1a==stateBefore&&
        state->openCount==openBefore&&res60P70LineStateExact(map);
    EspMapLineState_reset();
    const uint32_t heapAfter=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    const uint32_t largestAfter=heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    const bool released=!EspMapLineState_isReady()&&!EspAssetPack_isOpen()&&
        heapAfter==heapBefore&&largestAfter==largestBefore;
    const unsigned result=valid&&exact&&released?(found?1U:2U):3U;
    Serial.printf("[RES60P70] DOOR-%s mapId=%u event=%u offset=%lu opcode=%u line=%u tile=%u turn=%u col=%u depth=%u/%u/%u frame=%08lx/%08lx/%08lx state=%08lx/%08lx exact=%u bytes=%lu heap=%lu/%lu largest=%lu/%lu released=%u\n",
        result==1U?"PASS":result==2U?"SKIP":"FAIL",(unsigned)mapId,
        (unsigned)chosen.eventIndex,(unsigned long)chosenOffset,(unsigned)planned.codeId,
        (unsigned)pose.line,(unsigned)pose.tile,(unsigned)pose.turn,(unsigned)pose.column,
        (unsigned)closedDepth,(unsigned)openDepth,(unsigned)replayDepth,
        (unsigned long)closed,(unsigned long)opened,(unsigned long)replay,
        (unsigned long)stateBefore,(unsigned long)openFNV,(unsigned)exact,(unsigned long)bytes,
        (unsigned long)heapBefore,(unsigned long)heapAfter,(unsigned long)largestBefore,
        (unsigned long)largestAfter,(unsigned)released);
    if(evidence)*evidence=Res60P70DoorEvidence{
        mapId,chosen.eventIndex,chosenOffset,planned.codeId,pose.line,pose.tile,pose.turn,pose.column,
        {closedDepth,openDepth,replayDepth},{closed,opened,replay},{stateBefore,openFNV},bytes};
    return result;
}
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
/* Exact frozen real CYD P70 witnesses (not recomputed from this build).
 * Each case loads only its own preview arena, runs the actual canonical
 * door owner, and leaves no game root, line state or retained PAK. */
bool PlatformVideo_cydTestRes60Door(const CydTestFixture* fixture){
    static constexpr Res60P70DoorEvidence golden[]={
        {3,5,0,15,225,81,2,95,{144,432,144},{0x51f19f0bU,0xe67837baU,0x51f19f0bU},{0x814551c4U,0x71c60142U},126},
        {8,3,2,15,406,58,0,95,{80,304,80},{0xc69c7a77U,0x9bc27acbU,0xc69c7a77U},{0x9b92ad70U,0xb2b065b0U},170},
        {10,9,0,15,432,578,2,95,{80,144,80},{0x2b97b697U,0x2bf2206cU,0x2b97b697U},{0x7d27236dU,0xf1bfd6b4U},120},
        {12,3,1,15,518,165,0,95,{80,400,80},{0x0ce857c9U,0xd20d797cU,0x0ce857c9U},{0xf291f75cU,0xe6c2b89cU},132}
    };
    if(!fixture||fixture->ownsRuntime||!CydTestLive_unbootedIdle()||
        EspRes60MapLease_isReady()||PlatformVideo_framebufferSizeBytes()!=55296U)return false;
    const Res60P70DoorEvidence* expected=nullptr;
    for(const auto& g:golden)if(g.map==fixture->mapId)expected=&g;
    const auto* w=CydTestFixture_witness(fixture->mapId);
    if(!expected||!w||fixture->inventory.crc32!=w->crc||
        fixture->inventory.plan.persistentBytes!=w->arena||
        fixture->inventory.spawnDirection!=w->angle)return false;

    // From an exclusive empty world. Preserve exactly the P70 mode:
    // generic TILE rendering ON, all other parent families ON, no suppression.
    EspRes60Billboard_setCrossEnabled(1);
    EspRes60Billboard_setAddEnabled(1);
    EspRes60Billboard_setOrientEnabled(1);
    EspRes60Billboard_setTileEnabled(1);
    uint8_t direction=0;
    uint32_t warm=0;
    const bool loaded=renderRes60View(0U,0U,&warm,ESP_MAP_BLOCK_CELL_COUNT,nullptr,
        fixture->mapId,&direction);
    const bool source=loaded&&direction==w->angle&&CydTestFixture_matchesRuntime(fixture);
    Res60P70DoorEvidence actual{};
    const unsigned result=source?res60P70DoorWitness(fixture->mapId,direction,&actual):3U;
    const bool exact=result==1U&&std::memcmp(&actual,expected,sizeof(actual))==0&&
        CydTestFixture_matchesRuntime(fixture);
    // Only the just-admitted preview may own these caches/arena.
    EspRes60Billboard_setTileEnabled(0);
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    const bool released=CydTestLive_unbootedIdle()&&!EspRes60MapLease_isReady();
    if(!exact||!released){
        Serial.printf("[CYDTEST] ASSERT FAIL map=%u check=res60_door source=%u result=%u golden=%u released=%u\n",
            fixture->mapId,(unsigned)source,result,(unsigned)exact,(unsigned)released);
        return false;
    }
    Serial.printf("[CYDTEST] RES60-DOOR PASS map=%lu event=%lu offset=%lu opcode=%lu line=%lu tile=%lu turn=%lu col=%lu depth=%lu/%lu/%lu frame=%08lx/%08lx/%08lx state=%08lx/%08lx bytes=%lu arenaFNV=%08lx exact=1 released=1 gameplay=NOT_STARTED\n",
        (unsigned long)actual.map,(unsigned long)actual.event,(unsigned long)actual.offset,
        (unsigned long)actual.opcode,(unsigned long)actual.line,(unsigned long)actual.tile,
        (unsigned long)actual.turn,(unsigned long)actual.col,
        (unsigned long)actual.depth[0],(unsigned long)actual.depth[1],(unsigned long)actual.depth[2],
        (unsigned long)actual.frame[0],(unsigned long)actual.frame[1],(unsigned long)actual.frame[2],
        (unsigned long)actual.state[0],(unsigned long)actual.state[1],(unsigned long)actual.bytes,
        (unsigned long)w->fnv);
    return true;
}
#endif
#endif
static bool res60P61SweepSector(uint8_t mapId,uint32_t* first,uint16_t* tiles,bool tilePass=false,
    unsigned* parentWitnesses=nullptr,unsigned* dynamicWitness=nullptr) {
    if(parentWitnesses)*parentWitnesses=0;
    if(dynamicWitness)*dynamicWitness=0;
    if(EspMapRuntime_isLoaded() || EspAssetPack_isOpen() || !first || !tiles ||
       (!EspMapCatalog_isRes60SweepMap(mapId) || mapId==ESP_MAP_ID_SECTOR_1))return false;
    static const uint32_t p61SpawnGolden[4]={0x74dc9330U,0xe11ad365U,0x2c1750c5U,0xe22438a5U};
    static const uint16_t p61Tiles[8]={961U,65U,560U,111U,483U,541U,810U,278U};
    static const uint32_t p61Golden[8][4]={
        {0x465a69a4U,0x153cfc82U,0x28275a65U,0xdb18b53dU},
        {0x74889fa9U,0xeec9fae1U,0xc22ab4f0U,0xa7c032beU},
        {0x02007a4dU,0x80212cffU,0x53931e76U,0xeb40ce05U},
        {0x3530f3f6U,0xccb4403aU,0xeb7e6711U,0x0ed24eb4U},
        {0x66a65240U,0x1789a27cU,0xe365e8b5U,0xa77fa9b3U},
        {0x84d33dbcU,0x691ba271U,0x43704616U,0x8d3ada12U},
        {0x8a5113d7U,0x00c36940U,0xde8f8e67U,0xe29e6bf7U},
        {0xb2fb851fU,0x736cb913U,0x3495f081U,0xf8de28ceU}
    };
    static const uint32_t p62Sector3Spawn[4]={0x3316dfdbU,0x2ab20f0fU,0x58e7361cU,0xfec0efacU};
    static const uint16_t p62Sector3Tiles[8]={37U,930U,368U,883U,55U,583U,503U,956U};
    static const uint32_t p62Sector3Golden[8][4]={
        {0x12fe2f3fU,0x1e534afaU,0x8e2cd98dU,0x534bb3a7U},
        {0xa2da3c1fU,0x43d9e46cU,0x1ef6c7d1U,0xbe6cba59U},
        {0x362b9ba1U,0xe107d7d5U,0x0e2cbdb6U,0x58fedb81U},
        {0x087d3b01U,0x37027ecaU,0x086ce103U,0xf010c95aU},
        {0x95736389U,0x76f4aad8U,0x892c2dd3U,0x219df415U},
        {0x0c6f69f5U,0x058950c2U,0x748f372aU,0x7330df8cU},
        {0x6b8d535aU,0xb2796e2bU,0x6ddbe8b0U,0xc70a95dcU},
        {0x8e061ff7U,0xa53d3a71U,0xa0313dedU,0x0884deb6U}
    };
    static const uint32_t p62Sector7Spawn[4]={0x2bba5045U,0x4c5e3c2bU,0x4a03facdU,0xdade7963U};
    static const uint16_t p62Sector7Tiles[8]={35U,933U,62U,368U,514U,979U,683U,50U};
    static const uint32_t p62Sector7Golden[8][4]={
        {0x0155117fU,0x79ff89f9U,0x7881670cU,0xb67a9326U},
        {0x839d3f00U,0xf0a4eae3U,0x21343301U,0x5f9527f2U},
        {0x0a014a25U,0x3d7dcb96U,0x6a250a62U,0x0c795d01U},
        {0xc0eb5834U,0xd7a711d7U,0xc678d0eeU,0xdaa76d97U},
        {0x1a88e3b3U,0x5151855dU,0x270930bfU,0x220287a3U},
        {0xcf33fe51U,0xec6feabbU,0xb31334a4U,0x13cde9afU},
        {0x80d4d11aU,0x3b564964U,0x0bb7de03U,0x6f04fc6eU},
        {0xf1800584U,0xf76bb829U,0xb90a3d85U,0x72207fd5U}
    };
    static const uint32_t p63Sector4Spawn[4]={0x5125836cU,0x6c954487U,0x49026518U,0xf8b5dbc9U};
    static const uint16_t p63Sector4Tiles[8]={66U,249U,457U,701U,111U,533U,577U,622U};
    static const uint32_t p63Sector4Golden[8][4]={
        {0xa836d069U,0xe6751b74U,0x4b598d1bU,0xe2d31620U},
        {0x41ed9db3U,0x540e4615U,0x9c7c52daU,0xc0f662ecU},
        {0xe88889ccU,0xa76662fcU,0x38cf283eU,0x85fbbe4dU},
        {0xa3687ef5U,0xa015666fU,0x288c401bU,0xf427d475U},
        {0x3190a3feU,0x8fc1a64eU,0x5b2df60bU,0x8da6ac61U},
        {0x6ccecb41U,0x31d1b5ffU,0x93fc8f7cU,0xcc3676d9U},
        {0x4ee88a3aU,0x3a7ce14dU,0x5f9ae45eU,0xdb52d553U},
        {0xb22b9217U,0xe727872cU,0xc39dc0e6U,0xb2ed8366U}
    };
    static const uint32_t p63Sector5Spawn[4]={0xdb5f933bU,0x2ea59715U,0x3bf6e687U,0x4197c571U};
    static const uint16_t p63Sector5Tiles[8]={34U,964U,184U,459U,598U,814U,47U,414U};
    static const uint32_t p63Sector5Golden[8][4]={
        {0x279232bdU,0x5a576113U,0x668c9bcaU,0x977569cdU},
        {0xaf45e7a6U,0x814b7c5dU,0x917c751aU,0x04ba7ec0U},
        {0xf399b814U,0x47659fefU,0x433d3d5aU,0x206f90a8U},
        {0xc27c27f3U,0x174508ceU,0x08d81737U,0xf701a8f9U},
        {0x9a7cde00U,0x0e2eefe0U,0x34626221U,0x64a826d3U},
        {0xe9666505U,0x03edc811U,0x3dc5e5a9U,0x474d5abeU},
        {0x03ca5db6U,0x4f03f8dcU,0x34c7ac71U,0xa36069eeU},
        {0xd8572690U,0x71ac229aU,0x6884f5a1U,0x21d4fbadU}
    };
    static const uint32_t p63Sector6Spawn[4]={0x553c34deU,0xa917d4d5U,0x51e5d1fcU,0x3de3ca52U};
    static const uint16_t p63Sector6Tiles[8]={865U,196U,591U,478U,792U,273U,481U,394U};
    static const uint32_t p63Sector6Golden[8][4]={
        {0x2667a313U,0x46f177c4U,0x5ae5c5d2U,0xcde83442U},
        {0xcfa9621bU,0x58415899U,0xdc666225U,0x578f4f8dU},
        {0x4840c06eU,0x9d8ba0edU,0x89929e91U,0xb3053df3U},
        {0x2a50c8a3U,0xd1204134U,0x0cd4a0c6U,0x5aa72c1aU},
        {0x8f5368feU,0xcf3d84e7U,0x5200d47fU,0x43bc9fbaU},
        {0xdd5f9ef2U,0xea0aee0eU,0x5e8ebcd6U,0x5e69de58U},
        {0x432fc200U,0xf58d17b6U,0xaadfb5baU,0xaaaf3ff9U},
        {0x8cd789d7U,0xbb18e8e2U,0xb750c287U,0xe3a6b5b4U}
    };
    static const uint32_t p64DestroyedSpawn[4]={0x30edee4bU,0x7988a15cU,0x376453ddU,0x1f77894eU};
    static const uint16_t p64DestroyedTiles[8]={865U,233U,975U,990U,549U,560U,746U,787U};
    static const uint32_t p64DestroyedGolden[8][4]={
        {0xc68dda76U,0x6c1c7cbeU,0x9683fb81U,0xa7c032beU},
        {0xf6116f9eU,0xd0f665f0U,0x8a52baafU,0x206f44deU},
        {0xcafe25eaU,0xbe56c4ddU,0xa5dc5084U,0xd0d9d2c9U},
        {0x0c3b91cdU,0xc6f01135U,0x326adf6cU,0x6041cd4aU},
        {0xe8f45f6aU,0x346766f4U,0xf539f6d0U,0x06a23fc6U},
        {0xda02f381U,0x7e1188d4U,0x742edd2fU,0x6eb77af8U},
        {0x5531a64aU,0x897364eaU,0x7ab114cdU,0xd0df126dU},
        {0x26943e9dU,0x8fb6956aU,0x67c2a1b9U,0x0450b8adU}
    };
    static const uint32_t p64ReactorSpawn[4]={0xaaa54ad4U,0xe9d11996U,0x7ebdc8ffU,0xb5057cabU};
    static const uint16_t p64ReactorTiles[8]={821U,345U,525U,708U,908U,303U,468U,452U};
    static const uint32_t p64ReactorGolden[8][4]={
        {0x60d8e8e9U,0xb87d331eU,0xcfdb9019U,0x57369c8eU},
        {0x08013ed9U,0x1b1c459dU,0x632ea41aU,0xb0dbed7eU},
        {0x6e213028U,0x084da752U,0x9ea59fd7U,0x3c074576U},
        {0x27590968U,0x935edda2U,0x58132c38U,0x77e62593U},
        {0xa015666fU,0xf674a932U,0xccf34d41U,0x0e727177U},
        {0xf1921c14U,0x8b00af3aU,0xe3cc6894U,0xc1baf109U},
        {0xcd84aea8U,0xc4325f04U,0xd69d7fd9U,0x802e5829U},
        {0xad7cdd47U,0x36a9c913U,0x067ec5b6U,0xc5fc564eU}
    };
    static const uint32_t p65ItemsSpawn[4]={0x4b4ead86U,0xa7c032beU,0x74889fa9U,0x8da4984cU};
    static const uint16_t p65ItemsTiles[8]={950U,310U,620U,937U,83U,238U,393U,465U};
    static const uint32_t p65ItemsGolden[8][4]={
        {0x3ab0e7c7U,0xf9f306dfU,0x02f7f4dbU,0x7bfe69c0U},
        {0x214d0cf4U,0x0be9cc29U,0x7099bbcaU,0x7612f36fU},
        {0xfca457cbU,0x2d870cacU,0xa6eac167U,0xa6cc7cf1U},
        {0xff70bfdaU,0xc5f6b600U,0xbe0a3c25U,0x6c1c7cbeU},
        {0xc3e85462U,0xf8b5dbc9U,0xa41de90cU,0x01726b5bU},
        {0xcb106898U,0x8c251f17U,0xcfee9854U,0x264512e0U},
        {0xe7aa6c14U,0x52832768U,0x7779d152U,0xea43ee31U},
        {0xd6f78a70U,0x43578933U,0x0f452f9dU,0x8bdde0c7U}
    };
    static const uint32_t p65EndgameSpawn[4]={0x56f7de12U,0x2c80efa7U,0xf4de7b74U,0x133d2716U};
    static const uint16_t p65EndgameTiles[8]={970U,978U,842U,849U,907U,912U,941U,975U};
    static const uint32_t p65EndgameGolden[8][4]={
        {0x006c4b93U,0x0e6051d4U,0x008a50edU,0x8835047cU},
        {0xcf49fe90U,0x29ff4fb7U,0x008a50edU,0xb5b38bc4U},
        {0x38ae2a15U,0xf1fd4d20U,0xdd685da1U,0x6570e2c0U},
        {0x6aa9557aU,0x575e34f1U,0x8710f724U,0xb129feecU},
        {0xc64650c8U,0xbcf12674U,0x16c5389dU,0x8980265cU},
        {0x74c27177U,0x896037ddU,0x16c5389dU,0xab324926U},
        {0x304852daU,0x0372c137U,0x7930236eU,0xf83daadcU},
        {0xd774c800U,0x51dfe4f9U,0x008a50edU,0x94c2cd1cU}
    };
    const uint32_t* spawnGolden=nullptr;
    const uint16_t* tileGoldenIds=nullptr;
    const uint32_t (*tileGolden)[4]=nullptr;
    if(mapId==ESP_MAP_ID_SECTOR_2){
        spawnGolden=p61SpawnGolden;tileGoldenIds=p61Tiles;tileGolden=p61Golden;
    }else if(mapId==ESP_MAP_ID_SECTOR_3){
        spawnGolden=p62Sector3Spawn;tileGoldenIds=p62Sector3Tiles;tileGolden=p62Sector3Golden;
    }else if(mapId==ESP_MAP_ID_SECTOR_7){
        spawnGolden=p62Sector7Spawn;tileGoldenIds=p62Sector7Tiles;tileGolden=p62Sector7Golden;
    }else if(mapId==ESP_MAP_ID_SECTOR_4){
        spawnGolden=p63Sector4Spawn;tileGoldenIds=p63Sector4Tiles;tileGolden=p63Sector4Golden;
    }else if(mapId==ESP_MAP_ID_SECTOR_5){
        spawnGolden=p63Sector5Spawn;tileGoldenIds=p63Sector5Tiles;tileGolden=p63Sector5Golden;
    }else if(mapId==ESP_MAP_ID_SECTOR_6){
        spawnGolden=p63Sector6Spawn;tileGoldenIds=p63Sector6Tiles;tileGolden=p63Sector6Golden;
    }else if(mapId==ESP_MAP_ID_JUNCTION_DESTROYED){
        spawnGolden=p64DestroyedSpawn;tileGoldenIds=p64DestroyedTiles;tileGolden=p64DestroyedGolden;
    }else if(mapId==ESP_MAP_ID_REACTOR){
        spawnGolden=p64ReactorSpawn;tileGoldenIds=p64ReactorTiles;tileGolden=p64ReactorGolden;
    }else if(mapId==ESP_MAP_ID_ITEMS){
        spawnGolden=p65ItemsSpawn;tileGoldenIds=p65ItemsTiles;tileGolden=p65ItemsGolden;
    }else if(mapId==ESP_MAP_ID_END_GAME){
        spawnGolden=p65EndgameSpawn;tileGoldenIds=p65EndgameTiles;tileGolden=p65EndgameGolden;
    }
    const bool checkGolden=spawnGolden!=nullptr&&!tilePass;
    const bool smallMap=EspMapCatalog_isRes60SmallMap(mapId);
    unsigned goldenSpawn=0,goldenTiles=0;
    bool ok=true;
    unsigned completed=0,matched=0,tileCount=0,tileCompleted=0,tileMatched=0;
    uint16_t spawn=ESP_MAP_BLOCK_CELL_COUNT;
    uint32_t spawnFNV=0;
    uint8_t spawnDirection=0;
    Serial.printf("[RES60P61] SECTOR-BEGIN mapId=%u views=4 passes=2\n",(unsigned)mapId);
    if(tilePass)Serial.printf("[RES60P67] TILE-SWEEP-BEGIN mapId=%u\n",(unsigned)mapId);
    for(unsigned step=0;ok&&step<8U;++step){
        const unsigned i=step<4U?step:7U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)i,0U,&fnv,ESP_MAP_BLOCK_CELL_COUNT,&spawn,mapId,&spawnDirection)){ok=false;break;}
        ++completed;
        Serial.printf("[RES60P61] SECTOR-VIEW mapId=%u step=%u turn=%u fnv=%08lx\n",
            (unsigned)mapId,step,i,(unsigned long)fnv);
        if(checkGolden){
            if(fnv!=spawnGolden[i]){
                Serial.printf("[RES60P63] GOLDEN-SPAWN-MISMATCH mapId=%u turn=%u expected=%08lx actual=%08lx\n",
                    (unsigned)mapId,i,(unsigned long)spawnGolden[i],(unsigned long)fnv);
                ok=false;break;
            }
            ++goldenSpawn;
        }
        if(step<4U)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P61] SPAWN-MISMATCH mapId=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)mapId,i,(unsigned long)first[i],(unsigned long)fnv);
            ok=false;
        }else ++matched;
        delay(20);
    }
    if(ok){
        spawnFNV=first[0];
        ok=smallMap?EspRes60Small_plan(EspMapRuntime_view(),spawn,tiles,&tileCount):
            EspRes60Junction_plan(EspMapRuntime_view(),spawn,tiles,&tileCount);
        ok=ok&&tileCount<=ESP_RES60_CROSS_TILE_LIMIT&&
            (smallMap?tileCount>0U:tileCount==ESP_RES60_CROSS_TILE_LIMIT);
        if(smallMap)
            Serial.printf("[RES60P65] SMALL-PLAN mapId=%u tiles=%u capacity=%u ok=%u\n",
                (unsigned)mapId,tileCount,(unsigned)ESP_RES60_CROSS_TILE_LIMIT,(unsigned)ok);
        Serial.printf("[RES60P61] SECTOR-TILE-PLAN mapId=%u tiles=%u ok=%u\n",
            (unsigned)mapId,tileCount,(unsigned)ok);
    }
    for(unsigned i=0;ok&&tileGoldenIds&&i<tileCount;++i){
        if(tiles[i]!=tileGoldenIds[i]){
            Serial.printf("[RES60P63] GOLDEN-TILE-ID-MISMATCH mapId=%u slot=%u expected=%u actual=%u\n",
                (unsigned)mapId,i,(unsigned)tileGoldenIds[i],(unsigned)tiles[i]);
            ok=false;
        }
    }
    const unsigned views=tileCount*4U;
    for(unsigned i=0;ok&&i<tileCount;++i)
        Serial.printf("[RES60P61] SECTOR-TILE mapId=%u slot=%u tile=%u\n",(unsigned)mapId,i,(unsigned)tiles[i]);
    for(unsigned step=0;ok&&step<2U*views;++step){
        const unsigned i=step<views?step:2U*views-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,tiles[i/4U],nullptr,mapId)){ok=false;break;}
        ++tileCompleted;
        if(checkGolden){
            if(fnv!=tileGolden[i/4U][i%4U]){
                Serial.printf("[RES60P63] GOLDEN-TILE-MISMATCH mapId=%u tile=%u turn=%u expected=%08lx actual=%08lx\n",
                    (unsigned)mapId,(unsigned)tiles[i/4U],i%4U,(unsigned long)tileGolden[i/4U][i%4U],(unsigned long)fnv);
                ok=false;break;
            }
            ++goldenTiles;
        }
        if(step<views)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P61] TILE-MISMATCH mapId=%u tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)mapId,(unsigned)tiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            ok=false;
        }else ++tileMatched;
        delay(20);
    }
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    if(tilePass&&ok){
        const uint32_t genericPixels=EspRes60Billboard_tilePixels();
        Serial.printf("[RES60P68] GENERIC mapId=%u pixels=%lu\n",(unsigned)mapId,(unsigned long)genericPixels);
        ok=res60P68Witnesses(mapId,spawnDirection,parentWitnesses);
        EspRes60Billboard_setTileTarget(UINT16_MAX,0);
        if(ok&&dynamicWitness)*dynamicWitness=res60P70DoorWitness(mapId,spawnDirection);
    }
#endif
    uint32_t restoredFNV=0;
    const bool exact=ok&&renderRes60View(0U,0U,&restoredFNV,ESP_MAP_BLOCK_CELL_COUNT,nullptr,mapId)&&
        restoredFNV==spawnFNV;
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    const bool released=!EspMapRuntime_isLoaded()&&!EspAssetPack_isOpen();
    ok=ok&&completed==8U&&matched==4U&&tileCount<=ESP_RES60_CROSS_TILE_LIMIT&&
        (smallMap?tileCount>0U:tileCount==ESP_RES60_CROSS_TILE_LIMIT)&&
        tileCompleted==2U*views&&tileMatched==views&&exact&&released;
    if(checkGolden){
        ok=ok&&goldenSpawn==8U&&goldenTiles==64U;
        if(mapId==ESP_MAP_ID_SECTOR_2)
            Serial.printf("[RES60P62] P61-GOLDEN-%s spawn=%u/8 tiles=%u/64\n",
                ok?"PASS":"FAIL",goldenSpawn,goldenTiles);
        else if(mapId==ESP_MAP_ID_SECTOR_3||mapId==ESP_MAP_ID_SECTOR_7)
            Serial.printf("[RES60P63] P62-GOLDEN-%s mapId=%u spawn=%u/8 tiles=%u/64\n",
                ok?"PASS":"FAIL",(unsigned)mapId,goldenSpawn,goldenTiles);
        else if(mapId==ESP_MAP_ID_JUNCTION_DESTROYED||mapId==ESP_MAP_ID_REACTOR)
            Serial.printf("[RES60P65] P64-GOLDEN-%s mapId=%u spawn=%u/8 tiles=%u/64\n",
                ok?"PASS":"FAIL",(unsigned)mapId,goldenSpawn,goldenTiles);
        else if(smallMap)
            Serial.printf("[RES60P66] P65-GOLDEN-%s mapId=%u spawn=%u/8 tiles=%u/64\n",
                ok?"PASS":"FAIL",(unsigned)mapId,goldenSpawn,goldenTiles);
        else
            Serial.printf("[RES60P64] P63-GOLDEN-%s mapId=%u spawn=%u/8 tiles=%u/64\n",
                ok?"PASS":"FAIL",(unsigned)mapId,goldenSpawn,goldenTiles);
    }
    Serial.printf("[RES60P61] SECTOR-%s mapId=%u completed=%u matched=%u tiles=%u tileCompleted=%u tileMatched=%u exact=%u released=%u\n",
        ok?"PASS":"FAIL",(unsigned)mapId,completed,matched,tileCount,tileCompleted,tileMatched,
        (unsigned)exact,(unsigned)released);
    return ok;
}
#endif
bool PlatformVideo_runRes60ViewSweep(uint8_t restoreTurns,uint8_t restorePosition) {
    if(restoreTurns>3U||restorePosition>=ESP_RES60_NAV_POSITION_COUNT)return false;
    /* P49 hardware oracle, unchanged original Entrance assets and theme.
     * Diagnostic only: ordinary manual preview never depends on golden FNV. */
    static const uint32_t p49Golden[9][4]={
        {0xf152bb4cU,0x61e5f810U,0x98bc0a05U,0xf36ff356U},
        {0xae9c3e79U,0x56ed9025U,0xba538f50U,0x6a13a3e0U},
        {0x2b8fc751U,0xe365f8e8U,0x697f61a1U,0xd1d28146U},
        {0x6f5d2d4aU,0xe273c2abU,0x4af3963bU,0xcdc717fcU},
        {0x1bca586cU,0x2349c355U,0xebb8c374U,0x6304bb5bU},
        {0x03acd3dfU,0x268eaa6eU,0xd802a08cU,0xa4a4b3d7U},
        {0x0bb90b49U,0x7f38dad6U,0xbfbd6b81U,0xfe81950dU},
        {0x0344908aU,0xf519450dU,0xdb875eeeU,0xe162d3dbU},
        {0xb49ceb4aU,0x6cc64481U,0xd674b4d0U,0xadd87122U},
    };
    static_assert(ESP_RES60_NAV_SWEEP_VIEWS==36U,"P49 oracle topology");
    uint32_t first[ESP_RES60_NAV_SWEEP_VIEWS]={};
    unsigned goldenMatched=0;
    unsigned completed=0,matched=0;
    bool ok=true;
    const uint32_t before=EspRes60Layout_fnv(framebuffer,kFramebufferBytes);
#if DOOMRPG_RES60_P43_BILLBOARDS
    /* Capture current P54 view with only the new family disabled. */
    EspRes60Billboard_setOrientEnabled(0);
    uint32_t p54Before=0;
    if(!renderRes60View(restoreTurns,restorePosition,&p54Before)){
        EspRes60Billboard_setOrientEnabled(1);
        (void)renderRes60View(restoreTurns,restorePosition,nullptr);
        return false;
    }
    EspRes60Billboard_setAddEnabled(0);
    EspRes60Billboard_setCrossEnabled(0);
#endif
    Serial.printf("[RES60P49] SWEEP-BEGIN views=%u passes=2 restore=%u,%u\n",
                  (unsigned)ESP_RES60_NAV_SWEEP_VIEWS,(unsigned)restorePosition,(unsigned)restoreTurns);
    for(unsigned step=0;step<2U*ESP_RES60_NAV_SWEEP_VIEWS;++step) {
        uint8_t pos,turn;
        uint32_t fnv=0;
        if(!EspRes60Nav_sweepView(step,&pos,&turn)||!renderRes60View(turn,pos,&fnv)) {
            ok=false;break;
        }
        ++completed;
        if(fnv!=p49Golden[pos][turn]){
            Serial.printf("[RES60P50] GOLDEN-MISMATCH position=%u turns=%u expected=%08lx actual=%08lx\n",
                (unsigned)pos,(unsigned)turn,(unsigned long)p49Golden[pos][turn],(unsigned long)fnv);
            ok=false;break;
        }
        ++goldenMatched;
        const unsigned i=(unsigned)pos*4U+turn;
        if(step<ESP_RES60_NAV_SWEEP_VIEWS)first[i]=fnv;
        else if(first[i]!=fnv) {
            Serial.printf("[RES60P49] MISMATCH position=%u turns=%u expected=%08lx actual=%08lx\n",
                          (unsigned)pos,(unsigned)turn,(unsigned long)first[i],(unsigned long)fnv);
            ok=false;break;
        } else ++matched;
        delay(20);
    }
    uint32_t restoredFNV=0;
    const bool restored=renderRes60View(restoreTurns,restorePosition,&restoredFNV);
#if DOOMRPG_RES60_P43_BILLBOARDS
    const bool restoredExact=restored&&restoredFNV==p49Golden[restorePosition][restoreTurns];
#else
    const bool restoredExact=restored&&restoredFNV==before;
#endif
    ok=ok&&restoredExact&&matched==ESP_RES60_NAV_SWEEP_VIEWS;
    Serial.printf("[RES60P49] SWEEP-%s completed=%u matched=%u restored=%u exact=%u\n",
                  ok?"PASS":"FAIL",completed,matched,(unsigned)restored,(unsigned)restoredExact);
    Serial.printf("[RES60P50] GOLDEN-%s matched=%u/72\n",
                  ok?"PASS":"FAIL",goldenMatched);
#if DOOMRPG_RES60_P43_BILLBOARDS
    /* Reuse the same 144B witness array. Never replace the historical oracle.
     * Always restore the caller's enhanced view, even on a failed baseline. */
    EspRes60Billboard_setCrossEnabled(1);
    unsigned enhancedCompleted=0,enhancedMatched=0,changed=0;
    bool enhancedOk=ok;
    Serial.println("[RES60P52] CROSS-SWEEP-BEGIN");
    for(unsigned step=0;enhancedOk&&step<2U*ESP_RES60_NAV_SWEEP_VIEWS;++step){
        uint8_t pos,turn;
        uint32_t fnv=0;
        if(!EspRes60Nav_sweepView(step,&pos,&turn)||!renderRes60View(turn,pos,&fnv)){
            enhancedOk=false;break;
        }
        ++enhancedCompleted;
        const unsigned i=(unsigned)pos*4U+turn;
        if(step<ESP_RES60_NAV_SWEEP_VIEWS){
            first[i]=fnv;
            if(fnv!=p49Golden[pos][turn])++changed;
        }else if(first[i]!=fnv){
            Serial.printf("[RES60P52] CROSS-MISMATCH position=%u turns=%u expected=%08lx actual=%08lx\n",
                (unsigned)pos,(unsigned)turn,(unsigned long)first[i],(unsigned long)fnv);
            enhancedOk=false;break;
        }else ++enhancedMatched;
        delay(20);
    }
    uint32_t enhancedFNV=0;
    uint16_t spawnTile=ESP_MAP_BLOCK_CELL_COUNT;
    const bool enhancedRestored=renderRes60View(restoreTurns,restorePosition,&enhancedFNV,ESP_MAP_BLOCK_CELL_COUNT,&spawnTile);
    const bool enhancedExact=enhancedRestored&&enhancedFNV==p49Golden[restorePosition][restoreTurns];
    enhancedOk=enhancedOk&&enhancedExact&&enhancedMatched==ESP_RES60_NAV_SWEEP_VIEWS;
    Serial.printf("[RES60P52] CROSS-SWEEP-%s completed=%u matched=%u changed=%u restored=%u exact=%u\n",
        enhancedOk?"PASS":"FAIL",enhancedCompleted,enhancedMatched,changed,
        (unsigned)enhancedRestored,(unsigned)enhancedExact);
    /* P53: keep both spawn sweeps intact, then sample actual clear cells
     * near the four CROSS parents. The original 144B hash array is reused. */
    if(!enhancedOk){
        EspRes60Billboard_setOrientEnabled(1);
        EspRes60Billboard_setAddEnabled(1);
        (void)renderRes60View(restoreTurns,restorePosition,nullptr);
        return false;
    }
    uint16_t tiles[ESP_RES60_CROSS_TILE_LIMIT]={};
    unsigned tileCount=0;
    const auto* map=EspMapRuntime_view();
    if(!EspRes60Cross_planTiles(map,spawnTile,tiles,&tileCount)||!tileCount){
        Serial.println("[RES60P53] TILE-PLAN-FAIL");
        EspRes60Billboard_setOrientEnabled(1);
        EspRes60Billboard_setAddEnabled(1);
        (void)renderRes60View(restoreTurns,restorePosition,nullptr);
        return false;
    }
    const unsigned views=tileCount*4U;
    static_assert(ESP_RES60_CROSS_TILE_LIMIT*4U<=ESP_RES60_NAV_SWEEP_VIEWS,"reuse P49 witnesses");
    Serial.printf("[RES60P53] TILE-SWEEP-BEGIN tiles=%u views=%u\n",tileCount,views);
    for(unsigned i=0;i<tileCount;++i)
        Serial.printf("[RES60P53] TILE-PLAN slot=%u tile=%u x=%u y=%u\n",
            i,(unsigned)tiles[i],(unsigned)(tiles[i]&31U),(unsigned)(tiles[i]>>5U));
    /* Frozen P53 physical oracle (1 Dec 2026), same tiles and turn order.
     * Never learn expected values from the new mode-7 implementation. */
    static const uint16_t p53Tiles[8]={710,677,714,683,629,691,318,316};
    static const uint32_t p53Golden[8][4]={
        {0x5b6fecefU,0xab75b6e7U,0x82093387U,0x9f7daee1U},
        {0xfdc0de1aU,0x6e1f4c06U,0xf7ae9be6U,0xfbedbf12U},
        {0xa3a39d56U,0x1b8dc3a5U,0xccaf9d66U,0x25ab089eU},
        {0x76bac279U,0x95c11c08U,0xbd311755U,0x46bec13cU},
        {0x8e3d8263U,0x88fac8faU,0x1575a452U,0xfca2d6bcU},
        {0xe27abbeaU,0x6986ab5fU,0x726db4bdU,0x72991a73U},
        {0x9ba8350eU,0x36fb98e5U,0xd4a490f5U,0x47dc03dcU},
        {0x5ab451ecU,0xf3276d16U,0x9c29d11aU,0xcad7dce6U}
    };
    unsigned tileCompleted=0,tileMatched=0,tileGoldenMatched=0;
    bool tileOk=tileCount==8U;
    for(unsigned i=0;i<tileCount;++i)if(tiles[i]!=p53Tiles[i])tileOk=false;
    for(unsigned step=0;tileOk&&step<2U*views;++step){
        const unsigned i=step<views?step:2U*views-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,tiles[i/4U])){
            tileOk=false;break;
        }
        ++tileCompleted;
        if(fnv!=p53Golden[i/4U][i%4U]){
            Serial.printf("[RES60P54] P53-GOLDEN-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)p53Golden[i/4U][i%4U],(unsigned long)fnv);
            tileOk=false;break;
        }
        ++tileGoldenMatched;
        if(step<views)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P53] TILE-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            tileOk=false;break;
        }else ++tileMatched;
        delay(20);
    }
    uint32_t tileFNV=0;
    const bool tileRestored=renderRes60View(restoreTurns,restorePosition,&tileFNV);
    const bool tileExact=tileRestored&&tileFNV==p49Golden[restorePosition][restoreTurns];
    tileOk=tileOk&&tileExact&&tileMatched==views;
    Serial.printf("[RES60P53] TILE-SWEEP-%s tiles=%u completed=%u matched=%u restored=%u exact=%u\n",
        tileOk?"PASS":"FAIL",tileCount,tileCompleted,tileMatched,(unsigned)tileRestored,(unsigned)tileExact);
    Serial.printf("[RES60P54] P53-GOLDEN-%s matched=%u/64\n",tileOk?"PASS":"FAIL",tileGoldenMatched);
    EspRes60Billboard_setAddEnabled(1);
    /* Reuse the same witnesses; compare every new frame to the P53 oracle,
     * then require exact reverse replay with additive enabled. */
    /* Frozen positive P54 hardware oracle, 1 Dec 2026 log 090131. */
    static const uint32_t p54Golden[8][4]={
        {0x5b6fecefU,0xab75b6e7U,0x82093387U,0xb8223803U},
        {0xfdc0de1aU,0x6e1f4c06U,0xf7ae9be6U,0x60fc2992U},
        {0xa3a39d56U,0x1b1ffedeU,0xccaf9d66U,0x25ab089eU},
        {0xf0e5b281U,0xe59d81d6U,0xbd311755U,0x46bec13cU},
        {0x8e3d8263U,0x88fac8faU,0x52486be3U,0xfca2d6bcU},
        {0xe87ad372U,0x6986ab5fU,0x726db4bdU,0xd543bf68U},
        {0x6a879735U,0x579f569aU,0xd4a490f5U,0x47dc03dcU},
        {0xfaa15d1dU,0xf3276d16U,0x9c29d11aU,0x148e4e96U}
    };
    unsigned addCompleted=0,addMatched=0,addChanged=0,addGoldenMatched=0;
    bool addOk=tileOk;
    Serial.println("[RES60P54] ADD-SWEEP-BEGIN");
    for(unsigned step=0;addOk&&step<2U*views;++step){
        const unsigned i=step<views?step:2U*views-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,tiles[i/4U])){
            addOk=false;break;
        }
        ++addCompleted;
        if(fnv!=p54Golden[i/4U][i%4U]){
            Serial.printf("[RES60P55] P54-GOLDEN-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)p54Golden[i/4U][i%4U],(unsigned long)fnv);
            addOk=false;break;
        }
        ++addGoldenMatched;
        if(step<views){
            first[i]=fnv;
            if(fnv!=p53Golden[i/4U][i%4U])++addChanged;
        }else if(first[i]!=fnv){
            Serial.printf("[RES60P54] ADD-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            addOk=false;break;
        }else ++addMatched;
        delay(20);
    }
    uint32_t addFNV=0;
    const bool addRestored=renderRes60View(restoreTurns,restorePosition,&addFNV);
    const bool addExact=addRestored&&addFNV==p54Before;
    addOk=addOk&&addExact&&addMatched==views&&addChanged>0U;
    Serial.printf("[RES60P54] ADD-SWEEP-%s completed=%u matched=%u changed=%u restored=%u exact=%u\n",
        addOk?"PASS":"FAIL",addCompleted,addMatched,addChanged,(unsigned)addRestored,(unsigned)addExact);
    Serial.printf("[RES60P55] P54-GOLDEN-%s matched=%u/64\n",addOk?"PASS":"FAIL",addGoldenMatched);
    EspRes60Billboard_setOrientEnabled(1);
    /* P56: frozen P55 positive hardware oracle, log 261201-104955.
     * Same sweep, no extra flash or operator action. */
    static const uint32_t p55Golden[8][4]={
        {0xcf2ab779U,0xc430c3a4U,0x82093387U,0xb8223803U},
        {0x82b64af4U,0x0e4f10eeU,0xb3c4f9b8U,0x60fc2992U},
        {0xa3a39d56U,0x1b1ffedeU,0xccaf9d66U,0x25ab089eU},
        {0xf0e5b281U,0x9f4c5b6dU,0xbd311755U,0x46bec13cU},
        {0xb9a9a44fU,0xf6abcd1aU,0x7e50fc33U,0xfca2d6bcU},
        {0xb21af3ddU,0xa1418914U,0x726db4bdU,0xdcc25f66U},
        {0x18dd980cU,0xe278bf3eU,0x160dd937U,0x49997c64U},
        {0xfaa15d1dU,0xd075ab3bU,0x36b9afaeU,0x6ba86abdU}
    };
    unsigned orientCompleted=0,orientMatched=0,orientChanged=0,orientGoldenMatched=0;
    bool orientOk=addOk;
    Serial.println("[RES60P55] ORIENT-SWEEP-BEGIN");
    for(unsigned step=0;orientOk&&step<2U*views;++step){
        const unsigned i=step<views?step:2U*views-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,tiles[i/4U])){
            orientOk=false;break;
        }
        ++orientCompleted;
        if(fnv!=p55Golden[i/4U][i%4U]){
            Serial.printf("[RES60P56] P55-GOLDEN-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)p55Golden[i/4U][i%4U],(unsigned long)fnv);
            orientOk=false;break;
        }
        ++orientGoldenMatched;
        if(step<views){
            first[i]=fnv;
            if(fnv!=p54Golden[i/4U][i%4U])++orientChanged;
        }else if(first[i]!=fnv){
            Serial.printf("[RES60P55] ORIENT-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)tiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            orientOk=false;break;
        }else ++orientMatched;
        delay(20);
    }
    uint32_t orientFNV=0;
    const bool orientRestored=renderRes60View(restoreTurns,restorePosition,&orientFNV);
    const bool orientExact=orientRestored&&orientFNV==before;
    orientOk=orientOk&&orientExact&&orientMatched==views&&orientChanged>0U;
    Serial.printf("[RES60P55] ORIENT-SWEEP-%s completed=%u matched=%u changed=%u restored=%u exact=%u\n",
        orientOk?"PASS":"FAIL",orientCompleted,orientMatched,orientChanged,(unsigned)orientRestored,(unsigned)orientExact);
    Serial.printf("[RES60P56] P55-GOLDEN-%s matched=%u/64\n",
        orientOk?"PASS":"FAIL",orientGoldenMatched);
    /* P57: P53/P55 fixed witnesses stay immutable; sample eight new
     * clear cells around oriented parents with all static families on.
     * Same first[] scratch, same camera restore, no persistent allocation. */
    if(!orientOk)return false;
    uint16_t coverage[ESP_RES60_CROSS_TILE_LIMIT]={};
    unsigned coverageCount=0;
    if(!EspRes60Coverage_plan(EspMapRuntime_view(),spawnTile,tiles,tileCount,
                              coverage,&coverageCount)||
       coverageCount!=ESP_RES60_CROSS_TILE_LIMIT){
        Serial.printf("[RES60P57] COVERAGE-PLAN-FAIL tiles=%u\n",coverageCount);
        return false; /* P55 has already restored the original frame. */
    }
    const unsigned coverageViews=coverageCount*4U;
    Serial.printf("[RES60P57] COVERAGE-BEGIN tiles=%u views=%u\n",coverageCount,coverageViews);
    for(unsigned i=0;i<coverageCount;++i)
        Serial.printf("[RES60P57] TILE slot=%u tile=%u x=%u y=%u\n",
            i,(unsigned)coverage[i],(unsigned)(coverage[i]&31U),(unsigned)(coverage[i]>>5U));
    /* P58: independent physical P57 oracle, log 261201-122258. */
    static const uint16_t p57Tiles[8]={110,226,369,424,182,833,234,440};
    static const uint32_t p57Golden[8][4]={
        {0xf80ab5f1U,0x33d307a7U,0x640c49c3U,0x7c411839U},
        {0x696b6489U,0xf0e93466U,0x299beed3U,0xc02441a8U},
        {0x5af606f7U,0xabdbf171U,0xdb5d671aU,0xc7fcdceeU},
        {0x09cde638U,0x09a1e74cU,0xa99454ddU,0x20280ee5U},
        {0x4f650c36U,0x782fd8eaU,0xc0a068acU,0x76ef96caU},
        {0xac58f6dbU,0xce23f2e2U,0x4dce4ffdU,0x8d8db886U},
        {0xffc480e1U,0x25d607dbU,0xadc2ed3eU,0x8e713f24U},
        {0xf65e4c2dU,0xa6380efcU,0xedfdbad9U,0x40af8f9eU}
    };
    unsigned coverageCompleted=0,coverageMatched=0,coverageGolden=0;
    bool coverageOk=true;
    for(unsigned i=0;i<coverageCount;++i)if(coverage[i]!=p57Tiles[i])coverageOk=false;
    for(unsigned step=0;coverageOk&&step<2U*coverageViews;++step){
        const unsigned i=step<coverageViews?step:2U*coverageViews-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,coverage[i/4U])){
            coverageOk=false;break;
        }
        ++coverageCompleted;
        if(fnv!=p57Golden[i/4U][i%4U]){
            Serial.printf("[RES60P58] P57-GOLDEN-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)coverage[i/4U],i%4U,(unsigned long)p57Golden[i/4U][i%4U],(unsigned long)fnv);
            coverageOk=false;break;
        }
        ++coverageGolden;
        if(step<coverageViews)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P57] COVERAGE-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)coverage[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            coverageOk=false;break;
        }else ++coverageMatched;
        delay(20);
    }
    uint32_t coverageFNV=0;
    const bool coverageRestored=renderRes60View(restoreTurns,restorePosition,&coverageFNV);
    const bool coverageExact=coverageRestored&&coverageFNV==before;
    coverageOk=coverageOk&&coverageExact&&coverageMatched==coverageViews;
    Serial.printf("[RES60P57] COVERAGE-%s completed=%u matched=%u restored=%u exact=%u\n",
        coverageOk?"PASS":"FAIL",coverageCompleted,coverageMatched,(unsigned)coverageRestored,(unsigned)coverageExact);
    Serial.printf("[RES60P58] P57-GOLDEN-%s matched=%u/64\n",
        coverageOk?"PASS":"FAIL",coverageGolden);
    if(!coverageOk)return false;
    /* P58: map boundary owns all map-keyed caches. Never keep two arenas
     * or two catalogs. Always try to restore Entrance after a rejection. */
    Serial.println("[RES60P58] JUNCTION-BEGIN views=4 passes=2");
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    bool junctionOk=!EspMapRuntime_isLoaded()&&!EspAssetPack_isOpen();
    static const uint32_t junctionGolden[4]={0xa11ae323U,0x83726e9eU,0x32f61c54U,0x10334845U};
    unsigned junctionCompleted=0,junctionMatched=0,junctionGoldenMatched=0;
    uint16_t junctionSpawn=ESP_MAP_BLOCK_CELL_COUNT;
    for(unsigned step=0;junctionOk&&step<8U;++step){
        const unsigned i=step<4U?step:7U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)i,0U,&fnv,ESP_MAP_BLOCK_CELL_COUNT,&junctionSpawn,ESP_MAP_ID_JUNCTION)){
            junctionOk=false;break;
        }
        ++junctionCompleted;
        Serial.printf("[RES60P58] JUNCTION-VIEW step=%u turn=%u fnv=%08lx\n",
            step,i,(unsigned long)fnv);
        if(fnv!=junctionGolden[i]){
            Serial.printf("[RES60P59] P58-GOLDEN-MISMATCH turn=%u expected=%08lx actual=%08lx\n",
                i,(unsigned long)junctionGolden[i],(unsigned long)fnv);
            junctionOk=false;break;
        }
        ++junctionGoldenMatched;
        if(step<4U)first[i]=fnv;
        else if(first[i]!=fnv){
            junctionOk=false;break;
        }else ++junctionMatched;
        delay(20);
    }
    /* P59: reuse the same 144B witnesses after P58, no second map or
     * scratch arena. Distinct tiles near Junction's non-oriented parents. */
    bool junctionCoverageOk=junctionOk&&junctionGoldenMatched==8U;
    Serial.printf("[RES60P59] P58-GOLDEN-%s matched=%u/8\n",
        junctionCoverageOk?"PASS":"FAIL",junctionGoldenMatched);
    unsigned junctionTileCount=0,junctionTileCompleted=0,junctionTileMatched=0;
    uint16_t junctionTiles[ESP_RES60_CROSS_TILE_LIMIT]={};
    if(junctionCoverageOk){
        junctionCoverageOk=EspRes60Junction_plan(EspMapRuntime_view(),junctionSpawn,
            junctionTiles,&junctionTileCount)&&junctionTileCount==ESP_RES60_CROSS_TILE_LIMIT;
        if(!junctionCoverageOk)
            Serial.printf("[RES60P59] TILE-PLAN-FAIL tiles=%u\n",junctionTileCount);
    }
    static const uint16_t p59Tiles[8]={578U,604U,558U,757U,838U,682U,631U,719U};
    static const uint32_t p59Golden[8][4]={
        {0xabc9b072U,0xe4f78372U,0xbe1d0671U,0x7c3dd05aU},
        {0x18a5bc6aU,0x19eb1377U,0xf23d2ad9U,0xc8e351dcU},
        {0x5b2e75a4U,0x89958337U,0xf91d6942U,0x48486e38U},
        {0x923d6698U,0xe0504877U,0x6b1343ccU,0xc8782f7cU},
        {0x0724591aU,0xe6f36787U,0x93e8cb68U,0x6341c400U},
        {0xd0d9d2c9U,0x593d8246U,0xbe56c4ddU,0x836369bdU},
        {0x47a38a41U,0x11cfc434U,0x3d31bfc1U,0xbac808d9U},
        {0x96e0e031U,0xcf0b5bd0U,0x84126b2cU,0xed55eb24U}
    };
    unsigned p59GoldenMatched=0;
    for(unsigned i=0;junctionCoverageOk&&i<junctionTileCount;++i){
        if(junctionTiles[i]!=p59Tiles[i]){
            Serial.printf("[RES60P60] P59-TILE-MISMATCH slot=%u expected=%u actual=%u\n",i,
                (unsigned)p59Tiles[i],(unsigned)junctionTiles[i]);
            junctionCoverageOk=false;
        }
    }
    const unsigned junctionViews=junctionTileCount*4U;
    if(junctionCoverageOk){
        Serial.printf("[RES60P59] TILE-BEGIN tiles=%u views=%u\n",junctionTileCount,junctionViews);
        for(unsigned i=0;i<junctionTileCount;++i)
            Serial.printf("[RES60P59] TILE slot=%u tile=%u x=%u y=%u\n",
                i,(unsigned)junctionTiles[i],(unsigned)(junctionTiles[i]&31U),(unsigned)(junctionTiles[i]>>5U));
    }
    for(unsigned step=0;junctionCoverageOk&&step<2U*junctionViews;++step){
        const unsigned i=step<junctionViews?step:2U*junctionViews-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,junctionTiles[i/4U],nullptr,ESP_MAP_ID_JUNCTION)){
            junctionCoverageOk=false;break;
        }
        ++junctionTileCompleted;
        if(fnv!=p59Golden[i/4U][i%4U]){
            Serial.printf("[RES60P60] P59-GOLDEN-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)junctionTiles[i/4U],i%4U,(unsigned long)p59Golden[i/4U][i%4U],(unsigned long)fnv);
            junctionCoverageOk=false;break;
        }
        ++p59GoldenMatched;
        if(step<junctionViews)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P59] TILE-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)junctionTiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            junctionCoverageOk=false;break;
        }else ++junctionTileMatched;
        delay(20);
    }
    uint32_t junctionRestoredFNV=0;
    const bool junctionRestored=junctionCoverageOk&&
        renderRes60View(0U,0U,&junctionRestoredFNV,ESP_MAP_BLOCK_CELL_COUNT,nullptr,ESP_MAP_ID_JUNCTION);
    const bool junctionExact=junctionRestored&&junctionRestoredFNV==junctionGolden[0];
    junctionCoverageOk=junctionCoverageOk&&junctionTileCompleted==2U*junctionViews&&
        junctionTileMatched==junctionViews&&junctionExact&&p59GoldenMatched==64U;
    Serial.printf("[RES60P60] P59-GOLDEN-%s matched=%u/64\n",
        junctionCoverageOk?"PASS":"FAIL",p59GoldenMatched);
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    /* P60: third map, only after complete historical coverage. Reuse
     * first[] and junctionTiles[]; no second map, snapshot or framebuffer. */
    bool sectorOk=junctionCoverageOk&&!EspMapRuntime_isLoaded()&&!EspAssetPack_isOpen();
    static const uint32_t p60SpawnGolden[4]={0x261b5cc4U,0x93baa8aaU,0xa07af286U,0x2d5e62b6U};
    static const uint16_t p60Tiles[8]={802U,72U,590U,119U,322U,239U,695U,875U};
    static const uint32_t p60Golden[8][4]={
        {0xf94a3f72U,0x88aeeff9U,0xf6e911caU,0x9c88f663U},
        {0x1610b506U,0xa1e23eeaU,0xdbb00dc6U,0x2a0ad9edU},
        {0xe6c4cbd9U,0xa6ecd4dbU,0x5af606f7U,0xf33e56aeU},
        {0xc647dba9U,0x50ae546cU,0xa3a18818U,0x9d5413baU},
        {0xf0b1a524U,0x5532f08aU,0xc185128cU,0xd1d4026eU},
        {0xf945707fU,0xffdcc602U,0xb0a90de9U,0xd0943eecU},
        {0xec38c12fU,0xc029dcb1U,0xc3905db8U,0x1dc8565aU},
        {0x8eda576dU,0xe2710ee7U,0x2694ec3cU,0x27c62c73U}
    };
    unsigned p60SpawnMatched=0,p60TileMatched=0;
    unsigned sectorCompleted=0,sectorMatched=0,sectorTiles=0,sectorTileCompleted=0,sectorTileMatched=0;
    uint16_t sectorSpawn=ESP_MAP_BLOCK_CELL_COUNT;
    uint32_t sectorSpawnFNV=0;
    if(sectorOk)Serial.println("[RES60P60] SECTOR1-BEGIN views=4 passes=2");
    for(unsigned step=0;sectorOk&&step<8U;++step){
        const unsigned i=step<4U?step:7U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)i,0U,&fnv,ESP_MAP_BLOCK_CELL_COUNT,&sectorSpawn,ESP_MAP_ID_SECTOR_1)){
            sectorOk=false;break;
        }
        ++sectorCompleted;
        Serial.printf("[RES60P60] SECTOR1-VIEW step=%u turn=%u fnv=%08lx\n",step,i,(unsigned long)fnv);
        if(fnv!=p60SpawnGolden[i]){
            Serial.printf("[RES60P61] P60-SPAWN-MISMATCH turn=%u expected=%08lx actual=%08lx\n",
                i,(unsigned long)p60SpawnGolden[i],(unsigned long)fnv);
            sectorOk=false;break;
        }
        ++p60SpawnMatched;
        if(step<4U)first[i]=fnv;
        else if(first[i]!=fnv){sectorOk=false;break;}
        else ++sectorMatched;
        delay(20);
    }
    if(sectorOk)sectorSpawnFNV=first[0];
    if(sectorOk){
        sectorOk=EspRes60Junction_plan(EspMapRuntime_view(),sectorSpawn,junctionTiles,&sectorTiles)&&
            sectorTiles==ESP_RES60_CROSS_TILE_LIMIT;
        Serial.printf("[RES60P60] SECTOR1-TILE-PLAN tiles=%u ok=%u\n",sectorTiles,(unsigned)sectorOk);
    }
    for(unsigned i=0;sectorOk&&i<sectorTiles;++i){
        if(junctionTiles[i]!=p60Tiles[i]){
            Serial.printf("[RES60P61] P60-TILE-ID-MISMATCH slot=%u expected=%u actual=%u\n",
                i,(unsigned)p60Tiles[i],(unsigned)junctionTiles[i]);
            sectorOk=false;
        }
    }
    const unsigned sectorViews=sectorTiles*4U;
    if(sectorOk){
        for(unsigned i=0;i<sectorTiles;++i)
            Serial.printf("[RES60P60] SECTOR1-TILE slot=%u tile=%u\n",i,(unsigned)junctionTiles[i]);
    }
    for(unsigned step=0;sectorOk&&step<2U*sectorViews;++step){
        const unsigned i=step<sectorViews?step:2U*sectorViews-1U-step;
        uint32_t fnv=0;
        if(!renderRes60View((uint8_t)(i%4U),0U,&fnv,junctionTiles[i/4U],nullptr,ESP_MAP_ID_SECTOR_1)){
            sectorOk=false;break;
        }
        ++sectorTileCompleted;
        if(fnv!=p60Golden[i/4U][i%4U]){
            Serial.printf("[RES60P61] P60-TILE-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)junctionTiles[i/4U],i%4U,(unsigned long)p60Golden[i/4U][i%4U],(unsigned long)fnv);
            sectorOk=false;break;
        }
        ++p60TileMatched;
        if(step<sectorViews)first[i]=fnv;
        else if(first[i]!=fnv){
            Serial.printf("[RES60P60] SECTOR1-TILE-MISMATCH tile=%u turn=%u expected=%08lx actual=%08lx\n",
                (unsigned)junctionTiles[i/4U],i%4U,(unsigned long)first[i],(unsigned long)fnv);
            sectorOk=false;break;
        }else ++sectorTileMatched;
        delay(20);
    }
    uint32_t sectorRestoredFNV=0;
    const bool sectorExact=sectorOk&&renderRes60View(0U,0U,&sectorRestoredFNV,
        ESP_MAP_BLOCK_CELL_COUNT,nullptr,ESP_MAP_ID_SECTOR_1)&&sectorRestoredFNV==sectorSpawnFNV;
    sectorOk=sectorOk&&sectorCompleted==8U&&sectorMatched==4U&&
        sectorTileCompleted==2U*sectorViews&&sectorTileMatched==sectorViews&&sectorExact;
    /* Always release the third map and attempt original Entrance restore,
     * including on capacity/material/reader/coverage rejection. */
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    sectorOk=sectorOk&&!EspMapRuntime_isLoaded()&&!EspAssetPack_isOpen()&&
        p60SpawnMatched==8U&&p60TileMatched==64U;
    Serial.printf("[RES60P61] P60-GOLDEN-%s spawn=%u/8 tiles=%u/64\n",
        sectorOk?"PASS":"FAIL",p60SpawnMatched,p60TileMatched);
    /* Inventory all originals without allocating their arenas. Excess
     * geometry capacity is reported, not silently enlarged or admitted. */
    const bool catalogOk=sectorOk&&EspRes60WorldProbe_auditCatalog();
    const bool sector2Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_2,first,junctionTiles);
    const bool sector3Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_3,first,junctionTiles);
    const bool sector7Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_7,first,junctionTiles);
    const bool sector4Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_4,first,junctionTiles);
    const bool sector5Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_5,first,junctionTiles);
    const bool sector6Ok=catalogOk&&res60P61SweepSector(ESP_MAP_ID_SECTOR_6,first,junctionTiles);
    const bool destroyedOk=catalogOk&&res60P61SweepSector(ESP_MAP_ID_JUNCTION_DESTROYED,first,junctionTiles);
    const bool reactorOk=catalogOk&&res60P61SweepSector(ESP_MAP_ID_REACTOR,first,junctionTiles);
    const bool itemsOk=catalogOk&&res60P61SweepSector(ESP_MAP_ID_ITEMS,first,junctionTiles);
    const bool endgameOk=catalogOk&&res60P61SweepSector(ESP_MAP_ID_END_GAME,first,junctionTiles);
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    bool tileRasterOk=sector2Ok&&sector7Ok&&destroyedOk&&reactorOk&&itemsOk&&endgameOk;
    unsigned tileMaps=0,provedParents=0,dynamicPass=0,dynamicSkip=0,dynamicFail=0;
    const uint8_t tileMapIds[]={ESP_MAP_ID_SECTOR_2,ESP_MAP_ID_SECTOR_7,
        ESP_MAP_ID_JUNCTION_DESTROYED,ESP_MAP_ID_REACTOR};
    for(uint8_t mapId:tileMapIds){
        if(!tileRasterOk)break;
        EspRes60Billboard_setTileEnabled(1);
        unsigned parents=0,dynamic=0;
        const bool repeat=res60P61SweepSector(mapId,first,junctionTiles,true,&parents,&dynamic);
        dynamicPass+=dynamic==1U;dynamicSkip+=dynamic==2U;dynamicFail+=dynamic==3U;
        const unsigned expected=mapId==ESP_MAP_ID_SECTOR_2?4U:mapId==ESP_MAP_ID_SECTOR_7?8U:2U;
        provedParents+=parents;
        const uint32_t pixels=EspRes60Billboard_tilePixels();
        EspRes60Billboard_setTileEnabled(0);
        const bool pass=repeat&&pixels>0U&&parents==expected;
        Serial.printf("[RES60P67] TILE-MAP-%s mapId=%u repeat=%u pixels=%lu\n",
            pass?"PASS":"FAIL",(unsigned)mapId,(unsigned)repeat,(unsigned long)pixels);
        if(pass)++tileMaps;
        if(!repeat){tileRasterOk=false;break;}
    }
    tileRasterOk=tileRasterOk&&tileMaps==4U&&provedParents==16U;
#endif
    EspRes60TextureProbe_reset();
    EspRes60InventoryCache_reset();
    EspRes60MapLease_reset();
    uint32_t entranceFNV=0;
    const bool entranceRestored=renderRes60View(restoreTurns,restorePosition,&entranceFNV);
    const bool entranceExact=entranceRestored&&entranceFNV==before;
    junctionOk=junctionOk&&junctionCompleted==8U&&junctionMatched==4U&&entranceExact;
    Serial.printf("[RES60P58] JUNCTION-%s completed=%u matched=%u restored=%u exact=%u\n",
        junctionOk?"PASS":"FAIL",junctionCompleted,junctionMatched,
        (unsigned)entranceRestored,(unsigned)entranceExact);
    junctionCoverageOk=junctionCoverageOk&&junctionOk;
    Serial.printf("[RES60P59] TILE-%s tiles=%u completed=%u matched=%u junctionExact=%u entranceExact=%u\n",
        junctionCoverageOk?"PASS":"FAIL",junctionTileCount,junctionTileCompleted,junctionTileMatched,
        (unsigned)junctionExact,(unsigned)entranceExact);
    sectorOk=sectorOk&&entranceExact;
    Serial.printf("[RES60P60] SECTOR1-%s completed=%u matched=%u tiles=%u tileCompleted=%u tileMatched=%u sectorExact=%u entranceExact=%u\n",
        sectorOk?"PASS":"FAIL",sectorCompleted,sectorMatched,sectorTiles,sectorTileCompleted,sectorTileMatched,
        (unsigned)sectorExact,(unsigned)entranceExact);
    const bool multiOk=sectorOk&&catalogOk&&sector2Ok&&sector3Ok&&entranceExact;
    Serial.printf("[RES60P61] MULTIMAP-%s catalog=%u sector2=%u sector3=%u entranceExact=%u\n",
        multiOk?"PASS":"FAIL",(unsigned)catalogOk,(unsigned)sector2Ok,(unsigned)sector3Ok,(unsigned)entranceExact);
    const bool wideOk=multiOk&&sector7Ok;
    Serial.printf("[RES60P62] WIDE-MULTIMAP-%s catalog=%u sector2=%u sector3=%u sector7=%u entranceExact=%u\n",
        wideOk?"PASS":"FAIL",(unsigned)catalogOk,(unsigned)sector2Ok,(unsigned)sector3Ok,(unsigned)sector7Ok,(unsigned)entranceExact);
    const bool numberedOk=wideOk&&sector4Ok&&sector5Ok&&sector6Ok;
    Serial.printf("[RES60P63] NUMBERED-MULTIMAP-%s sector4=%u sector5=%u sector6=%u prior=%u entranceExact=%u\n",
        numberedOk?"PASS":"FAIL",(unsigned)sector4Ok,(unsigned)sector5Ok,(unsigned)sector6Ok,(unsigned)wideOk,(unsigned)entranceExact);
    const bool lateOk=numberedOk&&destroyedOk&&reactorOk;
    Serial.printf("[RES60P64] LATE-MULTIMAP-%s destroyed=%u reactor=%u prior=%u entranceExact=%u\n",
        lateOk?"PASS":"FAIL",(unsigned)destroyedOk,(unsigned)reactorOk,(unsigned)numberedOk,(unsigned)entranceExact);
    const bool allOk=junctionCoverageOk&&lateOk&&itemsOk&&endgameOk;
    Serial.printf("[RES60P65] ALL-MAPS-%s items=%u endgame=%u prior=%u entranceExact=%u\n",
        allOk?"PASS":"FAIL",(unsigned)itemsOk,(unsigned)endgameOk,
        (unsigned)(junctionCoverageOk&&lateOk),(unsigned)entranceExact);
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
    const bool tileSweepOk=allOk&&tileRasterOk&&entranceExact;
    Serial.printf("[RES60P67] TILE-SWEEP-%s maps=%u/4 prior=%u entranceExact=%u\n",
        tileSweepOk?"PASS":"FAIL",tileMaps,(unsigned)allOk,(unsigned)entranceExact);
    Serial.printf("[RES60P68] PARENT-SWEEP-%s parents=%u/16 maps=%u/4 prior=%u entranceExact=%u\n",
        tileSweepOk?"PASS":"FAIL",provedParents,tileMaps,(unsigned)allOk,(unsigned)entranceExact);
    const bool dynamicOk=allOk&&entranceExact&&dynamicPass>0U&&dynamicFail==0U&&
        dynamicPass+dynamicSkip==4U;
    Serial.printf("[RES60P70] DYNAMIC-SWEEP-%s maps=%u/4 skipped=%u failed=%u staticParents=%u/16 prior=%u entranceExact=%u\n",
        dynamicOk?"PASS":"FAIL",dynamicPass,dynamicSkip,dynamicFail,provedParents,
        (unsigned)allOk,(unsigned)entranceExact);
    return tileSweepOk&&dynamicOk;
#else
    return allOk;
#endif
#else
    return ok;
#endif
}
#endif

#if DOOMRPG_RES60_P6_MENU
bool PlatformVideo_showRes60MainMenu(int8_t selected) {
    if (framebuffer == nullptr || kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES) {
        Serial.println("[RES60P6] FAIL CLOSED stage=framebuffer");
        return false;
    }
    EspRes60MenuReport report{};
    const uint32_t started = micros();
    if (!EspRes60Menu_render(framebuffer, kFramebufferBytes, selected, &report)) {
        Serial.println("[RES60P6] FAIL CLOSED stage=menu-PAK-or-skin");
        return false;
    }
    Serial.printf("[RES60P6] MENU source=PAK bg=c.bmp/%ux%u logo=j.bmp/%ux%u cards=4 selected=%d native=192x144 titleFNV=%08lx fnv=%08lx reads=%lu rasterUs=%lu gameplay=NOT_STARTED\n",
       (unsigned)report.title.backgroundWidth, (unsigned)report.title.backgroundHeight,
       (unsigned)report.title.logoWidth, (unsigned)report.title.logoHeight,
       (int)selected, (unsigned long)report.title.frameFNV,
       (unsigned long)report.finalFNV, (unsigned long)report.title.packReads,
       (unsigned long)(micros()-started));
    if (!PlatformVideo_present()) {
        Serial.println("[RES60P6] FAIL CLOSED stage=LCD_PRESENT");
        return false;
    }
    Serial.printf("[RES60P6] FRAME totalUs=%lu heap8=%u largest8=%u minHeap8=%u pak=closed audio=NOT_STARTED\n",
       (unsigned long)(micros()-started),
       (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
       (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
       (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
    return true;
}
bool PlatformVideo_updateRes60MenuArmed(int8_t previous, int8_t selected) {
    if (framebuffer == nullptr || kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES ||
        !EspRes60Menu_repaintSelection(framebuffer, kFramebufferBytes,
                                      previous, selected))
        return false;
    const uint32_t fnv = EspRes60Layout_fnv(framebuffer, kFramebufferBytes);
    if (!PlatformVideo_present()) {
        (void)EspRes60Menu_repaintSelection(framebuffer, kFramebufferBytes,
                                            selected, previous);
        return false;
    }
    Serial.printf("[RES60P6] SELECT before=%d after=%d fnv=%08lx pak=closed\n",
       (int)previous, (int)selected, (unsigned long)fnv);
    return true;
}
#endif

#if DOOMRPG_RES60_P5_TITLE
bool PlatformVideo_showRes60TitlePreview() {
    if (framebuffer == nullptr || kFramebufferBytes != ESP_RES60_FRAMEBUFFER_BYTES) {
        Serial.println("[RES60P5] FAIL CLOSED stage=framebuffer");
        return false;
    }
    EspRes60TitlePreviewReport report{};
    const uint32_t started = micros();
    if (!EspRes60TitlePreview_render(framebuffer, kFramebufferBytes, &report)) {
        Serial.println("[RES60P5] FAIL CLOSED stage=original-PAK-title");
        return false;
    }
    Serial.printf("[RES60P5] TITLE source=PAK bg=c.bmp/%ux%u logo=j.bmp/%ux%u native=192x144 fnv=%08lx reads=%lu bytes=%lu pixels=%lu rasterUs=%lu gameplay=NOT_STARTED\n",
        (unsigned)report.backgroundWidth, (unsigned)report.backgroundHeight,
        (unsigned)report.logoWidth, (unsigned)report.logoHeight,
        (unsigned long)report.frameFNV, (unsigned long)report.packReads,
        (unsigned long)report.bytesRead, (unsigned long)report.pixelsWritten,
        (unsigned long)(micros()-started));
    if (!PlatformVideo_present()) {
        Serial.println("[RES60P5] FAIL CLOSED stage=present");
        return false;
    }
    Serial.printf("[RES60P5] FRAME totalUs=%lu heap8=%u largest8=%u minHeap8=%u pak=closed audio=NOT_STARTED\n",
        (unsigned long)(micros()-started),
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT));
    return true;
}
#endif
