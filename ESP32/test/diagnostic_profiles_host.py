#!/usr/bin/env python3
"""Check profile separation and real renderer diagnostic admission, not HW parity."""
import configparser
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
CC = shlex.split(os.environ.get("CC", "cc"))
FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
         "-DDOOMRPG_ESP32=1",
         "-Wno-unused-parameter", "-ffunction-sections", "-fdata-sections",
         "-IESP32/test/host_include", "-IESP32/test/oracles", "-IESP32/include", "-IESP32/src", "-Isrc"]


def run(args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def main():
    config = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=(";",))
    config.read(ROOT / "ESP32/platformio.ini")
    assert {s for s in config if s.startswith("env:")} == {
        "env:esp32-cyd", "env:esp32-cyd-trace", "env:esp32-cyd-bringup",
        "env:esp-cyd-inverted", "env:esp32-cyd-res60",
        "env:esp32-cyd-res60-inverted", "env:esp32-cyd-test-runner",
        "env:esp32-cyd-test-runner-inverted", "env:esp32-cyd-res60-test-runner",
        "env:esp32-cyd-res60-test-runner-inverted"}
    # RES60-P1 adds an isolated LCD diagnostic only. It inherits the exact
    # production engine and must never enable TRACE/bringup/gameplay flags.
    pilot = config["env:esp32-cyd-res60"]
    assert pilot["extends"] == "env:esp32-cyd"
    assert pilot["build_flags"].split() == [
        "${env:esp32-cyd.build_flags}", "-D",
        "DOOMRPG_RES60_P1_DIAGNOSTIC=1",
        "-D", "DOOMRPG_RES60_P2_LAYOUT=1",
        "-D", "DOOMRPG_RES60_P3_WORLD=1",
    "-D", "DOOMRPG_RES60_P5_TITLE=1",
    "-D", "DOOMRPG_RES60_P6_MENU=1",
    "-D", "DOOMRPG_RES60_P7_NAV=1",
    "-D", "DOOMRPG_RES60_P8_TEXEL=1",
    "-D", "DOOMRPG_RES60_P9_WEDGE=1",
    "-D", "DOOMRPG_RES60_P10_WALL_MATERIAL=1",
    "-D", "DOOMRPG_RES60_P11_PROFILE=1",
    "-D", "DOOMRPG_RES60_P12_INVENTORY_CACHE=1",
    "-D", "DOOMRPG_RES60_P13_MAP_LEASE=1",
    "-D", "DOOMRPG_RES60_P14_LINE_SNAPSHOT=1",
    "-D", "DOOMRPG_RES60_P15_COMPACT_SNAPSHOT=1",
    "-D", "DOOMRPG_RES60_P16_HEAP_TOPOLOGY=1",
    "-D", "DOOMRPG_RES60_P17_HEAP_SNAPSHOT=1",
    "-D", "DOOMRPG_RES60_P18_LOCAL_SNAPSHOT=1",
    "-D", "DOOMRPG_RES60_P20_COMPACT_SERIAL=1",
    "-D", "DOOMRPG_RES60_P21_INTERSECTION32=1",
    "-D", "DOOMRPG_RES60_P23_NATIVE_RASTER_GEOMETRY=1",
    "-D", "DOOMRPG_RES60_P25_TEXTURED_PLANES=1",
    "-D", "DOOMRPG_RES60_P26_BATCH_INDEX=1",
    "-D", "DOOMRPG_RES60_P27_METADATA_WINDOWS=1",
    "-D", "DOOMRPG_RES60_P28_DESCRIPTOR_LEASE=1",
    "-D", "DOOMRPG_RES60_P29_BORROW_PLANE_SCRATCH=1",
    "-D", "DOOMRPG_RES60_P31_SHARED_PAK=1",
    "-D", "DOOMRPG_RES60_P40_FULL_WALLS=1",
        "-I.pio/libdeps/esp32-cyd-res60/TFT_eSPI"]
    # Inverted P4 must NOT fork/redefine 192x96 geometry or gameplay.
    # Exactly one extra panel flag and a standalone TFT_eSPI include.
    p4 = config["env:esp32-cyd-res60-inverted"]
    assert p4["extends"] == "env:esp32-cyd-res60"
    assert p4["build_flags"].split() == [
        "${env:esp32-cyd-res60.build_flags}",
        "-D", "DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION=1",
        "-I.pio/libdeps/esp32-cyd-res60-inverted/TFT_eSPI"]
    for profile, parent in (("esp32-cyd-test-runner", "esp32-cyd"),
                            ("esp32-cyd-test-runner-inverted", "esp-cyd-inverted")):
        diagnostic = config["env:"+profile]
        assert diagnostic["extends"] == "env:"+parent
        assert diagnostic["build_flags"].split() == [
            "${env:"+parent+".build_flags}", "-D", "DOOMRPG_CYD_TEST_RUNNER=1",
            "-I.pio/libdeps/"+profile+"/TFT_eSPI"]
        assert "pre:scripts/cyd_test_sha.py" in diagnostic["extra_scripts"]
    for profile, parent in (("esp32-cyd-res60-test-runner", "esp32-cyd-res60"),
                            ("esp32-cyd-res60-test-runner-inverted", "esp32-cyd-res60-inverted")):
        diagnostic = config["env:"+profile]
        assert diagnostic["extends"] == "env:"+parent
        expected = [
            "${env:"+parent+".build_flags}", "-D", "DOOMRPG_CYD_TEST_RUNNER=1",
            "-D", "DOOMRPG_RES60_TEST_RUNNER=1"]
        # P92i: UART-only A/B on the existing inverted HD runner.
        if profile == "esp32-cyd-res60-test-runner-inverted":
            expected += ["-D", "DOOMRPG_RES60_SERIAL_BAUD=460800"]
            assert diagnostic["monitor_speed"] == "460800"
        else:
            assert "monitor_speed" not in diagnostic
        assert diagnostic["build_flags"].split() == expected + [
            "-I.pio/libdeps/"+profile+"/TFT_eSPI"]
        assert "pre:scripts/cyd_test_sha.py" in diagnostic["extra_scripts"]
    for profile in ("esp32-cyd", "esp-cyd-inverted", "esp32-cyd-bringup", "esp32-cyd-trace",
                    "esp32-cyd-res60","esp32-cyd-res60-inverted"):
        assert "DOOMRPG_CYD_TEST_RUNNER" not in config["env:"+profile]["build_flags"]
    assert config["platformio"]["default_envs"] == "esp32-cyd"
    base = config["env:esp32-cyd"]
    assert base["build_type"] == "release"
    assert base["monitor_speed"] == "115200"
    assert base["upload_port"] == base["monitor_port"] == "/dev/ttyUSB0"
    trace = config["env:esp32-cyd-trace"]
    assert trace["extends"] == "env:esp32-cyd"
    trace_flags = trace["build_flags"].split()
    assert trace_flags[:-1] == [
        "${env:esp32-cyd.build_flags}", "-D", "DOOMRPG_LOG_LEVEL=4",
        "-D"]
    selected = re.fullmatch(r"DOOMRPG_ESP32_TRACE_SPRITE=(\d+)", trace_flags[-1])
    assert selected and 0 <= int(selected[1]) <= 65535
    startup = (ROOT / "ESP32/src/esp_legacy_prerender_startup.c").read_text()
    assert "STORY_TEARDOWN_PROBE" not in startup and "DIVIDER_PROBE" not in startup
    renderer = "ESP32/src/esp_native_sprite_renderer.c"
    with tempfile.TemporaryDirectory(prefix="doomrpg-profiles-host-") as temp:
        for name, defines in (("normal", []), ("bringup", ["-DDOOMRPG_LOG_LEVEL=4", "-DDOOMRPG_ESP32_BRINGUP_PROBES=1"]),
                              ("trace", ["-DDOOMRPG_LOG_LEVEL=4", "-DDOOMRPG_ESP32_TRACE_SPRITE=0"])):
            run(CC + FLAGS + defines + ["-fsyntax-only", renderer])
            text = run(CC + FLAGS + defines + ["-E", renderer])
            assert ("[SPRITETRACE]" in text) == (name == "trace")
            binary = str(Path(temp) / name)
            run(CC + FLAGS + defines + ["ESP32/test/sprite_trace_host.c",
                                       "-Wl,--gc-sections", "-o", binary])
            output = run([binary])
            assert "PASS" in output
            lines = [line for line in output.splitlines() if line.startswith("[SPRITETRACE]")]
            assert len(lines) == (12 if name == "trace" else 0)
            assert all("sprite=0 " in line for line in lines), lines
        binary = str(Path(temp) / "leaf-cache")
        run(CC + FLAGS + ["ESP32/test/native_bsp_sprite_leaf_cache_host.c",
                          "-Wl,--gc-sections", "-o", binary])
        assert "PASS" in run([binary])
        binary = str(Path(temp) / "startup")
        run(CC + FLAGS + ["-DDOOMRPG_ESP32=1", "ESP32/test/startup_regressions_host.c",
                         "ESP32/src/native_story_fit.c", "ESP32/src/esp_native_text_format.c",
                         "-Wl,--gc-sections", "-o", binary])
        assert "PASS" in run([binary])
    print("diagnostic_profiles_host: PASS profile separation, selected-sprite-only admission, no extra reads, retired startup regressions")


if __name__ == "__main__":
    main()
