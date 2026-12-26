#include "platform_video.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lcd.h"
#endif

#include <Arduino.h>
#include <TFT_eSPI.h>

#include <algorithm>

#include "platform_video_config.h"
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
#if DOOMRPG_PERF_LCD_REGION_P2 && !DOOMRPG_ESP32_SCREEN_DIAGNOSTICS && !DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
#define LCDREG2_ACTIVE 1
#include "esp_lcd_region_exact.h"
#include <esp_heap_caps.h>
#else
#define LCDREG2_ACTIVE 0
#endif
#if LCDREG2_ACTIVE && DOOMRPG_PERF_LCD_REGION_P1
#error "P1 observation and P2 exact transport must not run together"
#endif
#if DOOMRPG_PERF_LCD_REGION_P1
#include "esp_lcd_region_audit.h"
#include <esp_heap_caps.h>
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
    static_cast<size_t>(DOOMRPG_LOGICAL_WIDTH) * DOOMRPG_LOGICAL_HEIGHT;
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
        x >= DOOMRPG_LOGICAL_WIDTH || y >= DOOMRPG_LOGICAL_HEIGHT) {
        return;
    }
    framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x] = color;
}

void fillRect(int x, int y, int width, int height, uint16_t color) {
    if (framebuffer == nullptr || width <= 0 || height <= 0) {
        return;
    }

    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(DOOMRPG_LOGICAL_WIDTH, x + width);
    const int y1 = std::min(DOOMRPG_LOGICAL_HEIGHT, y + height);

    for (int row = y0; row < y1; ++row) {
        std::fill(framebuffer + row * DOOMRPG_LOGICAL_WIDTH + x0,
                  framebuffer + row * DOOMRPG_LOGICAL_WIDTH + x1, color);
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

    if (framebuffer == nullptr) {
        framebuffer = static_cast<uint16_t*>(calloc(kPixelCount, sizeof(uint16_t)));
        if (framebuffer == nullptr) {
            Serial.printf("[VIDEO] Unable to allocate %u-byte framebuffer\n",
                          static_cast<unsigned int>(kFramebufferBytes));
            return false;
        }
    }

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

    Serial.printf("[VIDEO] Logical framebuffer %dx%d RGB565, %u bytes\n",
                  DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
                  static_cast<unsigned int>(kFramebufferBytes));
    Serial.printf("[VIDEO] Physical output %dx%d, integer scale %dx\n",
                  DOOMRPG_PHYSICAL_WIDTH, DOOMRPG_PHYSICAL_HEIGHT,
                  DOOMRPG_INTEGER_SCALE);
#if DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION
    Serial.println("[VIDEO] CYD display profile alternate-panel inversion=off gamma=ILI9341-driver-E0E1-trial BGR=unchanged resampling=nearest framebuffer=untouched");
#else
    Serial.println("[VIDEO] CYD display profile classic inversion=on gamma=classic-E0-driver-E1-trial BGR=unchanged resampling=nearest framebuffer=untouched");
#endif
#if DOOMRPG_ESP32_TOUCH_HITBOX_OVERLAY
    Serial.println("[HITBOX] Physical overlay enabled; framebuffer hashes remain untouched");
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

    uint16_t outputRow[DOOMRPG_PHYSICAL_WIDTH];
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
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
    P7LcdSample lcd;
    const bool sampleLcd = EspPerfDualcore_lcdBegin(lcd);
    if (sampleLcd) lcd.last=micros();
    if (receipt) *receipt = ESP_WORLD_SCANOUT_INDETERMINATE;
    platformDisplay->startWrite();
#if LCDREG2_ACTIVE
    platformDisplay->setAddrWindow(0, 0, DOOMRPG_PHYSICAL_WIDTH,
        LcdRegionPool::runEnd(region2Plan.skip,0)*DOOMRPG_INTEGER_SCALE);
#else
    platformDisplay->setAddrWindow(0, 0, DOOMRPG_PHYSICAL_WIDTH,
                                   DOOMRPG_PHYSICAL_HEIGHT);
#endif
    if (sampleLcd) p7LcdMark(lcd,P7LcdStage::Setup,micros());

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
    if (sampleLcd) {
        p7LcdMark(lcd,P7LcdStage::Close,micros());
        EspPerfDualcore_lcdEnd(lcd);
    }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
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
    DRPG_LOGT("[VIDEO] Present 160x120 -> 320x240 exact 2x raw RGB565: %lu us\n",
              micros() - started);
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
}
