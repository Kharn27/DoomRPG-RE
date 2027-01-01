"""Exact historical HELP BOTTOM HUD section from the pre-blue PR #332 head.

Only SDL-F17 and SDL-F19 Git-blob oracles use this. Their original expected
hashes are unchanged; just undo this *later* visual-only feature before
reversing the actual SDL migration. No runtime imports or backing-store reads.
"""

PRE_HELP_BOTTOM_BLUE = "/* Original k/m/l/o/a BMPs, exact gameplay HUD painter, no substitutes.\n * Stage y100..119 once before HELP footer plates overwrite those pixels,\n * and keep only a 128x16 RGB565 thumbnail for subsequent soft repaints. */\nstatic int helpPaintBottomHudIllustration(uint16_t* fb) {\n    const int step = helpBreathStepAt(DoomRPG_GetUpTimeMS());\n    const uint8_t power = EspNativeHelpScene_breathPower(\n        helpBreathLevel(step));\n    int x, y;\n    if (fb == NULL) return 0;\n    if (!helpBottomHudReady) {\n        if (!EspNativeGameplayHud_paintHelpBottomBand(fb)) {\n            printf(\"[MAINHELP] BOTTOM-HUD FAIL native k/m/l/o/a ownership\\n\");\n            return 0;\n        }\n        for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y) {\n            for (x = 0; x < MAIN_HELP_HUD_BAR_WIDTH; ++x) {\n                const int sy = 100 + y * 20 / MAIN_HELP_HUD_BAR_HEIGHT;\n                const int sx = x * 160 / MAIN_HELP_HUD_BAR_WIDTH;\n                helpBottomHudMini[y * MAIN_HELP_HUD_BAR_WIDTH + x] =\n                    fb[sy * DOOMRPG_LOGICAL_WIDTH + sx];\n            }\n        }\n        helpBottomHudReady = 1U;\n    }\n    for (y = 0; y < MAIN_HELP_HUD_BAR_HEIGHT; ++y)\n        for (x = 0; x < MAIN_HELP_HUD_BAR_WIDTH; ++x)\n            fb[(MAIN_HELP_HUD_BAR_Y + y) * DOOMRPG_LOGICAL_WIDTH +\n               MAIN_HELP_HUD_BAR_X + x] =\n                helpBottomHudMini[y * MAIN_HELP_HUD_BAR_WIDTH + x];\n\n    /* Scale the ACTUAL weapon hitbox x100..159 to x96..143 of this\n     * 128px miniature. Highlight the same four 3px touch corners as the\n     * canonical gameplay HUD (not arbitrary full-height blue dividers).\n     * x97/x142 and y44..46/y55..57; no framebuffer region is tinted. */\n    {\n        const int buttonLeft = MAIN_HELP_HUD_BAR_X +\n            ESP_NATIVE_HUD_WEAPON_LEFT * MAIN_HELP_HUD_BAR_WIDTH /\n            DOOMRPG_LOGICAL_WIDTH;\n        const int buttonRight = MAIN_HELP_HUD_BAR_X +\n            (ESP_NATIVE_HUD_WEAPON_RIGHT + 1) *\n            MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH - 1;\n        const uint16_t amber = (uint16_t)(\n            (((31U * (uint32_t)power) / 255U) << 11) |\n            (((40U * (uint32_t)power) / 255U) << 5));\n        int edge, corner;\n        if (power > 0U) {\n            for (edge = 0; edge < 2; ++edge) {\n                const int buttonX = edge == 0\n                    ? buttonLeft + 1 : buttonRight - 1;\n                for (corner = 0; corner < 2; ++corner) {\n                    const int firstY = MAIN_HELP_HUD_BAR_Y +\n                        (corner == 0 ? 1 : MAIN_HELP_HUD_BAR_HEIGHT - 4);\n                    for (y = firstY; y < firstY + 3; ++y)\n                        fb[y * DOOMRPG_LOGICAL_WIDTH + buttonX] = amber;\n                }\n            }\n        }\n    }\n    helpHudBreathStep = step;\n    return 1;\n}\n\n"

