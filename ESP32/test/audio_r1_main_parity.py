"""Strip the AUDIO-R2a main hook for historical root/main SHA parity.

This function is deliberately fail-closed when the exact instrumented
main.cpp changes; it does NOT remove native gameplay or any other features.
"""

from native_boot_legals_history import restore_pre_boot_legals


def restore_pre_audio_r1(text: str) -> str:
    # P0f-f: invert only the recovery polling hook before older main observers.
    from save_recovery_history import restore_pre_load_recovery
    text = restore_pre_load_recovery("main.cpp", text)
    # SAVE P0e-b3b owns exactly the explicit SD mount and its include.
    # Reverse these two independent edits; keep every historical blob SHA.
    for current, original in (
        ('#include "esp_save_sd_backend.h"\n', ''),
        ('sdReady = EspSaveSdMount::begin(cyd::kSdCs, SPI, cyd::kSdFrequency);',
         'sdReady = SD.begin(cyd::kSdCs, SPI, cyd::kSdFrequency);'),
    ):
        assert text.count(current) == 1, ("SAVE mount ownership drift", current)
        text = text.replace(current, original, 1)
    # P5b: remove only the exact additive reveal permission around boot paint.
    for delta in ("#include \"esp_uac_menu_preview.h\"\n", "        EspUacMenuPreview_requestRootReveal(menuBuilt ? 1 : 0);\n", "        EspUacMenuPreview_requestRootReveal(0);\n"):
        assert text.count(delta) == 1, ("P5b boot reveal drift", delta)
        text = text.replace(delta, "", 1)
    # P6d boot provenance: undo exactly the additive Serial-only witness.
    provenance = "#if defined(DOOMRPG_FIRMWARE_SHA) && defined(DOOMRPG_FIRMWARE_ENV)\n        Serial.printf(\"[FIRMWARE] sha=%s env=%s\\n\",DOOMRPG_FIRMWARE_SHA,DOOMRPG_FIRMWARE_ENV);\n#endif\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        Serial.println(\"[AUDIO-BACKEND] profile=test-runner\");\n#else\n        Serial.println(\"[AUDIO-BACKEND] profile=gameplay PCM16=PDM legacyFallback=DAC2\");\n#endif\n"
    assert text.count(provenance) == 1, "P6d boot provenance drift"
    text = text.replace(provenance, "", 1)
    from cyd_test_runner_history import restore_pre_cyd_test_runner
    text = restore_pre_cyd_test_runner(text)
    # GC-SCRIPT P1c opt-in diagnostic only. Historical root SHA stays fixed.
    for block in ("#if defined(DOOMRPG_GC_SCRIPT_TEST)\nextern \"C\" int EspGcScriptTest_service(void);\n#endif\n", "#if defined(DOOMRPG_GC_SCRIPT_TEST)\n    /* The isolated probe takes ownership before another gameplay dispatch.\n     * Main-loop audio and heartbeat still run; no save or touch gameplay after\n     * the first loaded resident session has been handed to the test. */\n    if (!EspGcScriptTest_service())\n#endif\n"):
        assert text.count(block) == 1, "GC-SCRIPT test hook drift"
        text = text.replace(block, "", 1)
    # P7a: reverse only exact observer insertions; preserve historical SHA.
    assert text.count("input.touched() ? \"active\" : \"idle\");\n        EspPerfDualcore_report(EspNativeGameplaySession_isActive() != 0);\n") == 1, "P7a main observer drift"
    text = text.replace("input.touched() ? \"active\" : \"idle\");\n        EspPerfDualcore_report(EspNativeGameplaySession_isActive() != 0);\n", "input.touched() ? \"active\" : \"idle\");\n", 1)
    assert text.count("    printHeartbeat();\n    EspPerfDualcore_phase(P7Phase::Delay);\n    delay(5);") == 1, "P7a main observer drift"
    text = text.replace("    printHeartbeat();\n    EspPerfDualcore_phase(P7Phase::Delay);\n    delay(5);", "    printHeartbeat();\n    delay(5);", 1)
    assert text.count("    EspPerfDualcore_phase(P7Phase::Audio);\n    EspEntranceMusic_service(EspNativeGameplaySession_isActive(), sdReady);\n    EspPerfDualcore_phase(P7Phase::House);") == 1, "P7a main observer drift"
    text = text.replace("    EspPerfDualcore_phase(P7Phase::Audio);\n    EspEntranceMusic_service(EspNativeGameplaySession_isActive(), sdReady);\n    EspPerfDualcore_phase(P7Phase::House);", "    EspEntranceMusic_service(EspNativeGameplaySession_isActive(), sdReady);", 1)
    assert text.count("    EspPerfDualcore_phase(P7Phase::Sfx);\n    EspNativeSfxProbe_service(EspNativeGameplaySession_isActive());") == 1, "P7a main observer drift"
    text = text.replace("    EspPerfDualcore_phase(P7Phase::Sfx);\n    EspNativeSfxProbe_service(EspNativeGameplaySession_isActive());", "    EspNativeSfxProbe_service(EspNativeGameplaySession_isActive());", 1)
    assert text.count("    EspPerfDualcore_phase(P7Phase::Exit);\n    EspNativeResidentGameplay_serviceMenuExit(doomRpg);") == 1, "P7a main observer drift"
    text = text.replace("    EspPerfDualcore_phase(P7Phase::Exit);\n    EspNativeResidentGameplay_serviceMenuExit(doomRpg);", "    EspNativeResidentGameplay_serviceMenuExit(doomRpg);", 1)
    assert text.count("    EspPerfDualcore_phase(P7Phase::Help);\n    DoomRPG_esp32MainMenuHelpService();\n    EspPerfDualcore_phase(P7Phase::Game);") == 1, "P7a main observer drift"
    text = text.replace("    EspPerfDualcore_phase(P7Phase::Help);\n    DoomRPG_esp32MainMenuHelpService();\n    EspPerfDualcore_phase(P7Phase::Game);", "    DoomRPG_esp32MainMenuHelpService();", 1)
    assert text.count("    EspPerfDualcore_phase(P7Phase::Intro);\n    EspEntranceMusic_stopIntroAtHandoff();") == 1, "P7a main observer drift"
    text = text.replace("    EspPerfDualcore_phase(P7Phase::Intro);\n    EspEntranceMusic_stopIntroAtHandoff();", "    EspEntranceMusic_stopIntroAtHandoff();", 1)
    assert text.count("        printHeartbeat();\n        EspPerfDualcore_phase(P7Phase::Delay);\n        delay(5);") == 1, "P7a main observer drift"
    text = text.replace("        printHeartbeat();\n        EspPerfDualcore_phase(P7Phase::Delay);\n        delay(5);", "        printHeartbeat();\n        delay(5);", 1)
    assert text.count("        EspPerfDualcore_phase(P7Phase::Boot);\n        serviceBootLegals();\n        EspPerfDualcore_phase(P7Phase::House);\n") == 1, "P7a main observer drift"
    text = text.replace("        EspPerfDualcore_phase(P7Phase::Boot);\n        serviceBootLegals();\n        EspPerfDualcore_phase(P7Phase::House);\n", "        serviceBootLegals();\n", 1)
    assert text.count("    delay(250);\n    EspPerfDualcore_begin();\n") == 1, "P7a main observer drift"
    text = text.replace("    delay(250);\n    EspPerfDualcore_begin();\n", "    delay(250);\n", 1)
    assert text.count("#include \"soft_xpt2046.h\"\n#include \"esp_perf_dualcore.h\"\n") == 1, "P7a main observer drift"
    text = text.replace("#include \"soft_xpt2046.h\"\n#include \"esp_perf_dualcore.h\"\n", "#include \"soft_xpt2046.h\"\n", 1)
    # P2V physical lamp is presentation-only; preserve all frozen Root-J hashes.
    lamp = "    PlatformVideo_serviceTurnLamp();\n"
    assert text.count(lamp) == 1, "P2V main-loop lamp drift"
    text = text.replace(lamp, "", 1)
    # ARCH-RC9: main loop uses the explicit session coordinator. The
    # historical Root-J2 SHA still describes the original raw public call.
    live = "EspNativeGameplaySessionCoordinator_service(doomRpg);"
    old = "EspNativeGameplaySession_service(doomRpg);"
    assert text.count(live) == 1, "RC9 main loop direct-call drift"
    text = text.replace(live, old, 1)
    # CREDITS-AUDIO P2 parked transport cleanup: reverse only this exact hook.
    parked_cleanup = "    EspEntranceMusic_releaseBootOutput(); // no orphan transport on startup failure\n"
    assert text.count(parked_cleanup) == 1, "CREDITS-AUDIO parked cleanup drift"
    text = text.replace(parked_cleanup, "", 1)
    text = restore_pre_boot_legals(text)
    # MENU-M1 adds a bounded title prestart between model creation and first
    # dashboard present. Reverse ONLY that exact later insertion for Root-J2's
    # frozen, historically tested main.cpp blob.
    title_current = (
        "        /* MENU-M1: title audio is already playing before the first MENU_MAIN\n"
        "         * physical present. A missing WAV never blocks navigation. */\n"
        "        const bool menuBuilt =\n"
        "            doomRpg != nullptr &&\n"
        "            DoomRPG_esp32MainMenuModelBuildMain(doomRpg) != 0;\n"
        "        if (menuBuilt) (void)EspEntranceMusic_prestartMenuBeforeFirstFrame();\n"
        "        engineMainMenuReady =\n"
        "            menuBuilt &&\n"
        "            DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &frameFNV) != 0;\n"
        "        if (!engineMainMenuReady && menuBuilt)\n"
        "            EspEntranceMusic_stopMenuBeforeAction();\n"
    )
    title_original = (
        "        engineMainMenuReady =\n"
        "            doomRpg != nullptr &&\n"
        "            DoomRPG_esp32MainMenuModelBuildMain(doomRpg) != 0 &&\n"
        "            DoomRPG_esp32RepaintOpaqueMainMenu(doomRpg, &frameFNV) != 0;\n"
    )
    assert text.count(title_current) == 1, "MENU-M1 first-title-present drift"
    text = text.replace(title_current, title_original, 1)
    # SOUND-S1 and INTRO-I1 preserve the exact older Root-J2 main image by
    # reversing ONLY their two main-loop/boot insertions. Keep the historical
    # blob SHA, next R2a/R1 inverse and original ownership untouched.
    idle_hook = (
        '    /* SOUND=ON by default: drive DAC2 at digital silence before menus/intro.\n'
        '     * No timer, SD read, ring or audio allocation here. */\n'
        '    EspEntranceMusic_syncIdleOutput();\n'
    )
    intro_hook = (
        '    /* Release the one intro SD File/ring AFTER FINAL-CONTINUE has parked the\n'
        '     * clock, but BEFORE the next clock service starts BSP/flash loading.\n'
        '     * Preserve the native intro C files byte-exact (SDL-F8 regression). */\n'
        '    EspEntranceMusic_stopIntroAtHandoff();\n'
    )
    assert text.count(idle_hook) == 1, "AUDIO-S1 boot idle integration drift"
    assert text.count(intro_hook) == 1, "AUDIO-I1 pre-BSP release integration drift"
    text = text.replace(idle_hook, "", 1).replace(intro_hook, "", 1)
    # SFX-P0 added a strictly temporary PAK-format scan before AUDIO-R2a.
    # Remove precisely the added header and call, retaining the historical
    # fixed Root-J2 Git blob (never update the SHA witness).
    sfx_include = '#include "esp_native_sfx_probe.h"\n'
    sfx_hook = (
        '    /* SFX-P0: first validate the original WAV formats from verified PAK.\n'
        '     * Exactly once per gameplay session, before music producer activity. */\n'
        '    EspNativeSfxProbe_service(EspNativeGameplaySession_isActive());\n'
    )
    assert text.count(sfx_include) == 1, "SFX-P0 header integration drift"
    assert text.count(sfx_hook) == 1, "SFX-P0 one-shot service integration drift"
    text = text.replace(sfx_include, "", 1).replace(sfx_hook, "", 1)
    include = '#include "esp_asset_pack.h"\n#include "esp_audio_entrance_music.h"\n'
    hook = (
        '    /* AUDIO-R2a: selected Entrance soundtrack, SD IMA-ADPCM 22050Hz.\n'
        '     * Game-loop producer owns all SD reads/decoding; DAC timer ISR DRAM-only.\n'
        '     * Automatically stop and close on session or map exit, fail closed. */\n'
        '    EspEntranceMusic_service(EspNativeGameplaySession_isActive(), sdReady);\n'
    )
    assert text.count(include) == 1, "AUDIO-R2a include integration drift"
    assert text.count(hook) == 1, "AUDIO-R2a service integration drift"
    return text.replace(include, '#include "esp_asset_pack.h"\n', 1).replace(hook, "", 1)
