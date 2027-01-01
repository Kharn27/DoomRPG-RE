#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_asset_pack.h"
#include "esp_main_menu_skin.h"
#include "esp_native_gameplay_hub.h"
#include "esp_arsenal_ui.h"
#include "esp_inventory_ui.h"

/* Native raw HUB leaf: internal close paths intentionally bypass SAVE routing. */
EspNativeGameplayHubStatus EspNativeGameplayHub_handleActionBase(uint8_t action);
#include "esp_native_gameplay_hub_content.h"
#include "esp_native_gameplay_hub_nonweapon.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_hub_theme.h"
#include "esp_native_gameplay_hub_touch_ui.h"
#include "esp_native_gameplay_hub_weapon_grid.h"
#include "esp_native_gameplay_hud.h"
#include "esp_player_view_state.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_indexed_bmp.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"

#define HUB_FONT_NAME "a.bmp"
#define HUB_FACE_NAME "p.bmp"
#define HUB_FONT_WIDTH 9U
#define HUB_FONT_HEIGHT 12U
#define HUB_FONT_ADVANCE 7
#define HUB_FONT_SOURCE_WIDTH 144U
#define HUB_FONT_SOURCE_HEIGHT 72U
#define HUB_FONT_TRANSPARENT 1U
#define HUB_TOP_Y 20U
#define HUB_HEIGHT 100U
#define HUB_BOTTOM_Y (HUB_TOP_Y + HUB_HEIGHT)
#define HUB_LAST_Y (HUB_BOTTOM_Y - 1U)
#define GAMEPLAY_BOTTOM_HUD_Y 100U
#define HUB_BAND_ROWS 20U
#define HUB_BAND_PIXELS (DOOMRPG_LOGICAL_WIDTH * HUB_BAND_ROWS)

#define HUB_MENU_LEFT 0U
#define HUB_MENU_TOP 0U
#define HUB_MENU_WIDTH 32U
#define HUB_MENU_HEIGHT 20U
#define HUB_MENU_RIGHT (HUB_MENU_LEFT + HUB_MENU_WIDTH - 1U)
#define HUB_MENU_BOTTOM (HUB_MENU_TOP + HUB_MENU_HEIGHT - 1U)
#define HUB_MENU_PIXELS (HUB_MENU_WIDTH * HUB_MENU_HEIGHT)
#define HUB_FACE_FRAMES 1U
#define HUB_FACE_FRAME 0U
#define HUB_MENU_BG ESP_HUB_COLOR_BG
#define HUB_MENU_BORDER ESP_HUB_COLOR_STEEL
#define HUB_MENU_INNER EspMainMenuSkin_uiAccent()

#if DOOMRPG_LOGICAL_WIDTH != 160 || DOOMRPG_LOGICAL_HEIGHT != 120
#error "Native gameplay hub is defined for the 160x120 logical framebuffer"
#endif

typedef struct EspNativeGameplayHubMenuOverlay_s {
    uint16_t underlay[HUB_MENU_PIXELS];
    uint32_t baselineZoneFNV;
    uint32_t paintedZoneFNV;
    uint32_t baselineHudBandsFNV;
    uint32_t baselineProtectedFNV;
    uint8_t active;
    uint8_t reserved[3];
} EspNativeGameplayHubMenuOverlay;

static EspNativeGameplayHubView hub;
#if ESP_ARSENAL_NATIVE
static uint8_t arsenalPhysical;
int EspArsenalUi_active(void){return arsenalPhysical && hub.active && hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS;}
#endif
static EspNativeGameplayHubMenuOverlay menuOverlay;
/* UI-only, not a gameplay owner; HUB remains the original 28-byte view. */
static uint8_t notebookOpen;
static uint8_t notebookPage;
#if ESP_INVENTORY_NATIVE
static uint8_t inventoryPhysical,inventoryRejected,inventoryFocus,inventoryBright,inventoryArmed;
static uint32_t inventoryPulseAt;
int EspHubHd_active(void){
    return inventoryPhysical&&hub.active&&hub.page!=ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS;
}
int EspInventoryUi_active(void){
    return EspHubHd_active()&&hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY&&!notebookOpen;
}
void EspHubHd_systemActive(int active){
    if(hub.active&&hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM)
        inventoryPhysical=active?1U:0U;
}
static void inventoryFallbackRow(const EspNativeGameplayPlayerState* p){
    const uint8_t row=EspInventoryUi_legacyRow(p,inventoryFocus);
    hub.selectedRow=row==ESP_INVENTORY_MISS?0U:row;
}
#endif

/* WPN is no longer an inventory tab. Only INV, STAT, SYS cycle. */
static uint8_t hubNextMenuPage(uint8_t page) {
    return page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY
               ? ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS
               : (page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS
                      ? ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM
                      : ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY);
}
static uint8_t hubPrevMenuPage(uint8_t page) {
    return page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY
               ? ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM
               : (page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM
                      ? ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS
                      : ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY);
}



static uint32_t fnv1aUpdate(uint32_t hash, const void* data, uint32_t bytes) {
    const uint8_t* p = (const uint8_t*)data;
    uint32_t i;
    if (p == NULL && bytes != 0U) return 0U;
    for (i = 0U; i < bytes; ++i) {
        hash ^= p[i];
        hash *= 16777619U;
    }
    return hash;
}

static uint32_t fnv1a32(const void* data, uint32_t bytes) {
    return fnv1aUpdate(2166136261U, data, bytes);
}

static int framebufferReady(void) {
    return Esp32PlatformVideo_framebuffer() != NULL &&
           Esp32PlatformVideo_framebufferSizeBytes() ==
               (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                   sizeof(uint16_t);
}

static uint32_t frameFNV(void) {
    const void* framebuffer = Esp32PlatformVideo_framebuffer();
    size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    size_t expected = (size_t)DOOMRPG_LOGICAL_WIDTH *
                      (size_t)DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
    if (framebuffer == NULL || bytes != expected) return 0U;
    return fnv1a32(framebuffer, (uint32_t)bytes);
}

static uint32_t hudBandsFNV(void) {
    const uint16_t* framebuffer =
        (const uint16_t*)Esp32PlatformVideo_framebuffer();
    uint32_t hash = 2166136261U;
    if (!framebufferReady()) return 0U;
    hash = fnv1aUpdate(hash, framebuffer,
                       HUB_BAND_PIXELS * (uint32_t)sizeof(uint16_t));
    return fnv1aUpdate(
        hash,
        framebuffer + GAMEPLAY_BOTTOM_HUD_Y * DOOMRPG_LOGICAL_WIDTH,
        HUB_BAND_PIXELS * (uint32_t)sizeof(uint16_t));
}

static uint32_t hudProtectedFNV(void) {
    const uint16_t* framebuffer =
        (const uint16_t*)Esp32PlatformVideo_framebuffer();
    if (!framebufferReady()) return 0U;
    return fnv1a32(
        framebuffer + GAMEPLAY_BOTTOM_HUD_Y * DOOMRPG_LOGICAL_WIDTH,
        HUB_BAND_PIXELS * (uint32_t)sizeof(uint16_t));
}

static uint32_t menuZoneFNV(const uint16_t* framebuffer) {
    uint32_t hash = 2166136261U;
    uint32_t y;
    if (framebuffer == NULL) return 0U;
    for (y = 0U; y < HUB_MENU_HEIGHT; ++y) {
        hash = fnv1aUpdate(
            hash,
            framebuffer + y * DOOMRPG_LOGICAL_WIDTH + HUB_MENU_LEFT,
            HUB_MENU_WIDTH * (uint32_t)sizeof(uint16_t));
    }
    return hash;
}

static int menuOverlayCapture(uint16_t* framebuffer) {
    uint32_t y;
    if (framebuffer == NULL || menuOverlay.active) return 0;
    memset(&menuOverlay, 0, sizeof(menuOverlay));
    menuOverlay.baselineHudBandsFNV = hudBandsFNV();
    menuOverlay.baselineProtectedFNV = hudProtectedFNV();
    if (menuOverlay.baselineHudBandsFNV == 0U ||
        menuOverlay.baselineProtectedFNV == 0U) return 0;
    for (y = 0U; y < HUB_MENU_HEIGHT; ++y) {
        memcpy(menuOverlay.underlay + y * HUB_MENU_WIDTH,
               framebuffer + y * DOOMRPG_LOGICAL_WIDTH + HUB_MENU_LEFT,
               HUB_MENU_WIDTH * sizeof(uint16_t));
    }
    menuOverlay.baselineZoneFNV =
        fnv1a32(menuOverlay.underlay, sizeof(menuOverlay.underlay));
    if (menuOverlay.baselineZoneFNV == 0U) {
        memset(&menuOverlay, 0, sizeof(menuOverlay));
        return 0;
    }
    menuOverlay.active = 1U;
    return 1;
}

static int menuOverlayRestore(uint16_t* framebuffer) {
    uint32_t y;
    uint32_t zoneFNV;
    if (!menuOverlay.active) return 1;
    if (framebuffer == NULL) return 0;
    for (y = 0U; y < HUB_MENU_HEIGHT; ++y) {
        memcpy(framebuffer + y * DOOMRPG_LOGICAL_WIDTH + HUB_MENU_LEFT,
               menuOverlay.underlay + y * HUB_MENU_WIDTH,
               HUB_MENU_WIDTH * sizeof(uint16_t));
    }
    zoneFNV = menuZoneFNV(framebuffer);
    if (zoneFNV != menuOverlay.baselineZoneFNV) return 0;
    menuOverlay.active = 0U;
    menuOverlay.paintedZoneFNV = 0U;
    return 1;
}

static int repaintGameplayHud(void) {
    const EspNativeGameplayHudState* retained = EspNativeGameplayHud_view();
    const EspNativeGameplayPlayerState* player =
        EspNativeGameplayPlayerState_view();
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayHudStats stats;

    memset(&stats, 0, sizeof(stats));
    if (retained == NULL || view == NULL ||
        view->active != 1U || view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0 || EspAssetPack_isOpen()) {
        return 0;
    }
    /* The full HUD is painted from a single current PlayerState snapshot,
     * including weapon, ammo type/count, HP, armor and settled compass.
     * Never overlay the partial compass here: the full painter already owns
     * those pixels. HUB-close repeats this same canonical full repaint and
     * insists on byte-exact bottom-band FNV equality before commit. */
    return EspNativeGameplayHud_repaintLive(
               retained, player, (uint8_t)view->viewAngle, &stats) ==
           ESP_NATIVE_GAMEPLAY_HUD_OK;
}

static void headerPixel(uint16_t* framebuffer, int x, int y, uint16_t color) {
    if (framebuffer == NULL || x < 0 || x >= DOOMRPG_LOGICAL_WIDTH ||
        y < 0 || y >= (int)HUB_TOP_Y) return;
    framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x] = color;
}

