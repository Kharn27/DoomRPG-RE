#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_texture.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "DoomCanvas.h"
#include "Menu.h"
#include "esp_native_menu_state.h"
#include "Render.h"
#include "esp_native_audio_intent.h"
#include "esp_audio_entrance_music.h" /* MENU-M0: stop title before action */
#include "esp_native_canvas_text.h"
#include "esp_main_menu_skin.h"
#include "esp_asset_pack.h"
#include "esp_native_help_scene.h"
#include "esp_native_help_nav.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_gameplay_hud_weapon_button.h"
#include "esp_native_gameplay_hub_weapon_grid.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_entity_def_type_catalog.h"
#include "platform_video_c_bridge.h"
#include "esp_uac_menu_preview.h"

#include "native_main_menu_actions.h"
#include "native_main_menu_load_action.h"
#include "native_main_menu_model.h"
#include "native_main_menu_options_action.h"
#include "native_main_menu_present.h"
#include "native_main_menu_options_back.h"
#include "native_main_menu_start_action.h"
#include "native_main_menu_touch.h"
#include "native_main_menu_touch_layout.h"
#include "native_sprite_lru_cache.h"
#include "native_wall_lru_cache.h"
#include "platform_touch_events.h"
#include "platform_video_config.h"

#define MAIN_HELP_LINE_HEIGHT 14
#define MAIN_HELP_VISIBLE_LINES 7
/* Footer buttons retired: ordinary text reaches y109, dark window y116. */
/* c.bmp is the original scrolling starfield (192 virtual pixels wide).
 * Preserve its 192 * 157 ms cycle, but pace the 160 logical pixels evenly. */
#define MAIN_HELP_STAR_PERIOD_MS 157U
#define MAIN_HELP_STAR_VIRTUAL_WIDTH 192U
/* Fifth guide page: an 80%-scale, centred illustration, NOT the live
 * top screen bar. Logical game hitboxes are 0..31 / 32..127 / 128..159.
 * Multiply by 4/5 to keep their 1:3:1 proportion in the miniature. */
#define MAIN_HELP_GAMEPLAY_PAGE_SCROLL (4 * MAIN_HELP_VISIBLE_LINES)
#define MAIN_HELP_HUD_PAGE_SCROLL (5 * MAIN_HELP_VISIBLE_LINES)
#define MAIN_HELP_HUD_BAR_X 16
#define MAIN_HELP_HUD_BAR_Y 43
#define MAIN_HELP_HUD_BAR_WIDTH 128
#define MAIN_HELP_HUD_BAR_HEIGHT 16
#define MAIN_HELP_HUD_SOURCE_TILE 20
#define MAIN_HELP_HUD_MINI_TILE 16
#define MAIN_HELP_HUD_MENU_RIGHT 25
#define MAIN_HELP_HUD_PASS_LEFT 26
#define MAIN_HELP_HUD_PASS_RIGHT 102
#define MAIN_HELP_HUD_MAP_LEFT 103
/* Breath constants and easing now live in esp_native_help_scene.h. */
#define MAIN_HELP_SCENE_PAGE_SCROLL (6 * MAIN_HELP_VISIBLE_LINES)
/* MAIN GAMEPLAY is page 5; TOP HUD page 6, ACTION GAMEPLAY page 7. */
#define MAIN_HELP_GAMEPLAY_TOP_Y (ESP_NATIVE_HELP_GAMEPLAY_Y - MAIN_HELP_HUD_BAR_HEIGHT)
#define MAIN_HELP_GAMEPLAY_BOTTOM_Y (ESP_NATIVE_HELP_GAMEPLAY_Y + ESP_NATIVE_HELP_GAMEPLAY_H)
#define MAIN_HELP_ROW_FIRST_SCROLL (7 * MAIN_HELP_VISIBLE_LINES)
#define MAIN_HELP_ROW_LAST_SCROLL (9 * MAIN_HELP_VISIBLE_LINES)
#define MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL (10 * MAIN_HELP_VISIBLE_LINES)
/* BOTTOM HUD has no redundant subtitle: preview and labels move up 12px.
 * The TOP HUD miniature retains its existing y43 position. */
#define MAIN_HELP_BOTTOM_HUD_BAR_Y (MAIN_HELP_HUD_BAR_Y - 12)
#define MAIN_HELP_WEAPON_PAGE_SCROLL (11 * MAIN_HELP_VISIBLE_LINES)
/* 12 slots in 3.84 s, on the existing HELP breath/scroll repaint cadence. */
#define MAIN_HELP_WEAPON_SWEEP_MS 320U
/* Keep the original 144x60 cached grid, enlarge only its presentation to
 * 144x76 down to y114 without growing the 17280-byte owner. */
#define MAIN_HELP_WEAPON_MINI_X 8
#define MAIN_HELP_WEAPON_MINI_Y 39
#define MAIN_HELP_WEAPON_MINI_W 144
#define MAIN_HELP_WEAPON_MINI_H 60
#define MAIN_HELP_WEAPON_DRAW_H 76

static DoomRPG_t* helpDoomRpg;
static uint32_t helpExpectedFrameFNV;
static Image_t helpSpaceBG;
static Image_t helpHudBarBG;
static DoomRPG_t* helpSpaceOwner;
static uint32_t helpSpaceEpoch;
static uint32_t helpWeaponSweepEpoch;
static int helpSpaceShift;
static int helpSpaceActive;
static int helpLoggedScroll = -1;
static int helpHudBreathStep = -1;
static int helpSceneBreathStep = -1;
/* Cached 128x16 RGB565 downsample of the *real* gameplay HUD (k/m/l/o/a).
 * A bounded 4096-byte lazy HELP owner, never resident during gameplay.
 * Never stores a second full framebuffer or a world/gameplay state owner. */
#define HELP_BOTTOM_BYTES (MAIN_HELP_HUD_BAR_WIDTH * MAIN_HELP_HUD_BAR_HEIGHT * sizeof(uint16_t))
static uint16_t* helpBottomHudMini;
static uint8_t helpBottomHudReady;
/* The exact 4x3 native weapon-selector grid is sampled once from its PAK
 * icons, before repainting the HELP background. 144x60x2=17280 B,
 * owned only while the weapon HELP page is selected.
 * Enlarged into the former bottom-caption space, not a second framebuffer.
 * No active PlayerState is created. */
#define HELP_WEAPON_BYTES (MAIN_HELP_WEAPON_MINI_W * MAIN_HELP_WEAPON_MINI_H * sizeof(uint16_t))
static uint16_t* helpWeaponMini;
static uint8_t helpWeaponMiniReady;
static uint8_t helpWeaponMiniAttempted;

static void helpReleaseWeaponMini(void) {
    free(helpWeaponMini);
    helpWeaponMini = NULL;
    helpWeaponMiniReady = 0U;
    helpWeaponMiniAttempted = 0U;
}
static void helpReleaseBottomMini(void) {
    free(helpBottomHudMini);
    helpBottomHudMini = NULL;
    helpBottomHudReady = 0U;
}
static void helpStop(void) {
    helpReleaseWeaponMini();
    helpReleaseBottomMini();
    if (helpSpaceOwner != NULL) {
        if (helpHudBarBG.imgBitmap != NULL)
            DoomRPG_freeImage(helpSpaceOwner, &helpHudBarBG);
        DoomRPG_freeImage(helpSpaceOwner, &helpSpaceBG);
    }
    memset(&helpSpaceBG, 0, sizeof(helpSpaceBG));
    memset(&helpHudBarBG, 0, sizeof(helpHudBarBG));
    helpSpaceOwner = NULL;
    helpSpaceEpoch = 0U;
    helpSpaceShift = 0;
    helpSpaceActive = 0;
    helpLoggedScroll = -1;
    helpHudBreathStep = -1;
    helpSceneBreathStep = -1;
    helpBottomHudReady = 0U;
    helpWeaponMiniReady = 0U;
    helpWeaponMiniAttempted = 0U;
    helpWeaponSweepEpoch = 0U;
    EspNativeHelpScene_reset();
}

static int helpStart(DoomRPG_t* doomRpg) {
    if (doomRpg == NULL || helpSpaceOwner != NULL || helpSpaceActive ||
        helpBottomHudMini != NULL || helpWeaponMini != NULL)
        return 0;
    /* Uses the same native PAK-backed c.bmp as ST_INTRO, but does not
     * enter ST_INTRO or own any intro story/animation state. */
    helpSpaceOwner = doomRpg;
    DoomRPG_createImage(doomRpg, "c.bmp", false, &helpSpaceBG);
    if (helpSpaceBG.imgBitmap == NULL) {
        printf("[MAINHELP] FAILED c.bmp backing image allocation/load\n");
        helpStop();
        return 0;
    }
    /* k.bmp is the real, opaque 20x20 tiled gameplay HUD background.
     * Retain only its tiny texture during HELP, not a screenshot or world. */
    DoomRPG_createImage(doomRpg, "k.bmp", false, &helpHudBarBG);
    if (helpHudBarBG.imgBitmap == NULL ||
        helpHudBarBG.width != MAIN_HELP_HUD_SOURCE_TILE ||
        helpHudBarBG.height != MAIN_HELP_HUD_SOURCE_TILE) {
        printf("[MAINHELP] FAILED k.bmp native top HUD asset 20x20\n");
        helpStop();
        return 0;
    }
    helpSpaceEpoch = DoomRPG_GetUpTimeMS();
    helpSpaceShift = -1;
    helpLoggedScroll = -1;
    helpHudBreathStep = -1;
    helpSceneBreathStep = -1;
    helpBottomHudReady = 0U;
    helpWeaponMiniReady = 0U;
    helpWeaponMiniAttempted = 0U;
    helpWeaponSweepEpoch = 0U;
    /* Once the gameplay lease has closed, this read-only peek still finds
     * the last COMMITTED raw-flash map header. It never stages/loads a map. */
    {
        const uint8_t cachedMapId = EspAssetPack_mapFlashCachedMapId();
        const int ready = EspNativeHelpScene_begin(cachedMapId,
                                                     helpSpaceEpoch);
        printf("[MAINHELP] PREVIEW source=original-PAK-wall ready=%u flashMap=%u previewMap=%u textureId=%u wallMaterials=%u bytes=2080 epoch=%u geometry=classic-perspective world-owner=no\n",
               ready ? 1U : 0U,
               (unsigned int)cachedMapId,
               (unsigned int)EspNativeHelpScene_previewMapId(),
               (unsigned int)EspNativeHelpScene_textureId(),
               (unsigned int)EspNativeHelpScene_materialCount(),
               (unsigned int)helpSpaceEpoch);
    }
    helpSpaceActive = 1;
    printf("[MAINHELP] BACKGROUND asset=c.bmp source=pak scroll=left-188/189ms/160logical owner=help hud=k.bmp/20x20\n");
    return 1;
}

