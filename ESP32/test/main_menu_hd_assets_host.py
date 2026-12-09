#!/usr/bin/env python3
"""Compare every generated RGB565 pixel against the real V4 C blender."""
from pathlib import Path
import runpy
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as d:
    p=Path(d)
    runpy.run_path(str(root/"ESP32/scripts/generate_main_menu_hd_rom.py"))["generate"](
        root,p/"esp_main_menu_hd.generated.h")
    exe=p/"main-menu-hd"
    subprocess.run(["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror",
        "-I"+str(root/"ESP32/include"),"-I"+str(p),
        str(root/"ESP32/test/main_menu_hd_assets_host.cpp"),
        str(root/"ESP32/src/esp_uac_bmp32.c"),"-o",str(exe)],check=True)
    subprocess.run([str(exe),str(root/"sdroot/doomrpg/img")],check=True)
