#!/usr/bin/env python3
"""GAME-AI-14 C5c3: extract the REAL candidate HUD ticket and test its owner.

No synthesized transaction implementation, no hardware claim. The actual
raster/bitmap path remains covered by its separate owner tests. This host
isolates the post-raster authorization/commit/inverse contract, verifies that
a failed present never acknowledges resident HUD markers, and rejects edits
that would permit copied, stale, or tampered candidate journals.
"""
from pathlib import Path
import shutil
import subprocess
import tempfile

ESP = Path(__file__).resolve().parents[1]
SRC = ESP / "src/esp_native_gameplay_projection_overlay.c"
HEADER = ESP / "include/esp_native_gameplay_projection_overlay.h"


def require(ok, message):
    if not ok:
        raise AssertionError(message)


def extract(source, signature):
    require(source.count(signature) == 1, "missing/duplicated body " + signature)
    start = source.index(signature)
    brace = source.index("{", start)
    depth = 0
    for pos in range(brace, len(source)):
        if source[pos] == "{":
            depth += 1
        elif source[pos] == "}":
            depth -= 1
            if depth == 0:
                return source[start:pos + 1]
    raise AssertionError("unclosed real body " + signature)


PREAMBLE = r"""
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "esp_native_gameplay_projection_overlay.h"

typedef struct {
    uint8_t targetMapId;
} HudModel;
typedef struct {
    HudModel model;
    uint8_t active, painted;
} EspNativeGameplayHudState;
static EspNativeGameplayHudState hud = {{4U},1U,1U};
static uint32_t playerFNV = 0x1234U, pain = 0x5678U;
static uint8_t painActive, paintAllowed = 1U;
static uint16_t screen[160U*120U];
static uint16_t otherScreen[160U*120U];
static void* currentScreen = screen;
const EspNativeGameplayHudState* EspNativeGameplayHud_view(void) {
    return &hud;
}
void* Esp32PlatformVideo_framebuffer(void) {
    return currentScreen;
}
uint32_t EspNativeGameplayPlayerState_fingerprint(void) {
    return playerFNV;
}
uint32_t EspNativePlayerPainVisual_tag(uint32_t now) {
    (void)now;
    return pain;
}
int EspNativePlayerPainVisual_isActive(uint32_t now) {
    (void)now;
    return painActive;
}
unsigned int DoomRPG_GetUpTimeMS(void) {
    return 345U;
}
static char directionChar(uint8_t angle) {
    return angle == 64U ? 'N' : '\0';
}
static int repaintPlayerHudImpl(
    uint8_t angle, EspNativeGameplayHudDirectionStats* stats,
    EspNativeProjectionHudCandidate* candidate) {
    if (!paintAllowed || angle != 64U || !stats || !candidate) return 0;
    candidate->player = playerFNV;
    candidate->pain = pain;
    candidate->map = hud.model.targetMapId;
    candidate->painted = 1U;
    stats->rendered = 1U;
    return 1;
}
"""

SUFFIX = r"""
int main(void) {
    EspNativeProjectionHudCandidate candidate = {0};
    EspNativeProjectionHudCandidate copied = {0};
    EspNativeProjectionHudCandidate next = {0};
    EspNativeGameplayHudDirectionStats stats = {0};
    assert(!EspNativeGameplayProjectionOverlay_paintCandidate(
        37U, &stats, &candidate));
    assert(!hudCandidateBusy && !hudCandidateEpoch);
    assert(EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &candidate));
    assert(candidate.painted == 1U && candidate.epoch == 1U &&
           hudCandidateBusy && hudCandidateOwner == &candidate);
    assert(lastPaintedPlayerFNV == 0U && lastPaintedPainTag == 0U);
    assert(!EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &next));
    copied = candidate;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &copied, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    EspNativeGameplayProjectionOverlay_abortCandidate(&copied);
    assert(hudCandidateBusy && hudCandidateOwner == &candidate);
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_NOT_ATTEMPTED));
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_INDETERMINATE));
    assert(lastPaintedPlayerFNV == 0U);

    candidate.map ^= 1U;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    candidate.map ^= 1U;
    /* Angle is not independently checked by the live player fingerprint;
     * this mutation MUST be rejected by the journal integrity seal. */
    candidate.angle ^= 64U;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    candidate.angle ^= 64U;
    playerFNV ^= 1U;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    playerFNV ^= 1U;
    hud.model.targetMapId ^= 1U;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    hud.model.targetMapId ^= 1U;
    currentScreen = otherScreen;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    currentScreen = screen;
    painActive = 1U;
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    painActive = 0U;
    assert(EspNativeGameplayProjectionOverlay_commitCandidate(
        &candidate, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    assert(!hudCandidateBusy && hudCandidateOwner == NULL &&
           lastPaintedPlayerFNV == playerFNV && lastPaintedPainTag == pain &&
           lastPaintedMapId == hud.model.targetMapId);
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &copied, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    assert(candidate.painted == 0U && candidate.epoch == 0U);

    assert(EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &next));
    assert(next.epoch == 2U);
    EspNativeGameplayProjectionOverlay_abortCandidate(&copied);
    assert(hudCandidateBusy);
    EspNativeGameplayProjectionOverlay_abortCandidate(&next);
    assert(!hudCandidateBusy && hudCandidateOwner == NULL);
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &next, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    paintAllowed = 0U;
    assert(!EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &candidate));
    assert(!hudCandidateBusy && lastPaintedPlayerFNV == playerFNV);
    paintAllowed = 1U;
    painActive = 1U;
    assert(!EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &candidate));
    painActive = 0U;
    assert(EspNativeGameplayProjectionOverlay_paintCandidate(
        64U, &stats, &candidate));
    assert(candidate.epoch == 3U);
    copied = candidate;
    EspNativeGameplayProjectionOverlay_abortCandidate(&candidate);
    assert(!hudCandidateBusy);
    assert(!EspNativeGameplayProjectionOverlay_commitCandidate(
        &copied, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED));
    return 0;
}
"""


