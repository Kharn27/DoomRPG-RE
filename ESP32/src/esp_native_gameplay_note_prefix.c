#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_asset_pack.h"
#include "esp_map_catalog.h"
#include "esp_map_event_filter.h"
#include "esp_map_events.h"
#include "esp_map_notebook.h"
#include "esp_map_runtime.h"
#include "esp_map_script_state.h"
#include "esp_map_ui_intent.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_modal_scratch.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_player_view_state.h"

#define NOTE_REMOVE_FLAG 0x00000200UL
#define NOTE_SCRATCH_CAPACITY ESP_NATIVE_GAMEPLAY_DIALOG_TEXT_CAPACITY

typedef struct EspNativeGameplayNotePrefixState_s {
    EspMapNotebookState notebook;
    EspMapNotebookState candidate;
    char scratch[NOTE_SCRATCH_CAPACITY];
    uint8_t active;
    uint8_t targetMapId;
    uint8_t busy;
    uint8_t reserved;
} EspNativeGameplayNotePrefixState;

/* NOTE is not needed during boot/prologue.  Keep only a pointer in BSS and
 * acquire this bounded map-local owner on the first actual NOTE+dialog pair.
 * It is then reused across the session/map changes with the existing map-id
 * reset semantics, so no per-event allocation is introduced. */
static EspNativeGameplayNotePrefixState* notePrefix;

void EspNativeGameplayNotePrefix_reset(void) {
    if (notePrefix == NULL) return;
    if (notePrefix->busy != 0U) {
        /* Modal scratch must finish its owner transaction before reset. */
        printf("[NOTE] RESET-DEFER owner=busy mutation=no\n");
        return;
    }
    free(notePrefix);
    notePrefix = NULL;
    printf("[NOTE] RESET map-owner=released\n");
}

const char* EspNativeGameplayNotePrefix_text(uint16_t* outLength) {
    const EspPlayerViewState* view = EspPlayerView_view();
    const char* text;
    if (outLength != NULL) *outLength = 0U;
    if (notePrefix == NULL || notePrefix->active != 1U ||
        notePrefix->busy != 0U || view == NULL || view->active != 1U ||
        notePrefix->targetMapId != view->targetMapId) {
        return "";
    }
    text = EspMapNotebook_text(&notePrefix->notebook);
    if (text == NULL) return "";
    if (outLength != NULL) {
        *outLength = EspMapNotebook_length(&notePrefix->notebook);
    }
    return text;
}

int EspNativeGameplayNotePrefix_snapshot(EspNotebookCheckpoint* out) {
    uint16_t length = 0;
    if (notePrefix && notePrefix->busy) return 0;
    const char* text = EspNativeGameplayNotePrefix_text(&length);
    return EspNotebookCheckpoint_capture(out, text, length);
}

int EspNativeGameplayNotePrefix_restore(const EspNotebookCheckpoint* snapshot) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (!EspNotebookCheckpoint_valid(snapshot) || !view || view->active != 1U ||
        (notePrefix && notePrefix->busy)) return 0;
    if (!snapshot->length) {
        EspNativeGameplayNotePrefix_reset();
        return 1;
    }
    if (!notePrefix) {
        notePrefix = calloc(1, sizeof(*notePrefix));
        if (!notePrefix) return 0;
    }
    memcpy(notePrefix->notebook.text, snapshot->text, sizeof(snapshot->text));
    notePrefix->notebook.length = snapshot->length;
    notePrefix->candidate = notePrefix->notebook;
    notePrefix->targetMapId = view->targetMapId;
    notePrefix->active = 1U;
    return 1;
}


static size_t modalScratchCapacity(void) {
    return offsetof(EspNativeGameplayNotePrefixState, scratch) +
           sizeof(((EspNativeGameplayNotePrefixState*)0)->scratch) -
           offsetof(EspNativeGameplayNotePrefixState, candidate);
}

void* EspNativeGameplayModalScratch_acquire(uint8_t owner, size_t bytes) {
    EspNativeGameplayNotePrefixState* state = notePrefix;
    uint8_t* storage;
    int allocated = 0;

    if (owner == 0U || owner == 1U || bytes == 0U ||
        bytes > modalScratchCapacity()) {
        return NULL;
    }
    if (state != NULL && state->busy != 0U) {
        return NULL;
    }
    if (state == NULL) {
        state = (EspNativeGameplayNotePrefixState*)calloc(1, sizeof(*state));
        if (state == NULL) {
            printf("[MODALSCRATCH] DEFER owner=%u reason=allocation bytes=%u\n",
                   (unsigned int)owner,
                   (unsigned int)sizeof(*state));
            return NULL;
        }
        notePrefix = state;
        allocated = 1;
    }

    storage = (uint8_t*)&state->candidate;
    memset(storage, 0, modalScratchCapacity());
    state->busy = owner;
    printf("[MODALSCRATCH] ACQUIRE owner=%u bytes=%u capacity=%u backing=note-transient allocation=%s\n",
           (unsigned int)owner,
           (unsigned int)bytes,
           (unsigned int)modalScratchCapacity(),
           allocated ? "lazy-gameplay" : "reuse");
    return storage;
}

