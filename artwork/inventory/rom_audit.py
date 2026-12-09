#!/usr/bin/env python3
"""INVENTORY P1b host-only candidate pack; no runtime build wiring."""
import argparse
import base64
import hashlib
import json
import runpy
import struct
import zlib
from pathlib import Path
from PIL import Image, ImageChops, ImageStat

ROOT = Path(__file__).resolve().parents[2]
MASTER_SHA = "5b36fe0ba281570cb3bb401f4fb087b056567758b3e7b6f4af197789843b9d47"
WIDTH, HEIGHT, ROWS = 320, 240, 5
PIXELS = WIDTH * ROWS
NO_PALETTE = 65535
encode_lz4 = runpy.run_path(str(ROOT / "ESP32/scripts/generate_level_up_rom.py"))["encode_lz4"]
encode_exact = runpy.run_path(str(ROOT / "ESP32/scripts/generate_arsenal_focus_rom.py"))["encode"]

def word(r, g, b):
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)

def rgb565(image):
    return struct.pack("<%dH" % (WIDTH * HEIGHT), *(word(*p) for p in image.getdata()))

def expand(raw):
    rgb = bytearray()
    for (p,) in struct.iter_unpack("<H", raw):
        r, g, b = p >> 11, (p >> 5) & 63, p & 31
        rgb.extend(((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)))
    return Image.frombytes("RGB", (WIDTH, HEIGHT), bytes(rgb))

def store(data):
    compressed = encode_lz4(data)
    return compressed if len(compressed) < len(data) else data

def decode(blob, size):
    # Independent host LZ4 block verifier, including exact raw passthrough.
    if len(blob) == size:
        return blob
    out = bytearray()
    pos = 0
    def length(n):
        nonlocal pos
        if n == 15:
            while True:
                v = blob[pos]
                pos += 1
                n += v
                if v != 255:
                    break
        return n
    while pos < len(blob):
        token = blob[pos]
        pos += 1
        n = length(token >> 4)
        if pos + n > len(blob) or len(out) + n > size:
            raise ValueError("literal range")
        out.extend(blob[pos:pos+n])
        pos += n
        if pos == len(blob):
            break
        if pos + 2 > len(blob):
            raise ValueError("offset range")
        offset = int.from_bytes(blob[pos:pos+2], "little")
        pos += 2
        n = length(token & 15) + 4
        if not 0 < offset <= len(out) or len(out) + n > size:
            raise ValueError("match range")
        for _ in range(n):
            out.append(out[-offset])
    if len(out) != size:
        raise ValueError("decoded size")
    return bytes(out)