static void headerFill(uint16_t* framebuffer,
                       int left,
                       int top,
                       int right,
                       int bottom,
                       uint16_t color) {
    int x;
    int y;
    for (y = top; y <= bottom; ++y) {
        for (x = left; x <= right; ++x) headerPixel(framebuffer, x, y, color);
    }
}

static void menuPixel(uint16_t* framebuffer, int x, int y, uint16_t color) {
    if (framebuffer == NULL || x < (int)HUB_MENU_LEFT ||
        x > (int)HUB_MENU_RIGHT || y < (int)HUB_MENU_TOP ||
        y > (int)HUB_MENU_BOTTOM) return;
    framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x] = color;
}

static void menuFill(uint16_t* framebuffer,
                     int left,
                     int top,
                     int right,
                     int bottom,
                     uint16_t color) {
    int x;
    int y;
    for (y = top; y <= bottom; ++y) {
        for (x = left; x <= right; ++x) menuPixel(framebuffer, x, y, color);
    }
}

static void menuRect(uint16_t* framebuffer,
                     int left,
                     int top,
                     int right,
                     int bottom,
                     uint16_t color) {
    int x;
    int y;
    for (x = left; x <= right; ++x) {
        menuPixel(framebuffer, x, top, color);
        menuPixel(framebuffer, x, bottom, color);
    }
    for (y = top + 1; y < bottom; ++y) {
        menuPixel(framebuffer, left, y, color);
        menuPixel(framebuffer, right, y, color);
    }
}

static int drawText(const EspNativeIndexedBmp* font,
                    uint16_t* framebuffer,
                    const char* text,
                    int x,
                    int y,
                    EspNativeIndexedBmpStats* stats);
/* The three page names now live inside the upper 20px HUD as real tabs. */

static int paintHubHeader(const EspNativeIndexedBmp* font,
                          const EspNativeIndexedBmp* faces,
                           uint16_t* framebuffer,
                           EspNativeIndexedBmpStats* stats) {
    uint16_t faceHeight;
    int destinationX;
    int destinationY;
    if (!menuOverlay.active || font == NULL || faces == NULL ||
        framebuffer == NULL ||
        stats == NULL || faces->width == 0U || faces->height == 0U ||
        faces->height % HUB_FACE_FRAMES != 0U) return 0;
    faceHeight = (uint16_t)(faces->height / HUB_FACE_FRAMES);
    if (faces->width > HUB_MENU_WIDTH || faceHeight > HUB_MENU_HEIGHT ||
        HUB_FACE_FRAME >= HUB_FACE_FRAMES) return 0;

    headerFill(framebuffer, 0, 0, 159, 19, ESP_HUB_COLOR_PANEL);
    headerFill(framebuffer, 32, 18, 159, 19, ESP_HUB_COLOR_STEEL_DARK);
    menuFill(framebuffer, 0, 0, 31, 19, HUB_MENU_BG);
    menuRect(framebuffer, 0, 0, 31, 19, HUB_MENU_BORDER);
    menuRect(framebuffer, 1, 1, 30, 18, HUB_MENU_INNER);
    destinationX = ((int)HUB_MENU_WIDTH - (int)faces->width) / 2;
    destinationY = ((int)HUB_MENU_HEIGHT - (int)faceHeight) / 2;
    if (EspNativeIndexedBmp_blit(
            faces, framebuffer,
            DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT,
            0U, (uint16_t)(HUB_FACE_FRAME * faceHeight),
            faces->width, faceHeight,
            (int16_t)destinationX, (int16_t)destinationY,
            1U, stats) != ESP_NATIVE_INDEXED_BMP_OK) return 0;
    if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS) {
        EspNativeGameplayHubTouchUi_drawCrispText(
            framebuffer, "WEAPONS", 96, 6, ESP_HUB_COLOR_IVORY);
    } else if (!EspNativeGameplayHubTouchUi_paintHeaderTabs(
                   framebuffer, hub.page)) {
        return 0;
    }
    menuOverlay.paintedZoneFNV = menuZoneFNV(framebuffer);
    return menuOverlay.paintedZoneFNV != 0U &&
           menuOverlay.paintedZoneFNV != menuOverlay.baselineZoneFNV;
}

static const char* pageName(uint8_t page) {
    switch (page) {
    case ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY: return "inventory";
    case ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS: return "weapons";
    case ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS: return "status";
    case ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM: return "system";
    default: return "unknown";
    }
}


static void putPixel(uint16_t* framebuffer, int x, int y, uint16_t color) {
    if (framebuffer == NULL || x < 0 || x >= DOOMRPG_LOGICAL_WIDTH ||
        y < (int)HUB_TOP_Y || y >= (int)HUB_BOTTOM_Y) return;
    framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x] = color;
}

static void clearViewport(uint16_t* framebuffer) {
    uint32_t x;
    uint32_t y;
    if (framebuffer == NULL) return;
    for (y = HUB_TOP_Y; y < HUB_BOTTOM_Y; ++y) {
        for (x = 0U; x < DOOMRPG_LOGICAL_WIDTH; ++x) {
            framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x] = ESP_HUB_COLOR_BG;
        }
    }
}

static void drawBorder(uint16_t* framebuffer) {
    int x;
    int y;
    for (x = 0; x < DOOMRPG_LOGICAL_WIDTH; ++x) {
        putPixel(framebuffer, x, (int)HUB_TOP_Y, ESP_HUB_COLOR_STEEL);
        putPixel(framebuffer, x, (int)HUB_LAST_Y, ESP_HUB_COLOR_STEEL);
    }
    for (y = (int)HUB_TOP_Y; y <= (int)HUB_LAST_Y; ++y) {
        putPixel(framebuffer, 0, y, ESP_HUB_COLOR_STEEL);
        putPixel(framebuffer, DOOMRPG_LOGICAL_WIDTH - 1, y,
                 ESP_HUB_COLOR_STEEL);
    }
}

