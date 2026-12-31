#!/usr/bin/env python3
"""SDL-F26: five compiled monster movement/state TUs plus their RNG replay
header no longer import SDL.h in native firmware. Keep desktop/geometry-oracle
ABI intact, restore *exact* pre-F26 Git blob contents, and check actual native
headers with a compiler. ELF/compiledb checks are run for each CYD profile.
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
HEADER = ROOT / "ESP32/include/esp_native_rng_replay_guard.h"
BEFORE = {
    "esp_native_gameplay_monster_movement.c": "593140ab6737e0034c3cd7cb4c0da289ef67e0e0",
    "esp_native_gameplay_monster_movement_publish.c": "c5df65702973409928dab3a466d0e57182d358d2",
    "esp_native_gameplay_monster_three_goal_turn.c": "29fc86f16578de50de7e5dd7a5d0233cee779d20",
    "esp_native_gameplay_monster_turn.c": "ce81c39d4097154ffe6ce5f30182d59985a29840",
    "esp_native_gameplay_monster_state.c": "5932839b2583157a20610328050eba45e5d7dd7a"
}
HEADER_BEFORE = "be4dbd482abdeef36abebad78b69d7c6caa9accc"
HOST_GUARD = ("#if !defined(DOOMRPG_ESP32) || "
              "defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)\n"
              "#include <SDL.h>\n"
              "#endif\n")


def git_blob(data: bytes) -> str:
    return hashlib.sha1(
        b"blob " + str(len(data)).encode() + b"\0" + data
    ).hexdigest()


def source_gate() -> None:
    guard = HOST_GUARD.encode("ascii")
    for name, sha in BEFORE.items():
        current = (SRC / name).read_bytes()
        from native_projectile_profile_history import restore_pre_native_projectile_profile
        current = restore_pre_native_projectile_profile(name, current)
        from native_immediate_revival_history import restore_pre_native_immediate_revival
        current = restore_pre_native_immediate_revival(name, current)
        from subtype10_generic_fallback_history import restore_pre_subtype10_generic_fallback
        current = restore_pre_subtype10_generic_fallback(name, current)
        from subtype10_world_fresh_history import restore_pre_subtype10_world_fresh
        current = restore_pre_subtype10_world_fresh(name, current)
        from game_ai14_subtype10_p2f_history import restore_pre_subtype10_p2f
        current = restore_pre_subtype10_p2f(name, current)
        from game_ai14_subtype10_p2c_history import restore_pre_subtype10_p2c
        current = restore_pre_subtype10_p2c(name, current)
        from game_ai14_subtype10_p2b_history import restore_pre_subtype10_p2b
        current = restore_pre_subtype10_p2b(name, current)
        from game_ai14_subtype10_p2a_history import restore_pre_subtype10_p2a
        current = restore_pre_subtype10_p2a(name, current)
        from game_ai14_subtype10_p1d_history import restore_pre_subtype10_p1d
        current = restore_pre_subtype10_p1d(name, current)
        if name == "esp_native_gameplay_monster_turn.c":
            # P1a adds only the bounded subtype10 preview. Reverse that
            # exact insertion, leaving the full historical proof intact.
            preview = "/* This leaf is deliberately not yet wired to ActiveSequence. The ordinary\n * weapon is identical in both variants, but the prospective pose alternates.\n * Use the real native combat and LOS leaves; do not publish their result.\n * The no-refill admission avoids creating a hidden generator reservation\n * until the eventual live prefix transaction owns its whole continuation. */\nint EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(\n    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,\n    EspNativeSubtype10Preview* out) {\n    const EspNativeGameplayMonsterRecord* m=\n        EspNativeGameplayMonsterState_find(spriteIndex);\n    const EspNativeGameplayPlayerState* player=\n        EspNativeGameplayPlayerState_view();\n    const EspPlayerViewState* v=EspPlayerView_view();\n    Random_t* rng=EspNativeProcessRng_live();\n    Random_t before;\n    EspNativeGameplayMonsterRecord alternate;\n    MonsterTurnRoll roll;\n    uint8_t type,sub;\n    uint16_t link,order;\n    int32_t x,y;\n    int64_t dx,dy;\n    int ok=0;\n    if(out==NULL)return 0;\n    memset(out,0,sizeof(*out));\n    if(doomRpg==NULL||m==NULL||!m->alive||m->subtype!=TURN_SUBTYPE_SPECIAL_AI||\n       m->alternateAttack>1U||player==NULL||!p1Health(player->param1)||\n       v==NULL||v->active!=1U||v->viewX!=v->destX||v->viewY!=v->destY||\n       v->viewAngle!=v->destAngle||rng==NULL||rng->nextRand<0||\n       rng->nextRand>RANDTABLESIZE-5||\n       !EspNativeGameplayMonsterActivation_isActive(spriteIndex)||\n       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order)||\n       type!=TURN_TYPE_ENEMY||sub!=m->subtype||!order||\n       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=\n         (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||\n       !tileCenter((uint16_t)(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),&x,&y))\n        return 0;\n    /* P1a is restricted to the direct, cardinal player target. */\n    dx=(int64_t)x-v->destX;\n    dy=(int64_t)y-v->destY;\n    if((dx!=0&&dy!=0)||(dx==0&&dy==0)||\n       dx*dx+dy*dy>65536||\n       !cardinalLosClear(x,y,v->destX,v->destY,spriteIndex))return 0;\n    before=*rng;\n    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;\n    alternate=*m;\n    out->alternateBefore=out->alternateAfter=m->alternateAttack;\n    out->specialByte=DoomRPG_randNextByte(rng);\n    out->draws=1U;\n    if(out->specialByte<84U){\n        out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_DEFER_CORPSE;\n        ok=1;\n    }else{\n        alternate.alternateAttack^=1U;\n        out->alternateAfter=alternate.alternateAttack;\n        out->weapon=monsterAttacks[(uint32_t)alternate.subtype*2U+\n                                  alternate.alternateAttack];\n        out->loops=monsterShots[alternate.subtype];\n        if(out->weapon==15U&&out->loops==1U){\n            out->aiByte=DoomRPG_randNextByte(rng);\n            ++out->draws;\n            if(out->aiByte>=217U){\n                out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE;\n                ok=1;\n            }else if(rollMonsterAttack(doomRpg,&alternate,player,out->weapon,\n                                       out->loops,&roll)){\n                out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK;\n                out->draws=(uint8_t)(out->draws+roll.rngCalls);\n                out->calcHit=roll.firstCalcHit;\n                out->damage=roll.totalDamage;\n                out->armorDamage=roll.totalArmorDamage;\n                out->hitLoops=roll.hitLoops;\n                out->missProjectileRng=(uint8_t)roll.missProjectileRngCalls;\n                ok=1;\n            }\n        }\n    }\n    ok=ok&&rng->nextRand==before.nextRand+(int)out->draws&&\n        memcmp(rng->randTable,before.randTable,RANDTABLESIZE)==0;\n    *rng=before;\n    if(!EspNativeRngReplayGuard_endAttackProbe(rng,&before)||!ok){\n        memset(out,0,sizeof(*out));\n        return 0;\n    }\n    return 1;\n}\n\n".encode("ascii")
            assert current.count(preview) == 1, "subtype10 P1a preview drift"
            current = current.replace(preview, b"", 1)
            live_attack = "#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER\n/* P1b physical admission: real ordered producer, bounded to the already\n * qualified direct-player, no-refill ordinary attack. Special selection,\n * movement are not yet owned. The existing retaliation/pain owner maps\n * weapon15 subtype10 to logical187. Only the diagnostic lease calls\n * this leaf, so no partial subtype10 AI is admitted in normal firmware. */\nint EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(\n    struct DoomRPG_s* doomRpg, uint16_t spriteIndex) {\n    EspNativeSubtype10Preview planned;\n    EspNativeGameplayMonsterRecord* m;\n    const EspNativeGameplayMonsterTurnView* delivered;\n    Random_t* rng=EspNativeProcessRng_live();\n    Random_t before, expected;\n    if(!syncOwner() || rng==NULL) return 0;\n    delivered=EspNativeGameplayMonsterActivation_turnView();\n    if(delivered==NULL || delivered->active!=1U ||\n       delivered->sourceArenaFNV1a!=turnOwner.view.sourceArenaFNV1a ||\n       delivered->attackProbes!=turnOwner.view.attackProbes ||\n       !EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(\n           doomRpg,spriteIndex,&planned) ||\n       planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK ||\n       planned.draws!=4U || planned.weapon!=15U || planned.loops!=1U)\n        return 0;\n    m=EspNativeGameplayMonsterState_findMutable(spriteIndex);\n    if(m==NULL || m->alternateAttack!=planned.alternateBefore) return 0;\n    /* The original special prefix and alternate toggle precede the ordinary\n     * attack. The existing retaliation owner replays ONLY the remaining\n     * ordinary AI and combat draws after presenting the attack pose. */\n    before=*rng;\n    expected=before;\n    ++expected.nextRand;\n    if(!EspNativeRngReplayGuard_beginAttackProbe(rng)) return 0;\n    if(DoomRPG_randNextByte(rng)!=planned.specialByte) {\n        (void)EspNativeRngReplayGuard_finishAttackReplay(rng,&before,NULL,0);\n        return 0;\n    }\n    if(!EspNativeRngReplayGuard_finishAttackReplay(rng,&before,&expected,1))\n        return 0;\n    m->alternateAttack=planned.alternateAfter;\n    turnOwner.movementGateStatus=0U;\n    ++turnOwner.view.attackProbes;\n    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;\n    printf(\"[SUBTYPE10] ATTACK-ARM probe=%u sprite=%u weapon=15 alt=%u->%u special=%u ai=%u hit=%u damage=%d armorDamage=%d prefixBytes=1 remainingBytes=3 impact9=existing-pain-owner\\n\",\n           (unsigned)turnOwner.view.attackProbes,(unsigned)spriteIndex,\n           (unsigned)planned.alternateBefore,(unsigned)planned.alternateAfter,\n           (unsigned)planned.specialByte,(unsigned)planned.aiByte,\n           (unsigned)planned.hitLoops,(int)planned.damage,(int)planned.armorDamage);\n    return 1;\n}\n#endif\n\n".encode("ascii")
            assert current.count(live_attack) == 1, "P1b live attack drift"
            current = current.replace(live_attack, b"", 1)
        from game_ai14_barrel_weapon_history import restore_pre_barrel_weapon
        current = restore_pre_barrel_weapon(name, current)
        from game_ai14_no_move_turn_history import restore_pre_no_move_turn
        current = restore_pre_no_move_turn(name, current)
        from game_ai14_no_move_publish_history import restore_pre_no_move_publish
        current = restore_pre_no_move_publish(name, current)
        from game_ai14_enemy_barrel_history import restore_pre_enemy_barrel
        current = restore_pre_enemy_barrel(name, current)
        from game_ai14_nav_history import restore_pre_navigation
        current = restore_pre_navigation(name, current)
        if name == "esp_native_gameplay_monster_three_goal_turn.c":
            from perf_game_p3i_history import restore_pre_p3i
            from perf_game_p3k_history import restore_pre_p3k_goal
            current = restore_pre_p3i(restore_pre_p3k_goal(current))
        from perf_game_p2a_history import restore_pre_perf_game_p2a
        current = restore_pre_perf_game_p2a(name, current)
        if name == "esp_native_gameplay_monster_state.c":
            # The original include follows four libc headers and one blank.
            anchor = b"\n#include <SDL.h>\n#include \"DoomRPG.h\""
            replacement = b"\n" + guard + b"#include \"DoomRPG.h\""
            assert current.count(replacement) == 1, name
            before = current.replace(replacement, anchor, 1)
            from arch_rc13_history import restore_pre_rc13
            before = restore_pre_rc13(name, before)
        else:
            assert current.startswith(guard), name
            before = b"#include <SDL.h>\n" + current[len(guard):]
        if name == "esp_native_gameplay_monster_turn.c":
            # RC8: exactly reverse only the two removed linker wrappers.
            new_hook = "/* RC8: explicit post-resource leaf, even on resource/action fatal return.\n * Match the former wrapper's observation and fail-closed activation order. */\nvoid EspNativeGameplayMonsterTurn_afterPlayerResourcesService(struct DoomRPG_s* doomRpg) {\n    observeAndProbe((DoomRPG_t*)doomRpg);\n    (void)EspNativeGameplayMonsterActivation_serviceTurn();\n}\n".encode("utf-8")
            old_wrappers = "/* Insert the turn owner immediately after the already-proven player-resource /\n * action-engine session leaf. The outer gib-FX session wrapper still runs after\n * this function and retains its independent presentation-expiry ownership. */\nvoid __wrap_EspNativeGameplayPlayerResources_sessionService(struct DoomRPG_s* doomRpg) {\n    __real_EspNativeGameplayPlayerResources_sessionService(doomRpg);\n    observeAndProbe((DoomRPG_t*)doomRpg);\n    (void)EspNativeGameplayMonsterActivation_serviceTurn();\n}\n\nvoid __wrap_EspNativeGameplayPlayerResources_sessionReset(void) {\n    EspNativeGameplayMonsterTurn_reset();\n    __real_EspNativeGameplayPlayerResources_sessionReset();\n}\n".encode("utf-8")
            old_protos = "void __real_EspNativeGameplayPlayerResources_sessionService(struct DoomRPG_s* doomRpg);\nvoid __real_EspNativeGameplayPlayerResources_sessionReset(void);\n\n".encode("utf-8")
            assert before.count(new_hook) == 1, "RC8 hook drift"
            assert before.count(b"static uint8_t p1Health(") == 1
            before = before.replace(new_hook, old_wrappers, 1)
            before = before.replace(b"static uint8_t p1Health(",
                                    old_protos + b"static uint8_t p1Health(", 1)
        if name == "esp_native_gameplay_monster_movement.c":
            from game_ai14_a4_p2_history import restore_first
            before = restore_first(before)
        if name == "esp_native_gameplay_monster_three_goal_turn.c":
            from game_ai14_a4_p3_history import restore_pre_a4_p3
            before = restore_pre_a4_p3(before)
            from game_ai14_a4_p2_history import restore_continuation_witness
            before = restore_continuation_witness(before)
            from game_ai14_a4_history import restore_pre_game_ai14_a4_p1
            before = restore_pre_game_ai14_a4_p1(before)
        if name in ("esp_native_gameplay_monster_movement.c",
                    "esp_native_gameplay_monster_three_goal_turn.c"):
            from perf_game_p1_history import restore_pre_perf_game_p1_geometry
            before = restore_pre_perf_game_p1_geometry(
                name, before.decode("utf-8")).encode("utf-8")
        assert git_blob(before) == sha, f"{name}: whole source body changed"
        assert current.count(b"#include <SDL.h>") == 1, name
        clean = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "",
                       current.decode("utf-8"))
        clean = clean.replace(HOST_GUARD, "")
        assert not re.search(
            r"\b(?:SDL_[A-Za-z0-9_]+|SDLCALL|SDLK_[A-Za-z0-9_]+|"
            r"SDL_Texture|SDL_Rect|SDL_RWops|Uint(?:8|16|32))\b",
            clean), name
        assert '#include "DoomRPG.h"' in clean, name

    header = HEADER.read_bytes()
    # Reverse only the exact P1b replay-close declaration for historical ABI.
    replay_close = "/* Close a replay started with beginAttackProbe after its consumer has\n * completed. On rollback or mismatch restore the exact pre-replay state\n * and keep any crossed refill reserved, even after a long visual delay.\n * Only an exact committed replay releases that reservation.\n * Caller owns the paired world transaction; no further draws after close. */\nint EspNativeRngReplayGuard_finishAttackReplay(\n    Random_t* liveRandom, const Random_t* before,\n    const Random_t* expectedAfter, int commit);\n\n".encode("ascii")
    assert header.count(replay_close) == 1
    header = header.replace(replay_close, b"", 1)
    assert header.count(guard) == 1
    assert header.count(b"#include <SDL.h>") == 1
    original = header.replace(guard, b"#include <SDL.h>\n", 1)
    assert git_blob(original) == HEADER_BEFORE, "RNG ABI header changed"
    assert b"EspNativeRngReplayGuard_beginProbeBoundary" in header
    print("SDL-F26 PASS source: 5 unchanged real monster C bodies, "
          "1 unchanged RNG ABI header; 6 exact historical Git blobs")


def header_probe() -> None:
    code = r"""
