#!/usr/bin/env python3
"""C5c4 actual HIT raster and lease, with controlled clock/framebuffer leaves."""
from pathlib import Path
from subtype10_c5c4_hit_history import OLD
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / "src/esp_native_gameplay_gib_fx.c").read_text()

def function(sig, source=src):
    assert source.count(sig) == 1, sig
    start = source.index(sig)
    opening = source.index("{", start)
    end, depth = opening + 1, 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return source[start:end]

pre = r'''
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "esp_native_gameplay_hit_feedback.h"
#include "esp_native_gameplay_monster_state.h"
#define DOOMRPG_LOGICAL_WIDTH 160
#define DOOMRPG_LOGICAL_HEIGHT 120
#define GIBFX_WORLD_TOP 20
#define GIBFX_WORLD_BOTTOM 99
#define GIBFX_CENTER_X 80
#define GIBFX_CENTER_Y 52
#define HITFX_DISPLAY_MS 350U
#define HITFX_MAX_PARTICLES 64U
static uint16_t screen[160*120], expected[160*120], alternate[160*120];
static uint16_t* fb = screen;
static size_t fbBytes = sizeof(screen);
static uint32_t clockMs;
static unsigned syncCalls;
static EspNativeGameplayMonsterRecord records[2];
static EspNativeGameplayMonsterView view;
static int resident;
static const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void);
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {
    return resident ? &view : NULL;
}
static const EspNativeGameplayMonsterView* syncOwner(void) {
    ++syncCalls;
    return EspNativeGameplayMonsterState_view();
}
static void* Esp32PlatformVideo_framebuffer(void) { return fb; }
static size_t Esp32PlatformVideo_framebufferSizeBytes(void) { return fbBytes; }
static uint32_t DoomRPG_GetUpTimeMS(void) { return clockMs; }
'''
# Header declares the view getter extern; leave its actual matching linkage.
pre = pre.replace("static const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void);\n", "")
owner = src[src.index("typedef struct HitFxOwner_s"):src.index("int EspNativeGameplayGibFx_paintCapture")]
sigs = ("static uint32_t xorshift32(", "static void putPixel(",
        "static uint32_t hitDistanceScale(", "static uint16_t hitDarkColor(",
        "static int signInt(", "static uint32_t drawHitPixels(",
        "static void drawHitBurst(", "static uint32_t hitPaintHash(",
        "static uint32_t hitPaintRecordFNV(",
        "static const EspNativeGameplayMonsterView* hitPaintView(",
        "void EspNativeGameplayHitFeedback_abortPaintCandidate(",
        "int EspNativeGameplayHitFeedback_paintCandidate(",
        "int EspNativeGameplayHitFeedback_canCommitPaintCandidate(",
        "int EspNativeGameplayHitFeedback_commitPaintCandidate(")
