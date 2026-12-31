#!/usr/bin/env python3
"""FIRE-VIS-P2: compile the real C fire clock and redraw policy, no PAK fixture.

Tests temporal phase/raster/presentation contracts only. Real fire asset
distinction requires the user-supplied PAK; no synthetic payload is presented
as proof of original art.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SRC = (ROOT / "ESP32/src/esp_native_sprite_renderer.c").read_text()
HEAD = (ROOT / "ESP32/include/esp_native_ambient_sprite.h").read_text()
SH = (ROOT / "ESP32/include/esp_native_sprite_renderer.h").read_text()
GAME = (ROOT / "ESP32/src/esp_native_gameplay_frame.c").read_text()
RESIDENT = (ROOT / "ESP32/src/esp_native_resident_gameplay.c").read_text()
LEGACY = (ROOT / "src/Render.c").read_text(encoding="latin-1")

def body(signature: str, text: str = SRC) -> str:
    assert text.count(signature) == 1, (signature, text.count(signature))
    start = text.index(signature)
    brace = text.index("{", start + len(signature))
    depth = 0
    for index in range(brace, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return text[start:index + 1]
    raise AssertionError("Unclosed C body: " + signature)


# The original 375ms idle clock covers all fast sprites, including fire.
assert "#define AMBIENT_FAST_MS 375U" in HEAD
assert "#define AMBIENT_RAPID_MS 250U" in HEAD
assert "return type == 10U" in HEAD
assert "(info & 0x04000000UL) == 0U" in HEAD
assert "EspNativeAmbientSprite_eligible(info,type)" in HEAD
assert "return (uint8_t)(((ms+phase)/250U)&3U);" in HEAD
assert "EspNativeAmbientSprite_fireChanged(ambientFireIndex," not in SRC
assert "ambientFireVisible" not in SRC
assert "else if (EspNativeAmbientSprite_fast(entityType))" not in SRC
assert "if (EspNativeAmbientSprite_fast(entityType))" in SRC
assert "++stats->fireRasterCount;" in SRC
assert "if (stats->fireRasterCount == 0U)" in SRC
assert "++stats->ambientCandidates;" in SRC
assert "++stats->ambientFastCandidates;" in SRC
# Ordinary raster success/failure retains its historical clock policy.
# A collected raster is not a physical presentation and must not acknowledge
# or suspend ambient state, even if its raster fails.
if "EspNativeSpriteRenderer_renderCollected(" in SRC:
    ordinary = body("int EspNativeSpriteRenderer_render(")
    visual = body("int EspNativeSpriteRenderer_renderVisual(")
    collected = body("int EspNativeSpriteRenderer_renderCollected(")
    assert "renderImpl(render, EspPlayerView_view(), 0, NULL, outStats)" in ordinary
    assert "renderImpl(render, (const EspPlayerViewState*)pose, 1, NULL, outStats)" in visual
    assert "renderImpl(render, view, 0, collection, outStats)" in collected
    assert collected.index("previousSample = ambientSampleMs") < collected.index("renderImpl(")
    assert collected.index("renderImpl(") < collected.index("ambientSampleMs = previousSample;")
    assert "if (collection == NULL && ok) {" in SRC
    assert "} else if (collection == NULL) EspNativeSpriteRenderer_suspendAmbient();" in SRC
    tail_start = SRC.index("    if (collection == NULL && ok) {", SRC.index("    free(workspace);"))
    tail_end = SRC.index("    *outStats = stats;", tail_start)
    AMBIENT_CLOSE = SRC[tail_start:tail_end]
    assert "ambientPresentedMs=ambientSampleMs;" in AMBIENT_CLOSE
else:
    assert "else EspNativeSpriteRenderer_suspendAmbient();" in SRC
    AMBIENT_CLOSE = None
assert "EspNativeAmbientSprite_rasterCandidate(" in SRC
assert "if (!glow && EspNativeAmbientSprite_fireEligible(" in SRC
assert "frame->actual" in SRC and "loadFrame(sources, logical, animation, glow," in SRC
assert "fireRasterCount" in SH and "fireSampleActual" in SH

# The LCD proof must follow successful physical presentation, exclude automap
# replacement, and be capped to avoid serial timing perturbation.
assert "if (!Esp32PlatformVideo_present())" in GAME
assert GAME.index("if (!Esp32PlatformVideo_present())") < GAME.index(
    'printf("[FIREVIS-P2] PRESENT')
assert "if (ok && publish && !EspNativeResidentGameplay_isAutomapActive()" in GAME
assert "preview=%u settled=%u" in GAME
assert "firePresentedLogCount < 48U" in GAME
assert "stats->finalPresented = 1U;" in GAME
assert "stats->spritePackReads" in GAME
assert "stats->presentMicros" in GAME and "stats->spriteMicros" in GAME
assert "!EspNativeGameplayPresentGate_isArmed()" in RESIDENT
assert "EspNativeSpriteRenderer_ambientDue(nowMs)" in RESIDENT
assert "v->viewX==v->destX && v->viewY==v->destY" in RESIDENT
assert "if (!painted || !frame.finalPresented || !rngExact)" in RESIDENT
assert "EspNativeSpriteRenderer_suspendAmbient();" in RESIDENT
assert "render->animFrameTime = DoomRPG_GetTimeMS();" in LEGACY
assert "render->animFrameTime + (8 * (byte)sprite->ent)" in LEGACY

# Compile UNALTERED scheduler functions from the production C file.
POLICY = "\n\n".join(body(s) for s in (
    "int EspNativeSpriteRenderer_ambientDue(uint32_t now)",
    "void EspNativeSpriteRenderer_suspendAmbient(void)",
    "void EspNativeSpriteRenderer_resetAmbient(void)",
))
STATES = (
    "static uint32_t ambientSampleMs, ambientPresentedMs;\n"
    "static uint8_t ambientCandidates, ambientFastCandidates, ambientRapidCandidates;\n"
    "static uint8_t ambientSuspended;\n"
)
assert STATES.replace("\n","") .replace(" ","") in SRC.replace("\n","").replace(" ","")
C = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "esp_native_ambient_sprite.h"
static int indicator_due;
int EspNativeFirstFrame_indicatorDue(uint32_t ms) { (void)ms; return indicator_due; }
''' + STATES + POLICY + r'''
static void arm(uint16_t index, uint32_t ms) {
    EspNativeSpriteRenderer_resetAmbient();
    (void)index;
    ambientCandidates=ambientFastCandidates=1U;
    ambientPresentedMs=ms;
}
int main(void) {
    uint32_t ms, n;
    const uint16_t index=7U;
    assert(EspNativeAmbientSprite_fireEligible(0,10));
    assert(!EspNativeAmbientSprite_fireEligible(0x80000000U,10));
    assert(!EspNativeAmbientSprite_fireEligible(0x04000000U,10));
    assert(!EspNativeAmbientSprite_fireEligible(0,9));
    assert(!EspNativeAmbientSprite_fireEligible(0,1));
    for (ms=0;ms<1000U;ms+=250U)
        assert(EspNativeAmbientSprite_frame(0,10,0,0,ms)==ms/250U);
    assert(EspNativeAmbientSprite_fireChanged(7,0,193U)==0);
    assert(EspNativeAmbientSprite_fireChanged(7,0,194U)!=0);
    assert(EspNativeAmbientSprite_fireChanged(0,0,249U)==0);
    assert(EspNativeAmbientSprite_fireChanged(0,0,250U)!=0);

    /* Fire still selects all four ORIGINAL 250ms asset phases, but its
       raster requests now obey the shared 375ms ambient clock.
       Thus the LCD can skip intermediate phases intentionally. */
    arm(index,0);
    assert(!EspNativeSpriteRenderer_ambientDue(249));
    assert(!EspNativeSpriteRenderer_ambientDue(374));
    assert(EspNativeSpriteRenderer_ambientDue(375));
    for(n=1;n<=12U;n++) {
        const uint32_t at=n*375U;
        const uint8_t sampled=EspNativeAmbientSprite_frame(0,10,0,index,at);
        assert(EspNativeSpriteRenderer_ambientDue(at));
        assert(sampled==(uint8_t)(((at+56U)/250U)&3U));
        ambientPresentedMs=at;
        assert(!EspNativeSpriteRenderer_ambientDue(at+1U));
    }
    /* Slow policy remains 375ms for non-fire fast sprites and 4s
       for slow monsters; subtype4 rapid remains 250ms. */
    EspNativeSpriteRenderer_resetAmbient();
    ambientCandidates=ambientFastCandidates=1U; ambientPresentedMs=10U;
    assert(!EspNativeSpriteRenderer_ambientDue(384));
    assert(EspNativeSpriteRenderer_ambientDue(385));
    EspNativeSpriteRenderer_resetAmbient();
    ambientCandidates=ambientRapidCandidates=1U; ambientPresentedMs=0U;
    assert(!EspNativeSpriteRenderer_ambientDue(249));
    assert(EspNativeSpriteRenderer_ambientDue(250));
    EspNativeSpriteRenderer_resetAmbient();
    ambientCandidates=1U; ambientPresentedMs=0U;
    assert(!EspNativeSpriteRenderer_ambientDue(3999));
    assert(EspNativeSpriteRenderer_ambientDue(4000));
    /* Zero pixel-visible candidate, or failed draw suspended: no idle. */
    EspNativeSpriteRenderer_resetAmbient();
    assert(!EspNativeSpriteRenderer_ambientDue(10000));
    arm(0,0);
    EspNativeSpriteRenderer_suspendAmbient();
    assert(!EspNativeSpriteRenderer_ambientDue(10000));
    /* Idle policy does not replace the independently scheduled wall LED. */
    EspNativeSpriteRenderer_resetAmbient();
    indicator_due=1;
    assert(EspNativeSpriteRenderer_ambientDue(1));
    indicator_due=0;
    /* A real fire phase boundary alone cannot preempt the 375ms idle
       repaint. Pending player actions already take the input path first. */
    arm(0,0);
    assert(!EspNativeSpriteRenderer_ambientDue(250));
    assert(!EspNativeSpriteRenderer_ambientDue(374));
    assert(EspNativeSpriteRenderer_ambientDue(375));
    assert(EspNativeAmbientSprite_due(250,0,1,0,1)==0);
    puts("FIRE-VIS-P2: real-C fire 375ms + fast/rapid/slow and fail-closed PASS");
    return 0;
}
'''
# Exercise the exact ambient close block, with only its inputs controlled.
# The terminal diagnostic branch is not enabled in this host build.
if AMBIENT_CLOSE is not None:
    CLOSE_TEST = r'''
#include <stddef.h>
static void closeRaster(void *collection, int ok) {
    const struct { unsigned ambientCandidates, ambientFastCandidates,
                            ambientRapidCandidates; } stats = {1, 0, 1};
''' + AMBIENT_CLOSE + r'''
}
static void checkCollectedClose(void) {
    int ticket;
    unsigned ok;
    for (ok=0;ok<=1U;++ok) {
        arm(0,123U);
        ambientSampleMs=456U;
        ambientRapidCandidates=0U;
        closeRaster(&ticket,(int)ok);
        assert(ambientPresentedMs==123U && ambientSampleMs==456U);
        assert(!ambientSuspended && ambientCandidates==1U);
        assert(ambientFastCandidates==1U && ambientRapidCandidates==0U);
    }
    arm(0,123U);
    ambientSampleMs=456U;
    closeRaster(NULL,1);
    assert(ambientPresentedMs==456U && !ambientSuspended);
    assert(ambientCandidates==1U && ambientFastCandidates==0U &&
           ambientRapidCandidates==1U);
    closeRaster(NULL,0);
    assert(ambientPresentedMs==456U && ambientSuspended);
    assert(!ambientCandidates && !ambientFastCandidates && !ambientRapidCandidates);
    puts("FIRE-VIS-P2: exact C ambient close ordinary/collected x success/failure PASS");
}
'''
    assert C.count("int main(void) {")==1
    C = C.replace("int main(void) {", CLOSE_TEST +
                  "\nint main(void) {\n    checkCollectedClose();",1)

with tempfile.TemporaryDirectory(prefix="doom-fire-vis-p2-") as td:
    test = Path(td) / "fire_p2.c"
    exe = Path(td) / "fire_p2"
    test.write_text(C)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    "-I", str(ROOT / "ESP32/include"),
                    str(test), "-o", str(exe)], check=True, cwd=ROOT)
    subprocess.run([str(exe)], check=True, cwd=ROOT)
print("PASS FIRE-VIS-P2 source ownership, LCD witness cap, no PAK fixture")
