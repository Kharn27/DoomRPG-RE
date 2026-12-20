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
