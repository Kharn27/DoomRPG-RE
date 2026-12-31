#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* DoomRPG.h declares the historical boolean enum: include it before
 * ESP-IDF headers introduce the stdbool true/false macros. */
#include "esp_native_texture.h"
#include "DoomRPG.h"
#include "DoomCanvas.h"
#include "esp_native_root_state.h"

#include <esp_timer.h>

#include "esp_asset_pack.h"
#include "esp_audio_loading_route.h" /* LOAD-L0: no transport or I/O */
#include "esp_audio_entrance_music.h" /* LOAD-L1: stop old playback BEFORE loader */
#include "esp_map_catalog.h"
#include "esp_main_menu_skin.h"
#include "esp_native_gameplay_hub_theme.h"
#include "esp_native_gameplay_hub_touch_ui.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_player_fresh_map_state.h"
#include "esp_native_gameplay_transition.h"
#include "esp_native_indexed_bmp.h"
#include "esp_native_font_sd.h"
#include "esp_native_font_tint.h"
#include "esp_uac_font_theme.h"
#include "esp_native_loading_progress_scale.h"
#include "esp_loading_art.h"
#include "esp_native_transition_presentation.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_end_mission.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_map_runtime.h"
#endif
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"

#if DOOMRPG_LOGICAL_WIDTH != 160 || DOOMRPG_LOGICAL_HEIGHT != 120
#error "Transition presentation is defined for the 160x120 logical framebuffer"
#endif

#define TRANSITION_STAR_NAME "c.bmp"
/* Paired industrial plates, vertically balanced around the starfield center. */
#define TRANSITION_LOADING_CARD_LEFT 16
#define TRANSITION_LOADING_CARD_TOP 26
#define TRANSITION_LOADING_CARD_RIGHT 143
#define TRANSITION_LOADING_CARD_BOTTOM 69
#define TRANSITION_PROGRESS_LEFT 16
#define TRANSITION_PROGRESS_TOP 82
#define TRANSITION_PROGRESS_WIDTH 128
#define TRANSITION_PROGRESS_HEIGHT 18
#define TRANSITION_PROGRESS_STEP 5U
/* a.bmp: 144x72, 16 ASCII columns of 9x12 pixels. Retain ONLY the
 * seven LOADING glyphs in 4-bpp form for the duration of the loader.
 * Progress callbacks may run while physical SD is occupied by the PAK. */
#define LOADING_TITLE_TEXT "LOADING"
#define LOADING_TITLE_GLYPHS 7U
#define LOADING_TITLE_SOURCE_W 9U
#define LOADING_TITLE_SOURCE_H 12U
#define LOADING_TITLE_ROW_BYTES 5U
#define LOADING_TITLE_PAINT_W 12
#define LOADING_TITLE_PAINT_H 14
#define LOADING_TITLE_ADVANCE 12
#define LOADING_TITLE_TOP 32
#define LOADING_TITLE_INK_BYTES (LOADING_TITLE_GLYPHS * LOADING_TITLE_SOURCE_H * LOADING_TITLE_ROW_BYTES)

#define COLOR_BLACK      ESP_HUB_COLOR_BLACK
#define COLOR_BG         ESP_HUB_COLOR_BG
#define COLOR_PANEL      ESP_HUB_COLOR_PANEL
#define COLOR_PANEL_ALT  ESP_HUB_COLOR_PANEL_ALT
#define COLOR_STEEL_DARK ESP_HUB_COLOR_STEEL_DARK
#define COLOR_STEEL      ESP_HUB_COLOR_STEEL
#define COLOR_IVORY      ESP_HUB_COLOR_IVORY
#define COLOR_AMBER_DIM  ESP_HUB_COLOR_AMBER_DIM
#define COLOR_AMBER      ESP_HUB_COLOR_AMBER
#define COLOR_GREEN      ESP_HUB_COLOR_GREEN

typedef struct EspNativeLoadingTitleFont_s {
    uint8_t ink[LOADING_TITLE_INK_BYTES]; /* 420 B, two palette indices/byte */
    uint16_t palette[16];                 /* 32 B, neutral fallback */
    uint16_t authoredPalette[16];          /* only the current theme */
    uint8_t authoredTheme;                 /* theme+1, 0=dynamic fallback */
    uint8_t ready;
    uint8_t neutral;
    uint8_t fromSd;
} EspNativeLoadingTitleFont;

typedef struct EspNativeTransitionPresentationState_s {
    uint32_t loadingStartMs;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    uint32_t statsSampleMs;
    uint8_t statsSampleValid;
#endif
    uint32_t frames;
    uint8_t targetMapId;
    uint8_t lastPercent;
    uint8_t lastPhase;
    uint8_t loadingActive;
    uint8_t flashDeferred;
    uint8_t backgroundSd; /* pin the first-frame wallpaper source */
    EspNativeLoadingTitleFont titleFont;
    uint16_t* artStrip; /* owned only until loading teardown */
    /* LOAD-L0: static timing witnesses only, no playback or ring ownership. */
    uint8_t audioRoute;
    uint32_t audioLastPresentMs;
    uint32_t audioMaxPresentGapMs;
    uint32_t audioProgressCalls;
    uint32_t audioCheckpoints;
    uint32_t audioPakClosedCheckpoints;
    uint32_t audioLastFlashCallbackMs;
    uint32_t audioMaxFlashCallbackGapMs;
} EspNativeTransitionPresentationState;

typedef struct EspNativeTransitionPaintScratch_s {
    EspNativeIndexedBmp star;
    EspNativeIndexedBmpStats stats;
} EspNativeTransitionPaintScratch;

static EspNativeTransitionPresentationState presentation;

static void clearPresentation(void) {
    EspLoadingArt_release(presentation.artStrip);
    memset(&presentation, 0, sizeof(presentation));
}


/* This module is itself the full-frame presentation owner. Bypass the native public
 * gameplay compositor facade so loading/stats frames cannot acquire a stale
 * top-bar feedback or viewport flash while they are on screen. */
int Esp32PlatformVideo_presentBase(void);

static uint32_t nowMs(void) {
    return (uint32_t)(esp_timer_get_time() / 1000LL);
}

/* The 16KiB 8-bit playback ring stores 743 ms at 22050 Hz, but only the
 * actual SD-owner pump may replenish it. UI and flash progress events alone
 * are NOT proof of safe producer time. They are latency witnesses only. */
#define LOAD_AUDIO_L0_RING_MS 743U

static void loadAudioL0_report(const char* boundary) {
    uint32_t lastGap;
    uint32_t maxVisibleGap;
    if (!presentation.loadingActive) return;
    lastGap = nowMs() - presentation.audioLastPresentMs;
    maxVisibleGap = presentation.audioMaxPresentGapMs;
    if (lastGap > maxVisibleGap) maxVisibleGap = lastGap;
    printf("[LOADAUDIO-L0] BUDGET map=%u route=%s boundary=%s "
           "elapsedMs=%u frames=%u maxVisibleGapMs=%u ringBudgetMs=%u "
           "flashCallbacks=%u maxFlashCallbackGapMs=%u "
           "checkpoints=%u pakClosedCheckpoints=%u playback=deferred "
           "owner=main-task/no-concurrent-SD\n",
           (unsigned)presentation.targetMapId,
           EspAudioLoadingRoute_trackName(
               (EspAudioLoadingTrack)presentation.audioRoute),
           boundary != NULL ? boundary : "unknown",
           (unsigned)(nowMs() - presentation.loadingStartMs),
           (unsigned)presentation.frames, (unsigned)maxVisibleGap,
           (unsigned)LOAD_AUDIO_L0_RING_MS,
           (unsigned)presentation.audioProgressCalls,
           (unsigned)presentation.audioMaxFlashCallbackGapMs,
           (unsigned)presentation.audioCheckpoints,
           (unsigned)presentation.audioPakClosedCheckpoints);
}

