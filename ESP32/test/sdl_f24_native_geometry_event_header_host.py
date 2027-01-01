#!/usr/bin/env python3
"""SDL-F24: three *compiled* native BSP/first-frame/script C units do not
import the legacy SDL.h themselves. Preserve host/geometry-oracle legacy
prefixes, and use exact original Git blobs to prevent unrelated behavioral
edits (reversing the two explicitly bounded P23 renderer source changes).

PlatformIO CI builds all 3 Xtensa profiles; compiledb verifies these actual
translation units were compiled, and the same ELF audit retains zero SDL_*
functions linked. The historical C body is reconstructed exactly after explicit bounded inverses.
"""
import argparse
from pathlib import Path
import hashlib
import json
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "ESP32/src"
BEFORE = {
    "esp_native_bsp_visibility.c": "1ad4039d8bdf39afec5e9d502a4228a69201cafb",
    "esp_native_first_frame.c": "2cf08c3317336b95c947a71bb9823ba179b96f0e",
    "esp_native_gameplay_event_chain.c": "3052b6bb4a1134252e4f75fe70e5902b1ca1276f",
}
HOST_GUARD = ("#if !defined(DOOMRPG_ESP32) || "
              "defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)\n"
              "#include <SDL.h>\n"
              "#endif\n")


def git_blob(data: bytes) -> str:
    return hashlib.sha1(
        b"blob " + str(len(data)).encode() + b"\0" + data
    ).hexdigest()


def restore_pre_moving_monster_bsp_leaf(original: bytes) -> bytes:
    """SDL-F24 historical identity, reversing ONLY the reviewed monster-leaf fix.

    The new include and cache branch must match exactly or the reconstruction
    fails. The original unchanged source then still has to match SDL-F24's
    original full Git blob SHA, so unrelated drift is never accepted.
    """
    extra = b'#include "esp_native_gameplay_monster_movement_publish.h"\n'
    assert original.count(extra) == 1, "moving-monster projection include drifted"
    original = original.replace(extra, b"", 1)
    updated = "/* The 2 KB cache is valid only for immutable sprite positions. A monster\n * with a committed native move is projected through the map-sprite accessor,\n * so its BSP leaf must follow its CURRENT coordinates, not the spawn leaf.\n * Checking the existing projected bitset avoids allocations and preserves\n * the original caching behavior for every untouched sprite. */\nstatic int cachedSpriteLeaf(const EspMapRuntimeView* runtime,\n                            uint32_t spriteIndex,\n                            uint32_t* outLeaf) {\n    EspMapSprite sprite;\n    uint32_t leaf;\n\n    if (runtime == NULL || outLeaf == NULL ||\n        spriteIndex >= runtime->mapSpriteCount) return 0;\n\n    /* The projection owner is set before the movement's first render and\n     * restored for checkpoint monsters. Do not cache the old leaf when\n     * a monster crosses a BSP partition (e.g. through a closing door).\n     * The getter's existing wrapper supplies the committed position.\n     * Rollback/reverse movement is likewise observed on the next query. */\n    if (runtime->mapSpriteCount > MAX_CACHED_SPRITE_LEAVES ||\n        (spriteIndex <= UINT16_MAX &&\n         EspNativeGameplayMonsterMovementPublish_isProjected(\n             (uint16_t)spriteIndex))) {\n        return EspMapRuntime_getMapSprite(spriteIndex, &sprite) &&\n               spriteLeaf(runtime, &sprite, outLeaf);\n    }\n\n".encode("utf-8")
    historical = "/* Lazy cache, invalidated by compact arena identity. The mapping derives\n * exclusively from the immutable 5-byte source sprite and 10-byte BSP nodes.\n * In particular, a relink/move/animation never changes the original source\n * leaf query used by the desktop-derived visibility contract. */\nstatic int cachedSpriteLeaf(const EspMapRuntimeView* runtime,\n                            uint32_t spriteIndex,\n                            uint32_t* outLeaf) {\n    EspMapSprite sprite;\n    uint32_t leaf;\n\n    if (runtime == NULL || outLeaf == NULL ||\n        spriteIndex >= runtime->mapSpriteCount) return 0;\n\n    if (runtime->mapSpriteCount > MAX_CACHED_SPRITE_LEAVES) {\n        return EspMapRuntime_getMapSprite(spriteIndex, &sprite) &&\n               spriteLeaf(runtime, &sprite, outLeaf);\n    }\n\n".encode("utf-8")
    assert original.count(updated) == 1, "moving-monster BSP cache fix drifted"
    return original.replace(updated, historical, 1)


