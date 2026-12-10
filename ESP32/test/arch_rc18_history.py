"""Strict inverse of ARCH-RC18's two public symbol-owner handoffs.

Only for immutable historical Git SHA oracles. This never runs on firmware,
and does not relax any expected historical blob SHA.
"""

def restore_pre_uac_p1_menu_touch(source: str) -> str:
    """Strict UAC-P1 inverse before frozen SDL-F29/RC18 blob comparisons.

    This removes ONLY our independent preview path in the host oracle.
    Firmware continues to compile the unchanged new UAC path.
    """
    def undo(new: str, old: str) -> None:
        nonlocal source
        assert source.count(new) == 1, ("UAC-P1 menu delta drift", new[:90])
        source = source.replace(new, old, 1)

    # P5c: exact inverse of the logo handoff and reveal requests.
    undo("    /* OPTIONS keeps the physical logo, never the menu-only heap cache. */\n    if(item==DOOMRPG_ESP32_MAIN_MENU_ACTION_OPTIONS)\n        EspUacMenuPreview_logoHandoff(1);\n    const int fullChild=item==DOOMRPG_ESP32_MAIN_MENU_ACTION_HELP ||\n        (item==DOOMRPG_ESP32_MAIN_MENU_ACTION_LOAD && !EspNativeGameplaySave_mainSelectorActive());\n    EspUacMenuPreview_requestRootReveal(fullChild?2:0);\n", "")
    undo("    EspUacMenuPreview_logoHandoff(0);\n    EspUacMenuPreview_requestRootReveal(0);\n", "")
    undo("        else if (result == -1 && touchActive && touchDoomRpg != NULL) {\n            EspUacMenuPreview_requestRootReveal(1);\n            (void)DoomRPG_esp32MainMenuRecover(touchDoomRpg, \"slot-selector-back\");\n            EspUacMenuPreview_requestRootReveal(0);\n        }", "        else if (result == -1 && touchActive && touchDoomRpg != NULL)\n            (void)DoomRPG_esp32MainMenuRecover(touchDoomRpg, \"slot-selector-back\");")
    # LOAD-SAVE-UI P1 forwards exact physical coordinates to its modal owner.
    undo('EspNativeGameplaySave_mainSelectorTapPhysical(screenX, screenY)',
         'EspNativeGameplaySave_mainSelectorTap(screenX / 2, screenY / 2)')
    undo(
        '#include "native_main_menu_touch_layout.h"\n'
        '#include "esp_uac_menu_preview.h"\n'
        '#include "esp_uac_bmp32.h"\n',
        '#include "native_main_menu_touch_layout.h"\n'
    )
    undo(
        '/* Query ONLY the proven main-menu selection owner, not an independent index. */\n'
        'int EspUacMenuPreview_selectedIndex(void) {\n'
        '    if (!touchActive || EspNativeRootOwners_live()->menuSystem == NULL ||\n'
        '        EspNativeRootOwners_live()->menuSystem->menu != MENU_MAIN) return -1;\n'
        '    return EspNativeRootOwners_live()->menuSystem->selectedIndex;\n'
        '}\n\n',
        ''
    )
    undo(
        '    /* A transition or LOAD modal must never inherit the physical SD overlay. */\n'
        '    EspUacMenuPreview_reset();\n\n',
        ''
    )
    # P4d exposes the existing confirmation gate to the physical overlay.
    # The getter is a new presentation-only delta, not part of frozen F29.
    undo(
        '/* Read-only view of the existing confirmation gate; no second arm owner. */\n'
        'int EspUacMenuPreview_armedItem(void) { return lastTappedItem; }\n',
        ''
    )
    start = '    /* The original logo was a no-op tap area.'
    stop = '\n    if (hit != gateSelectedItem) {'
    assert source.count(start) == 1 and source.count(stop) == 1
    a = source.index(start)
    b = source.index(stop, a)
    source = source[:a] + (
        '    hit = gateHitItem(screenX, screenY);\n\n'
        '    if (hit < 0) {\n'
        '        lastTappedItem = -1;\n'
        '        downstreamTapCallback(screenX, screenY, pressure, rawX, rawY);\n'
        '        return;\n'
        '    }\n'
    ) + source[b:]
    undo(
        '        /* Feed the EXISTING selection/paint/hash owner a point in its\n'
        '         * matching old 54x24 card. Original physical touch is logged above.\n'
        '         * Never fork the MENU_MAIN model, action or double-tap contract. */\n'
        '        if (EspUacMenuPreview_mode() != 0)\n'
        '            downstreamTapCallback(260, (int16_t)(40 + 54 * hit),\n'
        '                                  pressure, rawX, rawY);\n'
        '        else\n'
        '            downstreamTapCallback(screenX, screenY, pressure, rawX, rawY);\n',
        '        downstreamTapCallback(screenX, screenY, pressure, rawX, rawY);\n'
    )
    undo(
        '    else {\n'
        '        /* The original Options/Video/Sound native callback stays active;\n'
        '         * only the physical UAC overlay is retained for those subpages. */\n'
        '        if(callback==NULL || !EspUacMenuPreview_optionsActive())\n'
        '            EspUacMenuPreview_reset();\n'
        '        downstreamTapCallback = callback;\n'
        '        PlatformInput_setTapCallbackBase(callback);\n'
        '    }\n}',
        '    else {\n'
        '        downstreamTapCallback = callback;\n'
        '        PlatformInput_setTapCallbackBase(callback);\n'
        '    }\n}'
    )
    # UAC-120-DEFAULT arms the physical UI without allocating during
    # the legacy main-menu touch-activation/hash oracle. Strictly strip ONLY
    # this explicit new callback intent before checking immutable old SHAs.
    undo(
        '    /* No allocation here: the first physical MENU_MAIN present follows\n'
        '     * the strict root heap/FNV checks and prepares UAC-120 at that point. */\n'
        '    EspUacMenuPreview_armDefault();\n',
        ''
    )
    assert 'EspUacMenuPreview' not in source and 'EspUacMenu_hitPhysical' not in source
    return source


def restore_pre_rc18_menu_touch(source: str) -> str:
    source = restore_pre_uac_p1_menu_touch(source)
    new = (
        "/* ARCH-RC18: explicit native facade for menu-gated registration.\n"
        " * Generic sampling remains in PlatformInput_setTapCallbackBase(). */\n"
        "void PlatformInput_setTapCallback(PlatformTapCallback callback) {"
    )
    old = "void __wrap_PlatformInput_setTapCallback(PlatformTapCallback callback) {"
    assert source.count(new) == 1, "RC18 public callback facade drift"
    source = source.replace(new, old, 1)
    leaf = "PlatformInput_setTapCallbackBase("
    assert source.count(leaf) == 4, "RC18 PlatformInput raw C ABI drift"
    return source.replace(leaf, "__real_PlatformInput_setTapCallback(")
