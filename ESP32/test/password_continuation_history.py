"""Exact P0g PASSWORD MESSAGE delta inverse for frozen source parity only."""

CHANGES = {
  "esp_native_gameplay_event_chain.c": [
    [
      "        (!transaction.mutated && !transaction.messageCount) ||\n        result->globalCommandIndex != transaction.firstGlobal) {",
      "        transaction.mutated != 1U ||\n        result->globalCommandIndex != transaction.firstGlobal) {"
    ],
    [
      "                /* A successor modal retains the FIFO until world return. */\n                if (!EspNativeGameplayDialog_isActive() && !Esp32PlatformVideo_present())\n                    printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=present\\n\");",
      "                if (!Esp32PlatformVideo_present())\n                    printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=present\\n\");"
    ],
    [
      "int EspNativeGameplayEventChain_hasStagedMessages(\n    const EspNativeGameplayDialogResumeResult* result) {\n    return result != NULL && transactionOwner != NULL && transaction.active &&\n           result->globalCommandIndex == transaction.firstGlobal &&\n           transaction.messageCount != 0U;\n}\n\nint EspNativeGameplayEventChain_commit(const EspNativeGameplayDialogResumeResult* result) {",
      "int EspNativeGameplayEventChain_commit(const EspNativeGameplayDialogResumeResult* result) {"
    ],
    [
      "    outResult->rollbackAvailable = (uint8_t)(anyMutation ||\n        (passwordSuffix(&descriptor, close->resumeCommandOffset) && transaction.messageCount));",
      "    outResult->rollbackAvailable = anyMutation;"
    ],
    [
      "            if (passwordSuffix(&descriptor, close->resumeCommandOffset) &&\n                transaction.messageCount == 0U && !stageMessage(\"Correct code!\"))\n                goto failed;\n            if (!readInteractionText(command.arg1, text, sizeof(text)) ||\n                !stageMessage(text)) goto failed;",
      "            if (!readInteractionText(command.arg1, text, sizeof(text)) ||\n                !stageMessage(text)) goto failed;"
    ],
    [
      "        if ((postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) ||\n            (postPassword && filtered.codeId == 4U)) {",
      "        if (postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) {"
    ],
    [
      "              (postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) ||\n              (postPassword && filtered.codeId == 4U) ||",
      "              (postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) ||"
    ],
    [
      "        (interactionOwns(eventIndex) && transaction.continuation.plainWait));\n    postPassword = (uint8_t)passwordSuffix(&descriptor, resumeCommandOffset);\n    /* Reserve the first FIFO entry for the correct-code feedback. */\n    if (postPassword) messageBudget = 1U;\n    for (offset = resumeCommandOffset;",
      "        (interactionOwns(eventIndex) && transaction.continuation.plainWait));\n    for (offset = resumeCommandOffset;"
    ],
    [
      "    uint8_t postDialog, postPassword;",
      "    uint8_t postDialog;"
    ],
    [
      "/* PASSWORD admits MESSAGE only; other dialog effects and SELECT stay bounded. */\nstatic int passwordSuffix(const EspMapEventDescriptor* descriptor, uint8_t start) {\n    EspMapByteCode previous;\n    return start != 0U && EspMapEvents_getCommand(descriptor, start - 1U, &previous) &&\n           previous.id == 10U; /* EV_PASSWORD */\n}\n",
      "/* These additional effects have an explicit post-dialog publication commit.\n * Do not admit them into uncommitted password/SELECT prefixes. */"
    ]
  ],
  "esp_native_resident_gameplay.c": [
    [
      "static void servicePasswordCompletion(\n    Render_t* render,\n    const EspNativeGameplayPasswordCompletion* completion) {\n    const EspPlayerViewState* view = EspPlayerView_view();\n    EspNativeGameplayHudStats hudStats;\n    EspNativeGameplayHudStatus hudStatus;\n    EspNativeGameplayDialogResumeResult resume;\n    EspNativeGameplayDialogResumeStatus resumeStatus =\n        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;\n    EspNativeGameplayDialogBeginStatus dialogStatus =\n        ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;\n    const int resumeIntoDialog =\n        completion != NULL && completion->correct != 0U &&\n        completion->close.resumeHasCommand != 0U &&\n        (completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG ||\n         completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG_NO_BACK) &&\n        completion->resumeDialogOffset != UINT8_MAX;\n    const int resumeHasPrefix =\n        resumeIntoDialog &&\n        completion->close.resumeCommandOffset <\n            completion->resumeDialogOffset;\n    int feedbackQueued = 0;\n    int scriptedFeedback = 0;\n\n    memset(&hudStats, 0, sizeof(hudStats));\n    memset(&resume, 0, sizeof(resume));\n    if (render == NULL || completion == NULL || completion->pending != 1U ||\n        view == NULL || view->active != 1U ||\n        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0) {\n        disableGameplay(\"password-completion-context\");\n        return;\n    }\n\n    /*\n     * The keypad is intentionally a full-screen modal and therefore overwrites\n     * both 20-row HUD bands. The gameplay frame compositor preserves those bands\n     * by design, so reconstruct them from the current PlayerState and settled\n     * camera before any world redraw. This is presentation-only: no dirty\n     * intent is consumed and no HUD/player owner is mutated.\n     */\n    hudStatus = repaintLiveHudAtView(view, &hudStats);\n    if (hudStatus != ESP_NATIVE_GAMEPLAY_HUD_OK) {\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE-FAILED event=%u status=%d mutation=no\\n\",\n               (unsigned int)completion->close.sourceEventIndex,\n               (int)hudStatus);\n        disableGameplay(\"password-hud-repaint\");\n        return;\n    }\n    printf(\"[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE event=%u pixels=%u reads=%u bytes=%u exactSource=live-PlayerState+settled-view dirtyConsume=no\\n\",\n           (unsigned int)completion->close.sourceEventIndex,\n           (unsigned int)hudStats.pixelsWritten,\n           (unsigned int)hudStats.packReads,\n           (unsigned int)hudStats.bytesRead);\n\n    if (completion->correct != 0U) {\n        if (resumeIntoDialog) {\n            if (resumeHasPrefix) {\n                resumeStatus = EspNativeGameplayEventChain_executeRange(\n                    completion->close.sourceEventIndex,\n                    completion->close.resumeCommandOffset,\n                    completion->resumeDialogOffset,\n                    completion->close.runFlags,\n                    &resume);\n                if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                    resumeStatus !=\n                        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {\n                    printf(\"[RESIDENTGAMEPLAY] PASSWORD-PREFIX-FAILED event=%u start=%u end=%u status=%s\\n\",\n                           (unsigned int)completion->close.sourceEventIndex,\n                           (unsigned int)completion->close.resumeCommandOffset,\n                           (unsigned int)completion->resumeDialogOffset,\n                           EspNativeGameplayDialog_resumeStatusName(\n                               resumeStatus));\n                    disableGameplay(\"password-prefix-resume\");\n                    return;\n                }\n            }\n        }\n        else {\n            resumeStatus =\n                EspNativeGameplayEventChain_resumeDialog(&completion->close, &resume);\n            if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {\n                printf(\"[RESIDENTGAMEPLAY] PASSWORD-RESUME-FAILED event=%u offset=%u status=%s\\n\",\n                       (unsigned int)completion->close.sourceEventIndex,\n                       (unsigned int)completion->close.resumeCommandOffset,\n                       EspNativeGameplayDialog_resumeStatusName(resumeStatus));\n                disableGameplay(\"password-resume\");\n                return;\n            }\n        }\n        scriptedFeedback = resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n            EspNativeGameplayEventChain_hasStagedMessages(&resume);\n        if (!scriptedFeedback) {\n            feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(\n                ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,\n                \"Correct code!\", 0U);\n        }\n    }\n    else if (completion->hadInput != 0U) {\n        feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(\n            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,\n            \"Invalid code!\", 0U);\n    }\n\n    if (!renderCurrent(render, (uint8_t)view->viewAngle,\n                       completion->correct != 0U\n                           ? \"PASSWORD-CORRECT\"\n                           : \"PASSWORD-INVALID\")) {\n        if (completion->correct != 0U &&\n            resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n            resume.rollbackAvailable != 0U &&\n            EspNativeGameplayEventChain_rollbackDialogResume(&resume) &&\n            renderCurrent(render, (uint8_t)view->viewAngle,\n                          resumeIntoDialog\n                              ? \"PASSWORD-PREFIX-ROLLBACK\"\n                              : \"PASSWORD-RESUME-ROLLBACK\")) {\n            printf(\"[RESIDENTGAMEPLAY] PASSWORD ROLLBACK event=%u opcode=%u prefix=%s restored=yes\\n\",\n                   (unsigned int)completion->close.sourceEventIndex,\n                   (unsigned int)resume.codeId,\n                   resumeIntoDialog ? \"yes\" : \"no\");\n            return;\n        }\n        disableGameplay(\"password-render-rollback\");\n        return;\n    }\n\n    if (resumeIntoDialog) {\n        dialogStatus = EspNativeGameplayEventChain_beginDialogCommand(\n            completion->close.sourceEventIndex,\n            completion->resumeDialogOffset,\n            completion->close.runFlags);\n        if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            int rollbackOk = 1;\n            if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                resume.rollbackAvailable != 0U) {\n                rollbackOk =\n                    EspNativeGameplayEventChain_rollbackDialogResume(&resume);\n            }\n            if (rollbackOk &&\n                renderCurrent(render, (uint8_t)view->viewAngle,\n                              \"PASSWORD-DIALOG-ROLLBACK\")) {\n                printf(\"[RESIDENTGAMEPLAY] PASSWORD-DIALOG-DEFER event=%u cmd=%u opcode=%u status=%s prefixMutation=%u rollback=yes worldRedrawn=yes\\n\",\n                       (unsigned int)completion->close.sourceEventIndex,\n                       (unsigned int)completion->resumeDialogOffset,\n                       (unsigned int)completion->close.resumeCodeId,\n                       EspNativeGameplayDialog_beginStatusName(dialogStatus),\n                       (unsigned int)resume.mutated);\n                return;\n            }\n            disableGameplay(\"password-dialog-open\");\n            return;\n        }\n\n        if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n            !EspNativeGameplayEventChain_commit(&resume)) {\n            disableGameplay(\"password-prefix-commit\");\n            return;\n        }\n        ++gameplayState.dialogs;\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=correct continuation=%s opcode=%u cmd=%u prefixMutation=%u redraw=yes message=%s dialogActive=yes back=%s turnAdvance=deferred\\n\",\n               (unsigned int)completion->close.sourceEventIndex,\n               (unsigned int)completion->enteredLength,\n               (unsigned int)completion->expectedLength,\n               resumeHasPrefix ? \"sync-prefix+dialog-open\" : \"dialog-open\",\n               (unsigned int)completion->close.resumeCodeId,\n               (unsigned int)completion->resumeDialogOffset,\n               (unsigned int)resume.mutated,\n               scriptedFeedback ? \"journal\" : (feedbackQueued ? \"queued\" : \"none\"),\n               completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG\n                   ? \"yes\" : \"no\");\n        return;\n    }\n\n    if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n        !EspNativeGameplayEventChain_commit(&resume)) {\n        disableGameplay(\"password-commit\");\n        return;\n    }\n    printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=%s continuation=%s opcode=%u mutation=%u redraw=yes message=%s turnAdvance=deferred\\n\",\n           (unsigned int)completion->close.sourceEventIndex,\n           (unsigned int)completion->enteredLength,\n           (unsigned int)completion->expectedLength,\n           completion->correct != 0U ? \"correct\" : \"invalid\",\n           completion->correct != 0U\n               ? (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                      ? \"executed\"\n                      : \"empty\")\n               : \"blocked\",\n           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                              ? resume.codeId\n                              : 0U),\n           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                              ? resume.mutated\n                              : 0U),\n           scriptedFeedback ? \"journal\" : (feedbackQueued ? \"queued\" : \"none\"));\n}\n\n",
      "static void servicePasswordCompletion(\n    Render_t* render,\n    const EspNativeGameplayPasswordCompletion* completion) {\n    const EspPlayerViewState* view = EspPlayerView_view();\n    EspNativeGameplayHudStats hudStats;\n    EspNativeGameplayHudStatus hudStatus;\n    EspNativeGameplayDialogResumeResult resume;\n    EspNativeGameplayDialogResumeStatus resumeStatus =\n        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;\n    EspNativeGameplayDialogBeginStatus dialogStatus =\n        ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;\n    const int resumeIntoDialog =\n        completion != NULL && completion->correct != 0U &&\n        completion->close.resumeHasCommand != 0U &&\n        (completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG ||\n         completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG_NO_BACK) &&\n        completion->resumeDialogOffset != UINT8_MAX;\n    const int resumeHasPrefix =\n        resumeIntoDialog &&\n        completion->close.resumeCommandOffset <\n            completion->resumeDialogOffset;\n    int feedbackQueued = 0;\n\n    memset(&hudStats, 0, sizeof(hudStats));\n    memset(&resume, 0, sizeof(resume));\n    if (render == NULL || completion == NULL || completion->pending != 1U ||\n        view == NULL || view->active != 1U ||\n        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0) {\n        disableGameplay(\"password-completion-context\");\n        return;\n    }\n\n    /*\n     * The keypad is intentionally a full-screen modal and therefore overwrites\n     * both 20-row HUD bands. The gameplay frame compositor preserves those bands\n     * by design, so reconstruct them from the current PlayerState and settled\n     * camera before any world redraw. This is presentation-only: no dirty\n     * intent is consumed and no HUD/player owner is mutated.\n     */\n    hudStatus = repaintLiveHudAtView(view, &hudStats);\n    if (hudStatus != ESP_NATIVE_GAMEPLAY_HUD_OK) {\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE-FAILED event=%u status=%d mutation=no\\n\",\n               (unsigned int)completion->close.sourceEventIndex,\n               (int)hudStatus);\n        disableGameplay(\"password-hud-repaint\");\n        return;\n    }\n    printf(\"[RESIDENTGAMEPLAY] PASSWORD-HUD-RESTORE event=%u pixels=%u reads=%u bytes=%u exactSource=live-PlayerState+settled-view dirtyConsume=no\\n\",\n           (unsigned int)completion->close.sourceEventIndex,\n           (unsigned int)hudStats.pixelsWritten,\n           (unsigned int)hudStats.packReads,\n           (unsigned int)hudStats.bytesRead);\n\n    if (completion->correct != 0U) {\n        feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(\n            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,\n            \"Correct code!\", 0U);\n\n        if (resumeIntoDialog) {\n            if (resumeHasPrefix) {\n                resumeStatus = EspNativeGameplayEventChain_executeRange(\n                    completion->close.sourceEventIndex,\n                    completion->close.resumeCommandOffset,\n                    completion->resumeDialogOffset,\n                    completion->close.runFlags,\n                    &resume);\n                if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                    resumeStatus !=\n                        ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {\n                    printf(\"[RESIDENTGAMEPLAY] PASSWORD-PREFIX-FAILED event=%u start=%u end=%u status=%s\\n\",\n                           (unsigned int)completion->close.sourceEventIndex,\n                           (unsigned int)completion->close.resumeCommandOffset,\n                           (unsigned int)completion->resumeDialogOffset,\n                           EspNativeGameplayDialog_resumeStatusName(\n                               resumeStatus));\n                    disableGameplay(\"password-prefix-resume\");\n                    return;\n                }\n            }\n        }\n        else {\n            resumeStatus =\n                EspNativeGameplayEventChain_resumeDialog(&completion->close, &resume);\n            if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {\n                printf(\"[RESIDENTGAMEPLAY] PASSWORD-RESUME-FAILED event=%u offset=%u status=%s\\n\",\n                       (unsigned int)completion->close.sourceEventIndex,\n                       (unsigned int)completion->close.resumeCommandOffset,\n                       EspNativeGameplayDialog_resumeStatusName(resumeStatus));\n                disableGameplay(\"password-resume\");\n                return;\n            }\n        }\n    }\n    else if (completion->hadInput != 0U) {\n        feedbackQueued = EspNativeGameplayActionEngine_queueTextFeedback(\n            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT,\n            \"Invalid code!\", 0U);\n    }\n\n    if (!renderCurrent(render, (uint8_t)view->viewAngle,\n                       completion->correct != 0U\n                           ? \"PASSWORD-CORRECT\"\n                           : \"PASSWORD-INVALID\")) {\n        if (completion->correct != 0U &&\n            resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n            resume.rollbackAvailable != 0U &&\n            EspNativeGameplayEventChain_rollbackDialogResume(&resume) &&\n            renderCurrent(render, (uint8_t)view->viewAngle,\n                          resumeIntoDialog\n                              ? \"PASSWORD-PREFIX-ROLLBACK\"\n                              : \"PASSWORD-RESUME-ROLLBACK\")) {\n            printf(\"[RESIDENTGAMEPLAY] PASSWORD ROLLBACK event=%u opcode=%u prefix=%s restored=yes\\n\",\n                   (unsigned int)completion->close.sourceEventIndex,\n                   (unsigned int)resume.codeId,\n                   resumeIntoDialog ? \"yes\" : \"no\");\n            return;\n        }\n        disableGameplay(\"password-render-rollback\");\n        return;\n    }\n\n    if (resumeIntoDialog) {\n        dialogStatus = EspNativeGameplayEventChain_beginDialogCommand(\n            completion->close.sourceEventIndex,\n            completion->resumeDialogOffset,\n            completion->close.runFlags);\n        if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            int rollbackOk = 1;\n            if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&\n                resume.rollbackAvailable != 0U) {\n                rollbackOk =\n                    EspNativeGameplayEventChain_rollbackDialogResume(&resume);\n            }\n            if (rollbackOk &&\n                renderCurrent(render, (uint8_t)view->viewAngle,\n                              \"PASSWORD-DIALOG-ROLLBACK\")) {\n                printf(\"[RESIDENTGAMEPLAY] PASSWORD-DIALOG-DEFER event=%u cmd=%u opcode=%u status=%s prefixMutation=%u rollback=yes worldRedrawn=yes\\n\",\n                       (unsigned int)completion->close.sourceEventIndex,\n                       (unsigned int)completion->resumeDialogOffset,\n                       (unsigned int)completion->close.resumeCodeId,\n                       EspNativeGameplayDialog_beginStatusName(dialogStatus),\n                       (unsigned int)resume.mutated);\n                return;\n            }\n            disableGameplay(\"password-dialog-open\");\n            return;\n        }\n\n        ++gameplayState.dialogs;\n        printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=correct continuation=%s opcode=%u cmd=%u prefixMutation=%u redraw=yes message=%s dialogActive=yes back=%s turnAdvance=deferred\\n\",\n               (unsigned int)completion->close.sourceEventIndex,\n               (unsigned int)completion->enteredLength,\n               (unsigned int)completion->expectedLength,\n               resumeHasPrefix ? \"sync-prefix+dialog-open\" : \"dialog-open\",\n               (unsigned int)completion->close.resumeCodeId,\n               (unsigned int)completion->resumeDialogOffset,\n               (unsigned int)resume.mutated,\n               feedbackQueued ? \"queued\" : \"none\",\n               completion->close.resumeCodeId == ESP_MAP_OPCODE_DIALOG\n                   ? \"yes\" : \"no\");\n        return;\n    }\n\n    printf(\"[RESIDENTGAMEPLAY] PASSWORD-CLOSE event=%u entered=%u/%u result=%s continuation=%s opcode=%u mutation=%u redraw=yes message=%s turnAdvance=deferred\\n\",\n           (unsigned int)completion->close.sourceEventIndex,\n           (unsigned int)completion->enteredLength,\n           (unsigned int)completion->expectedLength,\n           completion->correct != 0U ? \"correct\" : \"invalid\",\n           completion->correct != 0U\n               ? (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                      ? \"executed\"\n                      : \"empty\")\n               : \"blocked\",\n           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                              ? resume.codeId\n                              : 0U),\n           (unsigned int)(resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK\n                              ? resume.mutated\n                              : 0U),\n           feedbackQueued ? \"queued\" : \"none\");\n}\n\n"
    ]
  ]
}


