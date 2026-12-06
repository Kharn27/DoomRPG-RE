/* Real dialog paint/classification/cancel. Seed its private bounded owner to
 * avoid mocking event construction; PAK/font/present boundaries are mocked.
 * BACK is original cancellation, not a new paid-script YES/NO branch. */
#include <assert.h>
#include <stdio.h>
#include "../src/esp_native_gameplay_dialog.c"

static uint16_t pixels[192 * 144 + 2];
static unsigned fbW = 160U, fbH = 120U;
static int pack, presents, glyphBlits, pendingWorldFeedback, worldPresents, physicalOk;
int64_t esp_timer_get_time(void) { return 1000000; }
void* Esp32PlatformVideo_framebuffer(void) { return pixels + 1; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return fbW * fbH * 2U; }
/* Model the actual ownership conflict: the world compositor cannot read
 * its HUD font while the modal owns the PAK. The real dialog C must not
 * enter that path or consume a queued world message. */
int Esp32PlatformVideo_present(void) {
    ++worldPresents;
    if (pendingWorldFeedback && pack) return 0;
    pendingWorldFeedback = 0;
    return Esp32PlatformVideo_presentBase();
}
int Esp32PlatformVideo_presentBase(void) { ++presents; return physicalOk; }
int EspAssetPack_isOpen(void) { return pack; }
void EspAssetPack_close(void) { pack = 0; }
EspNativeIndexedBmpStatus EspNativeIndexedBmp_blit(
    const EspNativeIndexedBmp* source, uint16_t* framebuffer,
    uint16_t fbWidth, uint16_t fbHeight, uint16_t sx, uint16_t sy,
    uint16_t width, uint16_t height, int16_t dx, int16_t dy,
    uint8_t transparent, EspNativeIndexedBmpStats* stats) {
    (void)sx; (void)sy; (void)stats;
    /* Full original 9x12 PAK glyph goes directly into the shared 160x120
     * framebuffer again, not a miniaturized intermediate tile. Verify
     * transparency and the number of font reads by simulating opaque and
     * transparent texels without real PAK access. */
    assert(source != NULL && source->paletteCount >= 2U);
    assert(fbWidth == fbW && fbHeight == fbH);
    assert(width == DIALOG_FONT_WIDTH && height == DIALOG_FONT_HEIGHT);
    if (fbW == 160U) {
        assert(dx >= DIALOG_TEXT_X && dy >= DIALOG_TEXT_Y);
        assert((int)dx + (int)width <= 160 && (int)dy + (int)height <= 100);
    } else {
        assert(dx >= 16 && dy >= 12);
        assert((int)dx + (int)width <= 176 && (int)dy + (int)height <= 112);
    }
    assert(transparent == DIALOG_TRANSPARENT);
    for (unsigned y = 0; y < height; ++y)
        for (unsigned x = 0; x < width; ++x)
            if (!(x == 1U && y == 0U))
                framebuffer[((unsigned)dy + y) * fbWidth +
                            (unsigned)dx + x] = source->paletteRgb565[1];
    ++glyphBlits;
    return ESP_NATIVE_INDEXED_BMP_OK;
}
static void seed(uint8_t back) {
    EspNativeGameplayDialog_reset();
    for (unsigned i = 0; i < 192 * 144 + 2; ++i) pixels[i] = 0xbeef;
    pack = 1; presents = 0; glyphBlits = 0;
    pendingWorldFeedback = worldPresents = 0; physicalOk = 1;
    dialog.font.paletteCount = 2U;
    dialog.font.paletteRgb565[0] = 0xf81fU;
    dialog.font.paletteRgb565[1] = EspMainMenuSkin_uiInk();
    dialog.active = dialog.packOwned = 1;
    dialog.backAllowed = back;
    dialog.dialogCodeId = back ? 8U : 26U;
    dialog.owner.sourceEventIndex = 67U;
    dialog.owner.sourceCommandOffset = back ? 7U : 13U;
    dialog.resumeCommandOffset = back ? 8U : 14U;
    strcpy(dialog.text, "Payment offer");
    dialog.textLength = (uint16_t)strlen(dialog.text);
    dialog.lineCount = 1U;
    dialog.lineStartMs = 1000U;
}
int main(void) {
    EspNativeGameplayDialogClose close;
    uint16_t lastAccent = 0U;
    uint16_t lastInk = 0U;
    /* Hardware witness: a message is enqueued AFTER the second dialog's
     * initial paint, while the PAK is still retained by the modal. */
    seed(0);
    assert(paintDialog(1000U));
    pendingWorldFeedback = 1;
    assert(EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    assert(pack && pendingWorldFeedback && worldPresents == 0 && glyphBlits > 0);
    assert(EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME);
    assert(!pack && pendingWorldFeedback && worldPresents == 0);
    assert(Esp32PlatformVideo_present() && !pendingWorldFeedback && worldPresents == 1);
    seed(0); physicalOk = 0;
    assert(!paintDialog(1000U) && dialog.paintCount == 0 && worldPresents == 0);
    puts("PASS GC-SCRIPT-P2 modal PAK exclusive, pending feedback preserved, physical fault propagated");
    for (uint8_t theme = ESP_MAIN_MENU_THEME_CLASSIC;
         theme <= ESP_MAIN_MENU_THEME_PHOSPHORE; ++theme) {
        assert(EspMainMenuSkin_setTheme(theme));
        seed(1);
        dialog.font.paletteCount = 4U;
        dialog.font.paletteRgb565[0] = 0xf81fU; /* transparent magenta */
        dialog.font.paletteRgb565[1] = 0xffffU; /* full white glyph */
        dialog.font.paletteRgb565[2] = 0U;      /* dark outline */
        dialog.font.paletteRgb565[3] = 0x7befU; /* half-bright glyph */
        tintDialogFontInk();
        assert(dialog.font.paletteRgb565[0] == 0xf81fU);
        assert(dialog.font.paletteRgb565[1] == EspMainMenuSkin_uiInk());
        assert(dialog.font.paletteRgb565[2] == 0U);
        assert(dialog.font.paletteRgb565[3] != dialog.font.paletteRgb565[1]);
        assert(paintDialog(1000U) && presents == 1);
        /* Readable original 9x12 source and four 12px rows are back.
         * The industrial box expands enough to protect bottom row 84..95
         * and never touches the permanent bottom HUD at y=100. */
        assert(DIALOG_BORDER_LEFT == 15 && DIALOG_BORDER_RIGHT == 144);
        assert(DIALOG_BORDER_TOP == 45 && DIALOG_BORDER_BOTTOM == 99);
        assert(DIALOG_FONT_WIDTH == 9U && DIALOG_FONT_HEIGHT == 12U);
        assert(DIALOG_FONT_ADVANCE == 7);
        assert(pixels[1 + 47 * 160 + 16] == ESP_HUB_COLOR_BG);
        assert(pixels[1 + 46 * 160 + 30] == EspMainMenuSkin_uiAccentDim());
        assert(pixels[1 + 46 * 160 + 80] == EspMainMenuSkin_uiAccent());
        assert(pixels[1 + 98 * 160 + 80] == EspMainMenuSkin_uiAccent());
        /* Both side rails mirror the top/bottom dim + bright theme signal.
         * Their x=15/144 border pixels never overlap the original font
         * whose draw origin is x=16 (and may extend to x=143). */
        for (int y = DIALOG_BORDER_TOP + 10;
             y <= DIALOG_BORDER_BOTTOM - 10; ++y) {
            const uint16_t tone = (y >= 64 && y <= 81)
                ? EspMainMenuSkin_uiAccent()
                : EspMainMenuSkin_uiAccentDim();
            assert(pixels[1 + y * 160 + DIALOG_BORDER_LEFT] == tone);
            assert(pixels[1 + y * 160 + DIALOG_BORDER_RIGHT] == tone);
        }
        /* No rail overrun onto the top/bottom metal or neighbouring world. */
        assert(pixels[1 + 54 * 160 + DIALOG_BORDER_LEFT] !=
               EspMainMenuSkin_uiAccentDim());
        assert(pixels[1 + 90 * 160 + DIALOG_BORDER_RIGHT] !=
               EspMainMenuSkin_uiAccentDim());
        /* Smaller 3x5 BACK lettering, NOT the former 9-row plate font.
         * The chassis and actual touch box remain the same 38x18. */
        assert(DIALOG_BACK_W == 38 && DIALOG_BACK_H == 18);
        assert(pixels[1 + 30 * 160 + 30] ==
               EspMainMenuSkin_accentTone(ESP_MAIN_MENU_SKIN_IDLE));
        assert(pixels[1 + 33 * 160 + 32] == EspMainMenuSkin_uiInk());
        /* COMMS was a decorative dead button. Nothing paints that region. */
        assert(pixels[1 + 30 * 160 + 100] == 0xbeef);
        assert(pixels[1 + 42 * 160 + 140] == 0xbeef);
        assert(glyphBlits == 0);
        assert(paintDialog(1100U) && presents == 2);
        assert(glyphBlits == 4); /* 25ms/character: first 4 of Payment. */
        assert(pixels[1 + DIALOG_TEXT_Y * 160 + DIALOG_TEXT_X] ==
               EspMainMenuSkin_uiInk());
        assert(pixels[1 + DIALOG_TEXT_Y * 160 + DIALOG_TEXT_X + 1] ==
               ESP_HUB_COLOR_BG); /* source alpha still honored */
        if (theme != ESP_MAIN_MENU_THEME_CLASSIC) {
            assert(lastAccent != EspMainMenuSkin_uiAccent());
            assert(lastInk != EspMainMenuSkin_uiInk());
        }
        lastAccent = EspMainMenuSkin_uiAccent();
        lastInk = EspMainMenuSkin_uiInk();
        for (unsigned y = 0; y < 120; ++y)
            for (unsigned x = 0; x < 160; ++x) {
                const int inBox = x >= DIALOG_BORDER_LEFT &&
                    x <= DIALOG_BORDER_RIGHT && y >= DIALOG_BORDER_TOP &&
                    y <= DIALOG_BORDER_BOTTOM;
                const int inBack = x >= DIALOG_BACK_X &&
                    x < DIALOG_BACK_X + DIALOG_BACK_W &&
                    y >= DIALOG_BACK_Y && y < DIALOG_BACK_Y + DIALOG_BACK_H;
                if (!inBox && !inBack)
                    assert(pixels[1 + y * 160 + x] == 0xbeef);
            }
    }
    assert(EspMainMenuSkin_setTheme(ESP_MAIN_MENU_THEME_CLASSIC));
    seed(1);
    assert(paintDialog(1000U) && presents == 1);
    for (int y = 0; y < 120; ++y) for (int x = 0; x < 160; ++x) {
        EspNativeGameplayAction action = EspNativeGameplayDialog_tapAction(x, y);
        int isBack = x >= DIALOG_BACK_X &&
            x < DIALOG_BACK_X + DIALOG_BACK_W &&
            y >= DIALOG_BACK_Y && y < DIALOG_BACK_Y + DIALOG_BACK_H;
        assert(action == (isBack ? ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN :
                                  ESP_NATIVE_GAMEPLAY_ACTION_SELECT));
    }
    assert(pixels[1 + 30 * 160 + 30] ==
           EspMainMenuSkin_accentTone(ESP_MAIN_MENU_SKIN_IDLE));
    assert(pixels[1 + 21 * 160 + 16] == 0xbeef);
    /* Test touch pixels and routing into the REAL recovered cancel handler. */
    assert(EspNativeGameplayDialog_handleAction(
        EspNativeGameplayDialog_tapAction(38, 32), &close) ==
            ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_CANCEL);
    assert(!pack && !EspNativeGameplayDialog_isActive());
    assert(close.sourceEventIndex == 67 && close.sourceCommandOffset == 7);
    assert(close.resumeCommandOffset == 8 && close.resumeRequested == 0 && close.backAllowed);
    assert(EspNativeGameplayDialog_tapAction(38, 32) == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    seed(0);
    assert(paintDialog(1000U));
    assert(pixels[1 + 28 * 160 + 20] == 0xbeef);
    assert(EspNativeGameplayDialog_tapAction(38, 32) == ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
    assert(EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN, &close) ==
        ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_IGNORED);
    assert(pack && EspNativeGameplayDialog_isActive());
    assert(EspNativeGameplayDialog_handleAction(
        EspNativeGameplayDialog_tapAction(38, 32), &close) ==
            ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    assert(EspNativeGameplayDialog_handleAction(
        EspNativeGameplayDialog_tapAction(38, 32), &close) ==
            ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME);
    assert(close.resumeRequested == 1 && !close.backAllowed && !pack);
    /* Four full-size original PAK rows use y=48..95, not the HUD. */
    seed(1);
    strcpy(dialog.text, "A|B|C|D");
    dialog.textLength = (uint16_t)strlen(dialog.text);
    dialog.lineCount = ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES;
    dialog.dialogTypeLineIdx = ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES;
    assert(paintDialog(1000U));
    assert(glyphBlits == 4);
    for (unsigned row = 0; row < ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES; ++row) {
        assert(pixels[1 + (DIALOG_TEXT_Y + row * DIALOG_FONT_HEIGHT) * 160 +
                      DIALOG_TEXT_X] == EspMainMenuSkin_uiInk());
        assert(pixels[1 + (DIALOG_TEXT_Y + row * DIALOG_FONT_HEIGHT +
                           DIALOG_FONT_HEIGHT - 1U) * 160 + DIALOG_TEXT_X] ==
               EspMainMenuSkin_uiInk());
    }
    assert(pixels[1 + 99 * 160 + DIALOG_TEXT_X] != 0xbeef);
    assert(pixels[1 + 100 * 160 + DIALOG_TEXT_X] == 0xbeef);

    seed(1);
    assert(EspNativeGameplayDialog_tapAction(-1, 32) == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    assert(EspNativeGameplayDialog_tapAction(160, 32) == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    assert(EspNativeGameplayDialog_tapAction(38, -1) == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    assert(EspNativeGameplayDialog_tapAction(38, 120) == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    assert(paintDialog(1000U));
    for (unsigned y = 0; y < 120; ++y) for (unsigned x = 0; x < 160; ++x)
        if (y < 20 || y >= 100) assert(pixels[1 + y * 160 + x] == 0xbeef);
    assert(pixels[0] == 0xbeef && pixels[160 * 120 + 1] == 0xbeef);
    EspNativeGameplayDialog_reset();
    fbW = 192U; fbH = 144U;
    seed(1);
    strcpy(dialog.text, "A|B|C|D");
    dialog.textLength = (uint16_t)strlen(dialog.text);
    dialog.lineCount = ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES;
    dialog.dialogTypeLineIdx = ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES;
    assert(paintDialog(1000U) && presents == 1 && glyphBlits == 8);
    assert(frameFNV() != 0U);
    for (unsigned row = 0; row < ESP_NATIVE_GAMEPLAY_DIALOG_PAGE_LINES; ++row)
        assert(pixels[1 + (12 + DIALOG_TEXT_Y + row * DIALOG_FONT_HEIGHT) * 192 +
                      16 + DIALOG_TEXT_X] == EspMainMenuSkin_uiInk());
    for (int y = 0; y < 144; ++y) for (int x = 0; x < 192; ++x) {
        int cx = x - 16, cy = y - 12;
        int inBox = cx >= DIALOG_BORDER_LEFT && cx <= DIALOG_BORDER_RIGHT &&
                    cy >= DIALOG_BORDER_TOP && cy <= DIALOG_BORDER_BOTTOM;
        int inBack = cx >= DIALOG_BACK_X && cx < DIALOG_BACK_X + DIALOG_BACK_W &&
                     cy >= DIALOG_BACK_Y && cy < DIALOG_BACK_Y + DIALOG_BACK_H;
        if (!inBox && !inBack) assert(pixels[1 + y * 192 + x] == 0xbeef);
    }
    assert(pixels[0] == 0xbeef && pixels[192 * 144 + 1] == 0xbeef);
    for (int y = 0; y < 120; ++y) for (int x = 0; x < 160; ++x) {
        int cx = x * 192 / 160 - 16, cy = y * 144 / 120 - 12;
        int back = cx >= DIALOG_BACK_X && cx < DIALOG_BACK_X + DIALOG_BACK_W &&
                   cy >= DIALOG_BACK_Y && cy < DIALOG_BACK_Y + DIALOG_BACK_H;
        assert(EspNativeGameplayDialog_tapAction(x, y) ==
            (back ? ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN : ESP_NATIVE_GAMEPLAY_ACTION_SELECT));
    }
    assert(EspNativeGameplayDialog_handleAction(
        EspNativeGameplayDialog_tapAction(45, 40), &close) ==
        ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_CANCEL);
    assert(!pack && !dialog.active);
    seed(0);
    assert(paintDialog(1000U) && EspNativeGameplayDialog_tapAction(45, 40) ==
           ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
    assert(EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_REDRAWN);
    assert(EspNativeGameplayDialog_handleAction(ESP_NATIVE_GAMEPLAY_ACTION_SELECT, &close) ==
           ESP_NATIVE_GAMEPLAY_DIALOG_INPUT_CLOSE_RESUME);
    assert(!pack && close.resumeRequested);
    seed(0); physicalOk = 0;
    assert(!paintDialog(1000U) && !dialog.paintCount && !worldPresents);
    EspNativeGameplayDialog_reset();
    fbW = 191U;
    seed(0);
    assert(!paintDialog(1000U) && !frameFNV());
    EspNativeGameplayDialog_reset();
    puts("RES60 P88: HD dialog real paint, canaries, untouched world/HUD, touch, cancel, resume, invalid geometry and physical failure PASS");
    puts("dialog_touch_host: PASS original full-size 9x12 PAK dialog text, four mirrored theme rails, 130x55 industrial frame, 3x5 BACK lettering in 38x18 hitbox, no COMMS, 3 themes, 4 lines, alpha, touch/cancel, HUD guards");
    return 0;
}