#include <stdint.h>
#include "esp_native_rng_replay_guard.h"
#include "Render.h"
#if EXPECT_SDL
#ifndef DOOMRPG_ESP32_SDL_H
#error "desktop/geometry SDL include lost"
#endif
#else
#ifdef DOOMRPG_ESP32_SDL_H
#error "native replay header imported SDL transitively"
#endif
_Static_assert(sizeof(EspNativeRect) == 4*sizeof(int),
               "native rectangle ABI drift");
#endif
_Static_assert(sizeof(Random_t) == 132, "original RNG ABI drift");
int main(void) {
    Random_t state = {0};
    return state.nextRand == 0 ? 0 : 1;
}
"""
    with tempfile.TemporaryDirectory(prefix="sdl-f26-rng-") as d:
        p = Path(d)
        source, exe = p / "probe.c", p / "probe"
        source.write_text(code, encoding="utf-8")
        base = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                "-I", str(ROOT / "ESP32/test/oracles"),
                "-I", str(ROOT / "ESP32/include"), "-I", str(ROOT / "src")]
        for mode, flags in (
            ("native", ["-DDOOMRPG_ESP32=1", "-DEXPECT_SDL=0"]),
            ("desktop", ["-DEXPECT_SDL=1"]),
            ("geometry", ["-DDOOMRPG_ESP32=1",
                           "-DDOOMRPG_ESP32_GEOMETRY_ORACLE=1",
                           "-DEXPECT_SDL=1"]),
        ):
            subprocess.run(base + flags + [str(source), "-o", str(exe)],
                           check=True)
            subprocess.run([str(exe)], check=True)
            print(f"SDL-F26 PASS C11 {mode}: actual native RNG/Render ABI")


def compiled_profile(profile: str) -> None:
    elf = ROOT / "ESP32/.pio/build" / profile / "firmware.elf"
    db = ROOT / "ESP32/compile_commands.json"
    assert elf.is_file(), f"{profile}: firmware ELF absent"
    assert db.is_file(), f"{profile}: compile_commands missing"
    paths = {Path(item["file"]).name for item in
             json.loads(db.read_text(encoding="utf-8"))}
    assert all(name in paths for name in BEFORE), (
        f"{profile}: monster movement/state TU missing", paths)
    assert "esp_native_rng_replay_guard.c" in paths, profile
    assert "esp32_sdl.cpp" not in paths, profile
    assert "esp32_bmp.cpp" not in paths, profile
    print(f"SDL-F26 PASS {profile}: five compiled C movement/state units, "
          "RNG replay TU compiled, shim/BMP absent; ELF SDL-F3 audit retained")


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