PRE_HELP_WEAPON_BLOCK = "/* Build the exact native 4x3 WEAPONS panel from its real sprite PAK\n * decoder, *without* a resident player, world, modal, turn or gameplay UI.\n * The compact immutable entity-type catalog may be initialized once from\n * entities.db; the normal game uses that same catalog later. During this\n * one-time HELP paint, 160x120 RGB565 serves as a scratch surface. The next\n * helpDrawStarfield() immediately replaces it before presentation. */\nstatic int helpBuildWeaponGridMini(uint16_t* framebuffer) {\n    EspAssetPackEntry entities;\n    EspNativeGameplayPlayerState demo;\n    int x, y, ok = 0;\n    if (helpWeaponMiniReady) return 1;\n    if (helpWeaponMiniAttempted || framebuffer == NULL ||\n        EspAssetPack_isOpen()) return 0;\n    helpWeaponMiniAttempted = 1U;\n    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;\n    if (!EspEntityDefTypeCatalog_isReady() &&\n        (!EspAssetPack_findEntry(\"/entities.db\", &entities) ||\n         !EspEntityDefTypeCatalog_buildFromPackEntry(&entities)))\n        goto done;\n    memset(&demo, 0, sizeof(demo));\n    demo.active = 1U;\n    demo.weapon = 2U;   /* Pistol equipped: sample only, never applied. */\n    demo.weapons = 0x0fffU; /* HELP demonstration: all 12 PAK-native weapons owned, 4x3 full-color grid. */\n    if (!EspNativeGameplayHubWeaponGrid_paint(framebuffer, &demo, 2U))\n        goto done;\n    /* Source grid has EXACT native bounds x2..157 / y35..118.\n     * Downsample nearest-neighbour over the FULL closed source rectangle\n     * (including right and bottom borders) to x8..151 / y39..98.\n     * Retain just one bounded static RGB565 miniature (17,280 B). */\n    for (y = 0; y < MAIN_HELP_WEAPON_MINI_H; ++y) {\n        const int sy = 35 + y * 83 / (MAIN_HELP_WEAPON_MINI_H - 1);\n        for (x = 0; x < MAIN_HELP_WEAPON_MINI_W; ++x) {\n            const int sx = 2 + x * 155 / (MAIN_HELP_WEAPON_MINI_W - 1);\n            helpWeaponMini[y * MAIN_HELP_WEAPON_MINI_W + x] =\n                framebuffer[sy * DOOMRPG_LOGICAL_WIDTH + sx];\n        }\n    }\n    helpWeaponMiniReady = 1U;\n    ok = 1;\ndone:\n    EspAssetPack_close();\n    printf(\"[MAINHELP] WEAPON-PREVIEW ready=%u source=real-native-grid/PAK icons=12 layout=4x3 mini=%ux%u bytes=%u world=no playerMutation=no packClosed=%u\\n\",\n           ok ? 1U : 0U,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_W,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_H,\n           (unsigned int)sizeof(helpWeaponMini),\n           EspAssetPack_isOpen() ? 0U : 1U);\n    return ok;\n}\nstatic void helpDrawWeaponGridMini(uint16_t* fb) {\n    int x, y;\n    if (fb == NULL || !helpWeaponMiniReady) return;\n    for (y = 0; y < MAIN_HELP_WEAPON_MINI_H; ++y)\n        for (x = 0; x < MAIN_HELP_WEAPON_MINI_W; ++x)\n            fb[(MAIN_HELP_WEAPON_MINI_Y + y) * DOOMRPG_LOGICAL_WIDTH +\n               MAIN_HELP_WEAPON_MINI_X + x] =\n                helpWeaponMini[y * MAIN_HELP_WEAPON_MINI_W + x];\n}\n\n/* On the WEAPON SELECT help page: crop the REAL weapon touch target\n * [100..159] from the canonical HUD thumbnail. Downsample to 36x12 so\n * its miniature sits on the SAME BASELINE as the themed title at y14.\n * No recreated weapon icon, no cropped face/compass neighbours. */\nstatic void helpDrawWeaponButtonCue(uint16_t* fb) {\n    const int sourceX = ESP_NATIVE_HUD_WEAPON_LEFT *\n                        MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH;\n    const int sourceWidth = (ESP_NATIVE_HUD_WEAPON_RIGHT + 1 -\n                             ESP_NATIVE_HUD_WEAPON_LEFT) *\n                            MAIN_HELP_HUD_BAR_WIDTH / DOOMRPG_LOGICAL_WIDTH;\n    const int dstX = 116, dstY = 14, dstW = 36, dstH = 12;\n    int x, y;\n    if (!helpBottomHudReady || fb == NULL) return;\n    for (y = 0; y < dstH; ++y) {\n        const int sy = y * MAIN_HELP_HUD_BAR_HEIGHT / dstH;\n        for (x = 0; x < dstW; ++x) {\n            const int sx = sourceX + x * sourceWidth / dstW;\n            fb[(dstY + y) * DOOMRPG_LOGICAL_WIDTH + dstX + x] =\n                helpBottomHudMini[sy * MAIN_HELP_HUD_BAR_WIDTH + sx];\n        }\n    }\n}\n\n"
PRE_HELP_WEAPON_ANIM = "static int helpIsAnimatedHudPage(int scroll) {\n    return scroll == MAIN_HELP_HUD_PAGE_SCROLL ||\n           scroll == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL;\n}"
PRE_HELP_WEAPON_ANIM_NEW = "static int helpIsAnimatedHudPage(int scroll) {\n    return scroll == MAIN_HELP_HUD_PAGE_SCROLL ||\n           scroll == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL ||\n           scroll == MAIN_HELP_WEAPON_PAGE_SCROLL;\n}"

PRE_HELP_BOTTOM_LAYOUT = "    else if (menuSystem->scrollIndex == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL) {\n        const char* title = DoomRPG_esp32MainMenuHelpLine(\n            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL);\n        const char* caption = DoomRPG_esp32MainMenuHelpLine(\n            MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + 1);\n        if (title == NULL || caption == NULL || visible != 7) return 0;\n        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);\n        DoomRPG_setFontColor(doomRpg, 0xffffffffU);\n        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);\n        if (!helpPaintBottomHudIllustration(framebuffer)) return 0;\n        for (i = 2; i <= 4; ++i) {\n            const char* label = DoomRPG_esp32MainMenuHelpLine(\n                MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL + i);\n            if (label == NULL || label[0] == '\\0') return 0;\n            helpDrawPositionCaption(doomRpg, canvas, label, i - 2,\n                                    64 + (i - 2) * MAIN_HELP_LINE_HEIGHT);\n        }\n    }\n"
PRE_HELP_BOTTOM_LAYOUT_DEFINE = "/* BOTTOM HUD has no redundant subtitle: preview and labels move up 12px.\n * The TOP HUD miniature retains its existing y43 position. */\n#define MAIN_HELP_BOTTOM_HUD_BAR_Y (MAIN_HELP_HUD_BAR_Y - MAIN_HELP_LINE_HEIGHT)\n"
PRE_HELP_BOTTOM_MODEL_OLD_COMMENT = "/* Native ROM-owned CYD guide: no obsolete 2005 keypad help.txt parser,\n * no SD allocation/read and no pointer-heavy MenuItem table. ASCII text\n * is at most 20 glyphs wide (7px advance, x=12 on the 160px canvas).\n */"
PRE_HELP_BOTTOM_MODEL_NEW_COMMENT = "/* Native ROM-owned CYD guide: no obsolete 2005 keypad help.txt parser,\n * no SD allocation/read and no pointer-heavy MenuItem table. Normally\n * 20 glyphs max at 7px advance/x12. The BOTTOM HUD page alone has two\n * longer lines with dedicated x8 / split-x45 bounded placement. */"
PRE_HELP_BOTTOM_MODEL_OLD_PAGE = "    \"BOTTOM HUD BAR\",\n    \"STATUS AT A GLANCE\",\n    \"LEFT: HP + ARMOR\",\n    \"CENTER: FACE / AMMO\",\n    \"RIGHT: DIRECTION\",\n    \"\",\n    \"\","
PRE_HELP_BOTTOM_MODEL_NEW_PAGE = "    \"BOTTOM HUD BAR\",\n    \"LEFT: HP + ARMOR\",\n    \"CENTER: FACE / AMMO\",\n    \"RIGHT: DIRECTION / AMMO\",\n    \"Touch for weapon menu\",\n    \"\",\n    \"\","

