#!/usr/bin/env python3
"""P3b-b4c: exact original initial entityDb vs native raw BSP census.

The PAK is not generated or changed. Native base accessors and catalog are
compiled; original load/link/query/definition bodies are extracted verbatim.
External rendering, combat initialization and hardware services are stubs.
No live mutable occupation or resurrection admission.
"""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "ESP32/tools"))
from game_complete_script_p3_inventory import (  # noqa: E402
    MAPS, PROOF, PACK_SHA, name_hash, parse_bsp, parse_pack, require,
)

def read(name):
    return (ROOT / "src" / name).read_text(encoding="utf-8")

def function(source, name):
    matches = list(re.finditer(r"^[A-Za-z_][^\n]*\b" + name + r"\([^\n]*\)\n\{", source, re.M))
    require(len(matches) == 1, "original function " + name)
    start = matches[0].start()
    return source[start:source.index("\n}", start) + 2]

def fragments():
    game, render, defs = map(read, ("Game.c", "Render.c", "EntityDef.c"))
    drop = function(read("Entity.c"), "Entity_spawnDropItem")
    start = drop.index("    eSubType = entity->def->eSubType;")
    end = drop.index("    if (drop_eType != -1) {", start)
    classifier = drop[start:end]
    require(classifier.count("return;") == 1, "original drop early return")
    classifier = classifier.replace("return;", "return 0;")
    drop_oracle = """static int originalDropDefinition(uint32_t roll, byte subtype, int32_t parm, int* type, int* sub){
    struct DropDef {byte eSubType; int32_t parm;} def={subtype,parm};
    struct DropEntity {unsigned info; struct DropDef* def;} row={0,&def};
    struct DropEntity* entity=&row;
    int rnd=(int)roll,drop_eType,drop_eSubType;byte eSubType;
""" + classifier + "\n    *type=drop_eType;*sub=drop_eSubType;return drop_eType!=-1;\n}"
    # Retain the original draw-before-gate and flag update, now with
    # state carried across repeated deaths. The only adapted call is to
    # the deterministic real native RNG word fixture, not the classifier.
    draw = "    rnd = DoomRPG_randNextInt(&entity->doomRpg->random);"
    require(drop.count(draw) == 1 and drop.index(draw) < start,
            "original drop RNG ordering")
    stateful = drop[drop.index(draw):end].replace(draw, "    rnd = (int)hostDropOnceDraw();")
    stateful = stateful.replace("return;", "*info=entity->info; return 0;")
    drop_lifecycle = """extern uint32_t hostDropOnceDraw(void);
static int originalDropOnce(unsigned* info, byte subtype, int32_t parm, int* type, int* sub){
    struct DropDef {byte eSubType; int32_t parm;} def={subtype,parm};
    struct DropEntity {unsigned info; struct DropDef* def;} row={*info,&def};
    struct DropEntity* entity=&row;
    int rnd,drop_eType,drop_eSubType;byte eSubType;
    *type=-1;*sub=0;
""" + stateful + "\n    *info=entity->info;*type=drop_eType;*sub=drop_eSubType;return drop_eType!=-1;\n}"
    # Exact raise flag writes from Combat.c; activation also only sets its
    # active bit, and Game_linkEntity sets the linked flag. No drop-bit clear.
    combat = read("Combat.c")
    raise_start = combat.index("combat->curTarget->info |= 0x40000;")
    raise_end = combat.index("CombatEntity_setHealth", raise_start)
    flags = combat[raise_start:raise_end]
    require("combat->curTarget->info &= 0xfdffffff;" in flags,
            "original raise flag mask")
    raise_oracle = "static void originalRaiseFlags(unsigned* info){\n" + flags.replace("combat->curTarget->info", "*info") + "\n}"
    require("entity->info |= 0x80000;" in function(game, "Game_activate"),
            "original activation bit")
    require(re.search(r"^#define BIT_AM_WALL 1\s*$", read("DoomRPG.h"), re.M),
            "original wall bit")
    start = render.index("\t\tif ((line->flags & 512) != 0) {")
    end = render.index("\n\t\tif (line->texture == 7)", start)
    line = render[start:end]
    start = render.index("\t\tif ((mapSprite->info & 0x800000) != 0) {")
    end = render.index("\n\t\tRender_relinkSprite", start)
    sprite = render[start:end]
    # Exact raw sprite placement fragment, independent of the native adapter.
    # This diagnoses the existing owner's missing render nudge only.
    start = game.index("\t\t\t\tx = sprite->x;", game.index("void Game_loadMapEntities("))
    end = game.index("\n\t\t\t\tif ((sprite->info & 0x10000) == 0)", start)
    sprite_tile = game[start:end]
    link = function(game, "Game_linkEntity")
    # Guard the original unchecked array index in the isolated host fixture.
    link = link.replace("void Game_linkEntity(", "static void original_link(", 1)
    load = function(game, "Game_loadMapEntities")
    wall = "\tfor (i = 0; i < (sizeof(game->entityDb) / sizeof(Entity_t*)); i++) {"
    require(load.count(wall) == 1, "original wall pass anchor")
    # Explicit equivalent cast: the array size fits int; preserve -Werror.
    load = load.replace(wall, wall.replace("(sizeof(game->entityDb) / sizeof(Entity_t*))",
                                            "(int)(sizeof(game->entityDb) / sizeof(Entity_t*))"))
    trim = function(read("Entity.c"), "Entity_trimCorpsePile")
    require(trim.count("entity->doomRpg->game") == 2, "original trim game references")
    trim = trim.replace("void Entity_trimCorpsePile(Entity_t* entity,", "static void originalTrim(Game_t* game,")
    trim = trim.replace("entity->doomRpg->game", "game").replace("entity->doomRpg->render", "game->doomRpg->render")
    return "\n\n".join([
        "static void original_line_nudge(Line_t* line) {\n" + line + "\n}",
        "static void original_sprite_nudge(Sprite_t* mapSprite) {\n" + sprite + "\n}",
        "static unsigned original_sprite_tile(Sprite_t* sprite) {\nint x,y;\n" +
        sprite_tile + "\nassert(x>=0&&y>=0&&x<2048&&y<2048);\n"
        "return (unsigned)((y>>6)*32+(x>>6));\n}",
        function(defs, "EntityDef_find"), function(defs, "EntityDef_lookup"), link,
        """static void Game_linkEntity(Game_t* game, Entity_t* entity, int x, int y) {
    if (x<0 || x>=32 || y<0 || y>=32) {
        fprintf(stderr,"original link outside map: info=%x x=%d y=%d\\n",(unsigned)entity->info,x,y);
        abort();
    }
    original_link(game,entity,x,y);
}""",
        function(game, "Game_deactivate"), function(game, "Game_activate"), trim,
        function(game, "Game_findMapEntityXY"),
        function(game, "Game_findMapEntityXYFlag"), load,
        function(game, "Game_unlinkEntity"), function(game, "Game_performDoorEvent"),
        function(game, "Game_setLineLocked"), function(game, "Game_remove"), drop_oracle, drop_lifecycle, raise_oracle,
    ])