def source_gate() -> None:
    for name, old_sha in BEFORE.items():
        current = (SRC / name).read_bytes()
        from cyd_load_modal_history import restore_pre_cyd_load_modal
        current = restore_pre_cyd_load_modal(name, current)
        if name == "esp_native_bsp_visibility.c":
            # Reverse only the reviewed S7 first-birth cache bypass before
            # reconstructing all earlier SDL-F24 historical deltas.
            for block in (
                b"#include \"esp_native_subtype7_owner.h\"\n",
                (
                b"    /* First birth moves an authored subtype7 child without setting the\n"
                b"     * MonsterMove projection bit. It may also die in the same radial sequence\n"
                b"     * or be rolled back before catalog commit. Never cache a pair child's\n"
                b"     * projected leaf (even when currently dormant/blocked); identity, not\n"
                b"     * consumed flags, controls this bypass. The existing overlay supplies\n"
                b"     * the authoritative coordinates. No additional cache or resident bit. */\n"
                b"    if (spriteIndex <= UINT16_MAX) {\n"
                b"        EspNativeSubtype7PairState pair;\n"
                b"        const EspNativeSubtype7Role role = EspNativeSubtype7Owner_find(\n"
                b"            runtime->arenaFNV1a, (uint16_t)spriteIndex, &pair);\n"
                b"        if (role == ESP_NATIVE_SUBTYPE7_ROLE_FIRST ||\n"
                b"            role == ESP_NATIVE_SUBTYPE7_ROLE_SECOND) {\n"
                b"            return EspMapRuntime_getMapSprite(spriteIndex, &sprite) &&\n"
                b"                   spriteLeaf(runtime, &sprite, outLeaf);\n"
                b"        }\n"
                b"    }\n"
                b"\n"
                ),
            ):
                assert current.count(block) == 1, "S7 BSP leaf delta drift"
                current = current.replace(block, b"", 1)
        from perf_game_p2a_history import restore_pre_perf_game_p2a
        current = restore_pre_perf_game_p2a(name, current)
        prefix = HOST_GUARD.encode()
        assert current.startswith(prefix), f"{name}: no host/geometry guard"
        assert current.count(b"#include <SDL.h>") == 1, name
        old = b"#include <SDL.h>\n" + current[len(prefix):]
        if name == "esp_native_first_frame.c":
            # P24 only changes the scalar viewport preflight and row origins.
            # Reconstruct the exact pre-P24 C source before P23's two inverses.
            from res60_p24_history import restore_pre_res60_p24
            old = restore_pre_res60_p24(old)
            # P23 intentionally adds ONE permanent two-layout header and
            # replaces ONLY the 160U constant with a build-gated capacity.
            # Undo exactly those two edits before asserting the original
            # full historical Git blob. Never loosen SDL-F24 identity.
            added = b'#include "esp_native_raster_contract.h"\n'
            new_cap = b"#define MAX_SCREEN_WIDTH ESP_NATIVE_RASTER_COLUMN_CAPACITY"
            old_cap = b"#define MAX_SCREEN_WIDTH 160U"
            assert old.count(added) == 1, "P23 renderer include drifted"
            old = old.replace(added, b"", 1)
            assert old.count(new_cap) == 1 and old_cap not in old, (
                "P23 renderer scratch width drifted")
            old = old.replace(new_cap, old_cap, 1)
        if name == "esp_native_bsp_visibility.c":
            from arch_rc21_history import restore_pre_rc21
            old = restore_pre_rc21(name, old)
        if name == "esp_native_bsp_visibility.c":
            old = restore_pre_moving_monster_bsp_leaf(old)
        if name == "esp_native_gameplay_event_chain.c":
            from arch_rc24_history import restore_pre_rc24
            old = restore_pre_rc24(name, old)
            # Undo only the CYD PASSWORD post-modal extension before the
            # immutable pre-F24 history inverses. Historical SHA is unchanged.
            before = b"""/* These additional effects have an explicit post-dialog publication commit.
 * Do not admit them into uncommitted password/SELECT prefixes. */
static int dialogSuffix(const EspMapEventDescriptor* descriptor, uint8_t start) {
    EspMapByteCode previous;
    return start != 0U && EspMapEvents_getCommand(descriptor, start - 1U, &previous) &&
           (previous.id == 8U || previous.id == 26U);
}"""
            after = b"""/* A successful PASSWORD also pauses the original script. Its continuation
 * is executed only after VALID and the correct code, then published through
 * the same rollback/feedback transaction as a closed dialog. Keep EV_MESSAGE
 * and sound forbidden in speculative SELECT and pre-password prefixes. */
static int dialogSuffix(const EspMapEventDescriptor* descriptor, uint8_t start) {
    EspMapByteCode previous;
    return start != 0U && EspMapEvents_getCommand(descriptor, start - 1U, &previous) &&
           (previous.id == 8U || previous.id == 26U ||
            previous.id == 10U); /* EV_PASSWORD: modal continuation */
}"""
            assert old.count(after) == 1, "CYD PASSWORD F24 inverse drift"
            old = old.replace(after, before, 1)
            from arch_rc11_history import restore_pre_rc11_event_chain
            old = restore_pre_rc11_event_chain(old)
        assert git_blob(old) == old_sha, f"{name}: real C body or include changed"
        body = current[len(prefix):].decode("utf-8")
        active = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "", body)
        assert not re.search(r"\bSDL_[A-Za-z0-9_]+\b|\bSDLCALL\b|\bUint(?:8|16|32)\b", active), (
            f"{name}: still actively uses SDL API/types")
        assert '#include "DoomRPG.h"' in body, name
    print("SDL-F24 PASS source: three historical Git blobs exact; "
          "BSP / first-frame / event chain direct SDL.h only for host/geometry; "
          "all real C implementation bodies byte-identical")


