#!/usr/bin/env python3
"""Exercise the actual production Chaingun presentation helpers with a fake
clock/renderer/PCM producer. Historical inverse and source wiring are strict.
Real dynamic-line preview scope is compiled too; a raw-leaf bypass fails.
No claim of a hardware frame, full combat transaction or acoustic test.
"""
from pathlib import Path
import subprocess
import tempfile
from game_combat_multiloop_history import restore_pre_multiloop

ROOT = Path(__file__).resolve().parents[2]
path = ROOT / "ESP32/src/esp_native_gameplay_monster_combat.c"
source = path.read_text()
from game_ai14_subtype10_p3b_b3_history import restore_pre_subtype10_p3b_b3
previous = restore_pre_multiloop(restore_pre_subtype10_p3b_b3(path.name, path.read_bytes()))
# Exact pre-P1 blob, independent of the older inverse chain.
import hashlib
assert hashlib.sha1(b"blob " + str(len(previous)).encode() + b"\0" + previous).hexdigest() == "b4e2aea9a8706cb32ca518e9b6021561f6147ca9"
assert "(1U << 3) | (1U << 4) | (1U << 5)" in source
assert "weaponIndex == 4U && target.subtype == 13U" in source
assert source.count("EspNativeGameplayCombatMath_rollPlayerAttack(runtime,") == 1
assert source.count("EspNativeGameplayPlayerState_consumeAmmo(") == 1
assert source.count("chaingunFinalShot(&pending, &roll, &frame);") == 2
assert "(pending.weapon == 4U && frame.finalPresented == 0U)" in source
# The revival flame also uses the hold helper and declares it earlier.
# Extract the definition, excluding the forward declaration and its callers.
start = source.index("static void chaingunHoldPose(uint32_t durationMs) {")
end = source.index("/* END COMBAT-MULTILOOP P1 presentation helpers */", start)
helper = source[start:end]
assert helper.count("EspNativeDynamicLineRender_renderAmbient(render, frame)") == 2
assert "EspNativeGameplayFrame_renderAmbient(" not in helper
dynamic = (ROOT / "ESP32/src/esp_native_dynamic_line_render.c").read_text()
scope_start = dynamic.index("static int beginDynamicPreview(void)")
scope_end = dynamic.index("int EspNativeDynamicLineRender_composeTurn(", scope_start)
scope = dynamic[scope_start:scope_end]
stub = r'''
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#define ESP_PLATFORM 1
typedef struct Render_s { int dummy; } Render_t;
typedef struct { uint8_t weapon; uint32_t sequence; } MonsterCombatPending;
typedef struct { uint8_t loops, hitType[3]; } EspNativeGameplayAttackRoll;
typedef struct { uint8_t finalPresented; uint32_t frameAfterFNV; } EspNativeGameplayFrameStats;
static unsigned clockMs, calls, sounds, arms, armed, pumps, failAt, noPresentAt, armFailAt;
static unsigned poses[8];
static uint8_t dynamicFrameActive, dynamicAnimationFault;
static uint32_t dynamicOpenLineReads, dynamicAnimatedLineReads, dynamicTextureVariantReads;
static struct { uint8_t valid; } animatedClip;
static unsigned openDoors=3, rawBypasses, scopeFaultAt;
static uint32_t DoomRPG_GetUpTimeMS(void) { return clockMs; }
static void vTaskDelay(unsigned ticks) { clockMs += ticks; }
static void EspEntranceMusic_pumpGameplay(void) { ++pumps; }
static int EspNativeGameplayWeapon_armAttack(uint8_t w) {
    assert(w == 4);
    if (++arms == armFailAt) return 0;
    armed=1; return 1;
}
static void EspNativeGameplayWeapon_cancelAttack(void) { armed=0; }
static int EspNativeGameplayFrame_renderAmbient(struct Render_s *r, EspNativeGameplayFrameStats *f) {
    assert(r); assert(calls<8);
    /* Reproduce the real closed-only world preflight with opened doors. */
    if (openDoors && !dynamicFrameActive) { ++rawBypasses; return 0; }
    assert(dynamicFrameActive);
    dynamicOpenLineReads += openDoors;
    animatedClip.valid=1;
    poses[calls++]=armed; armed=0;
    if (calls==scopeFaultAt) dynamicAnimationFault=1;
    if (calls==failAt) return 0;
    f->finalPresented=calls!=noPresentAt;
    f->frameAfterFNV=calls;
    return 1;
}
static int EspNativeAudioIntent_publish(uint16_t id,uint8_t flags,uint8_t priority) {
    assert(id==5048 && flags==0 && priority==5);
    ++sounds; return 1;
}
'''
main = r'''
static void reset(void) {
    clockMs=calls=sounds=arms=armed=pumps=failAt=noPresentAt=armFailAt=0;
    memset(poses,0,sizeof(poses));
    dynamicFrameActive=dynamicAnimationFault=animatedClip.valid=0;
    rawBypasses=scopeFaultAt=0;
}
int main(void) {
    Render_t render={0}; MonsterCombatPending p={4,16};
    EspNativeGameplayAttackRoll roll={3,{1,0,2}};
    EspNativeGameplayFrameStats frame={0};
    reset();
    assert(chaingunPresentLead(&render,&p,&roll,&frame));
    assert(calls==4 && sounds==2 && arms==3 && armed==1 && clockMs==450);
    assert(poses[0]==1 && poses[1]==0 && poses[2]==1 && poses[3]==0);
    assert(pumps==454);
    assert(rawBypasses==0 && dynamicFrameActive==0 && animatedClip.valid==0);
    frame.finalPresented=1;
    chaingunFinalShot(&p,&roll,&frame);
    assert(clockMs==600 && pumps==605);
    for(unsigned i=1;i<=4;++i) {
        reset(); failAt=i;
        assert(!chaingunPresentLead(&render,&p,&roll,&frame));
        assert(armed==0 && calls==i && sounds==i/2);
        assert(dynamicFrameActive==0 && animatedClip.valid==0 && rawBypasses==0);
        reset(); noPresentAt=i;
        assert(!chaingunPresentLead(&render,&p,&roll,&frame));
        assert(armed==0 && calls==i && sounds==i/2);
        assert(dynamicFrameActive==0 && animatedClip.valid==0 && rawBypasses==0);
    }
    for(unsigned i=1;i<=4;++i) {
        reset(); scopeFaultAt=i;
        assert(!chaingunPresentLead(&render,&p,&roll,&frame));
        assert(armed==0 && calls==i && sounds==i/2);
        assert(dynamicFrameActive==0 && animatedClip.valid==0 && rawBypasses==0);
    }
    reset(); dynamicFrameActive=1;
    assert(!chaingunPresentLead(&render,&p,&roll,&frame));
    assert(calls==0 && armed==0 && dynamicFrameActive==1);
    reset();
    /* Verify the regression fixture really rejects the old raw route. */
    assert(!EspNativeGameplayFrame_renderAmbient(&render,&frame));
    assert(rawBypasses==1 && calls==0);
    for(unsigned i=1;i<=3;++i) {
        reset(); armFailAt=i;
        assert(!chaingunPresentLead(&render,&p,&roll,&frame));
        assert(armed==0 && calls==(i-1)*2 && sounds==i-1);
    }
    reset(); roll.loops=1;
    assert(!chaingunPresentLead(&render,&p,&roll,&frame) && calls==0 && sounds==0);
    reset(); p.weapon=3; roll.loops=3;
    assert(!chaingunPresentLead(&render,&p,&roll,&frame) && calls==0 && sounds==0);
    chaingunFinalShot(&p,&roll,&frame); assert(clockMs==0);
    puts("COMBAT-MULTILOOP P1 host PASS: real presentation, 2 lead shots, final hold, render/arm failure matrix");
    return 0;
}
'''
with tempfile.TemporaryDirectory() as td:
    path = Path(td)/"test.c"
    exe = Path(td)/"test"
    path.write_text(stub+scope+helper+main)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