DOOR_CHANGES = [
  [
    "        (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, transaction.soundPriorities[i]);\n    if (transaction.messageCount != 0U) {",
    "        (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, 3U);\n    if (transaction.messageCount != 0U) {"
  ],
  [
    "            (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, transaction.soundPriorities[i]);\n        if (transaction.messageCount != 0U) {",
    "            (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, 3U);\n        if (transaction.messageCount != 0U) {"
  ],
  [
    "                (transaction.passwordSegment || transaction.doorCaptured ||\n                 eventHasGiveMap(transaction.sourceEventIndex))) clearTransaction();",
    "                eventHasGiveMap(transaction.sourceEventIndex)) clearTransaction();"
  ],
  [
    "        if (handled && (command.arg2 & CHAIN_REMOVE_FLAG) != 0U &&\n            plan.command[i].removedBefore == 0U) {",
    "        if ((command.arg2 & CHAIN_REMOVE_FLAG) != 0U &&\n            plan.command[i].removedBefore == 0U) {"
  ],
  [
    "            if (!stageSound((uint16_t)command.arg1, 3U)) goto failed;",
    "            if (transaction.soundCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS ||\n                (command.arg1 & 0xffffU) == 0U) goto failed;\n            transaction.sounds[transaction.soundCount++] = (uint16_t)command.arg1;"
  ],
  [
    "            if (result.lockMutated != 0U || result.textureMutated != 0U)\n                anyMutation = 1U;\n            if (result.soundId && (transaction.passwordSegment ||\n                    dialogSuffix(&descriptor, close->resumeCommandOffset)) &&\n                !stageSound(result.soundId, 3U)) goto failed;\n        }\n        else if (command.id == 12U) {\n            /* EV_LOCK mirrors legacy 10->9 texture and lock-bit mutation.\n             * The existing lock/texture undo array owns both directions. */\n            EspMapLineUnlockResult* undo;\n            uint8_t locked;\n            uint16_t texture;\n            if (transaction.unlockCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS ||\n                command.arg1 > UINT16_MAX ||\n                !EspMapLineState_getLocked(command.arg1, &locked) ||\n                !EspMapLineTextureState_getEffectiveTexture(command.arg1, &texture) ||\n                (texture != 9U && texture != 10U)) goto failed;\n            undo = &transaction.unlocks[transaction.unlockCount++].result;\n            memset(undo, 0, sizeof(*undo));\n            undo->lineIndex = (uint16_t)command.arg1;\n            undo->lockedBefore = locked;\n            undo->textureBefore = texture;\n            if ((texture == 10U && !EspMapLineTextureState_setDoorTexture(command.arg1, 9U)) ||\n                (!locked && !EspMapLineState_setLocked(command.arg1, 1U))) goto failed;\n            if (!locked || texture == 10U) anyMutation = 1U;\n        }\n        else if (command.id == ESP_MAP_OPCODE_OPENLINE || command.id == ESP_MAP_OPCODE_CLOSELINE) {\n            EspMapLineDoorResult door;\n            EspMapLineDoorStatus status;\n            if (transaction.doorCaptured || EspNativeDoorAnimator_hasPendingFrames()) goto failed;\n            status = EspMapLineState_applyDoorCommand(&descriptor, plan.command[i].offset, &door);\n            if (status == ESP_MAP_LINE_DOOR_LOCKED || status == ESP_MAP_LINE_DOOR_ALREADY_TARGET) {\n                handled = 0U; /* legacy false: no remove bit and no sound */\n            } else {\n                if (status != ESP_MAP_LINE_DOOR_OK || !door.mutated) goto failed;\n                transaction.door = door;\n                transaction.doorCaptured = 1U;\n                anyMutation = 1U;\n                if (!stageSound(door.soundId, 2U)) goto failed;\n            }\n        }\n        else if (command.id == ESP_MAP_OPCODE_GIVEMAP) {",
    "            if (result.lockMutated != 0U || result.textureMutated != 0U)\n                anyMutation = 1U;\n        }\n        else if (command.id == ESP_MAP_OPCODE_GIVEMAP) {"
  ],
  [
    "        uint8_t removedAfter = plan.command[i].removedBefore;\n        uint8_t handled = 1U;",
    "        uint8_t removedAfter = plan.command[i].removedBefore;"
  ],
  [
    "    transaction.firstGlobal = plan.command[0].global;\n    transaction.passwordSegment = (uint8_t)passwordSuffix(&descriptor, close->resumeCommandOffset);",
    "    transaction.firstGlobal = plan.command[0].global;"
  ],
  [
    "    if (transaction.doorCaptured) {\n        if (!EspMapLineState_setOpen(transaction.door.lineIndex, transaction.door.openBefore))\n            ok = 0;\n        /* A stale provisional animation is cancelled by its existing owner. */\n        if (EspNativeDoorAnimator_hasPendingFrames())\n            (void)EspNativeDoorAnimator_validateLineState();\n        if (EspNativeDoorAnimator_hasPendingFrames()) ok = 0;\n    }\n    for (i = (int)transaction.unlockCount - 1; i >= 0; --i) {",
    "    for (i = (int)transaction.unlockCount - 1; i >= 0; --i) {"
  ],
  [
    "        if ((postDialog || postPassword) &&\n            (filtered.codeId == 4U || filtered.codeId == 42U)) {",
    "        if ((postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) ||\n            (postPassword && filtered.codeId == 4U)) {"
  ],
  [
    "        if (modalDoorCode(filtered.codeId)) {\n            EspMapByteCode lineCommand;\n            if (!EspMapLineState_isReady() || !EspMapLineTextureState_isReady())\n                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;\n            if (!EspMapEvents_getCommand(&descriptor, offset, &lineCommand))\n                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;\n            if (lineCommand.id == 12U) {\n                uint16_t texture;\n                uint8_t locked;\n                if (!EspMapLineState_getLocked(lineCommand.arg1, &locked) ||\n                    !EspMapLineTextureState_getEffectiveTexture(lineCommand.arg1, &texture) ||\n                    (texture != 9U && texture != 10U))\n                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;\n            } else {\n                EspMapLineDoorResult door;\n                EspMapLineDoorStatus status;\n                if (++doorBudget > 1U)\n                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;\n                status = EspMapLineState_previewDoorCommand(&descriptor, offset, &door);\n                /* An earlier UNLOCK can change the live lock predicate at execution. */\n                if (status != ESP_MAP_LINE_DOOR_OK && status != ESP_MAP_LINE_DOOR_LOCKED &&\n                    status != ESP_MAP_LINE_DOOR_ALREADY_TARGET)\n                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;\n            }\n        }\n        if (filtered.codeId == ESP_MAP_OPCODE_GIVEMAP &&\n            (!EspMapAutomapState_isReady() || !EspMapState_isReady())) {",
    "        if (filtered.codeId == ESP_MAP_OPCODE_GIVEMAP &&\n            (!EspMapAutomapState_isReady() || !EspMapState_isReady())) {"
  ],
  [
    "              (postPassword && (filtered.codeId == 4U || filtered.codeId == 42U)) ||\n              ((postDialog || postPassword) && modalDoorCode(filtered.codeId)) ||",
    "              (postPassword && filtered.codeId == 4U) ||"
  ],
  [
    "    uint8_t postDialog, postPassword;\n    uint8_t doorBudget = 0U;",
    "    uint8_t postDialog, postPassword;"
  ],
  [
    "static int modalDoorCode(uint8_t id) {\n    return id == 12U || id == ESP_MAP_OPCODE_OPENLINE ||\n           id == ESP_MAP_OPCODE_CLOSELINE;\n}\n\nstatic int stageSound(uint16_t sound, uint8_t priority) {\n    if (!sound || transaction.soundCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS)\n        return 0;\n    transaction.sounds[transaction.soundCount] = sound;\n    transaction.soundPriorities[transaction.soundCount++] = priority;\n    return 1;\n}\n\nstatic int stageMessage(const char* text) {",
    "static int stageMessage(const char* text) {"
  ],
  [
    "    uint16_t sounds[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];\n    uint8_t soundPriorities[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];\n    /* Every authored PASSWORD closure has at most one OPEN/CLOSE per segment. */\n    EspMapLineDoorResult door;\n    uint8_t doorCaptured;\n    uint8_t passwordSegment;",
    "    uint16_t sounds[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];"
  ],
  [
    "#include \"esp_map_line_texture_state.h\"\n#include \"esp_native_door_animator.h\"\n",
    "#include \"esp_map_line_texture_state.h\"\n"
  ]
]