static int drawText(const EspNativeIndexedBmp* font,
                    uint16_t* framebuffer,
                    const char* text,
                    int x,
                    int y,
                    EspNativeIndexedBmpStats* stats) {
    const unsigned char* p = (const unsigned char*)text;
    if (font == NULL || framebuffer == NULL || text == NULL || stats == NULL ||
        y < 0 || y + (int)HUB_FONT_HEIGHT > (int)HUB_BOTTOM_Y) {
        return 0;
    }
    while (*p != '\0') {
        uint8_t c = *p++;
        if (c == ' ') {
            x += HUB_FONT_ADVANCE;
            continue;
        }
        if (c < 33U || c > 127U) return 0;
        {
            uint8_t glyph = (uint8_t)(c - 33U);
            uint16_t sourceX = (uint16_t)(HUB_FONT_WIDTH * (glyph & 0x0fU));
            uint16_t sourceY = (uint16_t)(HUB_FONT_HEIGHT * (glyph >> 4));
            if (EspNativeIndexedBmp_blit(font, framebuffer,
                                         DOOMRPG_LOGICAL_WIDTH,
                                         DOOMRPG_LOGICAL_HEIGHT,
                                         sourceX, sourceY,
                                         HUB_FONT_WIDTH, HUB_FONT_HEIGHT,
                                         (int16_t)x, (int16_t)y,
                                         HUB_FONT_TRANSPARENT,
                                         stats) != ESP_NATIVE_INDEXED_BMP_OK) {
                return 0;
            }
        }
        x += HUB_FONT_ADVANCE;
        if (x >= DOOMRPG_LOGICAL_WIDTH) break;
    }
    return 1;
}

/* Borrowed current-map EV_NOTE corpus. No second string owner: the maximum
 * underlying buffer is 512 bytes. Each page has four 20-character text rows,
 * with a permanent three-button footer (BACK / PREV / NEXT). */
#define HUB_NOTE_COLS 20U
#define HUB_NOTE_ROWS 4U
#define HUB_NOTE_FOOTER_TOP 101
static uint16_t notebookLineCount(const char* text, uint16_t length,
                                  const EspNativeIndexedBmp* font,
                                  uint16_t* fb, EspNativeIndexedBmpStats* stats,
                                  uint8_t page) {
    uint16_t offset = 0U;
    uint16_t row = 0U;
    if (text == NULL || length == 0U) return 0U;
    while (offset < length) {
        char line[HUB_NOTE_COLS + 1U];
        uint8_t col = 0U;
        memset(line, 0, sizeof(line));
        while (offset < length && col < HUB_NOTE_COLS &&
               text[offset] != '|' && text[offset] != '\n') {
            const unsigned char c = (unsigned char)text[offset++];
            line[col++] = c >= 32U && c <= 126U ? (char)c : '?';
        }
        if (offset < length &&
            (text[offset] == '|' || text[offset] == '\n' ||
             (col == HUB_NOTE_COLS && text[offset] == ' '))) {
            ++offset;
        }
        if (font != NULL && row / HUB_NOTE_ROWS == page) {
            if (!drawText(font, fb, line, 9,
                          49 + (int)(row % HUB_NOTE_ROWS) * 12, stats)) {
                return UINT16_MAX;
            }
        }
        ++row;
    }
    return row;
}

static uint8_t notebookPages(void) {
    uint16_t length = 0U;
    const char* text = EspNativeGameplayNotePrefix_text(&length);
    const uint16_t rows = notebookLineCount(text, length, NULL, NULL, NULL, 0U);
    return rows == 0U ? 1U : (uint8_t)((rows + HUB_NOTE_ROWS - 1U) / HUB_NOTE_ROWS);
}

static void notebookFill(uint16_t* framebuffer, int left, int top,
                         int right, int bottom, uint16_t color) {
    int x, y;
    for (y = top; y <= bottom; ++y) {
        for (x = left; x <= right; ++x) {
            putPixel(framebuffer, x, y, color);
        }
    }
}

static void notebookRect(uint16_t* framebuffer, int left, int top,
                         int right, int bottom, uint16_t color) {
    int x, y;
    for (x = left; x <= right; ++x) {
        putPixel(framebuffer, x, top, color);
        putPixel(framebuffer, x, bottom, color);
    }
    for (y = top + 1; y < bottom; ++y) {
        putPixel(framebuffer, left, y, color);
        putPixel(framebuffer, right, y, color);
    }
}

static int notebookButton(const EspNativeIndexedBmp* font,
                          uint16_t* framebuffer,
                          EspNativeIndexedBmpStats* stats,
                          int left, int right, const char* label,
                          int enabled) {
    const int textWidth = (int)strlen(label) * HUB_FONT_ADVANCE;
    const int textX = left + (right - left + 1 - textWidth) / 2;
    notebookFill(framebuffer, left, 101, right, 118,
                 enabled ? ESP_HUB_COLOR_PANEL_ALT : ESP_HUB_COLOR_PANEL);
    notebookRect(framebuffer, left, 101, right, 118,
                 enabled ? EspMainMenuSkin_uiAccent() : ESP_HUB_COLOR_STEEL_DARK);
    return drawText(font, framebuffer, label, textX, 104, stats);
}

static int paintNotebookContent(const EspNativeIndexedBmp* font,
                                uint16_t* framebuffer,
                                EspNativeIndexedBmpStats* stats) {
    char pageLabel[20];
    uint16_t length = 0U;
    const char* text = EspNativeGameplayNotePrefix_text(&length);
    const uint8_t pages = notebookPages();
    const int hasPrev = notebookPage > 0U;
    const int hasNext = (uint8_t)(notebookPage + 1U) < pages;
    int x, y;
    if (font == NULL || framebuffer == NULL || stats == NULL ||
        pages == 0U || notebookPage >= pages) return 0;

    /* Distinct readable page panel, progress strip and touch-sized footer.
     * All rendering is into the existing 160x120 framebuffer. */
    notebookFill(framebuffer, 1, 31, 158, 118, ESP_HUB_COLOR_BG);
    notebookFill(framebuffer, 4, 32, 155, 43, ESP_HUB_COLOR_PANEL);
    notebookRect(framebuffer, 4, 32, 155, 99, ESP_HUB_COLOR_STEEL);
    notebookFill(framebuffer, 5, 44, 154, 45, ESP_HUB_COLOR_STEEL_DARK);
    notebookFill(framebuffer, 5, 44,
                 5 + (int)((149U * (uint32_t)(notebookPage + 1U)) / pages),
                 45, EspMainMenuSkin_uiAccent());
    for (y = 49; y <= 96; ++y) {
        if (((y - 49) / 12) & 1) {
            for (x = 5; x <= 154; ++x) putPixel(framebuffer, x, y, ESP_HUB_COLOR_PANEL);
        }
    }
    if (!drawText(font, framebuffer, "NOTES", 9, 32, stats)) return 0;
    snprintf(pageLabel, sizeof(pageLabel), "%u/%u",
             (unsigned int)(notebookPage + 1U), (unsigned int)pages);
    if (!drawText(font, framebuffer, pageLabel, 115, 32, stats)) return 0;

    if (length == 0U) {
        if (!drawText(font, framebuffer, "NO NOTES YET", 9, 62, stats)) return 0;
    } else if (notebookLineCount(text, length, font, framebuffer, stats,
                                 notebookPage) == UINT16_MAX) {
        return 0;
    }
    if (!notebookButton(font, framebuffer, stats, 4, 49, "BACK", 1) ||
        !notebookButton(font, framebuffer, stats, 56, 103, "PREV", hasPrev) ||
        !notebookButton(font, framebuffer, stats, 110, 155, "NEXT", hasNext)) {
        return 0;
    }
    printf("[HUBNOTE] PAGE page=%u/%u textBytes=%u controls=BACK+PREV(%s)+NEXT(%s) owner=EV_NOTE copy=no mutation=no turn=no\n",
           (unsigned int)(notebookPage + 1U),
           (unsigned int)pages, (unsigned int)length,
           hasPrev ? "enabled" : "disabled",
           hasNext ? "enabled" : "disabled");
    return 1;
}

