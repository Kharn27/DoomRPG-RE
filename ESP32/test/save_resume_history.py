#!/usr/bin/env python3
"""P0f-e: exact source inverses for earlier immutable source parity oracles."""
MIGRATIONS = {
  "esp_native_gameplay_save.cpp": [
    [
      "uint8_t lastOperationOk;\n",
      "uint8_t lastOperationOk;\nEspSaveResumeReceipt resumeReceipt{};\nstatic_assert(sizeof(EspSaveResumeReceipt) == 24U, \"bounded LOAD receipt\");\n"
    ],
    [
      "EspNativeSaveLoadResult loadNow(void) {\n",
      "EspNativeSaveLoadResult loadNow(void) {\n    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;\n"
    ],
    [
      "    return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;\n}\n\n/*\n * V1..V12",
      "    resumeReceipt = {record->runtimeFNV1a, record->sourceBytes,\n                     record->sourceCrc32, record->recordCrc32,\n                     record->version, loaded.fileBytes, selectedPath.slot,\n                     static_cast<uint8_t>(selectedPath.role),\n                     static_cast<uint8_t>(record->targetMapId),\n                     ESP_SAVE_RESUME_PENDING};\n    return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;\n}\n\n/*\n * V1..V12"
    ],
    [
      "extern \"C\" EspNativeSaveLoadResult EspNativeGameplaySave_loadCheckpointResult(void) {\n    EspLoadSave_release();",
      "extern \"C\" EspSaveResumeState EspNativeGameplaySave_resumeOutcome(void) {\n    return static_cast<EspSaveResumeState>(resumeReceipt.state);\n}\n\nextern \"C\" int EspNativeGameplaySave_publishResume(void) {\n    const EspPlayerViewState* view = EspPlayerView_view();\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    if (view == nullptr || view->active != 1U || runtime == nullptr ||\n        !EspMapResidentLifecycle_isReady() || EspAssetPack_isOpen() ||\n        !EspSaveResume_tryPublish(&resumeReceipt, view->targetMapId,\n            runtime->arenaFNV1a, runtime->sourceBytes, runtime->sourceCrc32,\n            EspNativeGameplaySession_isActive(),\n            EspNativeTransitionPresentation_isLoadingActive())) return 0;\n    if (lastOperation == 2U) lastOperationOk = 1U;\n    printf(\"[NATIVESAVE] LOAD-PUBLISHED slot=%u role=%u version=%u bytes=%u map=%u crc=%08lx runtime=%08lx session=playable\\n\",\n           (unsigned)resumeReceipt.slot, (unsigned)resumeReceipt.role,\n           (unsigned)resumeReceipt.version, (unsigned)resumeReceipt.fileBytes,\n           (unsigned)resumeReceipt.map, (unsigned long)resumeReceipt.recordCrc,\n           (unsigned long)resumeReceipt.runtimeFNV);\n    return 1;\n}\n\nextern \"C\" void EspNativeGameplaySave_abortResume(const char* reason) {\n    if (!EspSaveResume_abort(&resumeReceipt)) return;\n    if (lastOperation == 2U) lastOperationOk = 0U;\n    printf(\"[NATIVESAVE] LOAD-RESUME-FAILED slot=%u role=%u map=%u crc=%08lx reason=%s published=no\\n\",\n           (unsigned)resumeReceipt.slot, (unsigned)resumeReceipt.role,\n           (unsigned)resumeReceipt.map, (unsigned long)resumeReceipt.recordCrc,\n           reason != nullptr ? reason : \"unknown\");\n}\n\nextern \"C\" EspNativeSaveLoadResult EspNativeGameplaySave_loadCheckpointResult(void) {\n    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;\n    EspLoadSave_release();"
    ],
    [
      "     * V1..V11 do not serialize the legacy return route. Never leak a route from",
      "     * V1..V12 do not serialize the legacy return route. Never leak a route from"
    ],
    [
      "            lastOperationOk = result == ESP_NATIVE_SAVE_LOAD_RESUME_PENDING ? 1U : 0U;\n",
      "            lastOperationOk = 0U; // success belongs to the final resume publication\n"
    ],
    [
      "            if (!lastOperationOk) {\n                printf(\"[NATIVESAVE] LOAD-TERMINAL result=failed",
      "            if (result != ESP_NATIVE_SAVE_LOAD_RESUME_PENDING) {\n                printf(\"[NATIVESAVE] LOAD-TERMINAL result=failed"
    ]
  ],
  "esp_native_gameplay_session.c": [
    [
      "#include \"esp_native_gameplay_session.h\"\n",
      "#include \"esp_native_gameplay_session.h\"\n#include \"esp_native_gameplay_save_ui.h\"\n"
    ],
    [
      "    sessionState.stage = SESSION_STAGE_FAILED;\n",
      "    sessionState.stage = SESSION_STAGE_FAILED;\n    EspNativeGameplaySave_abortResume(reason);\n"
    ],
    [
      "void EspNativeGameplaySession_reset(void) {\n",
      "void EspNativeGameplaySession_reset(void) {\n    EspNativeGameplaySave_abortResume(\"session-reset\");\n"
    ],
    [
      "                sessionState.stage = SESSION_STAGE_ACTIVE;\n                if (EspNativeTransitionPresentation_isLoadingActive()) {",
      "                /* Fresh startup keeps its existing activation ordering.\n                 * Checkpoint resume is not active until the last world/HUD\n                 * present succeeds (or the deferred path already presented). */\n                if (sessionState.checkpointResume == 0U)\n                    sessionState.stage = SESSION_STAGE_ACTIVE;\n                if (EspNativeTransitionPresentation_isLoadingActive()) {"
    ],
    [
      "                printf(\"[ENGINESESSION] READY map=%u angle=%u",
      "                if (sessionState.checkpointResume != 0U) {\n                    sessionState.stage = SESSION_STAGE_ACTIVE;\n                    if (!EspNativeGameplaySave_publishResume()) {\n                        failSession(\"checkpoint resume publication\");\n                        return;\n                    }\n                }\n                printf(\"[ENGINESESSION] READY map=%u angle=%u"
    ]
  ],
  "native_main_menu_actions.c": [
    [
      "[MAINLOAD] READY checkpoint restored; intro=skipped session=resume-pending state=%d",
      "[MAINLOAD] PENDING checkpoint admitted; intro=skipped session=resume-pending state=%d"
    ]
  ]
}

def restore_pre_resume_publication(filename, value):
    for old,new in reversed(MIGRATIONS.get(filename, [])):
        assert value.count(new)==1, "P0f-e exact inverse drift: "+filename
        value=value.replace(new,old,1)
    return value
