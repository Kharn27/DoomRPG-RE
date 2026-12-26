#!/usr/bin/env python3
"""P3b-b4f-b1: execute real sprite-composition and lazy-owner C bodies.

Controlled five-sprite fixture, not a PAK corpus or real gameplay transaction.
The original RC20 fixture remains intact. Public headers and actual production
bodies are compiled; external owner storage and service leaves are controlled.
No live provider admission, firmware change, or hardware claim.
"""
from pathlib import Path
import re
import subprocess
import tempfile

from native_topology_reads_boundary_host import extract, require, mutant

ESP = Path(__file__).resolve().parents[1]
SOURCES = {
    key: (ESP / "src" / name).read_text()
    for key, name in (
        ("base", "esp_map_sprite_topology.c"),
        ("crate", "esp_native_gameplay_crate_state.c"),
        ("action", "esp_native_gameplay_action_engine.c"),
        ("resources", "esp_native_gameplay_player_resources.c"),
        ("projection", "esp_native_gameplay_projection_overlay.c"),
        ("combat", "esp_native_gameplay_monster_combat.c"),
    )
}
SIGS = (
    ("base", "int EspMapSpriteTopology_getEntityBase("),
    ("crate", "static int rawDefinition("),
    ("crate", "static int allowedDrop("),
    ("crate", "static int targetTile("),
    ("crate", "static int targetsReady("),
    ("crate", "static int findRecord("),
    ("crate", "void EspNativeGameplayCrateState_reset("),
    ("crate", "int EspNativeGameplayCrateState_ensure("),
    ("crate", "int EspNativeGameplayCrateState_effectiveDefTile("),
    ("crate", "int EspNativeGameplayCrateState_applyEntity("),
    ("action", "static int removed("),
    ("action", "static int actionGetEntity("),
    ("action", "int EspNativeGameplayActionEngine_getEntity("),
    ("resources", "static int consumed("),
    ("resources", "int EspNativeGameplayPlayerResources_isConsumed("),
    ("projection", "int EspNativeGameplayProjectionOverlay_getEntity("),
    ("combat", "static int syncOwner("),
    ("combat", "int EspMapSpriteTopology_getEntity("),
)
DEFINES = {
    "base": ("ENTITY_SUBTYPE_MASK",),
    "crate": ("CRATE_ENTITY_TYPE", "CRATE_ENTITY_SUBTYPE",
              "CRATE_RESOURCE_WORLD", "CRATE_RESOURCE_INVENTORY",
              "CRATE_RESOURCE_AMMO", "CRATE_DEF_MASK", "CRATE_DEF_TILE_FLAG",
              "CRATE_DEF_TILE_BASE", "CRATE_MAX_SPRITES"),
    "combat": ("MONSTER_TYPE_ENEMY", "MONSTER_NO_SPRITE", "MONSTER_DEATH_MS",
               "STANDARD_WEAPON_DIRECT_MASK", "SPECIAL_DEATH_MASK"),
}


def macro(source, name):
    lines = source.splitlines()
    starts = [i for i, line in enumerate(lines)
              if re.match(r"^#define\s+" + name + r"\s", line)]
    require(len(starts) == 1, "missing or ambiguous macro " + name)
    i = starts[0]
    out = [lines[i]]
    while out[-1].endswith("\\"):
        i += 1
        out.append(lines[i])
    return "\n".join(out)


def execute(bodies, expected):
    with tempfile.TemporaryDirectory(prefix="subtype10-mutable-sprite-") as temp:
        d = Path(temp)
        (d / "mutable_sprite_defines.inc").write_text("\n".join(
            macro(SOURCES[owner], name)
            for owner, names in DEFINES.items() for name in names) + "\n")
        (d / "mutable_sprite_bodies.inc").write_text("\n\n".join(bodies) + "\n")
        exe = d / "fixture"
        subprocess.run(["cc", "-std=c11", "-O0", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
                        "-I", str(d), "-I", str(ESP / "include"),
                        str(ESP / "test/monster_subtype10_mutable_sprite_host.c"),
                        "-o", str(exe)], check=True)
        result = subprocess.run([str(exe)], cwd=d, capture_output=True, text=True)
        require((result.returncode == 0) == expected,
                "real-body fixture failed or mutant survived:\n" +
                result.stdout + result.stderr)
        if expected:
            print(result.stdout, end="")


def main():
    bodies = [extract(SOURCES[owner], sig) for owner, sig in SIGS]
    execute(bodies, True)
    changes = (
        (9, "~ESP_MAP_SPRITE_TOPOLOGY_ALIVE", "~ESP_MAP_SPRITE_TOPOLOGY_LINKED"),
        (13, "resources.view.sourceArenaFNV1a == runtime->arenaFNV1a",
         "1"),
        (15, "*outLinkOrder = 0U;", "*outLinkOrder = 99U;"),
        (16, "expirePain();", "(void)0;"),
        (16, "if (combatOwner.pending.active == 0U) (void)promoteDeathIfDue();",
         "(void)promoteDeathIfDue();"),
        (17, "!syncOwner()", "0"),
    )
    for index, old, new in changes:
        modified = list(bodies)
        modified[index] = mutant(modified[index], old, new)
        execute(modified, False)
    print("[SUBTYPE10-P3B-B4F-B1] PASS realBodies=%u mutantsRejected=%u "
          "fixture=controlled provider=INVALID" % (len(bodies), len(changes)))


if __name__ == "__main__":
    main()
