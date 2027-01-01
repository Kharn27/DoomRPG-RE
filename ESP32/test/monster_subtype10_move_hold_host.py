#!/usr/bin/env python3
"""Actual MOVE lease bodies + actual joint activation owners; controlled leaves."""
from pathlib import Path
import hashlib
import subprocess
import tempfile
from monster_subtype10_fresh_admission_host import extract

OLD_STRUCT = "    uint8_t active;\n    uint8_t reserved[2];\n} MoveEventTransaction;"
NEW_STRUCT = "    uint8_t active;\n    /* 0=historical, 1=await frame, 2=ready, 3=failed/duplicate. */\n    uint8_t activationFrameHold;\n    uint8_t reserved;\n} MoveEventTransaction;"
OLD_FRAME = "void EspNativeGameplayMoveEvents_onFrameResult(int renderOk) {\n    if (!transaction.active) return;\n"
NEW_FRAME = "void EspNativeGameplayMoveEvents_onFrameResult(int renderOk) {\n    if (!transaction.active) return;\n    if (transaction.activationFrameHold != 0U) {\n        /* Outer activation transaction still owns the rollback lease.\n         * A second notification is a contract error, not another commit. */\n        transaction.activationFrameHold =\n            (uint8_t)(transaction.activationFrameHold == 1U && renderOk ? 2U : 3U);\n        return;\n    }\n"
NEW_BODY = "/* No new journal: retain the existing one, or an empty lease when MOVE\n * had no event effects. The outer caller owns the actual dispatch result. */\nint EspNativeGameplayMoveEvents_holdActivationFrame(\n    const EspNativeGameplayMoveResult* move) {\n    if (!move || !move->sequence || move->prepared != 1U ||\n        move->committed != 1U || move->rolledBack != 0U ||\n        transaction.activationFrameHold != 0U) return 0;\n    if (transaction.active) {\n        if (transaction.active != 1U || transaction.sequence != move->sequence ||\n            transaction.worldRendered || transaction.dialogPending ||\n            transaction.messagePending) return 0;\n    } else {\n        if (showBatchOwner.active || mixedBatchOwner.active) return 0;\n        memset(&transaction, 0, sizeof(transaction));\n        transaction.sequence = move->sequence;\n        transaction.active = 1U;\n    }\n    transaction.activationFrameHold = 1U;\n    return 1;\n}\n\nint EspNativeGameplayMoveEvents_commitActivationFrame(\n    const EspNativeGameplayMoveResult* move,\n    EspNativeGameplayMoveActivationPublish publish, void* context) {\n    if (!move || !publish || !move->sequence || move->prepared != 1U ||\n        move->committed != 1U || move->rolledBack != 0U ||\n        transaction.active != 1U || transaction.sequence != move->sequence ||\n        transaction.activationFrameHold != 2U || transaction.worldRendered ||\n        transaction.dialogPending || transaction.messagePending) return 0;\n    /* Serialized, non-reentrant publisher: joint activation commit is the\n     * final fallible operation. Refusal leaves this journal rollbackable.\n     * On success the existing void frame close releases effects and cues. */\n    if (!publish(context)) return 0;\n    transaction.activationFrameHold = 0U;\n    EspNativeGameplayMoveEvents_onFrameResult(1);\n    return 1;\n}\n\n"
BASE_BLOB = "36d2773d9db2d3d298c60a3771a8c79fcb400c49"