static int helpStarShiftAt(uint32_t now) {
    const uint32_t cycleMs = MAIN_HELP_STAR_PERIOD_MS * MAIN_HELP_STAR_VIRTUAL_WIDTH;
    const uint32_t elapsed = now - helpSpaceEpoch;
    /* Reduce before multiplying: bounded arithmetic, one quantization only.
     * At 160 pixels, every step lasts 188 or 189 ms (never 314 ms). */
    return (int)(((elapsed % cycleMs) * DOOMRPG_LOGICAL_WIDTH) / cycleMs);
}

static int helpDrawStarfield(DoomRPG_t* doomRpg) {
    uint16_t* framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    const size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    const int shift = helpStarShiftAt(DoomRPG_GetUpTimeMS());
    EspNativeRect primary = {-shift, 0, DOOMRPG_LOGICAL_WIDTH,
                        DOOMRPG_LOGICAL_HEIGHT};
    EspNativeRect wrap = {DOOMRPG_LOGICAL_WIDTH - shift, 0,
                     DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT};
    if (!helpSpaceActive || helpSpaceOwner != doomRpg ||
        helpSpaceBG.imgBitmap == NULL || framebuffer == NULL ||
        bytes != (size_t)DOOMRPG_LOGICAL_WIDTH *
                     DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t))
        return 0;

    if (EspNativePresentation_clipEnabled()) DoomRPG_setClipFalse(doomRpg);
    if (EspNativeTexture_blit(helpSpaceBG.imgBitmap, NULL, &primary) != 0 ||
        (shift > 0 && EspNativeTexture_blit(helpSpaceBG.imgBitmap, NULL, &wrap) != 0))
        return 0;

    /* HELP keeps every pixel of the native scrolling c.bmp background:
     * no dimming, overlay, second framebuffer or extra SD/PAK read. */
    helpSpaceShift = shift;
    return 1;
}

static uint32_t helpColor888(uint16_t ink) {
    uint32_t r = ((uint32_t)((ink >> 11) & 31U) * 255U) / 31U;
    uint32_t g = ((uint32_t)((ink >> 5) & 63U) * 255U) / 63U;
    uint32_t b = ((uint32_t)(ink & 31U) * 255U) / 31U;
    return 0xff000000U | (r << 16) | (g << 8) | b;
}

/* Reuse the *same* upper and middle rows as the industrial menu lettering.
 * With no additional palette, each HELP repaint follows the selected theme. */
static uint16_t helpTitleTopTone(void) {
    return EspMainMenuSkin_letterTone(1, 9);
}

static uint16_t helpBodyMiddleTone(void) {
    return EspMainMenuSkin_letterTone(4, 9);
}
static uint16_t helpThirdTone(void) {
    return EspMainMenuSkin_letterTone(7, 9);
}

/* Red a.bmp X at x4/y1: no visible border or backing plate.
 * Its comfortable invisible touch target still wins over left pagination. */

/* Side rails x2..7/x152..157 sit OUTSIDE 144px teaching illustrations.
 * On pages 1 and 16, the unavailable direction becomes a dim hint. */
static void helpPaintPageChevron(uint16_t* fb, int previous, int enabled) {
    uint16_t tone = EspMainMenuSkin_letterTone(8, 9);
    const int tip = previous ? 2 : 157;
    int step;
    if (fb == NULL) return;
    if (!enabled) {
        tone = (uint16_t)(((((tone >> 11U) & 31U) / 4U) << 11U) |
                          ((((tone >> 5U) & 63U) / 4U) << 5U) |
                          ((tone & 31U) / 4U));
    }
    for (step = 0; step <= 5; ++step) {
        const int x = previous ? tip + step : tip - step;
        const int top = 62 - step;
        const int bottom = 62 + step;
        fb[top * DOOMRPG_LOGICAL_WIDTH + x] = tone;
        fb[bottom * DOOMRPG_LOGICAL_WIDTH + x] = tone;
        /* Two logical pixels of neon, never entering the preview bounds. */
        if (step < 5) {
            const int inner = previous ? x + 1 : x - 1;
            fb[top * DOOMRPG_LOGICAL_WIDTH + inner] = tone;
            fb[bottom * DOOMRPG_LOGICAL_WIDTH + inner] = tone;
        }
    }
}

/* Nine-row native menu lettering is our theme reference. The existing
 * 9x12 game bitmap is reused as-is: three 4-row clipped passes provide
 * the same three-tone CLASSIC/INFERNO/PHOSPHORE gradient, without a font
 * resample, heap, a new atlas, or touching global font/text primitives.
 * Caller owns a full-frame presentation and no active clipping region. */
static void helpDrawThemedPageTitle(DoomRPG_t* doomRpg,
                                    DoomCanvas_t* canvas,
                                    const char* title, int x, int y) {
    int band;
    if (title == NULL || canvas == NULL) return;
    for (band = 0; band < 3; ++band) {
        const uint16_t ink = EspMainMenuSkin_letterTone(band * 3 + 1, 9);
        DoomRPG_setClipTrue(doomRpg, x, y + band * 4,
                            DOOMRPG_LOGICAL_WIDTH - x, 4);
        DoomRPG_setFontColor(doomRpg, helpColor888(ink));
        EspNativeCanvas_drawText(canvas, title, x, y, 0);
    }
    DoomRPG_setClipFalse(doomRpg);
}

/* One 12x12 copyright glyph repeated in three skin tones.
 * The a.bmp font lacks ©. Compact display attributions stand for
 * Kharn27; Erick Vásquez García ([GEC], DoomRPG-RE); and the original
 * developers id Software + Fountainhead Entertainment. */
static void helpPaintCopyrightMark(uint16_t* fb, int top, uint16_t ink) {
    static const uint16_t rows[12] = {
        0x0f0U, 0x30cU, 0x402U, 0x8f1U, 0x901U, 0x901U,
        0x901U, 0x901U, 0x8f1U, 0x402U, 0x30cU, 0x0f0U
    };
    int y, x;
    if (fb == NULL || top < 0 || top + 12 > DOOMRPG_LOGICAL_HEIGHT - 2)
        return;
    for (y = 0; y < 12; ++y)
        for (x = 0; x < 12; ++x)
            if ((rows[y] & (uint16_t)(0x800U >> x)) != 0U)
                fb[(top + y) * DOOMRPG_LOGICAL_WIDTH + 12 + x] = ink;
}

/* Every illustrated page reads the SAME pure 32-step, 80ms smoothstep
 * breath from EspNativeHelpScene. No duplicate level curves or hard cuts. */
static int helpBreathStepAt(uint32_t now) {
    return (int)EspNativeHelpScene_breathStep(now - helpSpaceEpoch);
}
static uint8_t helpBreathLevel(int step) {
    return EspNativeHelpScene_breathLevel((uint8_t)step);
}

/* All four scene pages share one phase and one loaded PAK wall material. */
static int helpIsRowHelpPage(int scroll) {
    return scroll >= MAIN_HELP_ROW_FIRST_SCROLL &&
           scroll <= MAIN_HELP_ROW_LAST_SCROLL &&
           scroll % MAIN_HELP_VISIBLE_LINES == 0;
}
static int helpIsAnimatedScenePage(int scroll) {
    return scroll == MAIN_HELP_SCENE_PAGE_SCROLL ||
           helpIsRowHelpPage(scroll);
}
static int helpIsAnimatedHudPage(int scroll) {
    return scroll == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||
           scroll == MAIN_HELP_HUD_PAGE_SCROLL ||
           scroll == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL ||
           scroll == MAIN_HELP_WEAPON_PAGE_SCROLL;
}

/* Compact white 5x7 ROM glyphs for TOP HUD labels only.
 * The BOTTOM HUD now uses the actual native a.bmp glyphs and sprite sheets;
 * keep no extra digit or hand-drawn-face glyph tables in HELP. */
typedef struct HelpHudGlyph_s {
    char c;
    uint8_t rows[7];
} HelpHudGlyph;

