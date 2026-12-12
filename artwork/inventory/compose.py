#!/usr/bin/env python3
"""Build a static inventory layout from the approved original; not firmware."""
import argparse
import hashlib
import json
from pathlib import Path
from PIL import Image, ImageOps

SOURCE_SHA256 = "f84e42c2e587dd02e3af42a4c38ac1862f33973752c9b2eb4fc7618653935f96"
MASTER_SHA256 = "5b36fe0ba281570cb3bb401f4fb087b056567758b3e7b6f4af197789843b9d47"
# Coordinates are measured in the 1408x1056 reference view and mapped
# to the actual 1448x1086 source without changing its aspect ratio.
REF = (1408, 1056)
BODY = (0, 120, 1408, 774)
BODY_DST = (0, 40, 320, 189)
TABS = [(260, 10, 610, 99), (616, 10, 950, 99), (954, 10, 1293, 99)]
TAB_DST = [(5, 3, 105, 37), (110, 3, 210, 37), (215, 3, 315, 37)]
BUTTONS = [(137, 896, 698, 1026), (716, 896, 1277, 1026)]
BUTTON_DST = [(5, 194, 157, 237), (163, 194, 315, 237)]
CARDS = [(51, 151, 379, 439), (389, 151, 713, 439),
         (723, 151, 1045, 439), (51, 446, 379, 731),
         (389, 446, 713, 731), (723, 446, 1045, 731)]
COUNTERS = [(277, 169, 355, 210), (611, 169, 688, 210),
            (944, 169, 1019, 210), (277, 461, 355, 503),
            (611, 461, 688, 503)]
KEYS = [(1134, 230, 1337, 326), (1134, 359, 1337, 457),
        (1134, 489, 1337, 585), (1134, 619, 1337, 715)]
FILTER = Image.Resampling.LANCZOS

def crop(source, rect):
    return source.crop(tuple(round(v * source.size[i % 2] / REF[i % 2])
                             for i, v in enumerate(rect)))

def scaled(rect, scale):
    return tuple(v * scale for v in rect)

def contain(canvas, src, rect, scale):
    x0, y0, x1, y1 = scaled(rect, scale)
    art = ImageOps.contain(src, (x1-x0, y1-y0), FILTER)
    canvas.paste(art, (x0 + (x1-x0-art.width)//2,
                       y0 + (y1-y0-art.height)//2))

def body_rect(rect):
    return [round(BODY_DST[i % 2] +
                  (v-BODY[i % 2]) *
                  (BODY_DST[2+i % 2]-BODY_DST[i % 2]) /
                  (BODY[2+i % 2]-BODY[i % 2]))
            for i, v in enumerate(rect)]

def compose(source, scale):
    canvas = Image.new("RGB", (320*scale, 240*scale))
    # Reuse the original structural steel crossbar rather than introduce new art.
    steel = crop(source, (0, 743, 1408, 771))
    band = steel.resize((320*scale, 7*scale), FILTER)
    for y in range(0, 240*scale, band.height):
        canvas.paste(band, (0, y))
    x0, y0, x1, y1 = scaled(BODY_DST, scale)
    canvas.paste(crop(source, BODY).resize((x1-x0, y1-y0), FILTER), (x0,y0))
    for src, dst in zip(TABS, TAB_DST):
        contain(canvas, crop(source, src), dst, scale)
    for src, dst in zip(BUTTONS, BUTTON_DST):
        contain(canvas, crop(source, src), dst, scale)
    return canvas

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=Path(__file__).with_name("source.png"))
    parser.add_argument("--out", type=Path, default=Path(__file__).parent / "generated")
    args = parser.parse_args()
    digest = hashlib.sha256(args.source.read_bytes()).hexdigest()
    if digest not in (SOURCE_SHA256, MASTER_SHA256):
        raise SystemExit("Unapproved source SHA256: " + digest)
    with Image.open(args.source) as original:
        if original.size != ((1280,960) if digest == MASTER_SHA256 else (1448,1086)):
            raise SystemExit("Unexpected source dimensions")
        if "A" in original.getbands() and original.getchannel("A").getextrema() != (255,255):
            raise SystemExit("Expected opaque source")
        source = original.convert("RGB")
    args.out.mkdir(parents=True, exist_ok=True)
    master = source if digest == MASTER_SHA256 else compose(source, 4)
    master.save(args.out / "reference_1280x960.png")
    master.resize((320,240), FILTER).save(args.out / "reference_320x240.png")
    manifest = {
        "source_sha256": digest, "source_is_composed_master": digest == MASTER_SHA256, "size": [320,240], "rectangles": "half-open",
        "tabs": dict(zip(("inventory","status","system"), TAB_DST)),
        "items": dict(zip(("sm_medkit","lg_medkit","soul_sphere","berserker","dog_collar","notebook"),
                          map(body_rect, CARDS))),
        "counters": [body_rect(r) for r in COUNTERS],
        "passive_keys": dict(zip(("green","yellow","blue","red"), map(body_rect, KEYS))),
        "actions": dict(zip(("back","use"), BUTTON_DST)),
        "runtime_integration": False,
    }
    (args.out / "layout.json").write_text(json.dumps(manifest, indent=2)+"\n", encoding="utf-8")

if __name__ == "__main__":
    main()