static int paintInventoryContent(const EspNativeGameplayPlayerState* player,
                                 const EspNativeIndexedBmp* font,
                                 uint16_t* framebuffer,
                                 EspNativeIndexedBmpStats* stats) {
    uint8_t count;
    if (player == NULL || font == NULL || framebuffer == NULL || stats == NULL) {
        return 0;
    }
    count = EspNativeGameplayHubNonWeapon_entryCount(player);
    if (count == 0U || hub.selectedRow >= count) return 0;
    return 1;
}

static EspNativeGameplayHubStatus paintCurrentPage(void) {
    EspNativeGameplayPlayerState before;
    EspNativeGameplayPlayerState after;
    EspNativeIndexedBmp font;
    EspNativeIndexedBmp faces;
    EspNativeIndexedBmpStats stats;
    uint16_t* framebuffer;
    uint32_t fnvBefore;
    uint32_t fnvAfter;
    uint32_t paintedFNV;
    uint32_t lowerHudBefore;
    uint32_t lowerHudAfter;
    uint32_t menuBefore;
    uint32_t menuAfter;
    int ok;

    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    memset(&font, 0, sizeof(font));
    memset(&faces, 0, sizeof(faces));
    memset(&stats, 0, sizeof(stats));
    if (hub.active == 0U || hub.page >= ESP_NATIVE_GAMEPLAY_HUB_PAGE_COUNT ||
        !EspNativeGameplayPlayerState_snapshot(&before) || before.active != 1U ||
        !menuOverlay.active) return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    fnvBefore = EspNativeGameplayPlayerState_fingerprint();
    if (fnvBefore == 0U || fnvBefore != hub.lastPlayerFNV || EspAssetPack_isOpen()) {
        return EspAssetPack_isOpen()
                   ? ESP_NATIVE_GAMEPLAY_HUB_PACK_BUSY
                   : ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (!framebufferReady()) return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    lowerHudBefore = hudProtectedFNV();
    menuBefore = menuZoneFNV(framebuffer);
    if (lowerHudBefore == 0U || menuBefore == 0U) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }

    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }
    if (EspNativeIndexedBmp_open(HUB_FONT_NAME, &font, &stats) !=
            ESP_NATIVE_INDEXED_BMP_OK ||
        font.width != HUB_FONT_SOURCE_WIDTH ||
        font.height != HUB_FONT_SOURCE_HEIGHT ||
        EspNativeIndexedBmp_open(HUB_FACE_NAME, &faces, &stats) !=
            ESP_NATIVE_INDEXED_BMP_OK) {
        EspAssetPack_close();
        return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }

    clearViewport(framebuffer);
    drawBorder(framebuffer);
    if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY) {
        ok = paintInventoryContent(&before, &font, framebuffer, &stats);
    }
    else if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS) {
        ok = 1;
    }
    else if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS) {
        /* STATUS is read-only. Its compact dashboard and typography are owned
         * by the shared HUB presentation layer below, not the legacy 9x12
         * content font used by interactive inventory rows. */
        ok = 1;
    }
    else if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM) {
        ok = 1;
    }
    else {
        ok = 0;
    }

    if (ok && !EspNativeGameplayHubTouchUi_paint(
                  framebuffer, hub.page, hub.selectedRow)) ok = 0;
    if (ok && hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY &&
        notebookOpen != 0U &&
        !paintNotebookContent(&font, framebuffer, &stats)) ok = 0;
    if (ok && !paintHubHeader(&font, &faces, framebuffer, &stats)) ok = 0;
    EspAssetPack_close();
    if (!ok || EspAssetPack_isOpen()) return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;

    fnvAfter = EspNativeGameplayPlayerState_fingerprint();
    lowerHudAfter = hudProtectedFNV();
    menuAfter = menuZoneFNV(framebuffer);
    if (!EspNativeGameplayPlayerState_snapshot(&after) ||
        fnvAfter != fnvBefore || memcmp(&before, &after, sizeof(before)) != 0 ||
        lowerHudAfter == 0U ||
        lowerHudAfter == menuOverlay.baselineProtectedFNV ||
        menuAfter == 0U || menuAfter != menuOverlay.paintedZoneFNV) {
        printf("[HUB] PAINT-DEFER page=%s player=%08x->%08x lowerHud=%08x->%08x baseline=%08x menuZone=%08x->%08x playerExact=%s lowerHudOwned=%s menuButtonExact=%s mutation=no turn=no\n",
               pageName(hub.page),
               (unsigned int)fnvBefore, (unsigned int)fnvAfter,
               (unsigned int)lowerHudBefore, (unsigned int)lowerHudAfter,
               (unsigned int)menuOverlay.baselineProtectedFNV,
               (unsigned int)menuBefore, (unsigned int)menuAfter,
               fnvAfter == fnvBefore ? "yes" : "NO",
               lowerHudAfter != menuOverlay.baselineProtectedFNV ? "yes" : "NO",
               menuAfter == menuOverlay.paintedZoneFNV ? "yes" : "NO");
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }

    paintedFNV = frameFNV();
    if (paintedFNV == 0U) return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
#if ESP_ARSENAL_NATIVE
    arsenalPhysical=0U;
    if(hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS)
        arsenalPhysical=EspArsenalUi_present(&before,hub.selectedRow,ESP_ARSENAL_MISS)?1U:0U;
#endif
#if ESP_INVENTORY_NATIVE
    /* SYSTEM is painted synchronously by the public checkpoint wrapper.
     * When arriving from a physical HUB page, do not flash its logical
     * placeholder in between. The wrapper still owns the fallback draw. */
    const int deferSystemPresent=inventoryPhysical&&hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM;
    inventoryPhysical=inventoryArmed=0U;
    if(hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY&&!notebookOpen&&!inventoryRejected){
        inventoryBright=1U;inventoryPulseAt=0U;
        inventoryPhysical=EspInventoryUi_present(&before,inventoryFocus,ESP_INVENTORY_MISS,1U)?1U:0U;
        if(!inventoryPhysical)inventoryRejected=1U;
    }else if(hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY&&notebookOpen){
        uint16_t noteLength=0U;
        (void)EspNativeGameplayNotePrefix_text(&noteLength);
        inventoryPhysical=EspNotebookUi_present(framebuffer,notebookPage,notebookPages(),noteLength!=0U)?1U:0U;
    }else if(hub.page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS){
        inventoryPhysical=EspHubHd_present(&before,hub.page,NULL)?1U:0U;
    }
    if (!EspHubHd_active() && !deferSystemPresent)
#endif
    if (!EspArsenalUi_active() && !Esp32PlatformVideo_present()) {
        return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }
    ++hub.paints;
    hub.lastPlayerFNV = fnvAfter;
    hub.lastFrameFNV = paintedFNV;
    printf("[HUB] FRAME paint=%u page=%s row=%u frame=%08x viewport=160x100/y20..119 lowerHud=%08x owned=yes menuButton=hand asset=p.bmp frame=%u menuZone=%08x underlayBytes=%u reads=%u bytes=%u playerFNV=%08x exact=yes packClosed=yes presented=1 mutation=no turn=no\n",
           (unsigned int)hub.paints, pageName(hub.page),
           (unsigned int)hub.selectedRow, (unsigned int)paintedFNV,
           (unsigned int)lowerHudAfter, (unsigned int)HUB_FACE_FRAME,
           (unsigned int)menuAfter, (unsigned int)sizeof(menuOverlay.underlay),
           (unsigned int)stats.packReads, (unsigned int)stats.bytesRead,
           (unsigned int)fnvAfter);
    return ESP_NATIVE_GAMEPLAY_HUB_OK;
}

#if ESP_INVENTORY_NATIVE
/* On failed physical draw, restore the existing logical menu and its touch
 * projection, then stay logical for the remainder of this HUB session. */