def restore_pre_help_bottom_model(source: str) -> str:
    """Undo only the special HELP bottom-page copy and column width note."""
    assert source.count(PRE_HELP_BOTTOM_MODEL_NEW_COMMENT) == 1
    assert source.count(PRE_HELP_BOTTOM_MODEL_NEW_PAGE) == 1
    return source.replace(PRE_HELP_BOTTOM_MODEL_NEW_COMMENT,
                          PRE_HELP_BOTTOM_MODEL_OLD_COMMENT, 1).replace(
                          PRE_HELP_BOTTOM_MODEL_NEW_PAGE,
                          PRE_HELP_BOTTOM_MODEL_OLD_PAGE, 1)


def restore_pre_help_bottom_blue(source: str) -> str:
    """Undo later weapon demo, post-F19 HELP reflow and blue painter."""
    # Before the first blue HEL P addition, the title-side cue was static and
    # the weapon page had no breath repaint. Reconstruct the exact pre-PR
    # whole-file bytes without weakening the old historical Git blob hashes.
    weapon_start = "/* Keep the source PAK geometry"
    next_function = "static int paintHelp("
    assert source.count(weapon_start) == 1
    assert source.count(next_function) == 1
    begin = source.index(weapon_start)
    after = source.index(next_function, begin)
    replaced = source[begin:after]
    assert "helpIlluminateWeaponGridMini();" in replaced
    assert "helpTintBottomHudWeaponBlue(original, power)" in replaced
    source = source[:begin] + PRE_HELP_WEAPON_BLOCK + source[after:]
    assert source.count(PRE_HELP_WEAPON_ANIM_NEW) == 1
    source = source.replace(PRE_HELP_WEAPON_ANIM_NEW, PRE_HELP_WEAPON_ANIM, 1)
    # Reflow inserted one Y alias and a new bottom HELP-specific page body.
    assert source.count(PRE_HELP_BOTTOM_LAYOUT_DEFINE) == 1
    source = source.replace(PRE_HELP_BOTTOM_LAYOUT_DEFINE, "", 1)
    marker = "    else if (menuSystem->scrollIndex == MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL) {"
    following = "    else if (menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) {"
    assert source.count(marker) == 1 and source.count(following) == 1
    begin = source.index(marker)
    end = source.index(following, begin)
    assert 'EspNativeCanvas_drawText(canvas, right + 7, 46, 76, 0);' in source[begin:end]
    source = source[:begin] + PRE_HELP_BOTTOM_LAYOUT + source[end:]

    new_begin = "/* Preserve the light/dark texture"
    after_marker = "/* Build the exact native 4x3 WEAPONS panel"
    assert source.count(new_begin) == 1 and source.count(after_marker) == 1
    start = source.index(new_begin)
    end = source.index(after_marker, start)
    new_blue = source[start:end]
    assert "static uint16_t helpTintBottomHudWeaponBlue(" in new_blue
    assert "helpTintBottomHudWeaponBlue(*pixel, power)" in new_blue
    assert "const uint16_t amber" not in new_blue
    # The reflow also moves only the BOTTOM HUD illustration Y origin.
    assert "MAIN_HELP_BOTTOM_HUD_BAR_Y" in new_blue
    new_blue = new_blue.replace("MAIN_HELP_BOTTOM_HUD_BAR_Y", "MAIN_HELP_HUD_BAR_Y")
    return source[:start] + PRE_HELP_BOTTOM_BLUE + source[end:]


def restore_pre_help_light_body_pages(source: str) -> str:
    """Undo only later HELP 2-4 and 12-16 body ink for frozen SDL blobs."""
    later = """            /* HELP pages 2-4 and 12-16 use the first (light) theme tone
             * for body text. Section titles keep their 3-band gradient. */
            const int scroll = menuSystem->scrollIndex;
            const uint16_t bodyTone =
                ((scroll >= MAIN_HELP_VISIBLE_LINES &&
                  scroll <= 3 * MAIN_HELP_VISIBLE_LINES) ||
                 (scroll >= 11 * MAIN_HELP_VISIBLE_LINES &&
                  scroll <= 15 * MAIN_HELP_VISIBLE_LINES))
                    ? helpTitleTopTone() : helpBodyMiddleTone();
            DoomRPG_setFontColor(doomRpg,
                (menuSystem->scrollIndex == 0 && i == 5)
                    ? 0xffffffffU : helpColor888(bodyTone));"""
    earlier = """            /* John Carmack's tribute closes the cover. */
            DoomRPG_setFontColor(doomRpg,
                (menuSystem->scrollIndex == 0 && i == 5)
                    ? 0xffffffffU : helpColor888(helpBodyMiddleTone()));"""
    assert source.count(later) == 1, "HELP light body pages delta unexpectedly changed"
    return source.replace(later, earlier, 1)

# HELP header/reading-window visual polish: undo ONLY these later pixels for
# frozen SDL-F17/F29 whole-file hashes. Never update original golden SHAs.
_PRE_FRAME_DECL = (
    "    uint16_t accent = EspMainMenuSkin_uiAccent();\n"
    "    uint16_t dimAccent = EspMainMenuSkin_uiAccentDim();\n"
)
_PRE_FRAME = """    /* Translucent dark reading window: edit the ONE shared RGB565 frame,
     * no alpha texture/overlay allocation and no extra framebuffer. */
    for (y = 13; y <= 98; ++y) {
        for (x = 5; x <= 154; ++x) {
            uint16_t* pixel = &framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x];
            *pixel = (uint16_t)((*pixel >> 1) & 0x7befU);
        }
        framebuffer[y * DOOMRPG_LOGICAL_WIDTH + 5] = dimAccent;
        framebuffer[y * DOOMRPG_LOGICAL_WIDTH + 154] = dimAccent;
    }
    for (x = 5; x <= 154; ++x) {
        framebuffer[12 * DOOMRPG_LOGICAL_WIDTH + x] = accent;
        framebuffer[99 * DOOMRPG_LOGICAL_WIDTH + x] = dimAccent;
    }
"""
_FRAMELESS = """    /* Keep the translucent dark reading window, without the redundant
     * colored rectangular frame. Original c.bmp stars remain visible. */
    for (y = 13; y <= 98; ++y) {
        for (x = 5; x <= 154; ++x) {
            uint16_t* pixel = &framebuffer[y * DOOMRPG_LOGICAL_WIDTH + x];
            *pixel = (uint16_t)((*pixel >> 1) & 0x7befU);
        }
    }
"""
_HELP_HEADER = (
    '    /* Page header + x/16 take the SECOND theme tone on every HELP page. */\n'
    '    DoomRPG_setFontColor(doomRpg, helpColor888(helpBodyMiddleTone()));\n'
    '    EspNativeCanvas_drawText(canvas, "HELP / CYD", 12, 0, 0);'
)
_PRE_HELP_HEADER = (
    '    DoomRPG_setFontColor(doomRpg, helpColor888(helpTitleTopTone()));\n'
    '    EspNativeCanvas_drawText(canvas, "HELP / CYD", 12, 0, 0);'
)

