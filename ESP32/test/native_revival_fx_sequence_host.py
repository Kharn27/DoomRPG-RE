"""Compile the actual new presentation function with controlled LCD/audio leaves."""
from pathlib import Path
import subprocess
import tempfile
root = Path(__file__).resolve().parents[2]
src = (root / "ESP32/src/esp_native_gameplay_monster_combat.c").read_text()
start = src.index("static void presentRevivalFlame(")
end = src.index("\n}\n", start) + 2
body = src[start:end]
assert src.index("EspNativeSubtype10World_tryRevive(monsters,positions") < src.index("    presentRevivalFlame(target);")
shim = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct {int unused;} Render_t;
typedef struct {unsigned finalPresented;} EspNativeGameplayFrameStats;
static Render_t render;
static struct {Render_t *render;} root={&render};
#define EspNativeRootOwners_live() (&root)
static int active=-1,frames,holds,ended,fail,hidden,cues,rejectCue;
static void EspNativeRevivalFx_begin(uint16_t target,uint8_t phase) {
    assert(target==42&&active==-1&&phase==ended);
    active=phase;
}
static uint32_t EspNativeRevivalFx_end(void) {
    assert(active>=0);active=-1;++ended;return hidden?0U:10U;
}
static int EspNativeDynamicLineRender_renderAmbient(Render_t *r,EspNativeGameplayFrameStats *f) {
    assert(r==&render);++frames;
    if(active==fail&&active>=0)return 0;
    f->finalPresented=1;return 1;
}
static int EspNativeAudioIntent_publish(uint16_t resource,uint8_t flags,uint8_t priority) {
    assert(resource==5124U&&flags==0U&&priority==3U);
    assert(active==-1&&ended==1&&frames==1&&holds==0&&cues==0);
    ++cues;
    return !rejectCue;
}
static void chaingunHoldPose(uint32_t duration) {
    assert(active==-1&&duration==110);++holds;
}
'''
tests = r'''
int main(void) {
    fail=-1;presentRevivalFlame(42);
    assert(frames==4&&holds==3&&ended==3&&active==-1&&cues==1);
    frames=holds=ended=cues=0;fail=1;presentRevivalFlame(42);
    assert(frames==3&&holds==1&&ended==2&&active==-1&&cues==1);
    frames=holds=ended=cues=0;fail=0;presentRevivalFlame(42);
    assert(frames==2&&holds==0&&ended==1&&active==-1&&!cues);
    frames=holds=ended=cues=0;fail=-1;hidden=1;presentRevivalFlame(42);
    assert(frames==2&&holds==0&&ended==1&&active==-1&&!cues);
    frames=holds=ended=cues=0;hidden=0;rejectCue=1;presentRevivalFlame(42);
    assert(frames==4&&holds==3&&ended==3&&active==-1&&cues==1);
    frames=holds=ended=cues=0;root.render=NULL;presentRevivalFlame(42);
    assert(!frames&&!holds&&!ended&&!cues&&active==-1);
    puts("[REVIVALFX] PASS actual sequence, one cue after visible phase 0, rejected audio, failed LCD, offscreen, no render");
}
'''
with tempfile.TemporaryDirectory() as d:
    unit=Path(d)/"seq.c"; exe=Path(d)/"seq"
    unit.write_text(shim+body+tests)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",str(unit),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