static EspNativeGameplayHubStatus inventoryFallback(const EspNativeGameplayPlayerState* p){
    inventoryPhysical=inventoryArmed=0U;inventoryRejected=1U;inventoryFallbackRow(p);
    return paintCurrentPage()==ESP_NATIVE_GAMEPLAY_HUB_OK?
        ESP_NATIVE_GAMEPLAY_HUB_REDRAWN:ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
}
void EspInventoryUi_service(uint32_t now){
    EspNativeGameplayPlayerState p;
    if(!EspInventoryUi_active()||EspAssetPack_isOpen())return;
    if(!inventoryPulseAt){inventoryPulseAt=now;return;}
    if((uint32_t)(now-inventoryPulseAt)<500U)return;
    if(!EspNativeGameplayPlayerState_snapshot(&p)||p.active!=1U||
       EspNativeGameplayPlayerState_fingerprint()!=hub.lastPlayerFNV)return;
    inventoryPulseAt=now;inventoryBright=!inventoryBright;
    if(!EspInventoryUi_present(&p,inventoryFocus,inventoryFocus,inventoryBright)){
        /* The normal resident error/recovery path remains responsible for
         * returning to the world if the logical redraw cannot be composed. */
        const uint8_t priorRow=hub.selectedRow;
        if(inventoryFallback(&p)!=ESP_NATIVE_GAMEPLAY_HUB_REDRAWN){
            hub.selectedRow=priorRow;
            (void)Esp32PlatformVideo_present();
        }
    }
}
#endif

void EspNativeGameplayHub_reset(void) {
#if ESP_INVENTORY_NATIVE
    inventoryPhysical=inventoryRejected=inventoryArmed=0U;inventoryFocus=ESP_INVENTORY_NOTEBOOK;
    inventoryBright=1U;inventoryPulseAt=0U;
#endif
#if ESP_ARSENAL_NATIVE
    arsenalPhysical=0U;
#endif
    uint16_t* framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (menuOverlay.active && framebufferReady()) {
        (void)menuOverlayRestore(framebuffer);
        (void)repaintGameplayHud();
    }
    memset(&menuOverlay, 0, sizeof(menuOverlay));
    memset(&hub, 0, sizeof(hub));
    notebookOpen = 0U;
    notebookPage = 0U;
}

int EspNativeGameplayHub_isActive(void) {
    return hub.active != 0U;
}

int EspNativeGameplayHub_notebookOpen(void) {
    return hub.active != 0U &&
           hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY &&
           notebookOpen != 0U;
}

const EspNativeGameplayHubView* EspNativeGameplayHub_view(void) {
    return &hub;
}

static EspNativeGameplayHubStatus openPage(uint8_t firstPage) {
    EspNativeGameplayPlayerState player;
    EspNativeGameplayHubStatus status;
    uint16_t* framebuffer;
    uint32_t playerFNV;
    memset(&player, 0, sizeof(player));
    if (hub.active != 0U ||
        (firstPage != ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY &&
         firstPage != ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS))
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    if (EspAssetPack_isOpen()) return ESP_NATIVE_GAMEPLAY_HUB_PACK_BUSY;
    if (!EspNativeGameplayPlayerState_snapshot(&player) || player.active != 1U) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    playerFNV = EspNativeGameplayPlayerState_fingerprint();
    if (playerFNV == 0U || !framebufferReady()) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    /*
     * The world can enter the HUB with an older/partially refreshed lower
     * HUD even though PlayerState already holds the newest HP/armor/ammo.
     * The CYD showed this as baseline 478495be versus live 7ac03eca:
     * unchanged-player MENU closes then failed exactBottom and fell back to
     * HUB-RECOVER. Canonicalize *before* capturing the reference. The HUB
     * immediately owns both HUD bands, so there is no extra presentation.
     *
     * Do not weaken the close comparison or accept an idempotence-only
     * substitute: the baseline and every clean close must match the same
     * current native PlayerState pixels. No buffer, persistent owner, RNG
     * consumption or world-turn mutation is introduced here.
     */
    {
        const uint32_t beforeBottom = hudProtectedFNV();
        uint32_t canonicalBottom;
        if (beforeBottom == 0U || !repaintGameplayHud())
            return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        canonicalBottom = hudProtectedFNV();
        if (canonicalBottom == 0U) return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        if (beforeBottom != canonicalBottom) {
            printf("[HUBHUD] BASELINE-PRIME displayed=%08x canonical=%08x source=live-player repaint=before-capture allocation=no\n",
                   (unsigned int)beforeBottom, (unsigned int)canonicalBottom);
        }
    }
    if (!menuOverlayCapture(framebuffer)) return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;

    ++hub.opens;
#if ESP_INVENTORY_NATIVE
    inventoryPhysical=inventoryRejected=inventoryArmed=0U;inventoryFocus=ESP_INVENTORY_NOTEBOOK;
    inventoryBright=1U;inventoryPulseAt=0U;
#endif
    hub.selectedRow = firstPage == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS &&
                              player.weapon < ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_COUNT
                          ? player.weapon : 0U;
    hub.page = firstPage;
    notebookOpen = 0U;
    notebookPage = 0U;
    hub.playerFNVAtOpen = playerFNV;
    hub.lastPlayerFNV = playerFNV;
    hub.weaponAtOpen = player.weapon;
    hub.active = 1U;
    status = paintCurrentPage();
    if (status != ESP_NATIVE_GAMEPLAY_HUB_OK) {
        (void)menuOverlayRestore(framebuffer);
        (void)repaintGameplayHud();
        memset(&menuOverlay, 0, sizeof(menuOverlay));
        hub.active = 0U;
        return status;
    }

    printf("[HUB] OPEN n=%u mode=inventory+status+system+hud-weapon-grid page=%s menuPages=3 standaloneWeapons=%s viewport=160x100/y20..119 header=industrial menuButton=hand asset=p.bmp frame=%u menuUnderlayBytes=%u lowerHud=hidden-until-close ownerBytes=%u playerStateBytes=%u playerFNV=%08x weapon=%u weapons=%03x ammo=%02u/%02u/%02u/%02u/%02u/%02u items=%02u/%02u/%02u/%02u/%02u keys=%08lx credits=%lu mutation=no turn=no packClosed=yes\n",
           (unsigned int)hub.opens, pageName(hub.page),
           firstPage == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS ? "yes" : "no",
           (unsigned int)HUB_FACE_FRAME,
           (unsigned int)sizeof(menuOverlay.underlay),
           (unsigned int)sizeof(hub), (unsigned int)sizeof(player),
           (unsigned int)playerFNV, (unsigned int)player.weapon,
           (unsigned int)(player.weapons & 0x0fffU),
           (unsigned int)player.ammo[0], (unsigned int)player.ammo[1],
           (unsigned int)player.ammo[2], (unsigned int)player.ammo[3],
           (unsigned int)player.ammo[4], (unsigned int)player.ammo[5],
           (unsigned int)player.inventory[0], (unsigned int)player.inventory[1],
           (unsigned int)player.inventory[2], (unsigned int)player.inventory[3],
           (unsigned int)player.inventory[4],
           (unsigned long)player.keys, (unsigned long)player.credits);
    return ESP_NATIVE_GAMEPLAY_HUB_OK;
}

EspNativeGameplayHubStatus EspNativeGameplayHub_open(void) {
    return openPage(ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY);
}

EspNativeGameplayHubStatus EspNativeGameplayHub_openWeapons(void) {
    return openPage(ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS);
}

