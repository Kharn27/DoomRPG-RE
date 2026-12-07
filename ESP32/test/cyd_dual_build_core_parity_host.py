#!/usr/bin/env python3
"""R-A2b: prevent classic and alternate-panel CYD builds from forking engine code.

Read two *actual* PlatformIO compile_commands.json databases. Verify that each
compiles the identical set of ESP32/src C/C++ translation units with identical
preprocessor defines other than the intentional LCD panel selection. Core
source changes should thus always reach BOTH release firmware variants.
This complements, rather than replaces, real CI builds and CYD Serial tests.
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import shlex

ROOT = Path(__file__).resolve().parents[2]
NATIVE = (ROOT / "ESP32/src").resolve()
LCD_MACRO = "DOOMRPG_CYD_ALTERNATE_PANEL_INVERSION"
PROFILE_MACRO = "DOOMRPG_FIRMWARE_ENV"
REQUIRED = {
    "main.cpp",
    "platform_video.cpp",
    "esp_asset_pack.cpp",
    "esp_native_gameplay_frame.c",
    "esp_native_gameplay_monster_drop.c",
}
# PlatformIO may encode the environment name into a diagnostic macro. It is
# not part of firmware gameplay, and varies solely with the environment name.
ENV_METADATA_DEFINES = {"PIOENV"}


def require(condition: bool, msg: str) -> None:
    if not condition:
        raise ValueError(msg)


def command_defines(entry: dict) -> dict[str, str]:
    argv = (entry["arguments"] if "arguments" in entry
            else shlex.split(entry["command"]))
    out = {}
    i = 0
    while i < len(argv):
        arg = argv[i]
        if arg == "-D":
            i += 1
            require(i < len(argv), "truncated -D compiler flag")
            define = argv[i]
        elif arg.startswith("-D") and len(arg) > 2:
            define = arg[2:]
        else:
            i += 1
            continue
        key, _, val = define.partition("=")
        require(key and key not in out,
                f"duplicate or malformed compiler define {define}")
        out[key] = val or "1"
        i += 1
    return out


def load_native(path: Path) -> dict[str, dict[str, str]]:
    payload = json.loads(path.read_text())
    require(isinstance(payload, list) and payload,
            f"{path}: missing compilation database")
    project = {}
    for entry in payload:
        directory = Path(entry.get("directory") or ROOT)
        src = Path(entry["file"])
        if not src.is_absolute():
            src = directory / src
        src = src.resolve()
        try:
            local = src.relative_to(NATIVE).as_posix()
        except ValueError:
            continue
        require(local not in project, f"{path}: duplicated native TU {local}")
        require(src.suffix.lower() in (".c", ".cc", ".cpp", ".cxx"),
                f"{path}: unexpected native compile unit {local}")
        project[local] = command_defines(entry)
    require(len(project) >= 140,
            f"{path}: native compilation database unexpectedly small: {len(project)}")
    require(REQUIRED.issubset(project),
            f"{path}: missing important production C/C++ owners: "
            f"{sorted(REQUIRED - project.keys())}")
    return project


def compare(normal: dict, alternate: dict) -> None:
    missing = sorted(normal.keys() - alternate.keys())
    added = sorted(alternate.keys() - normal.keys())
    require(not missing and not added,
            f"native engine source fork: missing={missing} extra={added}")
    for name in sorted(normal):
        baseline = {k: v for k, v in normal[name].items()
                    if k not in ENV_METADATA_DEFINES}
        variant = {k: v for k, v in alternate[name].items()
                   if k not in ENV_METADATA_DEFINES}
        # P6d provenance: permit ONLY the exact two release labels.
        # All other defines, including the firmware SHA, still compare.
        require(baseline.pop(PROFILE_MACRO, None) == '"esp32-cyd"',
                f"{name}: normal firmware provenance missing or wrong")
        require(variant.pop(PROFILE_MACRO, None) == '"esp-cyd-inverted"',
                f"{name}: alternate firmware provenance missing or wrong")
        require(LCD_MACRO not in baseline or baseline[LCD_MACRO] == "0",
                f"{name}: normal screen incorrectly selects alternate LCD")
        require(variant.get(LCD_MACRO) == "1",
                f"{name}: alternate LCD selection flag missing")
        baseline.pop(LCD_MACRO, None)
        variant.pop(LCD_MACRO, None)
        require(baseline == variant,
                f"{name}: engine defines forked between both release profiles: "
                f"normalOnly={sorted(set(baseline.items())-set(variant.items()))} "
                f"alternateOnly={sorted(set(variant.items())-set(baseline.items()))}")
    print(f"PASS dual CYD core: {len(normal)} identical native C/C++ TUs, "
          "same compile defines except LCD hardware selector and exact build provenance; "
          "shared engine source changes enter both firmware variants")


def self_test() -> None:
    main = {name: {"DOOMRPG_ESP32": "1", PROFILE_MACRO: '"esp32-cyd"',
                   "DOOMRPG_FIRMWARE_SHA": '"same"'}
            for name in ("main.cpp", "platform_video.cpp")}
    variant = {name: {**defs, LCD_MACRO: "1", PROFILE_MACRO: '"esp-cyd-inverted"'}
               for name, defs in main.items()}
    compare(main, variant)
    for wrong in (
        {"main.cpp": variant["main.cpp"]},
        {"main.cpp": variant["main.cpp"],
         "platform_video.cpp": {**variant["platform_video.cpp"],
                                "DOOMRPG_ENGINE_MODE": "4"}},
        {"main.cpp": variant["main.cpp"],
         "platform_video.cpp": {**main["platform_video.cpp"],
                                PROFILE_MACRO: '"esp-cyd-inverted"'}},
        {**variant, "main.cpp": {**variant["main.cpp"], PROFILE_MACRO: '"other"'}},
        {**variant, "main.cpp": {**variant["main.cpp"], "DOOMRPG_FIRMWARE_SHA": '"different"'}},
        {**variant, "main.cpp": {k: v for k, v in variant["main.cpp"].items()
                                 if k != PROFILE_MACRO}},
    ):
        try:
            compare(main, wrong)
        except ValueError:
            continue
        raise AssertionError("forked build source/flags accepted")
    print("PASS dual CYD core self-test rejects missing TU, extra game define, "
          "missing alternate panel selection, wrong/missing provenance, different SHA")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--normal", type=Path)
    ap.add_argument("--inverted", type=Path)
    args = ap.parse_args()
    if args.self_test:
        self_test()
        return
    require(args.normal and args.inverted,
            "compiledb check requires --normal and --inverted")
    # Environment metadata may label the boot message, never branch gameplay.
    for root in (NATIVE, ROOT / "ESP32/include"):
        for source in root.rglob("*"):
            if source.is_file() and source.suffix in (".c", ".cc", ".cpp", ".cxx", ".h", ".hpp"):
                if source != NATIVE / "main.cpp":
                    require(PROFILE_MACRO not in source.read_text(encoding="utf-8", errors="replace"),
                            f"{source}: environment provenance used outside boot owner")
    compare(load_native(args.normal), load_native(args.inverted))


if __name__ == "__main__":
    main()