main = r'''
static void fixture(void) {
    memset(&hitFxOwner,0,sizeof(hitFxOwner));
    memset(&view,0,sizeof(view));
    memset(records,0,sizeof(records));
    records[0].spriteIndex=129;records[0].alive=1;records[0].param1=0x2020;
    records[1].spriteIndex=130;records[1].alive=1;records[1].param1=0x3030;
    view.records=records;view.count=2;view.ownerBytes=sizeof(records);
    view.sourceArenaFNV1a=41;view.stateFNV1a=81;
    hitFxOwner.active=1;hitFxOwner.sourceArenaFNV1a=41;hitFxOwner.sequence=9;
    hitFxOwner.spriteIndex=129;hitFxOwner.distance=1;hitFxOwner.particleCount=24;
    hitFxOwner.seed=0x12345678;hitFxOwner.color565=0xb800;hitFxOwner.armedAtMs=100;
    resident=1;fb=screen;fbBytes=sizeof(screen);clockMs=173;syncCalls=0;
    memset(screen,0x55,sizeof(screen));
}
static void parity(uint8_t distance, uint32_t now, uint32_t deadline) {
    EspNativeGameplayHitPaintCandidate c;
    HitFxOwner baseline, after;
    fixture();hitFxOwner.distance=distance;clockMs=now;hitFxOwner.clearAtMs=deadline;
    baseline=hitFxOwner;
    drawHitBurstBeforeC5c4(screen);after=hitFxOwner;
    memcpy(expected,screen,sizeof(screen));memset(screen,0x55,sizeof(screen));
    hitFxOwner=baseline;
    drawHitBurst(screen);
    assert(!memcmp(expected,screen,sizeof(screen)));
    assert(!memcmp(&after,&hitFxOwner,sizeof(after)));
    memset(screen,0x55,sizeof(screen));hitFxOwner=baseline;syncCalls=0;
    assert(EspNativeGameplayHitFeedback_paintCandidate(now,&c));
    assert(!syncCalls && !memcmp(&baseline,&hitFxOwner,sizeof(baseline)));
    assert(!memcmp(expected,screen,sizeof(screen)));
    assert(EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));
    assert(!EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_NOT_ATTEMPTED));
    assert(!EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_INDETERMINATE));
    assert(!memcmp(&baseline,&hitFxOwner,sizeof(baseline)));
    assert(EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    assert(!memcmp(&after,&hitFxOwner,sizeof(after)));
    assert(!EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    for(unsigned y=0;y<120;++y) if(y<20||y>99)
        for(unsigned x=0;x<160;++x) assert(screen[y*160+x]==0x5555);
}
int main(void) {
    EspNativeGameplayHitPaintCandidate c, copy;
    HitFxOwner before;
    for(uint8_t d=1;d<=4;++d) {
        parity(d,173,0);parity(d,250,450);parity(d,450,450);
        parity(d,5,50); /* wrapped clock, existing deadline */
    }
    fixture();before=hitFxOwner;
    assert(EspNativeGameplayHitFeedback_paintCandidate(clockMs,&c));
    copy=c;copy.pixels++;
    assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&copy));
    fb=alternate;assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));fb=screen;
    /* findMutable exposes actual records; the resident cached FNV is not
     * refreshed by those normal writes. Reject a stale candidate even then. */
    for(unsigned i=0;i<2;++i) {
        records[i].param1 ^= 1U;
        assert(view.stateFNV1a==81U);
        assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));
        assert(!EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
        assert(!memcmp(&before,&hitFxOwner,sizeof(before)));
        records[i].param1 ^= 1U;
        assert(EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));
    }
    records[1].alive=0;assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));records[1].alive=1;
    view.count=1;view.ownerBytes=sizeof(records[0]);assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));
    view.count=2;view.ownerBytes=sizeof(records);
    --view.ownerBytes;assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));++view.ownerBytes;
    ++hitFxOwner.sequence;assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));--hitFxOwner.sequence;
    EspNativeGameplayHitFeedback_abortPaintCandidate(&c);
    assert(!memcmp(&before,&hitFxOwner,sizeof(before)));
    assert(!EspNativeGameplayHitFeedback_canCommitPaintCandidate(&c));
    for(unsigned n=0;n<10;++n) {
        fixture();
        switch(n) {
        case 0: resident=0;break;
        case 1: fb=NULL;break;
        case 2: fbBytes--;break;
        case 3: view.sourceArenaFNV1a++;break;
        case 4: hitFxOwner.distance=0;break;
        case 5: hitFxOwner.particleCount=65;break;
        case 6: clockMs=UINT32_MAX-349U;break;
        case 7: view.count=0;break;
        case 8: view.ownerBytes--;break;
        case 9: view.count=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT+1U;break;
        }
        before=hitFxOwner;memcpy(expected,screen,sizeof(screen));
        assert(!EspNativeGameplayHitFeedback_paintCandidate(clockMs,&c));
        assert(!memcmp(&before,&hitFxOwner,sizeof(before)) && !memcmp(expected,screen,sizeof(screen)));
    }
    fixture();hitFxOwner.active=0;before=hitFxOwner;
    assert(EspNativeGameplayHitFeedback_paintCandidate(clockMs,&c));
    assert(EspNativeGameplayHitFeedback_commitPaintCandidate(&c,ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    assert(!memcmp(&before,&hitFxOwner,sizeof(before)));
    puts("C5c4 HIT actual raster / receipts / stale owner / wrap / quiet PASS");
    return 0;
}
'''
def run(name, source, good):
    code = pre + owner + "\n".join(function(sig, source) for sig in sigs) + OLD.replace("drawHitBurst(", "drawHitBurstBeforeC5c4(", 1) + main
    with tempfile.TemporaryDirectory() as td:
        path = Path(td) / "hit.c"
        exe = Path(td) / "hit"
        path.write_text(code)
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-I"+str(root/"include"), str(path), "-o", str(exe)], check=True)
        result = subprocess.run([str(exe)], capture_output=True)
        assert (result.returncode == 0) == good, (name,result.stdout,result.stderr)

run("actual",src,True)
for name, old, new in (
    ("receipt", "receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED ||\n        !EspNativeGameplayHitFeedback_canCommitPaintCandidate(candidate)",
     "((void)receipt,0) ||\n        !EspNativeGameplayHitFeedback_canCommitPaintCandidate(candidate)"),
    ("owner", "candidate->ownerFNV == hitPaintHash(&hitFxOwner, sizeof(hitFxOwner)) &&",
     "1 &&"),
    ("world", "candidate->monsterFNV == hitPaintRecordFNV(view) &&", "1 &&"),
    ("owner_size", "view->ownerBytes != (size_t)view->count * sizeof(*view->records) ||", "0 ||"),
    ("shared_raster", "uint16_t color = hit->color565;", "uint16_t color = hit->color565 ^ 1U;"),
    ("seal", "candidate->seal == hitPaintHash(candidate,\n            offsetof(EspNativeGameplayHitPaintCandidate, seal))", "1"),
    ("framebuffer", "candidate->framebuffer == Esp32PlatformVideo_framebuffer() &&\n        candidate->arena == view->sourceArenaFNV1a", "1 && candidate->arena == view->sourceArenaFNV1a"),
    ("expiry", "(!hitFxOwner.clearAtMs || (int32_t)(nowMs - hitFxOwner.clearAtMs) < 0)", "1"),
    ("premature", "candidate->mode = 2U;", "++hitFxOwner.paints; candidate->mode = 2U;"),
):
    assert src.count(old)==1, name
    # Keep the mutant build warning-clean even when receipt is no longer read.
    run(name,src.replace(old,new,1),False)
print("C5c4 actual HIT candidate PASS; nine compiled mutants rejected; independent pre-C5c4 raster parity")