static int framebufferReady(void) {
    return Esp32PlatformVideo_framebuffer() != NULL &&
           Esp32PlatformVideo_framebufferSizeBytes() ==
               (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                   sizeof(uint16_t);
}

static uint16_t* framebuffer(void) {
    return (uint16_t*)Esp32PlatformVideo_framebuffer();
}


static void pixel(int x, int y, uint16_t color) {
    uint16_t* fb = framebuffer();
    if (fb == NULL || x < 0 || x >= DOOMRPG_LOGICAL_WIDTH ||
        y < 0 || y >= DOOMRPG_LOGICAL_HEIGHT) {
        return;
    }
    fb[(uint32_t)y * DOOMRPG_LOGICAL_WIDTH + (uint32_t)x] = color;
}

static void fillRect(int left, int top, int right, int bottom, uint16_t color) {
    int x;
    int y;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= DOOMRPG_LOGICAL_WIDTH) right = DOOMRPG_LOGICAL_WIDTH - 1;
    if (bottom >= DOOMRPG_LOGICAL_HEIGHT) bottom = DOOMRPG_LOGICAL_HEIGHT - 1;
    if (right < left || bottom < top) return;
    for (y = top; y <= bottom; ++y) {
        for (x = left; x <= right; ++x) {
            pixel(x, y, color);
        }
    }
}

static void rect(int left, int top, int right, int bottom, uint16_t color) {
    int x;
    int y;
    for (x = left; x <= right; ++x) {
        pixel(x, top, color);
        pixel(x, bottom, color);
    }
    for (y = top + 1; y < bottom; ++y) {
        pixel(left, y, color);
        pixel(right, y, color);
    }
}

static uint32_t frameFNV(void) {
    const uint8_t* data = (const uint8_t*)Esp32PlatformVideo_framebuffer();
    size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    uint32_t hash = 2166136261U;
    size_t i;
    if (data == NULL) return 0U;
    for (i = 0U; i < bytes; ++i) {
        hash ^= data[i];
        hash *= 16777619U;
    }
    return hash;
}

static void formatMapLabel(uint8_t mapId, char* out, size_t capacity) {
    const char* resource;
    size_t i = 0U;
    if (out == NULL || capacity == 0U) return;
    out[0] = '\0';
    if (mapId == ESP_MAP_ID_INTRO) {
        snprintf(out, capacity, "ENTRANCE");
        return;
    }
    if (mapId == ESP_MAP_ID_JUNCTION) {
        snprintf(out, capacity, "JUNCTION");
        return;
    }
    if (mapId >= 2U && mapId <= 8U) {
        snprintf(out, capacity, "SECTOR %u", (unsigned int)(mapId - 1U));
        return;
    }
    if (mapId == 10U) {
        snprintf(out, capacity, "JUNCTION RUINS");
        return;
    }
    resource = EspMapCatalog_nameForId(mapId);
    if (resource == NULL) {
        snprintf(out, capacity, "MAP %u", (unsigned int)mapId);
        return;
    }
    while (*resource == '/' || *resource == '\\') ++resource;
    while (*resource != '\0' && *resource != '.' && i + 1U < capacity) {
        char c = *resource++;
        if (c >= 'a' && c <= 'z') c = (char)(c - ('a' - 'A'));
        out[i++] = c;
    }
    out[i] = '\0';
}

static int miniRows(char c, uint8_t rows[5]) {
    static const uint8_t digits[10][5] = {
        {7U,5U,5U,5U,7U}, {2U,6U,2U,2U,7U},
        {7U,1U,7U,4U,7U}, {7U,1U,7U,1U,7U},
        {5U,5U,7U,1U,1U}, {7U,4U,7U,1U,7U},
        {7U,4U,7U,5U,7U}, {7U,1U,2U,2U,2U},
        {7U,5U,7U,5U,7U}, {7U,5U,7U,1U,7U}
    };
    static const uint8_t letters[26][5] = {
        {2U,5U,7U,5U,5U}, {6U,5U,6U,5U,6U},
        {7U,4U,4U,4U,7U}, {6U,5U,5U,5U,6U},
        {7U,4U,6U,4U,7U}, {7U,4U,6U,4U,4U},
        {7U,4U,5U,5U,7U}, {5U,5U,7U,5U,5U},
        {7U,2U,2U,2U,7U}, {1U,1U,1U,5U,7U},
        {5U,5U,6U,5U,5U}, {4U,4U,4U,4U,7U},
        {5U,7U,7U,5U,5U}, {5U,7U,7U,7U,5U},
        {7U,5U,5U,5U,7U}, {6U,5U,6U,4U,4U},
        {7U,5U,5U,7U,1U}, {6U,5U,6U,5U,5U},
        {7U,4U,7U,1U,7U}, {7U,2U,2U,2U,2U},
        {5U,5U,5U,5U,7U}, {5U,5U,5U,5U,2U},
        {5U,5U,7U,7U,5U}, {5U,5U,2U,5U,5U},
        {5U,5U,2U,2U,2U}, {7U,1U,2U,4U,7U}
    };
    static const uint8_t slash[5] = {1U,1U,2U,4U,4U};
    static const uint8_t colon[5] = {0U,2U,0U,2U,0U};
    static const uint8_t plus[5] = {0U,2U,7U,2U,0U};
    static const uint8_t dash[5] = {0U,0U,7U,0U,0U};
    const uint8_t* source;
    if (c >= '0' && c <= '9') source = digits[c - '0'];
    else if (c >= 'A' && c <= 'Z') source = letters[c - 'A'];
    else if (c == '/') source = slash;
    else if (c == ':') source = colon;
    else if (c == '+') source = plus;
    else if (c == '-') source = dash;
    else return 0;
    memcpy(rows, source, 5U);
    return 1;
}

static int miniTextWidth(const char* text, int scale) {
    int count = 0;
    if (text == NULL || scale <= 0) return 0;
    while (*text++ != '\0') ++count;
    return count == 0 ? 0 : count * (3 * scale) + (count - 1) * scale;
}

static void drawMiniTextAt(const char* text,
                           int x,
                           int top,
                           int scale,
                           uint16_t color,
                           int idleGradient) {
    if (text == NULL || scale <= 0) return;
    while (*text != '\0') {
        uint8_t rows[5];
        int row;
        if (miniRows(*text, rows)) {
            for (row = 0; row < 5; ++row) {
                int column;
                for (column = 0; column < 3; ++column) {
                    if ((rows[row] & (uint8_t)(1U << (2 - column))) != 0U) {
                        /* Only the original glyph mask is recolored.
                         * One tone per source row; the 2x blocks never shift. */
                        const uint16_t tone = idleGradient
                            ? EspMainMenuSkin_letterTone(row, 5) : color;
                        fillRect(x + column * scale,
                                 top + row * scale,
                                 x + column * scale + scale - 1,
                                 top + row * scale + scale - 1,
                                 tone);
                    }
                }
            }
        }
        x += 4 * scale;
        ++text;
    }
}

static void drawMiniTextCentered(const char* text,
                                 int centerX,
                                 int top,
                                 int scale,
                                 uint16_t color) {
    drawMiniTextAt(text, centerX - miniTextWidth(text, scale) / 2,
                   top, scale, color, 0);
}

/* P3: reuse the process-owned a.bmp atlas, exactly HELP's 9x12 cells
 * and 7px advance. Read-only sampling avoids changing Canvas color/clip
 * or texture modulation while transitioning away from a live session. */