void* EspNativeGameplayModalScratch_view(uint8_t owner) {
    if (owner == 0U || owner == 1U ||
        notePrefix == NULL || notePrefix->busy != owner) {
        return NULL;
    }
    return (void*)&notePrefix->candidate;
}

int EspNativeGameplayModalScratch_release(uint8_t owner, void* storage) {
    EspNativeGameplayNotePrefixState* state = notePrefix;
    uint8_t* expected;

    if (owner == 0U || owner == 1U || state == NULL ||
        state->busy != owner) {
        return 0;
    }
    expected = (uint8_t*)&state->candidate;
    if (storage != (void*)expected) {
        return 0;
    }

    memset(expected, 0, modalScratchCapacity());
    state->busy = 0U;
    if (state->active == 0U) {
        free(state);
        notePrefix = NULL;
        printf("[MODALSCRATCH] RELEASE owner=%u backing=freed-no-notebook\n",
               (unsigned int)owner);
    }
    else {
        printf("[MODALSCRATCH] RELEASE owner=%u backing=note-owner-retained\n",
               (unsigned int)owner);
    }
    return 1;
}

static int eventDescriptorForIndex(uint16_t eventIndex,
                                   EspMapEventDescriptor* outDescriptor) {
    EspMapEventRef ref;
    uint32_t eventValue;

    if (outDescriptor != NULL) memset(outDescriptor, 0, sizeof(*outDescriptor));
    if (outDescriptor == NULL ||
        !EspMapRuntime_getEvent(eventIndex, &eventValue)) {
        return 0;
    }
    ref.index = eventIndex;
    ref.tileIndex = (uint16_t)(eventValue & ESP_MAP_EVENT_TILE_MASK);
    ref.value = eventValue;
    return EspMapEvents_describe(&ref, outDescriptor);
}

int EspNativeGameplayNotePrefix_prepare(uint16_t eventIndex, uint8_t offset) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspNativeGameplayNotePrefixState* state;
    EspMapEventDescriptor descriptor;
    EspMapUiIntent intent;
    EspAssetPackEntry entry;
    const char* name;
    size_t bytes = 0U;
    int ok;
    if (view == NULL || view->active != 1U || EspAssetPack_isOpen() ||
        (notePrefix != NULL && notePrefix->busy != 0U) ||
        !eventDescriptorForIndex(eventIndex, &descriptor) ||
        EspMapUiIntent_build(&descriptor, offset, &intent) != ESP_MAP_UI_INTENT_OK ||
        intent.kind != ESP_MAP_UI_INTENT_APPEND_NOTE) return 0;
    name = EspMapCatalog_nameForId(view->targetMapId);
    if (name == NULL) return 0;
    if (notePrefix == NULL) {
        notePrefix = calloc(1, sizeof(*notePrefix));
        if (notePrefix == NULL) return 0;
    }
    state = notePrefix;
    if (!state->active || state->targetMapId != view->targetMapId) {
        EspMapNotebook_reset(&state->notebook);
        state->active = 1U;
        state->targetMapId = view->targetMapId;
    }
    state->candidate = state->notebook;
    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0;
    memset(&entry, 0, sizeof(entry));
    ok = EspAssetPack_findEntry(name, &entry) &&
         EspMapNotebook_apply(&state->candidate, &entry, &intent,
                              state->scratch, sizeof(state->scratch), &bytes) ==
             ESP_MAP_NOTEBOOK_APPLY_OK;
    EspAssetPack_close();
    if (!ok || EspAssetPack_isOpen()) return 0;
    state->busy = 1U;
    printf("[NOTE] STAGE event=%u cmd=%u string=%u len=%u->%u commit=after-presentation\n",
           (unsigned)eventIndex, (unsigned)offset, (unsigned)intent.text.index,
           (unsigned)state->notebook.length, (unsigned)state->candidate.length);
    return 1;
}

void EspNativeGameplayNotePrefix_commit(void) {
    if (notePrefix != NULL && notePrefix->busy == 1U) {
        notePrefix->notebook = notePrefix->candidate;
        notePrefix->busy = 0U;
    }
}

void EspNativeGameplayNotePrefix_cancel(void) {
    if (notePrefix != NULL && notePrefix->busy == 1U) notePrefix->busy = 0U;
}

