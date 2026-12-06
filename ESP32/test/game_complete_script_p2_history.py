"""Exact inverse of P2 continuation changes; used only by frozen historical gates."""
def restore_pre_gc_script_p2(source):
    binary = isinstance(source, bytes)
    if binary:
        source = source.decode("utf-8")
    changes = [["            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n        clearTransaction();\n        memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n        transaction.continuation.eventIndex = close->sourceEventIndex;","            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n        memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n        transaction.continuation.eventIndex = close->sourceEventIndex;"],["    if (!ensureTransactionOwner()) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;\n    clearTransaction();\n    memset(&transaction.continuation, 0, sizeof(transaction.continuation));","    if (!ensureTransactionOwner()) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;\n    memset(&transaction.continuation, 0, sizeof(transaction.continuation));"]] + [
    [
        "    if (transaction.noteStaged) EspNativeGameplayNotePrefix_commit();\n    for (i = 0U; i < transaction.soundCount; ++i)\n        (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, 3U);\n    if (transaction.messageCount != 0U) {\n        const char* messages[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX];\n        for (i = 0U; i < transaction.messageCount; ++i) messages[i] = transaction.messages[i];\n        if (EspNativeGameplayActionEngine_queuePickupFeedbackBatch(messages, transaction.messageCount, 0U)) {\n            if (!EspNativeGameplayDialog_isActive() && !Esp32PlatformVideo_present())\n                printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=present\\n\");\n        } else printf(\"[SCRIPTSTAT] FEEDBACK-DEFER reason=busy\\n\");\n    }\n    if (transaction.continuation.finished) {",
        "    if (transaction.noteStaged) EspNativeGameplayNotePrefix_commit();\n    for (i = 0U; i < transaction.soundCount; ++i)\n        (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, 3U);\n    if (transaction.continuation.finished) {"
    ],
    [
        "    clearTransaction();\n    /* After an already committed dialog/WAIT prefix, retry the final\n     * unpublished suffix rather than permitting a second payment. */\n    if (ok && transaction.continuation.active && transaction.continuation.finished &&\n        !transaction.continuation.waiting) {\n        transaction.continuation.finished = 0U;\n        transaction.continuation.waiting = 1U;\n        transaction.continuation.waitPresented = 1U;\n        transaction.continuation.durationMs = 0U;\n        transaction.continuation.retry = 1U;\n        transaction.continuation.lastPaintMs = DoomRPG_GetUpTimeMS();\n    }\n    return ok;\n}\n\n#if DOOMRPG_LOG_LEVEL",
        "    clearTransaction();\n    return ok;\n}\n\n#if DOOMRPG_LOG_LEVEL"
    ],
    [
        "    if (close != NULL && outResult != NULL && close->resumeRequested == 1U &&\n        plainWaitShape(close->sourceEventIndex, close->resumeCommandOffset, close->runFlags)) {\n        EspNativeGameplayDialogResumeStatus status;\n        ChainPlan proof;\n        if (EspNativeGameplayDialog_isActive() ||\n            buildPlanInternal(close->sourceEventIndex, close->resumeCommandOffset, UINT16_MAX,\n                close->runFlags, &proof, 1) != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||\n            !ensureTransactionOwner() || transaction.continuation.active)\n            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n        memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n        transaction.continuation.eventIndex = close->sourceEventIndex;\n        transaction.continuation.runFlags = close->runFlags;\n        transaction.continuation.active = 1U;\n        transaction.continuation.plainWait = 1U;\n        status = resumeInteraction(close->sourceEventIndex, close->resumeCommandOffset,\n                                   close->runFlags, outResult);\n        if (status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED)\n            memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n        return status;\n    }\n    return executeChain(close, UINT16_MAX, outResult);\n}\n\nint EspNativeGameplayEventChain_rollbackDialogResume(",
        "    return executeChain(close, UINT16_MAX, outResult);\n}\n\nint EspNativeGameplayEventChain_rollbackDialogResume("
    ],
    [
        "            printf(\"[SCRIPTWAIT] PRESENT event=%u particles=%u rng=visual-local gameplayRng=untouched\\n\",\n                   (unsigned)transaction.continuation.eventIndex,\n                   transaction.continuation.plainWait ? 0U : 45U);",
        "            printf(\"[SCRIPTWAIT] PRESENT event=%u particles=45 rng=visual-local gameplayRng=untouched\\n\",\n                   (unsigned)transaction.continuation.eventIndex);"
    ],
    [
        "        if ((!transaction.continuation.plainWait &&\n             !EspNativeGameplayGibFx_paintCapture(transaction.continuation.particles,\n                age, transaction.continuation.durationMs, transaction.continuation.eventIndex)) ||\n            !Esp32PlatformVideo_presentBase()) return 1;",
        "        if (!EspNativeGameplayGibFx_paintCapture(transaction.continuation.particles,\n                age, transaction.continuation.durationMs, transaction.continuation.eventIndex) ||\n            !Esp32PlatformVideo_presentBase()) return 1;"
    ],
    [
        "        if (transaction.continuation.waitPresented &&\n            (transaction.continuation.plainWait ||\n             now - transaction.continuation.lastPaintMs < 50U)) return 1;",
        "        if (transaction.continuation.waitPresented &&\n            now - transaction.continuation.lastPaintMs < 50U) return 1;"
    ],
    [
        "    transaction.continuation.finished = 1U;\n    transaction.continuation.offset = start;\n    if (status",
        "    transaction.continuation.finished = 1U;\n    if (status"
    ],
    [
        "        transaction.continuation.waitPresented = 0U;\n        transaction.continuation.retry = 0U;\n        /* No removed WAIT",
        "        transaction.continuation.waitPresented = 0U;\n        /* No removed WAIT"
    ],
    [
        "        if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=\n                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            if (transaction.active) { (void)restoreTransaction(); clearTransaction(); }\n            /* A committed WAIT prefix cannot be replayed or charged again. */\n            if (!transaction.continuation.waiting)\n                memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;\n        }",
        "        if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=\n                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {\n            if (transaction.active) { (void)restoreTransaction(); clearTransaction(); }\n            memset(&transaction.continuation, 0, sizeof(transaction.continuation));\n            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;\n        }"
    ],
    [
        "        if (text[0] == '\\0') strcpy(text, resource == 1U ? \"Insufficient armor!\" : \"Insufficient funds!\");",
        "        if (text[0] == '\\0') strcpy(text, \"Insufficient funds!\");"
    ],
    [
        "    required = (gate.arg1 >> 8U) & 255U;\n    resource = gate.arg1 & 255U;\n    available = resource == 1U ? EspNativeGameplayPlayerState_armor() : player->credits;\n    if (resource == 2U && available > (uint32_t)INT32_MAX) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;\n    printf(\"[SCRIPTSTAT] CHECK event=%u cmd=%u resource=%u required=%u available=%u result=%s\\n\",\n           (unsigned)eventIndex, (unsigned)offset, (unsigned)resource, (unsigned)required,\n           (unsigned)available, available >= required ? \"pass\" : \"insufficient\");\n    if (available < required) {",
        "    required = (gate.arg1 >> 8U) & 255U;\n    printf(\"[SCRIPTSTAT] CHECK event=%u cmd=%u required=%u credits=%u result=%s\\n\",\n           (unsigned)eventIndex, (unsigned)offset, (unsigned)required,\n           (unsigned)player->credits, player->credits >= required ? \"pass\" : \"insufficient\");\n    if (player->credits < required) {"
    ],
    [
        "    uint32_t required, resource, available;\n    if (result == NULL)",
        "    uint32_t required;\n    if (result == NULL)"
    ],
    [
        "    if (count < 3U || dialog != 1U || debit != 1U || particles != wait) goto unsupported;",
        "    if (count < 3U || dialog != 1U || particles != 1U || wait != 1U) goto unsupported;"
    ],
    [
        "                (!dialog && target.index == eventIndex) ||\n                (command.id == ESP_MAP_OPCODE_CHANGE_STATE &&\n                 ((command.arg1 >> 16U) & 255U) > 15U)) goto unsupported;",
        "                (command.id == ESP_MAP_OPCODE_CHANGE_STATE &&\n                 ((command.arg1 >> 16U) & 255U) > 15U)) goto unsupported;"
    ],
    [
        "            if (!dialog || !debit || particles++ || wait || ((command.arg1 >> 24U) & 31U) != 3U)",
        "            if (!dialog || particles++ || wait || ((command.arg1 >> 24U) & 31U) != 3U)"
    ],
    [
        "        if (command.id == 22U) {\n            if (debit++ || (count != 2U && !(count == 3U && dialog == 1U)) ||\n                (command.arg1 & 255U) != resource ||\n                ((command.arg1 >> 8U) & 255U) != required) goto unsupported;\n        } else if (!debit && !(count == 2U && command.id == 26U)) goto unsupported;",
        "        if (command.id == 22U) {\n            if (count != 2U || (command.arg1 & 255U) != 2U || command.arg1 >> 16U ||\n                ((command.arg1 >> 8U) & 255U) != required) goto unsupported;\n        } else if (count == 2U) goto unsupported;"
    ],
    [
        "            required = (command.arg1 >> 8U) & 255U;\n            resource = command.arg1 & 255U;\n            continue;",
        "            required = (command.arg1 >> 8U) & 255U;\n            continue;"
    ],
    [
        "                ((command.arg1 & 255U) != 1U && (command.arg1 & 255U) != 2U) || (command.arg2 & CHAIN_REMOVE_FLAG) ||",
        "                (command.arg1 & 255U) != 2U || (command.arg2 & CHAIN_REMOVE_FLAG) ||"
    ],
    [
        "    uint32_t keys, offset, required = 0U, resource = 0U;\n    uint8_t state, count = 0U, segment = 0U, dialog = 0U, suffix = 0U, debit = 0U;",
        "    uint32_t keys, offset, required = 0U;\n    uint8_t state, count = 0U, segment = 0U, dialog = 0U, suffix = 0U;"
    ],
    [
        "/* Full immutable operand/closure proof before a payment. One matched armor\n * or credit debit, one no-back dialog, optional historical particle WAIT.\n * The debit may precede or immediately follow the dialog (original corpus). */",
        "/* Full immutable operand/closure proof before a credit can be debited. This\n * deliberately admits only credit-check/debit, one no-back dialog and one\n * capture-particle WAIT. Segment sizes retain the existing 12-command journal. */"
    ],
    [
        "            uint32_t amount = (command.arg1 >> 8U) & 255U;\n            uint32_t resource = command.arg1 & 255U, before;\n            if ((resource != 1U && resource != 2U) ||\n                !EspNativeGameplayPlayerState_snapshot(&next)) goto failed;\n            before = resource == 1U ? (next.param1 >> 16U) & 255U : next.credits;\n            if (before < amount || (resource == 2U && before > (uint32_t)INT32_MAX)) goto failed;\n            if (!transaction.playerCaptured) {\n                transaction.playerBefore = next;\n                transaction.playerCaptured = 1U;\n            }\n            if (resource == 1U)\n                next.param1 = (next.param1 & 0xff00ffffU) | ((before - amount) << 16U);\n            else next.credits -= amount;\n            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;\n            if (amount != 0U) anyMutation = 1U;\n            printf(\"[SCRIPTSTAT] DEBIT event=%u cmd=%u resource=%u before=%u after=%u amount=%u provisional=yes rng=untouched\\n\",\n                   (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,\n                   (unsigned)resource, (unsigned)before, (unsigned)(before - amount),\n                   (unsigned)amount);",
        "            uint32_t amount = (command.arg1 >> 8U) & 255U;\n            if ((command.arg1 & 255U) != 2U || command.arg1 >> 16U ||\n                !EspNativeGameplayPlayerState_snapshot(&next) ||\n                next.credits < amount) goto failed;\n            if (!transaction.playerCaptured) {\n                transaction.playerBefore = next;\n                transaction.playerCaptured = 1U;\n            }\n            next.credits -= amount;\n            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;\n            if (amount != 0U) anyMutation = 1U;\n            printf(\"[SCRIPTSTAT] DEBIT event=%u cmd=%u credits=%u->%u amount=%u provisional=yes rng=untouched\\n\",\n                   (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,\n                   (unsigned)(next.credits + amount), (unsigned)next.credits,\n                   (unsigned)amount);"
    ],
    [
        "    status = buildPlanInternal(eventIndex, resumeCommandOffset, UINT16_MAX,\n              runFlags, &plan, !interactionOwns(eventIndex) &&\n                  plainWaitShape(eventIndex, resumeCommandOffset, runFlags));",
        "    status = buildPlan(eventIndex, resumeCommandOffset, UINT16_MAX,\n              runFlags, &plan);"
    ],
    [
        "static EspNativeGameplayEventChainPreflightStatus buildPlan(\n    uint16_t eventIndex, uint8_t start, uint16_t end, uint32_t flags, ChainPlan* plan) {\n    return buildPlanInternal(eventIndex, start, end, flags, plan, 0);\n}\n\nEspNativeGameplayEventChainPreflightStatus\nEspNativeGameplayEventChain_maskForDialogBegin(",
        "EspNativeGameplayEventChainPreflightStatus\nEspNativeGameplayEventChain_maskForDialogBegin("
    ],
    [
        "              ((plainMask || interactionOwns(eventIndex)) &&\n               interactionOpcodeSupported(filtered.codeId))) ||",
        "              (interactionOwns(eventIndex) &&\n               interactionOpcodeSupported(filtered.codeId))) ||"
    ],
    [
        "    postDialog = (uint8_t)(dialogSuffix(&descriptor, resumeCommandOffset) || plainMask ||\n        (interactionOwns(eventIndex) && transaction.continuation.plainWait));",
        "    postDialog = (uint8_t)dialogSuffix(&descriptor, resumeCommandOffset);"
    ],
    [
        "    uint32_t runFlags,\n    ChainPlan* outPlan, int plainMask) {",
        "    uint32_t runFlags,\n    ChainPlan* outPlan) {"
    ],
    [
        "/* Prove the exact bounded no-particle continuation family before opening\n * its first no-back dialog. All eligible commands must belong to this\n * closure; no state change before the second dialog, no nested gate,\n * no removed modal boundary and no unknown world effect. */\nstatic int plainWaitShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {\n    EspMapEventDescriptor d;\n    EspMapEventFilterPlan filter;\n    EspMapEventCommandFilterResult eligible;\n    EspMapByteCode command;\n    EspMapStringRef text;\n    uint32_t keys, offset;\n    uint8_t state, wait = 0U, dialog = 0U, count = 0U, notes = 0U, grants = 0U;\n    if (!eventDescriptorForIndex(eventIndex, &d) || start == 0U ||\n        !EspMapEvents_getCommand(&d, start - 1U, &command) ||\n        command.id != 26U || !currentPlayerKeys(&keys) ||\n        !EspMapScriptState_getEventState(eventIndex, &state) ||\n        !EspMapEventFilter_prepare(&d, state, start, runFlags, keys, &filter))\n        return 0;\n    for (offset = start; offset < d.commandCount; ++offset) {\n        uint8_t removed;\n        if (!EspMapScriptState_isCommandRemoved(d.firstCommandIndex + offset, &removed) ||\n            !EspMapEventFilter_evaluate(&d, &filter, offset, removed, &eligible) ||\n            !EspMapEvents_getCommand(&d, offset, &command)) return 0;\n        if (eligible.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;\n        if (++count > ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) return 0;\n        switch (command.id) {\n        case 21U:\n            if (wait || dialog || grants++ ||\n                ((command.arg1 & 255U) != 0U && (command.arg1 & 255U) != 2U)) return 0;\n            break;\n        case 37U:\n            if (wait++ || dialog || command.arg1 == 0U || command.arg1 > 10000U ||\n                (command.arg2 & CHAIN_REMOVE_FLAG)) return 0;\n            break;\n        case 4U:\n            if (!wait || dialog || !EspMapStrings_getRef(command.arg1, &text) ||\n                !text.length || text.length >= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES) return 0;\n            break;\n        case 40U:\n            if (!wait || dialog || notes++ || !EspMapStrings_getRef(command.arg1, &text) ||\n                !text.length || text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;\n            break;\n        case 26U:\n            if (!wait || dialog++ || (command.arg2 & CHAIN_REMOVE_FLAG) ||\n                !EspMapStrings_getRef(command.arg1, &text) || !text.length ||\n                text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;\n            break;\n        default: {\n            EspMapEventRef target;\n            uint32_t x = command.arg1 & 255U, y = (command.arg1 >> 8U) & 255U;\n            if (!dialog || !EspMapOpcodeExecutor_supports(command.id) || x > 31U || y > 31U ||\n                !EspMapEvents_findByTile(x + y * 32U, &target) ||\n                (command.id == ESP_MAP_OPCODE_CHANGE_STATE &&\n                 ((command.arg1 >> 16U) & 255U) > 15U)) return 0;\n            break;\n        }\n        }\n    }\n    return wait == 1U && dialog == 1U;\n}\n\nstatic EspNativeGameplayEventChainPreflightStatus buildPlanInternal(\n",
        "static EspNativeGameplayEventChainPreflightStatus buildPlan(\n"
    ],
    [
        "    uint8_t retry;\n    uint8_t plainWait;\n} ChainContinuation;",
        "    uint8_t retry;\n} ChainContinuation;"
    ]
]
    # SDL-F18 reconstructs the RC24 physical-present spelling before this
    # inverse; preserve that known earlier spelling in both exact anchors.
    pre_rc24 = "__real_Esp32PlatformVideo_present" in source and "Esp32PlatformVideo_presentBase" not in source
    for new, old in changes:
        if pre_rc24:
            new = new.replace("Esp32PlatformVideo_presentBase", "__real_Esp32PlatformVideo_present")
            old = old.replace("Esp32PlatformVideo_presentBase", "__real_Esp32PlatformVideo_present")
        assert source.count(new) == 1, "P2 history anchor changed: " + new[:80]
        source = source.replace(new, old, 1)
    return source.encode("utf-8") if binary else source