def restore_pre_help_frame_polish(source: str) -> str:
    """Restore exact pre-polish header and frame for existing SDL Git SHAs."""
    assert source.count(_HELP_HEADER) == 1, "HELP header color drift"
    assert source.count(_FRAMELESS) == 1, "HELP frameless background drift"
    assert source.count("    int x, y;\n") >= 1
    source = source.replace(_HELP_HEADER, _PRE_HELP_HEADER, 1)
    source = source.replace(_FRAMELESS, _PRE_FRAME, 1)
    marker = "    int x, y;\n"
    anchor = "static int helpDrawStarfield(DoomRPG_t* doomRpg) {"
    start = source.index(anchor)
    # Pre-polish declarations were BEFORE `int x, y`, not after it.
    x_pos = source.index(marker, start)
    assert source[x_pos:x_pos+len(_PRE_FRAME_DECL)] != _PRE_FRAME_DECL
    return source[:x_pos] + _PRE_FRAME_DECL + source[x_pos:]


# PAGE4 changes postdate frozen SDL-F17/F19/F29 source blobs. Reverse only
# the newer UI body-color and ROM text ordering while reconstructing those
# historical sources. Never change the original SHA fixtures.
_PRE_PAGE4_MODEL = "    \"Moves take a turn.\",\n    \"Enemies take turns.\",\n    \"Plan each attack.\",\n    \"Actions use turns.\",\n    \"Think before moving.\","
_POST_PAGE4_MODEL = "    \"Moves take a turn.\",\n    \"Enemies take turns.\",\n    \"Actions use turns.\",\n    \"Plan each attack.\",\n    \"Think before moving.\","
_PRE_PAGE4_COMMENT = "            /* HELP pages 2-4 and 12-16 use the first (light) theme tone\n             * for body text. Section titles keep their 3-band gradient. */"
_POST_PAGE4_COMMENT = "            /* HELP pages 2-4 and 12-16 use the first (light) theme tone,\n             * except page 4 body copy: neutral white independent of theme.\n             * Both page titles and HELP / CYD keep their themed colors. */"
_PRE_PAGE4_COLOR = "                (menuSystem->scrollIndex == 0 && i == 5)\n                    ? 0xffffffffU : helpColor888(bodyTone));"
_POST_PAGE4_COLOR = "                ((menuSystem->scrollIndex == 0 && i == 5) ||\n                 scroll == 3 * MAIN_HELP_VISIBLE_LINES)\n                    ? 0xffffffffU : helpColor888(bodyTone));"
# HELP-234: newer neutral-white body on pages 2/3 as well as page 4.
# Reverse it before the frozen PAGE4 and earlier SDL history rewinds.
_POST_PAGE234_COMMENT = """            /* HELP pages 2-4 use the same neutral white body ink,
             * independent of theme. Pages 12-16 retain the light theme tone.
             * Section titles and HELP / CYD remain theme-colored. */"""
_POST_PAGE234_COLOR = "                ((menuSystem->scrollIndex == 0 && i == 5) ||\n                 (scroll >= MAIN_HELP_VISIBLE_LINES &&\n                  scroll <= 3 * MAIN_HELP_VISIBLE_LINES))\n                    ? 0xffffffffU : helpColor888(bodyTone));"