MODAL_CHANGES = [
  [
    "        else if ((interactionOwns(close->sourceEventIndex) || transaction.passwordSegment) &&\n                 command.id == 36U) {\n            /* Settled facing/view refresh is performed by the enclosing frame. */\n        }\n        else if (interactionOwns(close->sourceEventIndex) && transaction.continuation.plainWait &&\n                 command.id == 32U) {\n            EspNativeGameplayPlayerState before, next;\n            if (command.arg1 != 1U || !EspNativeGameplayPlayerState_snapshot(&before) ||\n                before.weapon >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT) goto failed;\n            if (!transaction.playerCaptured) {\n                transaction.playerBefore = before;\n                transaction.playerCaptured = 1U;\n            }\n            next = before;\n            /* Legacy Player_restoreWeapons: keep the current familiar when both\n             * masks contain one; merge the remaining disabled ownership. */\n            if ((next.weapons & 0x0e00U) && (next.disabledWeapons & 0x0e00U))\n                next.disabledWeapons &= (uint16_t)~0x0e00U;\n            next.weapons |= next.disabledWeapons;\n            next.disabledWeapons = 0U;\n            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;\n            if (!(next.weapons & (1U << next.weapon))) {\n                EspNativeGameplayInputState intent;\n                EspNativeGameplayWeaponControlResult selection;\n                EspNativeGameplayWeaponControlStatus selectionStatus;\n                memset(&intent, 0, sizeof(intent));\n                intent.action = ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON;\n                selectionStatus = EspNativeGameplayWeaponControl_prepare(&intent, &selection);\n                if (selectionStatus == ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_PREPARED) {\n                    next.weapon = selection.weaponAfter;\n                    if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;\n                } else if (selectionStatus != ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_UNCHANGED) goto failed;\n            }\n            if (memcmp(&before, &next, sizeof(next)) != 0) anyMutation = 1U;\n            printf(\"[SCRIPTWEAPONS] RESTORE event=%u owned=%04x->%04x disabled=%04x->0 weapon=%u->%u provisional=yes\\n\",\n                   (unsigned)close->sourceEventIndex, (unsigned)before.weapons,\n                   (unsigned)next.weapons, (unsigned)before.disabledWeapons,\n                   (unsigned)before.weapon, (unsigned)next.weapon);\n        }",
    "        else if (interactionOwns(close->sourceEventIndex) && command.id == 36U) {\n            /* Settled facing/view refresh is performed by the enclosing frame. */\n        }"
  ],
  [
    "        if (filtered.codeId == 36U && postPassword) {\n            EspMapByteCode refresh;\n            if (!EspMapEvents_getCommand(&descriptor, offset, &refresh) || refresh.arg1 != 0U)\n                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;\n        }\n        if (filtered.codeId == 32U) {\n            EspMapByteCode weapons;\n            const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();\n            if (!EspMapEvents_getCommand(&descriptor, offset, &weapons) || weapons.arg1 != 1U)\n                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;\n            if (!player || player->active != 1U ||\n                player->weapon >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT)\n                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;\n        }\n        if (modalDoorCode(filtered.codeId)) {",
    "        if (modalDoorCode(filtered.codeId)) {"
  ],
  [
    "              (postPassword && (filtered.codeId == 4U || filtered.codeId == 42U ||\n                                filtered.codeId == 36U)) ||\n              ((plainMask || (interactionOwns(eventIndex) && transaction.continuation.plainWait)) &&\n               filtered.codeId == 32U) ||",
    "              (postPassword && (filtered.codeId == 4U || filtered.codeId == 42U)) ||"
  ],
  [
    "    return (wait == 1U || weapons == 1U) && dialog == 1U;",
    "    return wait == 1U && dialog == 1U;"
  ],
  [
    "            if ((!wait && !weapons) || dialog++ || (command.arg2 & CHAIN_REMOVE_FLAG) ||",
    "            if (!wait || dialog++ || (command.arg2 & CHAIN_REMOVE_FLAG) ||"
  ],
  [
    "            if (weapons || wait++ || dialog || command.arg1 == 0U || command.arg1 > 10000U ||",
    "            if (wait++ || dialog || command.arg1 == 0U || command.arg1 > 10000U ||"
  ],
  [
    "        case 32U:\n            if (wait || dialog || grants || notes || count != 1U || weapons++ ||\n                command.arg1 != 1U || (command.arg2 & CHAIN_REMOVE_FLAG) ||\n                !passwordAncestor(&d,start,state,runFlags,keys)) return 0;\n            break;\n        case 21U:\n            if (weapons || wait || dialog || grants++ ||",
    "        case 21U:\n            if (wait || dialog || grants++ ||"
  ],
  [
    "    uint8_t state, wait = 0U, dialog = 0U, count = 0U, notes = 0U, grants = 0U;\n    uint8_t weapons = 0U;",
    "    uint8_t state, wait = 0U, dialog = 0U, count = 0U, notes = 0U, grants = 0U;"
  ],
  [
    "/* The bounded ENABLEWEAPONS -> no-back dialog family is only admitted\n * when the current state also owns an earlier authored PASSWORD. */\nstatic int passwordAncestor(const EspMapEventDescriptor* d, uint8_t start,\n                            uint8_t state, uint32_t flags, uint32_t keys) {\n    EspMapEventFilterPlan filter;\n    if (!EspMapEventFilter_prepare(d, state, 0U, flags, keys, &filter)) return 0;\n    for (uint32_t off=0U; off+1U<start; ++off) {\n        EspMapEventCommandFilterResult c;\n        uint8_t removed;\n        if (!EspMapScriptState_isCommandRemoved(d->firstCommandIndex+off,&removed) ||\n            !EspMapEventFilter_evaluate(d,&filter,off,removed,&c)) return 0;\n        if (c.decision==ESP_MAP_EVENT_COMMAND_ELIGIBLE && c.codeId==10U) return 1;\n    }\n    return 0;\n}\n\nstatic int plainWaitShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {",
    "static int plainWaitShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {"
  ],
  [
    "#include \"esp_native_gameplay_player_state.h\"\n#include \"esp_native_gameplay_weapon_control.h\"\n",
    "#include \"esp_native_gameplay_player_state.h\"\n"
  ]
]


