#!/usr/bin/env python3
"""SDL-F25: four compiled native monster-combat TUs stop importing SDL.h.

Only the first direct include gets a host/geometry guard. The original whole
C files are recovered from exact Git blobs. ARCH-RC7 permits only one
explicit projection include and two projected getter calls in combat, and
reconstructs the original bytes before verifying the historic SHA.
The existing real attack timeline
host C oracle and PlatformIO/ELF audits remain mandatory CI gates.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "ESP32/src"
BEFORE = {
    "esp_native_gameplay_monster_active_sequence.c": "3d3a1b3433c688a81f2c68326573d2820f825d5f",
    "esp_native_gameplay_monster_attack_visual.c": "5efa3429e745d68ef319927a6c7a9ea19097b821",
    "esp_native_gameplay_monster_combat.c": "9337b170163d43f6b16efc8b1fc17f409d9ab223",
    "esp_native_gameplay_monster_retaliation.c": "7693d7c031fe1df985a9f844befa6df810e971ba"
}
HOST_GUARD = ("#if !defined(DOOMRPG_ESP32) || "
              "defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)\n"
              "#include <SDL.h>\n"
              "#endif\n")


def git_blob(data: bytes) -> str:
    return hashlib.sha1(
        b"blob " + str(len(data)).encode() + b"\0" + data
    ).hexdigest()


def source_gate() -> None:
    for name, sha in BEFORE.items():
        data = (SRC / name).read_bytes()
        from native_projectile_profile_history import restore_pre_native_projectile_profile
        data = restore_pre_native_projectile_profile(name, data)
        from native_immediate_revival_history import restore_pre_native_immediate_revival
        data = restore_pre_native_immediate_revival(name, data)
        from subtype10_generic_fallback_history import restore_pre_subtype10_generic_fallback
        data = restore_pre_subtype10_generic_fallback(name, data)
        from game_ai14_subtype10_p3b_b3_history import restore_pre_subtype10_p3b_b3
        data = restore_pre_subtype10_p3b_b3(name, data)
        from game_ai14_subtype10_p2f_history import restore_pre_subtype10_p2f
        data = restore_pre_subtype10_p2f(name, data)
        from game_ai14_subtype10_p2d_history import restore_pre_subtype10_p2d
        data = restore_pre_subtype10_p2d(name, data)
        from game_ai14_subtype10_p2b_history import restore_pre_subtype10_p2b
        data = restore_pre_subtype10_p2b(name, data)
        from game_ai14_subtype10_p2a_history import restore_pre_subtype10_p2a
        data = restore_pre_subtype10_p2a(name, data)
        from game_ai14_subtype10_p1e_history import restore_pre_subtype10_p1e
        data = restore_pre_subtype10_p1e(name, data)
        from game_ai14_subtype10_p1d_history import restore_pre_subtype10_p1d
        data = restore_pre_subtype10_p1d(name, data)
        if name == "esp_native_gameplay_monster_active_sequence.c":
            # Reverse exactly the three P1b runner-only additions, before
            # older PERF-GAME history. Original source SHA stays unchanged.
            for new, old in (
                ("#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n#include \"cyd_test_crate_rng.h\"\n#endif\n".encode("ascii"), "".encode("ascii")),
                ("        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI\n#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n            && !CydTestCrateRng_subtype10AttackArmed(spriteIndex)\n#endif\n            ) {".encode("ascii"), "        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI) {".encode("ascii")),
                ("#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n        if (monster->subtype == ACTIVESEQ_SUBTYPE_SPECIAL_AI)\n            memberStatus = EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(\n                doomRpg,spriteIndex) ? ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED\n                                    : ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;\n        else\n#endif\n".encode("ascii"), "".encode("ascii")),
            ):
                assert data.count(new)==1, "P1b active-sequence drift"
                data=data.replace(new,old,1)
        if name == "esp_native_gameplay_monster_combat.c":
            from game_combat_multiloop_history import restore_pre_multiloop
            data = restore_pre_multiloop(data)
        from game_ai14_barrel_weapon_history import restore_pre_barrel_weapon
        data = restore_pre_barrel_weapon(name, data)
        from game_ai14_no_move_turn_history import restore_pre_no_move_turn
        data = restore_pre_no_move_turn(name, data)
        from game_ai14_enemy_barrel_history import restore_pre_enemy_barrel
        data = restore_pre_enemy_barrel(name, data)
        prefix = HOST_GUARD.encode("ascii")
        assert data.startswith(prefix), f"{name}: lost host/geometry include"
        assert data.count(b"#include <SDL.h>") == 1, name
        original = b"#include <SDL.h>\n" + data[len(prefix):]
        if name == "esp_native_gameplay_monster_active_sequence.c":
            from perf_game_p1_history import restore_pre_perf_game_p1_active_sequence
            original = restore_pre_perf_game_p1_active_sequence(
                original.decode("utf-8")).encode("utf-8")
        from arch_rc21_history import restore_pre_rc21
        original = restore_pre_rc21(name, original)
        from arch_rc20_history import restore_pre_rc20
        original = restore_pre_rc20(name, original)
        from arch_rc13_history import restore_pre_rc13
        original = restore_pre_rc13(name, original)
        if name == "esp_native_gameplay_monster_combat.c":
            # Restore the exact bounded P1 changes before older audio inverses.
            from game_ai14_a2_direct_death_combat_history import restore_pre_direct_death_combat
            original = restore_pre_direct_death_combat(original)
            from game_ai14_a2_terminal_splash_history import restore_pre_ai14_terminal_splash, COMBAT
            original = restore_pre_ai14_terminal_splash(original, COMBAT)
            from monster_death_p1_history import restore_pre_monster_death_p1
            original = restore_pre_monster_death_p1(
                original.decode("utf-8")).encode("utf-8")
        if name == "esp_native_gameplay_monster_combat.c":
            # The barrel splash audio addition must be stripped EXACTLY;
            # do not accept any changed original monster-combat bytes.
            from audio_barrel_splash_history import restore_pre_barrel_splash_audio
            original = restore_pre_barrel_splash_audio(name, original)
        from audio_monster_sfx_history import restore_pre_monster_sfx
        original = restore_pre_monster_sfx(name, original.decode("utf-8")).encode("utf-8")
        if name == "esp_native_gameplay_monster_combat.c":
            # SDL-F25's historical identity remains checked byte-for-byte,
            # reversing ONLY the three intentional ARCH-RC7 call-boundary
            # edits. Any other source drift still invalidates the old SHA.
            addition = b'#include "esp_native_gameplay_projection_overlay.h"\n'
            assert original.count(addition) == 1, "RC7 combat include drifted"
            original = original.replace(addition, b"", 1)
            pairs = (
                (b"EspNativeGameplayProjectionOverlay_getVisualState(",
                 b"EspNativeGameplayActionEngine_getVisualState("),
                (b"EspNativeGameplayProjectionOverlay_getEntity(",
                 b"EspNativeGameplayActionEngine_getEntity("),
            )
            for updated, historic in pairs:
                assert original.count(updated) == 1, "RC7 combat call drifted"
                original = original.replace(updated, historic, 1)
        assert git_blob(original) == sha, f"{name}: C implementation changed"
        body = data[len(prefix):].decode("utf-8")
        # A removal of SDL.h is only safe while the actual compiled body
        # imports neither SDL-specific types nor SDL function/memory aliases.
        active = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "", body)
        assert not re.search(
            r"\b(?:SDL_[A-Za-z0-9_]+|SDLCALL|SDLK_[A-Za-z0-9_]+|Uint(?:8|16|32))\b",
            active), name
        assert '#include "DoomRPG.h"' in body, name
    print("SDL-F25 PASS sources: 4 exact pre-F25 blobs restored "
          "(RC7 combat inclusion/2 calls strictly reversed); SDL.h gating intact")


def header_probe() -> None:
    # The true first-file header prefix is compiled in all three modes.
    # Native must compile the original DoomRPG/Render types without SDL.h;
    # host and geometry-oracle retain their historic SDL ABI.
    code = HOST_GUARD + r"""
