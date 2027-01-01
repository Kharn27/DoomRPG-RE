"""Exact B5m-b1 session delta, before all older F27 inverses."""
import hashlib

# (pre-B5m-b1, B5m-b1) exact source bytes; no baseline weakening.
EDITS = [
    ("#include \"esp_map_sprite_topology.h\"\n",
     "#include \"esp_map_sprite_topology.h\"\n#include \"esp_map_runtime.h\"\n#include \"esp_native_subtype10_world.h\"\n"),
    ("static void failSessionAt(uint8_t stage, const char* reason) {\n",
     "/* Both reset and failed session admission own this serialized boundary.\n * No subtype10 transaction is installed yet. Use the actual history identity,\n * not a possibly already retired immutable runtime or an inferred fresh map. */\nstatic void retireSubtype10History(void) {\n    const uint32_t arena = EspNativeSubtype10World_boundArena();\n    if (arena != 0U && EspNativeSubtype10World_retire(arena)) {\n        printf(\"[SUBTYPE10WORLD] RETIRE arena=%08x history=empty\\n\",\n               (unsigned int)arena);\n    }\n}\n\nstatic void failSessionAt(uint8_t stage, const char* reason) {\n    retireSubtype10History();\n"),
    ("    EspNativeGameplayEventChain_reset();\n    EspNativeGameplayHud_reset();",
     "    EspNativeGameplayEventChain_reset();\n    retireSubtype10History();\n    EspNativeGameplayHud_reset();"),
    ("                if (topology->enemyCount == 0U) {\n                    printf(\"[ENGINESESSION] RESUME checkpoint=restored",
     "                /* This explicit LOAD route is the provenance, not HP or an\n                 * arena match. Bind only after the actual restored projections\n                 * have been adopted, including the zero-enemy no-allocation case. */\n                const EspMapRuntimeView* runtime = EspMapRuntime_view();\n                if (runtime == NULL || !EspMapRuntime_isLoaded() ||\n                    runtime->mapSpriteCount != topology->spriteCount ||\n                    !EspNativeSubtype10World_beginLegacyLoad(runtime->arenaFNV1a,\n                        topology->enemyCount, monsters, positions)) {\n                    failSession(\"checkpoint subtype10 history\");\n                    return;\n                }\n                printf(\"[SUBTYPE10WORLD] BEGIN source=legacy-load arena=%08x monsters=%u history=unknown\\n\",\n                       (unsigned int)runtime->arenaFNV1a,\n                       (unsigned int)topology->enemyCount);\n\n                if (topology->enemyCount == 0U) {\n                    printf(\"[ENGINESESSION] RESUME checkpoint=restored"),
]

def restore_pre_subtype10_world_session(source: bytes) -> bytes:
    from subtype10_world_fresh_history import restore_pre_subtype10_world_fresh
    source = restore_pre_subtype10_world_fresh("esp_native_gameplay_session.c", source)
    for old, new in reversed(EDITS):
        old, new = old.encode(), new.encode()
        assert source.count(new) == 1, "B5m-b1 exact session delta drift"
        source = source.replace(new, old, 1)
    assert hashlib.sha1(b"blob " + str(len(source)).encode() + b"\0" + source).hexdigest() == "99b6ace6f8cc7631e832c643532421da3f93fd01", "B5m-b1 historical session blob drift"
    return source

def check_session_routes(source: bytes) -> None:
    from sdl_f27_native_gameplay_header_host import restore_pre_res60
    restore_pre_subtype10_world_session(restore_pre_res60("esp_native_gameplay_session.c", source))
    code = source.decode()
    fail = code.index("static void failSessionAt(")
    reset = code.index("void EspNativeGameplaySession_reset(")
    configure = code.index("static int configureSession(")
    assert code.count("retireSubtype10History();") == 2
    assert code.index("retireSubtype10History();", fail) < code.index("sessionState.failed = 1U;", fail)
    assert code.index("EspNativeGameplayEventChain_reset();", reset) < code.index("retireSubtype10History();", reset) < configure
    load = code.index("if (sessionState.checkpointResume != 0U) {", code.index("void EspNativeGameplaySession_service("))
    bind = code.index("EspNativeSubtype10World_beginLegacyLoad(", load)
    assert code.count("EspNativeSubtype10World_beginLegacyLoad(") == 1
    assert code.index("EspNativeGameplayGibFx_adoptCheckpointState()", load) < bind < code.index("sessionState.stage = SESSION_STAGE_HUD;", load)
    assert code.index('failSession("checkpoint subtype10 history")', bind) < code.index("sessionState.stage = SESSION_STAGE_HUD;", load)