static int loadingDoomWidth(const char* text) {
    const int n = (int)strlen(text);
    return n ? n * 7 + 2 : 0;
}

static int paintLoadingDoomLine(const EspNativeTexture* font,
                                const char* text, int top, int themed,
                                const uint16_t* authoredPalette) {
    const int width = loadingDoomWidth(text);
    const int left = 80 - width / 2;
    int x, y;
    const unsigned char* ch;
    if (!font || !font->indexed || font->indexedBitsPerPixel != 4 ||
        font->width != 144 || font->height != 72 || font->pitch != 72 ||
        !font->indexedPixels || !font->palette ||
        font->paletteSize < 2 || font->paletteSize > 16 ||
        !font->hasColorKey || font->colorKey != 0xf81fU ||
        width <= 0 || left < 27 || left + width > 133 ||
        top < 38 || top + 12 > 77) return 0;
    for (ch = (const unsigned char*)text; *ch; ++ch)
        if (*ch < 32U || *ch > 126U) return 0;
    /* Validate all palette indices before writing any glyphs. */
    for (ch = (const unsigned char*)text; *ch; ++ch) {
        if (*ch == ' ') continue;
        const unsigned cell = *ch - 33U;
        for (y = 0; y < 12; ++y) {
            const uint8_t* row = font->indexedPixels +
                ((cell >> 4U) * 12U + (unsigned)y) * 72U;
            for (x = 0; x < 9; ++x) {
                const unsigned sx = (cell & 15U) * 9U + (unsigned)x;
                const unsigned index = (sx & 1U) ? row[sx/2U] & 15U :
                                                      row[sx/2U] >> 4U;
                if (index >= (unsigned)font->paletteSize) return 0;
            }
        }
    }
    for (ch = (const unsigned char*)text; *ch; ++ch) {
        if (*ch == ' ') continue;
        const unsigned cell = *ch - 33U;
        const int dx = left + (int)(ch - (const unsigned char*)text) * 7;
        for (y = 0; y < 12; ++y) {
            const uint8_t* row = font->indexedPixels +
                ((cell >> 4U) * 12U + (unsigned)y) * 72U;
            /* Same 3 bands and theme stops as helpDrawThemedPageTitle. */
            const uint16_t tone = themed ?
                EspMainMenuSkin_letterTone((y / 4) * 3 + 1, 9) : 0xffffU;
            const uint8_t red = (uint8_t)(((tone >> 11U) & 31U) * 255U / 31U);
            const uint8_t green = (uint8_t)(((tone >> 5U) & 63U) * 255U / 63U);
            const uint8_t blue = (uint8_t)((tone & 31U) * 255U / 31U);
            for (x = 0; x < 9; ++x) {
                const unsigned sx = (cell & 15U) * 9U + (unsigned)x;
                const unsigned index = (sx & 1U) ? row[sx/2U] & 15U :
                                                      row[sx/2U] >> 4U;
                const EspNativeImageColor c = font->palette[index];
                const uint16_t src = (uint16_t)(((c.r >> 3U) << 11U) |
                                               ((c.g >> 2U) << 5U) | (c.b >> 3U));
                if (src == font->colorKey) continue;
                /* Neutral SD atlas uses HELP's modulation/lift; a colored
                 * original PAK atlas is remapped to the requested ink hue. */
                const uint16_t ink = themed && authoredPalette ? authoredPalette[index] :
                    EspUacFontTheme_isGrayRgb565(src) ?
                    EspNativeFontTint_apply(src, red, green, blue, font->sdFont) :
                    EspUacFontTheme_tintColor(src, tone);
                pixel(dx + x, top + y, ink);
            }
        }
    }
    return 1;
}

static void paintLoadingArtText(const char* target) {
    const EspNativeRootOwners_t* owners = EspNativeRootOwners_live();
    const EspNativeTexture* font = owners && owners->doomCanvas ?
        owners->doomCanvas->imgFont.imgBitmap : NULL;
    const EspNativeLoadingTitleFont* cache = &presentation.titleFont;
    const uint16_t* authored = NULL;
    /* The resident neutral atlas must be the same SD source/palette as the
     * verified reference. Never substitute authored colors on the neutral
     * destination label or on a PAK/other atlas. */
    if (font && font->sdFont == ESP_NATIVE_FONT_SD_STANDARD &&
        font->palette && font->paletteSize == 16 &&
        cache->authoredTheme == EspMainMenuSkin_getTheme() + 1U) {
        unsigned i;
        for (i = 1U; i < 16U; ++i) {
            const EspNativeImageColor c = font->palette[i];
            const uint16_t rgb = (uint16_t)(((c.r >> 3U) << 11U) |
                                          ((c.g >> 2U) << 5U) | (c.b >> 3U));
            if (rgb != cache->palette[i]) break;
        }
        if (i == 16U) authored = cache->authoredPalette;
    }
    const int enteringDoom = paintLoadingDoomLine(font, "ENTERING", 42, 1, authored);
    const int targetDoom = paintLoadingDoomLine(font, target, 57, 0, NULL);
    if (!enteringDoom)
        drawMiniTextCentered("ENTERING", 80, 42, 2,
                             EspMainMenuSkin_letterTone(4, 9));
    if (!targetDoom) {
        const int scale = miniTextWidth(target, 2) <= 106 ? 2 : 1;
        drawMiniTextCentered(target, 80, scale == 2 ? 58 : 60,
                             scale, COLOR_IVORY);
    }
    printf("[LOADART] TEXT font=a.bmp entering=%s target=%s targetWidth=%d theme=%u advance=7 height=12 palette=%s\n",
           enteringDoom ? "doom" : "mini", targetDoom ? "doom" : "mini",
           targetDoom ? loadingDoomWidth(target) :
               miniTextWidth(target, miniTextWidth(target, 2) <= 106 ? 2 : 1),
           (unsigned)EspMainMenuSkin_getTheme(), authored ? "authored" : "dynamic-fallback");
}

/* No PAK/SD reads while painting progress: seven original 9x12 glyphs,
 * cached as palette indices (420 B) once. A verified authored palette
 * wins; if absent, the CURRENT theme uses the existing UAC tint policy. */
static void drawLoadingTitle(void) {
    const EspNativeLoadingTitleFont* font = &presentation.titleFont;
    const char* title = LOADING_TITLE_TEXT;
    const int left = (DOOMRPG_LOGICAL_WIDTH -
                      (int)(LOADING_TITLE_GLYPHS * LOADING_TITLE_ADVANCE)) / 2;
    int y;
    if (!font->ready) {
        /* A malformed/missing font cannot prevent the map from loading. */
        drawMiniTextAt(title, 80 - miniTextWidth(title, 2) / 2,
                       34, 2, 0U, 1);
        return;
    }
    const int authored = font->authoredTheme == EspMainMenuSkin_getTheme() + 1U;
    for (y = 0; y < LOADING_TITLE_PAINT_H; ++y) {
        const int sourceY = y * (int)LOADING_TITLE_SOURCE_H /
                            LOADING_TITLE_PAINT_H;
        const uint16_t tone = EspUacFontTheme_verticalTone(
            EspMainMenuSkin_letterTone(0, 9),
            EspMainMenuSkin_letterTone(4, 9),
            EspMainMenuSkin_letterTone(8, 9),
            y, LOADING_TITLE_PAINT_H);
        const uint8_t red = (uint8_t)(((tone >> 11U) & 31U) * 255U / 31U);
        const uint8_t green = (uint8_t)(((tone >> 5U) & 63U) * 255U / 63U);
        const uint8_t blue = (uint8_t)((tone & 31U) * 255U / 31U);
        uint16_t tinted[16];
        unsigned g;
        for (g = 0U; g < 16U; ++g) {
            tinted[g] = authored ?
                font->authoredPalette[g] : font->neutral ?
                EspNativeFontTint_apply(font->palette[g], red, green, blue,
                                        font->fromSd) :
                EspUacFontTheme_tintColor(font->palette[g], tone);
        }
        for (g = 0U; g < LOADING_TITLE_GLYPHS; ++g) {
            int x;
            const uint8_t* ink =
                &font->ink[(g * LOADING_TITLE_SOURCE_H +
                            (unsigned)sourceY) * LOADING_TITLE_ROW_BYTES];
            for (x = 0; x < LOADING_TITLE_PAINT_W; ++x) {
                const unsigned sampleX =
                    (unsigned)(x * (int)LOADING_TITLE_SOURCE_W /
                               LOADING_TITLE_PAINT_W);
                const uint8_t packed = ink[sampleX / 2U];
                const unsigned index = (sampleX & 1U) ?
                                       (packed & 15U) : (packed >> 4U);
                if (index != 0U)
                    pixel(left + (int)g * LOADING_TITLE_ADVANCE + x,
                          LOADING_TITLE_TOP + y, tinted[index]);
            }
        }
    }
}