static const HelpHudGlyph helpHudGlyphs[] = {
    {'M', {0x11, 0x1b, 0x15, 0x15, 0x11, 0x11, 0x11}},
    {'E', {0x1f, 0x10, 0x1e, 0x10, 0x10, 0x10, 0x1f}},
    {'N', {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}},
    {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e}},
    {'P', {0x1e, 0x11, 0x11, 0x1e, 0x10, 0x10, 0x10}},
    {'A', {0x0e, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11}},
    {'S', {0x0f, 0x10, 0x10, 0x0e, 0x01, 0x01, 0x1e}},
    {'T', {0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
    {'R', {0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11}}
};

static void helpPaintMiniHudLabel(uint16_t* framebuffer,
                                  const char* label, int left, int right,
                                  int y, uint8_t breathPower) {
    const unsigned int scale =
        164U + (uint32_t)breathPower * 92U / 255U;
    const uint16_t white = (uint16_t)(
        ((31U * scale / 256U) << 11) |
        ((63U * scale / 256U) << 5) |
        (31U * scale / 256U));
    const int length = (int)strlen(label);
    const int pixels = length * 6 - 1;
    int pen = (left + right - pixels + 1) / 2;
    int i, j, x, row;
    for (i = 0; i < length; ++i) {
        const char c = label[i];
        for (j = 0; j < (int)(sizeof(helpHudGlyphs) /
                                sizeof(helpHudGlyphs[0])); ++j) {
            if (helpHudGlyphs[j].c != c) continue;
            for (row = 0; row < 7; ++row) {
                for (x = 0; x < 5; ++x) {
                    const int dstX = pen + x;
                    if (dstX > left && dstX < right &&
                        (helpHudGlyphs[j].rows[row] & (0x10U >> x)) != 0U) {
                        framebuffer[(y + row) * DOOMRPG_LOGICAL_WIDTH +
                                    dstX] = white; /* readable white breath, never blinking */
                    }
                }
            }
            break;
        }
        pen += 6;
    }
}

/* Visual-only miniature of the *real* k.bmp game HUD backing texture:
 * eight 20x20 tiles scaled by the native SDL nearest-neighbour renderer
 * to 16x16, centered at x16..143/y43..58. Exactly three 1:3:1 zones,
 * tinted with a softly breathing neon blue, and white 5x7 labels.
 * No input routing, extra framebuffer, or asset read during repaint. */
/* One positional legend renderer for ALL illustrated help pages:
 * theme tone 1/4/7 for LEFT/CENTER/RIGHT, white descriptions. */
static void helpDrawPositionCaption(DoomRPG_t* doomRpg, DoomCanvas_t* canvas,
                                    const char* label, int zone, int y) {
    static const char* const prefixes[3] = {"LEFT:", "CENTER:", "RIGHT:"};
    static const int tones[3] = {1, 4, 7};
    size_t n;
    if (doomRpg == NULL || canvas == NULL || label == NULL ||
        zone < 0 || zone > 2) return;
    n = strlen(prefixes[zone]);
    if (strncmp(label, prefixes[zone], n) != 0) return;
    DoomRPG_setFontColor(doomRpg,
                         helpColor888(EspMainMenuSkin_letterTone(tones[zone], 9)));
    EspNativeCanvas_drawText(canvas, prefixes[zone], 12, y, 0);
    DoomRPG_setFontColor(doomRpg, 0xffffffffU);
    EspNativeCanvas_drawText(canvas, label + n, 12 + (int)n * 7, y, 0);
}
/* Real k.bmp backing shared by BOTH help HUD miniatures. One scratch
 * framebuffer (the live 160x120 canvas), no extra retained bitmap. */
static int helpPaintMiniHudBacking(uint16_t* fb) {
    int tileX;
    if (fb == NULL || helpHudBarBG.imgBitmap == NULL ||
        helpHudBarBG.width != MAIN_HELP_HUD_SOURCE_TILE ||
        helpHudBarBG.height != MAIN_HELP_HUD_SOURCE_TILE ||
        MAIN_HELP_HUD_BAR_X < 5 ||
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_BAR_WIDTH > 155 ||
        MAIN_HELP_HUD_BAR_Y < 39 ||
        MAIN_HELP_HUD_BAR_Y + MAIN_HELP_HUD_BAR_HEIGHT > 64)
        return 0;
    for (tileX = 0; tileX < MAIN_HELP_HUD_BAR_WIDTH;
         tileX += MAIN_HELP_HUD_MINI_TILE) {
        EspNativeRect dst = {MAIN_HELP_HUD_BAR_X + tileX,
                        MAIN_HELP_HUD_BAR_Y, MAIN_HELP_HUD_MINI_TILE,
                        MAIN_HELP_HUD_BAR_HEIGHT};
        if (EspNativeTexture_blit(helpHudBarBG.imgBitmap, NULL, &dst) != 0)
            return 0;
    }
    return 1;
}

static int helpPaintTopHudIllustration(uint16_t* framebuffer) {
    static const int left[3] = {
        MAIN_HELP_HUD_BAR_X,
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_PASS_LEFT,
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_MAP_LEFT
    };
    static const int right[3] = {
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_MENU_RIGHT,
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_PASS_RIGHT,
        MAIN_HELP_HUD_BAR_X + MAIN_HELP_HUD_BAR_WIDTH - 1
    };
    static const char* const labels[3] = {"MENU", "PASS TURN", "MAP"};
    const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());
    const uint8_t power = EspNativeHelpScene_breathPower(
        helpBreathLevel(step));
    const uint16_t neon = (uint16_t)(((uint32_t)power * 31U) / 255U);
    int zone, x, y;

    if (!helpPaintMiniHudBacking(framebuffer)) return 0;
    /* The thin HUD borders and the MENU/PASS/MAP letters breathe on the
     * same clock, but their k.bmp background is never flooded blue. */

    /* The imaginary boundaries alone breathe: x42 and x119 of the
     * 128x16 real k.bmp miniature. Never blue-tint its interior or glyphs. */
    if (neon != 0U) {
        for (zone = 1; zone <= 2; ++zone) {
            x = left[zone];
            for (y = MAIN_HELP_HUD_BAR_Y;
                 y < MAIN_HELP_HUD_BAR_Y + MAIN_HELP_HUD_BAR_HEIGHT; ++y) {
                uint16_t* ink = &framebuffer[
                    y * DOOMRPG_LOGICAL_WIDTH + x];
                *ink = (uint16_t)((*ink & 0xffe0U) | neon);
            }
        }
    }

    for (zone = 0; zone < 3; ++zone)
        helpPaintMiniHudLabel(framebuffer, labels[zone],
                              left[zone], right[zone],
                              MAIN_HELP_HUD_BAR_Y + 4, power);
    helpHudBreathStep = step;
    return 1;
}

int DoomRPG_esp32MainMenuReturnToMain(struct DoomRPG_s* doomRpgBase,
                                      int expectedChildMenu,
                                      const char* source,
                                      uint32_t* finalFramebufferFNV) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    EspNativeMenuState_t* menuSystem;
    uint32_t finalFNV = 0U;
    uint32_t startMs;
    uint32_t elapsedMs;

    if (finalFramebufferFNV != NULL) *finalFramebufferFNV = 0U;

    if (doomRpg == NULL || EspNativeRootOwners_live()->menuSystem == NULL ||
        EspNativeRootOwners_live()->doomCanvas == NULL ||
        (expectedChildMenu != MENU_MAIN_OPTIONS &&
         expectedChildMenu != MENU_MAIN_HELP_ABOUT)) {
        printf("[MAINBACK] FAILED source=%s child=%d object/model contract\n",
               source != NULL ? source : "unknown",
               expectedChildMenu);
        return 0;
    }

    menuSystem = EspNativeRootOwners_live()->menuSystem;
    printf("\n=== Doom RPG ESP32 native child -> MENU_MAIN Back ===\n");
    printf("[MAINBACK] BEGIN source=%s child=%d menu=%d old=%d selected=%d state=%d frame=%08x\n",
           source != NULL ? source : "unknown",
           expectedChildMenu,
           menuSystem->menu,
           menuSystem->oldMenu,
           menuSystem->selectedIndex,
           EspNativeRootOwners_live()->doomCanvas->state,
           (unsigned int)DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render));

    if (!DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg) ||
        EspNativeRootOwners_live()->doomCanvas->state != ST_MENU ||
        menuSystem->menu != expectedChildMenu ||
        menuSystem->oldMenu != MENU_MAIN) {
        printf("[MAINBACK] FAILED source=%s precondition safe=%d state=%d menu=%d expectedChild=%d old=%d\n",
               source != NULL ? source : "unknown",
               DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg),
               EspNativeRootOwners_live()->doomCanvas->state,
               menuSystem->menu,
               expectedChildMenu,
               menuSystem->oldMenu);
        return 0;
    }

    startMs = (uint32_t)DoomRPG_GetTimeMS();

    /* Exact legacy Back cue, without importing MenuSystem_back() or its generic
     * MenuSystem_setMenu(oldMenu) hierarchy router.
     */
    (void)EspNativeAudioIntent_publish(5042U, 0U, 3U);

    if (!DoomRPG_esp32MainMenuModelEnter(doomRpg, MENU_MAIN) ||
        !DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &finalFNV)) {
        printf("[MAINBACK] FAILED source=%s native model/repaint\n",
               source != NULL ? source : "unknown");
        return 0;
    }

    elapsedMs = (uint32_t)DoomRPG_GetTimeMS() - startMs;

    if (menuSystem->menu != MENU_MAIN ||
        menuSystem->selectedIndex != 0 ||
        menuSystem->numItems != 4 ||
        finalFNV == 0U ||
        finalFNV != DoomRPG_esp32MainMenuSelectionFramebufferFNV(0) ||
        finalFNV != DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render) ||
        !DoomRPG_esp32MainMenuTouchIsActive() ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg)) {
        printf("[MAINBACK] FAILED source=%s final invariant menu=%d selected=%d items=%d frame=%08x expected=%08x touch=%d\n",
               source != NULL ? source : "unknown",
               menuSystem->menu,
               menuSystem->selectedIndex,
               menuSystem->numItems,
               (unsigned int)finalFNV,
               (unsigned int)DoomRPG_esp32MainMenuSelectionFramebufferFNV(0),
               DoomRPG_esp32MainMenuTouchIsActive());
        return 0;
    }

    if (finalFramebufferFNV != NULL) *finalFramebufferFNV = finalFNV;
    printf("[MAINBACK] READY source=%s child=%d->%d frame=%08x touch=rearmed elapsedMs=%u sound=5042 router=native noMenuSystemBack=yes noSetMenu=yes\n",
           source != NULL ? source : "unknown",
           expectedChildMenu,
           menuSystem->menu,
           (unsigned int)finalFNV,
           (unsigned int)elapsedMs);
    return 1;
}