def build(raw, mode):
    data = bytearray()
    palettes = []
    entries = []
    reconstructed = bytearray()
    if mode == "index8":
        q = expand(raw).quantize(colors=256, method=Image.Quantize.MEDIANCUT,
                                 dither=Image.Dither.NONE)
        p = q.getpalette()
        palettes.append([word(*p[i:i+3]) for i in range(0, 768, 3)])
        indices = q.tobytes()
    for i in range(0, len(raw), PIXELS * 2):
        band = raw[i:i+PIXELS*2]
        pi = NO_PALETTE
        if mode == "exact":
            blob, palette = encode_exact(band)
            if palette is not None:
                pi = len(palettes)
                palettes.append(palette)
        else:
            pi = 0
            blob = store(indices[i//2:i//2+PIXELS])
        decoded = decode(blob, PIXELS * (2 if pi == NO_PALETTE else 1))
        if pi != NO_PALETTE:
            decoded = struct.pack("<%dH" % PIXELS, *(palettes[pi][j] for j in decoded))
        if mode == "exact" and decoded != band:
            raise ValueError("lossless band mismatch")
        if mode == "index8":
            expected = struct.pack("<%dH" % PIXELS, *(palettes[0][j] for j in indices[i//2:i//2+PIXELS]))
            if decoded != expected:
                raise ValueError("indexed band mismatch")
        entries.append((len(data), zlib.crc32(decoded), PIXELS, len(blob), pi))
        data.extend(blob)
        reconstructed.extend(decoded)
    assert len(entries) == HEIGHT // ROWS and len(reconstructed) == len(raw)
    return data, palettes, entries, bytes(reconstructed)

def header(path, data, palettes, entries):
    # Same immutable block ABI as P6 Arsenal; not compiled in P1b.
    lines = ["#pragma once", '#include "esp_arsenal_asset_block.h"',
             "static const EspArsenalAsset::Block kInventoryBlocks[48]={"]
    lines += ["    {%d,0x%08xU,%d,%d,%d}," % e for e in entries]
    lines += ["};", "static constexpr unsigned kInventoryPaletteCount=%d;" % len(palettes),
              "alignas(4) static const uint16_t kInventoryPalettes[%d][256]={" % max(1,len(palettes))]
    lines += ["    {"+",".join("0x%04xU" % v for v in p)+"}," for p in palettes or [[0]*256]]
    lines += ["};", "alignas(4) static const uint8_t kInventoryRom[%d]={" % len(data)]
    lines += ["    "+",".join("0x%02x" % v for v in data[i:i+24])+"," for i in range(0,len(data),24)]
    path.write_text("\n".join(lines+["};",""]), encoding="ascii")

def generate_status(root, out):
    """Frozen quantized STATUS artwork: 30 body strips + four key sprites.
    4-bit packed indices, independent raw/LZ4 blocks, five RGB565 palettes.
    The immutable authoring snapshot is audited before generating the header.
    """
    src = Path(root) / "artwork/status/pack.json"
    payload = src.read_bytes()
    if hashlib.sha256(payload).hexdigest() != "c8ab25a23cebb5458d975baef76f88c23ddf00bf3d74895a58d7bb6a10e0befd":
        raise ValueError("STATUS artwork SHA mismatch")
    pack = json.loads(payload)
    data = base64.b64decode(pack["data"], validate=True)
    entries, palettes = pack["blocks"], pack["palettes"]
    if len(data) != 15425 or len(entries) != 34 or len(palettes) != 5:
        raise ValueError("STATUS artwork geometry")
    if any(len(p) != 16 or any(not 0 <= v <= 65535 for v in p) for p in palettes):
        raise ValueError("STATUS palette range")
    end = 0
    for i, (offset, crc, pixels, stored, pi) in enumerate(entries):
        if (offset != end or not 0 < stored <= pixels//2 or
                pixels != (1600 if i < 30 else 680) or pi != (0 if i < 30 else i-29)):
            raise ValueError("STATUS descriptor range")
        end = offset+stored
        packed = decode(data[offset:end], pixels//2)
        words = [palettes[pi][n] for v in packed for n in (v>>4, v&15)]
        raw = struct.pack("<%dH"%pixels, *words)
        if zlib.crc32(raw) != crc:
            raise ValueError("STATUS decoded band CRC")
    if end != len(data) or len(data)+len(entries)*16+len(palettes)*32 != pack["total"] or pack["total"] != 16129:
        raise ValueError("STATUS asset budget")
    lines = ["#pragma once", '#include "esp_arsenal_asset_block.h"',
             "static const EspArsenalAsset::Block kStatusBlocks[34]={"]
    lines += ["    {%d,0x%08xU,%d,%d,%d}," % tuple(e) for e in entries]
    lines += ["};", "alignas(4) static const uint16_t kStatusPalettes[5][16]={"]
    lines += ["    {"+",".join("0x%04xU"%v for v in p)+"}," for p in palettes]
    lines += ["};", "alignas(4) static const uint8_t kStatusRom[%d]={"%len(data)]
    lines += ["    "+",".join("0x%02x"%v for v in data[i:i+24])+"," for i in range(0,len(data),24)]
    Path(out).write_text("\n".join(lines+["};",""]), encoding="ascii")
    print("[STATUS-ROM-BUILD] assets=16129 bodyBands=30 keys=4 index4=1 verifiedCRC=34 scratch=5120")

def generate(root, out):
    """Firmware build: one immutable INDEX8 pack, no preview/SD output."""
    source = Path(root) / "artwork/inventory/source.png"
    if hashlib.sha256(source.read_bytes()).hexdigest() != MASTER_SHA:
        raise ValueError("inventory approved master mismatch")
    with Image.open(source) as im:
        if im.size != (1280,960) or im.mode != "RGB":
            raise ValueError("inventory master format")
        raw = rgb565(im.resize((WIDTH,HEIGHT),Image.Resampling.LANCZOS))
    data,palettes,entries,reconstructed = build(raw,"index8")
    if (zlib.crc32(raw)!=0xaf97ebdf or zlib.crc32(reconstructed)!=0x036f28a4
            or len(data)+512*len(palettes)+16*len(entries)!=72097):
        raise ValueError("inventory ROM identity mismatch")
    out = Path(out)
    out.parent.mkdir(parents=True,exist_ok=True)
    header(out,data,palettes,entries)
    generate_status(root, out.with_name("esp_status.generated.h"))
    print("[INVENTORY-ROM-BUILD] assets=72097 bands=48 crc=036f28a4 scratch=3200")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=ROOT/"artwork/inventory/source.png")
    parser.add_argument("--out", type=Path, default=ROOT/"artwork/inventory/generated")
    args = parser.parse_args()
    if hashlib.sha256(args.source.read_bytes()).hexdigest() != MASTER_SHA:
        raise ValueError("expected approved composed master")
    with Image.open(args.source) as source:
        if source.size != (1280,960) or source.mode != "RGB":
            raise ValueError("unexpected source format")
        raw = rgb565(source.resize((WIDTH,HEIGHT), Image.Resampling.LANCZOS))
    args.out.mkdir(parents=True, exist_ok=True)
    result = {"source_sha256":MASTER_SHA, "raw_bytes":len(raw), "raw_crc":"%08x"%zlib.crc32(raw),
              "bands":48, "scratch_bytes":PIXELS*2, "candidates":{}}
    for mode in ("exact","index8"):
        data, palettes, entries, reconstructed = build(raw, mode)
        header(args.out/("inventory_"+mode+"_rom.h"),data,palettes,entries)
        expand(reconstructed).save(args.out/("inventory_"+mode+"_rgb565.png"))
        rms = ImageStat.Stat(ImageChops.difference(expand(raw),expand(reconstructed))).rms
        palette_bytes = 512*max(1,len(palettes))
        result["candidates"][mode] = {
            "payload_bytes":len(data), "palette_bytes":palette_bytes, "descriptor_bytes":16*len(entries),
            "total_bytes":len(data)+palette_bytes+16*len(entries),
            "decoded_crc":"%08x"%zlib.crc32(reconstructed), "rgb_rms":rms,
            "verified_bands":len(entries)}
    report = json.dumps(result, indent=2)+"\n"
    (args.out/"rom_audit.json").write_text(report,encoding="utf-8")
    print(report,end="")

if __name__ == "__main__":
    main()
