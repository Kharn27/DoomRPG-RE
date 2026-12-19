#!/usr/bin/env python3
"""P0: compile the original decision/list/raise bodies in an isolated host fixture.

No native production code is linked. The fixture replaces external trace, path,
clock, sound and HUD services; RNG refill data are injected, not generated.
This is a behavioral reference for P1-P3, not native or hardware acceptance.
"""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
test = Path(__file__).resolve().parent

def read(name):
    return (root / "src" / name).read_text(encoding="utf-8")

def function(source, name):
    matches = list(re.finditer(r"^[A-Za-z_][^\n]*\b" + name + r"\([^\n]*\)\n\{", source, re.M))
    assert len(matches) == 1, (name, len(matches))
    start = matches[0].start()
    end = source.index("\n}", start) + 2
    return source[start:end]

entity, game, combat, ce, rng = map(read, (
    "Entity.c", "Game.c", "Combat.c", "CombatEntity.c", "DoomRPG.c"))
attacks = re.search(r"^byte monsterAttacks\[\]\s*=\s*\{[^}]+\};", ce, re.M)
assert attacks
ranges = re.findall(r"Weapon_initWeapon\(&combat->weaponInfo\[(\d+)\],\s*\d+,\s*\d+,\s*(\d+),", combat)
assert [int(i) for i, _ in ranges] == list(range(19))
range_setup = "\n".join(f"combat.weaponInfo[{i}].rangeMin = {v};" for i, v in ranges)
start = combat.index("else if (combat->attackerWeaponId == 18) {")
end = combat.index("\n\t\t\telse {", start)
raise_body = combat[start:end].replace("else if", "if", 1)
assert "Raise failed!" in raise_body and "Game_activate" in raise_body
pieces = [attacks.group(), function(rng, "DoomRPG_randNextByte")]
pieces += [function(game, n) for n in ("Game_findMapEntityXY",
    "Game_findMapEntityXYFlag", "Game_activate", "Game_deactivate",
    "Game_linkEntity", "Game_unlinkEntity")]
pieces += [function(ce, n) for n in ("CombatEntity_getHealth",
    "CombatEntity_getMaxHealth", "CombatEntity_getArmor",
    "CombatEntity_getMaxArmor", "CombatEntity_setHealth", "CombatEntity_setArmor")]
# Preserve the original pointer-low-byte animation arithmetic on 64-bit hosts.
# Only the explicit cast is adapted to avoid -Wpointer-to-int-cast.
continuation = function(entity, "Entity_aiMoveToGoal")
assert continuation.count("(byte)sprite->ent") == 2
continuation = continuation.replace("(byte)sprite->ent", "(byte)(uintptr_t)sprite->ent")
# Explicit original C operator precedence, without disabling -Werror.
assert continuation.count("sprite->info & 0xffffe1ffU | iVar4 << 9") == 1
continuation = continuation.replace("sprite->info & 0xffffe1ffU | iVar4 << 9",
    "(sprite->info & 0xffffe1ffU) | (iVar4 << 9)")
continuation = continuation.replace("int Entity_aiMoveToGoal(", "static int Original_aiMoveToGoal(", 1)
pieces += [function(entity, "Entity_attack"), continuation, function(entity, "Entity_aiThink"),
    function(entity, "Entity_trimCorpsePile")]
# P3b-b4a: preserve the real final entityDb wall replacement loop.
# Only the fixture wrapper supplies the surrounding local variables.
wall_start = game.index("\tfor (i = 0; i < (sizeof(game->entityDb) / sizeof(Entity_t*)); i++) {", game.index("void Game_loadMapEntities("))
wall_end = game.index("\n\tgame->entityMemory -=", wall_start)
wall_loop = game[wall_start:wall_end]
assert "render->mapFlags[i] & BIT_AM_WALL" in wall_loop
assert "game->entityDb[i] = &game->entities[0];" in wall_loop
assert re.search(r"^#define BIT_AM_WALL 1\s*$", read("DoomRPG.h"), re.M)
pieces += ["#define BIT_AM_WALL 1\nstatic void original_wall_pass(Game_t* game) {\n"
    "Render* render = game->doomRpg->render; unsigned i;\n" + wall_loop + "\n}"]