# HELP-17 replaces only the current 17-page catalogue/preview UI before
# reconstructing historic SDL hashes. Exact previous source restored; do
# not modify frozen golden blob SHAs or the actual production renderer.
_PRE_HELP17_MODEL = "    \"TOP HUD BAR\",\n    \"3 VIRTUAL BUTTONS\",\n    \"LEFT: game menu\",\n    \"CENTER: pass a turn\",\n    \"RIGHT: show automap\",\n    \"\",\n    \"\",\n    \"MAIN GAMEPLAY\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\","
_POST_HELP17_MODEL = "    \"MAIN GAMEPLAY\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"TOP HUD BAR\",\n    \"3 VIRTUAL BUTTONS\",\n    \"LEFT: game menu\",\n    \"CENTER: pass a turn\",\n    \"RIGHT: show automap\",\n    \"\",\n    \"\",\n    \"ACTION GAMEPLAY\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\",\n    \"\","
_HELP17_ACTION_DELTA = [
    ("#define MAIN_HELP_GAMEPLAY_PAGE_SCROLL (4 * MAIN_HELP_VISIBLE_LINES)\n#define MAIN_HELP_HUD_PAGE_SCROLL (5 * MAIN_HELP_VISIBLE_LINES)", "#define MAIN_HELP_HUD_PAGE_SCROLL (4 * MAIN_HELP_VISIBLE_LINES)"),
    ("#define MAIN_HELP_SCENE_PAGE_SCROLL (6 * MAIN_HELP_VISIBLE_LINES)\n/* MAIN GAMEPLAY is page 5; TOP HUD page 6, ACTION GAMEPLAY page 7. */\n#define MAIN_HELP_GAMEPLAY_TOP_Y (ESP_NATIVE_HELP_GAMEPLAY_Y - MAIN_HELP_HUD_BAR_HEIGHT)\n#define MAIN_HELP_GAMEPLAY_BOTTOM_Y (ESP_NATIVE_HELP_GAMEPLAY_Y + ESP_NATIVE_HELP_GAMEPLAY_H)", "#define MAIN_HELP_SCENE_PAGE_SCROLL (5 * MAIN_HELP_VISIBLE_LINES)"),
    ("#define MAIN_HELP_ROW_FIRST_SCROLL (7 * MAIN_HELP_VISIBLE_LINES)", "#define MAIN_HELP_ROW_FIRST_SCROLL (6 * MAIN_HELP_VISIBLE_LINES)"),
    ("#define MAIN_HELP_ROW_LAST_SCROLL (9 * MAIN_HELP_VISIBLE_LINES)", "#define MAIN_HELP_ROW_LAST_SCROLL (8 * MAIN_HELP_VISIBLE_LINES)"),
    ("#define MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL (10 * MAIN_HELP_VISIBLE_LINES)", "#define MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL (9 * MAIN_HELP_VISIBLE_LINES)"),
    ("#define MAIN_HELP_WEAPON_PAGE_SCROLL (11 * MAIN_HELP_VISIBLE_LINES)", "#define MAIN_HELP_WEAPON_PAGE_SCROLL (10 * MAIN_HELP_VISIBLE_LINES)"),
    ("static int helpIsAnimatedHudPage(int scroll) {\n    return scroll == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||\n           scroll == MAIN_HELP_HUD_PAGE_SCROLL ||", "static int helpIsAnimatedHudPage(int scroll) {\n    return scroll == MAIN_HELP_HUD_PAGE_SCROLL ||"),
    ("    if ((menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||\n         menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) &&\n        !helpBottomHudReady)\n        (void)helpPaintBottomHudIllustration(framebuffer);\n    if (menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) {\n        /* Also works when the user directly opens this help page without\n         * visiting BOTTOM HUD BAR first. Every source is PAK-native. */\n        if (!helpWeaponMiniAttempted)", "    if (menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) {\n        /* Also works when the user directly opens this help page without\n         * visiting BOTTOM HUD BAR first. Every source is PAK-native. */\n        if (!helpBottomHudReady)\n            (void)helpPaintBottomHudIllustration(framebuffer);\n        if (!helpWeaponMiniAttempted)"),
    ("             * independent of theme. Pages 13-17 retain the light theme tone.", "             * independent of theme. Pages 12-16 retain the light theme tone."),
    ("(scroll >= 12 * MAIN_HELP_VISIBLE_LINES &&\n                  scroll <= 16 * MAIN_HELP_VISIBLE_LINES)", "(scroll >= 11 * MAIN_HELP_VISIBLE_LINES &&\n                  scroll <= 15 * MAIN_HELP_VISIBLE_LINES)"),
    ("/* ACTION GAMEPLAY: illustrative PAK scene with nine touch areas.", "/* MAIN GAMEPLAY: illustrative PAK scene with nine touch areas."),
]


def _restore_pre_help17_model(source: str) -> str:
    assert source.count("#define MAIN_HELP_MAX_LINES 119") == 1
    assert source.count(_POST_HELP17_MODEL) == 1
    return source.replace("#define MAIN_HELP_MAX_LINES 119",
                          "#define MAIN_HELP_MAX_LINES 112", 1).replace(
                              _POST_HELP17_MODEL, _PRE_HELP17_MODEL, 1)


def _restore_pre_help17_actions(source: str) -> str:
    for current, previous in _HELP17_ACTION_DELTA:
        assert source.count(current) == 1, "HELP17 historical delta drift"
        source = source.replace(current, previous, 1)
    start_tag = "/* Complete illustrative gameplay frame in 128x80,"
    end_tag = "static int paintHelp("
    assert source.count(start_tag) == 1 and source.count(end_tag) == 1
    start = source.index(start_tag)
    end = source.index(end_tag, start)
    source = source[:start] + source[end:]
    first_tag = "    if (menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL) {"
    next_tag = "    else if (menuSystem->scrollIndex == MAIN_HELP_HUD_PAGE_SCROLL) {"
    assert source.count(first_tag) == 1 and source.count(next_tag) == 1
    first = source.index(first_tag, source.index("static int paintHelp("))
    last = source.index(next_tag, first)
    return (source[:first] +
            "    if (menuSystem->scrollIndex == MAIN_HELP_HUD_PAGE_SCROLL) {" +
            source[last + len(next_tag):])


def restore_pre_help_page4_model(source: str) -> str:
    source = restore_pre_help_weapon_sweep_model(source)
    source = _restore_pre_help17_model(source)
    assert source.count(_POST_PAGE4_MODEL) == 1, "HELP page4 text source drift"
    return source.replace(_POST_PAGE4_MODEL, _PRE_PAGE4_MODEL, 1)


