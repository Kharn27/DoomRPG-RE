#!/usr/bin/env python3
"""B5m-b2: compile actual fresh admission / private read-only adapter bodies.

The real world TU is linked; session and private owners are controlled, and
existing reset/failure leaves are stubs. No full session or hardware emulation.
"""
from pathlib import Path
import subprocess
import tempfile

def extract(source, signature):
    assert source.count(signature) == 1, signature
    start = source.index(signature)
    left = source.index("{", start)
    depth = 0
    for i in range(left, len(source)):
        if source[i] == "{":
            depth += 1
        elif source[i] == "}":
            depth -= 1
            if depth == 0:
                return source[start:i + 1]
    raise AssertionError(signature)

STUBS = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_gameplay_session.h"
#include "esp_native_subtype10_world.h"
#define SESSION_STAGE_GAMEPLAY 10U
#define SESSION_STAGE_ACTIVE 11U
#define MONSTER_ACTIVATION_MAX_ORDER 64U
static struct {
    uint8_t configured, failed, stage, checkpointResume, historyAdmitted;
    uint8_t historyObservedCount, historyRejectedCount;
} sessionState;
typedef struct { uint32_t arenaFNV1a, mapSpriteCount; } EspMapRuntimeView;
typedef struct { uint32_t spriteCount, enemyCount; } EspMapSpriteTopologyView;
static EspMapRuntimeView runtime;
static EspMapSpriteTopologyView topology;
static struct {
    uint8_t active, activeOrderCount, selectionActive;
    uint32_t sourceArenaFNV1a, activatedCount;
    uint16_t activeOrder[MONSTER_ACTIVATION_MAX_ORDER];
} activationOwner;
static uint32_t soundRestoreBaseline;
static struct {
    struct { uint8_t active; uint32_t sourceArenaFNV1a; } view;
    struct { uint8_t active; } pending;
    EspNativeSubtype10DeathOrigins deathOrigins;
} combatOwner;
static uint8_t splashSequenceActive;
static EspNativeGameplayMonsterRecord records[3];
static EspNativeGameplayMonsterPositionRecord position[3];
static EspNativeGameplayMonsterView monsters;
static EspNativeGameplayMonsterPositionView positions;
static unsigned resetCalls, failCalls, positionCalls;
static int positionAvailable;
static const EspMapRuntimeView* EspMapRuntime_view(void) { return &runtime; }
static const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) { return &topology; }
static int EspMapRuntime_isLoaded(void) { return 1; }
static int EspMapSpriteTopology_isReady(void) { return 1; }
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {
    return monsters.count ? &monsters : NULL;
}
const EspNativeGameplayMonsterPositionView* EspNativeGameplayMonsterPosition_view(void) {
    ++positionCalls; return positionAvailable ? &positions : NULL;
}
int EspNativeGameplayMonsterPosition_borrow(uint32_t arena,
    const EspNativeGameplayMonsterPositionView** out) {
    ++positionCalls;
    if(!positionAvailable||arena!=positions.sourceArenaFNV1a)return 0;
    *out=&positions;return 1;
}
static void EspNativeResidentGameplay_reset(void) { ++resetCalls; }
static void failSession(const char* reason) {
    assert(!strcmp(reason,"subtype10 world admission") && resetCalls==1U);
    ++failCalls;
    const uint32_t arena=EspNativeSubtype10World_boundArena();
    if(arena)assert(EspNativeSubtype10World_retire(arena));
    sessionState.failed=1U;
}
"""
CHECKS = r"""
static void seed(unsigned count){
    assert(!EspNativeSubtype10World_boundArena());
    memset(&sessionState,0,sizeof sessionState);
    memset(&activationOwner,0,sizeof activationOwner);
    memset(&combatOwner,0,sizeof combatOwner);
    memset(records,0,sizeof records);memset(position,0,sizeof position);
    memset(&monsters,0,sizeof monsters);memset(&positions,0,sizeof positions);
    soundRestoreBaseline=splashSequenceActive=0U;
    resetCalls=failCalls=positionCalls=0U;positionAvailable=1;
    sessionState.configured=1U;sessionState.stage=SESSION_STAGE_GAMEPLAY;
    runtime.arenaFNV1a=123U;runtime.mapSpriteCount=topology.spriteCount=10U;
    topology.enemyCount=monsters.count=positions.count=count;
    monsters.sourceArenaFNV1a=positions.sourceArenaFNV1a=123U;
    monsters.records=records;positions.records=position;positions.active=1U;
    for(unsigned i=0;i<count;++i){
        records[i].spriteIndex=position[i].spriteIndex=(uint16_t)i;
        records[i].defTile=(uint16_t)i;records[i].alive=1U;
        position[i].tileIndex=(uint16_t)i;
        position[i].worldX=(uint16_t)(32U+i*64U);position[i].worldY=32U;
    }
}
static void prefix(void){
    activationOwner.active=1U;activationOwner.sourceArenaFNV1a=123U;
    activationOwner.activeOrderCount=2U;activationOwner.activatedCount=2U;
    activationOwner.activeOrder[0]=2U;activationOwner.activeOrder[1]=0U;
}
static void rejected(void){
    assert(!EspNativeGameplaySession_admitMonsterHistory());
    assert(sessionState.failed&&resetCalls==1U&&failCalls==1U);
    assert(!EspNativeSubtype10World_boundArena());
    assert(!EspNativeGameplaySession_admitMonsterHistory());
    assert(resetCalls==1U&&failCalls==1U);
}
int main(void){
    seed(0U);
    assert(EspNativeGameplaySession_admitMonsterHistory());
    const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(123U);
    assert(bound&&bound->lifecycle.orderKnown&&bound->lifecycle.drops.count==0U);
    assert(!positionCalls&&!resetCalls&&sessionState.historyAdmitted);
    assert(EspNativeSubtype10World_retire(123U));

    seed(3U);prefix();combatOwner.view.active=1U;combatOwner.view.sourceArenaFNV1a=123U;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    bound=EspNativeSubtype10World_view(123U);
    assert(bound&&bound->lifecycle.orderKnown&&bound->lifecycle.activeCount==2U);
    assert(bound->lifecycle.activeOrdinals[0]==2U&&bound->lifecycle.activeOrdinals[1]==0U);
    assert(bound->lifecycle.inactive.count==1U&&bound->lifecycle.inactive.sprites[0]==1U);
    const EspNativeSubtype10World image=*bound;
    positionAvailable=0;activationOwner.sourceArenaFNV1a=999U;
    sessionState.stage=SESSION_STAGE_ACTIVE;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(positionCalls==1U&&!memcmp(bound,&image,sizeof image));
    /* Explicit loss of an already admitted same-arena owner must not rebind. */
    assert(EspNativeSubtype10World_retire(123U));rejected();

    /* Actual running-session adapter: one append, no re-scan on idle,
     * defer while combat or position borrowing is unavailable. */
    seed(3U);prefix();combatOwner.view.active=1U;combatOwner.view.sourceArenaFNV1a=123U;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    sessionState.stage=SESSION_STAGE_ACTIVE;
    bound=EspNativeSubtype10World_view(123U);
    const EspNativeSubtype10World beforeSync=*bound;
    assert(sessionState.historyObservedCount==2U);
    activationOwner.activeOrderCount=activationOwner.activatedCount=3U;
    activationOwner.activeOrder[2]=1U;
    combatOwner.pending.active=1U;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(!memcmp(bound,&beforeSync,sizeof beforeSync)&&positionCalls==1U);
    combatOwner.pending.active=0U;positionAvailable=0;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(!memcmp(bound,&beforeSync,sizeof beforeSync)&&positionCalls==2U);
    positionAvailable=1;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(sessionState.historyObservedCount==3U&&positionCalls==3U);
    assert(bound->lifecycle.activeCount==3U&&bound->lifecycle.activeOrdinals[2]==1U);
    const EspNativeSubtype10World allActive=*bound;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(positionCalls==3U&&!memcmp(bound,&allActive,sizeof allActive));
    /* Refuse regressing prefixes once; keep the established history
     * independent of legacy gameplay admission. */
    activationOwner.activeOrderCount=activationOwner.activatedCount=2U;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(positionCalls==4U&&sessionState.historyRejectedCount==3U);
    assert(!memcmp(bound,&allActive,sizeof allActive));
    assert(EspNativeGameplaySession_admitMonsterHistory()&&positionCalls==4U);
    assert(EspNativeSubtype10World_retire(123U));

    seed(3U);prefix();activationOwner.sourceArenaFNV1a=999U;rejected();
    seed(3U);prefix();soundRestoreBaseline=2U;rejected();
    seed(3U);prefix();activationOwner.selectionActive=1U;rejected();
    seed(3U);prefix();activationOwner.activeOrder[1]=2U;rejected();
    seed(3U);combatOwner.pending.active=1U;rejected();
    seed(3U);splashSequenceActive=1U;rejected();
    seed(3U);combatOwner.view.active=1U;combatOwner.view.sourceArenaFNV1a=999U;rejected();
    seed(3U);combatOwner.deathOrigins.bits[0]=1U;rejected();
    seed(3U);positionAvailable=0;rejected();
    seed(3U);sessionState.stage=1U;rejected();
    seed(3U);sessionState.checkpointResume=1U;rejected();

    seed(3U);
    assert(EspNativeSubtype10World_beginLegacyLoad(123U,3U,&monsters,&positions));
    sessionState.checkpointResume=sessionState.historyAdmitted=1U;
    assert(EspNativeGameplaySession_admitMonsterHistory());
    assert(!EspNativeSubtype10World_view(123U)->lifecycle.orderKnown&&!positionCalls);
    assert(EspNativeSubtype10World_retire(123U));

    seed(3U);sessionState.configured=0U;
    assert(!EspNativeGameplaySession_admitMonsterHistory()&&!resetCalls&&!failCalls);
    puts("[SUBTYPE10-B5MB2-ADMISSION] PASS actualBodies=yes controlledOwners=yes fresh=2 legacy=1 rejects=12 unconfigured=closed noRebind=yes provider=INVALID");
    return 0;
}
"""

def run_fresh_admission(src: Path, include: Path) -> None:
    session = (src / "esp_native_gameplay_session.c").read_text()
    activation = (src / "esp_native_gameplay_monster_activation_gate.c").read_text()
    combat = (src / "esp_native_gameplay_monster_combat.c").read_text()
    bodies = [
        extract(activation, "int EspNativeGameplayMonsterActivation_currentOrder("),
        extract(activation, "int EspNativeGameplayMonsterActivation_initialOrder("),
        extract(combat, "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_freshDeathOrigins("),
        extract(combat, "const EspNativeSubtype10DeathOrigins*\nEspNativeSubtype10World_quiescentDeathOrigins("),
        extract(session, "void EspNativeGameplaySession_failMonsterHistory("),
        extract(session, "static void reconcileMonsterHistory("),
        extract(session, "int EspNativeGameplaySession_admitMonsterHistory("),
    ]
    with tempfile.TemporaryDirectory(prefix="subtype10-fresh-admission-") as directory:
        path = Path(directory)
        probe = path / "probe.c"
        exe = path / "probe"
        probe.write_text(STUBS + "\n" + "\n\n".join(bodies) + "\n" + CHECKS)
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(include), str(probe),
                        str(src / "esp_native_subtype10_world.c"), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
