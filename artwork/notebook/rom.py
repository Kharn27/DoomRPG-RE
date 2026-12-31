"""Notebook P1: bounded INDEX4 body and pagination strips, no duplicate shell."""
from pathlib import Path
import hashlib
import struct
import zlib
from PIL import Image, ImageDraw

SOURCE_SHA = "ec0e1bc1a589c1151d590e465577e99d851a521d1820d3f3551ac08a436cffff"

def generate(root, out, store, decode):
    source = Path(root) / "artwork/notebook/source.png"
    if hashlib.sha256(source.read_bytes()).hexdigest() != SOURCE_SHA:
        raise ValueError("Notebook artwork SHA mismatch")
    with Image.open(source) as im:
        if im.size != (1448, 1086) or im.mode != "RGBA" or im.getchannel("A").getextrema() != (255, 255):
            raise ValueError("Notebook artwork geometry")
        im = im.convert("RGB").resize((320, 240), Image.Resampling.LANCZOS)
    body = im.crop((0, 28, 320, 209)).resize((320, 150), Image.Resampling.LANCZOS)
    # Only the blank reading area is flattened, not the industrial rim/icons.
    ImageDraw.Draw(body).rectangle((63, 28, 301, 130), fill=(6, 8, 10))
    footer = Image.new("RGB", (152, 50), (0, 0, 0))
    footer.paste(im.crop((180, 209, 312, 237)).resize((152, 43), Image.Resampling.LANCZOS), (0, 4))
    data, entries, palettes = bytearray(), [], []
    for pi, region in enumerate((body, footer)):
        q = region.quantize(colors=16, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        p = q.getpalette()
        palette = [((p[i] >> 3) << 11) | ((p[i+1] >> 2) << 5) | (p[i+2] >> 3) for i in range(0, 48, 3)]
        palettes.append(palette)
        indices = q.tobytes()
        width = region.width
        for y in range(0, region.height, 5):
            idx = indices[y*width:(y+5)*width]
            packed = bytes((idx[i] << 4) | idx[i+1] for i in range(0, len(idx), 2))
            blob = store(packed)
            if decode(blob, len(packed)) != packed:
                raise ValueError("Notebook strip roundtrip")
            raw = struct.pack("<%dH" % len(idx), *(palette[i] for i in idx))
            entries.append((len(data), zlib.crc32(raw), len(idx), len(blob), pi))
            data.extend(blob)
    total = len(data) + 16*len(entries) + 32*len(palettes)
    if len(entries) != 40 or total > 14000:
        raise ValueError("Notebook ROM budget or geometry")
    lines = ["#pragma once", '#include "esp_arsenal_asset_block.h"',
             "static constexpr unsigned kNotebookArtworkBytes=%dU;" % total,
             "static const EspArsenalAsset::Block kNotebookBlocks[40]={"]
    lines += ["    {%d,0x%08xU,%d,%d,%d}," % e for e in entries]
    lines += ["};", "alignas(4) static const uint16_t kNotebookPalettes[2][16]={"]
    lines += ["    {" + ",".join("0x%04xU" % v for v in p) + "}," for p in palettes]
    lines += ["};", "alignas(4) static const uint8_t kNotebookRom[%d]={" % len(data)]
    lines += ["    " + ",".join("0x%02x" % v for v in data[i:i+24]) + "," for i in range(0, len(data), 24)]
    content = "\n".join(lines + ["};", ""])
    out = Path(out)
    if not out.exists() or out.read_text() != content:
        out.write_text(content, encoding="ascii")
    print("[NOTEBOOK-ROM-BUILD] assets=%d bodyBands=30 footerBands=10 index4=1 verifiedCRC=40 scratch=4720" % total)
