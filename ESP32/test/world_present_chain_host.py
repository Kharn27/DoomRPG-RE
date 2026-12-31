"""Actual live coordinator with controlled presentation owners and transport."""
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
src = (root / "src/esp_native_gameplay_gib_fx.c").read_text()
start = src.index("int EspNativeGameplayGibFx_presentFreshWorldCandidate(uint32_t nowMs) {")
body = src[src.index("static int existingFxOnly("):src.index("\n#endif", start)]
pre = r'''
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include "esp_world_scanout_receipt.h"
typedef struct { int value; } EspNativeGameplayActionPaintCandidate;
typedef struct { int value; } EspNativeGameplayHitPaintCandidate;
typedef struct { int value; } EspNativeGameplayGibRepaintCandidate;
typedef struct { int value; } EspPickupMiniFreshCandidate;
static int reject, fail, attempt, calls[64], n, commits, full;
static int record(int id) { calls[n++] = id; return fail != id; }
static int EspNativeGameplayPresentGate_canPresentUnsuppressed(void) { return reject != 1; }
static int Esp32PlatformVideo_canPresentWorldCandidateBase(void) { return reject != 2; }
static int EspNativeResidentGameplay_pickupWorldPresent(void) { return reject != 3; }
static int EspNativeGameplayHub_isActive(void) { return reject == 4; }
static int EspNativeResidentGameplay_isAutomapActive(void) { return reject == 5; }
static int EspNativeGameplayControls_isActive(void) { return reject == 6; }
static int EspNativeGameplayEventChain_isWaiting(void) { return reject == 7; }
static int EspNativePlayerPainVisual_isActive(uint32_t now) { (void)now; return reject == 8; }
static int EspPickupMini_moveFrameQuiet(void) { return reject != 9; }
#include "esp_native_gameplay_monster_state.h"
#define GIBFX_MAX_SPRITES 1024U
static EspNativeGameplayMonsterRecord recordValue;
static EspNativeGameplayMonsterView view;
static struct { uint32_t sourceArenaFNV1a, clearAtMs; int active; } gibFxOwner;
static struct { int active; } hitFxOwner;
static int seenValue;
static int seen(uint16_t sprite) { assert(sprite==recordValue.spriteIndex); return seenValue; }
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {
    return reject==10 ? NULL : &view;
}
static const EspNativeGameplayMonsterView* hitPaintView(void) { return &view; }
static int gibRepaintAdmitted(void) { return 1; }
static int EspNativeGameplayActionEngine_preparePaintCandidate(EspNativeGameplayActionPaintCandidate* c) {
    (void)c; return reject != 11;
}
#define PAINT(name, type, id) static int name(uint32_t now,type* c) { (void)now; (void)c; return record(id); }
#define CHECK(name, type, id) static int name(const type* c) { (void)c; return record(id+(attempt?10:0)); }
#define COMMIT(name, type, id) static int name(type* c, Esp32PlatformVideoWorldReceipt r) { (void)c; assert(full && r==ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED); ++commits; return record(id); }
PAINT(EspNativeGameplayHitFeedback_paintCandidate, EspNativeGameplayHitPaintCandidate, 1)
PAINT(EspNativeGameplayGibFx_paintRepaintCandidate, EspNativeGameplayGibRepaintCandidate, 2)
static int EspNativeGameplayActionEngine_paintCandidate(EspNativeGameplayActionPaintCandidate* c) { (void)c; return record(3); }
static int EspPickupMini_prepareFreshCandidate(uint32_t now, void* art, void* underlay, EspPickupMiniFreshCandidate* c) {
    (void)now; (void)c; assert(!art&&!underlay); return record(4);
}
CHECK(EspNativeGameplayHitFeedback_canCommitPaintCandidate, EspNativeGameplayHitPaintCandidate, 5)
CHECK(EspNativeGameplayGibFx_canCommitRepaintCandidate, EspNativeGameplayGibRepaintCandidate, 6)
CHECK(EspNativeGameplayActionEngine_canCommitPaintCandidate, EspNativeGameplayActionPaintCandidate, 7)
CHECK(EspPickupMini_canCommitFreshCandidate, EspPickupMiniFreshCandidate, 8)
static Esp32PlatformVideoWorldReceipt Esp32PlatformVideo_presentWorldCandidateBase(void) {
    ++attempt; full=record(9); return full?ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED:ESP_WORLD_SCANOUT_INDETERMINATE;
}
static uint32_t DoomRPG_GetUpTimeMS(void) { return 200; }
COMMIT(EspNativeGameplayHitFeedback_commitPaintCandidate, EspNativeGameplayHitPaintCandidate, 20)
COMMIT(EspNativeGameplayGibFx_commitRepaintCandidate, EspNativeGameplayGibRepaintCandidate, 21)
static int EspNativeGameplayActionEngine_commitPaintCandidate(EspNativeGameplayActionPaintCandidate* c, Esp32PlatformVideoWorldReceipt r, uint32_t now) {
    (void)c; assert(full && r==ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED && now==200); ++commits; return record(22);
}
static int EspPickupMini_commitFreshCandidate(EspPickupMiniFreshCandidate* c, Esp32PlatformVideoWorldReceipt r, uint32_t now) {
    (void)c; assert(full && r==ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED && now==200); ++commits; return record(23);
}
'''
main = r'''
int main(void) {
    recordValue.alive=1;
    recordValue.spriteIndex=42;
    view.records=&recordValue;
    view.count=1;
    view.sourceArenaFNV1a=gibFxOwner.sourceArenaFNV1a=42;
    gibFxOwner.active=hitFxOwner.active=1;
    gibFxOwner.clearAtMs=350;
    int h,g;
    assert(existingFxOnly(100,&h,&g) && h && g);
    recordValue.alive=0;
    assert(!existingFxOnly(100,&h,&g));
    seenValue=1;
    assert(existingFxOnly(100,&h,&g));
    recordValue.alive=1;
    assert(!existingFxOnly(100,&h,&g));
    seenValue=0;
    assert(existingFxOnly(350,&h,&g) && h && !g);
    for (reject=1; reject<=11; ++reject) {
        assert(EspNativeGameplayGibFx_presentFreshWorldCandidate(100)==0);
        assert(n==0 && attempt==0 && commits==0);
    }
    reject=0;
    for (fail=1; fail<=18; ++fail) {
        if (fail>=10 && fail<=14) continue;
        n=attempt=commits=full=0;
        assert(EspNativeGameplayGibFx_presentFreshWorldCandidate(100)==-1);
        assert(commits==0);
        assert(attempt==(fail>=9));
    }
    fail=n=attempt=commits=full=0;
    assert(EspNativeGameplayGibFx_presentFreshWorldCandidate(100)==1);
    const int expected[]={1,2,3,4,5,6,7,8,9,15,16,17,18,20,21,22,23};
    assert(n==(int)(sizeof(expected)/sizeof(*expected)) && attempt==1 && commits==4);
    for(int i=0;i<n;++i) assert(calls[i]==expected[i]);
    puts("WORLD presentation chain PASS: admission, raster, pre/post transfer validation, publication");
}
'''
with tempfile.TemporaryDirectory() as d:
    p = Path(d) / "chain.c"
    exe = Path(d) / "chain"
    p.write_text(pre + body + main)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    "-I", str(root / "include"), str(p), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

