#!/usr/bin/env python3
"""P3b: compile recovered legacy opcode bodies and native intent leaves.
Uses the actual PAK only on host. No runtime admission or asset export.
"""
import argparse
from pathlib import Path
import os
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'ESP32/tools'))
from game_complete_script_p3_inventory import report


def body(source, signature):
    start = source.index(signature)
    brace = source.index('{', start)
    depth = 0
    for end in range(brace, len(source)):
        if source[end] == '{':
            depth += 1
        elif source[end] == '}':
            depth -= 1
            if depth == 0:
                return source[start:end+1]
    raise ValueError(signature)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pak', type=Path, required=True)
    args = parser.parse_args()
    corpus = report(args.pak.read_bytes())
    original = (ROOT / 'src/Game.c').read_text()
    canvas = (ROOT / 'src/DoomCanvas.c').read_text()
    cases = [w['command'] for m in corpus['maps'] for w in m['witnesses']]
    arrays = ''
    for op, name, count in ((1,'gotos',60),(3,'triggers',3),(38,'portals',1)):
        operands = [c['arg1'] for c in cases if c['opcode'] == op]
        assert len(operands) == count
        arrays += 'static const uint32_t ' + name + '[] = {' + ','.join(
            f'0x{x:08x}U' for x in operands) + '};\n'
    harness = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_control_flow.h"
#include "esp_player_view_state.h"
typedef struct { int eType, eSubType; } EntityDef;
typedef struct { EntityDef* def; unsigned info; } Entity_t;
typedef struct { int destX,destY,destAngle,viewAngle,viewX,viewY,viewCos,viewSin;
                 int isUpdateView; } DoomCanvas_t;
typedef struct { uint32_t word, calls; } Random;
typedef struct { DoomCanvas_t* doomCanvas; Random random; } Root;
typedef struct { Root* doomRpg; int eventFlags[2]; int activePortal,spawnCount,numEntities;
                 Entity_t* spawnMonster; Entity_t entities[8]; } Game_t;
enum { EV_GOTO=1, EV_TRIGGER=3, EV_ACTIVE_PORTAL=38, true=1 };
static int triggerX,triggerY,triggerFlags,triggerCalls,triggerOk;
static int Game_executeTile(Game_t* game,int x,int y,int flags) {
    (void)game; triggerX=x; triggerY=y; triggerFlags=flags; ++triggerCalls;
    return triggerOk;
}
static uint32_t DoomRPG_randNextInt(Random* r) { ++r->calls; return r->word; }
''' + body(original,'void Game_eventFlagsForMovement(') + '\n' + body(
        canvas,'void DoomCanvas_updateViewTrue(') + '\n' + body(
        canvas,'int DoomCanvas_flagForFacingDir(') + r'''
