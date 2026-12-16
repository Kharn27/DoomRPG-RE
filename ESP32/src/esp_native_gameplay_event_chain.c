#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "doomrpg_log.h"
#include "esp_asset_pack.h"
#include "esp_map_catalog.h"
#include "esp_map_automap_state.h"
#include "esp_map_event_filter.h"
#include "esp_map_events.h"
#include "esp_map_line_state.h"
#include "esp_map_line_texture_state.h"
#include "esp_native_door_animator.h"
#include "esp_map_opcode_executor.h"
#include "esp_map_runtime.h"
#include "esp_map_script_state.h"
#include "esp_map_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_ui_intent.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_facing_label.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_gameplay_gib_fx.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_gameplay_weapon_control.h"
#include "esp_native_level_gate.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_audio_intent.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"

/* Keep ESP-IDF stdbool after the legacy DoomRPG boolean enum. */
#include <esp_heap_caps.h>

#define CHAIN_REMOVE_FLAG 0x00000200UL
#define CHAIN_OPCODE_LIMIT 64U

typedef struct ChainCommand_s {
    uint16_t global;
    uint8_t offset;
    uint8_t codeId;
    uint8_t removedBefore;
    uint8_t reserved;
} ChainCommand;

typedef struct ChainPlan_s {
    ChainCommand command[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    uint8_t count;
    uint8_t reserved[3];
} ChainPlan;

typedef struct ChainStateUndo_s {
    EspMapOpcodeExecResult result;
} ChainStateUndo;

typedef struct ChainUnlockUndo_s {
    EspMapLineUnlockResult result;
} ChainUnlockUndo;

typedef struct ChainRemovedUndo_s {
    uint16_t global;
    uint8_t before;
    uint8_t after;
} ChainRemovedUndo;

/* Script lifetime spans committed dialog/WAIT boundaries; the journal below
 * still owns only one synchronous transaction. No map-specific state or BSS. */
typedef struct ChainContinuation_s {
    uint32_t runFlags;
    uint32_t startedMs;
    uint32_t durationMs;
    uint32_t lastPaintMs;
    uint32_t particles;
    uint16_t eventIndex;
    uint8_t offset;
    uint8_t active;
    uint8_t waiting;
    uint8_t finished;
    uint8_t waitPresented;
    uint8_t retry;
    uint8_t plainWait;
    uint8_t scriptShake;
    uint8_t shakeAmplitude;
} ChainContinuation;

typedef struct ChainTransaction_s {
    ChainStateUndo states[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    ChainUnlockUndo unlocks[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    ChainRemovedUndo removed[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    EspMapAutomapSnapshot automapBefore;
    EspMapSpriteTopologyView topologyViewBefore;
    EspNativeGameplayPlayerState playerBefore;
    ChainContinuation continuation;
    uint16_t sounds[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    uint8_t soundPriorities[ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS];
    /* Every authored PASSWORD closure has at most one OPEN/CLOSE per segment. */
    EspMapLineDoorResult door;
    uint8_t doorCaptured;
    uint8_t passwordSegment;
    uint8_t* topologyBytes;
    uint32_t topologyCapacity;
    uint32_t topologyBytesUsed;
    uint16_t sourceEventIndex;
    uint16_t firstGlobal;
    uint8_t stateCount;
    uint8_t unlockCount;
    uint8_t removedCount;
    uint8_t topologyCaptured;
    uint8_t automapCaptured;
    uint8_t active;
    uint8_t mutated;
    uint8_t playerCaptured;
    uint8_t noteStaged;
    uint8_t soundCount;
    uint8_t messageCount;
    char messages[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX]
                 [ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES];
} ChainTransaction;

/* The rollback journal is gameplay-only and comparatively large.  Keep only a
 * pointer in BSS so menu/map startup retains its proven contiguous heap margin;
 * acquire the reusable owner before the first dialog with a real continuation. */
static ChainTransaction* transactionOwner;
#define transaction (*transactionOwner)

static EspNativeGameplayDialogResumeStatus beginInteraction(uint16_t eventIndex,
    uint8_t offset, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result);
static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,
    uint8_t offset, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result,
    struct Render_s* render);
int EspNativeGameplayEventChain_rollbackDialogResume(
    const EspNativeGameplayDialogResumeResult* result);
extern int Esp32PlatformVideo_presentBase(void);

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_DEBUG
static uint8_t corpusLogged;
#endif

static int currentPlayerKeys(uint32_t* outKeys) {
    const EspNativeGameplayPlayerState* player =
        EspNativeGameplayPlayerState_view();
    if (outKeys != NULL) *outKeys = 0U;
    if (outKeys == NULL || player == NULL || player->active != 1U) return 0;
    *outKeys = player->keys;
    return 1;
}

static int ensureTransactionOwner(void) {
    if (transactionOwner != NULL) return 1;
    transactionOwner = (ChainTransaction*)calloc(1, sizeof(*transactionOwner));
    if (transactionOwner == NULL) {
        printf("[DIALOGCHAIN] DEFER reason=owner-allocation bytes=%u\n",
               (unsigned int)sizeof(*transactionOwner));
        return 0;
    }
    printf("[DIALOGCHAIN] OWNER bytes=%u allocation=lazy-gameplay\n",
           (unsigned int)sizeof(*transactionOwner));
    return 1;
}

/*
 * The chain journal belongs to the native gameplay session, not to the whole
 * process. Session teardown is reached only after active gameplay consumers
 * return; a pending render-failure rollback is discarded with that session.
 * Free the optional topology snapshot before the journal itself.
 */
void EspNativeGameplayEventChain_reset(void) {
    uint32_t heapBefore;
    uint32_t heapAfter;
    uint32_t topologyCapacity;
    uint8_t pendingRollback;

    if (transactionOwner == NULL) return;
    heapBefore = (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);
    topologyCapacity = transaction.topologyCapacity;
    pendingRollback = transaction.active;
    if (transaction.noteStaged) EspNativeGameplayNotePrefix_cancel();
    free(transaction.topologyBytes);
    transaction.topologyBytes = NULL;
    transaction.topologyCapacity = 0U;
    free(transactionOwner);
    transactionOwner = NULL;
    heapAfter = (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);
    printf("[DIALOGCHAIN] OWNER-RELEASE journal=%u topologyCapacity=%u activeAtTeardown=%u heap8=%u->%u recovered=%d owner=none\n",
           (unsigned int)sizeof(ChainTransaction),
           (unsigned int)topologyCapacity,
           (unsigned int)pendingRollback,
           (unsigned int)heapBefore,
           (unsigned int)heapAfter,
           (int)heapAfter - (int)heapBefore);
}

static int eventDescriptorForIndex(uint16_t eventIndex,
                                   EspMapEventDescriptor* outDescriptor) {
    EspMapEventRef ref;
    uint32_t eventValue;
    if (outDescriptor != NULL) memset(outDescriptor, 0, sizeof(*outDescriptor));
    if (outDescriptor == NULL ||
        !EspMapRuntime_getEvent(eventIndex, &eventValue)) return 0;
    ref.index = eventIndex;
    ref.tileIndex = (uint16_t)(eventValue & ESP_MAP_EVENT_TILE_MASK);
    ref.value = eventValue;
    return EspMapEvents_describe(&ref, outDescriptor);
}

static int readInteractionText(uint32_t index, char* text, size_t capacity);

/* PASSWORD admits MESSAGE only; other dialog effects and SELECT stay bounded. */
static int passwordSuffix(const EspMapEventDescriptor* descriptor, uint8_t start) {
    EspMapByteCode previous;
    return start != 0U && EspMapEvents_getCommand(descriptor, start - 1U, &previous) &&
           previous.id == 10U; /* EV_PASSWORD */
}

static int dialogSuffix(const EspMapEventDescriptor* descriptor, uint8_t start) {
    EspMapByteCode previous;
    return start != 0U && EspMapEvents_getCommand(descriptor, start - 1U, &previous) &&
           (previous.id == 8U || previous.id == 26U);
}

static int modalDoorCode(uint8_t id) {
    return id == 12U || id == ESP_MAP_OPCODE_OPENLINE ||
           id == ESP_MAP_OPCODE_CLOSELINE;
}

static int stageSound(uint16_t sound, uint8_t priority) {
    if (!sound || transaction.soundCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS)
        return 0;
    transaction.sounds[transaction.soundCount] = sound;
    transaction.soundPriorities[transaction.soundCount++] = priority;
    return 1;
}

static int stageMessage(const char* text) {
    size_t len = strlen(text);
    if (len == 0U || len >= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES ||
        transaction.messageCount >= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX)
        return 0;
    memcpy(transaction.messages[transaction.messageCount++], text, len + 1U);
    return 1;
}

static int chainOpcodeSupported(uint8_t codeId) {
    return codeId == ESP_MAP_OPCODE_SHOW ||
           codeId == ESP_MAP_OPCODE_HIDE ||
           codeId == ESP_MAP_OPCODE_UNLOCK ||
           codeId == ESP_MAP_OPCODE_GIVEMAP ||
           codeId == 21U || /* EV_INCSTAT: credit operand only, checked by buildPlan */
           EspMapOpcodeExecutor_supports(codeId);
}

/* A valid missing tile is a handled no-op in the original state opcodes.
 * Prove absence against the immutable sorted event table, not a failed lookup
 * on an unavailable/corrupt owner. Keep the low-level executor fail-closed. */
static int giveMapStateTarget(const EspMapByteCode* command, uint16_t* tile) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    EspMapEventRef ref;
    uint32_t x = command->arg1 & 255U, y = (command->arg1 >> 8U) & 255U;
    uint32_t previous = 0U;
    uint8_t state;
    if (!EspMapOpcodeExecutor_supports(command->id) || x > 31U || y > 31U ||
        (command->id == ESP_MAP_OPCODE_CHANGE_STATE &&
         ((command->arg1 >> 16U) & 255U) > 15U) ||
        !EspMapScriptState_isReady() || runtime == NULL || runtime->events == NULL ||
        runtime->eventCount == 0U || runtime->eventCount > UINT16_MAX ||
        runtime->eventBytes != runtime->eventCount * ESP_MAP_EVENT_RECORD_BYTES)
        return 0;
    *tile = (uint16_t)(x + y * 32U);
    if (EspMapEvents_findByTile(*tile, &ref))
        return EspMapScriptState_getEventState(ref.index, &state) && state <= 15U ? 1 : 0;
    for (uint32_t i = 0U; i < runtime->eventCount; ++i) {
        uint32_t value, current;
        if (!EspMapRuntime_getEvent(i, &value)) return 0;
        current = value & ESP_MAP_EVENT_TILE_MASK;
        if ((i != 0U && current <= previous) || current == *tile) return 0;
        previous = current;
    }
    return 2;
}

static int planHasGiveMap(const ChainPlan* plan) {
    for (uint8_t i = 0U; i < plan->count; ++i)
        if (plan->command[i].codeId == ESP_MAP_OPCODE_GIVEMAP) return 1;
    return 0;
}

static int eventHasGiveMap(uint16_t eventIndex) {
    EspMapEventDescriptor descriptor;
    if (!eventDescriptorForIndex(eventIndex, &descriptor)) return 0;
    for (uint32_t i = 0U; i < descriptor.commandCount; ++i) {
        EspMapByteCode command;
        if (!EspMapEvents_getCommand(&descriptor, i, &command)) return 0;
        if (command.id == ESP_MAP_OPCODE_GIVEMAP) return 1;
    }
    return 0;
}

static int interactionOpcodeSupported(uint8_t codeId) {
    return EspMapOpcodeExecutor_supports(codeId) ||
           codeId == ESP_MAP_OPCODE_SHOW || codeId == ESP_MAP_OPCODE_HIDE || codeId == 22U ||
           codeId == 26U || codeId == 35U || codeId == 36U ||
           codeId == 37U || codeId == 40U || codeId == 42U;
}

static int interactionOwns(uint16_t eventIndex) {
    return transactionOwner != NULL && transaction.continuation.active &&
           transaction.continuation.eventIndex == eventIndex;
}

extern EspNativeGameplayDialogBeginStatus
EspNativeGameplayDialog_begin(uint16_t eventIndex,
                                     uint8_t commandOffset,
                                     uint32_t runFlags);

static EspNativeGameplayDialogBeginStatus validateDialogCommand(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint32_t runFlags) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filterPlan;
    EspMapEventCommandFilterResult filtered;
    EspMapUiIntent intent;
    uint8_t currentState;
    uint8_t removed;
    uint32_t global;
    uint32_t playerKeys;

    if (!eventDescriptorForIndex(eventIndex, &descriptor) ||
        commandOffset >= descriptor.commandCount ||
        !EspMapScriptState_getEventState(eventIndex, &currentState) ||
        !currentPlayerKeys(&playerKeys) ||
        !EspMapEventFilter_prepare(&descriptor, currentState,
                                   commandOffset, runFlags, playerKeys,
                                   &filterPlan)) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY;
    }

    global = (uint32_t)descriptor.firstCommandIndex + commandOffset;
    if (global > UINT16_MAX ||
        !EspMapScriptState_isCommandRemoved(global, &removed) ||
        !EspMapEventFilter_evaluate(&descriptor, &filterPlan,
                                    commandOffset, removed, &filtered)) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }
    if (filtered.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE ||
        (filtered.codeId != ESP_MAP_OPCODE_DIALOG &&
         filtered.codeId != ESP_MAP_OPCODE_DIALOG_NO_BACK &&
         filtered.codeId != 39U /* EV_CHECK_COMPLETED_LEVEL warning */)) {
        printf("[DIALOGCHAIN] FILTER-DEFER event=%u cmd=%u opcode=%u decision=%u keys=%02x effective=%08x runFlags=%08x\n",
               (unsigned int)eventIndex,
               (unsigned int)commandOffset,
               (unsigned int)filtered.codeId,
               (unsigned int)filtered.decision,
               (unsigned int)playerKeys,
               (unsigned int)filterPlan.effectiveFlags,
               (unsigned int)runFlags);
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }

    if (filtered.codeId == 39U) {
        EspMapByteCode gate;
        EspMapStringRef text;
        uint16_t eligibleMask = 0U;
        uint8_t warning = 0U;
        memset(&gate, 0, sizeof(gate));
        memset(&text, 0, sizeof(text));
        /* Re-check the exact immutable operand and the same player completion
         * predicate as MOVE preflight; do not accept arbitrary event39 dialogs
         * or invent a pass for a save with unknown completion history. */
        if (!EspMapEvents_getCommand(&descriptor, commandOffset, &gate) ||
            gate.id != 39U ||
            !EspNativeLevelGate_evaluate(
                gate.arg1,
                EspNativeGameplayPlayerState_completedLevels(),
                &eligibleMask, &warning) ||
            warning == 0U ||
            !EspMapStrings_getRef(gate.arg1 & 0xffffU, &text) ||
            text.length == 0U) {
            printf("[DIALOGCHAIN] LEVELGATE-DEFER event=%u cmd=%u reason=operand-or-gate-mismatch mutation=no\n",
                   (unsigned int)eventIndex, (unsigned int)commandOffset);
            return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
        }
        if (text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) {
            return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_TEXT_TOO_LARGE;
        }
        printf("[DIALOGCHAIN] LEVELGATE-READY event=%u cmd=%u dialogString=%u eligibleMask=%04x completed=%04x continuation=preflight\n",
               (unsigned int)eventIndex, (unsigned int)commandOffset,
               (unsigned int)text.index, (unsigned int)eligibleMask,
               (unsigned int)EspNativeGameplayPlayerState_completedLevels());
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
    }

    memset(&intent, 0, sizeof(intent));
    if (EspMapUiIntent_build(&descriptor, commandOffset, &intent) !=
            ESP_MAP_UI_INTENT_OK ||
        intent.kind != ESP_MAP_UI_INTENT_DIALOG ||
        (intent.codeId != ESP_MAP_OPCODE_DIALOG &&
         intent.codeId != ESP_MAP_OPCODE_DIALOG_NO_BACK) ||
        intent.text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) {
        return intent.text.length + 1U >
                       ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY
                   ? ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_TEXT_TOO_LARGE
                   : ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }

    return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
}

