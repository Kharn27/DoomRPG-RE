"""Export the canonical UAC backgrounds for sequential SD presentation.

No Pillow, no runtime BMP composition, no firmware integration here.
Run from any directory; default is verification, --write regenerates.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from generate_end_mission_background import compose as compose_end_mission
from compose_death_footer import compose_death_four_actions

ROOT = Path(__file__).resolve().parents[2]
W, H = 320, 240
SIZE = W * H * 2
DEST = Path("sdroot/doomrpg/img")


def compose_player_death(root):
    art = root / "artwork/player_death"
    m = json.loads((art / "manifest.json").read_text(encoding="utf-8"))
    assets = {a["id"]: a for a in m["assets"]}
    order = m["draw_order"]
    hashes = {}
    for line in (art / "SHA256SUMS_BMP.txt").read_text().splitlines():
        digest, name = line.split()
        name = Path(name).name
        if name in hashes:
            raise ValueError("duplicate BMP hash: " + name)
        hashes[name] = digest
    if (m["screen"]["w"], m["screen"]["h"]) != (W, H):
        raise ValueError("PLAYERDEATH invalid screen")
    if (len(m["assets"]) != 31 or len(assets) != 31 or len(order) != 31
            or set(order) != set(assets)
            or set(hashes) != {"player_death_" + k + ".bmp" for k in order}):
        raise ValueError("PLAYERDEATH invalid inventory")
    if set(p.name for p in (art / "bmp").glob("*.bmp")) != set(hashes):
        raise ValueError("PLAYERDEATH unexpected source BMP")
    if list((root / DEST).glob("player_death_*.bmp")):
        raise ValueError("PLAYERDEATH obsolete source BMP in SD staging")
    frame = bytearray(SIZE)
    covered = bytearray(W * H)
    for name in order:
        a = assets[name]
        x, y, w, h = (a[k] for k in ("x", "y", "w", "h"))
        fn = "player_death_" + name + ".bmp"
        raw = (art / "bmp" / fn).read_bytes()
        if not (a["bmp"] == fn and a["file"] == "bmp/" + fn and a["opaque"] is True
                and w > 0 and h > 0 and 0 <= x <= W-w and 0 <= y <= H-h
                and len(raw) == 122+w*h*4
                and hashlib.sha256(raw).hexdigest() == hashes[fn]
                and raw[:2] == b"BM"
                and struct.unpack_from("<I", raw, 2)[0] == len(raw)
                and struct.unpack_from("<I", raw, 10)[0] == 122
                and struct.unpack_from("<IiiHHI", raw, 14) == (108,w,h,1,32,3)
                and struct.unpack_from("<IIII", raw, 54) ==
                    (0xff0000,0xff00,0xff,0xff000000)):
            raise ValueError("PLAYERDEATH invalid BMP: " + name)
        for j in range(h):
            for i in range(w):
                offset = 122 + 4*((h-1-j)*w+i)
                b, g, r, alpha = raw[offset:offset+4]
                dest = (y+j)*W+x+i
                if alpha != 255 or covered[dest]:
                    raise ValueError("PLAYERDEATH invalid coverage: " + name)
                covered[dest] = 1
                struct.pack_into("<H", frame, dest*2,
                                 ((r&248)<<8)|((g&252)<<3)|(b>>3))
    if not all(covered):
        raise ValueError("PLAYERDEATH uncovered pixels")
    if (m["background_rgb565_bytes"] != SIZE
            or hashlib.sha256(frame).hexdigest() != m["background_rgb565_sha256"]
            or frame != (art / "background_320x240.rgb565").read_bytes()):
        raise ValueError("PLAYERDEATH canonical background mismatch")
    return bytes(frame)


def export(root, write=False):
    end = compose_end_mission(root)
    death = compose_player_death(root)
    outputs = {
        "end_mission_background.rgb565": struct.pack("<%dH" % len(end), *end),
        "player_death_background.rgb565": death,
        "player_death_four_actions.rgb565": compose_death_four_actions(death),
    }
    # Both source inventories must pass before any output is written.
    for name, payload in outputs.items():
        if len(payload) != SIZE:
            raise ValueError("invalid output size: " + name)
    for name, payload in outputs.items():
        path = root / DEST / name
        if write:
            path.write_bytes(payload)
        if path.read_bytes() != payload:
            raise ValueError("stale SD background: " + name)
        print(f"[UAC-EXPORT] PASS {name} bytes={len(payload)} "
              f"SHA256={hashlib.sha256(payload).hexdigest()}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="regenerate SD files")
    args = parser.parse_args()
    export(ROOT, args.write)