def restore_pre_subtype10_move_hold(data: bytes) -> bytes:
    # Reverse exact HD admission additions before the frozen Classic MOVE oracle.
    for new, old in (
        (b'    }\n    return 1;\n}\n\n#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME\n/* P86c: eligibility is not mutation. A single validated regular door\n * command which is locked/already at target is a native semantic no-op.\n * Keep the ordinary dispatcher responsible for actual EXIT/ENTER execution.\n * No batch, active animation, script mutation or presentation is admitted. */\nstatic int hdPhaseQuiet(uint16_t tile,uint32_t flags) {\n    EspMapEventRef ref={0};\n    EspMapEventDescriptor descriptor;\n    EspMapEventFilterPlan plan;\n    EspMapLineDoorResult door={0};\n    EspMapLineDoorStatus doorStatus=ESP_MAP_LINE_DOOR_INVALID;\n    uint8_t state,eligible=0U;\n    if(tile>=1024U||!EspMapRuntime_isLoaded()||!EspMapScriptState_isReady()||\n       !EspMapLineState_isReady())return 0;\n    if(!EspMapEvents_findByTile(tile,&ref))return 1;\n    if(!EspMapEvents_describe(&ref,&descriptor)||\n       !EspMapScriptState_getEventState(descriptor.eventIndex,&state)||\n       !EspMapEventFilter_prepare(&descriptor,state,0U,flags,0U,&plan))return 0;\n    for(uint32_t offset=0U;offset<descriptor.commandCount;++offset){\n        const uint32_t global=(uint32_t)descriptor.firstCommandIndex+offset;\n        uint8_t removed;\n        EspMapEventCommandFilterResult filtered;\n        if(global>UINT16_MAX||!EspMapScriptState_isCommandRemoved(global,&removed)||\n           !EspMapEventFilter_evaluate(&descriptor,&plan,offset,removed,&filtered))return 0;\n        if(filtered.decision!=ESP_MAP_EVENT_COMMAND_ELIGIBLE)continue;\n        /* inspectPhase handles only a single regular door without a batch\n         * journal. Even a second seemingly quiet command must be deferred. */\n        if(eligible++==0U&&(filtered.codeId==ESP_MAP_OPCODE_OPENLINE||\n                            filtered.codeId==ESP_MAP_OPCODE_CLOSELINE)){\n            doorStatus=EspMapLineState_previewDoorCommand(&descriptor,offset,&door);\n            if((doorStatus==ESP_MAP_LINE_DOOR_LOCKED||\n                doorStatus==ESP_MAP_LINE_DOOR_ALREADY_TARGET)&&\n               door.codeId==filtered.codeId&&door.globalCommandIndex==global&&\n               door.openBefore==door.openAfter&&!door.mutated&&!door.effectFlags&&\n               !door.removeCommandIfHandled)continue;\n        }\n        printf("[RES60P86] EVENT-DEFER tile=%u event=%u opcode=%u flags=%08lx doorStatus=%u eligible=%u\\n",\n            tile,descriptor.eventIndex,filtered.codeId,(unsigned long)flags,\n            (unsigned)doorStatus,eligible);\n        return 0;\n    }\n    if(eligible)\n        printf("[RES60P86] EVENT-NOOP tile=%u event=%u opcode=%u line=%u open=%u locked=%u status=%s mutation=no\\n",\n            tile,descriptor.eventIndex,door.codeId,door.lineIndex,door.openBefore,door.locked,\n            doorStatus==ESP_MAP_LINE_DOOR_LOCKED?"LOCKED":"ALREADY_TARGET");\n    return 1;\n}\nint EspNativeGameplayMoveEvents_hdQuietStep(\n    const EspNativeGameplayMoveResult* move,const EspPlayerViewState* after) {\n    uint32_t exitFlags,enterFlags;\n    return !transaction.active&&!showBatchOwner.active&&!mixedBatchOwner.active&&\n       move&&move->prepared&&!move->committed&&\n       movementFlags(move,after,&exitFlags,&enterFlags)&&\n       hdPhaseQuiet(move->sourceTile,exitFlags)&&hdPhaseQuiet(move->destTile,enterFlags);\n}\n#endif\n', b'    }\n    return 1;\n}\n'),
    ):
        assert data.count(new)==1, "RES60 MOVE history drift"
        data=data.replace(new,old,1)
    # Exact inverse of the later pure admission append.
    plain = "\n/* Read-only admission: no event record at either endpoint, even filtered.\n * Unlike inspectPhase this cannot initialize or replay speculative owners. */\nint EspNativeGameplayMoveEvents_plainAdmission(\n    const EspNativeGameplayMoveResult* move) {\n    const EspMapRuntimeView* runtime = EspMapRuntime_view();\n    if (!move || !move->sequence || move->prepared != 1U ||\n        move->committed || move->rolledBack ||\n        move->sourceTile >= ESP_MAP_EVENT_TILE_COUNT ||\n        move->destTile >= ESP_MAP_EVENT_TILE_COUNT ||\n        move->sourceTile == move->destTile ||\n        transaction.active || transaction.activationFrameHold ||\n        showBatchOwner.active || showBatchOwner.previewValid ||\n        mixedBatchOwner.active || mixedBatchOwner.previewValid ||\n        !runtime || !EspMapRuntime_isLoaded() ||\n        !EspMapScriptState_isReady() || !EspMapLineState_isReady() ||\n        !EspNativeGameplayStatusMessage_isReady() ||\n        runtime->eventCount > UINT16_MAX ||\n        runtime->eventBytes != runtime->eventCount * ESP_MAP_EVENT_RECORD_BYTES ||\n        (runtime->eventCount && !runtime->events)) return 0;\n    /* A failed immutable read is not proof of absence. */\n    for (uint32_t i = 0U; i < runtime->eventCount; ++i) {\n        uint32_t value;\n        if (!EspMapRuntime_getEvent(i, &value)) return 0;\n        const uint32_t tile = value & ESP_MAP_EVENT_TILE_MASK;\n        if (tile == move->sourceTile || tile == move->destTile) return 0;\n    }\n    return 1;\n}\n".encode()
    assert data.count(plain) == 1, "plain admission inverse drift"
    data = data.replace(plain, b"", 1)
    for old, new in ((OLD_STRUCT, NEW_STRUCT), (OLD_FRAME, NEW_FRAME), ("", NEW_BODY)):
        old, new = old.encode(), new.encode()
        assert data.count(new) == 1, "C2b3b1 exact delta drift"
        data = data.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == BASE_BLOB
    return data