/* Prove the exact bounded no-particle continuation family before opening
 * its first no-back dialog. All eligible commands must belong to this
 * closure; no state change before the second dialog, no nested gate,
 * no removed modal boundary and no unknown world effect. */
/* The bounded ENABLEWEAPONS -> no-back dialog family is only admitted
 * when the current state also owns an earlier authored PASSWORD. */
static int passwordAncestor(const EspMapEventDescriptor* d, uint8_t start,
                            uint8_t state, uint32_t flags, uint32_t keys) {
    EspMapEventFilterPlan filter;
    if (!EspMapEventFilter_prepare(d, state, 0U, flags, keys, &filter)) return 0;
    for (uint32_t off=0U; off+1U<start; ++off) {
        EspMapEventCommandFilterResult c;
        uint8_t removed;
        if (!EspMapScriptState_isCommandRemoved(d->firstCommandIndex+off,&removed) ||
            !EspMapEventFilter_evaluate(d,&filter,off,removed,&c)) return 0;
        if (c.decision==ESP_MAP_EVENT_COMMAND_ELIGIBLE && c.codeId==10U) return 1;
    }
    return 0;
}

static int plainWaitShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {
    EspMapEventDescriptor d;
    EspMapEventFilterPlan filter;
    EspMapEventCommandFilterResult eligible;
    EspMapByteCode command;
    EspMapStringRef text;
    uint32_t keys, offset;
    uint8_t state, wait = 0U, dialog = 0U, count = 0U, notes = 0U, grants = 0U;
    uint8_t weapons = 0U;
    if (!eventDescriptorForIndex(eventIndex, &d) || start == 0U ||
        !EspMapEvents_getCommand(&d, start - 1U, &command) ||
        command.id != 26U || !currentPlayerKeys(&keys) ||
        !EspMapScriptState_getEventState(eventIndex, &state) ||
        !EspMapEventFilter_prepare(&d, state, start, runFlags, keys, &filter))
        return 0;
    for (offset = start; offset < d.commandCount; ++offset) {
        uint8_t removed;
        if (!EspMapScriptState_isCommandRemoved(d.firstCommandIndex + offset, &removed) ||
            !EspMapEventFilter_evaluate(&d, &filter, offset, removed, &eligible) ||
            !EspMapEvents_getCommand(&d, offset, &command)) return 0;
        if (eligible.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (++count > ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) return 0;
        switch (command.id) {
        case 32U:
            if (wait || dialog || grants || notes || count != 1U || weapons++ ||
                command.arg1 != 1U || (command.arg2 & CHAIN_REMOVE_FLAG) ||
                !passwordAncestor(&d,start,state,runFlags,keys)) return 0;
            break;
        case 21U:
            if (weapons || wait || dialog || grants++ ||
                ((command.arg1 & 255U) != 0U && (command.arg1 & 255U) != 2U)) return 0;
            break;
        case 37U:
            if (weapons || wait++ || dialog || command.arg1 == 0U || command.arg1 > 10000U ||
                (command.arg2 & CHAIN_REMOVE_FLAG)) return 0;
            break;
        case 4U:
            if (!wait || dialog || !EspMapStrings_getRef(command.arg1, &text) ||
                !text.length || text.length >= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES) return 0;
            break;
        case 40U:
            if (!wait || dialog || notes++ || !EspMapStrings_getRef(command.arg1, &text) ||
                !text.length || text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;
            break;
        case 26U:
            if ((!wait && !weapons) || dialog++ || (command.arg2 & CHAIN_REMOVE_FLAG) ||
                !EspMapStrings_getRef(command.arg1, &text) || !text.length ||
                text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;
            break;
        default: {
            EspMapEventRef target;
            uint32_t x = command.arg1 & 255U, y = (command.arg1 >> 8U) & 255U;
            if (!dialog || !EspMapOpcodeExecutor_supports(command.id) || x > 31U || y > 31U ||
                !EspMapEvents_findByTile(x + y * 32U, &target) ||
                (command.id == ESP_MAP_OPCODE_CHANGE_STATE &&
                 ((command.arg1 >> 16U) & 255U) > 15U)) return 0;
            break;
        }
        }
    }
    return (wait == 1U || weapons == 1U) && dialog == 1U;
}

/* Early WAIT is a different pause boundary from PASSWORD -> DIALOG.
 * Prove the complete frozen-state closure before admitting the keypad. */
static int passwordShakeShape(uint16_t eventIndex, uint8_t start, uint32_t runFlags) {
    EspMapEventDescriptor d;
    EspMapEventFilterPlan filter;
    EspMapEventCommandFilterResult eligible;
    EspMapByteCode command;
    EspMapStringRef text;
    uint32_t keys, duration=0U;
    uint8_t state, wait=0U, dialog=0U, count=0U, sounds=0U, hides=0U, tail=0U, removed;
    if (!eventDescriptorForIndex(eventIndex,&d) || !passwordSuffix(&d,start) ||
        !currentPlayerKeys(&keys) || !EspMapScriptState_getEventState(eventIndex,&state) ||
        !EspMapEventFilter_prepare(&d,state,0U,runFlags,keys,&filter) ||
        !EspMapScriptState_isCommandRemoved(d.firstCommandIndex+start-1U,&removed) ||
        !EspMapEventFilter_evaluate(&d,&filter,start-1U,removed,&eligible) ||
        eligible.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE) return 0;
    for (uint32_t off=start; off<d.commandCount; ++off) {
        if (!EspMapScriptState_isCommandRemoved(d.firstCommandIndex+off,&removed) ||
            !EspMapEventFilter_evaluate(&d,&filter,off,removed,&eligible) ||
            !EspMapEvents_getCommand(&d,off,&command)) return 0;
        if (eligible.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (++count>ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) return 0;
        switch (command.id) {
        case 29U:
            if (count!=1U || (command.arg2&CHAIN_REMOVE_FLAG) ||
                ((command.arg1>>12U)&0xfffU)!=0U ||
                (command.arg1>>24U)==0U || (command.arg1>>24U)>2U) return 0;
            duration=command.arg1&0xfffU;
            if (!duration) return 0;
            break;
        case 42U:
            if (!duration || wait || ++sounds>2U || !(command.arg1&0xffffU)) return 0;
            break;
        case 37U:
            if (!sounds || wait++ || command.arg1!=duration ||
                (command.arg2&CHAIN_REMOVE_FLAG)) return 0;
            break;
        case ESP_MAP_OPCODE_HIDE:
            if (!wait || dialog || ++hides>4U || (command.arg1&255U)>31U ||
                ((command.arg1>>8U)&255U)>31U) return 0;
            break;
        case 26U:
            if (!wait || !hides || dialog++ || (command.arg2&CHAIN_REMOVE_FLAG) ||
                !EspMapStrings_getRef(command.arg1,&text) || !text.length ||
                text.length+1U>ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) return 0;
            break;
        default: {
            EspMapEventRef target;
            uint32_t x=command.arg1&255U, y=(command.arg1>>8U)&255U;
            if (!wait || !EspMapOpcodeExecutor_supports(command.id) || x>31U || y>31U ||
                !EspMapEvents_findByTile(x+y*32U,&target) ||
                (!dialog && target.index==eventIndex) ||
                (command.id==ESP_MAP_OPCODE_CHANGE_STATE && ((command.arg1>>16U)&255U)>15U))
                return 0;
            if (dialog) ++tail;
            break;
        }
        }
    }
    return duration && wait==1U && dialog==1U && hides && tail;
}

static EspNativeGameplayEventChainPreflightStatus buildPlanInternal(
    uint16_t eventIndex,
    uint8_t resumeCommandOffset,
    uint16_t endCommandOffsetExclusive,
    uint32_t runFlags,
    ChainPlan* outPlan, int plainMask) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filterPlan;
    EspMapEventCommandFilterResult filtered;
    uint8_t currentState;
    uint32_t playerKeys;
    uint32_t offset;
    uint32_t plannedCredits = 0U;
    uint8_t creditPlanReady = 0U;
    uint8_t messageBudget = 0U;
    uint8_t postDialog, postPassword;
    uint8_t doorBudget = 0U;

    if (outPlan != NULL) memset(outPlan, 0, sizeof(*outPlan));
    if (outPlan == NULL ||
        !eventDescriptorForIndex(eventIndex, &descriptor)) {
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    }
    if (endCommandOffsetExclusive == UINT16_MAX) {
        endCommandOffsetExclusive = descriptor.commandCount;
    }
    if (resumeCommandOffset > descriptor.commandCount ||
        endCommandOffsetExclusive > descriptor.commandCount ||
        resumeCommandOffset > endCommandOffsetExclusive ||
        !EspMapScriptState_getEventState(eventIndex, &currentState) ||
        !currentPlayerKeys(&playerKeys) ||
        !EspMapEventFilter_prepare(&descriptor, currentState,
                                   resumeCommandOffset, runFlags, playerKeys,
                                   &filterPlan)) {
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    }

    postDialog = (uint8_t)(dialogSuffix(&descriptor, resumeCommandOffset) || plainMask ||
        (interactionOwns(eventIndex) && transaction.continuation.plainWait));
    postPassword = (uint8_t)passwordSuffix(&descriptor, resumeCommandOffset);
    /* Reserve the first FIFO entry for the correct-code feedback. */
    if (postPassword) messageBudget = 1U;
    for (offset = resumeCommandOffset;
         offset < endCommandOffsetExclusive;
         ++offset) {
        uint32_t global = (uint32_t)descriptor.firstCommandIndex + offset;
        uint8_t removed;
        ChainCommand* command;

        if (global > UINT16_MAX ||
            !EspMapScriptState_isCommandRemoved(global, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &filterPlan, offset,
                                        removed, &filtered)) {
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
        }
        if (filtered.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (!(chainOpcodeSupported(filtered.codeId) ||
              (postDialog && (filtered.codeId == 4U || filtered.codeId == 42U)) ||
              (postPassword && (filtered.codeId == 4U || filtered.codeId == 42U ||
                                filtered.codeId == 36U)) ||
              ((plainMask || (interactionOwns(eventIndex) && transaction.continuation.plainWait)) &&
               filtered.codeId == 32U) ||
              ((plainMask==2 || (interactionOwns(eventIndex) && transaction.continuation.scriptShake)) &&
               filtered.codeId==29U) ||
              ((postDialog || postPassword) && modalDoorCode(filtered.codeId)) ||
              ((plainMask || interactionOwns(eventIndex)) &&
               interactionOpcodeSupported(filtered.codeId))) ||
            outPlan->count >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) {
            printf("[DIALOGCHAIN] PREFLIGHT-DEFER event=%u start=%u off=%u opcode=%u count=%u reason=%s\n",
                   (unsigned int)eventIndex,
                   (unsigned int)resumeCommandOffset,
                   (unsigned int)offset,
                   (unsigned int)filtered.codeId,
                   (unsigned int)outPlan->count,
                   chainOpcodeSupported(filtered.codeId) ? "chain-cap" : "unsupported-opcode");
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        }
        if ((filtered.codeId == ESP_MAP_OPCODE_SHOW ||
             filtered.codeId == ESP_MAP_OPCODE_HIDE) &&
            !EspMapSpriteTopology_isReady()) {
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
        }
        if (filtered.codeId == ESP_MAP_OPCODE_UNLOCK &&
            (!EspMapLineState_isReady() ||
             !EspMapLineTextureState_isReady())) {
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
        }
        if (filtered.codeId == 36U && postPassword) {
            EspMapByteCode refresh;
            if (!EspMapEvents_getCommand(&descriptor, offset, &refresh) || refresh.arg1 != 0U)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        }
        if (filtered.codeId == 32U) {
            EspMapByteCode weapons;
            const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();
            if (!EspMapEvents_getCommand(&descriptor, offset, &weapons) || weapons.arg1 != 1U)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            if (!player || player->active != 1U ||
                player->weapon >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
        }
        if (modalDoorCode(filtered.codeId)) {
            EspMapByteCode lineCommand;
            if (!EspMapLineState_isReady() || !EspMapLineTextureState_isReady())
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
            if (!EspMapEvents_getCommand(&descriptor, offset, &lineCommand))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
            if (lineCommand.id == 12U) {
                uint16_t texture;
                uint8_t locked;
                if (!EspMapLineState_getLocked(lineCommand.arg1, &locked) ||
                    !EspMapLineTextureState_getEffectiveTexture(lineCommand.arg1, &texture) ||
                    (texture != 9U && texture != 10U))
                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            } else {
                EspMapLineDoorResult door;
                EspMapLineDoorStatus status;
                if (++doorBudget > 1U)
                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
                status = EspMapLineState_previewDoorCommand(&descriptor, offset, &door);
                /* An earlier UNLOCK can change the live lock predicate at execution. */
                if (status != ESP_MAP_LINE_DOOR_OK && status != ESP_MAP_LINE_DOOR_LOCKED &&
                    status != ESP_MAP_LINE_DOOR_ALREADY_TARGET)
                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            }
        }
        if (filtered.codeId == ESP_MAP_OPCODE_GIVEMAP &&
            (!EspMapAutomapState_isReady() || !EspMapState_isReady())) {
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
        }

        if (filtered.codeId == 21U) {
            EspMapByteCode stat;
            uint32_t amount;
            if (!EspMapEvents_getCommand(&descriptor, offset, &stat))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
            amount = (stat.arg1 >> 8U) & 255U;
            /* The verified corpus uses positive health and credit grants.
             * Reserve one HUD message per possible health gain before UI. */
            if ((stat.arg1 & 255U) == 0U && postDialog) {
                if (++messageBudget > ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX)
                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            } else if ((stat.arg1 & 255U) != 2U) {
                printf("[SCRIPTSTAT] PREFLIGHT-DEFER event=%u cmd=%u opcode=21 arg1=%08x resource=%u amount=%u reason=unsupported-resource\n",
                       (unsigned)eventIndex, (unsigned)offset, (unsigned)stat.arg1,
                       (unsigned)(stat.arg1 & 255U), (unsigned)amount);
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            }
            if ((stat.arg1 & 255U) == 2U) {
            if (!creditPlanReady) {
                const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();
                if (player == NULL || player->active != 1U)
                    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
                plannedCredits = player->credits;
                creditPlanReady = 1U;
            }
            /* Legacy credits are signed int; overflowing that domain is
             * undefined in the original. Reject instead of wrapping. */
            if (plannedCredits > (uint32_t)INT32_MAX ||
                amount > (uint32_t)INT32_MAX - plannedCredits)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            plannedCredits += amount;
            }
        }
        if ((postDialog || postPassword) &&
            (filtered.codeId == 4U || filtered.codeId == 42U)) {
            EspMapByteCode effect;
            EspMapStringRef ref;
            if (!EspMapEvents_getCommand(&descriptor, offset, &effect))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
            if (effect.id == 4U &&
                (!EspMapStrings_getRef(effect.arg1, &ref) || ref.length == 0U ||
                 ref.length >= ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES ||
                 ++messageBudget > ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            if (effect.id == 42U && (effect.arg1 & 0xffffU) == 0U)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        }

        command = &outPlan->command[outPlan->count++];
        command->global = filtered.globalCommandIndex;
        command->offset = (uint8_t)offset;
        command->codeId = filtered.codeId;
        command->removedBefore = removed;
    }
    if (planHasGiveMap(outPlan)) {
        for (uint8_t i = 0U; i < outPlan->count; ++i) {
            EspMapByteCode command;
            uint16_t tile;
            if (!EspMapEvents_getCommand(&descriptor, outPlan->command[i].offset, &command))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
            if (EspMapOpcodeExecutor_supports(command.id) &&
                !giveMapStateTarget(&command, &tile))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
            if (command.id == ESP_MAP_OPCODE_GIVEMAP && command.arg1 != 0U)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        }
    }
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
}

static EspNativeGameplayEventChainPreflightStatus buildPlan(
    uint16_t eventIndex, uint8_t start, uint16_t end, uint32_t flags, ChainPlan* plan) {
    return buildPlanInternal(eventIndex, start, end, flags, plan, 0);
}

EspNativeGameplayEventChainPreflightStatus
EspNativeGameplayEventChain_preflightPasswordWait(
    uint16_t eventIndex,uint8_t start,uint32_t runFlags) {
    ChainPlan plan;
    if (!passwordShakeShape(eventIndex,start,runFlags))
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    EspNativeGameplayEventChainPreflightStatus status=
        buildPlanInternal(eventIndex,start,UINT16_MAX,runFlags,&plan,2);
    if (status!=ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) return status;
    return ensureTransactionOwner()?ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK:
        ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
}

EspNativeGameplayEventChainPreflightStatus
EspNativeGameplayEventChain_maskForDialogBegin(
    uint16_t eventIndex,
    uint8_t resumeCommandOffset,
    uint32_t runFlags,
    EspNativeGameplayEventChainMask* outMask) {
    ChainPlan plan;
    EspNativeGameplayEventChainPreflightStatus status;
    uint8_t i;

    if (outMask != NULL) memset(outMask, 0, sizeof(*outMask));
    if (outMask == NULL) return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    status = buildPlanInternal(eventIndex, resumeCommandOffset, UINT16_MAX,
              runFlags, &plan, !interactionOwns(eventIndex) &&
                  plainWaitShape(eventIndex, resumeCommandOffset, runFlags));
    if (status != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) return status;

    /* Prove the rollback owner exists before presentation.  A close/resume must
     * never discover an allocation failure after the player has seen dialog UI. */
    if (plan.count != 0U && !ensureTransactionOwner()) {
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
    }

    for (i = 0U; i < plan.count; ++i) {
        outMask->global[i] = plan.command[i].global;
        outMask->removedBefore[i] = plan.command[i].removedBefore;
        if (plan.command[i].removedBefore == 0U &&
            !EspMapScriptState_setCommandRemoved(plan.command[i].global, 1U)) {
            outMask->count = i;
            outMask->active = 1U;
            (void)EspNativeGameplayEventChain_restoreDialogMask(outMask);
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
        }
        outMask->count = (uint8_t)(i + 1U);
    }
    outMask->active = 1U;
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
}

int EspNativeGameplayEventChain_restoreDialogMask(
    EspNativeGameplayEventChainMask* mask) {
    int ok = 1;
    int i;
    if (mask == NULL || mask->active != 1U) return 0;
    for (i = (int)mask->count - 1; i >= 0; --i) {
        if (!EspMapScriptState_setCommandRemoved(mask->global[i],
                                                  mask->removedBefore[i])) {
            ok = 0;
        }
    }
    mask->active = 0U;
    return ok;
}

/* SELECT may publish a GIVEMAP/state prefix before an ordinary dialog.
 * Preflight the complete eligible closure with one frozen filter. A prefix
 * that changes its own filter state, an additional modal, or an unknown
 * effect must remain closed; other synchronous chains keep their contract. */
static EspNativeGameplayEventChainPreflightStatus giveMapDialogBoundary(
    uint16_t eventIndex, uint8_t start, uint32_t runFlags, uint8_t* boundary) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filter;
    uint32_t keys;
    uint8_t state, count = 0U, segment = 0U;
    *boundary = UINT8_MAX;
    if (!eventDescriptorForIndex(eventIndex, &descriptor) ||
        !currentPlayerKeys(&keys) ||
        !EspMapScriptState_getEventState(eventIndex, &state) ||
        !EspMapEventFilter_prepare(&descriptor, state, start, runFlags, keys, &filter))
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    /* Do not change the pre-existing non-modal synchronous chain contract. */
    int hasModal = 0;
    for (uint32_t offset = start; offset < descriptor.commandCount; ++offset) {
        EspMapEventCommandFilterResult eligible;
        uint8_t removed;
        if (!EspMapScriptState_isCommandRemoved(descriptor.firstCommandIndex + offset, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &filter, offset, removed, &eligible))
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
        if (eligible.decision == ESP_MAP_EVENT_COMMAND_ELIGIBLE &&
            (eligible.codeId == ESP_MAP_OPCODE_DIALOG || eligible.codeId == ESP_MAP_OPCODE_DIALOG_NO_BACK))
            hasModal = 1;
    }
    if (!hasModal) return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
    for (uint32_t offset = start; offset < descriptor.commandCount; ++offset) {
        EspMapEventCommandFilterResult eligible;
        EspMapByteCode command;
        uint8_t removed;
        uint16_t tile;
        if (!EspMapScriptState_isCommandRemoved(descriptor.firstCommandIndex + offset, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &filter, offset, removed, &eligible) ||
            !EspMapEvents_getCommand(&descriptor, offset, &command))
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
        if (eligible.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (++count == 1U && (offset != start || command.id != ESP_MAP_OPCODE_GIVEMAP))
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        if (command.id == ESP_MAP_OPCODE_DIALOG || command.id == ESP_MAP_OPCODE_DIALOG_NO_BACK) {
            if (*boundary != UINT8_MAX || segment == 0U || (command.arg2 & CHAIN_REMOVE_FLAG) ||
                validateDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=
                    ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            *boundary = (uint8_t)offset;
            segment = 0U;
            continue;
        }
        if (++segment > ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS)
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        if (command.id == ESP_MAP_OPCODE_GIVEMAP) {
            if (command.arg1 != 0U)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            if (!EspMapAutomapState_isReady() || !EspMapState_isReady())
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
        } else if (EspMapOpcodeExecutor_supports(command.id)) {
            int target = giveMapStateTarget(&command, &tile);
            if (!target || (*boundary == UINT8_MAX && tile == descriptor.tileIndex))
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
            /* The ordinary suffix executor still requires real targets unless
             * that segment itself includes a GIVEMAP. Original prefix family
             * has only a real NEXTSTATE suffix. */
            if (*boundary != UINT8_MAX && target == 2)
                return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
        } else return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
    }
    if (count == 0U) return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
    if (*boundary != UINT8_MAX) {
        EspNativeGameplayEventChainPreflightStatus status =
            EspNativeGameplayEventChain_preflightRange(eventIndex, start, *boundary, runFlags);
        if (status != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) return status;
        /* Suffix plan is pure; the temporary mask belongs to actual begin. */
        return EspNativeGameplayEventChain_preflightRange(eventIndex,
            (uint8_t)(*boundary + 1U), descriptor.commandCount, runFlags);
    }
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
}

EspNativeGameplayEventChainPreflightStatus
EspNativeGameplayEventChain_preflight(
    uint16_t eventIndex,
    uint8_t resumeCommandOffset,
    uint32_t runFlags) {
    ChainPlan plan;
    EspMapEventDescriptor descriptor;
    EspMapByteCode entry;
    uint8_t boundary;
    if (eventDescriptorForIndex(eventIndex, &descriptor) &&
        EspMapEvents_getCommand(&descriptor, resumeCommandOffset, &entry) &&
        entry.id == ESP_MAP_OPCODE_GIVEMAP) {
        EspNativeGameplayEventChainPreflightStatus proof =
            giveMapDialogBoundary(eventIndex, resumeCommandOffset, runFlags, &boundary);
        if (proof != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||
            boundary != UINT8_MAX) return proof;
    }
    EspNativeGameplayEventChainPreflightStatus status =
        buildPlan(eventIndex, resumeCommandOffset, UINT16_MAX,
              runFlags, &plan);

    if (status != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) {
        return status;
    }
    if (plan.count != 0U && !ensureTransactionOwner()) {
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
    }
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
}

EspNativeGameplayEventChainPreflightStatus
EspNativeGameplayEventChain_preflightRange(
    uint16_t eventIndex,
    uint8_t resumeCommandOffset,
    uint16_t endCommandOffsetExclusive,
    uint32_t runFlags) {
    ChainPlan plan;
    EspNativeGameplayEventChainPreflightStatus status =
        buildPlan(eventIndex, resumeCommandOffset,
                  endCommandOffsetExclusive, runFlags, &plan);

    if (status != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) {
        return status;
    }
    if (plan.count != 0U && !ensureTransactionOwner()) {
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
    }
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
}

EspNativeGameplayDialogBeginStatus
EspNativeGameplayEventChain_preflightDialogCommand(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint32_t runFlags) {
    EspNativeGameplayEventChainMask mask;
    EspNativeGameplayEventChainPreflightStatus chainStatus;
    EspNativeGameplayDialogBeginStatus dialogStatus;

    dialogStatus = validateDialogCommand(eventIndex, commandOffset, runFlags);
    if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
        return dialogStatus;
    }

    memset(&mask, 0, sizeof(mask));
    chainStatus = EspNativeGameplayEventChain_maskForDialogBegin(
        eventIndex, (uint8_t)(commandOffset + 1U), runFlags, &mask);
    if (chainStatus != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) {
        return chainStatus == ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY
                   ? ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY
                   : ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_UNSUPPORTED_RESUME;
    }
    if (!EspNativeGameplayEventChain_restoreDialogMask(&mask)) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }
    return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK;
}

EspNativeGameplayDialogBeginStatus
EspNativeGameplayEventChain_beginDialogCommand(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint32_t runFlags) {
    EspNativeGameplayEventChainMask mask;
    EspNativeGameplayEventChainPreflightStatus chainStatus;
    EspNativeGameplayDialogBeginStatus dialogStatus;

    dialogStatus = validateDialogCommand(eventIndex, commandOffset, runFlags);
    if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
        return dialogStatus;
    }

    memset(&mask, 0, sizeof(mask));
    chainStatus = EspNativeGameplayEventChain_maskForDialogBegin(
        eventIndex, (uint8_t)(commandOffset + 1U), runFlags, &mask);
    if (chainStatus != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) {
        printf("[DIALOGCHAIN] BEGIN-DEFER event=%u dialogCmd=%u status=%d mutation=no\n",
               (unsigned int)eventIndex,
               (unsigned int)commandOffset,
               (int)chainStatus);
        return chainStatus == ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY
                   ? ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY
                   : ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_UNSUPPORTED_RESUME;
    }

    dialogStatus = EspNativeGameplayDialog_begin(eventIndex,
                                                        commandOffset,
                                                        runFlags);
    if (!EspNativeGameplayEventChain_restoreDialogMask(&mask)) {
        printf("[DIALOGCHAIN] FAILED begin-mask-restore event=%u dialogCmd=%u\n",
               (unsigned int)eventIndex,
               (unsigned int)commandOffset);
        if (dialogStatus == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
            EspNativeGameplayDialog_reset();
        }
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }
    return dialogStatus;
}

static void clearTransaction(void) {
    uint8_t* backup;
    uint32_t capacity;
    ChainContinuation continuation;
    if (transactionOwner == NULL) return;
    backup = transaction.topologyBytes;
    capacity = transaction.topologyCapacity;
    continuation = transaction.continuation;
    memset(&transaction, 0, sizeof(transaction));
    transaction.topologyBytes = backup;
    transaction.topologyCapacity = capacity;
    transaction.continuation = continuation;
}

static int captureTopology(void) {
    const EspMapSpriteTopologyView* view = EspMapSpriteTopology_view();
    uint8_t* next;
    if (transactionOwner == NULL) return 0;
    if (transaction.topologyCaptured) return 1;
    if (view == NULL || view->storage == NULL || view->storageBytes == 0U) return 0;
    if (transaction.topologyCapacity < view->storageBytes) {
        next = (uint8_t*)realloc(transaction.topologyBytes,
                                    view->storageBytes);
        if (next == NULL) return 0;
        transaction.topologyBytes = next;
        transaction.topologyCapacity = view->storageBytes;
        printf("[DIALOGCHAIN] TOPOLOGY-SNAPSHOT ownerBytes=%u allocation=lazy-gameplay\n",
               (unsigned int)view->storageBytes);
    }
    memcpy(transaction.topologyBytes, view->storage, view->storageBytes);
    transaction.topologyViewBefore = *view;
    transaction.topologyBytesUsed = view->storageBytes;
    transaction.topologyCaptured = 1U;
    return 1;
}

static int captureAutomap(void) {
    if (transactionOwner == NULL) return 0;
    if (transaction.automapCaptured) return 1;
    memset(&transaction.automapBefore, 0,
           sizeof(transaction.automapBefore));
    if (!EspMapAutomapState_snapshot(&transaction.automapBefore)) return 0;
    transaction.automapCaptured = 1U;
    printf("[DIALOGCHAIN] AUTOMAP-SNAPSHOT bytes=%u allocation=journal-owner\n",
           (unsigned int)sizeof(transaction.automapBefore));
    return 1;
}

static int restoreTransaction(void) {
    int ok = 1;
    int i;

    if (transactionOwner == NULL) return 0;
    if (transaction.noteStaged) EspNativeGameplayNotePrefix_cancel();
    if (transaction.playerCaptured &&
        !EspNativeGameplayPlayerState_restore(&transaction.playerBefore)) ok = 0;
    for (i = (int)transaction.removedCount - 1; i >= 0; --i) {
        if (!EspMapScriptState_setCommandRemoved(
                transaction.removed[i].global,
                transaction.removed[i].before)) {
            ok = 0;
        }
    }
    for (i = (int)transaction.stateCount - 1; i >= 0; --i) {
        const EspMapOpcodeExecResult* result = &transaction.states[i].result;
        if (result->mutated != 0U &&
            !EspMapScriptState_setEventState(result->targetEventIndex,
                                              result->stateBefore)) {
            ok = 0;
        }
    }
    if (transaction.doorCaptured) {
        if (!EspMapLineState_setOpen(transaction.door.lineIndex, transaction.door.openBefore))
            ok = 0;
        /* A stale provisional animation is cancelled by its existing owner. */
        if (EspNativeDoorAnimator_hasPendingFrames())
            (void)EspNativeDoorAnimator_validateLineState();
        if (EspNativeDoorAnimator_hasPendingFrames()) ok = 0;
    }
    for (i = (int)transaction.unlockCount - 1; i >= 0; --i) {
        const EspMapLineUnlockResult* result = &transaction.unlocks[i].result;
        if (!EspMapLineState_setLocked(result->lineIndex,
                                       result->lockedBefore) ||
            !EspMapLineTextureState_setDoorTexture(result->lineIndex,
                                                    result->textureBefore)) {
            ok = 0;
        }
    }
    if (transaction.topologyCaptured) {
        const EspMapSpriteTopologyView* view = EspMapSpriteTopology_view();
        if (view == NULL || view->storage == NULL ||
            view->storageBytes != transaction.topologyBytesUsed) {
            ok = 0;
        }
        else {
            memcpy((void*)(uintptr_t)view->storage,
                   transaction.topologyBytes,
                   transaction.topologyBytesUsed);
            *(EspMapSpriteTopologyView*)(uintptr_t)view =
                transaction.topologyViewBefore;
        }
    }
    if (transaction.automapCaptured &&
        !EspMapAutomapState_restore(&transaction.automapBefore)) {
        ok = 0;
    }
    return ok;
}

static int recordRemoved(uint16_t global, uint8_t before, uint8_t after) {
    ChainRemovedUndo* undo;
    if (transactionOwner == NULL) return 0;
    if (before == after) return 1;
    if (transaction.removedCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS)
        return 0;
    undo = &transaction.removed[transaction.removedCount++];
    undo->global = global;
    undo->before = before;
    undo->after = after;
    return 1;
}

static EspNativeGameplayDialogResumeStatus executeChain(
    const EspNativeGameplayDialogClose* close,
    uint16_t endCommandOffsetExclusive,
    EspNativeGameplayDialogResumeResult* outResult) {
    EspMapEventDescriptor descriptor;
    ChainPlan plan;
    EspNativeGameplayEventChainPreflightStatus preflight;
    uint8_t i;
    uint8_t showCount = 0U;
    uint8_t hideCount = 0U;
    uint8_t unlockCount = 0U;
    uint8_t giveMapCount = 0U;
    uint8_t stateCount = 0U;
    uint8_t removedCount = 0U;
    uint8_t anyMutation = 0U;
    EspMapOpcodeExecResult lastState;

    memset(&lastState, 0, sizeof(lastState));
    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (close == NULL || outResult == NULL || close->resumeRequested != 1U ||
        EspNativeGameplayDialog_isActive() || !eventDescriptorForIndex(
            close->sourceEventIndex, &descriptor)) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    }

    preflight = buildPlan(close->sourceEventIndex,
                          close->resumeCommandOffset,
                          endCommandOffsetExclusive,
                          close->runFlags, &plan);
    if (preflight != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    }
    if (plan.count == 0U) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;
    if (!ensureTransactionOwner()) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
    }

    clearTransaction();
    transaction.active = 1U;
    transaction.sourceEventIndex = close->sourceEventIndex;
    transaction.firstGlobal = plan.command[0].global;
    transaction.passwordSegment = (uint8_t)passwordSuffix(&descriptor, close->resumeCommandOffset);

    for (i = 0U; i < plan.count; ++i) {
        EspMapByteCode command;
        uint8_t removedAfter = plan.command[i].removedBefore;
        uint8_t handled = 1U;
        if (!EspMapEvents_getCommand(&descriptor, plan.command[i].offset,
                                     &command) ||
            command.id != plan.command[i].codeId) {
            goto failed;
        }

        if (command.id == ESP_MAP_OPCODE_SHOW) {
            EspMapShowResult result;
            if (!captureTopology()) goto failed;
            memset(&result, 0, sizeof(result));
            if (EspMapSpriteTopology_applyShow(&descriptor,
                                               plan.command[i].offset,
                                               &result) !=
                ESP_MAP_SPRITE_TOPOLOGY_OK) goto failed;
            ++showCount;
            if (result.visualBefore != result.visualAfter ||
                result.targetLinkedBefore != result.targetLinkedAfter ||
                result.blockersRemoved != 0U) anyMutation = 1U;
        }
        else if (command.id == ESP_MAP_OPCODE_HIDE) {
            EspMapHideResult result;
            if (!captureTopology()) goto failed;
            memset(&result, 0, sizeof(result));
            if (EspMapSpriteTopology_applyHide(&descriptor,
                                               plan.command[i].offset,
                                               &result) !=
                ESP_MAP_SPRITE_TOPOLOGY_OK) goto failed;
            ++hideCount;
            if (result.effectFlags != 0U) anyMutation = 1U;
        }
        else if (command.id == ESP_MAP_OPCODE_UNLOCK) {
            EspMapLineUnlockResult result;
            if (transaction.unlockCount >=
                ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) goto failed;
            memset(&result, 0, sizeof(result));
            if (EspMapLineTextureState_applyUnlockCommand(
                    &descriptor, plan.command[i].offset, &result) !=
                ESP_MAP_LINE_UNLOCK_OK) goto failed;
            transaction.unlocks[transaction.unlockCount++].result = result;
            ++unlockCount;
            if (result.lockMutated != 0U || result.textureMutated != 0U)
                anyMutation = 1U;
            if (result.soundId && (transaction.passwordSegment ||
                    dialogSuffix(&descriptor, close->resumeCommandOffset)) &&
                !stageSound(result.soundId, 3U)) goto failed;
        }
        else if (command.id == 12U) {
            /* EV_LOCK mirrors legacy 10->9 texture and lock-bit mutation.
             * The existing lock/texture undo array owns both directions. */
            EspMapLineUnlockResult* undo;
            uint8_t locked;
            uint16_t texture;
            if (transaction.unlockCount >= ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS ||
                command.arg1 > UINT16_MAX ||
                !EspMapLineState_getLocked(command.arg1, &locked) ||
                !EspMapLineTextureState_getEffectiveTexture(command.arg1, &texture) ||
                (texture != 9U && texture != 10U)) goto failed;
            undo = &transaction.unlocks[transaction.unlockCount++].result;
            memset(undo, 0, sizeof(*undo));
            undo->lineIndex = (uint16_t)command.arg1;
            undo->lockedBefore = locked;
            undo->textureBefore = texture;
            if ((texture == 10U && !EspMapLineTextureState_setDoorTexture(command.arg1, 9U)) ||
                (!locked && !EspMapLineState_setLocked(command.arg1, 1U))) goto failed;
            if (!locked || texture == 10U) anyMutation = 1U;
        }
        else if (command.id == ESP_MAP_OPCODE_OPENLINE || command.id == ESP_MAP_OPCODE_CLOSELINE) {
            EspMapLineDoorResult door;
            EspMapLineDoorStatus status;
            if (transaction.doorCaptured || EspNativeDoorAnimator_hasPendingFrames()) goto failed;
            status = EspMapLineState_applyDoorCommand(&descriptor, plan.command[i].offset, &door);
            if (status == ESP_MAP_LINE_DOOR_LOCKED || status == ESP_MAP_LINE_DOOR_ALREADY_TARGET) {
                handled = 0U; /* legacy false: no remove bit and no sound */
            } else {
                if (status != ESP_MAP_LINE_DOOR_OK || !door.mutated) goto failed;
                transaction.door = door;
                transaction.doorCaptured = 1U;
                anyMutation = 1U;
                if (!stageSound(door.soundId, 2U)) goto failed;
            }
        }
        else if (command.id == ESP_MAP_OPCODE_GIVEMAP) {
            EspMapGiveMapResult result;
            if (!captureAutomap()) goto failed;
            memset(&result, 0, sizeof(result));
            if (EspMapAutomapState_applyGiveMapCommand(
                    &descriptor, plan.command[i].offset, &result) !=
                ESP_MAP_GIVEMAP_OK) goto failed;
            ++giveMapCount;
            if (result.mutated != 0U) anyMutation = 1U;
            printf("[GIVEMAP] COMMIT event=%u cmd=%u lines=%u/%u sprites=%u/%u entrances=%u/%u remove=%u\n",
                   (unsigned int)result.sourceEventIndex,
                   (unsigned int)result.sourceCommandOffset,
                   (unsigned int)result.linesMutated,
                   (unsigned int)result.lineTargetCount,
                   (unsigned int)result.spritesMutated,
                   (unsigned int)result.spriteTargetCount,
                   (unsigned int)result.tilesMutated,
                   (unsigned int)result.entranceTargetCount,
                   (unsigned int)result.removeCommandIfHandled);
        }
        else if (command.id == 21U && (command.arg1 & 255U) == 0U) {
            EspNativeGameplayPlayerState before;
            uint8_t amount = (uint8_t)(command.arg1 >> 8U);
            uint8_t added = 0U;
            uint8_t hp, maxHp;
            char text[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES];
            if (!EspNativeGameplayPlayerState_snapshot(&before)) goto failed;
            if (!transaction.playerCaptured) {
                transaction.playerBefore = before;
                transaction.playerCaptured = 1U;
            }
            hp = EspNativeGameplayPlayerState_health();
            maxHp = EspNativeGameplayPlayerState_maxHealth();
            if (hp > maxHp) goto failed;
            if (hp < maxHp && !EspNativeGameplayPlayerState_addHealth(amount, &added))
                goto failed;
            if (added != 0U) {
                snprintf(text, sizeof(text), "Gained %u health", (unsigned)added);
                if (!stageMessage(text)) goto failed;
                anyMutation = 1U;
            }
            printf("[SCRIPTSTAT] HEALTH event=%u cmd=%u hp=%u->%u/%u amount=%u actual=%u provisional=yes rng=untouched\n",
                   (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,
                   (unsigned)hp, (unsigned)EspNativeGameplayPlayerState_health(),
                   (unsigned)maxHp, (unsigned)amount, (unsigned)added);
        }
        else if (command.id == 4U) {
            char text[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES];
            memset(text, 0, sizeof(text));
            if (passwordSuffix(&descriptor, close->resumeCommandOffset) &&
                transaction.messageCount == 0U && !stageMessage("Correct code!"))
                goto failed;
            if (!readInteractionText(command.arg1, text, sizeof(text)) ||
                !stageMessage(text)) goto failed;
        }
        else if (command.id == 21U) {
            EspNativeGameplayPlayerState next;
            uint32_t amount = (command.arg1 >> 8U) & 255U;
            uint32_t before;
            if ((command.arg1 & 255U) != 2U ||
                !EspNativeGameplayPlayerState_snapshot(&next) ||
                next.credits > (uint32_t)INT32_MAX ||
                amount > (uint32_t)INT32_MAX - next.credits) goto failed;
            if (!transaction.playerCaptured) {
                transaction.playerBefore = next;
                transaction.playerCaptured = 1U;
            }
            before = next.credits;
            next.credits += amount;
            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;
            if (amount != 0U) anyMutation = 1U;
            printf("[SCRIPTSTAT] CREDIT event=%u cmd=%u arg1=%08x credits=%u->%u amount=%u provisional=yes rng=untouched\n",
                   (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,
                   (unsigned)command.arg1, (unsigned)before,
                   (unsigned)next.credits, (unsigned)amount);
        }
        else if (interactionOwns(close->sourceEventIndex) && command.id == 22U) {
            EspNativeGameplayPlayerState next;
            uint32_t amount = (command.arg1 >> 8U) & 255U;
            uint32_t resource = command.arg1 & 255U, before;
            if ((resource != 1U && resource != 2U) ||
                !EspNativeGameplayPlayerState_snapshot(&next)) goto failed;
            before = resource == 1U ? (next.param1 >> 16U) & 255U : next.credits;
            if (before < amount || (resource == 2U && before > (uint32_t)INT32_MAX)) goto failed;
            if (!transaction.playerCaptured) {
                transaction.playerBefore = next;
                transaction.playerCaptured = 1U;
            }
            if (resource == 1U)
                next.param1 = (next.param1 & 0xff00ffffU) | ((before - amount) << 16U);
            else next.credits -= amount;
            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;
            if (amount != 0U) anyMutation = 1U;
            printf("[SCRIPTSTAT] DEBIT event=%u cmd=%u resource=%u before=%u after=%u amount=%u provisional=yes rng=untouched\n",
                   (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,
                   (unsigned)resource, (unsigned)before, (unsigned)(before - amount),
                   (unsigned)amount);
        }
        else if (interactionOwns(close->sourceEventIndex) && command.id == 40U) {
            if (transaction.noteStaged ||
                !EspNativeGameplayNotePrefix_prepare(close->sourceEventIndex,
                                                      plan.command[i].offset)) goto failed;
            transaction.noteStaged = 1U;
            anyMutation = 1U;
        }
        else if (command.id == 29U && interactionOwns(close->sourceEventIndex) &&
                 transaction.continuation.scriptShake) {
            transaction.continuation.shakeAmplitude=(uint8_t)(command.arg1>>24U);
            if (!stageMessage("Correct code!")) goto failed;
        }
        else if (command.id == 42U) {
            if (!stageSound((uint16_t)command.arg1, 3U)) goto failed;
        }
        else if (interactionOwns(close->sourceEventIndex) && command.id == 35U) {
            /* Validated capture family, armed by the following WAIT boundary.
             * No legacy ParticleSystem or gameplay RNG is materialized. */
        }
        else if ((interactionOwns(close->sourceEventIndex) || transaction.passwordSegment) &&
                 command.id == 36U) {
            /* Settled facing/view refresh is performed by the enclosing frame. */
        }
        else if (interactionOwns(close->sourceEventIndex) && transaction.continuation.plainWait &&
                 command.id == 32U) {
            EspNativeGameplayPlayerState before, next;
            if (command.arg1 != 1U || !EspNativeGameplayPlayerState_snapshot(&before) ||
                before.weapon >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT) goto failed;
            if (!transaction.playerCaptured) {
                transaction.playerBefore = before;
                transaction.playerCaptured = 1U;
            }
            next = before;
            /* Legacy Player_restoreWeapons: keep the current familiar when both
             * masks contain one; merge the remaining disabled ownership. */
            if ((next.weapons & 0x0e00U) && (next.disabledWeapons & 0x0e00U))
                next.disabledWeapons &= (uint16_t)~0x0e00U;
            next.weapons |= next.disabledWeapons;
            next.disabledWeapons = 0U;
            if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;
            if (!(next.weapons & (1U << next.weapon))) {
                EspNativeGameplayInputState intent;
                EspNativeGameplayWeaponControlResult selection;
                EspNativeGameplayWeaponControlStatus selectionStatus;
                memset(&intent, 0, sizeof(intent));
                intent.action = ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON;
                selectionStatus = EspNativeGameplayWeaponControl_prepare(&intent, &selection);
                if (selectionStatus == ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_PREPARED) {
                    next.weapon = selection.weaponAfter;
                    if (!EspNativeGameplayPlayerState_restore(&next)) goto failed;
                } else if (selectionStatus != ESP_NATIVE_GAMEPLAY_WEAPON_CONTROL_UNCHANGED) goto failed;
            }
            if (memcmp(&before, &next, sizeof(next)) != 0) anyMutation = 1U;
            printf("[SCRIPTWEAPONS] RESTORE event=%u owned=%04x->%04x disabled=%04x->0 weapon=%u->%u provisional=yes\n",
                   (unsigned)close->sourceEventIndex, (unsigned)before.weapons,
                   (unsigned)next.weapons, (unsigned)before.disabledWeapons,
                   (unsigned)before.weapon, (unsigned)next.weapon);
        }
        else {
            EspMapOpcodeExecResult exec;
            if (transaction.stateCount >=
                ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) goto failed;
            memset(&exec, 0, sizeof(exec));
            uint16_t tile = 0U;
            int target = planHasGiveMap(&plan) ? giveMapStateTarget(&command, &tile) : 1;
            if (!target) goto failed;
            if (target == 2) {
                printf("[GIVEMAP] STATE-NOOP event=%u cmd=%u targetTile=%u reason=absent\n",
                       (unsigned)close->sourceEventIndex, (unsigned)plan.command[i].offset,
                       (unsigned)tile);
                exec.status = ESP_MAP_OPCODE_EXEC_OK;
                exec.targetTile = tile;
                exec.targetEventIndex = UINT16_MAX;
                exec.codeId = command.id;
                exec.arg1 = command.arg1;
                exec.arg2 = command.arg2;
            } else if (EspMapOpcodeExecutor_execute(&command, &exec) !=
                       ESP_MAP_OPCODE_EXEC_OK) goto failed;
            transaction.states[transaction.stateCount++].result = exec;
            lastState = exec;
            ++stateCount;
            if (exec.mutated != 0U) anyMutation = 1U;
        }

        if (handled && (command.arg2 & CHAIN_REMOVE_FLAG) != 0U &&
            plan.command[i].removedBefore == 0U) {
            if (!EspMapScriptState_setCommandRemoved(plan.command[i].global,
                                                      1U) ||
                !recordRemoved(plan.command[i].global,
                               plan.command[i].removedBefore, 1U)) {
                goto failed;
            }
            removedAfter = 1U;
            ++removedCount;
            anyMutation = 1U;
        }
        (void)removedAfter;
    }

    transaction.mutated = anyMutation;
    outResult->opcode = lastState;
    outResult->globalCommandIndex = plan.command[0].global;
    outResult->codeId = plan.command[plan.count - 1U].codeId;
    outResult->removedBefore = plan.command[0].removedBefore;
    outResult->removedAfter = plan.command[0].removedBefore;
    outResult->mutated = anyMutation;
    outResult->rollbackAvailable = (uint8_t)(anyMutation ||
        (passwordSuffix(&descriptor, close->resumeCommandOffset) && transaction.messageCount));

    printf("[DIALOGCHAIN] RESUME event=%u start=%u handled=%u show=%u hide=%u unlock=%u givemap=%u state=%u removed=%u mutation=%u topologySnapshot=%uB automapSnapshot=%s\n",
           (unsigned int)close->sourceEventIndex,
           (unsigned int)close->resumeCommandOffset,
           (unsigned int)plan.count,
           (unsigned int)showCount,
           (unsigned int)hideCount,
           (unsigned int)unlockCount,
           (unsigned int)giveMapCount,
           (unsigned int)stateCount,
           (unsigned int)removedCount,
           (unsigned int)anyMutation,
           (unsigned int)transaction.topologyBytesUsed,
           transaction.automapCaptured ? "yes" : "no");
    return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK;

failed:
    if (!restoreTransaction()) {
        printf("[DIALOGCHAIN] FAILED rollback event=%u start=%u\n",
               (unsigned int)close->sourceEventIndex,
               (unsigned int)close->resumeCommandOffset);
    }
    clearTransaction();
    memset(outResult, 0, sizeof(*outResult));
    return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
}

/* Full immutable operand/closure proof before a payment. One matched armor
 * or credit debit, one no-back dialog, optional historical particle WAIT.
 * The debit may precede or immediately follow the dialog (original corpus). */
EspNativeGameplayEventChainPreflightStatus
EspNativeGameplayEventChain_preflightInteraction(uint16_t eventIndex,
    uint8_t start, uint32_t runFlags) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filter;
    EspMapEventCommandFilterResult eligible;
    EspMapByteCode command;
    EspMapStringRef text;
    uint32_t keys, offset, required = 0U, resource = 0U;
    uint8_t state, count = 0U, segment = 0U, dialog = 0U, suffix = 0U, debit = 0U;
    uint8_t particles = 0U, wait = 0U, notes = 0U;
    if (!eventDescriptorForIndex(eventIndex, &descriptor) ||
        start >= descriptor.commandCount || !currentPlayerKeys(&keys) ||
        !EspMapScriptState_getEventState(eventIndex, &state) ||
        !EspMapEventFilter_prepare(&descriptor, state, start, runFlags, keys, &filter))
        return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_NOT_READY;
    for (offset = start; offset < descriptor.commandCount; ++offset) {
        uint8_t removed;
        uint32_t global = descriptor.firstCommandIndex + offset;
        if (offset > UINT8_MAX || global > UINT16_MAX ||
            !EspMapScriptState_isCommandRemoved(global, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &filter, offset, removed, &eligible) ||
            !EspMapEvents_getCommand(&descriptor, offset, &command))
            return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_INVALID;
        if (eligible.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        ++count; ++segment;
        if (dialog) ++suffix;
        if (segment > ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS ||
            suffix > ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS) goto unsupported;
        if (count == 1U) {
            if (offset != start || command.id != 23U ||
                ((command.arg1 & 255U) != 1U && (command.arg1 & 255U) != 2U) || (command.arg2 & CHAIN_REMOVE_FLAG) ||
                !EspMapStrings_getRef(command.arg1 >> 16U, &text) ||
                text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) goto unsupported;
            required = (command.arg1 >> 8U) & 255U;
            resource = command.arg1 & 255U;
            continue;
        }
        if (!interactionOpcodeSupported(command.id)) goto unsupported;
        if (command.id == 22U) {
            if (debit++ || (count != 2U && !(count == 3U && dialog == 1U)) ||
                (command.arg1 & 255U) != resource ||
                ((command.arg1 >> 8U) & 255U) != required) goto unsupported;
        } else if (!debit && !(count == 2U && command.id == 26U)) goto unsupported;
        if (command.id == 26U || command.id == 40U) {
            if (!EspMapStrings_getRef(command.arg1, &text) ||
                text.length + 1U > ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY) goto unsupported;
            if (command.id == 26U) {
                if (dialog++ || particles || wait || (command.arg2 & CHAIN_REMOVE_FLAG)) goto unsupported;
                segment = 0U;
            } else if (notes++) goto unsupported;
        } else if (command.id == 35U) {
            if (!dialog || !debit || particles++ || wait || ((command.arg1 >> 24U) & 31U) != 3U)
                goto unsupported;
        } else if (command.id == 37U) {
            if (!particles || wait++ || command.arg1 == 0U || command.arg1 > 10000U ||
                (command.arg2 & CHAIN_REMOVE_FLAG))
                goto unsupported;
            segment = 0U;
        } else if (command.id == 42U) {
            if ((command.arg1 & 0xffffU) == 0U) goto unsupported;
        } else if (command.id == ESP_MAP_OPCODE_SHOW) {
            const EspMapRuntimeView* runtime = EspMapRuntime_view();
            EspMapShowResult preview;
            if (!EspMapSpriteTopology_isReady() || runtime == NULL ||
                (command.arg1 & 0xffffU) >= runtime->mapSpriteCount ||
                EspMapSpriteTopology_previewShow(&descriptor, offset, &preview) !=
                    ESP_MAP_SPRITE_TOPOLOGY_OK) goto unsupported;
        } else if (command.id == ESP_MAP_OPCODE_HIDE) {
            if (!EspMapSpriteTopology_isReady() || (command.arg1 & 255U) > 31U ||
                ((command.arg1 >> 8U) & 255U) > 31U) goto unsupported;
        } else if (EspMapOpcodeExecutor_supports(command.id)) {
            EspMapEventRef target;
            uint32_t x = command.arg1 & 255U, y = (command.arg1 >> 8U) & 255U;
            if (x > 31U || y > 31U || !EspMapEvents_findByTile(x + y * 32U, &target) ||
                (!dialog && target.index == eventIndex) ||
                (command.id == ESP_MAP_OPCODE_CHANGE_STATE &&
                 ((command.arg1 >> 16U) & 255U) > 15U)) goto unsupported;
        }
    }
    if (count < 3U || dialog != 1U || debit != 1U || particles != wait) goto unsupported;
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK;
unsupported:
    printf("[SCRIPTSTAT] PREFLIGHT-DEFER event=%u start=%u off=%u opcode=%u reason=unsupported-closure mutation=no\n",
           (unsigned)eventIndex, (unsigned)start, (unsigned)offset, (unsigned)command.id);
    return ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_UNSUPPORTED;
}

int EspNativeGameplayEventChain_hasStagedMessages(
    const EspNativeGameplayDialogResumeResult* result) {
    return result != NULL && transactionOwner != NULL && transaction.active &&
           result->globalCommandIndex == transaction.firstGlobal &&
           transaction.messageCount != 0U;
}

int EspNativeGameplayEventChain_commit(const EspNativeGameplayDialogResumeResult* result) {
    uint8_t i;
    /* A credit grant uses the existing player snapshot. Once the enclosing
     * dialog frame publishes, close that journal too, so a stale rollback
     * cannot take back a committed grant. Other synchronous families keep
     * their established lifetime. */
    if (transactionOwner == NULL) return 1;
    if (!transaction.continuation.active) {
        if (!transaction.playerCaptured && !transaction.messageCount && !transaction.soundCount) {
            if (result != NULL && transaction.active &&
                result->globalCommandIndex == transaction.firstGlobal &&
                (transaction.passwordSegment || transaction.doorCaptured ||
                 eventHasGiveMap(transaction.sourceEventIndex))) clearTransaction();
            return 1;
        }
        if (result == NULL || !transaction.active ||
            result->globalCommandIndex != transaction.firstGlobal) return 0;
        /* Publish presentation only after the enclosing world frame succeeds.
         * Feedback uses the existing bounded FIFO, without pickup flash.
         * A busy cosmetic queue must not roll back a published world. */
        for (i = 0U; i < transaction.soundCount; ++i)
            (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, transaction.soundPriorities[i]);
        if (transaction.messageCount != 0U) {
            const char* messages[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX];
            for (i = 0U; i < transaction.messageCount; ++i)
                messages[i] = transaction.messages[i];
            if (EspNativeGameplayActionEngine_queuePickupFeedbackBatch(
                    messages, transaction.messageCount, 0U)) {
                /* A successor modal retains the FIFO until world return. */
                if (!EspNativeGameplayDialog_isActive() && !Esp32PlatformVideo_present())
                    printf("[SCRIPTSTAT] FEEDBACK-DEFER reason=present\n");
            } else {
                printf("[SCRIPTSTAT] FEEDBACK-DEFER reason=busy\n");
            }
        }
        printf("[SCRIPTSTAT] COMMIT event=%u hp=%u credits=%u messages=%u sounds=%u\n",
               (unsigned)transaction.sourceEventIndex,
               (unsigned)EspNativeGameplayPlayerState_health(),
               (unsigned)EspNativeGameplayPlayerState_view()->credits,
               (unsigned)transaction.messageCount, (unsigned)transaction.soundCount);
        clearTransaction();
        return 1;
    }
    if (result == NULL || transactionOwner == NULL || !transaction.active ||
        result->globalCommandIndex != transaction.firstGlobal) return 0;
    if (transaction.noteStaged) EspNativeGameplayNotePrefix_commit();
    for (i = 0U; i < transaction.soundCount; ++i)
        (void)EspNativeAudioIntent_publish(transaction.sounds[i], 0U, transaction.soundPriorities[i]);
    if (transaction.messageCount != 0U) {
        const char* messages[ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX];
        for (i = 0U; i < transaction.messageCount; ++i) messages[i] = transaction.messages[i];
        if (EspNativeGameplayActionEngine_queuePickupFeedbackBatch(messages, transaction.messageCount, 0U)) {
            if (!EspNativeGameplayDialog_isActive() && !Esp32PlatformVideo_present())
                printf("[SCRIPTSTAT] FEEDBACK-DEFER reason=present\n");
        } else printf("[SCRIPTSTAT] FEEDBACK-DEFER reason=busy\n");
    }
    if (transaction.continuation.finished) {
        printf("[SCRIPTSTAT] COMPLETE event=%u credits=%u wait=finished note=committed input=world rng=untouched\n",
               (unsigned)transaction.continuation.eventIndex,
               (unsigned)EspNativeGameplayPlayerState_view()->credits);
        memset(&transaction.continuation, 0, sizeof(transaction.continuation));
    }
    clearTransaction();
    return 1;
}

static int readInteractionText(uint32_t index, char* text, size_t capacity) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspMapStringRef ref;
    EspAssetPackEntry entry;
    const char* name;
    int ok;
    if (view == NULL || EspAssetPack_isOpen() ||
        !EspMapStrings_getRef(index, &ref)) return 0;
    name = EspMapCatalog_nameForId(view->targetMapId);
    if (name == NULL || !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    memset(&entry, 0, sizeof(entry));
    ok = EspAssetPack_findEntry(name, &entry) &&
         EspMapStrings_read(&entry, &ref, text, capacity, NULL) == ESP_MAP_STRING_READ_OK;
    EspAssetPack_close();
    return ok && !EspAssetPack_isOpen();
}

static EspNativeGameplayDialogResumeStatus beginInteraction(uint16_t eventIndex,
    uint8_t offset, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result) {
    EspMapEventDescriptor descriptor;
    EspMapByteCode gate;
    const EspNativeGameplayPlayerState* player = EspNativeGameplayPlayerState_view();
    uint32_t required, resource, available;
    if (result == NULL) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    memset(result, 0, sizeof(*result));
    if (player == NULL || (transactionOwner != NULL && transaction.continuation.active) ||
        EspNativeGameplayEventChain_preflightInteraction(eventIndex, offset, runFlags) !=
            ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||
        !eventDescriptorForIndex(eventIndex, &descriptor) ||
        !EspMapEvents_getCommand(&descriptor, offset, &gate))
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    required = (gate.arg1 >> 8U) & 255U;
    resource = gate.arg1 & 255U;
    available = resource == 1U ? EspNativeGameplayPlayerState_armor() : player->credits;
    if (resource == 2U && available > (uint32_t)INT32_MAX) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    printf("[SCRIPTSTAT] CHECK event=%u cmd=%u resource=%u required=%u available=%u result=%s\n",
           (unsigned)eventIndex, (unsigned)offset, (unsigned)resource, (unsigned)required,
           (unsigned)available, available >= required ? "pass" : "insufficient");
    if (available < required) {
        char text[ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY];
        if (!readInteractionText(gate.arg1 >> 16U, text, sizeof(text)))
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
        if (text[0] == '\0') strcpy(text, resource == 1U ? "Insufficient armor!" : "Insufficient funds!");
        if (EspNativeGameplayDialog_beginStandalone(text) != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK)
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
        printf("[SCRIPTSTAT] BLOCK event=%u debit=no continuation=no removed=no\n", (unsigned)eventIndex);
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED;
    }
    if (!ensureTransactionOwner()) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
    clearTransaction();
    memset(&transaction.continuation, 0, sizeof(transaction.continuation));
    transaction.continuation.eventIndex = eventIndex;
    transaction.continuation.runFlags = runFlags;
    transaction.continuation.active = 1U;
    {
        EspNativeGameplayDialogResumeStatus status =
            resumeInteraction(eventIndex, (uint8_t)(offset + 1U), runFlags, result, NULL);
        if (status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED ||
            status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID)
            memset(&transaction.continuation, 0, sizeof(transaction.continuation));
        return status;
    }
}

static EspNativeGameplayDialogResumeStatus resumeInteraction(uint16_t eventIndex,
    uint8_t start, uint32_t runFlags, EspNativeGameplayDialogResumeResult* result,
    struct Render_s* render) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filter;
    EspMapEventCommandFilterResult eligible;
    EspMapByteCode boundary;
    EspNativeGameplayDialogClose close;
    EspNativeGameplayDialogResumeStatus status;
    uint32_t keys, offset;
    uint8_t state, pause = 0U;
    if (!interactionOwns(eventIndex) || EspNativeGameplayDialog_isActive() ||
        !eventDescriptorForIndex(eventIndex, &descriptor) || !currentPlayerKeys(&keys) ||
        !EspMapScriptState_getEventState(eventIndex, &state) ||
        !EspMapEventFilter_prepare(&descriptor, state, start, runFlags, keys, &filter))
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
    memset(&boundary, 0, sizeof(boundary));
    for (offset = start; offset < descriptor.commandCount; ++offset) {
        uint8_t removed;
        EspMapByteCode command;
        if (!EspMapScriptState_isCommandRemoved(descriptor.firstCommandIndex + offset, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &filter, offset, removed, &eligible) ||
            !EspMapEvents_getCommand(&descriptor, offset, &command))
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
        if (eligible.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (command.id == 26U || command.id == 37U) {
            boundary = command; pause = command.id; break;
        }
        if (command.id == 35U) transaction.continuation.particles = command.arg1;
    }
    memset(&close, 0, sizeof(close));
    close.sourceEventIndex = eventIndex;
    close.resumeCommandOffset = start;
    close.runFlags = runFlags;
    close.resumeRequested = 1U;
    status = executeChain(&close, (uint16_t)offset, result);
    if (status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
        status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) return status;
    if (pause == 26U) {
        const int shake=transaction.continuation.scriptShake;
        EspNativeGameplayFrameStats frame;
        const EspPlayerViewState* view=EspPlayerView_view();
        if (shake) {
            /* Unshifted updated world before successor modal; prefix still provisional. */
            if (!render || !view || !EspNativeGameplayFrame_renderTurn(render,(uint8_t)view->viewAngle,&frame)) {
                if (transaction.active) {
                    const int restored=restoreTransaction();
                    clearTransaction();
                    if (!restored) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
                }
                return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
            }
        }
        if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, (uint8_t)offset, runFlags) !=
                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
            if (transaction.active) {
                const int restored=restoreTransaction();
                clearTransaction();
                if (shake && (!restored ||
                    !EspNativeGameplayFrame_renderTurn(render,(uint8_t)view->viewAngle,&frame)))
                    return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
            }
            /* A committed WAIT prefix cannot be replayed or charged again. */
            if (!transaction.continuation.waiting)
                memset(&transaction.continuation, 0, sizeof(transaction.continuation));
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
        }
        if (status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
            !EspNativeGameplayEventChain_commit(result)) return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
        transaction.continuation.offset = (uint8_t)(offset + 1U);
        transaction.continuation.waiting = 0U;
        result->rollbackAvailable = 0U;
        printf("[SCRIPTSTAT] PAUSE event=%u dialogCmd=%u next=%u debit=committed-on-dialog-open\n",
               (unsigned)eventIndex, (unsigned)offset, (unsigned)(offset + 1U));
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED;
    }
    if (pause == 37U) {
        transaction.continuation.offset = (uint8_t)(offset + 1U);
        transaction.continuation.durationMs = boundary.arg1;
        transaction.continuation.waiting = 1U;
        transaction.continuation.waitPresented = 0U;
        transaction.continuation.retry = 0U;
        /* No removed WAIT flag is admitted; the boundary is replayed only by
         * the explicit continuation, never by a buffered world SELECT. */
        printf("[SCRIPTWAIT] ARM event=%u cmd=%u duration=%u next=%u input=blocked timer=monotonic\n",
               (unsigned)eventIndex, (unsigned)offset, (unsigned)boundary.arg1,
               (unsigned)(offset + 1U));
        return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED;
    }
    transaction.continuation.finished = 1U;
    transaction.continuation.offset = start;
    if (status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) {
        memset(&transaction.continuation, 0, sizeof(transaction.continuation));
    }
    return status;
}

int EspNativeGameplayEventChain_isWaiting(void) {
    return transactionOwner != NULL && transaction.continuation.active &&
           transaction.continuation.waiting;
}

/* Original amplitude n gives [-n,n-1]. Local visual arithmetic, real
 * bounded shift primitive, no gameplay RNG or new framebuffer. */
static int paintScriptShake(uint32_t age) {
    uint8_t amp=transaction.continuation.shakeAmplitude;
    uint32_t seed=0x9e3779b9U*(age/ESP_NATIVE_PLAYER_PAIN_SHAKE_STEP_MS+1U) ^
                  transaction.continuation.eventIndex;
    if (!amp || amp>2U || Esp32PlatformVideo_framebufferSizeBytes()!=160U*120U*2U)
        return 0;
    seed^=seed<<13U; seed^=seed>>17U; seed^=seed<<5U;
    int8_t x=(int8_t)((int)(seed%(2U*amp))-(int)amp);
    seed^=seed<<13U; seed^=seed>>17U; seed^=seed<<5U;
    int8_t y=(int8_t)((int)(seed%(2U*amp))-(int)amp);
    return EspNativePlayerPainVisual_shiftViewport(
        (uint16_t*)Esp32PlatformVideo_framebuffer(),160U,120U,x,y);
}

int EspNativeGameplayEventChain_serviceWait(struct Render_s* render) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayFrameStats frame;
    EspNativeGameplayDialogResumeResult result;
    EspNativeGameplayDialogResumeStatus status;
    uint32_t now = DoomRPG_GetUpTimeMS(), age;
    if (!EspNativeGameplayEventChain_isWaiting()) return 1;
    if (render == NULL || view == NULL || !view->active ||
        view->viewAngle != view->destAngle) return 0;
    age = transaction.continuation.waitPresented
        ? (uint32_t)(now - transaction.continuation.startedMs) : 0U;
    if (age < transaction.continuation.durationMs) {
        if (transaction.continuation.waitPresented &&
            ((transaction.continuation.plainWait && !transaction.continuation.scriptShake) ||
             now - transaction.continuation.lastPaintMs <
                 (transaction.continuation.scriptShake?ESP_NATIVE_PLAYER_PAIN_SHAKE_STEP_MS:50U))) return 1;
        memset(&frame, 0, sizeof(frame));
        if (!EspNativeDynamicLineRender_composeTurn(render, (uint8_t)view->viewAngle, &frame)) {
            return 1; /* Retain/retry the unpublished visual, never complete it. */
        }
        if ((transaction.continuation.scriptShake && !paintScriptShake(age)) ||
            (!transaction.continuation.plainWait &&
             !EspNativeGameplayGibFx_paintCapture(transaction.continuation.particles,
                age, transaction.continuation.durationMs, transaction.continuation.eventIndex)) ||
            !Esp32PlatformVideo_presentBase()) return 1;
        /* Capture owns this physical publish, like other native modals. Do not
         * let old hit/gib/action decorators overwrite its composed pixels. */
        if (!transaction.continuation.waitPresented) {
            transaction.continuation.startedMs = DoomRPG_GetUpTimeMS();
            transaction.continuation.waitPresented = 1U;
            if (transaction.active && !EspNativeGameplayEventChain_commit(&(
                    EspNativeGameplayDialogResumeResult){.globalCommandIndex = transaction.firstGlobal})) return 0;
            if (transaction.continuation.scriptShake)
                printf("[SCRIPTSHAKE] PRESENT amplitude=%u duration=%u rng=visual-local\n",
                       (unsigned)transaction.continuation.shakeAmplitude,
                       (unsigned)transaction.continuation.durationMs);
            printf("[SCRIPTWAIT] PRESENT event=%u particles=%u rng=visual-local gameplayRng=untouched\n",
                   (unsigned)transaction.continuation.eventIndex,
                   transaction.continuation.plainWait ? 0U : 45U);
        }
        transaction.continuation.lastPaintMs = now;
        return 1;
    }
    if (transaction.continuation.retry &&
        now - transaction.continuation.lastPaintMs < 100U) return 1;
    memset(&result, 0, sizeof(result));
    status = resumeInteraction(transaction.continuation.eventIndex,
        transaction.continuation.offset, transaction.continuation.runFlags, &result, render);
    if (status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED) return 1;
    if (status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED) {
        transaction.continuation.retry = 1U;
        transaction.continuation.lastPaintMs = now;
        printf("[SCRIPTWAIT] RETRY event=%u phase=suffix transaction=rolled-back input=blocked\n",
               (unsigned)transaction.continuation.eventIndex);
        return 1;
    }
    if (status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK &&
        status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND) return 0;
    (void)EspNativeGameplayFacingLabel_refresh("SCRIPT-WAIT-CLOSE");
    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(render, (uint8_t)view->viewAngle, &frame)) {
        if (result.rollbackAvailable && EspNativeGameplayEventChain_rollbackDialogResume(&result)) {
            transaction.continuation.finished = 0U;
            transaction.continuation.retry = 1U;
            transaction.continuation.lastPaintMs = now;
            return 1;
        }
        return 0;
    }
    return status == ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND ||
           EspNativeGameplayEventChain_commit(&result);
}

EspNativeGameplayDialogResumeStatus
EspNativeGameplayEventChain_execute(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint32_t runFlags,
    EspNativeGameplayDialogResumeResult* outResult) {
    EspNativeGameplayDialogClose close;
    memset(&close, 0, sizeof(close));
    close.sourceEventIndex = eventIndex;
    close.resumeCommandOffset = commandOffset;
    close.runFlags = runFlags;
    close.resumeRequested = 1U;
    {
        EspMapEventDescriptor descriptor;
        EspMapByteCode entry;
        if (eventDescriptorForIndex(eventIndex, &descriptor) &&
            EspMapEvents_getCommand(&descriptor, commandOffset, &entry) &&
            entry.id == 23U) {
            return beginInteraction(eventIndex,
                       commandOffset, runFlags, outResult);
        }
        if (eventDescriptorForIndex(eventIndex, &descriptor) &&
            EspMapEvents_getCommand(&descriptor, commandOffset, &entry) &&
            entry.id == ESP_MAP_OPCODE_GIVEMAP) {
            uint8_t boundary;
            EspNativeGameplayDialogResumeStatus status;
            if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
            if (outResult == NULL || EspNativeGameplayDialog_isActive() ||
                (transactionOwner != NULL && transaction.continuation.active) ||
                giveMapDialogBoundary(eventIndex, commandOffset, runFlags, &boundary) !=
                    ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK)
                return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
            if (boundary != UINT8_MAX) {
                status = executeChain(&close, boundary, outResult);
                if (status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK) return status;
                if (EspNativeGameplayEventChain_beginDialogCommand(eventIndex, boundary, runFlags) !=
                    ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
                    const int restored = restoreTransaction();
                    clearTransaction();
                    memset(outResult, 0, sizeof(*outResult));
                    printf("[GIVEMAP] PREFIX-ROLLBACK event=%u exact=%u\n",
                           (unsigned)eventIndex, (unsigned)restored);
                    return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_EXEC_FAILED;
                }
                /* The first modal frame is published. BACK cancels only the
                 * suffix, not the already committed map/state prefix. */
                clearTransaction();
                outResult->rollbackAvailable = 0U;
                printf("[GIVEMAP] PREFIX-PAUSE event=%u dialog=%u commit=presented\n",
                       (unsigned)eventIndex, (unsigned)boundary);
                return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED;
            }
        }
    }
    return executeChain(&close, UINT16_MAX, outResult);
}

EspNativeGameplayDialogResumeStatus
EspNativeGameplayEventChain_executeRange(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint16_t endCommandOffsetExclusive,
    uint32_t runFlags,
    EspNativeGameplayDialogResumeResult* outResult) {
    EspNativeGameplayDialogClose close;
    memset(&close, 0, sizeof(close));
    close.sourceEventIndex = eventIndex;
    close.resumeCommandOffset = commandOffset;
    close.runFlags = runFlags;
    close.resumeRequested = 1U;
    return executeChain(&close, endCommandOffsetExclusive, outResult);
}

EspNativeGameplayDialogResumeStatus EspNativeGameplayEventChain_resumeDialog(
    const EspNativeGameplayDialogClose* close,
    EspNativeGameplayDialogResumeResult* outResult) {
    if (close != NULL && interactionOwns(close->sourceEventIndex)) {
        if (!close->resumeRequested ||
            close->resumeCommandOffset != transaction.continuation.offset ||
            close->runFlags != transaction.continuation.runFlags) {
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
        }
        return resumeInteraction(close->sourceEventIndex,
                   close->resumeCommandOffset, close->runFlags, outResult, NULL);
    }
    const int shake=close && close->dialogCodeId==10U &&
        close->sourceCommandOffset+1U==close->resumeCommandOffset &&
        passwordShakeShape(close->sourceEventIndex,close->resumeCommandOffset,close->runFlags);
    if (close != NULL && outResult != NULL && close->resumeRequested == 1U &&
        (shake || plainWaitShape(close->sourceEventIndex, close->resumeCommandOffset, close->runFlags))) {
        EspNativeGameplayDialogResumeStatus status;
        ChainPlan proof;
        if (EspNativeGameplayDialog_isActive() ||
            buildPlanInternal(close->sourceEventIndex, close->resumeCommandOffset, UINT16_MAX,
                close->runFlags, &proof, shake?2:1) != ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_PREFLIGHT_OK ||
            !ensureTransactionOwner() || transaction.continuation.active)
            return ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_INVALID;
        clearTransaction();
        memset(&transaction.continuation, 0, sizeof(transaction.continuation));
        transaction.continuation.eventIndex = close->sourceEventIndex;
        transaction.continuation.runFlags = close->runFlags;
        transaction.continuation.active = 1U;
        transaction.continuation.plainWait = 1U;
        transaction.continuation.scriptShake = (uint8_t)shake;
        status = resumeInteraction(close->sourceEventIndex, close->resumeCommandOffset,
                                   close->runFlags, outResult, NULL);
        if (status != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_PAUSED)
            memset(&transaction.continuation, 0, sizeof(transaction.continuation));
        return status;
    }
    return executeChain(close, UINT16_MAX, outResult);
}

int EspNativeGameplayEventChain_rollbackDialogResume(
    const EspNativeGameplayDialogResumeResult* result) {
    int ok;
    if (result == NULL || result->rollbackAvailable != 1U ||
        transactionOwner == NULL || transaction.active != 1U ||
        (!transaction.mutated && !transaction.messageCount) ||
        result->globalCommandIndex != transaction.firstGlobal) {
        return 0;
    }
    ok = restoreTransaction();
    printf("[DIALOGCHAIN] ROLLBACK event=%u firstGlobal=%u exact=%s\n",
           (unsigned int)transaction.sourceEventIndex,
           (unsigned int)transaction.firstGlobal,
           ok ? "yes" : "NO");
    clearTransaction();
    /* After an already committed dialog/WAIT prefix, retry the final
     * unpublished suffix rather than permitting a second payment. */
    if (ok && transaction.continuation.active && transaction.continuation.finished &&
        !transaction.continuation.waiting) {
        transaction.continuation.finished = 0U;
        transaction.continuation.waiting = 1U;
        transaction.continuation.waitPresented = 1U;
        transaction.continuation.durationMs = 0U;
        transaction.continuation.retry = 1U;
        transaction.continuation.lastPaintMs = DoomRPG_GetUpTimeMS();
    }
    return ok;
}

#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_DEBUG
void EspNativeGameplayEventChain_logCorpus(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint16_t counts[CHAIN_OPCODE_LIMIT];
    uint32_t eventIndex;
    uint32_t commands = 0U;
    uint32_t owned = 0U;
    uint32_t deferred = 0U;
    uint32_t dialogs = 0U;
    uint32_t i;

    if (corpusLogged || runtime == NULL) return;
    memset(counts, 0, sizeof(counts));
    for (eventIndex = 0U; eventIndex < runtime->eventCount; ++eventIndex) {
        uint32_t value;
        EspMapEventRef ref;
        EspMapEventDescriptor descriptor;
        uint32_t offset;
        if (!EspMapRuntime_getEvent(eventIndex, &value)) return;
        ref.index = (uint16_t)eventIndex;
        ref.tileIndex = (uint16_t)(value & ESP_MAP_EVENT_TILE_MASK);
        ref.value = value;
        if (!EspMapEvents_describe(&ref, &descriptor)) return;
        for (offset = 0U; offset < descriptor.commandCount; ++offset) {
            EspMapByteCode command;
            if (!EspMapEvents_getCommand(&descriptor, offset, &command)) return;
            ++commands;
            if (command.id < CHAIN_OPCODE_LIMIT &&
                counts[command.id] != UINT16_MAX) ++counts[command.id];
            if (command.id == 8U || command.id == 26U) ++dialogs;
            if (chainOpcodeSupported(command.id) || command.id == 8U ||
                command.id == 26U || command.id == 15U || command.id == 16U ||
                command.id == 24U || command.id == 40U) {
                ++owned;
            }
            else {
                ++deferred;
            }
        }
    }
    printf("[INTERACTCORPUS] READY events=%u commands=%u dialogs=%u owned=%u deferred=%u chainCap=%u\n",
           (unsigned int)runtime->eventCount,
           (unsigned int)commands,
           (unsigned int)dialogs,
           (unsigned int)owned,
           (unsigned int)deferred,
           (unsigned int)ESP_NATIVE_GAMEPLAY_EVENT_CHAIN_MAX_COMMANDS);
    for (i = 0U; i < CHAIN_OPCODE_LIMIT; ++i) {
        if (counts[i] == 0U) continue;
        printf("[INTERACTCORPUS] OPCODE id=%u count=%u route=%s\n",
               (unsigned int)i,
               (unsigned int)counts[i],
               (chainOpcodeSupported((uint8_t)i) || i == 8U || i == 26U ||
                i == 15U || i == 16U || i == 24U || i == 40U)
                   ? "owned/bounded" : "DEFERRED");
    }
    corpusLogged = 1U;
}

void __real_EspNativeResidentGameplay_service(struct DoomRPG_s* doomRpg);
void __wrap_EspNativeResidentGameplay_service(struct DoomRPG_s* doomRpg) {
    EspNativeGameplayEventChain_logCorpus();
    __real_EspNativeResidentGameplay_service(doomRpg);
}
#endif