/* Prepare from a validated indexed font while a compatible PAK or SD lease
 * exists. Never retain BMP metadata, File handles, full decoded images or
 * allocated scratch; on any error leave the original mini-title fallback. */
static int cacheLoadingFont(EspNativeIndexedBmp* bmp,
                            EspNativeIndexedBmpStats* stats) {
    EspNativeLoadingTitleFont* cache = &presentation.titleFont;
    const char* title = LOADING_TITLE_TEXT;
    unsigned g;
    if (bmp == NULL || bmp->width != 144U || bmp->height != 72U ||
        bmp->bitsPerPixel != 4U || bmp->paletteCount < 2U ||
        bmp->paletteCount > 16U || bmp->paletteRgb565[0] != 0xf81fU)
        return 0;
    memset(cache, 0, sizeof(*cache));
    for (g = 0U; g < LOADING_TITLE_GLYPHS; ++g) {
        const unsigned ascii = (unsigned)(uint8_t)title[g];
        const unsigned cell = ascii - 33U;
        uint16_t glyph[LOADING_TITLE_SOURCE_W * LOADING_TITLE_SOURCE_H];
        unsigned y;
        if (ascii < 33U || ascii > 126U) return 0;
        for (y = 0U; y < LOADING_TITLE_SOURCE_W * LOADING_TITLE_SOURCE_H; ++y)
            glyph[y] = 0xf81fU;
        if (EspNativeIndexedBmp_blit(
                bmp, glyph, LOADING_TITLE_SOURCE_W,
                LOADING_TITLE_SOURCE_H,
                (uint16_t)((cell & 15U) * LOADING_TITLE_SOURCE_W),
                (uint16_t)((cell >> 4U) * LOADING_TITLE_SOURCE_H),
                LOADING_TITLE_SOURCE_W, LOADING_TITLE_SOURCE_H,
                0, 0, 1U, stats) != ESP_NATIVE_INDEXED_BMP_OK)
            return 0;
        for (y = 0U; y < LOADING_TITLE_SOURCE_H; ++y) {
            unsigned x;
            for (x = 0U; x < LOADING_TITLE_SOURCE_W; ++x) {
                const uint16_t color = glyph[y * LOADING_TITLE_SOURCE_W + x];
                uint8_t index = 0U;
                if (color != 0xf81fU) {
                    unsigned p;
                    for (p = 1U; p < bmp->paletteCount; ++p) {
                        if (bmp->paletteRgb565[p] == color) {
                            index = (uint8_t)p;
                            break;
                        }
                    }
                    if (index == 0U) return 0;
                }
                {
                    uint8_t* packed = &cache->ink[
                        (g * LOADING_TITLE_SOURCE_H + y) *
                        LOADING_TITLE_ROW_BYTES + x / 2U];
                    if ((x & 1U) == 0U)
                        *packed = (uint8_t)((*packed & 0x0fU) | (index << 4U));
                    else
                        *packed = (uint8_t)((*packed & 0xf0U) | index);
                }
            }
        }
    }
    cache->neutral = bmp->paletteCount == 16U ? 1U : 0U;
    cache->fromSd = bmp->sdFontSource != 0U ? 1U : 0U;
    for (g = 1U; g < 16U; ++g) {
        const uint16_t color = g < bmp->paletteCount ?
                               bmp->paletteRgb565[g] : 0U;
        cache->palette[g] = color;
        if (!EspUacFontTheme_isGrayRgb565(color)) cache->neutral = 0U;
    }
    {
        const uint8_t theme = EspMainMenuSkin_getTheme();
        if (EspNativeIndexedBmp_loadThemePalette(theme, bmp,
                                               cache->authoredPalette, stats))
            cache->authoredTheme = (uint8_t)(theme + 1U);
    }
    cache->ready = 1U;
    return 1;
}

/* Optional SD override FIRST, before opening the physical PAK. This permits
 * the user's neutral a.bmp on the SD to drive the first loading frame too.
 * All seven glyphs are captured and the SD handle is closed before PAK use. */
static void prepareLoadingFontSd(void) {
    EspNativeIndexedBmp bmp;
    EspNativeIndexedBmpStats stats;
    memset(&bmp, 0, sizeof(bmp));
    memset(&stats, 0, sizeof(stats));
    if (!EspAssetPack_isOpen() &&
        EspNativeIndexedBmp_openSdFontStandalone(
            "a.bmp", &bmp, &stats) == ESP_NATIVE_INDEXED_BMP_OK) {
        if (!cacheLoadingFont(&bmp, &stats) && bmp.sdFontSource != 0U)
            EspNativeFontSd_reject(bmp.sdFontSource);
    }
    EspNativeFontSd_suspend();
    if (presentation.titleFont.ready) {
        printf("[LOADFONT] READY name=a.bmp backing=SD glyphs=7 inkBytes=%u reads=%u bytes=%u theme=%u palette=%s\n",
               (unsigned)sizeof(presentation.titleFont.ink),
               (unsigned)stats.packReads, (unsigned)stats.bytesRead,
               (unsigned)EspMainMenuSkin_getTheme(),
               presentation.titleFont.authoredTheme ? "authored" : "dynamic-fallback");
    }
}

static void prepareLoadingFontPak(void) {
    EspNativeIndexedBmp bmp;
    EspNativeIndexedBmpStats stats;
    memset(&bmp, 0, sizeof(bmp));
    memset(&stats, 0, sizeof(stats));
    if (presentation.titleFont.ready || !EspAssetPack_isOpen()) return;
    if (EspNativeIndexedBmp_open("a.bmp", &bmp, &stats) ==
        ESP_NATIVE_INDEXED_BMP_OK) {
        if (!cacheLoadingFont(&bmp, &stats) && bmp.sdFontSource != 0U)
            EspNativeFontSd_reject(bmp.sdFontSource);
    }
    EspNativeFontSd_suspend();
    printf("[LOADFONT] %s name=a.bmp backing=%s glyphs=7 inkBytes=%u reads=%u bytes=%u theme=%u\n",
           presentation.titleFont.ready ? "READY" : "FALLBACK",
           presentation.titleFont.ready && presentation.titleFont.fromSd ?
               "SD" : "PAK",
           (unsigned)sizeof(presentation.titleFont.ink),
           (unsigned)stats.packReads, (unsigned)stats.bytesRead,
           (unsigned)EspMainMenuSkin_getTheme());
}

