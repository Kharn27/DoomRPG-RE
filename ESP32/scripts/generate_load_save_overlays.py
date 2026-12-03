#!/usr/bin/env python3
"""Deterministically pack only LOAD UI row and disabled-button overlays."""
import argparse
from pathlib import Path
import zlib

ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "sdroot/doomrpg/img/load_save"
HEADER = ROOT / "ESP32/src/esp_load_save_assets.generated.h"

def read(name, size, ext="rgb565"):
    data = (ASSETS / f"{name}.{ext}").read_bytes()
    if len(data) != size:
        raise ValueError(f"{name}.{ext}: {len(data)} != {size}")
    return data

def row(selected):
    target = bytearray(read("slot_selected" if selected else "slot_normal", 12950))
    def blit(name, x, y, w, h):
        pixels = read(name, w*h*2)
        mask = read(name, (w*h+7)//8, "mask")
        for i in range(w*h):
            if mask[i//8] & (128 >> (i%8)):
                j = ((y+i//w)*185 + x+i%w)*2
                target[j:j+2] = pixels[2*i:2*i+2]
    blit("floppy_selected" if selected else "floppy_normal", 15, 5, 27, 25)
    if selected:
        blit("cursor", 4, 11, 8, 13)
    blit("icon_map", 48, 13, 12, 9)
    blit("icon_clock", 49, 23, 10, 9)
    return bytes(target)

def table(name, data, stride):
    assert len(data) % stride == 0
    values = ", ".join(f"0x{zlib.crc32(data[i:i+stride]):08x}U"
                       for i in range(0, len(data), stride))
    return f"static const uint32_t {name}[] = {{\n    {values}\n}};\n"

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    base = read("base_320", 153600)
    widths = [185, 185, 47, 106, 47]
    parts = [row(False), row(True), read("button_prev_disabled", 2632),
             read("button_load_disabled", 5936), read("button_next_disabled", 2632)]
    pack = b"".join(parts)
    assert len(pack) == 37100
    header = "#pragma once\n#include <stdint.h>\n// Generated from the pushed artwork RGB565 sources; CRC32 before mutation.\n"
    header += table("kLoadBaseCrc", base, 5120)
    for i, (part, width) in enumerate(zip(parts, widths)):
        header += table(f"kLoadPart{i}Crc", part, width*2)
    for path, data in [(ASSETS / "overlays.rgb565", pack), (HEADER, header.encode())]:
        if args.check:
            if path.read_bytes() != data:
                raise SystemExit(f"stale generated output: {path}")
        else:
            path.write_bytes(data)
    print("LOADUI assets PASS: base=153600 overlays=37100 strip=5120")

if __name__ == "__main__":
    main()