/* Preserve the light/dark texture, ammo icon and numerals: blend each pixel
 * of the HELP weapon button toward a vivid but restrained blue. At power=0
 * it is bit-exact to the untouched native gray HUD; at peak, 160/256 blue
 * tint still leaves 96/256 of every original pixel for contrast. No
 * allocations, framebuffer captures, palette changes or cumulative tint. */
static uint16_t helpTintBottomHudWeaponBlue(uint16_t original, uint8_t power) {
    const uint32_t mix = ((uint32_t)power * 160U) / 255U;
    const uint32_t keep = 256U - mix;
    const uint32_t red = ((uint32_t)(original >> 11) * keep + 128U) >> 8;
    const uint32_t green =
        ((uint32_t)((original >> 5) & 63U) * keep + 128U) >> 8;
    const uint32_t blue =
        ((uint32_t)(original & 31U) * keep + 31U * mix + 128U) >> 8;
    return (uint16_t)((red << 11) | (green << 5) | blue);
}

/* Original k/m/l/o/a BMPs, exact gameplay HUD painter, no substitutes.
 * Stage y100..119 once before HELP footer plates overwrite those pixels,
 * and keep only a 128x16 RGB565 thumbnail for subsequent soft repaints. */
static int helpPaintBottomHudIllustration(uint16_t* fb) {
    const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());
    const uint8_t power = EspNativeHelpScene_breathPower(
        helpBreathLevel(step));
    int x, y;
    if (fb == NULL) return 0;
    if (!helpBottomHudReady) {
        if (helpBottomHudMini == NULL)
            helpBottomHudMini = (uint16_t*)malloc(HELP_BOTTOM_BYTES);
        if (helpBottomHudMini == NULL) {
            printf("[MAINHELP] BOTTOM-HUD OOM bytes=%u\n", (unsigned int)HELP_BOTTOM_BYTES);
            return 0;
        }
        if (!EspNativeGameplayHud_paintHelpBottomBand(fb)) {
            helpReleaseBottomMini();
            printf("[MAINHELP] BOTTOM-HUD FAIL native k/m/l/o/a ownership\n");
            return 0;
        }
        for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y) {
            for (x = 0; x < MAIN_HELP_HUD_BAR_WIDTH; ++x) {
                const int sy = 100 + y * 20 / MAIN_HELP_HUD_BAR_HEIGHT;
                const int sx = x * 160 / MAIN_HELP_HUD_BAR_WIDTH;
                helpBottomHudMini[y * MAIN_HELP_HUD_BAR_WIDTH + x] =
                    fb[sy * DOOMRPG_LOGICAL_WIDTH + sx];
            }
        }
        helpBottomHudReady = 1U;
    }
    for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y)
        for (x = 0; x < MAIN_HELP_HUD_BAR_WIDTH; ++x)
            fb[(MAIN_HELP_BOTTOM_HUD_BAR_Y + y) * DOOMRPG_LOGICAL_WIDTH +
               MAIN_HELP_HUD_BAR_X + x] =
                helpBottomHudMini[y * MAIN_HELP_HUD_BAR_WIDTH + x];

    /* Map the actual weapon touch zone x100..159 to x96..143 in the
     * 128px HELP miniature. The first stage omits native amber notches;
     * breathe the WHOLE button gray->blue instead of tracing its corners.
     * Every repaint is based on the unmodified cached k/m/l/o/a pixels. */
    {
        const int buttonLeft = MAIN_HELP_HUD_BAR_X +
            ESP_NATIVE_HUD_WEAPON_LEFT * MAIN_HELP_HUD_BAR_WIDTH /
            DOOMRPG_LOGICAL_WIDTH;
        const int buttonRight = MAIN_HELP_HUD_BAR_X +
            (ESP_NATIVE_HUD_WEAPON_RIGHT + 1) *
            MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH - 1;
        if (power != 0U) {
            for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y) {
                for (x = buttonLeft; x <= buttonRight; ++x) {
                    uint16_t* pixel = &fb[
                        (MAIN_HELP_BOTTOM_HUD_BAR_Y + y) * DOOMRPG_LOGICAL_WIDTH + x];
                    *pixel = helpTintBottomHudWeaponBlue(*pixel, power);
                }
            }
        }
    }
    helpHudBreathStep = step;
    return 1;
}

/* Keep the source PAK geometry, gray/dark tile interiors and 4x3 layout.
 * In this HELP-only miniature the authored sprites are visually muted even
 * when all 12 player->weapons bits are owned; bring their ORIGINAL RGB565
 * colors forward with a gentle cyan lift, never gray desaturation.
 * This modifies only the existing 144x60 cache, no extra buffer or SD read. */
static uint16_t helpWeaponPreviewLitPixel(uint16_t original) {
    uint32_t red, green, blue;
    if (original == 0x0841U || original == 0x0000U) return original;
    red = ((uint32_t)(original >> 11) * 5U) / 4U + 2U;
    green = ((uint32_t)((original >> 5) & 63U) * 5U) / 4U + 8U;
    blue = ((uint32_t)(original & 31U) * 5U) / 4U + 6U;
    if (red > 31U) red = 31U;
    if (green > 63U) green = 63U;
    if (blue > 31U) blue = 31U;
    return (uint16_t)((red << 11) | (green << 5) | blue);
}

static void helpIlluminateWeaponGridMini(void) {
    int col, row, x, y;
    /* Four 36px columns by three 20px rows; preserve each 1px native
     * border and the black (0x0841) interior around each PAK sprite. */
    for (row = 0; row < 3; ++row) {
        for (col = 0; col < 4; ++col) {
            for (y = 2; y < 18; ++y) {
                for (x = 2; x < 34; ++x) {
                    uint16_t* pixel = &helpWeaponMini[
                        (row * 20 + y) * MAIN_HELP_WEAPON_MINI_W +
                        col * 36 + x];
                    *pixel = helpWeaponPreviewLitPixel(*pixel);
                }
            }
        }
    }
}

/* Build the exact native 4x3 WEAPONS panel from its real sprite PAK
 * decoder, *without* a resident player, world, modal, turn or gameplay UI.
 * The compact immutable entity-type catalog may be initialized once from
 * entities.db; the normal game uses that same catalog later. During this
 * one-time HELP paint, 160x120 RGB565 serves as a scratch surface. The next
 * helpDrawStarfield() immediately replaces it before presentation. */
static int helpBuildWeaponGridMini(uint16_t* framebuffer) {
    EspAssetPackEntry entities;
    EspNativeGameplayPlayerState demo;
    int x, y, ok = 0;
    if (helpWeaponMiniReady) return 1;
    if (helpWeaponMiniAttempted || framebuffer == NULL ||
        EspAssetPack_isOpen()) return 0;
    helpWeaponMiniAttempted = 1U;
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    helpWeaponMini = (uint16_t*)malloc(HELP_WEAPON_BYTES);
    if (helpWeaponMini == NULL) goto done;
    if (!EspEntityDefTypeCatalog_isReady() &&
        (!EspAssetPack_findEntry("/entities.db", &entities) ||
         !EspEntityDefTypeCatalog_buildFromPackEntry(&entities)))
        goto done;
    memset(&demo, 0, sizeof(demo));
    demo.active = 1U;
    demo.weapon = 2U;   /* Pistol equipped: sample only, never applied. */
    demo.weapons = 0x0fffU; /* HELP demonstration: all 12 PAK-native weapons owned, 4x3 full-color grid. */
    if (!EspNativeGameplayHubWeaponGrid_paint(framebuffer, &demo, 2U))
        goto done;
    /* Source grid has EXACT native bounds x2..157 / y35..118.
     * Downsample nearest-neighbour over the FULL closed source rectangle
     * (including right and bottom borders) to x8..151 / y39..98.
     * Retain just one bounded page-owned RGB565 miniature (17,280 B). */
    for (y = 0; y < MAIN_HELP_WEAPON_MINI_H; ++y) {
        const int sy = 35 + y * 83 / (MAIN_HELP_WEAPON_MINI_H - 1);
        for (x = 0; x < MAIN_HELP_WEAPON_MINI_W; ++x) {
            const int sx = 2 + x * 155 / (MAIN_HELP_WEAPON_MINI_W - 1);
            helpWeaponMini[y * MAIN_HELP_WEAPON_MINI_W + x] =
                framebuffer[sy * DOOMRPG_LOGICAL_WIDTH + sx];
        }
    }
    /* The real grid rendered every weapon as owned; only HELP applies a
     * brighter preview to all 12 mini-icons, never gameplay/HUB assets. */
    helpIlluminateWeaponGridMini();
    helpWeaponMiniReady = 1U;
    ok = 1;
done:
    EspAssetPack_close();
    if (!ok) {
        free(helpWeaponMini);
        helpWeaponMini = NULL;
    }
    printf("[MAINHELP] WEAPON-PREVIEW ready=%u source=real-native-grid/PAK icons=12 layout=4x3 mini=%ux%u bytes=%u world=no playerMutation=no packClosed=%u\n",
           ok ? 1U : 0U,
           (unsigned int)MAIN_HELP_WEAPON_MINI_W,
           (unsigned int)MAIN_HELP_WEAPON_MINI_H,
           (unsigned int)HELP_WEAPON_BYTES,
           EspAssetPack_isOpen() ? 0U : 1U);
    return ok;
}
/* Render the same immutable 144x60 PAK cache in the current 144x76
 * fullscreen HELP viewport, then replace the downsampled equipped rim with
 * a complete 2px border per cell. No second cache, no extra present().
 * Exactly one green border advances through the 12 slots. */