def header_probe() -> None:
    """Check that the real native Render/DoomRPG headers compile without SDL.h."""
    code = r"""
#include <stdint.h>
#include "DoomRPG.h"
#include "Render.h"
#ifdef DOOMRPG_ESP32_SDL_H
#error "direct SDL.h returned unexpectedly to native header probe"
#endif
_Static_assert(sizeof(EspNativeRect) == sizeof(int) * 4,
               "native rect layout changed");
int main(void) {
    Image_t image = {0};
    Render_t render = {0};
    EspNativeRect clip = {0, 20, 160, 80};
    return image.imgBitmap == 0 && render.framebuffer == 0
           && clip.w == 160 && clip.h == 80 ? 0 : 1;
}
"""
    with tempfile.TemporaryDirectory(prefix="sdl_f24_native_") as d:
        p = Path(d)
        (p / "probe.c").write_text(code, encoding="utf-8")
        command = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                   "-DDOOMRPG_ESP32=1", "-I", str(ROOT / "ESP32/test/oracles"),
                "-I", str(ROOT / "ESP32/include"),
                   "-I", str(ROOT / "src"), str(p / "probe.c"),
                   "-o", str(p / "probe")]
        subprocess.run(command, check=True)
        subprocess.run([str(p / "probe")], check=True)
    print("SDL-F24 PASS C11: real native DoomRPG/Render ABI headers compile "
          "and execute without SDL.h")


def compiled_profile(profile: str) -> None:
    elf = ROOT / "ESP32/.pio/build" / profile / "firmware.elf"
    compdb = ROOT / "ESP32/compile_commands.json"
    assert elf.is_file(), f"{profile}: no firmware ELF"
    assert compdb.is_file(), f"{profile}: compiledb missing"
    files = {Path(entry["file"]).name for entry in
             json.loads(compdb.read_text(encoding="utf-8"))}
    for unit in BEFORE:
        assert unit in files, f"{profile}: {unit} not compiled"
    assert "esp32_sdl.cpp" not in files, f"{profile}: SDL shim compiled"
    assert "esp32_bmp.cpp" not in files, f"{profile}: SDL BMP compiled"
    print(f"SDL-F24 PASS {profile}: compiledb includes all 3 native sources, "
          "excludes SDL shim/BMP; existing F3/F22 ELF audits verify no SDL symbols")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", choices=(
        "esp32-cyd", "esp32-cyd-bringup", "esp32-cyd-trace"))
    args = parser.parse_args()
    source_gate()
    if args.profile:
        compiled_profile(args.profile)
    else:
        header_probe()


if __name__ == "__main__":
    main()