static int legacyExecute(Game_t* game, unsigned opcode, uint32_t arg1) {
    DoomCanvas_t* doomCanvas=game->doomRpg->doomCanvas;
    Entity_t* entity;
    switch(opcode) {
''' + '\n'.join(body(original,'case '+name+':') for name in
                ('EV_GOTO','EV_TRIGGER','EV_ACTIVE_PORTAL')) + r'''
    default: return 0;
    }
    return true;
}
''' + arrays + r'''
static void checkGoto(Game_t* game,uint32_t operand,int oldSin,int oldCos) {
    DoomCanvas_t* d=game->doomRpg->doomCanvas;
    EspMapGotoIntent intent;
    d->viewSin=oldSin; d->viewCos=oldCos; d->isUpdateView=0;
    assert(legacyExecute(game,EV_GOTO,operand));
    assert(EspMapControlFlow_buildGoto(operand,oldSin,oldCos,&intent));
    assert(intent.destX==d->destX && intent.destY==d->destY);
    assert(intent.transientX==d->viewX && intent.transientY==d->viewY);
    assert(intent.angle==d->viewAngle && intent.angle==d->destAngle);
    assert(intent.exitFlags==game->eventFlags[0] && intent.enterFlags==game->eventFlags[1]);
    assert(intent.arrivalRunFlags==(unsigned)(DoomCanvas_flagForFacingDir(d)|0x400|game->eventFlags[1]));
    assert(d->isUpdateView && d->viewSin==oldSin && d->viewCos==oldCos);
}
int main(void) {
    DoomCanvas_t d={0}; Root root={0}; Game_t game={0};
    root.doomCanvas=&d; game.doomRpg=&root;
    for(unsigned a=0;a<256;a+=64) {
        int32_t s,c;
        assert(EspPlayerView_cardinalBasis((uint8_t)a,&s,&c,0,0,0));
        for(unsigned i=0;i<sizeof(gotos)/sizeof(gotos[0]);++i)
            checkGoto(&game,gotos[i],s,c);
    }
    /* Real adjacent GOTO in Sector7 event1 cmd26/27: the old basis remains
     * unchanged across both commands, and only the final destination survives. */
    checkGoto(&game,0x00800108U,65536,0);
    checkGoto(&game,0x00801c07U,65536,0);
    assert(d.destX==480 && d.destY==1824 && d.viewX==480 && d.viewY==1825);
    EspMapGotoIntent bad;
    assert(!EspMapControlFlow_buildGoto(0x00000020U,0,65536,&bad));
    assert(!EspMapControlFlow_buildGoto(0x00002000U,0,65536,&bad));
    assert(!EspMapControlFlow_buildGoto(0x00010000U,0,65536,&bad));
    assert(!EspMapControlFlow_buildGoto(0,1,1,&bad));
    assert(!EspMapControlFlow_buildGoto(0,0,65536,0));
    for(unsigned i=0;i<sizeof(triggers)/sizeof(triggers[0]);++i) {
        EspMapTriggerIntent t;
        triggerCalls=0; triggerOk=1;
        assert(legacyExecute(&game,EV_TRIGGER,triggers[i]) && triggerCalls==1);
        assert(EspMapControlFlow_buildTrigger(triggers[i],&t));
        assert(t.x*64==triggerX && t.y*64==triggerY && t.runFlags==(unsigned)triggerFlags);
        assert(t.tile==(uint16_t)(t.y*32+t.x));
        triggerOk=0;
        assert(legacyExecute(&game,EV_TRIGGER,triggers[i]) && triggerCalls==2);
    }
    puts("");
    EspMapTriggerIntent t;
    assert(!EspMapControlFlow_buildTrigger(0x20U,&t));
    assert(!EspMapControlFlow_buildTrigger(0x2000U,&t));
    assert(!EspMapControlFlow_buildTrigger(0,0));
    assert(portals[0]==0);
    EntityDef portal={12,4},other={12,3};
    game.numEntities=5;
    game.entities[0].def=&other;
    game.entities[1].def=&portal;
    game.entities[2].def=0;
    game.entities[3].def=&portal;
    game.entities[4].def=&portal;
    for(unsigned i=0;i<256;++i) {
        root.random.word=0xa5bc0000U|i; root.random.calls=0;
        game.activePortal=0; game.spawnMonster=&game.entities[0];
        for(unsigned k=0;k<5;++k) game.entities[k].info=0x1000U+k;
        assert(legacyExecute(&game,EV_ACTIVE_PORTAL,portals[0]));
        assert(root.random.calls==1 && game.activePortal && !game.spawnMonster);
        assert(game.spawnCount==EspMapControlFlow_portalInitialDelay(root.random.word));
        assert(game.entities[0].info==0x1000U && game.entities[1].info==0x41001U &&
               game.entities[2].info==0x1002U && game.entities[3].info==0x41003U &&
               game.entities[4].info==0x1004U);
    }
    puts("[GC-P3-ORACLE] PASS original GOTO=60 x4 old bases, adjacent replacement, TRIGGER=3 x2 outcomes, portal=256 RNG bytes/first-two marker ordering");
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as work:
        source=Path(work)/'oracle.c'; binary=Path(work)/'oracle'
        source.write_text(harness)
        subprocess.run([os.environ.get('CC','cc'),'-std=c11','-O2','-Wall','-Wextra',
                        '-Wno-return-type','-Werror','-ffunction-sections','-fdata-sections',
                        '-I'+str(ROOT/'ESP32/include'),str(source),
                        str(ROOT/'ESP32/src/esp_map_control_flow.c'),
                        str(ROOT/'ESP32/src/esp_player_view_state.c'),
                        str(ROOT/'ESP32/src/esp_map_catalog.c'),
                        '-Wl,--gc-sections','-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)


if __name__ == '__main__':
    main()