static uint8_t helpWeaponSweepSlot(uint32_t elapsedMs) {
    return (uint8_t)((elapsedMs / MAIN_HELP_WEAPON_SWEEP_MS) %
                     ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT);
}

static void helpDrawWeaponGridMini(uint16_t* fb, uint8_t activeSlot) {
    int x, y, slot, inset;
    if (fb == NULL || !helpWeaponMiniReady ||
        activeSlot >= ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT)
        return;
    for (y = 0; y < MAIN_HELP_WEAPON_DRAW_H; ++y) {
        const int sourceY = y * MAIN_HELP_WEAPON_MINI_H /
                            MAIN_HELP_WEAPON_DRAW_H;
        for (x = 0; x < MAIN_HELP_WEAPON_MINI_W; ++x)
            fb[(MAIN_HELP_WEAPON_MINI_Y + y) * DOOMRPG_LOGICAL_WIDTH +
               MAIN_HELP_WEAPON_MINI_X + x] =
                helpWeaponMini[sourceY * MAIN_HELP_WEAPON_MINI_W + x];
    }

    /* Source rows 0..19 / 20..39 / 40..59 occupy 26 / 25 / 25
     * destination rows (ceil boundaries), so frames follow the real
     * nearest-neighbour scale rather than an invented 20px layout. */
    for (slot = 0; slot < (int)ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT;
         ++slot) {
        const int column = slot % 4, row = slot / 4;
        const int left = MAIN_HELP_WEAPON_MINI_X + column * 36;
        const int right = left + 35;
        const int top = MAIN_HELP_WEAPON_MINI_Y +
                        (row * MAIN_HELP_WEAPON_DRAW_H + 2) / 3;
        const int bottom = MAIN_HELP_WEAPON_MINI_Y +
                        ((row + 1) * MAIN_HELP_WEAPON_DRAW_H + 2) / 3 - 1;
        const uint16_t ink = slot == (int)activeSlot ? 0x07e0U : 0x4208U;
        for (inset = 0; inset < 2; ++inset) {
            const int l = left + inset, r = right - inset;
            const int t = top + inset, b = bottom - inset;
            for (x = l; x <= r; ++x) {
                fb[t * DOOMRPG_LOGICAL_WIDTH + x] = ink;
                fb[b * DOOMRPG_LOGICAL_WIDTH + x] = ink;
            }
            for (y = t + 1; y < b; ++y) {
                fb[y * DOOMRPG_LOGICAL_WIDTH + l] = ink;
                fb[y * DOOMRPG_LOGICAL_WIDTH + r] = ink;
            }
        }
    }
}

/* WEAPON SELECT: the actual x100..159 ammo touch-zone from the shared
 * native k/m/l/o/a.bmp miniature. Larger 46x15 in the unused title-side
 * corridor x108..153/y12..26 (clear of page number, title and caption).
 * Apply the SAME gray->blue full-button breath as BOTTOM HUD BAR, using
 * original cached pixels each frame: no amber corners or accumulated tint. */
static void helpDrawWeaponButtonCue(uint16_t* fb) {
    const int sourceX = ESP_NATIVE_HUD_WEAPON_LEFT *
                        MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH;
    const int sourceWidth = (ESP_NATIVE_HUD_WEAPON_RIGHT + 1 -
                             ESP_NATIVE_HUD_WEAPON_LEFT) *
                            MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH;
    const int dstX = 108, dstY = 12, dstW = 46, dstH = 15;
    const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());
    const uint8_t power = EspNativeHelpScene_breathPower(
        helpBreathLevel(step));
    int x, y;
    if (!helpBottomHudReady || fb == NULL) return;
    for (y = 0; y < dstH; ++y) {
        const int sy = y * MAIN_HELP_HUD_BAR_HEIGHT / dstH;
        for (x = 0; x < dstW; ++x) {
            const int sx = sourceX + x * sourceWidth / dstW;
            const uint16_t original =
                helpBottomHudMini[sy * MAIN_HELP_HUD_BAR_WIDTH + sx];
            fb[(dstY + y) * DOOMRPG_LOGICAL_WIDTH + dstX + x] =
                helpTintBottomHudWeaponBlue(original, power);
        }
    }
    helpHudBreathStep = step;
}

/* Complete illustrative gameplay frame in 128x80, x16..143/y30..109.
 * Reuse the already-owned 128x16 native top/bottom miniatures and the
 * immutable PAK-perspective painter. The only copy is row-wise inside the
 * live framebuffer; no screenshot, second frame, player or action grid. */
static int helpPaintMainGameplayOverview(uint16_t* fb) {
    int y;
    if (fb == NULL || !helpBottomHudReady ||
        !EspNativeHelpScene_isReady()) return 0;
    /* The original TOP HUD printer owns its MENU/PASS/MAP glyphs. Move its
     * rows UP into the display miniature; the scene overwrites the old
     * y43..58 drawing in this same framebuffer before presentation. */
    if (!helpPaintTopHudIllustration(fb)) return 0;
    for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y) {
        memcpy(&fb[(MAIN_HELP_GAMEPLAY_TOP_Y + y) *
                   DOOMRPG_LOGICAL_WIDTH + MAIN_HELP_HUD_BAR_X],
               &fb[(MAIN_HELP_HUD_BAR_Y + y) *
                   DOOMRPG_LOGICAL_WIDTH + MAIN_HELP_HUD_BAR_X],
               MAIN_HELP_HUD_BAR_WIDTH * sizeof(uint16_t));
    }
    if (!EspNativeHelpScene_paintGameplay(fb)) return 0;
    for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y) {
        memcpy(&fb[(MAIN_HELP_GAMEPLAY_BOTTOM_Y + y) *
                   DOOMRPG_LOGICAL_WIDTH + MAIN_HELP_HUD_BAR_X],
               &helpBottomHudMini[y * MAIN_HELP_HUD_BAR_WIDTH],
               MAIN_HELP_HUD_BAR_WIDTH * sizeof(uint16_t));
    }
    return 1;
}

