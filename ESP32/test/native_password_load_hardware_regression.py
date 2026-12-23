#!/usr/bin/env python3
"""Regression for the two real CYD 2026-12-20 failures.

Compile the *current production C functions* in a bounded host harness.
No header mocking in firmware, no mutation of original PAK or SAVE.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"


def body(path, start, end):
    source = (SRC / path).read_text(encoding="utf-8")
    assert source.count(start) == 1, (path, start)
    assert source.count(end) == 1, (path, end)
    a = source.index(start)
    b = source.index(end, a)
    assert a < b
    return source[a:b]


suffix = body(
    "esp_native_gameplay_event_chain.c",
    "static int dialogSuffix(",
    "static int stageMessage(",
)
monster = body(
    "esp_native_gameplay_monster_state.c",
    "int EspNativeGameplayMonsterState_actionService(",
    "void EspNativeGameplayMonsterState_actionReset(",
)

prefix = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define ESP_MAP_OPCODE_PASSWORD 10U
typedef struct { uint8_t id; } EspMapByteCode;
typedef struct { uint8_t ids[8]; uint8_t count; } EspMapEventDescriptor;
static int EspMapEvents_getCommand(const EspMapEventDescriptor *d,
                                   uint32_t at, EspMapByteCode *out) {
    if (!d || !out || at >= d->count) return 0;
    out->id = d->ids[at];
    return 1;
}
'''
between = r'''
typedef struct { int dummy; } DoomRPG_t;
typedef struct { uint32_t arenaFNV1a; uint32_t mapSpriteCount; } EspMapRuntimeView;
typedef struct { uint32_t spriteCount; uint32_t enemyCount; } EspMapSpriteTopologyView;
static EspMapRuntimeView runtime = { 0xe1cc1826U, 377U };
static EspMapSpriteTopologyView topo = { 377U, 47U };
static uint32_t emptyServiceArenaLogged;
static int loading, resident, ensureOk = 1, historyOk = 1;
static int ensured, admitted, serviced, failed;
static const EspMapRuntimeView *EspMapRuntime_view(void) { return &runtime; }
static const EspMapSpriteTopologyView *EspMapSpriteTopology_view(void) { return &topo; }
static int EspMapRuntime_isLoaded(void) { return 1; }
static int EspMapSpriteTopology_isReady(void) { return 1; }
static int EspAssetPack_isResident(void) { return resident; }
static int EspNativeTransitionPresentation_isLoadingActive(void) { return loading; }
static int EspNativeGameplayMonsterState_ensure(DoomRPG_t *d) {
    (void)d;
    ++ensured;
    return ensureOk;
}
static void EspNativeGameplaySession_failMonsterHistory(void) { ++failed; }
static int EspNativeGameplaySession_admitMonsterHistory(void) {
    ++admitted;
    return historyOk;
}
static int EspNativeGameplayActionEngine_service(DoomRPG_t *d) {
    (void)d;
    ++serviced;
    return 1;
}
'''
tail = r'''
int main(void) {
    EspMapEventDescriptor d = { { 10U, 19U, 11U, 4U, 42U }, 5U };
    DoomRPG_t game = { 0 };
    /* Hardware Sector 2 event 0: PASSWORD command 0, suffix command 3
     * EV_MESSAGE (opcode 4). The real chain executor already stages it. */
    assert(dialogSuffix(&d, 1U) == 1);
    d.ids[0] = 8U;
    assert(dialogSuffix(&d, 1U) == 1);
    d.ids[0] = 26U;
    assert(dialogSuffix(&d, 1U) == 1);
    d.ids[0] = 4U;
    assert(dialogSuffix(&d, 1U) == 0);
    d.ids[0] = 21U;
    assert(dialogSuffix(&d, 1U) == 0);
    assert(dialogSuffix(&d, 0U) == 0);
    assert(dialogSuffix(&d, 7U) == 0);
    assert(dialogSuffix(NULL, 1U) == 0);

    /* Live hardware: HUB SYS LOAD has just called session-reset and
     * checkpoint restore, but the previous action producer executes once
     * before FIRST_FRAME and before resident flash PAK is armed. */
    loading = 1;
    resident = 0;
    ensureOk = 0;
    assert(EspNativeGameplayMonsterState_actionService(&game) == 1);
    assert(!ensured && !admitted && !serviced && !failed);

    /* Once resident PAK is armed, do not disable real gameplay admission. */
    resident = 1;
    ensureOk = 1;
    assert(EspNativeGameplayMonsterState_actionService(&game) == 1);
    assert(ensured == 1 && admitted == 1 && serviced == 1 && failed == 0);

    /* Outside the exact replacement-load barrier, corrupted monster owner
     * still fails closed, not bypassed by the new guard. */
    loading = 0;
    resident = 0;
    ensureOk = 0;
    assert(EspNativeGameplayMonsterState_actionService(&game) == 0);
    assert(failed == 1 && serviced == 1);
    printf("[CYD-REGRESSION-PASSWORD-LOAD] PASS real-C password-suffix and checkpoint-load-barrier\n");
    return 0;
}
'''
with tempfile.TemporaryDirectory(prefix="cyd-password-load-") as directory:
    src = Path(directory) / "probe.c"
    exe = Path(directory) / "probe"
    src.write_text(prefix + suffix + between + monster + tail, encoding="utf-8")
    subprocess.run(
        ["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
         str(src), "-o", str(exe)], check=True,
    )
    subprocess.run([str(exe)], check=True)


# 21 December follow-up: exercise the enclosing dispatch (not just the
# leaf that returned success prematurely) and the actual publication owner.
session_tick = body(
    "esp_native_gameplay_player_resources.c",
    "void EspNativeGameplayPlayerResources_sessionService(",
    "/* Authenticate the actual pickup lease",
)
modal_completion = body(
    "esp_native_resident_gameplay.c",
    "static void servicePasswordCompletion(",
    "static int publishCurrentAutomapVisibility(",
)
commit = body(
    "esp_native_gameplay_event_chain.c",
    "int EspNativeGameplayEventChain_commit(",
    "static int readInteractionText(uint32_t index, char* text, size_t capacity) {",
)
fixture = r'''
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define DOOMRPG_LOG_LEVEL 0
#define DOOMRPG_LOG_DEBUG 2
typedef struct DoomRPG_s { int dummy; } DoomRPG_t;
static struct { struct { unsigned fatal; } view; } resources;
static int loading, active, replaceSession, ticks, corpus, moves, actions, actionOk;
static void EspNativeGameplaySession_service(struct DoomRPG_s* game) {
    (void)game;
    ++ticks;
    if (replaceSession) { active = 0; loading = 1; }
}
static int EspNativeTransitionPresentation_isLoadingActive(void) { return loading; }
static int EspNativeGameplaySession_isActive(void) { return active; }
static void logCorpus(void) { ++corpus; }
static void servicePendingMove(struct DoomRPG_s* game) { (void)game; ++moves; }
static int EspNativeGameplayMonsterCombat_actionService(struct DoomRPG_s* game) {
    (void)game; ++actions; return actionOk;
}

typedef struct { unsigned viewAngle, destAngle, active; } EspPlayerViewState;
typedef struct { unsigned pixelsWritten, packReads, bytesRead; } EspNativeGameplayHudStats;
typedef int EspNativeGameplayHudStatus;
typedef int EspNativeGameplayDialogResumeStatus;
typedef int EspNativeGameplayDialogBeginStatus;
typedef struct { int dummy; } Render_t;
typedef struct {
    unsigned sourceEventIndex, resumeCommandOffset, runFlags, resumeHasCommand, resumeCodeId;
} EspNativeGameplayDialogClose;
typedef struct {
    EspNativeGameplayDialogClose close;
    unsigned correct, pending, resumeDialogOffset, enteredLength, expectedLength, hadInput;
} EspNativeGameplayPasswordCompletion;
typedef struct {
    unsigned globalCommandIndex, mutated, rollbackAvailable, codeId;
} EspNativeGameplayDialogResumeResult;
#define ESP_NATIVE_GAMEPLAY_HUD_OK 1
#define ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND 0
#define ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK 1
#define ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_INVALID 0
#define ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK 1
#define ESP_MAP_OPCODE_DIALOG 8
#define ESP_MAP_OPCODE_DIALOG_NO_BACK 26
#define ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT 7
#define ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX 4
static struct { unsigned dialogs; } gameplayState;
static EspPlayerViewState view = {64,64,1};
static int renderOk, beginOk, dialogActive, disabled, rolledBack, effects, messages, presented, closed;
static int suffixStatus;
static struct Transaction {
    struct { unsigned active, finished, eventIndex; } continuation;
    unsigned active, playerCaptured, messageCount, soundCount, firstGlobal, sourceEventIndex, noteStaged;
    char messages[4][24]; uint16_t sounds[4];
} transaction;
static void* transactionOwner = &transaction;
typedef struct { unsigned credits; } Player; static Player player;
static unsigned EspNativeGameplayPlayerState_health(void) { return 100; }
'''
# Keep the fixture deliberately synthetic: no map, asset or game-specific sound.
fixture += r'''
static const Player* EspNativeGameplayPlayerState_view(void) { return &player; }
static void clearTransaction(void) { memset(&transaction,0,sizeof transaction); ++closed; }
static void EspNativeGameplayNotePrefix_commit(void) { assert(0); }
static int EspNativeAudioIntent_publish(uint16_t resource, unsigned flags, unsigned priority) {
    assert(resource == 123 && flags == 0 && priority == 3); ++effects; return 1;
}
static int EspNativeGameplayActionEngine_queuePickupFeedbackBatch(const char** batch, unsigned count, unsigned ignored) {
    (void)ignored; assert(count == 1 && !strcmp(batch[0], "fixture")); ++messages; return 1;
}
static int EspNativeGameplayDialog_isActive(void) { return dialogActive; }
static int Esp32PlatformVideo_present(void) { ++presented; return 1; }
static const EspPlayerViewState* EspPlayerView_view(void) { return &view; }
static EspNativeGameplayHudStatus repaintLiveHudAtView(const EspPlayerViewState* v, EspNativeGameplayHudStats* stats) {
    (void)v; memset(stats,0,sizeof *stats); return ESP_NATIVE_GAMEPLAY_HUD_OK;
}
static void disableGameplay(const char* why) { (void)why; ++disabled; }
static int EspNativeGameplayActionEngine_queueTextFeedback(unsigned kind, const char* text, unsigned flags) {
    (void)kind; (void)text; (void)flags; return 1;
}
static EspNativeGameplayDialogResumeStatus stage(EspNativeGameplayDialogResumeResult* result) {
    if (suffixStatus != ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK) return suffixStatus;
    transaction.active = 1; transaction.firstGlobal = 11;
    transaction.soundCount = 1; transaction.sounds[0] = 123;
    transaction.messageCount = 1; strcpy(transaction.messages[0], "fixture");
    result->globalCommandIndex = 11; result->mutated = 1; result->rollbackAvailable = 1;
    return suffixStatus;
}
static EspNativeGameplayDialogResumeStatus EspNativeGameplayEventChain_resumeDialog(const EspNativeGameplayDialogClose* close, EspNativeGameplayDialogResumeResult* result) {
    (void)close; return stage(result);
}
static EspNativeGameplayDialogResumeStatus EspNativeGameplayEventChain_executeRange(unsigned event, unsigned offset, unsigned end, unsigned flags, EspNativeGameplayDialogResumeResult* result) {
    (void)event; (void)offset; (void)end; (void)flags; return stage(result);
}
static int EspNativeGameplayEventChain_rollbackDialogResume(const EspNativeGameplayDialogResumeResult* result) {
    assert(result->rollbackAvailable); ++rolledBack; clearTransaction(); return 1;
}
static const char* EspNativeGameplayDialog_resumeStatusName(int status) { (void)status; return "fixture"; }
static const char* EspNativeGameplayDialog_beginStatusName(int status) { (void)status; return "fixture"; }
static int renderCurrent(Render_t* r, uint8_t angle, const char* reason) {
    (void)r; (void)angle; (void)reason;
    assert(effects == 0); /* no staged audio before a visible frame */
    if (!renderOk) { renderOk = 1; return 0; } /* restore frame succeeds */
    return 1;
}
static int EspNativeGameplayEventChain_beginDialogCommand(unsigned event, unsigned offset, unsigned flags) {
    (void)event; (void)offset; (void)flags;
    assert(effects == 0); dialogActive = beginOk; return beginOk;
}
'''
checks = r'''
static void resetFixture(void) {
    memset(&transaction,0,sizeof transaction);
    renderOk=beginOk=1; dialogActive=disabled=rolledBack=effects=messages=presented=closed=0;
    suffixStatus=ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_OK;
}
int main(void) {
    DoomRPG_t game = {0};
    active=1; actionOk=0; replaceSession=1;
    EspNativeGameplayPlayerResources_sessionService(&game);
    assert(ticks==1 && !corpus && !moves && !actions && !resources.view.fatal);
    replaceSession=0;
    EspNativeGameplayPlayerResources_sessionService(&game);
    assert(ticks==2 && !corpus && !moves && !actions && !resources.view.fatal);
    loading=0; active=1; actionOk=1;
    EspNativeGameplayPlayerResources_sessionService(&game);
    assert(ticks==3 && corpus==1 && moves==1 && actions==1 && !resources.view.fatal);
    actionOk=0;
    EspNativeGameplayPlayerResources_sessionService(&game);
    assert(resources.view.fatal && actions==2);

    Render_t render={0};
    EspNativeGameplayPasswordCompletion completion={0};
    completion.correct=completion.pending=1;
    resetFixture();
    servicePasswordCompletion(&render,&completion);
    assert(!disabled && effects==1 && messages==1 && presented==1 && closed==1 && !transaction.active);

    resetFixture(); renderOk=0;
    servicePasswordCompletion(&render,&completion);
    assert(!effects && !messages && rolledBack==1 && !transaction.active);

    resetFixture();
    completion.close.resumeHasCommand=1;
    completion.close.resumeCodeId=ESP_MAP_OPCODE_DIALOG;
    completion.resumeDialogOffset=2;
    servicePasswordCompletion(&render,&completion);
    assert(dialogActive && effects==1 && messages==1 && !presented && closed==1);

    resetFixture(); beginOk=0;
    servicePasswordCompletion(&render,&completion);
    assert(!effects && !messages && rolledBack==1 && !transaction.active);

    resetFixture(); suffixStatus=ESP_NATIVE_GAMEPLAY_DIALOG_RESUME_NO_COMMAND;
    servicePasswordCompletion(&render,&completion);
    assert(dialogActive && !effects && !closed && !disabled);

    resetFixture();
    completion.correct=0;
    servicePasswordCompletion(&render,&completion);
    assert(!effects && !closed && !disabled);

    resetFixture(); transaction.active=1; transaction.firstGlobal=11;
    EspNativeGameplayDialogResumeResult stateOnly={.globalCommandIndex=11};
    assert(EspNativeGameplayEventChain_commit(&stateOnly));
    assert(closed==1 && !transaction.active && !effects);

    puts("[CYD-REGRESSION-SESSION-MODAL] PASS real outer tick, modal success/rollback, nested modal, state-only close and scripted effects");
    return 0;
}
'''
with tempfile.TemporaryDirectory(prefix="cyd-session-modal-") as directory:
    src = Path(directory) / "probe.c"
    exe = Path(directory) / "probe"
    src.write_text(fixture + session_tick + commit + modal_completion + checks, encoding="utf-8")
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                    str(src), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

# Real tap producer + real audio FIFO. The pump may only consume after close.
tap = body("esp_native_gameplay_password.c", "static int keypadFeedback(",
           "int EspNativeGameplayPassword_takeCompletion(")
key_fixture = r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_audio_intent.h"
#define DOOMRPG_LOGICAL_WIDTH 160
#define DOOMRPG_LOGICAL_HEIGHT 120
#define PASSWORD_KEYPAD_Y 44
#define PASSWORD_KEYPAD_ROWS 4
#define PASSWORD_KEYPAD_COLS 3
#define PASSWORD_KEY_ROW_HEIGHT 19
#define PASSWORD_KEY_COL_WIDTH 53
#define ESP_NATIVE_GAMEPLAY_PASSWORD_MAX_CODE 8
#define ESP_MAP_OPCODE_PASSWORD 10
#define ESP_ASSET_PACK_DEFAULT_PATH "fixture"
typedef enum { ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_INVALID,
ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_IGNORED, ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_REDRAWN,
ESP_NATIVE_GAMEPLAY_PASSWORD_TAP_SUBMITTED } EspNativeGameplayPasswordTapStatus;
typedef struct {
    struct { unsigned runFlags,sourceEventIndex,resumeGlobalCommandIndex,sourceCommandOffset,
      resumeCommandOffset,dialogCodeId,resumeCodeId,resumeHasCommand,resumeRequested,
      backAllowed,removedBefore; } close;
    unsigned resumeDialogOffset,expectedLength,enteredLength,correct,hadInput,pending;
} EspNativeGameplayPasswordCompletion;
typedef struct {
    unsigned active,packOwned,expectedLength,runFlags,eventIndex,commandOffset,resumeOffset,
      resumeDialogGlobalCommandIndex,resumeDialogCodeId,resumeIsDialog,resumeDialogOffset,
      removedBefore,removeChanged;
    char expected[9],entered[9];
    EspNativeGameplayPasswordCompletion completion;
} State;
static State password;
static State* passwordState(void) { return &password; }
static int opened, flash=1, paints=1;
static unsigned count;
static EspNativeAudioIntent heard[16];
static int EspAssetPack_isOpen(void) { return opened; }
static int EspAssetPack_isResident(void) { return 1; }
static int EspAssetPack_isMapFlashActive(void) { return flash; }
static void EspAssetPack_close(void) { assert(opened); opened=0; }
static int EspAssetPack_open(const char* path) { assert(path && !opened); return opened=1; }
static int paintKeypad(void) { assert(opened && password.packOwned); return paints; }
static void EspEntranceMusic_pumpGameplay(void) {
    assert(!opened && !password.packOwned && count<16);
    assert(EspNativeAudioIntent_nextAfter(count,&heard[count]));
    assert(heard[count].priority==3);
    EspNativeAudioIntent_acknowledgeThrough(heard[count].sequence);
    ++count;
}
'''
key_checks = r'''
static void start(void) {
    memset(&password,0,sizeof password);
    opened=password.active=password.packOwned=1;
    password.expectedLength=2;
    strcpy(password.expected,"12");
}
int main(void) {
    start();
    assert(EspNativeGameplayPassword_handleTap(1,1)==1 && !count);
    assert(EspNativeGameplayPassword_handleTap(12,50)==2 && opened && count==1);
    assert(EspNativeGameplayPassword_handleTap(12,110)==2 && opened && count==2);
    assert(EspNativeGameplayPassword_handleTap(12,50)==2);
    assert(EspNativeGameplayPassword_handleTap(75,50)==2 && count==4);
    assert(EspNativeGameplayPassword_handleTap(75,50)==2 && count==4);
    assert(EspNativeGameplayPassword_handleTap(140,110)==3 && !opened && count==5);
    assert(password.completion.correct && password.completion.close.resumeRequested);
    assert(heard[0].resourceId==5060 && heard[1].resourceId==5042 && !heard[1].flags);
    assert(heard[4].resourceId==5042 && heard[4].flags==4);
    assert(EspNativeGameplayPassword_handleTap(140,110)==0 && count==5);
    start();
    assert(EspNativeGameplayPassword_handleTap(140,110)==3 && count==6);
    assert(!password.completion.correct && !password.completion.close.resumeRequested);
    start(); EspNativeAudioIntent_setSoundEnabled(0);
    assert(EspNativeGameplayPassword_handleTap(12,50)==2 && opened);
    assert(EspNativeGameplayPassword_handleTap(140,110)==3 && !opened && count==6);
    start(); EspNativeAudioIntent_setSoundEnabled(1); flash=0;
    assert(EspNativeGameplayPassword_handleTap(12,50)==2 && opened && count==6);
    flash=1; paints=0;
    assert(EspNativeGameplayPassword_handleTap(75,50)==0 && count==6);
    assert(EspNativeAudioIntent_count()==6);
    puts("[CYD-KEYPAD] PASS real taps + audio FIFO, VALID, DEL, mute, full, ignored, failed paint");
    return 0;
}
'''
with tempfile.TemporaryDirectory(prefix="cyd-keys-") as directory:
    src = Path(directory) / "keys.c"
    exe = Path(directory) / "keys"
    src.write_text(key_fixture + tap + key_checks, encoding="utf-8")
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                    "-I", str(SRC), str(src), str(SRC / "esp_native_audio_intent.c"),
                    "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
