#!/usr/bin/env python3
"""P0f-f: exact source inverse before P0f-e and older historical oracles."""
MIGRATIONS = {
  "esp_native_gameplay_save.cpp": [
    [
      "EspSaveResumeReceipt resumeReceipt{};\n",
      "EspSaveResumeReceipt resumeReceipt{};\nEspNativeGameplayPlayerState loadRollbackPlayer{};\nuint32_t resumeStartedMs;\nuint16_t loadRollbackCompletion;\nbool loadRollbackArmed;\nbool loadRecoveryQueued;\nbool loadFromGameplay;\n"
    ],
    [
      "void resetFailedLoad(void) {\n    EspMapResidentLifecycle_resetAll();\n    resetSpawnOwners();\n}",
      "bool captureLoadRollback(void) {\n    if (!EspNativeGameplayPlayerState_snapshot(&loadRollbackPlayer)) return false;\n    loadRollbackCompletion = EspNativeGameplayPlayerState_completionCheckpoint();\n    loadRollbackArmed = true;\n    loadFromGameplay = EspNativeGameplaySession_isActive() != 0;\n    return true;\n}\n\nvoid rollbackLoadPlayer(void) {\n    if (!loadRollbackArmed) return;\n    loadRollbackArmed = false;\n    (void)EspNativeGameplayPlayerState_restore(&loadRollbackPlayer);\n    (void)EspNativeGameplayPlayerState_restoreCompletionCheckpoint(loadRollbackCompletion);\n    // The source map has been destroyed: its return route is no longer usable.\n    EspNativeGameplaySave_clearTransitionRoute();\n}\n\nvoid resetFailedLoad(void) {\n    // Release partial restore allocations before invalidating their map.\n    EspNativeGameplayMonsterPosition_reset();\n    EspNativeGameplayMonsterActivation_reset();\n    EspNativeGameplayMonsterState_reset();\n    EspNativeGameplayMonsterDrop_reset();\n    EspNativeGameplayActionEngine_reset();\n    EspNativeGameplayPlayerResources_reset();\n    EspMapResidentLifecycle_resetAll();\n    resetSpawnOwners();\n    rollbackLoadPlayer();\n    // MENU_MAIN already owns its synchronous recovery. HUB/DEATH must wait\n    // for the composed service stack to unwind before rebuilding MENU_MAIN.\n    if (loadFromGameplay) loadRecoveryQueued = true;\n}"
    ],
    [
      "    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;\n    LoadedSaveRecord& loaded",
      "    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING || loadRecoveryQueued)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;\n    LoadedSaveRecord& loaded"
    ],
    [
      "    EspNativeGameplaySessionCoordinator_reset();\n\n    loadingPresentation =",
      "    if (!captureLoadRollback()) return ESP_NATIVE_SAVE_LOAD_REJECTED;\n    EspNativeGameplaySessionCoordinator_reset();\n\n    loadingPresentation ="
    ],
    [
      "                     ESP_SAVE_RESUME_PENDING};\n    return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;",
      "                     ESP_SAVE_RESUME_PENDING};\n    resumeStartedMs = millis();\n    return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;"
    ],
    [
      "    if (lastOperation == 2U) lastOperationOk = 1U;\n    printf(\"[NATIVESAVE] LOAD-PUBLISHED",
      "    loadRollbackArmed = false;\n    if (lastOperation == 2U) lastOperationOk = 1U;\n    printf(\"[NATIVESAVE] LOAD-PUBLISHED"
    ],
    [
      "    if (!EspSaveResume_abort(&resumeReceipt)) return;\n    if (lastOperation == 2U)",
      "    if (!EspSaveResume_abort(&resumeReceipt)) return;\n    loadRecoveryQueued = true;\n    if (lastOperation == 2U)"
    ],
    [
      "extern \"C\" EspNativeSaveLoadResult EspNativeGameplaySave_loadCheckpointResult(void) {\n    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;",
      "extern \"C\" void EspNativeGameplaySave_pollRecovery(uint32_t now) {\n    if (resumeReceipt.state != ESP_SAVE_RESUME_PENDING) return;\n    if (EspNativeGameplaySession_hasFailed()) {\n        EspNativeGameplaySave_abortResume(\"session-failed\");\n    } else if (EspSaveResume_expired(now, resumeStartedMs)) {\n        EspNativeGameplaySave_abortResume(\"resume-deadline\");\n    }\n}\n\nextern \"C\" int EspNativeGameplaySave_takeRecovery(void) {\n    if (!loadRecoveryQueued) return 0;\n    loadRecoveryQueued = false;\n    rollbackLoadPlayer();\n    return 1;\n}\n\nextern \"C\" EspNativeSaveLoadResult EspNativeGameplaySave_loadCheckpointResult(void) {\n    if (resumeReceipt.state == ESP_SAVE_RESUME_PENDING || loadRecoveryQueued)\n        return ESP_NATIVE_SAVE_LOAD_REJECTED;"
    ]
  ],
  "esp_native_resident_gameplay.c": [
    [
      "    uint32_t finalFNV = 0U;\n    if (!gameplayState.exitRequested) return;\n    gameplayState.exitRequested = 0U;",
      "    uint32_t finalFNV = 0U;\n    const int recoveringLoad = EspNativeGameplaySave_takeRecovery();\n    if (!gameplayState.exitRequested && !recoveringLoad) return;\n    gameplayState.exitRequested = 0U;\n    if (recoveringLoad) {\n        PlatformInput_setTapCallback(NULL);\n        printf(\"[NATIVESAVE] LOAD-RECOVERY begin retry=no saveWrite=no\\n\");\n    }"
    ],
    [
      "        !EspNativeResidentGameplay_isActive() || EspAssetPack_isOpen()) {\n        printf(\"[SYSEXIT] REFUSED",
      "        (!recoveringLoad &&\n         (!EspNativeResidentGameplay_isActive() || EspAssetPack_isOpen()))) {\n        printf(\"[SYSEXIT] REFUSED"
    ],
    [
      "    EspNativeGameplaySave_clearTransitionRoute();\n\n    /* Reuse the existing native main-menu cleanup/model/painter.",
      "    EspNativeGameplaySave_clearTransitionRoute();\n    if (recoveringLoad) EspNativeGameplaySave_mainSelectorFinish();\n\n    /* Reuse the existing native main-menu cleanup/model/painter."
    ],
    [
      "    printf(\"[SYSEXIT] MENU-READY frame=%08x session=off resident=empty saveWrite=no checkpoint=unchanged\\n\",",
      "    if (recoveringLoad) printf(\"[NATIVESAVE] LOAD-RECOVERY menu=ready retry=no saveWrite=no\\n\");\n    printf(\"[SYSEXIT] MENU-READY frame=%08x session=off resident=empty saveWrite=no checkpoint=unchanged\\n\","
    ]
  ],
  "main.cpp": [
    [
      "#include \"esp_native_gameplay_session.h\"\n",
      "#include \"esp_native_gameplay_session.h\"\n#include \"esp_native_gameplay_save_ui.h\"\n"
    ],
    [
      "    EspPerfDualcore_phase(P7Phase::Exit);\n    EspNativeResidentGameplay_serviceMenuExit(doomRpg);",
      "    EspPerfDualcore_phase(P7Phase::Exit);\n    EspNativeGameplaySave_pollRecovery(millis());\n    EspNativeResidentGameplay_serviceMenuExit(doomRpg);"
    ]
  ]
}

def restore_pre_load_recovery(filename,value):
    for old,new in reversed(MIGRATIONS.get(filename, [])):
        assert value.count(new)==1, "P0f-f exact inverse drift: "+filename
        value=value.replace(new,old,1)
    return value