static int paintHelp(DoomRPG_t* doomRpg, uint32_t* outFrameFNV) {
    DoomCanvas_t* canvas;
    EspNativeMenuState_t* menuSystem;
    uint16_t* framebuffer;
    int visible, maxScroll, end, i, y;
    char page[12];
    uint32_t frameFNV;

    if (outFrameFNV != NULL) *outFrameFNV = 0U;
    if (doomRpg == NULL || EspNativeRootOwners_live()->doomCanvas == NULL ||
        EspNativeRootOwners_live()->menuSystem == NULL || !helpSpaceActive ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg))
        return 0;
    canvas = EspNativeRootOwners_live()->doomCanvas;
    menuSystem = EspNativeRootOwners_live()->menuSystem;
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (menuSystem->menu != MENU_MAIN_HELP_ABOUT ||
        menuSystem->type != 5 || menuSystem->oldMenu != MENU_MAIN ||
        menuSystem->numItems <= 0 ||
        menuSystem->numItems != DoomRPG_esp32MainMenuHelpLineCount() ||
        framebuffer == NULL)
        return 0;

    menuSystem->maxItems = MAIN_HELP_VISIBLE_LINES;
    maxScroll = menuSystem->numItems > menuSystem->maxItems
                    ? menuSystem->numItems - menuSystem->maxItems : 0;
    if (menuSystem->scrollIndex < 0) menuSystem->scrollIndex = 0;
    if (menuSystem->scrollIndex > maxScroll)
        menuSystem->scrollIndex = maxScroll;
    menuSystem->selectedIndex = menuSystem->scrollIndex;
    visible = menuSystem->numItems - menuSystem->scrollIndex;
    if (visible > menuSystem->maxItems) visible = menuSystem->maxItems;
    end = menuSystem->scrollIndex + visible;

    if (menuSystem->scrollIndex != MAIN_HELP_WEAPON_PAGE_SCROLL &&
        (helpWeaponMini != NULL || helpWeaponMiniAttempted))
        helpReleaseWeaponMini();
    if (menuSystem->scrollIndex != MAIN_HELP_GAMEPLAY_PAGE_SCROLL &&
        menuSystem->scrollIndex != MAIN_HELP_WEAPON_PAGE_SCROLL &&
        menuSystem->scrollIndex != MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL &&
        helpBottomHudMini != NULL)
        helpReleaseBottomMini();
    if ((menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||
         menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) &&
        !helpBottomHudReady)
        (void)helpPaintBottomHudIllustration(framebuffer);
    if (menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) {
        /* Also works when the user directly opens this help page without
         * visiting BOTTOM HUD BAR first. Every source is PAK-native. */
        if (!helpWeaponMiniAttempted)
            (void)helpBuildWeaponGridMini(framebuffer);
    }
    /* Only pages 5/7 request the real map image; later repaints reuse it.
     * Failure retains the existing explicitly logged wall illustration. */
    if (menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||
        menuSystem->scrollIndex == MAIN_HELP_SCENE_PAGE_SCROLL)
        (void)EspNativeHelpScene_prepareMapPreview();
    if (!helpDrawStarfield(doomRpg)) return 0;
    /* Bright red native a.bmp X without a frame or dark backing. */
    DoomRPG_setFontColor(doomRpg, 0xffff2424U);
    EspNativeCanvas_drawText(canvas, "X", 4, 1, 0);
    /* Header and page counter retain their established middle theme tone. */
    DoomRPG_setFontColor(doomRpg, helpColor888(helpBodyMiddleTone()));
    EspNativeCanvas_drawText(canvas, "HELP / CYD", 22, 0, 0);
    snprintf(page, sizeof(page), "%d/%d",
                 (menuSystem->scrollIndex + MAIN_HELP_VISIBLE_LINES - 1) /
                     MAIN_HELP_VISIBLE_LINES + 1,
                 (menuSystem->numItems + MAIN_HELP_VISIBLE_LINES - 1) /
                     MAIN_HELP_VISIBLE_LINES);
    EspNativeCanvas_drawText(canvas, page, 121, 0, 0);

    if (menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL) {
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_GAMEPLAY_PAGE_SCROLL);
        if (title == NULL || visible != MAIN_HELP_VISIBLE_LINES) return 0;
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        if (!EspNativeHelpScene_isReady() || !helpBottomHudReady) {
            DoomRPG_setFontColor(doomRpg, 0xffffffffU);
            EspNativeCanvas_drawText(canvas, "Preview unavailable", 12, 54, 0);
        } else if (!helpPaintMainGameplayOverview(framebuffer)) return 0;
    }
    else if (menuSystem->scrollIndex == MAIN_HELP_HUD_PAGE_SCROLL) {
        /* This one page replaces three abstract rows with the genuine
         * gameplay bar, plus three labels below. No touch owners change. */
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_HUD_PAGE_SCROLL);
        const char* caption = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_HUD_PAGE_SCROLL + 1);
        if (title == NULL || caption == NULL || visible != 7)
            return 0;
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        /* The control-identification caption stays white. The three
         * position labels below take their own theme tone. */
        DoomRPG_setFontColor(doomRpg, 0xffffffffU);
        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);
        if (!helpPaintTopHudIllustration(framebuffer))
            return 0;
        for (i = 2; i <= 4; ++i) {
            const char* label = DoomRPG_esp32MainMenuHelpLine(
                MAIN_HELP_HUD_PAGE_SCROLL + i);
            if (label == NULL || label[0] == '\0') return 0;
            helpDrawPositionCaption(doomRpg, canvas, label, i - 2,
                               64 + (i - 2) * MAIN_HELP_LINE_HEIGHT);
        }
    }
    else if (menuSystem->scrollIndex == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL) {
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL);
        const char* left = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + 1);
        const char* center = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + 2);
        const char* right = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + 3);
        const char* touch = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + 4);
        if (title == NULL || left == NULL || center == NULL ||
            right == NULL || touch == NULL || visible != 7 ||
            strncmp(right, "RIGHT: ", 7) != 0) return 0;
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        if (!helpPaintBottomHudIllustration(framebuffer)) return 0;
        /* No STATUS AT A GLANCE subtitle. The PAK HUD thumbnail moves
         * y43->31, leaving four full 12px text rows y52,64,76,88. */
        helpDrawPositionCaption(doomRpg, canvas, left, 0, 52);
        helpDrawPositionCaption(doomRpg, canvas, center, 1, 64);
        /* RIGHT + its 16-char value need 160px of text space. Keeping
         * the usual 7px a.bmp font, x2 / x46 fit both with no clipping. */
        DoomRPG_setFontColor(doomRpg,
            helpColor888(EspMainMenuSkin_letterTone(7, 9)));
        EspNativeCanvas_drawText(canvas, "RIGHT:", 2, 76, 0);
        DoomRPG_setFontColor(doomRpg, 0xffffffffU);
        EspNativeCanvas_drawText(canvas, right + 7, 46, 76, 0);
        /* 21 chars at 7px advance start x8 and end x156, above y100. */
        EspNativeCanvas_drawText(canvas, touch, 8, 88, 0);
    }
    else if (menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) {
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_WEAPON_PAGE_SCROLL);
        const char* caption = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_WEAPON_PAGE_SCROLL + 1);
        if (title == NULL || caption == NULL ||
            visible != MAIN_HELP_VISIBLE_LINES) return 0;
        /* Always start at the first weapon when entering page 12/17.
         * Subsequent starfield/breath repaints keep the same epoch. */
        if (helpLoggedScroll != MAIN_HELP_WEAPON_PAGE_SCROLL)
            helpWeaponSweepEpoch = DoomRPG_GetUpTimeMS();
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        DoomRPG_setFontColor(doomRpg, 0xffffffffU);
        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);
        helpDrawWeaponButtonCue(framebuffer);
        if (helpWeaponMiniReady) {
            helpDrawWeaponGridMini(framebuffer, helpWeaponSweepSlot(
                DoomRPG_GetUpTimeMS() - helpWeaponSweepEpoch));
        }
        else {
            /* Corrupt/missing PAK fails closed, never a fabricated weapon. */
            EspNativeCanvas_drawText(
                canvas, "Preview unavailable", 12, 54, 0);
        }
    }
    else if (menuSystem->scrollIndex == MAIN_HELP_SCENE_PAGE_SCROLL &&
             EspNativeHelpScene_isReady()) {
        /* ACTION GAMEPLAY: illustrative PAK scene with nine touch areas.
         * The next three pages detail one control row each. */
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            MAIN_HELP_SCENE_PAGE_SCROLL);
        const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());
        if (title == NULL || visible != 7) return 0;
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        /* No TOP caption: the larger preview begins at y29. */
        if (!EspNativeHelpScene_paint(
                 framebuffer, helpBreathLevel(step))) return 0;
        helpSceneBreathStep = step;
    }
    else if (helpIsRowHelpPage(menuSystem->scrollIndex) &&
             EspNativeHelpScene_isReady()) {
        const int sourceRow = (menuSystem->scrollIndex -
                               MAIN_HELP_ROW_FIRST_SCROLL) /
                              MAIN_HELP_VISIBLE_LINES;
        const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());
        const char* title = DoomRPG_esp32MainMenuHelpLine(
            menuSystem->scrollIndex);
        const char* caption = DoomRPG_esp32MainMenuHelpLine(
            menuSystem->scrollIndex + 1);
        if (title == NULL || caption == NULL || visible != 7 ||
            sourceRow < 0 || sourceRow > 2) return 0;
        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);
        DoomRPG_setFontColor(doomRpg, 0xffffffffU);
        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);
        if (!EspNativeHelpScene_paintRow(
                framebuffer, (uint8_t)sourceRow,
                helpBreathLevel(step))) return 0;
        /* Three explicit explanations below the illustrated 3-button row,
         * last baseline at y87, glyphs ending y98, above border y99. */
        for (i = 2; i <= 4; ++i) {
            const char* label = DoomRPG_esp32MainMenuHelpLine(
                menuSystem->scrollIndex + i);
            if (label == NULL || label[0] == '\0') return 0;
            helpDrawPositionCaption(doomRpg, canvas, label, i - 2,
                                    63 + (i - 2) * MAIN_HELP_LINE_HEIGHT);
        }
        helpSceneBreathStep = step;
    }
    else {
        DoomRPG_setFontColor(doomRpg, 0xffffffffU);
        y = 14;
        for (i = menuSystem->scrollIndex; i < end; ++i) {
        const char* line = DoomRPG_esp32MainMenuHelpLine(i);
        if (line == NULL) return 0;
        if (i % MAIN_HELP_VISIBLE_LINES == 0) {
            /* First visible row is the section title on every fixed page. */
            helpDrawThemedPageTitle(doomRpg, canvas, line, 12, y);
        }
        else if (i >= 1 && i <= 3 && menuSystem->scrollIndex == 0) {
            const uint16_t tone = i == 1 ? helpTitleTopTone() :
                                  i == 2 ? helpBodyMiddleTone() :
                                           helpThirdTone();
            DoomRPG_setFontColor(doomRpg, helpColor888(tone));
            EspNativeCanvas_drawText(canvas, line, 27, y, 0);
            helpPaintCopyrightMark(framebuffer, y, tone);
        }
        else if (line[0] != '\0') {
            /* HELP pages 2-4 use the same neutral white body ink,
             * independent of theme. Pages 13-17 retain the light theme tone.
             * Section titles and HELP / CYD remain theme-colored. */
            const int scroll = menuSystem->scrollIndex;
            const uint16_t bodyTone =
                ((scroll >= MAIN_HELP_VISIBLE_LINES &&
                  scroll <= 3 * MAIN_HELP_VISIBLE_LINES) ||
                 (scroll >= 12 * MAIN_HELP_VISIBLE_LINES &&
                  scroll <= 16 * MAIN_HELP_VISIBLE_LINES))
                    ? helpTitleTopTone() : helpBodyMiddleTone();
            DoomRPG_setFontColor(doomRpg,
                ((menuSystem->scrollIndex == 0 && i == 5) ||
                 (scroll >= MAIN_HELP_VISIBLE_LINES &&
                  scroll <= 3 * MAIN_HELP_VISIBLE_LINES))
                    ? 0xffffffffU : helpColor888(bodyTone));
            EspNativeCanvas_drawText(canvas, line, 12, y, 0);
        }
        y += MAIN_HELP_LINE_HEIGHT;
    }
    }
    helpPaintPageChevron(framebuffer, 1, menuSystem->scrollIndex > 0);
    helpPaintPageChevron(framebuffer, 0, menuSystem->scrollIndex < maxScroll);

    DoomRPG_setFontColor(doomRpg, 0xffffffffU);
    frameFNV = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    if (frameFNV == 0U) return 0;
    (void)Esp32PlatformVideo_present();
    if (outFrameFNV != NULL) *outFrameFNV = frameFNV;
    if (helpLoggedScroll != menuSystem->scrollIndex) {
        printf("[MAINHELP] PAINT lines=%d visible=%d range=%d..%d maxScroll=%d frame=%08x background=intro-c.bmp shift=%d nav=halves+header-x\n",
               menuSystem->numItems, visible, menuSystem->scrollIndex,
               end > menuSystem->scrollIndex ? end - 1 : menuSystem->scrollIndex,
               maxScroll, (unsigned int)frameFNV, helpSpaceShift);
        helpLoggedScroll = menuSystem->scrollIndex;
    }
    return 1;
}

