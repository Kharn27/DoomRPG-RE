"""Exact inverse of the post-45c60bd CYD lifecycle fixes for archived body oracles."""
DELTAS = {
  "esp_native_gameplay_player_resources.c": [
    [
      "#include \"esp_native_gameplay_session.h\"\n",
      "#include \"esp_native_gameplay_session.h\"\n#include \"esp_native_transition_presentation.h\"\n"
    ],
    [
      "    EspNativeGameplaySession_service(doomRpg);\n    logCorpus();",
      "    EspNativeGameplaySession_service(doomRpg);\n    /* Session service may synchronously replace the world via HUB LOAD.\n     * Recheck the new session, not the pre-dispatch state. No action leaf\n     * may consume a checkpoint whose loading owner still holds the screen. */\n    if (EspNativeTransitionPresentation_isLoadingActive() &&\n        !EspNativeGameplaySession_isActive()) {\n        printf(\"[ACTIONENGINE] LOAD-BARRIER owner=session admission=deferred mutation=no\\n\");\n        return;\n    }\n    logCorpus();"
    ]
  ],
  "esp_native_resident_gameplay.c": [
    [
      "        ++gameplayState.dialogs;\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE",
      "        if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n            !EspNativeGameplayEventChain_commit(&resume)) {\n            disableGameplay(\"password-chain-commit\");\n            return;\n        }\n\n        ++gameplayState.dialogs;\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE"
    ],
    [
      "    printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=%s",
      "    if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n        !EspNativeGameplayEventChain_commit(&resume)) {\n        disableGameplay(\"password-chain-commit\");\n        return;\n    }\n\n    printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=%s"
    ]
  ],
  "esp_native_gameplay_event_chain.c": [
    [
      "static int eventHasGiveMap(uint16_t eventIndex) {\n    EspMapEventDescriptor descriptor;\n    if (!eventDescriptorForIndex(eventIndex, &descriptor)) return 0;\n    for (uint32_t i = 0U; i < descriptor.commandCount; ++i) {\n        EspMapByteCode command;\n        if (!EspMapEvents_getCommand(&descriptor, i, &command)) return 0;\n        if (command.id == ESP_MAP_OPCODE_GIVEMAP) return 1;\n    }\n    return 0;\n}\n\nstatic int interactionOpcodeSupported(uint8_t codeId) {",
      "static int interactionOpcodeSupported(uint8_t codeId) {"
    ],
    [
      "    /* A credit grant uses the existing player snapshot. Once the enclosing\n     * dialog frame publishes, close that journal too, so a stale rollback\n     * cannot take back a committed grant. Other synchronous families keep\n     * their established lifetime. */",
      "    /* Once the enclosing frame or next modal publishes, retire its matching\n     * journal even if it carries only state mutations (no cosmetic effects).\n     * A stale rollback must not undo already published state. */"
    ],
    [
      "                result->globalCommandIndex == transaction.firstGlobal &&\n                eventHasGiveMap(transaction.sourceEventIndex)) clearTransaction();",
      "                result->globalCommandIndex == transaction.firstGlobal) clearTransaction();"
    ],
    [
      "                if (!Esp32PlatformVideo_present())\n                    printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=present\\n\");",
      "                if (!EspNativeGameplayDialog_isActive() && !Esp32PlatformVideo_present())\n                    printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=present\\n\");"
    ]
  ]
}
def restore_pre_cyd_load_modal(filename, source):
    binary = isinstance(source, bytes)
    for before, after in reversed(DELTAS.get(filename, [])):
        if binary:
            before, after = before.encode("utf-8"), after.encode("utf-8")
        assert source.count(after) == 1, (filename, "CYD LOAD/modal delta drift")
        source = source.replace(after, before, 1)
    return source