# RES60-P75: invert only the intentional lifetime changes before older HELP
# history is reconstructed. The eight exact hunks come from the P74b->P75
# production diff; historical SHA oracles remain unchanged.
_RES60_P75_HELP_DELTA = (
    ("#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n\n#include \"DoomRPG.h\"\n",
     "#include <stdio.h>\n#include <string.h>\n\n#include \"DoomRPG.h\"\n"),
    ("static int helpSceneBreathStep = -1;\n/* Cached 128x16 RGB565 downsample of the *real* gameplay HUD (k/m/l/o/a).\n * A bounded 4096-byte lazy HELP owner, never resident during gameplay.\n * Never stores a second full framebuffer or a world/gameplay state owner. */\n#define HELP_BOTTOM_BYTES (MAIN_HELP_HUD_BAR_WIDTH * MAIN_HELP_HUD_BAR_HEIGHT * sizeof(uint16_t))\nstatic uint16_t* helpBottomHudMini;\nstatic uint8_t helpBottomHudReady;\n/* The exact 4x3 native weapon-selector grid is sampled once from its PAK\n * icons, before repainting the HELP background. 144x60x2=17280 B,\n * owned only while the weapon HELP page is selected.\n * Enlarged into the former bottom-caption space, not a second framebuffer.\n * No active PlayerState is created. */\n#define HELP_WEAPON_BYTES (MAIN_HELP_WEAPON_MINI_W * MAIN_HELP_WEAPON_MINI_H * sizeof(uint16_t))\nstatic uint16_t* helpWeaponMini;\nstatic uint8_t helpWeaponMiniReady;\nstatic uint8_t helpWeaponMiniAttempted;\n\nstatic void helpReleaseWeaponMini(void) {\n    free(helpWeaponMini);\n    helpWeaponMini = NULL;\n    helpWeaponMiniReady = 0U;\n    helpWeaponMiniAttempted = 0U;\n}\nstatic void helpReleaseBottomMini(void) {\n    free(helpBottomHudMini);\n    helpBottomHudMini = NULL;\n    helpBottomHudReady = 0U;\n}\nstatic void helpStop(void) {\n    helpReleaseWeaponMini();\n    helpReleaseBottomMini();\n    if (helpSpaceOwner != NULL) {\n        if (helpHudBarBG.imgBitmap != NULL)\n",
     "static int helpSceneBreathStep = -1;\n/* Cached 128x16 RGB565 downsample of the *real* gameplay HUD (k/m/l/o/a).\n * One 4096-byte bounded BSS miniature, built only on first visit to page 10.\n * Never stores a second full framebuffer or a world/gameplay state owner. */\nstatic uint16_t helpBottomHudMini[MAIN_HELP_HUD_BAR_WIDTH *\n                                  MAIN_HELP_HUD_BAR_HEIGHT];\nstatic uint8_t helpBottomHudReady;\n/* The exact 4x3 native weapon-selector grid is sampled once from its PAK\n * icons, before repainting the HELP background. 144x60x2=17280 B BSS.\n * Enlarged into the former bottom-caption space, not a second framebuffer.\n * No active PlayerState is created. */\nstatic uint16_t helpWeaponMini[MAIN_HELP_WEAPON_MINI_W *\n                               MAIN_HELP_WEAPON_MINI_H];\nstatic uint8_t helpWeaponMiniReady;\nstatic uint8_t helpWeaponMiniAttempted;\n\nstatic void helpStop(void) {\n    if (helpSpaceOwner != NULL) {\n        if (helpHudBarBG.imgBitmap != NULL)\n"),
    ("\nstatic int helpStart(DoomRPG_t* doomRpg) {\n    if (doomRpg == NULL || helpSpaceOwner != NULL || helpSpaceActive ||\n        helpBottomHudMini != NULL || helpWeaponMini != NULL)\n        return 0;\n    /* Uses the same native PAK-backed c.bmp as ST_INTRO, but does not\n",
     "\nstatic int helpStart(DoomRPG_t* doomRpg) {\n    if (doomRpg == NULL || helpSpaceOwner != NULL || helpSpaceActive)\n        return 0;\n    /* Uses the same native PAK-backed c.bmp as ST_INTRO, but does not\n"),
    ("    if (fb == NULL) return 0;\n    if (!helpBottomHudReady) {\n        if (helpBottomHudMini == NULL)\n            helpBottomHudMini = (uint16_t*)malloc(HELP_BOTTOM_BYTES);\n        if (helpBottomHudMini == NULL) {\n            printf(\"[MAINHELP] BOTTOM-HUD OOM bytes=%u\\n\", (unsigned int)HELP_BOTTOM_BYTES);\n            return 0;\n        }\n        if (!EspNativeGameplayHud_paintHelpBottomBand(fb)) {\n            helpReleaseBottomMini();\n            printf(\"[MAINHELP] BOTTOM-HUD FAIL native k/m/l/o/a ownership\\n\");\n            return 0;\n",
     "    if (fb == NULL) return 0;\n    if (!helpBottomHudReady) {\n        if (!EspNativeGameplayHud_paintHelpBottomBand(fb)) {\n            printf(\"[MAINHELP] BOTTOM-HUD FAIL native k/m/l/o/a ownership\\n\");\n            return 0;\n"),
    ("    helpWeaponMiniAttempted = 1U;\n    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;\n    helpWeaponMini = (uint16_t*)malloc(HELP_WEAPON_BYTES);\n    if (helpWeaponMini == NULL) goto done;\n    if (!EspEntityDefTypeCatalog_isReady() &&\n        (!EspAssetPack_findEntry(\"/entities.db\", &entities) ||\n",
     "    helpWeaponMiniAttempted = 1U;\n    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;\n    if (!EspEntityDefTypeCatalog_isReady() &&\n        (!EspAssetPack_findEntry(\"/entities.db\", &entities) ||\n"),
    ("     * Downsample nearest-neighbour over the FULL closed source rectangle\n     * (including right and bottom borders) to x8..151 / y39..98.\n     * Retain just one bounded page-owned RGB565 miniature (17,280 B). */\n    for (y = 0; y < MAIN_HELP_WEAPON_MINI_H; ++y) {\n        const int sy = 35 + y * 83 / (MAIN_HELP_WEAPON_MINI_H - 1);\n",
     "     * Downsample nearest-neighbour over the FULL closed source rectangle\n     * (including right and bottom borders) to x8..151 / y39..98.\n     * Retain just one bounded static RGB565 miniature (17,280 B). */\n    for (y = 0; y < MAIN_HELP_WEAPON_MINI_H; ++y) {\n        const int sy = 35 + y * 83 / (MAIN_HELP_WEAPON_MINI_H - 1);\n"),
    ("done:\n    EspAssetPack_close();\n    if (!ok) {\n        free(helpWeaponMini);\n        helpWeaponMini = NULL;\n    }\n    printf(\"[MAINHELP] WEAPON-PREVIEW ready=%u source=real-native-grid/PAK icons=12 layout=4x3 mini=%ux%u bytes=%u world=no playerMutation=no packClosed=%u\\n\",\n           ok ? 1U : 0U,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_W,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_H,\n           (unsigned int)HELP_WEAPON_BYTES,\n           EspAssetPack_isOpen() ? 0U : 1U);\n    return ok;\n",
     "done:\n    EspAssetPack_close();\n    printf(\"[MAINHELP] WEAPON-PREVIEW ready=%u source=real-native-grid/PAK icons=12 layout=4x3 mini=%ux%u bytes=%u world=no playerMutation=no packClosed=%u\\n\",\n           ok ? 1U : 0U,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_W,\n           (unsigned int)MAIN_HELP_WEAPON_MINI_H,\n           (unsigned int)sizeof(helpWeaponMini),\n           EspAssetPack_isOpen() ? 0U : 1U);\n    return ok;\n"),
    ("    end = menuSystem->scrollIndex + visible;\n\n    if (menuSystem->scrollIndex != MAIN_HELP_WEAPON_PAGE_SCROLL &&\n        (helpWeaponMini != NULL || helpWeaponMiniAttempted))\n        helpReleaseWeaponMini();\n    if (menuSystem->scrollIndex != MAIN_HELP_GAMEPLAY_PAGE_SCROLL &&\n        menuSystem->scrollIndex != MAIN_HELP_WEAPON_PAGE_SCROLL &&\n        menuSystem->scrollIndex != MAIN_HELP_BOTTOM_HUD_PAGE_SCROLL &&\n        helpBottomHudMini != NULL)\n        helpReleaseBottomMini();\n    if ((menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||\n         menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) &&\n",
     "    end = menuSystem->scrollIndex + visible;\n\n    if ((menuSystem->scrollIndex == MAIN_HELP_GAMEPLAY_PAGE_SCROLL ||\n         menuSystem->scrollIndex == MAIN_HELP_WEAPON_PAGE_SCROLL) &&\n"),
)