# A resident SELECT may reconfigure the session inside the service call.
source = (root / "src/esp_native_gameplay_player_resources.c").read_text()
start = source.index("void EspNativeGameplayPlayerResources_sessionService(")
service = source[start:source.index("\n}", start) + 2]
session_source = (root / "src/esp_native_gameplay_session.c").read_text()
active_start = session_source.index("int EspNativeGameplaySession_isActive(void) {")
active_body = session_source[active_start:session_source.index("\n}", active_start) + 2]
active_stage = next(line for line in session_source.splitlines()
                    if line.startswith("#define SESSION_STAGE_ACTIVE "))
fixture = r'''
#include <assert.h>
#include <stdio.h>
#define DOOMRPG_LOG_LEVEL 1
#define DOOMRPG_LOG_DEBUG 2
struct DoomRPG_s { int unused; };
static struct { struct { unsigned fatal; } view; } resources;
static struct { unsigned stage, failed; } sessionState;
static unsigned nextStage, nextFailed, nextResident = 1;
static int resident, afterMoveActive = 1, fatalAfterMove;
static unsigned afterMoveStage;
static int ticks, moves, actions, corpus, ok = 1;
static void EspNativeGameplaySession_service(struct DoomRPG_s *d) {
    assert(d); ++ticks;
    sessionState.stage = nextStage;
    sessionState.failed = nextFailed;
    resident = nextResident;
}
static int EspNativeResidentGameplay_isActive(void) { return resident; }
static int EspNativeTransitionPresentation_isLoadingActive(void) { return sessionState.stage != SESSION_STAGE_ACTIVE; }
static void logCorpus(void) { ++corpus; }
static void servicePendingMove(struct DoomRPG_s *d) {
    assert(d); ++moves;
    if (!afterMoveActive) sessionState.stage = afterMoveStage;
    if (fatalAfterMove) resources.view.fatal = 1U;
}
static int EspNativeGameplayMonsterCombat_actionService(struct DoomRPG_s *d) {
    assert(d); ++actions; return ok;
}
'''
checks = r'''
int main(void) {
    struct DoomRPG_s d = {0};
    EspNativeGameplayPlayerResources_sessionService(&d); /* active -> FIRST_FRAME */
    EspNativeGameplayPlayerResources_sessionService(&d); /* still loading */
    assert(ticks == 2 && !moves && !actions && !corpus && !resources.view.fatal);
    nextStage = SESSION_STAGE_ACTIVE;
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(ticks == 3 && moves == 1 && actions == 1 && corpus == 1);
    /* A committed MOVE can replace the session after the first active check. */
    afterMoveActive = 0; afterMoveStage = 1;
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(ticks == 4 && moves == 2 && actions == 1 && corpus == 2);
    afterMoveActive = 1;
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(ticks == 5 && moves == 3 && actions == 2 && corpus == 3);
    /* A fatal pending MOVE must not run a stale action either. */
    fatalAfterMove = 1;
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(resources.view.fatal && ticks == 6 && moves == 4 && actions == 2);
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(ticks == 6 && actions == 2);
    /* Ordinary action failure still closes the owner with no retry. */
    resources.view.fatal = 0U;
    fatalAfterMove = 0;
    ok = 0;
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(resources.view.fatal && ticks == 7 && moves == 5 && actions == 3);
    EspNativeGameplayPlayerResources_sessionService(&d);
    assert(ticks == 7 && actions == 3);
    /* Same resident arena can be replaced repeatedly. The stage (and failure
     * status) governs readiness even when the resident owner reports active.
     * Exercise every pre-ACTIVE stage on two successive reloads. */
    resources.view.fatal = 0;
    ok = 1;
    for (unsigned reload = 0; reload < 2; ++reload) {
        const int before = actions, beforeMoves = moves, beforeCorpus = corpus;
        for (nextStage = 0; nextStage < SESSION_STAGE_ACTIVE; ++nextStage) {
            EspNativeGameplayPlayerResources_sessionService(&d);
            assert(actions == before && moves == beforeMoves && corpus == beforeCorpus);
            assert(!resources.view.fatal);
        }
        nextFailed = 1;
        EspNativeGameplayPlayerResources_sessionService(&d);
        assert(actions == before && moves == beforeMoves && corpus == beforeCorpus);
        nextFailed = 0;
        nextResident = 0;
        EspNativeGameplayPlayerResources_sessionService(&d);
        assert(actions == before && moves == beforeMoves && corpus == beforeCorpus);
        nextResident = 1;
        EspNativeGameplayPlayerResources_sessionService(&d);
        assert(actions == before + 1 && moves == beforeMoves + 1 && corpus == beforeCorpus + 1);
    }
    puts("HUB LOAD and MOVE outer dispatch PASS");
}
'''
with tempfile.TemporaryDirectory() as d:
    p = Path(d) / "resume.c"
    exe = Path(d) / "resume"
    p.write_text(active_stage + "\n" + fixture + active_body + "\n" + service + checks)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    str(p), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True, stdout=subprocess.PIPE)
    print("HUB LOAD and MOVE dispatch PASS: actual active predicate, all pre-active stages, failure, resident inactive, two reloads")