static void drawMetricCard(int left,
                           int right,
                           const char* label,
                           uint16_t value,
                           uint16_t maximum,
                           uint16_t accent) {
    char number[16];
    uint32_t fill = 0U;
    const int innerLeft = left + 4;
    const int innerRight = right - 4;
    const int width = innerRight - innerLeft + 1;

    fillRect(left, 33, right, 67, COLOR_PANEL);
    rect(left, 33, right, 67, COLOR_STEEL_DARK);
    fillRect(left + 1, 34, left + 2, 66, accent);
    EspNativeGameplayHubTouchUi_drawCrispText(framebuffer(), label,
        (left + right) / 2 + 1, 38, COLOR_STEEL);

    snprintf(number, sizeof(number), "%u/%u",
             (unsigned int)value, (unsigned int)maximum);
    if (strlen(number) * 6U - 1U <= (size_t)width) {
        EspNativeGameplayHubTouchUi_drawCrispText(framebuffer(), number,
            (left + right) / 2 + 1, 50, COLOR_IVORY);
    } else {
        drawMiniTextCentered(number, (left + right) / 2 + 1, 51, 1, COLOR_IVORY);
    }

    fillRect(innerLeft, 61, innerRight, 63, COLOR_BLACK);
    if (maximum != 0U) {
        uint32_t bounded = value > maximum ? maximum : value;
        fill = (uint32_t)(((uint64_t)bounded * (uint64_t)width) / maximum);
    }
    if (fill != 0U) {
        fillRect(innerLeft, 61, innerLeft + (int)fill - 1, 63, accent);
    }
}

static void drawReportValue(int left, const char* label, const char* value,
                            uint16_t accent) {
    const int right = left + 43;
    fillRect(left, 72, right, 97, COLOR_PANEL);
    drawMiniTextCentered(label, left + 21, 76, 1, COLOR_STEEL);
    if (strlen(value) * 6U - 1U <= 39U) {
        EspNativeGameplayHubTouchUi_drawCrispText(framebuffer(), value,
            left + 21, 86, accent);
    } else {
        drawMiniTextCentered(value, left + 21, 87, 1, accent);
    }
}

static int drawFixedStarfield(EspNativeIndexedBmp* star,
                              EspNativeIndexedBmpStats* stats,
                              int* openedPackHere) {
    int sdStandalone = 0;
    EspNativeIndexedBmpStatus status;
    if (star == NULL || stats == NULL || openedPackHere == NULL) return 0;
    /* No PAK open yet: select SD C first, using the existing 1KiB scratch.
     * Missing/invalid override falls back to the untouched original PAK. */
    if (!EspAssetPack_isOpen()) {
        status = EspNativeIndexedBmp_openSdWallpaperStandalone(
            TRANSITION_STAR_NAME, star, stats);
        if (status == ESP_NATIVE_INDEXED_BMP_OK) {
            sdStandalone = 1;
        } else {
            if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
            *openedPackHere = 1;
        }
    }
    /* If the first frame used SD, never repaint with different PAK stars
     * in a callback that currently owns physical SD PAK access. */
    if (!sdStandalone) {
        if (presentation.loadingActive && presentation.backgroundSd &&
            !EspAssetPack_musicSdSafe()) return 0;
        if (EspNativeIndexedBmp_open(TRANSITION_STAR_NAME, star, stats) !=
            ESP_NATIVE_INDEXED_BMP_OK) return 0;
    }
    if (presentation.loadingActive &&
        (uint8_t)(star->sdFontSource != 0U) != presentation.backgroundSd) {
        if (sdStandalone) EspNativeFontSd_suspend();
        return 0;
    }
    if (star->width < DOOMRPG_LOGICAL_WIDTH ||
        star->height < DOOMRPG_LOGICAL_HEIGHT) {
        if (sdStandalone) EspNativeFontSd_suspend();
        return 0;
    }
    status = EspNativeIndexedBmp_blit(
        star, framebuffer(), DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
        (uint16_t)((star->width - DOOMRPG_LOGICAL_WIDTH) / 2U),
        (uint16_t)((star->height - DOOMRPG_LOGICAL_HEIGHT) / 2U),
        DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
        0, 0, 0U, stats);
    if (sdStandalone) EspNativeFontSd_suspend();
    return status == ESP_NATIVE_INDEXED_BMP_OK;
}

static const char* phaseName(uint8_t phase) {
    switch (phase) {
    case ESP_ASSET_PACK_MAP_FLASH_PROGRESS_ERASE: return "ERASE";
    case ESP_ASSET_PACK_MAP_FLASH_PROGRESS_COPY: return "COPY";
    case ESP_ASSET_PACK_MAP_FLASH_PROGRESS_VERIFY: return "VERIFY";
    default: return "PREP";
    }
}

/* MENU_MAIN's exact procedural industrial chassis, enlarged to 128x44.
 * The centered title uses the 7 cached a.bmp glyphs, with a mini fallback.
 * Redrawing the whole plate prevents stale gameplay pixels during progress. */
static int paintLoadingCard(const char* target) {
    if (target == NULL ||
        !EspMainMenuSkin_paintPlate(framebuffer(),
                                   DOOMRPG_LOGICAL_WIDTH,
                                   DOOMRPG_LOGICAL_WIDTH,
                                   DOOMRPG_LOGICAL_HEIGHT,
                                   TRANSITION_LOADING_CARD_LEFT,
                                   TRANSITION_LOADING_CARD_TOP,
                                   TRANSITION_LOADING_CARD_RIGHT,
                                   TRANSITION_LOADING_CARD_BOTTOM,
                                   ESP_MAIN_MENU_SKIN_IDLE)) return 0;
    drawLoadingTitle();
    drawMiniTextCentered("ENTERING", 80, 49, 1, COLOR_STEEL);
    drawMiniTextCentered(target, 80, 57, 1, COLOR_IVORY);
    return 1;
}

/* Same MENU_MAIN chassis, now a thin progress module: engraved black
 * track and warm metal fill. The entire bounded plate is repainted for each
 * progress step; no accumulated pixels and no extra buffering. */
static int paintProgressBar(uint8_t percent) {
    /* Inner track begins right after the 3px steel rim/1px groove. A 10px
     * inset left two dark rectangular end caps visible beside a full gauge. */
    const int trackLeft = TRANSITION_PROGRESS_LEFT + 4;
    const int trackTop = TRANSITION_PROGRESS_TOP + 6;
    const int trackWidth = TRANSITION_PROGRESS_WIDTH - 8;
    const int trackHeight = TRANSITION_PROGRESS_HEIGHT - 12;
    int fillWidth;
    int row;

    if (!EspMainMenuSkin_paintPlate(framebuffer(),
                                   DOOMRPG_LOGICAL_WIDTH,
                                   DOOMRPG_LOGICAL_WIDTH,
                                   DOOMRPG_LOGICAL_HEIGHT,
                                   TRANSITION_PROGRESS_LEFT,
                                   TRANSITION_PROGRESS_TOP,
                                   TRANSITION_PROGRESS_LEFT +
                                       TRANSITION_PROGRESS_WIDTH - 1,
                                   TRANSITION_PROGRESS_TOP +
                                       TRANSITION_PROGRESS_HEIGHT - 1,
                                   ESP_MAIN_MENU_SKIN_IDLE)) return 0;

    if (percent > 100U) percent = 100U;
    fillWidth = (trackWidth * (int)percent) / 100;

    /* One-pixel engraved border; at 100% the 120px fill reaches both ends
     * of the track. No black side pockets survive outside the track. */
    rect(trackLeft - 1, trackTop - 1,
         trackLeft + trackWidth, trackTop + trackHeight,
         0x3123U);
    fillRect(trackLeft, trackTop,
             trackLeft + trackWidth - 1,
             trackTop + trackHeight - 1, COLOR_BLACK);

    /* Color only the six real track rows, matching the saved menu theme.
     * CLASSIC preserves every existing gauge pixel; no offset fill or extra
     * side-cap cavity even at 100 percent. */
    for (row = 0; row < trackHeight && fillWidth > 0; ++row) {
        const uint16_t tone = EspMainMenuSkin_progressTone(row, trackHeight);
        fillRect(trackLeft, trackTop + row,
                 trackLeft + fillWidth - 1, trackTop + row, tone);
    }
    return 1;
}

