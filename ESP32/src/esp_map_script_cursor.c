#include <stddef.h>
#include <string.h>
#include "esp_map_control_flow.h"
#include "esp_map_script_cursor.h"
#include "esp_map_script_state.h"

#define REMOVE_FLAG 0x200U
#define TRIGGER 3U
typedef char Cursor_bounded[(sizeof(EspMapScriptCursor) <= 256U) ? 1 : -1];

static int fail(EspMapScriptCursor* cursor) {
    if (cursor != NULL) cursor->fault = 1U;
    return 0;
}
static int live(const EspMapScriptCursor* cursor) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    return cursor != NULL && cursor->active && !cursor->fault &&
           runtime != NULL && runtime->arenaFNV1a == cursor->arenaFNV &&
           runtime->sourceCrc32 == cursor->sourceCrc && EspMapScriptState_isReady();
}
static int prepare(EspMapScriptCursorFrame* frame, const EspMapEventRef* ref,
                   uint8_t start, uint32_t flags, uint32_t keys) {
    uint8_t state;
    memset(frame, 0, sizeof(*frame));
    if (!EspMapEvents_describe(ref, &frame->descriptor) ||
        !EspMapScriptState_getEventState(ref->index, &state) ||
        !EspMapEventFilter_prepare(&frame->descriptor, state, start, flags, keys,
                                   &frame->filter)) return 0;
    frame->nextOffset = start;
    frame->triggerRemove = ESP_MAP_SCRIPT_CURSOR_NO_REMOVE;
    return 1;
}
static int removeOne(uint16_t index) {
    return index == ESP_MAP_SCRIPT_CURSOR_NO_REMOVE ||
           EspMapScriptState_setCommandRemoved(index, 1U);
}
static int pop(EspMapScriptCursor* cursor) {
    uint16_t remove = cursor->frames[cursor->depth-1U].triggerRemove;
    --cursor->depth;
    return removeOne(remove);
}
int EspMapScriptCursor_begin(EspMapScriptCursor* cursor, uint16_t tile,
                             uint8_t start, uint32_t flags, uint32_t keys) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    EspMapEventRef ref;
    if (cursor == NULL) return 0;
    memset(cursor, 0, sizeof(*cursor));
    if (runtime == NULL || runtime->arenaFNV1a == 0U ||
        !EspMapScriptState_isReady() || tile >= ESP_MAP_EVENT_TILE_COUNT)
        return fail(cursor);
    cursor->arenaFNV = runtime->arenaFNV1a;
    cursor->sourceCrc = runtime->sourceCrc32;
    cursor->active = 1U;
    if (!EspMapEvents_findByTile(tile, &ref)) return start == 0U || fail(cursor);
    if (!prepare(&cursor->frames[0], &ref, start, flags, keys)) return fail(cursor);
    if (!cursor->frames[0].filter.eventBlocked) cursor->depth = 1U;
    return 1;
}
EspMapScriptCursorStatus EspMapScriptCursor_next(EspMapScriptCursor* cursor,
                                                EspMapScriptCursorStep* step) {
    if (step != NULL) memset(step, 0, sizeof(*step));
    if (!live(cursor) || step == NULL || cursor->awaiting) goto failed;
    while (cursor->depth) {
        EspMapScriptCursorFrame* f = &cursor->frames[cursor->depth-1U];
        EspMapEventCommandFilterResult filter;
        uint8_t removed, offset;
        if (f->nextOffset == f->descriptor.commandCount) {
            if (!pop(cursor)) goto failed;
            continue;
        }
        if (f->nextOffset > f->descriptor.commandCount ||
            cursor->visits >= ESP_MAP_SCRIPT_CURSOR_VISITS) goto failed;
        ++cursor->visits;
        offset = f->nextOffset++;
        if (!EspMapScriptState_isCommandRemoved(f->descriptor.firstCommandIndex + offset, &removed) ||
            !EspMapEventFilter_evaluate(&f->descriptor, &f->filter, offset, removed, &filter))
            goto failed;
        if (filter.decision != ESP_MAP_EVENT_COMMAND_ELIGIBLE) continue;
        if (!EspMapEvents_getCommand(&f->descriptor, offset, &step->command)) goto failed;
        step->eventIndex = f->descriptor.eventIndex;
        step->globalIndex = filter.globalCommandIndex;
        step->offset = offset;
        cursor->pending = *step;
        cursor->awaiting = 1U;
        return ESP_MAP_SCRIPT_CURSOR_COMMAND;
    }
    return cursor->savedValid ? ESP_MAP_SCRIPT_CURSOR_PAUSED : ESP_MAP_SCRIPT_CURSOR_DONE;
failed:
    fail(cursor);
    return ESP_MAP_SCRIPT_CURSOR_ERROR;
}
int EspMapScriptCursor_finish(EspMapScriptCursor* cursor,
                             EspMapScriptCursorOutcome outcome,
                             uint32_t keys, int triggerBlocked) {
    EspMapScriptCursorFrame* parent;
    uint16_t remove;
    if (!live(cursor) || !cursor->awaiting || !cursor->depth ||
        (unsigned)outcome > ESP_MAP_SCRIPT_CURSOR_PAUSE_HANDLED ||
        (triggerBlocked != 0 && triggerBlocked != 1)) return fail(cursor);
    parent = &cursor->frames[cursor->depth-1U];
    remove = ((outcome & 1U) && (cursor->pending.command.arg2 & REMOVE_FLAG)) ?
             cursor->pending.globalIndex : ESP_MAP_SCRIPT_CURSOR_NO_REMOVE;
    cursor->awaiting = 0U;
    if (cursor->pending.command.id == TRIGGER) {
        EspMapTriggerIntent intent;
        EspMapEventRef ref;
        EspMapScriptCursorFrame child;
        uint8_t i;
        if (outcome != ESP_MAP_SCRIPT_CURSOR_HANDLED) return fail(cursor);
        if (triggerBlocked ||
            !EspMapControlFlow_buildTrigger(cursor->pending.command.arg1, &intent) ||
            !EspMapEvents_findByTile(intent.tile, &ref))
            return removeOne(remove) || fail(cursor);
        if (!prepare(&child, &ref, 0U, intent.runFlags, keys)) return fail(cursor);
        if (child.filter.eventBlocked) return removeOne(remove) || fail(cursor);
        for (i=0U; i<cursor->depth; ++i)
            if (cursor->frames[i].descriptor.eventIndex == ref.index) return fail(cursor);
        if (cursor->depth >= ESP_MAP_SCRIPT_CURSOR_DEPTH) return fail(cursor);
        child.triggerRemove = remove;
        cursor->frames[cursor->depth++] = child;
        return 1;
    }
    if (!removeOne(remove)) return fail(cursor);
    if ((outcome & 2U) != 0U) {
        cursor->saved = *parent;
        cursor->saved.triggerRemove = ESP_MAP_SCRIPT_CURSOR_NO_REMOVE;
        cursor->savedValid = 1U;
        if (!pop(cursor)) return fail(cursor);
    }
    return 1;
}
int EspMapScriptCursor_resume(EspMapScriptCursor* cursor, uint32_t keys) {
    EspMapScriptCursorFrame f;
    if (!live(cursor) || cursor->depth || cursor->awaiting || !cursor->savedValid)
        return fail(cursor);
    f = cursor->saved;
    if (!EspMapEventFilter_prepare(&f.descriptor, f.filter.currentState,
                                   f.nextOffset, f.filter.effectiveFlags, keys,
                                   &f.filter)) return fail(cursor);
    cursor->savedValid = 0U;
    cursor->frames[0] = f;
    cursor->depth = f.filter.eventBlocked ? 0U : 1U;
    return 1;
}
