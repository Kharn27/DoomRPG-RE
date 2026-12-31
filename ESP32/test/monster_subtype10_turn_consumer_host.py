#!/usr/bin/env python3
"""Source-backed owner bridge oracle: real added C bodies, controlled owner
storage and completion/close leaves. The original PAK corpus independently
exercises the real MonsterCombat closure; this test proves adapter routing,
not resident weapon18 animation or the ordinary scheduler service body."""
from pathlib import Path
import subprocess
import tempfile

ESP = Path(__file__).resolve().parents[1]
SRC = ESP / "src"

def extract(source, signature):
    assert source.count(signature) == 1, signature
    start = source.index(signature)
    left = source.index("{", start)
    nesting = 0
    for end in range(left, len(source)):
        if source[end] == "{":
            nesting += 1
        elif source[end] == "}":
            nesting -= 1
            if nesting == 0:
                return source[start:end + 1]
    raise AssertionError(signature)

def run():
    turn = (SRC / "esp_native_gameplay_monster_turn.c").read_text()
    seq = (SRC / "esp_native_gameplay_monster_active_sequence.c").read_text()
    ret = (SRC / "esp_native_gameplay_monster_retaliation.c").read_text()
    vis = (SRC / "esp_native_gameplay_monster_attack_visual.c").read_text()
    start = seq.index("typedef struct ActiveMovementSequencer_s {")
    end = seq.index("static ActiveMovementSequencer activeSeq;", start)
    seq_owner = seq[start:end] + "static ActiveMovementSequencer activeSeq;\n"
    body = r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_subtype10_turn_consumer.h"
#include "esp_native_monster_turn_roster.h"
#include "esp_native_gameplay_monster_activation.h"
static struct { EspNativeGameplayMonsterTurnView view; } turnOwner;
static EspMapRuntimeView runtime;
const EspMapRuntimeView* EspMapRuntime_view(void) { return &runtime; }
static EspNativeGameplayMonsterTurnView delivered;
static EspNativeGameplayMonsterRetaliationView retaliationView;
static uint32_t waitingVisualProbe;
static EspNativeGameplayMonsterAttackVisualView attackVisual;
static uint8_t activeSequence;
static unsigned closeCalls;
static EspNativeSubtype10CloseResult outcome;
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterActivation_turnView(void) {
    return &delivered;
}
EspNativeSubtype10CloseResult EspNativeGameplayMonsterCombat_closeSubtype10(
    EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* raw,
    EspNativeGameplayMonsterRetaliationView* ret,EspNativeMonsterLifecycle* life,
    EspNativeSubtype10Reservations* claims,const EspNativeGameplayMonsterPositionView* positions,
    int16_t px,int16_t py,EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10SightCandidate* sight,EspNativeSubtype10CloseIntent* effect){
    (void)life;(void)claims;(void)positions;(void)px;(void)py;
    (void)readTypes;(void)context;(void)sight;
    assert(raw==&turnOwner.view&&ret==&retaliationView);
    ++closeCalls;
    if(outcome==ESP_SUBTYPE10_CLOSE_INVALID)return outcome;
    effect->arena=pending->arena;effect->probe=pending->probe;
    effect->caster=pending->caster;effect->target=pending->target;
    effect->message=outcome==ESP_SUBTYPE10_CLOSE_RAISED?
        ESP_SUBTYPE10_CLOSE_MESSAGE_REVIVED:ESP_SUBTYPE10_CLOSE_MESSAGE_FAILED;
    effect->refreshFacing=outcome==ESP_SUBTYPE10_CLOSE_RAISED;
    ret->observedAttackProbes=ret->lastResolvedProbe=pending->probe;
    ret->lastAttackerSpriteIndex=pending->caster;
    ++ret->committedAttacks;
    memset(pending,0,sizeof *pending);
    return outcome;
}
'''
    body += seq_owner
    for source, signature in (
        (turn, "const EspNativeGameplayMonsterTurnView* EspNativeSubtype10TurnConsumer_raw("),
        (seq, "static int readTurnMember("),
        (seq, "int EspNativeSubtype10TurnConsumer_capturePause("),
        (seq, "int EspNativeSubtype10TurnConsumer_pauseCurrent("),
        (vis, "EspNativeGameplayMonsterAttackVisual_view(void)"),
        (vis, "int EspNativeGameplayMonsterAttackVisual_isProbeComplete("),
        (ret, "EspNativeSubtype10CloseResult EspNativeSubtype10TurnConsumer_closeResident("),
        (ret, "int EspNativeSubtype10TurnConsumer_ackResident("),
        (ret, "int EspNativeSubtype10TurnConsumer_canResumeResident("),
    ):
        if signature == "EspNativeGameplayMonsterAttackVisual_view(void)":
            signature = "const EspNativeGameplayMonsterAttackVisualView*\n" + signature
        body += extract(source, signature) + "\n"
    body += r'''