static EspNativeGameplayHubStatus handleInventorySelect(void) {
    EspNativeGameplayPlayerState before;
    EspNativeGameplayPlayerState after;
    EspNativeGameplayPlayerState actual;
    EspNativeGameplayHubInventoryEntry entry;
    EspNativeGameplayHubStatus closeStatus;
    uint8_t count;
    uint8_t subtype;
    uint8_t type;
    uint8_t slot;
    uint16_t tile;
    int32_t parm = 0;
    uint16_t heal;
    uint16_t armorGain;
    uint8_t hpBefore, armorBefore, maxHp, maxArmor;
    uint16_t nextHp, nextArmor;
    uint32_t fnvBefore, fnvAfter;

    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    memset(&actual, 0, sizeof(actual));
    memset(&entry, 0, sizeof(entry));
    if (!EspNativeGameplayPlayerState_snapshot(&before) ||
        before.active != 1U || EspAssetPack_isOpen()) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    count = EspNativeGameplayHubNonWeapon_entryCount(&before);
    if (count == 0U || hub.selectedRow >= count ||
        !EspNativeGameplayHubNonWeapon_entryAt(&before, hub.selectedRow, &entry)) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    if (entry.kind == ESP_NATIVE_GAMEPLAY_HUB_ENTRY_NOTEBOOK) {
        notebookOpen = 1U;
        notebookPage = 0U;
        if (paintCurrentPage() != ESP_NATIVE_GAMEPLAY_HUB_OK) {
            notebookOpen = 0U;
            return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
        }
        printf("[HUBNOTE] OPEN entries=%u text=existing-map-owner turn=no mutation=no\n",
               (unsigned int)count);
        return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
    }
    if (entry.kind != ESP_NATIVE_GAMEPLAY_HUB_ENTRY_ITEM ||
        entry.sourceId > 2U) {
        printf("[HUB] SELECT-DEFER page=inventory entry=%u kind=%s source=%u cause=unsupported-entry mutation=no turn=no\n",
               (unsigned int)hub.selectedRow,
               EspNativeGameplayHubContent_inventoryKindName(entry.kind),
               (unsigned int)entry.sourceId);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }

    slot = entry.sourceId;
    /* Check live state again at the shared transaction boundary, including
     * the logical fallback. A refused heal owns no turn or consumption. */
    if (!EspInventoryUi_canUse(&before, slot)) {
        printf("[HUBITEM] DEFER slot=%u reason=empty-or-full mutation=no turn=no\n",
               (unsigned int)slot);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }
    subtype = (uint8_t)(25U + slot);
    if (before.inventory[slot] == 0U ||
        !EspEntityDefTypeCatalog_findTileIndex(4U, subtype, &tile) ||
        !EspEntityDefTypeCatalog_getMetadata(tile, &type, &subtype, &parm) ||
        type != 4U || subtype != (uint8_t)(25U + slot) ||
        (slot < 2U && (parm <= 0 || parm > 200))) {
        printf("[HUBITEM] DEFER slot=%u reason=metadata-or-count mutation=no turn=no\n",
               (unsigned int)slot);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }

    if (!EspNativeGameplayMonsterTurn_canRequestPassTurn()) {
        printf("[HUBITEM] DEFER slot=%u reason=turn-producer-busy mutation=no turn=no\n",
               (unsigned int)slot);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }

    hpBefore = (uint8_t)(before.param1 & 0xffU);
    maxHp = (uint8_t)((before.param1 >> 8) & 0xffU);
    armorBefore = (uint8_t)((before.param1 >> 16) & 0xffU);
    maxArmor = (uint8_t)((before.param1 >> 24) & 0xffU);
    heal = slot == 2U ? 200U : (uint16_t)parm;
    armorGain = slot == 2U ? 200U : 0U;
    nextHp = (uint16_t)hpBefore + heal;
    nextArmor = (uint16_t)armorBefore + armorGain;
    if (nextHp > maxHp) nextHp = maxHp;
    if (nextArmor > maxArmor) nextArmor = maxArmor;

    fnvBefore = EspNativeGameplayPlayerState_fingerprint();
    after = before;
    --after.inventory[slot];
    after.param1 = (before.param1 & 0xff000000U) |
                   ((uint32_t)nextArmor << 16) |
                   ((uint32_t)maxHp << 8) | nextHp;
    if (!EspNativeGameplayPlayerState_restore(&after) ||
        !EspNativeGameplayPlayerState_snapshot(&actual) ||
        memcmp(&actual, &after, sizeof(actual)) != 0 ||
        (fnvAfter = EspNativeGameplayPlayerState_fingerprint()) == 0U ||
        fnvAfter == fnvBefore) {
        (void)EspNativeGameplayPlayerState_restore(&before);
        printf("[HUBITEM] ROLLBACK slot=%u reason=player-state-verify\n",
               (unsigned int)slot);
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }

    /* Close the full-screen HUB before requesting the one original gameplay
     * turn. No stale inventory list or stale HUD remains visible. */
    hub.lastPlayerFNV = fnvAfter;
    closeStatus = EspNativeGameplayHub_handleActionBase(
        ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN);
    if (closeStatus != ESP_NATIVE_GAMEPLAY_HUB_CLOSED) {
        const int restored = EspNativeGameplayPlayerState_restore(&before) &&
                             EspNativeGameplayPlayerState_fingerprint() == fnvBefore;
        hub.lastPlayerFNV = fnvBefore;
        printf("[HUBITEM] ROLLBACK slot=%u reason=hub-close status=%s playerExact=%s\n",
               (unsigned int)slot, EspNativeGameplayHub_statusName(closeStatus),
               restored ? "yes" : "NO");
        return restored ? ESP_NATIVE_GAMEPLAY_HUB_NOT_READY
                        : ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }
    printf("[HUBITEM] COMMIT slot=%u subtype=%u parm=%ld qty=%u->%u hp=%u->%u armor=%u->%u playerFNV=%08x->%08x hub=closed sound=deferred turn=request-next\n",
           (unsigned int)slot, (unsigned int)subtype, (long)parm,
           (unsigned int)before.inventory[slot],
           (unsigned int)after.inventory[slot],
           (unsigned int)hpBefore, (unsigned int)nextHp,
           (unsigned int)armorBefore, (unsigned int)nextArmor,
           (unsigned int)fnvBefore, (unsigned int)fnvAfter);
    return ESP_NATIVE_GAMEPLAY_HUB_ITEM_USED;
}

