#!/usr/bin/env python3
"""Compile the actual facing owner leaf with its exact public ABI."""
from pathlib import Path
import tempfile
import subprocess
root = Path(__file__).resolve().parents[1]
src = (root / "src/esp_native_gameplay_facing_label.c").read_text()
leaf = src.split("/* C5c2a:", 1)[1].split("/* Candidate derivation", 1)[0]
prefix = '#include <assert.h>\n#include <stddef.h>\n#include <string.h>\n#include "esp_native_gameplay_facing_label.h"\n'
prefix += "static EspNativeGameplayFacingLabelView facing;\n"
prefix += src[src.index("void EspNativeGameplayFacingLabel_markPainted(void) {"):].split("/* C5c2a:",1)[0]
body = r"""
int main(void) {
    EspNativeGameplayFacingPaintCandidate c;
    facing.dirty = 1;
    strcpy(facing.name, "Archvile");
    for (unsigned r = 0; r < 3; ++r) {
        for (int painted = 0; painted < 2; ++painted) {
            facing.dirty = 1;
            assert(EspNativeGameplayFacingLabel_preparePaintCandidate(&c));
            assert(facing.dirty == 1);
            assert(EspNativeGameplayFacingLabel_commitPaintCandidate(&c, r, painted) == (r == 2));
            assert(facing.dirty == !(r == 2 && painted));
            assert(!EspNativeGameplayFacingLabel_canCommitPaintCandidate(&c));
        }
    }
    assert(EspNativeGameplayFacingLabel_preparePaintCandidate(&c));
    facing.spriteIndex++;
    assert(!EspNativeGameplayFacingLabel_commitPaintCandidate(&c, 2, 1));
    assert(facing.dirty == 0);
    facing.dirty = 1;
    assert(EspNativeGameplayFacingLabel_preparePaintCandidate(&c));
    EspNativeGameplayFacingLabel_abortPaintCandidate(&c);
    assert(!EspNativeGameplayFacingLabel_commitPaintCandidate(&c, 2, 1));
    assert(facing.dirty == 1);
    assert(EspNativeGameplayFacingLabel_preparePaintCandidate(&c));
    assert(!EspNativeGameplayFacingLabel_commitPaintCandidate(&c, 2, 3));
    assert(facing.dirty == 1);
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    for name, code in [
        ("real", leaf),
        ("receipt", leaf.replace("receipt == ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED", "((void)receipt, 1)")),
        ("stale", leaf.replace("memcmp(&candidate->baseline, &facing, sizeof(facing)) == 0", "1")),
        ("priority", leaf.replace("if (ok && fallbackPainted)", "if (ok)")),
    ]:
        (p / "test.c").write_text(prefix + "/* C5c2a:" + code + body)
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-I"+str(root/"include"), str(p/"test.c"), "-o", str(p/"test")], check=True)
        result = subprocess.run([str(p/"test")], cwd=p, capture_output=True)
        assert (result.returncode == 0) == (name == "real"), name
print("C5C2A FACING paint lease PASS: receipt, priority, stale, abort; three mutants rejected")