/* Keep the physical wallpaper and title unchanged in ILI9341 GRAM.
 * A map-load may overwrite all 38 400 B of our SHARED logical framebuffer.
 * Repaint just the fully-opaque gauge (or lit artwork prefix) and publish ONLY that LCD window;
 * never read c.bmp/PAK, reconstruct a background, or allocate 9 600 B. */
static void presentOverall(uint8_t percent,
                           const char* stage,
                           const char* source) {
    uint32_t fnv = 2166136261U;
    const uint16_t* fb = framebuffer();
    int left = TRANSITION_PROGRESS_LEFT, top = TRANSITION_PROGRESS_TOP;
    int width = TRANSITION_PROGRESS_WIDTH, height = TRANSITION_PROGRESS_HEIGHT;

    if (!presentation.loadingActive || fb == NULL) return;
    if (percent > 100U) percent = 100U;
    if (percent < presentation.lastPercent) percent = presentation.lastPercent;
    if (presentation.artStrip) {
        left = ESP_LOADING_ART_X;
        top = ESP_LOADING_ART_Y;
        width = (int)EspLoadingArt_paint(framebuffer(), presentation.artStrip, percent);
        height = ESP_LOADING_ART_BAR_H;
        if (!width) return; /* initial frame already contains all dark cells */
    } else if (!paintProgressBar(percent)) return;
    if (!Esp32PlatformVideo_presentRegionBase(left, top, width, height)) {
        printf("[TRANSITIONLOAD] FRAME-DEFER stage=%s overall=%u reason=region-present-failed\n",
               stage != NULL ? stage : "LOAD", (unsigned int)percent);
        return;
    }
    {
        const uint32_t now = nowMs();
        const uint32_t gap = now - presentation.audioLastPresentMs;
        if (gap > presentation.audioMaxPresentGapMs)
            presentation.audioMaxPresentGapMs = gap;
        presentation.audioLastPresentMs = now;
    }
    presentation.lastPercent = percent;
    ++presentation.frames;
    /* Hash ONLY the fully-owned gauge region; the other shared framebuffer
     * pixels can be unrelated target-world render work during loading. */
    for (int y = top; y < top + height; ++y) {
        for (int x = left; x < left + width; ++x) {
            const uint16_t c = fb[y * DOOMRPG_LOGICAL_WIDTH + x];
            fnv = (fnv ^ (uint8_t)c) * 16777619U;
            fnv = (fnv ^ (uint8_t)(c >> 8U)) * 16777619U;
        }
    }
    printf("[TRANSITIONLOAD] FRAME n=%u stage=%s overall=%u present=region-%dx%d background=lcd-retained backgroundSource=%s assetReads=%u source=%s regionFNV=%08x\n",
           (unsigned int)presentation.frames,
           stage != NULL ? stage : "LOAD", (unsigned int)percent,
           width, height, presentation.backgroundSd ? "SD" : "PAK",
           0U, source != NULL ? source : "generic", (unsigned int)fnv);
}

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
void EspNativeTransitionPresentation_captureStatsTime(void) {
    presentation.statsSampleMs=nowMs();
    presentation.statsSampleValid=1U;
}
#endif