STUBS = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_state.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_move_events.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_world.h"
static EspMapRuntimeView runtime;
static uint8_t tileImage[ESP_MAP_STATE_BYTES];
static uint8_t* stateTiles;
static EspMapStateView stateView;
static unsigned uncoverCalls;
static uint16_t uncoverMutated;
static int requireUncoveredBeforeCue;
int EspNativeGameplayAutomap_uncoverAt(int32_t, int32_t, uint16_t*);
static EspNativeGameplayMonsterRecord record;
static EspNativeGameplayMonsterPositionRecord position;
static EspNativeGameplayMonsterView monsters;
static EspNativeGameplayMonsterPositionView positions;
static EspNativeSubtype10DeathOrigins origins;
static EspNativeMonsterActivationCapture capture;
static unsigned cueCalls,releaseCalls,rollbackCalls,publishCalls,allow;
static struct { uint8_t active, count; uint16_t eventIndex; } showBatchOwner,mixedBatchOwner;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void){return NULL;}
int EspNativeGameplayDestructibleTurn_flush(void){assert(0);return 0;}
"""
LEAVES = r"""
static MoveEventTransaction transaction;
static void publishCommittedMoveDoorSounds(void){
    assert(EspNativeGameplayMonsterActivation_count()==1U || !publishCalls);
    if(requireUncoveredBeforeCue)assert(uncoverMutated==9U &&
        (tileImage[33U]&ESP_MAP_TILE_VISITED));
    ++cueCalls;
}
static void releaseShowBatchOwnerForTransaction(const char* reason){
    assert(!strcmp(reason,"frame-commit"));++releaseCalls;
}
int EspNativeGameplayMoveEvents_rollbackPhase(const EspNativeGameplayMoveEventResult* result){
    assert(result==&transaction.enterResult || result==&transaction.exitResult);
    ++rollbackCalls;return 1;
}
EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackMoveBase(
    const EspPlayerViewState* after,const EspPlayerViewState* before,
    EspNativeGameplayMoveResult* move){
    assert(after&&before&&move->committed==1U);
    move->committed=0U;move->rolledBack=1U;
    return ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK;
}
"""
CHECKS = r"""
static int publish(void* context){
    assert(context==&capture&&transaction.active&&transaction.activationFrameHold==2U);
    ++publishCalls;
    if(!allow)return 0;
    return EspNativeGameplayMonsterActivation_commitCapture(&capture,capture.ticket,
        &monsters,&positions,&origins);
}
static int publishWithUncover(void* context){
    return EspMapState_commitUncoverAt(64,64,publish,context,&uncoverMutated);
}
static void resetTiles(unsigned pattern){
    for(unsigned i=0;i<ESP_MAP_STATE_BYTES;++i){
        tileImage[i]=(uint8_t)((i*13U+pattern)&15U);
        if(pattern==0U)tileImage[i]=0U;
        if(pattern==2U && i%5U==0U)tileImage[i]|=ESP_MAP_TILE_VISITED;
        if(pattern==3U)tileImage[i]|=ESP_MAP_TILE_VISITED;
    }
    memset(&stateView,0,sizeof stateView);
    stateTiles=tileImage;
    stateView.tileFlags=stateTiles;
    stateView.tileCount=ESP_MAP_STATE_TILE_COUNT;
    stateView.stateFNV1a=fnv1a32(stateTiles,ESP_MAP_STATE_BYTES);
    uncoverCalls=0U;uncoverMutated=0U;
}
static int acceptUncover(void* context){
    assert(context==&uncoverCalls);++uncoverCalls;return 1;
}
static int refuseUncover(void* context){
    assert(context==&uncoverCalls);++uncoverCalls;return 0;
}
static void checkUncover(void){
    uint8_t expected[ESP_MAP_STATE_BYTES],before[ESP_MAP_STATE_BYTES];
    uint16_t historical,actual;
    /* Compare the real historical native function over every cell, including
     * boundary row/column 31, secret patterns and an already-visited center. */
    for(unsigned pattern=0;pattern<4U;++pattern){
        for(int y=0;y<32;++y)for(int x=0;x<32;++x){
            resetTiles(pattern);
            assert(EspNativeGameplayAutomap_uncoverAt(x*64,y*64,&historical));
            memcpy(expected,tileImage,sizeof expected);
            uint32_t fnv=stateView.stateFNV1a;
            resetTiles(pattern);
            assert(EspMapState_commitUncoverAt(x*64,y*64,acceptUncover,
                                               &uncoverCalls,&actual));
            assert(uncoverCalls==1U&&actual==historical&&
                stateView.stateFNV1a==fnv&&!memcmp(expected,tileImage,sizeof expected));
        }
    }
    resetTiles(1U);memcpy(before,tileImage,sizeof before);
    EspMapStateView view=stateView;
    assert(!EspMapState_commitUncoverAt(64,64,refuseUncover,&uncoverCalls,&actual));
    assert(actual==0U&&uncoverCalls==1U&&!memcmp(&view,&stateView,sizeof view)&&
        !memcmp(before,tileImage,sizeof before));
    assert(!EspMapState_commitUncoverAt(-1,64,acceptUncover,&uncoverCalls,&actual));
    assert(!EspMapState_commitUncoverAt(64,2048,acceptUncover,&uncoverCalls,&actual));
    assert(!EspMapState_commitUncoverAt(64,64,NULL,&uncoverCalls,&actual));
    stateTiles=NULL;
    assert(!EspMapState_commitUncoverAt(64,64,acceptUncover,&uncoverCalls,&actual));
    assert(actual==0U&&uncoverCalls==1U&&!memcmp(&view,&stateView,sizeof view)&&
        !memcmp(before,tileImage,sizeof before));
    stateTiles=tileImage;
}
static EspNativeGameplayMoveResult seed(unsigned effect){
    memset(&transaction,0,sizeof transaction);
    memset(&showBatchOwner,0,sizeof showBatchOwner);
    memset(&mixedBatchOwner,0,sizeof mixedBatchOwner);
    cueCalls=releaseCalls=rollbackCalls=publishCalls=0U;allow=1U;
    requireUncoveredBeforeCue=0;
    EspNativeGameplayMonsterActivation_reset();
    runtime.arenaFNV1a=123U;runtime.mapSpriteCount=1024U;
    record.spriteIndex=7U;record.alive=1U;record.subtype=10U;
    position.spriteIndex=7U;position.worldX=position.worldY=32U;
    monsters.records=&record;monsters.count=1U;monsters.sourceArenaFNV1a=123U;
    positions.records=&position;positions.count=1U;positions.active=1U;
    positions.sourceArenaFNV1a=123U;
    assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,&monsters,&positions,&origins));
    if(effect){
        transaction.active=1U;transaction.sequence=5U;
        transaction.exitRollback=transaction.enterRollback=1U;
    }
    EspNativeGameplayMoveResult move={0};
    move.sequence=5U;move.prepared=move.committed=1U;
    return move;
}
static void observe(void){
    assert(EspNativeGameplayMonsterActivation_beginCapture(123U,&capture));
    assert(EspNativeGameplayMonsterActivation_observeVisible(7U,10U,0U));
}
static void cleanup(void){assert(EspNativeSubtype10World_retire(123U));}
int main(void){
    for(unsigned effect=0;effect<2;++effect){
        EspNativeGameplayMoveResult move=seed(effect);
        observe();assert(EspNativeGameplayMoveEvents_holdActivationFrame(&move));
        assert(!EspNativeGameplayMoveEvents_holdActivationFrame(&move));
        assert(!EspNativeGameplayMoveEvents_commitActivationFrame(&move,publish,&capture));
        EspNativeGameplayMoveEvents_onFrameResult(1);
        assert(transaction.active&&transaction.activationFrameHold==2U&&!cueCalls&&!releaseCalls);
        assert(!EspNativeGameplayMonsterActivation_count());
        allow=0U;MoveEventTransaction image=transaction;
        assert(!EspNativeGameplayMoveEvents_commitActivationFrame(&move,publish,&capture));
        assert(!memcmp(&image,&transaction,sizeof image)&&!cueCalls&&!releaseCalls);
        allow=1U;
        assert(EspNativeGameplayMoveEvents_commitActivationFrame(&move,publish,&capture));
        assert(!transaction.active&&cueCalls==1U&&releaseCalls==1U&&publishCalls==2U);
        assert(EspNativeSubtype10World_view(123U)->lifecycle.activeCount==1U);
        assert(!EspNativeGameplayMoveEvents_commitActivationFrame(&move,publish,&capture));
        cleanup();
    }
    for(unsigned duplicate=0;duplicate<2;++duplicate){
        EspNativeGameplayMoveResult move=seed(1U);observe();
        assert(EspNativeGameplayMoveEvents_holdActivationFrame(&move));
        EspNativeGameplayMoveEvents_onFrameResult(duplicate!=0U);
        if(duplicate)EspNativeGameplayMoveEvents_onFrameResult(1);
        assert(transaction.activationFrameHold==3U);
        assert(!EspNativeGameplayMoveEvents_commitActivationFrame(&move,publish,&capture));
        assert(!publishCalls&&!cueCalls&&!releaseCalls);
        assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,capture.ticket));
        EspPlayerViewState before={0},after={0};
        assert(EspNativeGameplayDispatch_rollbackMove(&after,&before,&move)==ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK);
        assert(!transaction.active&&rollbackCalls==2U&&!EspNativeGameplayMonsterActivation_count());
        cleanup();
    }
    for(unsigned kind=0;kind<5;++kind){
        EspNativeGameplayMoveResult move=seed(kind!=4U);
        if(kind==0U)transaction.dialogPending=1U;
        if(kind==1U)transaction.messagePending=1U;
        if(kind==2U)transaction.sequence=6U;
        if(kind==3U)transaction.worldRendered=1U;
        if(kind==4U)showBatchOwner.active=1U;
        MoveEventTransaction image=transaction;
        assert(!EspNativeGameplayMoveEvents_holdActivationFrame(&move));
        assert(!memcmp(&image,&transaction,sizeof image)&&!publishCalls&&!cueCalls);
        cleanup();
    }
    (void)seed(1U);
    EspNativeGameplayMoveEvents_onFrameResult(1);
    assert(!transaction.active&&cueCalls==1U&&releaseCalls==1U);
    cleanup();
    puts("[SUBTYPE10-B5MC2B3B1-MOVE-HOLD] PASS joint=2 rollback=2 refused=5 historical=1 provider=INVALID");
    checkUncover();
    /* Real MOVE hold -> real MapState commit leaf -> real joint gate/world
     * publisher. Controlled renderer/effect leaves, no production caller. */
    for(unsigned rollback=0;rollback<2U;++rollback){
        EspNativeGameplayMoveResult move=seed(1U);
        resetTiles(0U);observe();
        assert(EspNativeGameplayMoveEvents_holdActivationFrame(&move));
        EspNativeGameplayMoveEvents_onFrameResult(1);
        EspMapStateView view=stateView;
        MoveEventTransaction image=transaction;
        EspNativeSubtype10World world=*EspNativeSubtype10World_view(123U);
        allow=0U;
        assert(!EspNativeGameplayMoveEvents_commitActivationFrame(&move,publishWithUncover,&capture));
        assert(!memcmp(&view,&stateView,sizeof view)&&!uncoverMutated&&
            !memcmp(&image,&transaction,sizeof image)&&!cueCalls&&!releaseCalls&&
            !EspNativeGameplayMonsterActivation_count()&&
            !memcmp(&world,EspNativeSubtype10World_view(123U),sizeof world));
        for(unsigned i=0;i<ESP_MAP_STATE_BYTES;++i)assert(!tileImage[i]);
        if(rollback){
            assert(EspNativeGameplayMonsterActivation_abortCapture(&capture,capture.ticket));
            EspPlayerViewState before={0},after={0};
            assert(EspNativeGameplayDispatch_rollbackMove(&after,&before,&move)==ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK);
            assert(!transaction.active&&rollbackCalls==2U&&!cueCalls&&
                !memcmp(&view,&stateView,sizeof view));
        }else{
            allow=1U;requireUncoveredBeforeCue=1;
            assert(EspNativeGameplayMoveEvents_commitActivationFrame(&move,publishWithUncover,&capture));
            assert(!transaction.active&&cueCalls==1U&&releaseCalls==1U&&
                uncoverMutated==9U&&EspNativeGameplayMonsterActivation_count()==1U&&
                EspNativeSubtype10World_view(123U)->lifecycle.activeCount==1U);
            assert(stateView.stateFNV1a==fnv1a32(tileImage,ESP_MAP_STATE_BYTES));
        }
        cleanup();
    }
    puts("[SUBTYPE10-B5MC2B3B2A-UNCOVER] PASS historical=4096 refused=5 joint=1 rollback=1 provider=INVALID");
    return 0;
}
"""

def run_move_hold(src: Path, include: Path) -> None:
    raw = (src / "esp_native_gameplay_move_events.c").read_bytes()
    restore_pre_subtype10_move_hold(raw)
    source = raw.decode()
    begin = source.index("typedef struct MoveEventTransaction_s {")
    end = source.index("} MoveEventTransaction;", begin) + len("} MoveEventTransaction;")
    bodies = [
        extract(source, "static int rollbackTransaction("),
        extract(source, "void EspNativeGameplayMoveEvents_onFrameResult("),
        extract(source, "int EspNativeGameplayMoveEvents_holdActivationFrame("),
        extract(source, "int EspNativeGameplayMoveEvents_commitActivationFrame("),
        extract(source, "EspNativeGameplayDispatchStatus EspNativeGameplayDispatch_rollbackMove("),
    ]
    map_source = (src / "esp_map_state.c").read_text()
    automap_source = (src / "esp_native_gameplay_automap.c").read_text()
    bodies += [extract(map_source, signature) for signature in (
        "static uint32_t fnv1a32(",
        "int EspMapState_isReady(",
        "int EspMapState_getTileFlags(",
        "int EspMapState_setVisited(",
        "int EspMapState_commitUncoverAt(",
    )]
    bodies += [extract(automap_source, "int EspNativeGameplayAutomap_uncoverAt(")]
    with tempfile.TemporaryDirectory(prefix="subtype10-move-hold-") as directory:
        path = Path(directory)
        probe, exe = path / "probe.c", path / "probe"
        probe.write_text(STUBS + "\n" + source[begin:end] + "\n" + LEAVES + "\n" +
                         "\n\n".join(bodies) + "\n" + CHECKS)
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(include), str(probe),
                        str(src / "esp_native_subtype10_world.c"),
                        str(src / "esp_native_gameplay_monster_activation_gate.c"),
                        "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