void DoomRPG_esp32MainMenuHelpService(void) {
    uint32_t now, finalFNV = 0U;
    int shift;
    /* Already serviced each game-loop turn, including MENU_MAIN/OPTIONS.
     * Repaint only the selected native-120 physical label when its phase
     * changes; do not touch framebuffer, input state or gameplay scenes. */
    if (EspUacMenuPreview_needsBlink())
        (void)Esp32PlatformVideo_present();
    EspNativeGameplaySave_serviceArt(DoomRPG_GetTimeMS());
    if (!helpSpaceActive) return;
    if (helpDoomRpg == NULL || helpDoomRpg != helpSpaceOwner ||
        EspNativeRootOwners_live()->menuSystem == NULL ||
        EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN_HELP_ABOUT ||
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(helpDoomRpg)) {
        printf("[MAINHELP] STOP invalid animation ownership\n");
        helpStop();
        helpDoomRpg = NULL;
        helpExpectedFrameFNV = 0U;
        PlatformInput_setTapCallback(NULL);
        return;
    }
    now = DoomRPG_GetUpTimeMS();
    shift = helpStarShiftAt(now);
    /* HUD plus four illustrated gameplay pages redraw for breath updates;
     * the other pages use the starfield cadence. No extra buffers. */
    if (shift == helpSpaceShift &&
        (!helpIsAnimatedHudPage(EspNativeRootOwners_live()->menuSystem->scrollIndex) ||
         helpHudBreathStep == helpBreathStepAt(now)) &&
        (!helpIsAnimatedScenePage(
             EspNativeRootOwners_live()->menuSystem->scrollIndex) ||
         !EspNativeHelpScene_isReady() ||
         helpSceneBreathStep == helpBreathStepAt(now)))
        return;
    if (!paintHelp(helpDoomRpg, &finalFNV)) {
        DoomRPG_t* owner = helpDoomRpg;
        printf("[MAINHELP] FAILED animation repaint\n");
        helpStop();
        helpDoomRpg = NULL;
        helpExpectedFrameFNV = 0U;
        PlatformInput_setTapCallback(NULL);
        DoomRPG_esp32MainMenuRecover(owner, "help-animation-repaint");
        return;
    }
    helpExpectedFrameFNV = finalFNV;
}

static void helpTap(int16_t screenX,
                    int16_t screenY,
                    uint16_t pressure,
                    uint16_t rawX,
                    uint16_t rawY) {
    DoomRPG_t* doomRpg = helpDoomRpg;
    EspNativeMenuState_t* menuSystem;
    int logicalX;
    int logicalY;
    int beforeScroll;
    EspNativeHelpNavAction action;
    uint32_t before;
    uint32_t finalFNV = 0U;

    (void)pressure;

    if (doomRpg == NULL || EspNativeRootOwners_live()->menuSystem == NULL) return;
    menuSystem = EspNativeRootOwners_live()->menuSystem;
    before = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    logicalX = screenX / DOOMRPG_INTEGER_SCALE;
    logicalY = screenY / DOOMRPG_INTEGER_SCALE;

    if (!DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg) ||
        menuSystem->menu != MENU_MAIN_HELP_ABOUT ||
        helpExpectedFrameFNV == 0U ||
        before != helpExpectedFrameFNV) {
        printf("[MAINHELP] FAILED touch precondition frame=%08x expected=%08x menu=%d\n",
               (unsigned int)before,
               (unsigned int)helpExpectedFrameFNV,
               menuSystem->menu);
        PlatformInput_setTapCallback(NULL);
        helpDoomRpg = NULL;
        helpExpectedFrameFNV = 0U;
        helpStop();
        DoomRPG_esp32MainMenuRecover(doomRpg, "help-touch-precondition");
        return;
    }

    printf("[MAINHELP] TAP raw=%u,%u physical=%d,%d logical=%d,%d scroll=%d frame=%08x\n",
           rawX,
           rawY,
           screenX,
           screenY,
           logicalX,
           logicalY,
           menuSystem->scrollIndex,
           (unsigned int)before);

    /* Reject out-of-display physical taps before integer downscaling. */
    if (screenX < 0 || screenX >= DOOMRPG_LOGICAL_WIDTH *
                          DOOMRPG_INTEGER_SCALE ||
        screenY < 0 || screenY >= DOOMRPG_LOGICAL_HEIGHT *
                          DOOMRPG_INTEGER_SCALE) return;
    action = EspNativeHelpNav_hit(logicalX, logicalY);
    if (action == ESP_NATIVE_HELP_NAV_NONE) return;

    if (action == ESP_NATIVE_HELP_NAV_CLOSE) {
        PlatformInput_setTapCallback(NULL);
        helpStop();

        EspUacMenuPreview_requestRootReveal(1);
        const int returned=DoomRPG_esp32MainMenuReturnToMain(
                doomRpg,
                MENU_MAIN_HELP_ABOUT,
                "help",
                &finalFNV);
        EspUacMenuPreview_requestRootReveal(0);
        if (!returned) {
            printf("[MAINHELP] FAILED native Back to MENU_MAIN menu=%d\n",
                   menuSystem->menu);
            helpDoomRpg = NULL;
            helpExpectedFrameFNV = 0U;
            DoomRPG_esp32MainMenuRecover(doomRpg, "help-back-failed");
            return;
        }

        printf("[MAINHELP] READY back=native mainFNV=%08x touch=armed\n",
               (unsigned int)finalFNV);
        helpDoomRpg = NULL;
        helpExpectedFrameFNV = 0U;
        return;
    }

    beforeScroll = menuSystem->scrollIndex;
    menuSystem->scrollIndex = EspNativeHelpNav_scroll(
        beforeScroll, menuSystem->numItems, action);
    printf("[MAINHELP] PAGE-%s scroll=%d->%d half=%s\n",
           action == ESP_NATIVE_HELP_NAV_PREVIOUS ? "PREV" : "NEXT",
           beforeScroll, menuSystem->scrollIndex,
           action == ESP_NATIVE_HELP_NAV_PREVIOUS ? "LEFT" : "RIGHT");
    if (menuSystem->scrollIndex == beforeScroll) return; /* first/last page */

    menuSystem->selectedIndex = menuSystem->scrollIndex;
    if (!paintHelp(doomRpg, &finalFNV)) {
        printf("[MAINHELP] FAILED repaint scroll=%d\n",
               menuSystem->scrollIndex);
        PlatformInput_setTapCallback(NULL);
        helpDoomRpg = NULL;
        helpExpectedFrameFNV = 0U;
        helpStop();
        DoomRPG_esp32MainMenuRecover(doomRpg, "help-repaint-failed");
        return;
    }

    helpExpectedFrameFNV = finalFNV;
    printf("[MAINHELP] READY scroll=%d frame=%08x input=header-x+left-prev+right-next\n",
           menuSystem->scrollIndex,
           (unsigned int)finalFNV);
}

static int activateHelp(DoomRPG_t* doomRpg) {
    EspNativeMenuState_t* menuSystem;
    uint32_t inputFNV;
    uint32_t expectedFNV;
    uint32_t helpFNV = 0U;

    if (!DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg)) {
        printf("[MAINHELP] FAILED graphics boundary\n");
        return 0;
    }

    menuSystem = EspNativeRootOwners_live()->menuSystem;
    inputFNV = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    expectedFNV = DoomRPG_esp32MainMenuSelectionFramebufferFNV(
        DOOMRPG_ESP32_MAIN_MENU_ACTION_HELP);

    if (menuSystem->menu != MENU_MAIN ||
        menuSystem->selectedIndex != DOOMRPG_ESP32_MAIN_MENU_ACTION_HELP ||
        expectedFNV == 0U || inputFNV != expectedFNV) {
        printf("[MAINHELP] FAILED precondition menu=%d selected=%d frame=%08x expected=%08x\n",
               menuSystem->menu,
               menuSystem->selectedIndex,
               (unsigned int)inputFNV,
               (unsigned int)expectedFNV);
        return 0;
    }

    (void)EspNativeAudioIntent_publish(5046U, 0U, 3U);
    if (!DoomRPG_esp32MainMenuModelEnter(
            doomRpg, MENU_MAIN_HELP_ABOUT) ||
        !helpStart(doomRpg) || !paintHelp(doomRpg, &helpFNV)) {
        printf("[MAINHELP] FAILED model/presentation\n");
        helpStop();
        return 0;
    }

    helpDoomRpg = doomRpg;
    helpExpectedFrameFNV = helpFNV;
    PlatformInput_setTapCallback(helpTap);

    printf("[MAINHELP] READY menu=%d type=%d old=%d frame=%08x input=header-x+left-prev+right-next backOwner=native\n",
           menuSystem->menu,
           menuSystem->type,
           menuSystem->oldMenu,
           (unsigned int)helpFNV);
    return 1;
}