static EspNativeSubtype10CloseResult closeIt(const EspNativeSubtype10TurnPause* pause,
    EspNativeSubtype10Pending* pending,EspNativeSubtype10Reservations* claims,
    EspNativeSubtype10CloseIntent* effect){
    return EspNativeSubtype10TurnConsumer_closeResident(pause,pending,NULL,claims,
        NULL,0,0,NULL,NULL,NULL,effect);
}
int main(void){
    const EspNativeSubtype10TurnPause emptyPause={0};
    const EspNativeSubtype10CloseIntent emptyEffect={0};
    for(unsigned raised=0;raised<2U;++raised){
        memset(&turnOwner,0,sizeof turnOwner);memset(&activeSeq,0,sizeof activeSeq);
        memset(&retaliationView,0,sizeof retaliationView);memset(&attackVisual,0,sizeof attackVisual);
        EspNativeSubtype10Pending pending={0};EspNativeSubtype10Reservations claims={0};
        EspNativeSubtype10CloseIntent effect={0};EspNativeSubtype10TurnPause pause={0};
        runtime.arenaFNV1a=123U;turnOwner.view.sourceArenaFNV1a=123U;
        turnOwner.view.noAttackTurns=7U;turnOwner.view.attackProbes=9U;
        turnOwner.view.lastAttackerSpriteIndex=10U;turnOwner.view.active=1U;
        delivered=turnOwner.view;
        activeSeq.active=activeSeq.turnInProgress=1U;activeSeq.sourceArenaFNV1a=123U;
        activeSeq.actualNoAttackSeen=7U;activeSeq.turnOrdinal=2U;
        activeSeq.turnActivationCount=2U;activeSeq.pauseProbe=9U;
        const uint16_t members[]={8U,10U};
        assert(EspNativeMonsterTurnRoster_fromGate(&activeSeq.turnRoster,123U,members,2U));
        retaliationView.active=1U;retaliationView.sourceArenaFNV1a=123U;
        retaliationView.observedAttackProbes=retaliationView.lastResolvedProbe=8U;
        attackVisual.active=1U;attackVisual.sourceArenaFNV1a=123U;
        attackVisual.observedAttackProbes=attackVisual.completedProbe=9U;
        attackVisual.activeSpriteIndex=UINT16_MAX;activeSequence=0U;
        waitingVisualProbe=9U;pending.arena=claims.arena=123U;
        pending.roster=claims.roster=456U;claims.known=1U;
        pending.turn=7U;pending.probe=9U;pending.caster=10U;pending.target=11U;
        pending.tile=12U;pending.weapon=18U;
        const EspNativeGameplayMonsterRetaliationView before=retaliationView;
        const EspNativeSubtype10Pending pendingBefore=pending;
        const ActiveMovementSequencer seqBefore=activeSeq;
        const EspNativeGameplayMonsterTurnView rawBefore=turnOwner.view;
        closeCalls=0U;
        runtime.arenaFNV1a=124U;
        assert(!EspNativeSubtype10TurnConsumer_capturePause(&pause));
        assert(!memcmp(&pause,&emptyPause,sizeof pause)&&!memcmp(&rawBefore,&turnOwner.view,sizeof rawBefore));
        runtime.arenaFNV1a=123U;activeSeq.turnRoster.sprites[1]=11U;
        assert(!EspNativeSubtype10TurnConsumer_capturePause(&pause));
        activeSeq.turnRoster.sprites[1]=10U;
        activeSeq.turnRoster.eligible[0]&=(uint8_t)~2U;
        assert(!EspNativeSubtype10TurnConsumer_capturePause(&pause));
        activeSeq=seqBefore;
        assert(EspNativeSubtype10TurnConsumer_capturePause(&pause));
        assert(pause.arena==123U&&pause.turn==7U&&pause.probe==9U&&pause.caster==10U);
        for(unsigned fault=0;fault<5U;++fault){
            switch(fault){
                case 0: --delivered.attackProbes;break;
                case 1: activeSequence=1U;break;
                case 2: waitingVisualProbe=8U;break;
                case 3: activeSeq.pauseProbe=0U;break;
                case 4: retaliationView.active=0U;break;
            }
            assert(closeIt(&pause,&pending,&claims,&effect)==ESP_SUBTYPE10_CLOSE_INVALID);
            delivered=turnOwner.view;activeSequence=0U;waitingVisualProbe=9U;
            activeSeq=seqBefore;retaliationView.active=1U;
            assert(!closeCalls&&!memcmp(&retaliationView,&before,sizeof before)&&
                   !memcmp(&pending,&pendingBefore,sizeof pending)&&
                   !memcmp(&effect,&emptyEffect,sizeof effect));
        }
        outcome=ESP_SUBTYPE10_CLOSE_INVALID;
        assert(closeIt(&pause,&pending,&claims,&effect)==ESP_SUBTYPE10_CLOSE_INVALID);
        assert(closeCalls==1U&&waitingVisualProbe==9U&&!memcmp(&retaliationView,&before,sizeof before));
        outcome=raised?ESP_SUBTYPE10_CLOSE_RAISED:ESP_SUBTYPE10_CLOSE_BLOCKED;
        assert(closeIt(&pause,&pending,&claims,&effect)==outcome);
        assert(closeCalls==2U&&!waitingVisualProbe&&retaliationView.lastResolvedProbe==9U);
        assert(!EspNativeSubtype10TurnConsumer_canResumeResident(&pause,&pending,&effect));
        EspNativeSubtype10CloseIntent receipt=effect;
        ++receipt.probe;
        assert(!EspNativeSubtype10TurnConsumer_ackResident(&pause,&pending,&effect,&receipt));
        receipt=effect;
        assert(EspNativeSubtype10TurnConsumer_ackResident(&pause,&pending,&effect,&receipt));
        assert(!EspNativeSubtype10TurnConsumer_ackResident(&pause,&pending,&effect,&receipt));
        assert(EspNativeSubtype10TurnConsumer_canResumeResident(&pause,&pending,&effect));
        assert(closeIt(&pause,&pending,&claims,&effect)==ESP_SUBTYPE10_CLOSE_INVALID&&closeCalls==2U);
        assert(!memcmp(&activeSeq,&seqBefore,sizeof seqBefore)&&!memcmp(&turnOwner.view,&rawBefore,sizeof rawBefore));
        activeSeq.pauseProbe=0U;
        assert(!EspNativeSubtype10TurnConsumer_canResumeResident(&pause,&pending,&effect));
    }
    puts("[SUBTYPE10-B5LC2C3B-OWNER] PASS outcomes=2 actualBodies=yes controlledOwners=yes closeRoute=private retry=exact scheduler=read-only provider=INVALID");
    return 0;
}
'''
    with tempfile.TemporaryDirectory(prefix="subtype10-turn-owner-") as directory:
        c = Path(directory) / "owner.c"
        exe = Path(directory) / "owner"
        c.write_text(body)
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-I", str(ESP / "include"), str(c), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)

if __name__ == "__main__":
    run()