def restore_pre_res60_p75_help(source: str) -> str:
    for current, previous in _RES60_P75_HELP_DELTA:
        assert source.count(current) == 1, "RES60-P75 HELP lifetime delta drift"
        source = source.replace(current, previous, 1)
    return source


def restore_pre_help_page4_actions(source: str) -> str:
    source = restore_pre_res60_p75_help(source)
    source = restore_pre_help_weapon_sweep_actions(source)
    source = _restore_pre_help17_actions(source)
    assert source.count(_POST_PAGE234_COMMENT) == 1, "HELP page2/3 comment drift"
    assert source.count(_POST_PAGE234_COLOR) == 1, "HELP page2/3 white ink drift"
    source = source.replace(_POST_PAGE234_COMMENT, _POST_PAGE4_COMMENT, 1)
    source = source.replace(_POST_PAGE234_COLOR, _POST_PAGE4_COLOR, 1)
    assert source.count(_POST_PAGE4_COMMENT) == 1, "HELP page4 comment drift"
    assert source.count(_POST_PAGE4_COLOR) == 1, "HELP page4 white ink drift"
    return source.replace(_POST_PAGE4_COMMENT, _PRE_PAGE4_COMMENT, 1).replace(
        _POST_PAGE4_COLOR, _PRE_PAGE4_COLOR, 1)