int EspNativeTransitionPresentation_showStats(
    const struct EspNativeGameplayTransitionState_s* transitionBase) {
    const EspNativeGameplayTransitionState* transition =
        (const EspNativeGameplayTransitionState*)transitionBase;
    char source[24];
    char duration[16];
    char moves[16];
    char experience[16];
    EspPlayerLevelProgress progress;
    const EspNativeGameplayPlayerState* player;
    uint32_t gained = 0U;
    uint32_t seconds;
    int hasProgress;
    uint32_t fnv;
    uint16_t secretAccent;
    uint16_t monsterAccent;

    if (transition == NULL || transition->active != 1U ||
        transition->waitingStats != 1U ||
        transition->levelStats.showStats != 1U || !framebufferReady()) {
        return 0;
    }

    player = EspNativeGameplayPlayerState_view();
    uint32_t sampleMs=nowMs();
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(presentation.statsSampleValid)sampleMs=presentation.statsSampleMs;
    presentation.statsSampleValid=0U;
#endif
    hasProgress = EspPlayerFreshMap_snapshotProgress(sampleMs, &progress) &&
        progress.targetMapId == transition->committed.sourceMapId &&
        player != NULL && progress.xpBaseline <= player->xpGained;
    if (hasProgress) {
        gained = player->xpGained - progress.xpBaseline;
        seconds = progress.elapsedMs / 1000U;
        if (seconds < 3600U) {
            snprintf(duration, sizeof(duration), "%02lu:%02lu",
                (unsigned long)(seconds / 60U), (unsigned long)(seconds % 60U));
        } else {
            snprintf(duration, sizeof(duration), "%lu:%02lu:%02lu",
                (unsigned long)(seconds / 3600U),
                (unsigned long)((seconds / 60U) % 60U),
                (unsigned long)(seconds % 60U));
        }
        snprintf(moves, sizeof(moves), "%lu", (unsigned long)progress.moves);
        snprintf(experience, sizeof(experience), "+%lu", (unsigned long)gained);
    } else {
        snprintf(duration, sizeof(duration), "--");
        snprintf(moves, sizeof(moves), "--");
        snprintf(experience, sizeof(experience), "--");
    }

    fillRect(0, 0, DOOMRPG_LOGICAL_WIDTH - 1,
             DOOMRPG_LOGICAL_HEIGHT - 1, COLOR_BLACK);
    fillRect(3, 3, 156, 116, COLOR_BG);
    rect(3, 3, 156, 116, COLOR_STEEL_DARK);

    /* Same death-menu-inspired unframed stencil as LEVEL UP. The long
     * MISSION COMPLETE glyphs have reserved space between the side hatches.
     * WAIT_STATS remains the exclusive full-screen owner until ACK. */
    if (!EspMainMenuSkin_paintModalTitleStencil(
            framebuffer(), DOOMRPG_LOGICAL_WIDTH,
            DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT)) return 0;
    formatMapLabel(transition->committed.sourceMapId, source, sizeof(source));

    EspNativeGameplayHubTouchUi_drawCrispText(framebuffer(), "MISSION COMPLETE",
        80, 11, EspMainMenuSkin_uiAccent());
    drawMiniTextCentered(source, 80, 20, 1, COLOR_IVORY);

    secretAccent =
        transition->levelStats.secretsTotal != 0U &&
        transition->levelStats.secretsFound >= transition->levelStats.secretsTotal
            ? COLOR_GREEN : EspMainMenuSkin_uiAccent();
    monsterAccent =
        transition->levelStats.monstersTotal != 0U &&
        transition->levelStats.monstersDead >= transition->levelStats.monstersTotal
            ? COLOR_GREEN : EspMainMenuSkin_uiAccent();

    drawMetricCard(10, 76, "SECRETS",
                   transition->levelStats.secretsFound,
                   transition->levelStats.secretsTotal,
                   secretAccent);
    drawMetricCard(83, 149, "MONSTERS",
                   transition->levelStats.monstersDead,
                   transition->levelStats.monstersTotal,
                   monsterAccent);

    drawReportValue(10, "TIME", duration, ESP_HUB_COLOR_BLUE);
    drawReportValue(58, "MOVES", moves, COLOR_IVORY);
    drawReportValue(106, "XP GAINED", experience, COLOR_GREEN);
    drawMiniTextCentered(hasProgress && !progress.complete ? "SINCE LOAD" :
        "SECTOR REPORT", 80, 100, 1, COLOR_STEEL);
    EspNativeGameplayHubTouchUi_drawCrispText(framebuffer(), "TAP TO CONTINUE",
        80, 108, COLOR_IVORY);

    /* Preserve the original logical report as an opaque, immediately usable
     * fallback. On success only the physical UAC compositor owns the LCD. */
    int graphical=0;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    {
        char enemies[16],secrets[16],credits[16],items[16];
        const char* itemLabel = "OBJETS";
        uint32_t bsp = 0U, dynamic = 0U;
        const EspMapRuntimeView* runtime = EspMapRuntime_view();
        int bspKnown = hasProgress && progress.complete &&
            EspNativeGameplayPlayerResources_pickupCount(
                transition->committed.sourceMapId, &bsp);
        int dynamicKnown = runtime != NULL &&
            EspNativeGameplayMonsterDrop_pickupCount(runtime->arenaFNV1a, &dynamic);
        if (bspKnown && dynamicKnown && dynamic <= UINT32_MAX - bsp)
            snprintf(items,sizeof(items),"%lu",(unsigned long)(bsp+dynamic));
        else if (bspKnown) {
            itemLabel = "OBJETS CARTE";
            snprintf(items,sizeof(items),"%lu",(unsigned long)bsp);
        } else snprintf(items,sizeof(items),"--");
        /* P5: one source-side observation at the actual report boundary,
         * before the synchronous physical compositor or any destructive ACK. */
        printf("[MISSIONSTATS] SOURCE map=%u target=%u seq=%u arena=%08x playerFNV=%08x completion=%04x timeKnown=%u full=%u elapsedMs=%lu xpBaseline=%lu xpTotal=%lu credits=%lu\n",
               (unsigned)transition->committed.sourceMapId,
               (unsigned)transition->committed.targetMapId,
               (unsigned)transition->sequence,
               (unsigned)(runtime ? runtime->arenaFNV1a : 0U),
               (unsigned)EspNativeGameplayPlayerState_fingerprint(),
               (unsigned)EspNativeGameplayPlayerState_completionCheckpoint(),
               (unsigned)hasProgress, (unsigned)(hasProgress && progress.complete),
               (unsigned long)(hasProgress ? progress.elapsedMs : 0U),
               (unsigned long)(hasProgress ? progress.xpBaseline : 0U),
               (unsigned long)(player ? player->xpGained : 0U),
               (unsigned long)(player ? player->credits : 0U));
        printf("[MISSIONSTATS] REPORT bsp=%lu bspKnown=%u dynamic=%lu dynamicKnown=%u label=%s value=%s\n",
               (unsigned long)bsp,(unsigned)bspKnown,(unsigned long)dynamic,
               (unsigned)dynamicKnown,itemLabel,items);
        const char* timeLabel=hasProgress&&!progress.complete?"TEMPS REPRISE":"TEMPS";
        const char* xpLabel=hasProgress&&!progress.complete?"XP REPRISE":"XP GAGNEE";
        snprintf(enemies,sizeof(enemies),"%u/%u",(unsigned)transition->levelStats.monstersDead,
                 (unsigned)transition->levelStats.monstersTotal);
        snprintf(secrets,sizeof(secrets),"%u/%u",(unsigned)transition->levelStats.secretsFound,
                 (unsigned)transition->levelStats.secretsTotal);
        if(player)snprintf(credits,sizeof(credits),"%lu",(unsigned long)player->credits);
        else snprintf(credits,sizeof(credits),"--");
        const EspEndMissionReport report={
            {timeLabel,"ENNEMIS","SECRETS",itemLabel,xpLabel,"CREDITS SOLDE"},
            {duration,enemies,secrets,items,experience,credits},"CONTINUER"
        };
        graphical=EspEndMission_present(&report);
        printf("[MISSIONSTATS] PAINT map=%u seq=%u physical=%u playerFNV=%08x completion=%04x displayed=%u\n",
               (unsigned)transition->committed.sourceMapId,
               (unsigned)transition->sequence, (unsigned)graphical,
               (unsigned)EspNativeGameplayPlayerState_fingerprint(),
               (unsigned)EspNativeGameplayPlayerState_completionCheckpoint(),
               (unsigned)EspEndMission_isDisplayed());
        printf("[ENDMISSION] STATS mode=%s time=%s enemies=%s secrets=%s items=%s xp=%s creditBalance=%s counters=%s\n",
               graphical?"physical":"classic",duration,enemies,secrets,items,experience,credits,
               !hasProgress?"unavailable":progress.complete?"full-level":"since-load");
        if(!graphical)printf("[ENDMISSION] FALLBACK repaint=full-classic input=legacy-any-tap\n");
    }
#endif
    if(!graphical){
        if (!Esp32PlatformVideo_presentBase()) return 0;
    }
    /* The stats screen is presentation-only. PR #249 commits the SOURCE
     * completion bit exactly once, after the destination spawn/session are
     * configured successfully. Painting this modal before acknowledgement
     * must not persist gameplay progress if a later handoff fails closed. */
    fnv = frameFNV();
    printf("[LEVELSTATS] PRESENT sourceMap=%u targetMap=%u source=%s secrets=%u/%u monsters=%u/%u elapsedMs=%lu moves=%lu xp=%lu counters=%s style=%s font=crisp5x7+mini3x5 reads=0 fullScreen=yes frame=%08x input=one-tap theme=%u\n",
           (unsigned int)transition->committed.sourceMapId,
           (unsigned int)transition->committed.targetMapId,
           source,
           (unsigned int)transition->levelStats.secretsFound,
           (unsigned int)transition->levelStats.secretsTotal,
           (unsigned int)transition->levelStats.monstersDead,
           (unsigned int)transition->levelStats.monstersTotal,
           (unsigned long)(hasProgress ? progress.elapsedMs : 0U),
           (unsigned long)(hasProgress ? progress.moves : 0U),
           (unsigned long)gained,
           !hasProgress ? "unavailable" : (progress.complete ? "full-level" : "since-load"),
           graphical ? "uac-physical+logical-fallback-hash" : "hub-sector-report+industrial-theme",
           (unsigned int)fnv,
           (unsigned int)EspMainMenuSkin_getTheme());
    return 1;
}