#include <stdint.h>
#include "DoomRPG.h"
#include "Render.h"
#if EXPECT_SDL
#ifndef DOOMRPG_ESP32_SDL_H
#error "host/geometry lost its original SDL.h ABI"
#endif
#else
#ifdef DOOMRPG_ESP32_SDL_H
#error "native path imported SDL.h transitively"
#endif
_Static_assert(sizeof(EspNativeRect) == sizeof(int) * 4,
               "native rectangle layout changed");
#endif
int main(void) {
    Image_t image = {0};
    Render_t render = {0};
    (void)image;
    (void)render;
    return 0;
}
"""
    with tempfile.TemporaryDirectory(prefix="sdl-f25-monster-") as d:
        directory = Path(d)
        source = directory / "probe.c"
        exe = directory / "probe"
        source.write_text(code, encoding="utf-8")
        base = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                "-I", str(ROOT / "ESP32/test/oracles"),
                "-I", str(ROOT / "ESP32/include"),
                "-I", str(ROOT / "src")]
        variants = (
            ("native", ["-DDOOMRPG_ESP32=1", "-DEXPECT_SDL=0"]),
            ("host", ["-DEXPECT_SDL=1"]),
            ("geometry", ["-DDOOMRPG_ESP32=1",
                          "-DDOOMRPG_ESP32_GEOMETRY_ORACLE=1",
                          "-DEXPECT_SDL=1"]),
        )
        for label, flags in variants:
            subprocess.run(base + flags + [str(source), "-o", str(exe)],
                           check=True)
            subprocess.run([str(exe)], check=True)
            print(f"SDL-F25 PASS C11 {label}: real DoomRPG/Render headers, "
                  "expected SDL ABI boundary")


def compiled_profile(profile: str) -> None:
    elf = ROOT / "ESP32/.pio/build" / profile / "firmware.elf"
    db = ROOT / "ESP32/compile_commands.json"
    assert elf.is_file(), f"{profile}: no firmware ELF"
    assert db.is_file(), f"{profile}: no PlatformIO compiledb"
    units = {Path(x["file"]).name for x in
             json.loads(db.read_text(encoding="utf-8"))}
    for name in BEFORE:
        assert name in units, f"{profile}: missing compiled {name}"
    assert "esp32_sdl.cpp" not in units, profile
    assert "esp32_bmp.cpp" not in units, profile
    print(f"SDL-F25 PASS compiledb {profile}: 4 true C TUs, "
          "no legacy SDL shim/BMP TUs; existing ELF audits mandatory")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", choices=(
        "esp32-cyd", "esp32-cyd-bringup", "esp32-cyd-trace"))
    opts = parser.parse_args()
    source_gate()
    if opts.profile:
        compiled_profile(opts.profile)
    else:
        header_probe()


if __name__ == "__main__":
    main()