# HELP weapon sweep on the current 17-page guide; restore exact pre-sweep text
# before reversing earlier HELP milestones and checking frozen Git blob SHAs.
def restore_pre_help_weapon_sweep_actions(source: str) -> str:
    replacements = (
        ("            MAIN_HELP_WEAPON_PAGE_SCROLL + 1);\n        if (title == NULL || caption == NULL ||\n            visible != MAIN_HELP_VISIBLE_LINES) return 0;\n        /* Always start at the first weapon when entering page 12/17.\n         * Subsequent starfield/breath repaints keep the same epoch. */\n        if (helpLoggedScroll != MAIN_HELP_WEAPON_PAGE_SCROLL)\n            helpWeaponSweepEpoch = DoomRPG_GetUpTimeMS();\n        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);\n        DoomRPG_setFontColor(doomRpg, 0xffffffffU);\n        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);\n        helpDrawWeaponButtonCue(framebuffer);\n        if (helpWeaponMiniReady) {\n            helpDrawWeaponGridMini(framebuffer, helpWeaponSweepSlot(\n                DoomRPG_GetUpTimeMS() - helpWeaponSweepEpoch));\n        }\n        else {\n            /* Corrupt/missing PAK fails closed, never a fabricated weapon. */\n",
         "            MAIN_HELP_WEAPON_PAGE_SCROLL + 1);\n        if (title == NULL || caption == NULL ||\n            visible != MAIN_HELP_VISIBLE_LINES) return 0;\n        helpDrawThemedPageTitle(doomRpg, canvas, title, 12, 14);\n        DoomRPG_setFontColor(doomRpg, 0xffffffffU);\n        EspNativeCanvas_drawText(canvas, caption, 12, 27, 0);\n        helpDrawWeaponButtonCue(framebuffer);\n        if (helpWeaponMiniReady) {\n            helpDrawWeaponGridMini(framebuffer);\n        }\n        else {\n            /* Corrupt/missing PAK fails closed, never a fabricated weapon. */\n"),
        ("               MAIN_HELP_WEAPON_MINI_X + x] =\n                helpWeaponMini[sourceY * MAIN_HELP_WEAPON_MINI_W + x];\n    }\n\n    /* Source rows 0..19 / 20..39 / 40..59 occupy 26 / 25 / 25\n     * destination rows (ceil boundaries), so frames follow the real\n     * nearest-neighbour scale rather than an invented 20px layout. */\n    for (slot = 0; slot < (int)ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT;\n         ++slot) {\n        const int column = slot % 4, row = slot / 4;\n        const int left = MAIN_HELP_WEAPON_MINI_X + column * 36;\n        const int right = left + 35;\n        const int top = MAIN_HELP_WEAPON_MINI_Y +\n                        (row * MAIN_HELP_WEAPON_DRAW_H + 2) / 3;\n        const int bottom = MAIN_HELP_WEAPON_MINI_Y +\n                        ((row + 1) * MAIN_HELP_WEAPON_DRAW_H + 2) / 3 - 1;\n        const uint16_t ink = slot == (int)activeSlot ? 0x07e0U : 0x4208U;\n        for (inset = 0; inset < 2; ++inset) {\n            const int l = left + inset, r = right - inset;\n            const int t = top + inset, b = bottom - inset;\n            for (x = l; x <= r; ++x) {\n                fb[t * DOOMRPG_LOGICAL_WIDTH + x] = ink;\n                fb[b * DOOMRPG_LOGICAL_WIDTH + x] = ink;\n            }\n            for (y = t + 1; y < b; ++y) {\n                fb[y * DOOMRPG_LOGICAL_WIDTH + l] = ink;\n                fb[y * DOOMRPG_LOGICAL_WIDTH + r] = ink;\n            }\n        }\n    }\n}\n\n/* WEAPON SELECT: the actual x100..159 ammo touch-zone from the shared\n",
         "               MAIN_HELP_WEAPON_MINI_X + x] =\n                helpWeaponMini[sourceY * MAIN_HELP_WEAPON_MINI_W + x];\n    }\n}\n\n/* WEAPON SELECT: the actual x100..159 ammo touch-zone from the shared\n"),
        ("           EspAssetPack_isOpen() ? 0U : 1U);\n    return ok;\n}\n/* Render the same immutable 144x60 PAK cache in the current 144x76\n * fullscreen HELP viewport, then replace the downsampled equipped rim with\n * a complete 2px border per cell. No second cache, no extra present().\n * Exactly one green border advances through the 12 slots. */\nstatic uint8_t helpWeaponSweepSlot(uint32_t elapsedMs) {\n    return (uint8_t)((elapsedMs / MAIN_HELP_WEAPON_SWEEP_MS) %\n                     ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT);\n}\n\nstatic void helpDrawWeaponGridMini(uint16_t* fb, uint8_t activeSlot) {\n    int x, y, slot, inset;\n    if (fb == NULL || !helpWeaponMiniReady ||\n        activeSlot >= ESP_NATIVE_GAMEPLAY_HUB_WEAPON_GRID_SLOT_COUNT)\n        return;\n    for (y = 0; y < MAIN_HELP_WEAPON_DRAW_H; ++y) {\n        const int sourceY = y * MAIN_HELP_WEAPON_MINI_H /\n                            MAIN_HELP_WEAPON_DRAW_H;\n",
         "           EspAssetPack_isOpen() ? 0U : 1U);\n    return ok;\n}\nstatic void helpDrawWeaponGridMini(uint16_t* fb) {\n    int x, y;\n    if (fb == NULL || !helpWeaponMiniReady) return;\n    for (y = 0; y < MAIN_HELP_WEAPON_DRAW_H; ++y) {\n        const int sourceY = y * MAIN_HELP_WEAPON_MINI_H /\n                            MAIN_HELP_WEAPON_DRAW_H;\n"),
        ("    helpBottomHudReady = 0U;\n    helpWeaponMiniReady = 0U;\n    helpWeaponMiniAttempted = 0U;\n    helpWeaponSweepEpoch = 0U;\n    /* Once the gameplay lease has closed, this read-only peek still finds\n     * the last COMMITTED raw-flash map header. It never stages/loads a map. */\n    {\n",
         "    helpBottomHudReady = 0U;\n    helpWeaponMiniReady = 0U;\n    helpWeaponMiniAttempted = 0U;\n    /* Once the gameplay lease has closed, this read-only peek still finds\n     * the last COMMITTED raw-flash map header. It never stages/loads a map. */\n    {\n"),
        ("    helpBottomHudReady = 0U;\n    helpWeaponMiniReady = 0U;\n    helpWeaponMiniAttempted = 0U;\n    helpWeaponSweepEpoch = 0U;\n    EspNativeHelpScene_reset();\n}\n\n",
         "    helpBottomHudReady = 0U;\n    helpWeaponMiniReady = 0U;\n    helpWeaponMiniAttempted = 0U;\n    EspNativeHelpScene_reset();\n}\n\n"),
        ("static Image_t helpHudBarBG;\nstatic DoomRPG_t* helpSpaceOwner;\nstatic uint32_t helpSpaceEpoch;\nstatic uint32_t helpWeaponSweepEpoch;\nstatic int helpSpaceShift;\nstatic int helpSpaceActive;\nstatic int helpLoggedScroll = -1;\n",
         "static Image_t helpHudBarBG;\nstatic DoomRPG_t* helpSpaceOwner;\nstatic uint32_t helpSpaceEpoch;\nstatic int helpSpaceShift;\nstatic int helpSpaceActive;\nstatic int helpLoggedScroll = -1;\n"),
        (" * The TOP HUD miniature retains its existing y43 position. */\n#define MAIN_HELP_BOTTOM_HUD_BAR_Y (MAIN_HELP_HUD_BAR_Y - 12)\n#define MAIN_HELP_WEAPON_PAGE_SCROLL (11 * MAIN_HELP_VISIBLE_LINES)\n/* 12 slots in 3.84 s, on the existing HELP breath/scroll repaint cadence. */\n#define MAIN_HELP_WEAPON_SWEEP_MS 320U\n/* Keep the original 144x60 cached grid, enlarge only its presentation to\n * 144x76 down to y114 without growing the 17280-byte owner. */\n#define MAIN_HELP_WEAPON_MINI_X 8\n",
         " * The TOP HUD miniature retains its existing y43 position. */\n#define MAIN_HELP_BOTTOM_HUD_BAR_Y (MAIN_HELP_HUD_BAR_Y - 12)\n#define MAIN_HELP_WEAPON_PAGE_SCROLL (11 * MAIN_HELP_VISIBLE_LINES)\n/* Keep the original 144x60 cached grid, enlarge only its presentation to\n * 144x76 down to y114 without growing the 17280-byte owner. */\n#define MAIN_HELP_WEAPON_MINI_X 8\n"),
    )
    for current, previous in replacements:
        assert source.count(current) == 1, ("HELP weapon sweep historical delta drift", current[:80])
        source = source.replace(current, previous, 1)
    return source


# HELP weapon sweep on the current 17-page guide; restore exact pre-sweep text
# before reversing earlier HELP milestones and checking frozen Git blob SHAs.
def restore_pre_help_weapon_sweep_model(source: str) -> str:
    replacements = (
        ("    \"\",\n    \"\",\n    \"WEAPON SELECT\",\n    \"Tap weapon icon\",\n    \"\",\n    \"\",\n    \"\",\n",
         "    \"\",\n    \"\",\n    \"WEAPON SELECT\",\n    \"Tap gun icon\",\n    \"\",\n    \"\",\n    \"\",\n"),
    )
    for current, previous in replacements:
        assert source.count(current) == 1, ("HELP weapon sweep historical delta drift", current[:80])
        source = source.replace(current, previous, 1)
    return source