def lifecycle_combat_candidate(source):
    """Host-only candidate call-site routing; preserve frozen firmware sources.
    The actual direct/splash journal, RNG, pool and audio code remains linked.
    Exact anchors fail closed if the production translation unit changes.
    """
    # Replay the exact #523 TU for its historical synthetic call-site edits.
    # The current direct adapter is compiled by the two-PAK catalog fixture.
    from native_s7_history import restore_pre_s7
    source = restore_pre_s7("esp_native_gameplay_monster_combat.c",source.encode()).decode()
    edits = (
        ("static int prospectiveGib(",
         "static int hostLifecycleEffectiveGib(const EspNativeGameplayMonsterRecord*, int);\n"
         "static int prospectiveGib("),
        ("                                 pending.distance);\n            target->alive = 0U;",
         "                                 pending.distance);\n"
         "            gib = hostLifecycleEffectiveGib(&targetBefore, gib);\n"
         "            target->alive = 0U;"),
        ("            monster->alive = 0U;\n            recordDeathOrigin(monster, ESP_SUBTYPE10_DEATH_NORMAL);",
         "            const uint8_t gib = (uint8_t)hostLifecycleEffectiveGib(&before, 0);\n"
         "            monster->alive = 0U;\n"
         "            recordDeathOrigin(monster, gib ? ESP_SUBTYPE10_DEATH_GIB : ESP_SUBTYPE10_DEATH_NORMAL);"),
        ("                    runtime, &before, 0U, &rngCalls,",
         "                    runtime, &before, gib, &rngCalls,"),
        ("            combatOwner.deathSpriteIndex = before.spriteIndex;\n            combatOwner.deathFinalGib = 0U;",
         "            combatOwner.deathSpriteIndex = before.spriteIndex;\n            combatOwner.deathFinalGib = gib;"),
        ("            (uint8_t)((packed & MONSTER_SPLASH_AUDIO_DEATH_FLAG) != 0U),\n            0U);",
         "            (uint8_t)((packed & MONSTER_SPLASH_AUDIO_DEATH_FLAG) != 0U),\n"
         "            (uint8_t)(resource == 5091U && (packed & MONSTER_SPLASH_AUDIO_DEATH_FLAG) != 0U));"),
    )
    for before, after in edits:
        require(source.count(before) == 1, "lifecycle combat candidate anchor: " + before)
        source = source.replace(before, after)
    return source