#if ESP_ARSENAL_NATIVE
static EspNativeGameplayHubStatus previewArsenal(uint8_t target){
    EspNativeGameplayPlayerState p;
    const uint8_t prior=hub.selectedRow;
    if(target>=12U||!EspNativeGameplayPlayerState_snapshot(&p)||
       EspNativeGameplayPlayerState_fingerprint()!=hub.lastPlayerFNV)return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    if(prior==target)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    if(!EspArsenalUi_present(&p,target,prior)){
        arsenalPhysical=0U;
        hub.selectedRow=p.weapon; // logical backup was composed at open
        // The intact logical frame is the fallback authority.
        return Esp32PlatformVideo_present()?ESP_NATIVE_GAMEPLAY_HUB_REDRAWN:ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }
    hub.selectedRow=target;
    printf("[ARSENAL] FOCUS weapon=%u owned=%u mutation=no turn=no\n",(unsigned)target,(unsigned)((p.weapons>>target)&1U));
    return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
}
#endif
static EspNativeGameplayHubStatus handleWeaponGridSelect(void) {
    EspNativeGameplayPlayerState before;
    EspNativeGameplayPlayerState after;
    EspNativeGameplayPlayerState expected;
    EspNativeGameplayHubStatus status;
    uint32_t fnvBefore;
    uint32_t fnvAfter;
    uint8_t target = hub.selectedRow;
    uint8_t changed = 0U;
    uint8_t shouldChange;
    uint8_t beforeRow;

    if (EspAssetPack_isOpen()) return ESP_NATIVE_GAMEPLAY_HUB_PACK_BUSY;
    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    memset(&expected, 0, sizeof(expected));
    if (!EspNativeGameplayPlayerState_snapshot(&before) || before.active != 1U) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    fnvBefore = EspNativeGameplayPlayerState_fingerprint();
    if (fnvBefore == 0U || fnvBefore != hub.lastPlayerFNV) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    (void)EspNativeGameplayHubTouchUi_consumedWeaponTarget(&target);
    if (target >= ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_COUNT) {
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    if ((before.weapons & (uint16_t)(1U << target)) == 0U) {
        printf("[HUBWEAPON] GRID-DEFER target=%u weapon=%u owned=no cause=not-owned mutation=no turn=no\n",
               (unsigned int)target, (unsigned int)before.weapon);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }

    shouldChange = before.weapon == target ? 0U : 1U;
    expected = before;
    expected.weapon = target;
    if (!EspNativeGameplayPlayerState_selectOwnedWeapon(target, &changed)) {
        printf("[HUBWEAPON] GRID-DEFER target=%u weapon=%u owned=yes cause=invalid-selection mutation=no turn=no\n",
               (unsigned int)target, (unsigned int)before.weapon);
        return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }
    fnvAfter = EspNativeGameplayPlayerState_fingerprint();
    if (!EspNativeGameplayPlayerState_snapshot(&after) || fnvAfter == 0U ||
        changed != shouldChange || memcmp(&expected, &after, sizeof(after)) != 0 ||
        (changed == 0U && fnvAfter != fnvBefore)) {
        int restored = EspNativeGameplayPlayerState_restore(&before) &&
                       EspNativeGameplayPlayerState_fingerprint() == fnvBefore;
        printf("[HUBWEAPON] GRID-ROLLBACK target=%u changed=%u/%u playerFNV=%08x->%08x restored=%s turn=no\n",
               (unsigned int)target, (unsigned int)changed,
               (unsigned int)shouldChange, (unsigned int)fnvBefore,
               (unsigned int)fnvAfter, restored ? "exact" : "FAILED");
        return restored ? ESP_NATIVE_GAMEPLAY_HUB_NOT_READY
                        : ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }

    /* Valid owned cell (even already equipped) closes the standalone grid
     * immediately, without intermediate painting or advancing monster turns.
     * Rejects unowned cells above before mutating any owner. */
    beforeRow = hub.selectedRow;
    hub.selectedRow = target;
    hub.lastPlayerFNV = fnvAfter;
    status = EspNativeGameplayHub_handleActionBase(
        ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN);
    if (status != ESP_NATIVE_GAMEPLAY_HUB_CLOSED) {
        const int restored = EspNativeGameplayPlayerState_restore(&before) &&
                             EspNativeGameplayPlayerState_fingerprint() == fnvBefore;
        hub.selectedRow = beforeRow;
        if (restored) hub.lastPlayerFNV = fnvBefore;
        printf("[HUBWEAPON] GRID-CLOSE-ROLLBACK target=%u changed=%u status=%s playerExact=%s turn=no\n",
               (unsigned int)target, (unsigned int)changed,
               EspNativeGameplayHub_statusName(status),
               restored ? "yes" : "NO");
        return restored ? ESP_NATIVE_GAMEPLAY_HUB_NOT_READY
                        : ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    }
    printf("[HUBWEAPON] GRID-SELECT-CLOSE target=%u weapon=%u->%u changed=%s playerFNV=%08x->%08x owned=yes worldRedraw=resident-on-close turn=no\n",
           (unsigned int)target, (unsigned int)before.weapon,
           (unsigned int)after.weapon, changed ? "yes" : "no",
           (unsigned int)fnvBefore, (unsigned int)fnvAfter);
    return ESP_NATIVE_GAMEPLAY_HUB_CLOSED;
}

EspNativeGameplayHubStatus EspNativeGameplayHub_handleActionBase(uint8_t action) {
    EspNativeGameplayHubStatus status;
    EspNativeGameplayPlayerState player;
    uint16_t* framebuffer;
    uint32_t playerFNV;
    uint32_t restoredHudBands;
    uint32_t expectedHudBands;
    uint32_t restoredProtected;
    uint32_t expectedProtected;
    uint8_t beforeRow;
    uint8_t beforePage;
    uint8_t touchedPage;
    uint8_t touchedInventoryRow;
    uint8_t inventoryEntries;
    int menuRestored;
    int hudRepainted;
    int touchDirect;

    if (hub.active == 0U) return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;

    if (EspNativeGameplayHub_notebookOpen()) {
        uint8_t beforePageNum = notebookPage;
        if (action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT ||
            action == ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN) {
            /* BACK returns to inventory. The global MENU button must still
             * close the entire HUB, rather than acting like a second BACK. */
#if ESP_INVENTORY_NATIVE
            if(action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT&&EspHubHd_active())EspHubHd_backFeedback();
#endif
            notebookOpen = 0U;
        } else if (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK) {
            if (notebookPage + 1U >= notebookPages()) return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
            ++notebookPage;
        } else if (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD) {
            if (notebookPage == 0U) return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
            --notebookPage;
        } else if (action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT ||
                   action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT) {
            notebookOpen = 0U;
        } else {
            return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
        }
        if (action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT &&
            action != ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT &&
            action != ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN) {
            status = paintCurrentPage();
            if (status != ESP_NATIVE_GAMEPLAY_HUB_OK) {
                notebookOpen = 1U;
                notebookPage = beforePageNum;
                return status;
            }
            printf("[HUBNOTE] NAV page=%u open=%u action=%u worldMutation=no turn=no\n",
                   (unsigned int)(notebookPage + 1U),
                   (unsigned int)notebookOpen, (unsigned int)action);
            return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
        }
    }

    if (action == ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN) {
        const char* sessionMutation;
        const char* hudExact;
        uint32_t exactBottomTarget;
        int itemMutation;
        int weaponMutation;
        int playerExact;
        playerFNV = EspNativeGameplayPlayerState_fingerprint();
        memset(&player, 0, sizeof(player));
        if (!EspNativeGameplayPlayerState_snapshot(&player) || player.active != 1U) {
            return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        }
        framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
        expectedHudBands = menuOverlay.baselineHudBandsFNV;
        expectedProtected = menuOverlay.baselineProtectedFNV;
        menuRestored = framebufferReady() && menuOverlayRestore(framebuffer);
        hub.active = 0U;
#if ESP_INVENTORY_NATIVE
        inventoryPhysical=0U;
#endif
#if ESP_ARSENAL_NATIVE
        arsenalPhysical=0U;
#endif
        hudRepainted = menuRestored && repaintGameplayHud();
        restoredHudBands = hudBandsFNV();
        restoredProtected = hudProtectedFNV();
        playerExact = playerFNV != 0U && playerFNV == hub.lastPlayerFNV;
        weaponMutation = player.weapon != hub.weaponAtOpen;
        itemMutation = !weaponMutation && playerFNV != hub.playerFNVAtOpen;
        sessionMutation = weaponMutation ? "weapon-only" :
                          itemMutation ? "consumable" : "no";
        /* A HUB weapon selection changes the lower HUD ammo glyph/count,
         * just as a medkit changes its health/armor. Comparing either freshly
         * rebuilt HUD to the pre-HUB framebuffer hash is invalid. Repaint
         * once more and demand pixel-exact idempotence of the current native
         * PlayerState -> HUD view, including the live ammo-type mapping.
         * Purely navigational HUB closes must still match their original
         * baseline exactly. No framebuffer copy, relaxed mismatch guard or
         * extra owner is introduced. */
        exactBottomTarget = expectedProtected;
        if ((weaponMutation || itemMutation) && hudRepainted) {
            const int replayOk = repaintGameplayHud();
            exactBottomTarget = hudProtectedFNV();
            if (!replayOk || exactBottomTarget == 0U ||
                exactBottomTarget != restoredProtected) {
                hudRepainted = 0;
                printf("[HUBHUD] REBASE-FAILED reason=%s originalBottom=%08x firstBottom=%08x secondBottom=%08x replay=%s failClosed=yes\n",
                       sessionMutation,
                       (unsigned int)expectedProtected,
                       (unsigned int)restoredProtected,
                       (unsigned int)exactBottomTarget,
                       replayOk ? "yes" : "NO");
            }
        }
        /* Whole-band FNV contains the top bar, whose live feedback/timer
         * owner is deliberately re-composed in restoreWorldAfterHub(). Only
         * the bottom HUD is byte-exact at this boundary. Do not label this
         * expected intermediate state as a mismatch or falsely claim the
         * whole HUD is already restored. */
        hudExact = restoredHudBands != 0U &&
                   restoredHudBands == expectedHudBands ? "yes" :
                   (hudRepainted && restoredProtected != 0U &&
                    restoredProtected == exactBottomTarget)
                       ? "topbar-pending"
                       : "NO";
        ++hub.closes;
        printf("[HUB] CLOSE n=%u page=%s playerFNV=%08x->%08x expected=%08x exact=%s weapon=%u->%u sessionMutation=%s turn=no worldRedraw=pending fullScreenHub=yes menuUnderlayRestore=%s hudRepaint=%s hudBands=%08x expectedHud=%08x exactHud=%s hudBottom=%08x expectedBottom=%08x exactBottom=%s topBar=recompose-on-world-redraw packClosed=%s\n",
               (unsigned int)hub.closes, pageName(hub.page),
               (unsigned int)hub.playerFNVAtOpen, (unsigned int)playerFNV,
               (unsigned int)hub.lastPlayerFNV, playerExact ? "yes" : "NO",
               (unsigned int)hub.weaponAtOpen, (unsigned int)player.weapon,
               sessionMutation, menuRestored ? "exact" : "FAILED",
               hudRepainted ? "yes" : "FAILED",
               (unsigned int)restoredHudBands, (unsigned int)expectedHudBands,
               hudExact,
               (unsigned int)restoredProtected,
               (unsigned int)exactBottomTarget,
               restoredProtected != 0U &&
                       restoredProtected == exactBottomTarget
                   ? "yes" : "NO",
               EspAssetPack_isOpen() ? "NO" : "yes");
        return (playerExact && menuRestored && hudRepainted &&
                restoredProtected != 0U &&
                restoredProtected == exactBottomTarget &&
                !EspAssetPack_isOpen())
                   ? ESP_NATIVE_GAMEPLAY_HUB_CLOSED
                   : ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
    }

    if (action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT) {
        if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS) {
#if ESP_ARSENAL_NATIVE
            if(EspArsenalUi_active()){
                const EspNativeGameplayInputState* input=EspNativeGameplayInput_peek();
                if(!input||!input->active||input->pending||input->action!=ESP_NATIVE_GAMEPLAY_ACTION_SELECT||input->zone!=ESP_NATIVE_GAMEPLAY_ZONE_SELECT)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
                const uint8_t hit=EspArsenalUi_hit(input->logicalX,input->logicalY);
                if(hit<12U)return previewArsenal(hit);
                if(hit!=ESP_ARSENAL_CONFIRM)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
            }
#endif
            return handleWeaponGridSelect();
        }
        if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY) {
#if ESP_INVENTORY_NATIVE
            if(EspInventoryUi_active()){
                const EspNativeGameplayInputState* input=EspNativeGameplayInput_peek();
                if(!input||!input->active||input->pending||input->action!=ESP_NATIVE_GAMEPLAY_ACTION_SELECT||
                   input->zone!=ESP_NATIVE_GAMEPLAY_ZONE_SELECT)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
                const uint8_t hit=EspInventoryUi_hit(input->logicalX,input->logicalY);
                if(!EspNativeGameplayPlayerState_snapshot(&player)||player.active!=1U||
                   EspNativeGameplayPlayerState_fingerprint()!=hub.lastPlayerFNV||EspAssetPack_isOpen())
                    return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
                const uint8_t prior=inventoryFocus;
                const uint8_t tap=EspInventoryUi_tap(&player,hit,&inventoryFocus,&inventoryArmed);
                if(tap==ESP_INVENTORY_TAP_FOCUS){
                    inventoryBright=1U;inventoryPulseAt=0U;
                    if(!EspInventoryUi_present(&player,inventoryFocus,prior,1U))
                        return inventoryFallback(&player);
                    printf("[INVENTORY] FOCUS slot=%u armed=%u mutation=no turn=no\n",
                           (unsigned)inventoryFocus,(unsigned)inventoryArmed);
                    return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
                }
                if(tap!=ESP_INVENTORY_TAP_ACTIVATE)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
                printf("[INVENTORY] CONFIRM slot=%u source=%s\n",(unsigned)inventoryFocus,
                       hit==ESP_INVENTORY_USE?"footer":"second-tap");
                const uint8_t row=EspInventoryUi_legacyRow(&player,inventoryFocus);
                if(row==ESP_INVENTORY_MISS)return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
                hub.selectedRow=row;
            }
#endif
            return handleInventorySelect();
        }
        printf("[HUB] SELECT-DEFER page=%s row=%u cause=unsupported-page mutation=no turn=no\n",
               pageName(hub.page), (unsigned int)hub.selectedRow);
        return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
    }

    if (action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT ||
        action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT) {
        if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS) {
            return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
        }
        beforePage = hub.page;
        beforeRow = hub.selectedRow;
        memset(&player, 0, sizeof(player));
        if (!EspNativeGameplayPlayerState_snapshot(&player) || player.active != 1U) {
            return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        }
        touchDirect =
            EspNativeGameplayHubTouchUi_consumedPageTarget(&touchedPage);
        if (touchDirect) {
            hub.page = touchedPage;
        }
        else if (action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT) {
            hub.page = hubPrevMenuPage(hub.page);
        }
        else {
            hub.page = hubNextMenuPage(hub.page);
        }
        if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_WEAPONS) {
            hub.selectedRow = player.weapon < ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_COUNT
                                  ? player.weapon
                                  : 0U;
        }
        else {
            hub.selectedRow = 0U;
        }
        status = paintCurrentPage();
        if (status != ESP_NATIVE_GAMEPLAY_HUB_OK) {
            hub.page = beforePage;
            hub.selectedRow = beforeRow;
            return status;
        }
        printf("[HUB] PAGE page=%s->%s direction=%s row=%u playerMutation=no turn=no worldDispatch=blocked\n",
               pageName(beforePage), pageName(hub.page),
               touchDirect ? "touch-direct" :
                   (action == ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT
                        ? "left" : "right"),
               (unsigned int)hub.selectedRow);
        return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
    }

    if (hub.page == ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY &&
        (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD ||
         action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK)) {
        memset(&player, 0, sizeof(player));
        if (!EspNativeGameplayPlayerState_snapshot(&player) || player.active != 1U) {
            return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        }
        inventoryEntries = EspNativeGameplayHubNonWeapon_entryCount(&player);
        if (inventoryEntries == 0U || hub.selectedRow >= inventoryEntries) {
            return ESP_NATIVE_GAMEPLAY_HUB_NOT_READY;
        }
        beforeRow = hub.selectedRow;
        touchDirect = EspNativeGameplayHubTouchUi_consumedInventoryTarget(
            hub.selectedRow, inventoryEntries, &touchedInventoryRow);
        if (touchDirect) {
            hub.selectedRow = touchedInventoryRow;
        }
        else if (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD) {
            hub.selectedRow = (uint8_t)((hub.selectedRow + inventoryEntries - 1U) %
                                        inventoryEntries);
        }
        else {
            hub.selectedRow = (uint8_t)((hub.selectedRow + 1U) % inventoryEntries);
        }
        status = paintCurrentPage();
        if (status != ESP_NATIVE_GAMEPLAY_HUB_OK) {
            hub.selectedRow = beforeRow;
            return status;
        }
        printf("[HUB] CURSOR page=inventory entry=%u->%u entries=%u direction=%s mutation=no turn=no\n",
               (unsigned int)beforeRow, (unsigned int)hub.selectedRow,
               (unsigned int)inventoryEntries,
               touchDirect ? "touch-direct" :
                   (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD
                        ? "up" : "down"));
        return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
    }

    printf("[HUB] IGNORE action=%u page=%s row=%u worldDispatch=blocked mutation=no turn=no\n",
           (unsigned int)action, pageName(hub.page), (unsigned int)hub.selectedRow);
    return ESP_NATIVE_GAMEPLAY_HUB_IGNORED;
}

const char* EspNativeGameplayHub_statusName(EspNativeGameplayHubStatus status) {
    switch (status) {
    case ESP_NATIVE_GAMEPLAY_HUB_INVALID: return "INVALID";
    case ESP_NATIVE_GAMEPLAY_HUB_NOT_READY: return "NOT_READY";
    case ESP_NATIVE_GAMEPLAY_HUB_PACK_BUSY: return "PACK_BUSY";
    case ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED: return "IO_FAILED";
    case ESP_NATIVE_GAMEPLAY_HUB_IGNORED: return "IGNORED";
    case ESP_NATIVE_GAMEPLAY_HUB_REDRAWN: return "REDRAWN";
    case ESP_NATIVE_GAMEPLAY_HUB_CLOSED: return "CLOSED";
    case ESP_NATIVE_GAMEPLAY_HUB_OK: return "OK";
    case ESP_NATIVE_GAMEPLAY_HUB_ITEM_USED: return "ITEM_USED";
    default: return "UNKNOWN";
    }
}