# The session may not advertise ACTIVE before the actual map history is
# admitted. Execute the preparation leaf with controlled owner responses.
prepare_start = session_source.index("static int prepareMonsterHistory(")
prepare = session_source[prepare_start:session_source.index("\n}", prepare_start) + 2]
gameplay_start = session_source.index("if (sessionState.stage == SESSION_STAGE_GAMEPLAY) {")
assert gameplay_start < session_source.index("if (!prepareMonsterHistory(doomRpg)) return;", gameplay_start) < session_source.index("sessionState.stage = SESSION_STAGE_ACTIVE;", gameplay_start)
prepare_fixture = r'''
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
typedef struct DoomRPG_s { int unused; } DoomRPG_t;
typedef struct { unsigned enemyCount; } EspMapSpriteTopologyView;
static EspMapSpriteTopologyView topo;
static struct { unsigned historyAdmitted, checkpointResume; } sessionState;
static int topologyPresent, topologyReady, ensureOk, admitOk;
static int ensureCalls, admitCalls, failCalls;
static const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) {
    return topologyPresent ? &topo : NULL;
}
static int EspMapSpriteTopology_isReady(void) { return topologyReady; }
static int EspNativeGameplayMonsterState_ensure(DoomRPG_t* d) {
    assert(d); ++ensureCalls; return ensureOk;
}
static void EspNativeGameplaySession_failMonsterHistory(void) { ++failCalls; }
static int EspNativeGameplaySession_admitMonsterHistory(void) {
    ++admitCalls;
    if (!admitOk) {
        EspNativeGameplaySession_failMonsterHistory();
        return 0;
    }
    sessionState.historyAdmitted = 1;
    return 1;
}
static void seed(unsigned count, unsigned checkpoint, unsigned admitted) {
    topo.enemyCount = count;
    sessionState.historyAdmitted = admitted;
    sessionState.checkpointResume = checkpoint;
    ensureCalls = admitCalls = failCalls = 0;
    topologyPresent = topologyReady = ensureOk = admitOk = 1;
}
'''
prepare_checks = r'''
int main(void) {
    DoomRPG_t d = {0};
    seed(50, 0, 0);
    assert(prepareMonsterHistory(&d));
    assert(ensureCalls == 1 && admitCalls == 1 && !failCalls);
    assert(prepareMonsterHistory(&d));
    assert(ensureCalls == 1 && admitCalls == 2 && !failCalls);

    seed(0, 0, 0);
    assert(prepareMonsterHistory(&d));
    assert(!ensureCalls && admitCalls == 1 && !failCalls);

    for (unsigned count = 0; count <= 50; count += 50) {
        seed(count, 1, 1);
        assert(prepareMonsterHistory(&d));
        assert(!ensureCalls && admitCalls == 1 && !failCalls);
        seed(count, 1, 0);
        assert(!prepareMonsterHistory(&d));
        assert(!ensureCalls && !admitCalls && failCalls == 1);
    }
    seed(50, 0, 0); topologyPresent = 0;
    assert(!prepareMonsterHistory(&d));
    assert(!ensureCalls && !admitCalls && failCalls == 1);
    seed(50, 0, 0); topologyReady = 0;
    assert(!prepareMonsterHistory(&d));
    assert(!ensureCalls && !admitCalls && failCalls == 1);
    seed(50, 0, 0); ensureOk = 0;
    assert(!prepareMonsterHistory(&d));
    assert(ensureCalls == 1 && !admitCalls && failCalls == 1);
    seed(50, 0, 0); admitOk = 0;
    assert(!prepareMonsterHistory(&d));
    assert(ensureCalls == 1 && admitCalls == 1 && failCalls == 1);
    seed(50, 1, 1); admitOk = 0;
    assert(!prepareMonsterHistory(&d));
    assert(!ensureCalls && admitCalls == 1 && failCalls == 1);
    puts("Session readiness PASS: fresh, empty, resumed, repeat, missing owners and failed admission");
}
'''
with tempfile.TemporaryDirectory() as d:
    p = Path(d) / "ready.c"
    exe = Path(d) / "ready"
    p.write_text(prepare_fixture + prepare + prepare_checks)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    str(p), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