DoomRpgEsp32MainMenuDispatchResult
DoomRPG_esp32MainMenuDispatchConfirmed(struct DoomRPG_s* doomRpgBase,
                                       int action) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    uint32_t optionsFNV = 0U;

    if (doomRpg == NULL) {
        return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;
    }

    printf("[MAINACTION] DISPATCH action=%d menu=%d selected=%d\n",
           action,
           EspNativeRootOwners_live()->menuSystem != NULL ? EspNativeRootOwners_live()->menuSystem->menu : -999,
           EspNativeRootOwners_live()->menuSystem != NULL
               ? EspNativeRootOwners_live()->menuSystem->selectedIndex : -999);

    /* Only confirmed START leaves the title immediately. HELP/OPTIONS
     * and the LOAD slot picker are still the same music session. */
    if (action == DOOMRPG_ESP32_MAIN_MENU_ACTION_START)
        EspEntranceMusic_stopMenuBeforeStart();

    switch (action) {
        case DOOMRPG_ESP32_MAIN_MENU_ACTION_START:
            if (DoomRPG_esp32ActivateMainMenuStart(doomRpg))
                return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED;
            EspEntranceMusic_releaseBootOutput(); // failed START cannot orphan a parked driver
            return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;

        case DOOMRPG_ESP32_MAIN_MENU_ACTION_LOAD: {
            DoomRpgEsp32MainMenuLoadResult loadResult =
                DoomRPG_esp32ActivateMainMenuLoad(doomRpg);

            printf("[MAINACTION] LOAD result=%d\n", (int)loadResult);
            if (loadResult == DOOMRPG_ESP32_MAIN_MENU_LOAD_TRANSITIONED) {
                return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED;
            }
            if (loadResult == DOOMRPG_ESP32_MAIN_MENU_LOAD_NO_SAVE ||
                loadResult == DOOMRPG_ESP32_MAIN_MENU_LOAD_RECOVERED) {
                return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_STAY_MAIN;
            }
            return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;
        }

        case DOOMRPG_ESP32_MAIN_MENU_ACTION_OPTIONS:
            if (!DoomRPG_esp32ActivateMainMenuOptions(
                    doomRpg, &optionsFNV) ||
                !DoomRPG_esp32OptionsBackActivate(
                    doomRpg, optionsFNV)) {
                return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;
            }
            return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED;

        case DOOMRPG_ESP32_MAIN_MENU_ACTION_HELP:
            return activateHelp(doomRpg)
                       ? DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED
                       : DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;

        default:
            printf("[MAINACTION] FAILED unsupported action=%d mutation=no\n",
                   action);
            return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;
    }
}


/* Consolidated main-menu LOAD action. Keep action ownership in one TU. */
#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>
#include <stdio.h>

#include "DoomRPG.h"
#include "DoomCanvas.h"
#include "Menu.h"
#include "MenuSystem.h"
#include "Render.h"

#include "esp_asset_pack.h"
#include "esp_native_transition_presentation.h"
#include "native_main_menu_160x120_layout.h"
#include "native_main_menu_load_action.h"
#include "native_main_menu_present.h"
#include "native_main_menu_start_action.h"
#include "native_main_menu_touch.h"
#include "native_main_menu_touch_layout.h"
#include "native_sprite_lru_cache.h"
#include "native_wall_lru_cache.h"
#include "platform_video_config.h"

#define MAIN_LOAD_ITEM_INDEX 1
#define MAIN_LOAD_GLYPH_ADVANCE 7

static char noSaveLabel[] = "NO SAVE";

static void showNoSaveFeedback(DoomRPG_t* doomRpg) {
    DoomCanvas_t* canvas = EspNativeRootOwners_live()->doomCanvas;
    int left, top, right, bottom;
    /* LOAD is item 1 of the vertical rail, not column 1/row 0.
     * Confine NO SAVE to its new 63x20 hitbox and rebase the frame hash. */
    DoomRPG_esp32MainMenuCardRect(MAIN_LOAD_ITEM_INDEX,
                                 &left, &top, &right, &bottom);
    const int width = (int)(sizeof(noSaveLabel) - 1U) *
                      MAIN_LOAD_GLYPH_ADVANCE;
    const int x = ((left + right + 1) >> 1) - (width >> 1);
    const int y = top + (((bottom - top + 1) -
                          DOOMRPG_ESP32_MAIN_MENU_FONT_HEIGHT) >> 1);
    uint32_t frameFNV;

    DoomRPG_setColor(doomRpg, 0x000000);
    DoomRPG_fillRect(doomRpg,
                     left + 5,
                     top + 4,
                     right - left - 9,
                     bottom - top - 7);
    DoomRPG_setFontColor(doomRpg, 0xffff0000);
    EspNativeCanvas_drawText(canvas, noSaveLabel, x, y, 0);
    DoomRPG_setFontColor(doomRpg, 0xffffffff);
    (void)Esp32PlatformVideo_present();

    frameFNV = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    DoomRPG_esp32MainMenuTouchRebaseFrame(MAIN_LOAD_ITEM_INDEX, frameFNV);
    printf("[MAINLOAD] FEEDBACK text=\"NO SAVE\" card=LOAD color=red framebufferFNV=%08x\n",
           (unsigned int)frameFNV);
}

DoomRpgEsp32MainMenuLoadResult
DoomRPG_esp32ActivateMainMenuLoad(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    uint32_t inputHash;
    uint32_t expectedHash;

    printf("\n=== Doom RPG ESP32 MENU_MAIN -> Load Game ===\n");

    /* MENU_MAIN load must never inherit an in-level presentation heartbeat.
     * Keep its hardware-validated map-flash path synchronous/sequence-only. */
    EspAssetPack_mapFlashSetProgressCallback(NULL);
    EspNativeTransitionPresentation_reset();
    printf("[MAINLOAD] TRANSITION-UI reset=yes mapFlashProgress=off\n");

    if (!EspNativeGameplaySave_mainSelectorReady() &&
        !DoomRPG_esp32MainMenuGraphicsBoundaryIsSafe(doomRpg)) {
        printf("[MAINLOAD] FAILED core/graphics boundary unavailable\n");
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_FATAL;
    }

    inputHash = DoomRPG_esp32MainMenuFramebufferHash(EspNativeRootOwners_live()->render);
    expectedHash = DoomRPG_esp32MainMenuSelectionFramebufferFNV(
        MAIN_LOAD_ITEM_INDEX);
    if (EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN ||
        EspNativeRootOwners_live()->menuSystem->selectedIndex != MAIN_LOAD_ITEM_INDEX ||
        EspNativeRootOwners_live()->doomCanvas->state != ST_MENU ||
        (!EspNativeGameplaySave_mainSelectorReady() && (expectedHash == 0U || inputHash != expectedHash))) {
        printf("[MAINLOAD] FAILED precondition menu=%d selected=%d state=%d framebuffer=%08x expected=%08x\n",
               EspNativeRootOwners_live()->menuSystem->menu,
               EspNativeRootOwners_live()->menuSystem->selectedIndex,
               EspNativeRootOwners_live()->doomCanvas->state,
               (unsigned int)inputHash,
               (unsigned int)expectedHash);
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_FATAL;
    }

    if (!EspNativeGameplaySave_mainSelectorActive()) {
        (void)EspNativeGameplaySave_mainSelectorBegin();
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_NO_SAVE;
    }
    if (!EspNativeGameplaySave_mainSelectorReady()) {
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_NO_SAVE;
    }
    if (!EspNativeGameplaySave_hasReadableCheckpoint()) {
        printf("[MAINLOAD] NO-SAVE missing-or-invalid; MENU_MAIN remains active\n");
        if (EspNativeGameplaySave_mainSelectorActive())
            EspNativeGameplaySave_mainSelectorReject();
        else showNoSaveFeedback(doomRpg);
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_NO_SAVE;
    }

    /* A valid slot is now selected. Stop the single SD title owner only
     * here, before checkpoint load and map/flash ownership. */
    EspEntranceMusic_stopMenuBeforeAction();
    if (!DoomRPG_esp32ReleaseMainMenuMemory(doomRpg)) {
        printf("[MAINLOAD] FAILED menu runtime cleanup\n");
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_FATAL;
    }

    if (!EspNativeGameplaySave_loadCheckpoint()) {
        printf("[MAINLOAD] FAILED checkpoint restore; attempting MENU_MAIN recovery\n");
        EspNativeTransitionPresentation_reset();
        if (DoomRPG_esp32MainMenuRecover(doomRpg, "load-restore-failed")) {
            EspNativeGameplaySave_mainSelectorFinish();
            return DOOMRPG_ESP32_MAIN_MENU_LOAD_RECOVERED;
        }
        return DOOMRPG_ESP32_MAIN_MENU_LOAD_FATAL;
    }

    EspNativeGameplaySave_mainSelectorFinish();
    EspNativeRootOwners_live()->menuSystem->menu = MENU_NONE;
    EspNativeRootOwners_live()->menuSystem->numItems = 0;
    EspNativeMainMenu_transitionCanvasState(EspNativeRootOwners_live()->doomCanvas, doomRpg, ST_PLAYING);

    printf("[MAINLOAD] READY checkpoint restored; intro=skipped session=resume-pending state=%d\n",
           EspNativeRootOwners_live()->doomCanvas->state);
    return DOOMRPG_ESP32_MAIN_MENU_LOAD_TRANSITIONED;
}