/* The dialog owner's historical preflight accepts only zero/one state opcode.
 * The permanent chain layer now proves the whole saved continuation first.  We
 * temporarily hide that already-proven continuation from the old preflight,
 * open the dialog, then restore the removed-bit overlay immediately.  No world
 * command executes before the dialog closes. */
static EspNativeGameplayDialogBeginStatus beginWithChainPreflight(
    uint16_t eventIndex,
    uint8_t commandOffset,
    uint32_t runFlags) {
    return EspNativeGameplayEventChain_beginDialogCommand(
        eventIndex, commandOffset, runFlags);
}

/*
 * Return 1 for one canonical NOTE immediately preceding the dialog, 0 when the
 * dialog has no eligible NOTE prefix, and -1 for any unsupported eligible
 * prefix shape. This is a transaction preflight only; no owner or script state
 * is changed here.
 */
static int prepareNotePrefix(uint16_t eventIndex,
                             uint8_t dialogOffset,
                             uint32_t runFlags,
                             EspMapUiIntent* outIntent,
                             uint16_t* outGlobal,
                             uint8_t* outRemoved,
                             uint8_t* outRemoveIfHandled) {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan plan;
    EspMapEventCommandFilterResult filtered;
    EspMapUiIntent dialogIntent;
    const EspNativeGameplayPlayerState* player =
        EspNativeGameplayPlayerState_view();
    uint8_t currentState;
    uint8_t found = 0U;
    uint32_t offset;

    if (outIntent != NULL) memset(outIntent, 0, sizeof(*outIntent));
    if (outGlobal != NULL) *outGlobal = UINT16_MAX;
    if (outRemoved != NULL) *outRemoved = 0U;
    if (outRemoveIfHandled != NULL) *outRemoveIfHandled = 0U;
    if (outIntent == NULL || outGlobal == NULL || outRemoved == NULL ||
        outRemoveIfHandled == NULL || dialogOffset == 0U ||
        player == NULL || player->active != 1U ||
        !eventDescriptorForIndex(eventIndex, &descriptor) ||
        dialogOffset >= descriptor.commandCount ||
        !EspMapScriptState_getEventState(eventIndex, &currentState) ||
        !EspMapEventFilter_prepare(&descriptor, currentState, 0U,
                                   runFlags, player->keys, &plan)) {
        return dialogOffset == 0U ? 0 : -1;
    }

    memset(&dialogIntent, 0, sizeof(dialogIntent));
    if (EspMapUiIntent_build(&descriptor, dialogOffset, &dialogIntent) !=
            ESP_MAP_UI_INTENT_OK ||
        (dialogIntent.codeId != ESP_MAP_OPCODE_DIALOG &&
         dialogIntent.codeId != ESP_MAP_OPCODE_DIALOG_NO_BACK)) {
        return -1;
    }

    for (offset = 0U; offset < dialogOffset; ++offset) {
        uint32_t global = (uint32_t)descriptor.firstCommandIndex + offset;
        uint8_t removed;

        if (global > UINT16_MAX ||
            !EspMapScriptState_isCommandRemoved(global, &removed) ||
            !EspMapEventFilter_evaluate(&descriptor, &plan, offset,
                                        removed, &filtered)) {
            return -1;
        }
        if (filtered.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (found != 0U || filtered.codeId != ESP_MAP_OPCODE_NOTE ||
            offset + 1U != dialogOffset ||
            EspMapUiIntent_build(&descriptor, offset, outIntent) !=
                ESP_MAP_UI_INTENT_OK ||
            outIntent->kind != ESP_MAP_UI_INTENT_APPEND_NOTE ||
            outIntent->codeId != ESP_MAP_OPCODE_NOTE) {
            return -1;
        }

        found = 1U;
        *outGlobal = filtered.globalCommandIndex;
        *outRemoved = removed;
        *outRemoveIfHandled =
            (uint8_t)((filtered.arg2 & NOTE_REMOVE_FLAG) != 0U);
    }

    return found != 0U ? 1 : 0;
}

EspNativeGameplayDialogBeginStatus
EspNativeGameplayNotePrefix_beginDialog(uint16_t eventIndex,
                                     uint8_t commandOffset,
                                     uint32_t runFlags) {
    const EspPlayerViewState* view = EspPlayerView_view();
    EspMapUiIntent noteIntent;
    EspAssetPackEntry mapEntry;
    EspMapNotebookApplyStatus applyStatus;
    EspNativeGameplayDialogBeginStatus dialogStatus;
    EspNativeGameplayNotePrefixState* state = notePrefix;
    const char* mapName;
    size_t readLength = 0U;
    uint16_t global = UINT16_MAX;
    uint16_t beforeLength;
    uint8_t removedBefore = 0U;
    uint8_t removeIfHandled = 0U;
    int prefixStatus;
    int removedChanged = 0;

    if (state != NULL && state->busy != 0U) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }

    memset(&noteIntent, 0, sizeof(noteIntent));
    prefixStatus = prepareNotePrefix(eventIndex, commandOffset, runFlags,
                                     &noteIntent, &global, &removedBefore,
                                     &removeIfHandled);
    if (prefixStatus < 0) {
        printf("[NOTE] DEFER event=%u dialogCmd=%u reason=unsupported-prefix\n",
               (unsigned int)eventIndex,
               (unsigned int)commandOffset);
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
    }
    if (prefixStatus == 0) {
        return beginWithChainPreflight(eventIndex, commandOffset, runFlags);
    }

    if (view == NULL || view->active != 1U ||
        !EspMapCatalog_isValidId(view->targetMapId) ||
        EspAssetPack_isOpen()) {
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY;
    }

    if (state == NULL) {
        state = (EspNativeGameplayNotePrefixState*)calloc(1, sizeof(*state));
        if (state == NULL) {
            printf("[NOTE] DEFER event=%u dialogCmd=%u reason=owner-allocation bytes=%u\n",
                   (unsigned int)eventIndex,
                   (unsigned int)commandOffset,
                   (unsigned int)sizeof(*state));
            return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY;
        }
        notePrefix = state;
        printf("[NOTE] OWNER bytes=%u allocation=lazy-gameplay\n",
               (unsigned int)sizeof(*state));
    }

    if (state->active == 0U ||
        state->targetMapId != view->targetMapId) {
        EspMapNotebook_reset(&state->notebook);
        state->active = 1U;
        state->targetMapId = view->targetMapId;
    }

    state->busy = 1U;
    state->candidate = state->notebook;
    beforeLength = EspMapNotebook_length(&state->notebook);
    mapName = EspMapCatalog_nameForId(view->targetMapId);
    if (mapName == NULL || !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) {
        state->busy = 0U;
        return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_IO_FAILED;
    }

    memset(&mapEntry, 0, sizeof(mapEntry));
    applyStatus = ESP_MAP_NOTEBOOK_APPLY_IO_ERROR;
    if (EspAssetPack_findEntry(mapName, &mapEntry)) {
        applyStatus = EspMapNotebook_apply(&state->candidate,
                                           &mapEntry,
                                           &noteIntent,
                                           state->scratch,
                                           sizeof(state->scratch),
                                           &readLength);
    }
    EspAssetPack_close();
    if (applyStatus != ESP_MAP_NOTEBOOK_APPLY_OK || EspAssetPack_isOpen()) {
        printf("[NOTE] DEFER event=%u cmd=%u string=%u apply=%d bytes=%u mutation=no\n",
               (unsigned int)eventIndex,
               (unsigned int)noteIntent.sourceCommandOffset,
               (unsigned int)noteIntent.text.index,
               (int)applyStatus,
               (unsigned int)readLength);
        state->busy = 0U;
        return applyStatus == ESP_MAP_NOTEBOOK_APPLY_BUFFER_TOO_SMALL
                   ? ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_TEXT_TOO_LARGE
                   : ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_IO_FAILED;
    }

    if (removeIfHandled != 0U && removedBefore == 0U) {
        if (!EspMapScriptState_setCommandRemoved(global, 1U)) {
            state->busy = 0U;
            return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID;
        }
        removedChanged = 1;
    }

    dialogStatus = beginWithChainPreflight(eventIndex, commandOffset, runFlags);
    if (dialogStatus != ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
        if (removedChanged != 0 &&
            !EspMapScriptState_setCommandRemoved(global, removedBefore)) {
            printf("[NOTE] FAILED rollback event=%u cmd=%u global=%u\n",
                   (unsigned int)eventIndex,
                   (unsigned int)noteIntent.sourceCommandOffset,
                   (unsigned int)global);
        }
        state->busy = 0U;
        return dialogStatus;
    }

    state->notebook = state->candidate;
    printf("[NOTE] APPEND event=%u cmd=%u global=%u string=%u bytes=%u len=%u->%u removed=%u->%u ownerBytes=%u dialogCmd=%u commit=dialog-open\n",
           (unsigned int)eventIndex,
           (unsigned int)noteIntent.sourceCommandOffset,
           (unsigned int)global,
           (unsigned int)noteIntent.text.index,
           (unsigned int)readLength,
           (unsigned int)beforeLength,
           (unsigned int)EspMapNotebook_length(&state->notebook),
           (unsigned int)removedBefore,
           (unsigned int)(removedChanged != 0 ? 1U : removedBefore),
           (unsigned int)sizeof(EspMapNotebookState),
           (unsigned int)commandOffset);
    state->busy = 0U;
    return dialogStatus;
}