SHAKE_CHANGES = {
  "esp_native_gameplay_event_chain.c": [
    [
      "        transaction.continuation.plainWait = 1U;\n        transaction.continuation.scriptShake = (uint8_t)shake;\n        status = resumeInteraction(close->sourceEventIndex, close->resumeCommandOffset,\n                                   close->runFlags, outResult, NULL);",
      "        transaction.continuation.plainWait = 1U;\n        status = resumeInteraction(close->sourceEventIndex, close->resumeCommandOffset,\n                                   close->runFlags, outResult);"
    ],
    [
      "                close->runFlags, &proof, shake?2:1) != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||",
      "                close->runFlags, &proof, 1) != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||"
    ],
    [
      "    const int shake=close && close->dialogCodeId==10U &&\n        close->sourceCommandOffset+1U==close->resumeCommandOffset &&\n        passwordShakeShape(close->sourceEventIndex,close->resumeCommandOffset,close->runFlags);\n    if (close != NULL && outResult != NULL && close->resumeRequested == 1U &&\n        (shake || plainWaitShape(close->sourceEventIndex, close->resumeCommandOffset, close->runFlags))) {",
      "    if (close != NULL && outResult != NULL && close->resumeRequested == 1U &&\n        plainWaitShape(close->sourceEventIndex, close->resumeCommandOffset, close->runFlags)) {"
    ],
    [
      "                   close->resumeCommandOffset, close->runFlags, outResult, NULL);",
      "                   close->resumeCommandOffset, close->runFlags, outResult);"
    ],
    [
      "        transaction.continuation.offset, transaction.continuation.runFlags, &result, render);",
      "        transaction.continuation.offset, transaction.continuation.runFlags, &result);"
    ],
    [
      "            if (transaction.continuation.scriptShake)\n                printf(\"[SCRIPTSHAKE] PRESENT amplitude=%u duration=%u rng=visual-local\\n\",\n                       (unsigned)transaction.continuation.shakeAmplitude,\n                       (unsigned)transaction.continuation.durationMs);\n            printf(\"[SCRIPTWAIT] PRESENT event=%u particles=%u rng=visual-local gameplayRng=untouched\\n\",",
      "            printf(\"[SCRIPTWAIT] PRESENT event=%u particles=%u rng=visual-local gameplayRng=untouched\\n\","
    ],
    [
      "        if ((transaction.continuation.scriptShake && !paintScriptShake(age)) ||\n            (!transaction.continuation.plainWait &&\n             !EspNativeGameplayGibFx_paintCapture",
      "        if ((!transaction.continuation.plainWait &&\n             !EspNativeGameplayGibFx_paintCapture"
    ],
    [
      "            ((transaction.continuation.plainWait && !transaction.continuation.scriptShake) ||\n             now - transaction.continuation.lastPaintMs <\n                 (transaction.continuation.scriptShake?ESP_NATIVE_PLAYER_PAIN_SHAKE_STEP_MS:50U))) return 1;",
      "            (transaction.continuation.plainWait ||\n             now - transaction.continuation.lastPaintMs < 50U)) return 1;"
    ],
    [
      "/* Original amplitude n gives [-n,n-1]. Local visual arithmetic, real\n * bounded shift primitive, no gameplay RNG or new framebuffer. */\nstatic int paintScriptShake(uint32_t age) {\n    uint8_t amp=transaction.continuation.shakeAmplitude;\n    uint32_t seed=0x9e3779b9U*(age/ESP_NATIVE_PLAYER_PAIN_SHAKE_STEP_MS+1U) ^\n                  transaction.continuation.eventIndex;\n    if (!amp || amp>2U || Esp32PlatformVideo_framebufferSizeBytes()!=160U*120U*2U)\n        return 0;\n    seed^=seed<<13U; seed^=seed>>17U; seed^=seed<<5U;\n    int8_t x=(int8_t)((int)(seed%(2U*amp))-(int)amp);\n    seed^=seed<<13U; seed^=seed>>17U; seed^=seed<<5U;\n    int8_t y=(int8_t)((int)(seed%(2U*amp))-(int)amp);\n    return EspNativePlayerPainVisual_shiftViewport(\n        (uint16_t*)Esp32PlatformVideo_framebuffer(),160U,120U,x,y);\n}\n\nint EspNativeGameplayEventChain_serviceWait(struct Render_s* render) {",
      "int EspNativeGameplayEventChain_serviceWait(struct Render_s* render) {"
    ],
    [
      "    if (pause == 26U) {\n        const int shake=transaction.continuation.scriptShake;\n        EspNativeGameplayFrameStats frame;\n        const EspPlayerViewState* view=EspPlayerView_view();\n        if (shake) {\n            /* Unshifted updated world before successor modal; prefix still provisional. */\n            if (!render || !view || !EspNativeGameplayFrame_renderTurn(render,(uint8_t)view->viewAngle,&frame)) {\n                if (transaction.active) {\n                    const int restored=restoreTransaction();\n                    clearTransaction();\n                    if (!restored) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n                }\n                return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;\n            }\n        }\n        if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=\n                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            if (transaction.active) {\n                const int restored=restoreTransaction();\n                clearTransaction();\n                if (shake && (!restored ||\n                    !EspNativeGameplayFrame_renderTurn(render,(uint8_t)view->viewAngle,&frame)))\n                    return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n            }",
      "    if (pause == 26U) {\n        if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=\n                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            if (transaction.active) { (void)restoreTransaction(); clearTransaction(); }"
    ],
    [
      "static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,\n    uint8_t start, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result,\n    struct Render_s* render) {",
      "static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,\n    uint8_t start, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result) {"
    ],
    [
      "            resumeInteraction(eventIndex, (uint8_t)(offset + 1U), runFlags, result, NULL);",
      "            resumeInteraction(eventIndex, (uint8_t)(offset + 1U), runFlags, result);"
    ],
    [
      "        else if (command.id == 29U && interactionOwns(close->sourceEventIndex) &&\n                 transaction.continuation.scriptShake) {\n            transaction.continuation.shakeAmplitude=(uint8_t)(command.arg1>>24U);\n            if (!stageMessage(\"Correct code!\")) goto failed;\n        }\n        else if (command.id == 42U) {\n            if (!stageSound((uint16_t)command.arg1, 3U)) goto failed;\n        }",
      "        else if (command.id == 42U) {\n            if (!stageSound((uint16_t)command.arg1, 3U)) goto failed;\n        }"
    ],
    [
      "EspNativeGameplayEventChainPreflightStatus\nEspNativeGameplayEventChain_preflightPasswordWait(\n    uint16_t eventIndex,uint8_t start,uint32_t runFlags) {\n    ChainPlan plan;\n    if (!passwordShakeShape(eventIndex,start,runFlags))\n        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;\n    EspNativeGameplayEventChainPreflightStatus status=\n        buildPlanInternal(eventIndex,start,UINT16_MAX,runFlags,&plan,2);\n    if (status!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) return status;\n    return ensureTransactionOwner()?ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK:\n        ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;\n}\n\nEspNativeGameplayEventChainPreflightStatus\nEspNativeGameplayEventChain_maskForDialogBegin(",
      "EspNativeGameplayEventChainPreflightStatus\nEspNativeGameplayEventChain_maskForDialogBegin("
    ],
    [
      "              ((plainMask || (interactionOwns(eventIndex) && transaction.continuation.plainWait)) &&\n               filtered.codeId == 32U) ||\n              ((plainMask==2 || (interactionOwns(eventIndex) && transaction.continuation.scriptShake)) &&\n               filtered.codeId==29U) ||",
      "              ((plainMask || (interactionOwns(eventIndex) && transaction.continuation.plainWait)) &&\n               filtered.codeId == 32U) ||"
    ],
    [
      "/* Early WAIT is a different pause boundary from PASSWORD -> DIALOG.\n * Prove the complete frozen-state closure before admitting the keypad. */\nstatic int passwordShakeShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {\n    EspMapEventDescriptor d;\n    EspMapEventFilterPlan filter;\n    EspMapEventCommandFilterResult eligible;\n    EspMapByteCode command;\n    EspMapStringRef text;\n    uint32_t keys, duration=0U;\n    uint8_t state, wait=0U, dialog=0U, count=0U, sounds=0U, hides=0U, tail=0U, removed;\n    if (!eventDescriptorForIndex(eventIndex,&d) || !passwordSuffix(&d,start) ||\n        !currentPlayerKeys(&keys) || !EspMapScriptState_getEventState(eventIndex,&state) ||\n        !EspMapEventFilter_prepare(&d,state,0U,runFlags,keys,&filter) ||\n        !EspMapScriptState_isCommandRemoved(d.firstCommandIndex+start-1U,&removed) ||\n        !EspMapEventFilter_evaluate(&d,&filter,start-1U,removed,&eligible) ||\n        eligible.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE) return 0;\n    for (uint32_t off=start; off<d.commandCount; ++off) {\n        if (!EspMapScriptState_isCommandRemoved(d.firstCommandIndex+off,&removed) ||\n            !EspMapEventFilter_evaluate(&d,&filter,off,removed,&eligible) ||\n            !EspMapEvents_getCommand(&d,off,&command)) return 0;\n        if (eligible.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;\n        if (++count>ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) return 0;\n        switch (command.id) {\n        case 29U:\n            if (count!=1U || (command.arg2&CHAIN_REMOVE_FLAG) ||\n                ((command.arg1>>12U)&0xfffU)!=0U ||\n                (command.arg1>>24U)==0U || (command.arg1>>24U)>2U) return 0;\n            duration=command.arg1&0xfffU;\n            if (!duration) return 0;\n            break;\n        case 42U:\n            if (!duration || wait || ++sounds>2U || !(command.arg1&0xffffU)) return 0;\n            break;\n        case 37U:\n            if (!sounds || wait++ || command.arg1!=duration ||\n                (command.arg2&CHAIN_REMOVE_FLAG)) return 0;\n            break;\n        case ESP_MAP_OPCODE_HIDE:\n            if (!wait || dialog || ++hides>4U || (command.arg1&255U)>31U ||\n                ((command.arg1>>8U)&255U)>31U) return 0;\n            break;\n        case 26U:\n            if (!wait || !hides || dialog++ || (command.arg2&CHAIN_REMOVE_FLAG) ||\n                !EspMapStrings_getRef(command.arg1,&text) || !text.length ||\n                text.length+1U>ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;\n            break;\n        default: {\n            EspMapEventRef target;\n            uint32_t x=command.arg1&255U, y=(command.arg1>>8U)&255U;\n            if (!wait || !EspMapOpcodeExecutor_supports(command.id) || x>31U || y>31U ||\n                !EspMapEvents_findByTile(x+y*32U,&target) ||\n                (!dialog && target.index==eventIndex) ||\n                (command.id==ESP_MAP_OPCODE_CHANGE_STATE && ((command.arg1>>16U)&255U)>15U))\n                return 0;\n            if (dialog) ++tail;\n            break;\n        }\n        }\n    }\n    return duration && wait==1U && dialog==1U && hides && tail;\n}\n\nstatic EspNativeGameplayEventChainPreflightStatus buildPlanInternal(",
      "static EspNativeGameplayEventChainPreflightStatus buildPlanInternal("
    ],
    [
      "static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,\n    uint8_t offset, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result,\n    struct Render_s* render);",
      "static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,\n    uint8_t offset, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result);"
    ],
    [
      "    uint8_t plainWait;\n    uint8_t scriptShake;\n    uint8_t shakeAmplitude;\n} ChainContinuation;",
      "    uint8_t plainWait;\n} ChainContinuation;"
    ],
    [
      "#include \"esp_native_gameplay_player_state.h\"\n#include \"esp_native_gameplay_player_pain_visual.h\"\n",
      "#include \"esp_native_gameplay_player_state.h\"\n"
    ]
  ],
  "esp_native_gameplay_password.c": [
    [
      "earlyWait ? \"script-wait\" : (password.resumeIsDialog ? \"dialog-pause\" : \"sync-chain\"),",
      "password.resumeIsDialog ? \"dialog-pause\" : \"sync-chain\","
    ],
    [
      "    chainStatus = EspNativeGameplayEventChain_preflightPasswordWait(\n        eventIndex, (uint8_t)(commandOffset + 1U), runFlags);\n    earlyWait = chainStatus == ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;\n    if (chainStatus == ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY)\n        return ESP_NATIVE_GAMEPLAY_PASSWORD_BEGIN_NOT_READY;\n    if (earlyWait) {\n        resumeDialogOffset=UINT8_MAX;\n        resumeDialogGlobal=UINT16_MAX;\n        resumeDialogCodeId=0U;\n    }\n    else if (continuationFound > 0 &&\n        (resumeDialogCodeId == ESP_MAP_OPCODE_DIALOG ||",
      "    if (continuationFound > 0 &&\n        (resumeDialogCodeId == ESP_MAP_OPCODE_DIALOG ||"
    ],
    [
      "    int continuationFound;\n    int earlyWait;",
      "    int continuationFound;"
    ]
  ],
  "esp_native_resident_gameplay.c": [
    [
      "                EspNativeGameplayEventChain_resumeDialog(&completion->close, &resume);\n            if (resumeStatus == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED &&\n                EspNativeGameplayEventChain_isWaiting()) {\n                printf(\"[RESIDENTGAMEPLAY] PASSWORD-PAUSE event=%u owner=SCRIPTWAIT message=journal turnAdvance=no\\n\",\n                       (unsigned)completion->close.sourceEventIndex);\n                return;\n            }\n            if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&",
      "                EspNativeGameplayEventChain_resumeDialog(&completion->close, &resume);\n            if (resumeStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&"
    ]
  ]
}


def restore_pre_password_continuation(filename, source):
    binary = isinstance(source, bytes)
    if binary:
        source = source.decode("utf-8")
    for current, former in SHAKE_CHANGES.get(filename, []):
        assert source.count(current) == 1, ("PASSWORD shake inverse",current[:80])
        source = source.replace(current, former, 1)
    if filename == "esp_native_gameplay_event_chain.c":
        for current, former in MODAL_CHANGES:
            assert source.count(current) == 1, ("PASSWORD modal inverse",current[:80])
            source = source.replace(current, former, 1)
        for current, former in DOOR_CHANGES:
            assert source.count(current) == 1, ("PASSWORD door inverse",current[:80])
            source = source.replace(current, former, 1)
    for current, former in CHANGES.get(filename, []):
        assert source.count(current) == 1, (filename, "PASSWORD inverse anchor", current[:80])
        source = source.replace(current, former, 1)
    return source.encode("utf-8") if binary else source