def run(actual, expect_ok):
    cc = shutil.which("cc") or shutil.which("clang")
    require(cc is not None, "host C compiler unavailable")
    source = PREAMBLE + actual + SUFFIX
    with tempfile.TemporaryDirectory(prefix="c5c3-hud-ticket-") as root:
        path = Path(root) / "ticket.c"
        program = Path(root) / "ticket"
        path.write_text(source)
        cmd = [cc, "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
               "-I", str(ESP / "include"), str(path), "-o", str(program)]
        build = subprocess.run(cmd, capture_output=True, text=True)
        require(build.returncode == 0, "C5c3 real-source build: " + build.stderr)
        result = subprocess.run([str(program)], capture_output=True, text=True)
        require((result.returncode == 0) == expect_ok,
                "C5c3 ticket parity/mutant expected=" + str(expect_ok) +
                " got=" + str(result.returncode) + " " + result.stderr)


def main():
    source = SRC.read_text()
    abi = HEADER.read_text()
    require("EspNativeProjectionHudCandidate" in abi and
            "epoch, seal;" in abi and
            "Esp32PlatformVideoWorldReceipt" in abi,
            "candidate header lost authenticated receipt ABI")
    first = source.index("static uint32_t lastPaintedPlayerFNV;")
    end = source.index("/* One shared bounded BMP decode workspace:", first)
    state = source[first:end]
    functions = "\n".join(extract(source, signature) for signature in (
        "int EspNativeGameplayProjectionOverlay_paintCandidate(",
        "int EspNativeGameplayProjectionOverlay_commitCandidate(",
        "void EspNativeGameplayProjectionOverlay_abortCandidate("))
    actual = state + "\n" + functions
    require("if (hudCandidateBusy) return 0;" in extract(
                source, "static int repaintPlayerHud("),
            "legacy HUD path can interleave candidate publication")
    require("if (candidate == NULL &&" in source,
            "ordinary renderer no longer uses its historical dirty gate")
    run(actual, True)

    mutants = [
        ("clone can commit",
         "candidate == hudCandidateOwner &&",
         "candidate != NULL &&"),
        ("physical receipt bypass",
         "receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED",
         "receipt == 255U"),
        ("journal mutation bypass",
         "hudCandidateFingerprint(candidate) == hudCandidateSeal",
         "hudCandidateFingerprint(candidate) != 0U"),
        ("changed player bypass",
         "candidate->player != EspNativeGameplayPlayerState_fingerprint()",
         "candidate->player == 0U"),
        ("cloned abort steals lock",
         "if (!hudCandidateOwns(candidate)) return;",
         "if (!candidate) return;"),
        ("forged screen identity",
         "candidate->framebuffer != Esp32PlatformVideo_framebuffer()",
         "candidate->framebuffer == NULL"),
    ]
    for name, old, new in mutants:
        require(actual.count(old) == 1, "missing/ambiguous mutant: " + name)
        run(actual.replace(old, new, 1), False)
    print("[SUBTYPE10-C5C3-HUD-TICKET] PASS exact-real-C owner "
          "single-writer=1 clone=closed tamper=closed abort=closed "
          "stale=closed physical-receipt=strict mutants=6 "
          "hardware=unclaimed")


if __name__ == "__main__":
    main()
