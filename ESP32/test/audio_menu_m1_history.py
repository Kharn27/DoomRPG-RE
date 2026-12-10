#!/usr/bin/env python3
"""Exact post-F29 title-music delta reversal; frozen SDL Git blobs unchanged."""

def restore_pre_menu_audio_actions(text: str) -> str:
    include = '#include "esp_audio_entrance_music.h" /* MENU-M0: stop title before action */\n'
    dispatch = (
        "    /* Only confirmed START leaves the title immediately. HELP/OPTIONS\n"
        "     * and the LOAD slot picker are still the same music session. */\n"
        "    if (action == DOOMRPG_ESP32_MAIN_MENU_ACTION_START)\n"
        "        EspEntranceMusic_stopMenuBeforeAction();\n\n"
    )
    valid_load = (
        "    /* A valid slot is now selected. Stop the single SD title owner only\n"
        "     * here, before checkpoint load and map/flash ownership. */\n"
        "    EspEntranceMusic_stopMenuBeforeAction();\n"
    )
    # Reverse only the P6 START transport selection and failure cleanup.
    current_start = "            if (DoomRPG_esp32ActivateMainMenuStart(doomRpg))\n                return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED;\n            EspEntranceMusic_releaseBootOutput(); // failed START cannot orphan a parked driver\n            return DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;"
    old_start = "            return DoomRPG_esp32ActivateMainMenuStart(doomRpg)\n                       ? DOOMRPG_ESP32_MAIN_MENU_DISPATCH_TRANSITIONED\n                       : DOOMRPG_ESP32_MAIN_MENU_DISPATCH_FAILED;"
    assert text.count(current_start)==1, "P6 START failure cleanup drift"
    assert text.count("EspEntranceMusic_stopMenuBeforeStart();")==1, "P6 START handoff drift"
    text = text.replace(current_start, old_start, 1).replace(
        "EspEntranceMusic_stopMenuBeforeStart();", "EspEntranceMusic_stopMenuBeforeAction();", 1)
    # LOAD-SAVE-UI P1 redraws the same visible selector if the second
    # validation fails. Reverse only that bounded delta for the old SHA.
    load_reject = ('        if (EspNativeGameplaySave_mainSelectorActive())\n'
                   '            EspNativeGameplaySave_mainSelectorReject();\n'
                   '        else showNoSaveFeedback(doomRpg);')
    assert text.count(load_reject) == 1, 'LOADUI reject delta drift'
    text = text.replace(load_reject, '        showNoSaveFeedback(doomRpg);', 1)
    pulse = "    EspNativeGameplaySave_serviceArt(DoomRPG_GetTimeMS());\n"
    assert text.count(pulse) == 1, "LOADUI pulse delta drift"
    text = text.replace(pulse, "", 1)
    for delta in (include, dispatch, valid_load):
        assert text.count(delta) == 1, ("MENU-M1 action drift", delta)
        text = text.replace(delta, "", 1)
    return text


def restore_pre_menu_audio_resident(text: str) -> str:
    """Undo P5b reveal permission, then M1 post-teardown title sound."""
    # Shared strict inverse for SDL-F18 and F27. Keep frozen Git SHAs.
    before = "    if (!DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &finalFNV) &&\n        !DoomRPG_esp32MainMenuRecover(doomRpg, \"exit-to-menu-paint\")) {"
    after = "    EspUacMenuPreview_requestRootReveal(1);\n    const int painted = DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &finalFNV);\n    EspUacMenuPreview_requestRootReveal(0);\n    if (!painted &&\n        !DoomRPG_esp32MainMenuRecover(doomRpg, \"exit-to-menu-paint\")) {"
    assert text.count(after) == 1
    text = text.replace(after, before, 1)
    assert text.count('#include "esp_uac_menu_preview.h"\n') == 1
    text = text.replace('#include "esp_uac_menu_preview.h"\n', '', 1)
    include = '#include "esp_audio_entrance_music.h" /* title prestart before menu present */\n'
    hook = (
        "    /* MENU-M1: after gameplay teardown, start the fresh title visit before\n"
        "     * presenting the first main-menu frame, just like cold boot. */\n"
        "    (void)EspEntranceMusic_prestartMenuBeforeFirstFrame();\n"
    )
    assert text.count(include) == 1, "MENU-M1 resident include drift"
    assert text.count(hook) == 1, "MENU-M1 resident handoff drift"
    return text.replace(include, "", 1).replace(hook, "", 1)