def gib_fragments():
    # Exact current production predicate, not a second implementation.
    native = (ROOT / "ESP32/src/esp_native_gameplay_monster_combat.c").read_text()
    accessors = [re.search(r"^static uint8_t " + n + r"\([^\n]+$", native, re.M).group()
                 for n in ("p1Health", "p1MaxHealth", "p1Armor")]
    start = native.index("static int prospectiveGib(")
    end = native.index("\n}\n", start) + 2
    legacy = function(read("Combat.c"), "Combat_calcParticleIntensity")
    start_a = legacy.index("int a = ")
    end_a = legacy.index(";", start_a) + 1
    gate = legacy[legacy.index("if (a <= 0)", end_a):legacy.index("int i4", end_a)]
    inner = re.search(r"if \(i == 1 && .*?\) \{", gate).group()
    # Adapt only external field reads to equivalent packed native stats.
    def adapt(s):
        for old, new in (("CombatEntity_getHealth(&combat->curTarget->monster->ce)", "p1Health(p)"),
                         ("CombatEntity_getArmor(&combat->curTarget->monster->ce)", "p1Armor(p)"),
                         ("CombatEntity_getMaxHealth(&combat->curTarget->monster->ce)", "p1MaxHealth(p)"),
                         ("combat->damage", "damage"), ("combat->armorDamage", "armorDamage"),
                         ("combat->curTarget->def->eSubType", "subtype")):
            s = s.replace(old, new)
        return s
    original = "static int originalGib(uint32_t p, uint8_t subtype, int damage, int armorDamage, int i){\n"
    original += adapt(legacy[start_a:end_a]) + "\nif(a <= 0){\n" + adapt(inner) + "return 1;}}\nreturn 0;\n}"
    require("combat->curTarget->info |= 0x20000;" in gate, "original gib flag")
    return "\n".join(accessors + [native[start:end], original])

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pak", type=Path, required=True)
    parser.add_argument("--delivery", type=Path, required=True)
    args = parser.parse_args()
    raw = args.pak.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == PACK_SHA, "original PAK SHA256")
    original = parse_pack(raw)
    delivery_raw = args.delivery.read_bytes()
    delivery = parse_pack(delivery_raw)
    print("[SUBTYPE10-P3B-B4C-PAK] original=" + PACK_SHA +
          " delivery=" + hashlib.sha256(delivery_raw).hexdigest(), flush=True)
    key = name_hash("entities.db")
    require(original[key] == delivery[key] and original[key][1] == 0,
            "delivery entity definitions differ from original")
    defs = original[key][2]
    with tempfile.TemporaryDirectory(prefix="subtype10-initial-") as directory:
        d = Path(directory)
        (d / "legacy_initial.inc").write_text(fragments(), encoding="utf-8")
        (d / "gib_predicate.inc").write_text(gib_fragments(), encoding="utf-8")
        # Host-only allocator shim for the existing native catalog.
        (d / "esp_heap_caps.h").write_text(
            "#include <stddef.h>\n#define MALLOC_CAP_8BIT 1U\n"
            "void* heap_caps_realloc(void*,size_t,unsigned int);\n"
            "void* heap_caps_malloc(size_t,unsigned int);\n"
            "void heap_caps_free(void*);\n", encoding="utf-8")
        exe = d / "initial"
        src = ROOT / "ESP32/src"
        # Publisher bridge uses the normal host configuration (no runner-only gates).
        # Actual singleton storage/lifetime and explicit historical LOAD routes.
        from subtype10_world_session_history import check_session_routes
        check_session_routes((src / "esp_native_gameplay_session.c").read_bytes())
        from subtype10_world_fresh_history import check_fresh_routes
        check_fresh_routes(src)
        from monster_subtype10_fresh_admission_host import run_fresh_admission
        run_fresh_admission(src, ROOT / "ESP32/include")
        world_exe = d / "subtype10-world"
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(ROOT / "ESP32/include"),
                        str(ROOT / "ESP32/test/monster_subtype10_world_host.c"),
                        str(src / "esp_native_subtype10_world.c"), "-o", str(world_exe)], check=True)
        subprocess.run([str(world_exe)], check=True)
        capture_exe = d / "subtype10-activation-capture"
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-I", str(ROOT / "ESP32/include"),
                        str(ROOT / "ESP32/test/monster_subtype10_activation_capture_host.c"),
                        str(src / "esp_native_gameplay_monster_activation_gate.c"),
                        str(src / "esp_native_subtype10_world.c"),
                        "-o", str(capture_exe)], check=True)
        capture_run = subprocess.run([str(capture_exe)], check=True, capture_output=True, text=True)
        print(capture_run.stdout, end="")
        capture_lines = capture_run.stdout.splitlines()
        joint = [line for line in capture_lines if line.startswith("[SUBTYPE10-B5MC2B2-JOINT] PASS ")]
        assert len(joint) == 3 and all(f"roster={n} " in line for n, line in zip((0, 1, 100), joint)), joint
        for line in capture_lines:
            if "source=transaction-final" in line or "CAPTURE-COMMIT" in line or "B5MC2B2-JOINT" in line:
                assert r"\n" not in line, line
        from monster_subtype10_rotation_host import run_rotation
        run_rotation(src, ROOT / "ESP32/include")
        from monster_subtype10_move_hold_host import run_move_hold
        run_move_hold(src, ROOT / "ESP32/include")
        from monster_subtype10_move_coordinator_host import run_move_coordinator
        run_move_coordinator(src, ROOT / "ESP32/include")
        from monster_subtype10_automap_reveal_host import run_automap_reveal
        run_automap_reveal(src, ROOT / "ESP32/include")
        from monster_subtype10_bsp_automap_collect_host import run_bsp_automap_collect
        run_bsp_automap_collect(src, ROOT / "ESP32/include")
        bridge_objects = []
        for unit in (ROOT / "ESP32/test/monster_subtype10_position_publish_host.c",
                     ROOT / "ESP32/test/monster_subtype10_resource_transaction_host.c",
                     ROOT / "ESP32/test/monster_subtype10_death_transaction_host.c",
                     src / "esp_native_gameplay_projection_overlay.c",
                     src / "esp_native_gameplay_monster_state.c",
                     src / "esp_native_gameplay_monster_combat.c",
                     src / "esp_native_subtype10_world.c",
                     src / "esp_native_gameplay_player_state.c",
                     src / "esp_native_gameplay_combat_math.c",
                     src / "esp_native_gameplay_monster_movement_publish.c",
                     src / "esp_doomrpg_process_rng.c",
                     src / "esp_native_rng_replay_guard.c"):
            obj = d / (unit.stem + ".o")
            rename = []
            if unit.name == "esp_native_gameplay_monster_state.c":
                # Existing production scaledRandomValue retains its unused legacy root.
                rename = ["-Wno-unused-parameter",
                          "-DEspNativeGameplayMonsterState_view=hostRealMonsterView",
                          "-DEspNativeGameplayMonsterState_find=hostRealMonsterFind"]
            if unit.name == "esp_native_gameplay_monster_combat.c":
                rename = ["-DEspMapSpriteTopology_getEntity=hostCombatEntity",
                          "-DEspMapSpriteTopology_getVisualState=hostCombatVisual"]
            compile_unit = unit
            if unit.name == "esp_native_gameplay_monster_combat.c":
                # Compile the actual TU with a bounded candidate overlay and
                # appended fixture; no installed firmware owner or hook.
                compile_unit = d / unit.name
                fixture = ROOT / "ESP32/test/monster_subtype10_splash_interleave_host.inc"
                # The candidate is now copied into the temporary TU instead
                # of included by absolute path. Restore the original quote
                # search directory only for this compile (private headers).
                rename += ["-iquote", str(unit.parent)]
                direct = ROOT / "ESP32/test/monster_subtype10_direct_transaction_host.inc"
                lifecycle = ROOT / "ESP32/test/monster_subtype10_lifecycle_transaction_host.inc"
                # Host-only call-site adapters. Real Drop_prepare/commit remain
                # linked; scoped lifecycle staging is never a firmware hook.
                compile_unit.write_text(
                    '#define EspNativeGameplayCombatMath_rollPlayerAttack hostDirectRoll\n'
                    '#define EspNativeGameplayMonsterDrop_commit hostDirectDropCommit\n'
                    '#define EspNativeGameplayMonsterDrop_prepare hostLifecycleDropPrepare\n'
                    + lifecycle_combat_candidate(unit.read_text(encoding="utf-8")) + '\n'
                    '#undef EspNativeGameplayCombatMath_rollPlayerAttack\n'
                    '#undef EspNativeGameplayMonsterDrop_commit\n'
                    '#undef EspNativeGameplayMonsterDrop_prepare\n'
                    f'#include "{fixture}"\n#include "{direct}"\n#include "{lifecycle}"\n',
                    encoding="utf-8")
            subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                            "-ffunction-sections", "-fdata-sections",
                            "-DDOOMRPG_ESP32=1", "-DDOOMRPG_PERF_GAME_P1=0", *rename,
                            "-I", str(d), "-I", str(ROOT / "ESP32/test/host_include"),
                            "-I", str(ROOT / "ESP32/test/oracles"),
                            "-I", str(ROOT / "ESP32/include"), "-I", str(ROOT / "src"),
                            "-c", str(compile_unit), "-o", str(obj)], check=True)
            bridge_objects.append(str(obj))
        crate_obj = d / "crate-real.o"
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-ffunction-sections", "-fdata-sections",
                        "-DEspNativeGameplayCrateState_applyMapSprite=hostRealCrateApplyMapSprite",
                        "-Dcalloc=hostCrateCalloc", "-Dfree=hostCrateFree",
                        "-I", str(ROOT / "ESP32/include"), "-c",
                        str(src / "esp_native_gameplay_crate_state.c"), "-o", str(crate_obj)], check=True)
        subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-ffunction-sections", "-fdata-sections", "-Wl,--gc-sections",
                        "-DDOOMRPG_CYD_TEST_RUNNER=1", "-I", str(d),
                        "-I", str(ROOT / "ESP32/include"),
                        str(ROOT / "ESP32/test/monster_subtype10_initial_corpus_host.c"),
                        str(src / "esp_map_access.c"),
                        str(src / "esp_entity_def_type_catalog.c"),
                        str(src / "esp_native_subtype10_line_census.c"),
                        str(src / "esp_map_line_state.c"),
                        str(src / "esp_map_line_texture_state.c"),
                        str(src / "esp_map_sprite_topology.c"),
                        str(src / "esp_native_gameplay_sprite_overlay.c"),
                        str(src / "esp_native_gameplay_monster_position.c"),
                        str(src / "esp_native_gameplay_monster_drop.c"),
                        str(crate_obj), *bridge_objects,
                        "-o", str(exe)], check=True)
        for name, proof in zip(MAPS, PROOF):
            key = name_hash(name + ".bsp")
            require(original[key] == delivery[key], "delivery BSP differs: " + name)
            crc, flags, bsp = original[key]
            events, sprites, lines = parse_bsp(bsp)
            require(flags == 0 and (crc, len(events), sum(len(e["commands"]) for e in events)) == proof,
                    "original BSP proof: " + name)
            # Original bytes, not regenerated geometry or a modified fixture.
            data = defs + b"".join(sprites) + b"".join(lines) + bsp[-2304:-2048]
            subprocess.run([str(exe), str(len(defs)), str(len(sprites)), str(len(lines)), name, str(crc)],
                           input=data, check=True)
    print("[SUBTYPE10-P3B-B4C-CORPUS] PASS maps=13 tiles=13312 deliveryBspAndDefs=byte-identical scope=initial-only")
    print("[SUBTYPE10-P3B-B4D-CORPUS] AUDIT_COMPLETE maps=13 baseRead=pure resetPollution=observed; per-map PARITY or DIVERGENCE governs admission")
    print("[SUBTYPE10-P3B-B4E-CORPUS] PASS maps=13 scope=controlled-line-transitions duplicateLink=fail-closed removeScript=stub")
    print("[SUBTYPE10-P3B-B4F-CORPUS] AUDIT_COMPLETE maps=13 realLineOwners=yes removeScript=stub mixedChains=synthetic provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B2-CORPUS] PASS maps=13 actualRawRelink=yes originalChains=yes destinationLegality=not-tested provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B3-CORPUS] PASS maps=13 realPosition=yes realPublisher=yes realRng=yes renderer=controlled specialAdmission=no provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B4-CORPUS] PASS maps=13 realCrate=yes realDrop=yes originalDropClassifier=yes pickupTransaction=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5A-CORPUS] PASS maps=13 actualResourceTransaction=yes realPlayer=yes realConsumedTaken=yes rendererAndHazard=controlled death=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5B-CORPUS] PASS maps=13 actualSplash=yes realMonsterState=yes movedCorpse=yes originalDropClassifier=yes directGib=deferred dropOnceAfterRaise=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5C-CORPUS] PASS maps=13 candidateDropOnce=yes originalGateAndRaiseFlags=yes realRngWords=yes realDropPool=yes saveWiring=deferred combatWiring=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5D-CORPUS] PASS maps=13 originalInactiveRing=yes nativeTrimPlan=yes actualGibPredicate=yes directDeathTransaction=deferred syntheticPile=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5E-CORPUS] PASS maps=13 actualSplashInterleave=yes previousLease=controlled directDeathTransaction=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5F-CORPUS] PASS maps=13 realServicePending=yes controlledImpact=yes renderFaults=yes directToSplash=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5G-CORPUS] PASS maps=13 postRenderDropReject=yes realDropGuard=yes failClosed=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5H-CORPUS] PASS maps=13 composedLifecycle=yes originalRing=yes unknown=closed provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5I-CORPUS] PASS maps=13 actualCombatJournals=yes hostLifecycleAdapter=yes fullPool=yes controlledRaise=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5J-CORPUS] AUDIT_COMPLETE maps=13 controlledPile=yes realSplashJournal=yes perMapQuadRequired=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5K-CORPUS] AUDIT_COMPLETE maps=13 reservationCandidate=yes actualDeathOrigins=yes occupancy=controlled perMapCasterRequired=yes provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5LA-CORPUS] AUDIT_COMPLETE maps=13 stage2Candidate=yes logicalNativeRecords=yes spatialPublish=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5LB1-CORPUS] AUDIT_COMPLETE maps=13 sameTileReinsert=yes rawLinkOrder=yes normalProjection=yes trimmedLiveProjection=deferred provider=INVALID")
    print("[SUBTYPE10-P3B-B4F-B5LB2-CORPUS] AUDIT_COMPLETE maps=13 canonicalSpriteHide=yes liveLink=yes entityGibHistory=deferred provider=INVALID")

if __name__ == "__main__":
    from monster_subtype10_turn_consumer_host import run as qualify_turn_owner_bridge
    qualify_turn_owner_bridge()
    main()
