#ifndef DOOMRPG_ESP32_MAP_SCRIPT_CURSOR_H
#define DOOMRPG_ESP32_MAP_SCRIPT_CURSOR_H

#include "esp_map_event_filter.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_MAP_SCRIPT_CURSOR_DEPTH 4U
#define ESP_MAP_SCRIPT_CURSOR_VISITS 512U
#define ESP_MAP_SCRIPT_CURSOR_NO_REMOVE UINT16_MAX

typedef enum {
    ESP_MAP_SCRIPT_CURSOR_ERROR = 0,
    ESP_MAP_SCRIPT_CURSOR_COMMAND = 1,
    ESP_MAP_SCRIPT_CURSOR_DONE = 2,
    ESP_MAP_SCRIPT_CURSOR_PAUSED = 3
} EspMapScriptCursorStatus;

typedef enum {
    ESP_MAP_SCRIPT_CURSOR_UNHANDLED = 0,
    ESP_MAP_SCRIPT_CURSOR_HANDLED = 1,
    ESP_MAP_SCRIPT_CURSOR_PAUSE_UNHANDLED = 2,
    ESP_MAP_SCRIPT_CURSOR_PAUSE_HANDLED = 3
} EspMapScriptCursorOutcome;

typedef struct {
    EspMapEventDescriptor descriptor;
    EspMapEventFilterPlan filter;
    uint16_t triggerRemove;
    uint8_t nextOffset;
} EspMapScriptCursorFrame;

typedef struct {
    EspMapByteCode command;
    uint16_t eventIndex, globalIndex;
    uint8_t offset;
} EspMapScriptCursorStep;

/* Caller-owned, no heap or global storage. A single saved legacy continuation
 * is independent of the synchronous trigger stack. Reset before map teardown,
 * even when a subsequent load has the same arena fingerprint. A journal owned
 * by the caller must cover world effects AND removed bits written by finish
 * or next. ERROR is sticky; never retry the partially traversed cursor. */
typedef struct {
    EspMapScriptCursorFrame frames[ESP_MAP_SCRIPT_CURSOR_DEPTH];
    EspMapScriptCursorFrame saved;
    EspMapScriptCursorStep pending;
    uint32_t arenaFNV, sourceCrc;
    uint16_t visits;
    uint8_t depth, savedValid, awaiting, fault, active;
} EspMapScriptCursor;

int EspMapScriptCursor_begin(EspMapScriptCursor* cursor, uint16_t tile,
                             uint8_t start, uint32_t flags, uint32_t keys);
EspMapScriptCursorStatus EspMapScriptCursor_next(EspMapScriptCursor* cursor,
                                                EspMapScriptCursorStep* step);
/* TRIGGER is special: caller checks its world gate and passes triggerBlocked;
 * the cursor traverses the actual nested tile itself. Its outer command is
 * handled even for an absent/blocked target. Other opcodes remain caller-owned.
 * For a nested Game_executeTile attempt the caller must separately own the
 * legacy skipAdvanceTurn reset. PAUSE models saveTileEvent, not a blocking
 * native call stack: the synchronous parent continues after a child pauses. */
int EspMapScriptCursor_finish(EspMapScriptCursor* cursor,
                             EspMapScriptCursorOutcome outcome,
                             uint32_t keys, int triggerBlocked);
/* Reapply key injection to the captured flags, but keep the invocation's
 * captured event state (legacy stores the event word, not a mutable index). */
int EspMapScriptCursor_resume(EspMapScriptCursor* cursor, uint32_t keys);

#ifdef __cplusplus
}
#endif
#endif