int EspNativeTransitionPresentation_beginLoading(uint8_t targetMapId) {
    EspNativeTransitionPaintScratch scratch;
    char target[24];
    int openedHere = 0;
    int ok = 0;

    if (!EspMapCatalog_isValidId(targetMapId) || !framebufferReady() ||
        presentation.loadingActive) {
        return 0;
    }

    /* LOAD-L1: after validation but BEFORE any PAK/flash ownership,
     * close the previous level's SD music. The intro handoff has already
     * done so for ST_INTRO, making this an idempotent safety boundary. */
    EspEntranceMusic_stopBeforeLoading();

    clearPresentation();
    memset(&scratch, 0, sizeof(scratch));

    /* SD-only overrides are readable before the physical PAK opens. */
    if (!EspAssetPack_isOpen()) prepareLoadingFontSd();
    if (!drawFixedStarfield(&scratch.star, &scratch.stats, &openedHere))
        goto done;
    /* If the wallpaper required a PAK lease opened HERE, return it before
     * optional SD art. Never close a caller-owned lease. */
    if (openedHere && !EspAssetPack_musicSdSafe()) {
        EspAssetPack_close();
        openedHere = 0;
    }
    {
        const int art = EspLoadingArt_begin(framebuffer(), &presentation.artStrip);
        if (art < 0) {
            /* Partial/corrupt artwork has never reached LCD. Restore original
             * background first; never publish mixed software/asset UI. */
            memset(&scratch, 0, sizeof(scratch));
            if (!drawFixedStarfield(&scratch.star, &scratch.stats, &openedHere))
                goto done;
        }
    }
    if (!presentation.titleFont.ready &&
        (!presentation.artStrip || EspAssetPack_isOpen())) {
        if (!EspAssetPack_isOpen()) {
            if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;
            openedHere = 1;
        }
        prepareLoadingFontPak();
    }

    formatMapLabel(targetMapId, target, sizeof(target));

    /* One full wallpaper+title+gauge present; subsequent steps are TFT regions. */
    if (presentation.artStrip) {
        paintLoadingArtText(target);
    } else {
        if (!paintLoadingCard(target)) goto done;
        if (!paintProgressBar(0U)) goto done;
    }

    presentation.targetMapId = targetMapId;
    presentation.lastPercent = 0U;
    presentation.lastPhase = 0U;
    presentation.loadingActive = 1U;
    presentation.backgroundSd = scratch.star.sdFontSource != 0U ? 1U : 0U;
    presentation.loadingStartMs = nowMs();
    presentation.audioLastPresentMs = presentation.loadingStartMs;
    presentation.audioRoute = (uint8_t)EspAudioLoadingRoute_forMap(targetMapId);
    presentation.frames = 1U;

    if (!Esp32PlatformVideo_presentBase()) goto done;

    printf("[TRANSITIONLOAD] BEGIN targetMap=%u background=%s mode=fixed backgroundSource=%s font=%s theme=%u entering=\"ENTERING %s\" progress=0%% reads=%u bytes=%u frame=%08x\n",
           (unsigned int)targetMapId,
           TRANSITION_STAR_NAME,
           presentation.backgroundSd ? "SD" : "PAK",
           presentation.artStrip ? "asset" :
               (presentation.titleFont.ready ? "a.bmp-themed" : "mini-hub-fallback"),
           (unsigned int)EspMainMenuSkin_getTheme(),
           target,
           (unsigned int)scratch.stats.packReads,
           (unsigned int)scratch.stats.bytesRead,
           (unsigned int)frameFNV());
    /* Route selection is PURE and does not start the music timer. */
    printf("[LOADAUDIO-L0] ROUTE map=%u track=%s choice=%s "
           "transport=deferred reason=await-safe-SD-ownership ringBudgetMs=%u\n",
           (unsigned)targetMapId,
           EspAudioLoadingRoute_trackName(
               (EspAudioLoadingTrack)presentation.audioRoute),
           presentation.audioRoute == ESP_AUDIO_LOADING_TRACK_M_STALKS
               ? "explicit" : "unconfigured",
           (unsigned)LOAD_AUDIO_L0_RING_MS);
    ok = 1;

done:
    if (openedHere && EspAssetPack_isOpen()) EspAssetPack_close();
    if (!ok) clearPresentation();
    return ok;
}

void EspNativeTransitionPresentation_progress(uint8_t phase,
                                              uint32_t completed,
                                              uint32_t total) {
    uint8_t percent;
    uint8_t phaseChanged;

    if (!presentation.loadingActive) return;
    {
        const uint32_t now = nowMs();
        if (presentation.audioProgressCalls != 0U) {
            const uint32_t gap = now - presentation.audioLastFlashCallbackMs;
            if (gap > presentation.audioMaxFlashCallbackGapMs)
                presentation.audioMaxFlashCallbackGapMs = gap;
        }
        presentation.audioLastFlashCallbackMs = now;
        ++presentation.audioProgressCalls;
    }
    percent = EspNativeLoadingProgress_flashPercent(
        phase, completed, total, presentation.flashDeferred);
    phaseChanged = phase != presentation.lastPhase ? 1U : 0U;

    if (!phaseChanged && percent < 100U &&
        percent < (uint8_t)(presentation.lastPercent +
                            TRANSITION_PROGRESS_STEP)) {
        return;
    }
    presentation.lastPhase = phase;
    presentOverall(percent, phaseName(phase), "map-flash");
}

void EspNativeTransitionPresentation_checkpointProgress(uint8_t percent,
                                                        const char* stage) {
    if (!presentation.loadingActive) return;
    ++presentation.audioCheckpoints;
    if (!EspAssetPack_isOpen()) ++presentation.audioPakClosedCheckpoints;
    percent = EspNativeLoadingProgress_checkpointPercent(
        percent, presentation.flashDeferred);
    if (percent < 100U &&
        percent < (uint8_t)(presentation.lastPercent +
                            TRANSITION_PROGRESS_STEP)) {
        return;
    }
    presentOverall(percent, stage != NULL ? stage : "CHECKPOINT", "checkpoint");
}

int EspNativeTransitionPresentation_isLoadingActive(void) {
    return presentation.loadingActive != 0U ? 1 : 0;
}

void EspNativeTransitionPresentation_deferFlashUntilCache(void) {
    /* Fresh and LOAD stage flash at residentBegin, after BSP/restore. */
    if (presentation.loadingActive) presentation.flashDeferred = 1U;
}

int EspNativeTransitionPresentation_isFlashDeferred(void) {
    return presentation.loadingActive && presentation.flashDeferred ? 1 : 0;
}

void EspNativeTransitionPresentation_flashReady(void) {
    if (!presentation.loadingActive || !presentation.flashDeferred) return;
    if (presentation.lastPercent < 85U) {
        presentOverall(85U, "FLASH-READY", "map-flash");
    }
}

void EspNativeTransitionPresentation_abortLoading(const char* reason) {
    loadAudioL0_report("ABORT");
    if (presentation.loadingActive) {
        printf("[TRANSITIONLOAD] ABORT targetMap=%u frames=%u progress=%u reason=%s framebuffer=caller-owned\n",
               (unsigned int)presentation.targetMapId,
               (unsigned int)presentation.frames,
               (unsigned int)presentation.lastPercent,
               reason != NULL ? reason : "load-failed");
    }
    clearPresentation();
}

void EspNativeTransitionPresentation_releaseLoading(const char* reason) {
    uint32_t elapsed;
    if (!presentation.loadingActive) return;
    loadAudioL0_report("RELEASE");
    elapsed = (uint32_t)(nowMs() - presentation.loadingStartMs);
    printf("[TRANSITIONLOAD] RELEASE targetMap=%u frames=%u elapsedMs=%u progress=%u background=fixed owner=gameplay-next-present reason=%s\n",
           (unsigned int)presentation.targetMapId,
           (unsigned int)presentation.frames,
           (unsigned int)elapsed,
           (unsigned int)presentation.lastPercent,
           reason != NULL ? reason : "session-ready");
    clearPresentation();
}

void EspNativeTransitionPresentation_endLoading(void) {
    uint32_t elapsed;
    if (!presentation.loadingActive) {
        clearPresentation();
        return;
    }
    if (presentation.lastPercent < 100U) {
        presentOverall(100U, "READY", "completion");
    }
    loadAudioL0_report("END");
    elapsed = (uint32_t)(nowMs() - presentation.loadingStartMs);
    printf("[TRANSITIONLOAD] END targetMap=%u frames=%u elapsedMs=%u progress=%u background=fixed assetReadsDuringProgress=0 framebuffer=retained-until-target-frame\n",
           (unsigned int)presentation.targetMapId,
           (unsigned int)presentation.frames,
           (unsigned int)elapsed,
           (unsigned int)presentation.lastPercent);
    clearPresentation();
}

void EspNativeTransitionPresentation_reset(void) {
    clearPresentation();
}
