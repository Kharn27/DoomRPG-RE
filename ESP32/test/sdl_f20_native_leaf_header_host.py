#!/usr/bin/env python3
"""SDL-F20: prove exact single-include removals on eight native leaf owners.

The normal ESP32 profile does not include SDL.h in these owners, while the
old SDL ABI include is retained only for desktop/host/oracle compilation.
C11 compiles real DoomRPG/Render native headers WITHOUT pre-including SDL.h.
"""
from pathlib import Path
import hashlib
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "ESP32/src"
BASELINE = {
    "esp_doomrpg_process_rng.c": "9e6db08c2f1860b9cb9fef300c96bf6170619da3",
    "esp_native_gameplay_combat_math.c": "1405da8839ebee0868ed0bacf4c345e1e8be17de",
    "esp_native_gameplay_player_state.c": "670e430b31119435879eeffe9db0fe3de74dd9f4",
    "esp_native_rng_replay_guard.c": "63a784b9809fa7fcc5e3a545beda2df72fa3aee5",
    "esp_native_gameplay_monster_movement_probe.c": "ac82398e63bdc15e15b58eafc4aaf9e444c251df",
    "native_wall_lru_cache.c": "315a05a43677195d5aab2ee2c00ee260ad0f5728",
    "native_sprite_lru_cache.c": "75a99e15e6909f1fb5a34e1bba819d2555e81526",
    "esp_legacy_prerender_startup.c": "f4bdcf385ed74ee78e05708d46e79c45d0cb73d9",
}


def git_blob(source):
    raw = source.encode("utf-8")
    return hashlib.sha1(b"blob " + str(len(raw)).encode() + b"\0" + raw).hexdigest()


for name, old_sha in BASELINE.items():
    current = (SRC / name).read_text(encoding="utf-8")
    host_header = ("#if !defined(DOOMRPG_ESP32) || "
                   "defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)\n"
                   "#include <SDL.h>\n#endif\n")
    # Native firmware skips this compatibility-only header entirely. Historical
    # host oracles may compile without -DDOOMRPG_ESP32 and need desktop SDL
    # struct typedefs from the original source.
    assert current.startswith(host_header), name
    assert current.count("#include <SDL.h>") == 1, name
    assert not re.search(r"\bSDL_[A-Za-z0-9_]+\b",
                         current[len(host_header):]), name
    # RC17 retired only the two RNG linker entry-name aliases. Rebuild the
    # pre-RC17 bytes for this ONE frozen historical Git SHA; never move SHA
    # targets or apply a permissive source comparison.
    from arch_rc17_history import restore_pre_rc17
    if name == "esp_native_gameplay_monster_movement_probe.c":
        from game_ai14_no_move_publish_history import restore_pre_no_move_publish
        current = restore_pre_no_move_publish(name, current.encode("utf-8")).decode("utf-8")
        from perf_game_p1_history import restore_pre_perf_game_p1_movement_probe
        current = restore_pre_perf_game_p1_movement_probe(current)
    if name == "esp_native_rng_replay_guard.c":
        replay_close = "/* Replay uses the same scoped reservation as a speculative attack. Do not\n * downgrade a crossed refill to a 1s lease until the world transaction closes.\n * Failed closure restores the exact table and keeps the reserved next table. */\nint EspNativeRngReplayGuard_finishAttackReplay(\n    Random_t* liveRandom, const Random_t* before,\n    const Random_t* expectedAfter, int commit) {\n    int crossed, valid;\n    if (liveRandom == NULL || before == NULL ||\n        rngReplayGuard.attackProbeActive == 0U ||\n        rngReplayGuard.attackProbeRandom != liveRandom) return 0;\n    crossed = rngReplayGuard.attackProbeRefilled != 0U;\n    valid = rngReplayGuard.attackProbeFailed == 0U &&\n        (!crossed || (rngReplayGuard.probeReserved != 0U &&\n                     rngReplayGuard.probeReservedRand == liveRandom));\n    if (!commit || expectedAfter == NULL || !valid ||\n        memcmp(liveRandom, expectedAfter, sizeof(*liveRandom)) != 0) {\n        *liveRandom = *before;\n        valid = EspNativeRngReplayGuard_endAttackProbe(liveRandom, before);\n        return !commit && valid;\n    }\n    rngReplayGuard.attackProbeActive = 0U;\n    rngReplayGuard.attackProbeRandom = NULL;\n    rngReplayGuard.attackProbeRefilled = 0U;\n    rngReplayGuard.attackProbeFailed = 0U;\n    if (crossed) {\n        rngReplayGuard.probeReserved = 0U;\n        rngReplayGuard.probeReservedRand = NULL;\n        rngReplayGuard.valid = 0U;\n        rngReplayGuard.validUntilMs = 0U;\n    }\n    return 1;\n}\n\n"
        assert current.count(replay_close) == 1, "P1b replay-close drift"
        current = current.replace(replay_close, "", 1)
    if name == "esp_doomrpg_process_rng.c":
        # P1e adds only runner-exclusive hidden-state accessors. Recover
        # the exact preceding provider, never change the frozen Git SHA.
        suffix = "\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n/* Exclusive runner lease only. Production never snapshots or seeds these\n * hidden globals; the real refill algorithm above is unchanged. */\nvoid EspNativeProcessRng_cydTestReadHidden(uint32_t state[2]) {\n    state[0]=_seed;\n    state[1]=(uint32_t)resetRand;\n}\nvoid EspNativeProcessRng_cydTestWriteHidden(const uint32_t state[2]) {\n    _seed=state[0];\n    resetRand=(int)state[1];\n}\n#endif\n"
        assert current.endswith(suffix) and current.count(suffix) == 1, "P1e RNG fixture drift"
        current = current[:-len(suffix)]
    historical = restore_pre_rc17(name, current)
    restored = "#include <SDL.h>\n" + historical[len(host_header):]
    assert git_blob(restored) == old_sha, name
    assert '#include "DoomRPG.h"' in current, name

# The real legacy structures are natively self-contained in the production
# profile. SDL-specific members are already guarded out; this test intentionally
# does not include SDL.h, nor mock either header.
native = r"""
#include <stdint.h>
#include "DoomRPG.h"
#include "Render.h"
static EspNativeTexture* texture(Image_t* image) {
    return image->imgBitmap;
}
int main(void) {
    Image_t image = {0};
    EspNativeRect r = {0, 20, 160, 80};
    return texture(&image) == 0 && r.w == 160 && r.h == 80 ? 0 : 1;
}
"""
with tempfile.TemporaryDirectory(prefix="doomrpg-sdl-f20-") as folder:
    code = Path(folder) / "native.c"
    executable = Path(folder) / "native"
    code.write_text(native, encoding="utf-8")
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                    "-DDOOMRPG_ESP32=1", "-I", str(ROOT / "ESP32/include"),
                    "-I", str(ROOT / "src"), str(code), "-o",
                    str(executable)], check=True, cwd=ROOT)
    subprocess.run([str(executable)], check=True, cwd=ROOT)

print("SDL-F20 PASS: eight exact Git blobs, eight SDL.h native-compile guards; "
      "native DoomRPG/Render headers compile and execute without SDL.h")