# Extract the actual ordinary enemy death visibility/sound/trim branch.
# Only the caller supplies the original locals and controlled sound leaves.
death = function(entity, "Entity_died")
start = death.index("if (entity->info & 0x20000) {")
end = death.index("Game_deactivate(entity->doomRpg->game, entity);", start)
death_branch = death[start:end].rstrip()
assert "Sound_playSound" in death_branch and "Entity_trimCorpsePile" in death_branch
pieces += ["static void originalDeathBranch(Entity_t* entity, Sprite_t* sprite) {\n"
    "int snd;\n" + death_branch + "\n}"]
pieces += ["static void resolve_raise(Combat_t* combat) {\n"
    "Sprite_t* sprite; char* msgBuff; Hud_t* hud = combat->doomRpg->hud;\n"
    "DoomCanvas_t* doomCanvas = combat->doomRpg->doomCanvas;\n"
    + raise_body + "\n}"]
with tempfile.TemporaryDirectory(prefix="subtype10-original-") as directory:
    d = Path(directory)
    (d / "legacy.inc").write_text("\n\n".join(pieces), encoding="utf-8")
    (d / "ranges.inc").write_text(range_setup, encoding="utf-8")
    exe = d / "oracle"
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
        "-I", str(d), str(test / "monster_subtype10_original_fixture.c"),
        "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

# P3b-b3 packed provenance leaf (actual native header, no legacy pose inference).
with tempfile.TemporaryDirectory(prefix="subtype10-death-origin-") as directory:
    exe = Path(directory) / "origin"
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
        "-I", str(root / "ESP32/include"),
        str(test / "monster_subtype10_death_origin_host.c"), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)


# P3b-b4b: compile actual new native line census translation unit and
# original definition/geometry fragments. No public renderer getter stub.
render = read("Render.c")
start = render.index("\t\tif ((line->flags & 512) != 0) {")
end = render.index("\n\t\tif (line->texture == 7)", start)
nudge = render[start:end]
start = game.index("\t\tent = EntityDef_lookup(game->doomRpg->entityDef, 305 + line->texture);")
end = game.index("\n\t\tif (ent) {", start)
definition = game[start:end]
start = game.index("\t\t\tx = line->vert1.x + ((line->vert2.x - line->vert1.x) / 2);", end)
end = game.index("\n\t\t\tGame_linkEntity(game, entity, x >> 6, y >> 6);", start)
placement = game[start:end]
assert "ent = game->entities[0].def;" in definition
assert "line->flags & 0x4000" in placement
wrapper = r"""
static int original_line(const EspMapLine* raw,uint16_t* tile,uint8_t* type){
    Line_t local={{raw->x1,raw->y1},{raw->x2,raw->y2},(int)raw->flags,raw->texture};
    Line_t* line=&local;
    Root root={0};Game g={0};Game* game=&g;
    g.doomRpg=&root;g.entities[0].def=&wallDef;
    EntityDef_t* ent;int x,y;
""" + nudge + "\n" + definition + "\n    if (!ent) return 0;\n" + placement + r"""
    assert(x>=0&&y>=0&&x<2048&&y<2048);
    *tile=(uint16_t)((y>>6)*32+(x>>6));*type=(uint8_t)ent->eType;
    return 1;
}
"""
with tempfile.TemporaryDirectory(prefix="subtype10-lines-") as directory:
    d = Path(directory)
    (d / "legacy_line.inc").write_text(wrapper, encoding="utf-8")
    exe = d / "lines"
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
        "-I", str(d), "-I", str(root / "ESP32/include"),
        str(test / "monster_subtype10_line_census_host.c"),
        str(root / "ESP32/src/esp_native_subtype10_line_census.c"),
        "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
