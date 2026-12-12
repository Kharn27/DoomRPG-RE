#!/usr/bin/env python3
"""Offline, additive sprite-variant importer (PAK v2, no runtime PNG).

Usage from repository root:
  python ESP32/tools/import_sprite_variant.py bsp/atelier/variantes/shotgun_guy \
      --pak sdroot/DoomRPG-ESP32.pak --output /tmp/DoomRPG-ESP32-remaster.pak

The output is a candidate PAK, not a firmware integration. Each named variant
is an independent PAK entry variants/<name>.bin; original resource bytes,
mapping IDs and CRCs remain unchanged. No source file is overwritten.

SV1 little-endian wire format:
  <8sHHHHI> magic, version, base logical ID, dense frame count, palette words,
             total entry bytes
  frame_count * <BBBBIIHH> x_min, y_min, width, height, mask offset,
             texel offset, mask bytes, texel bytes (entry-relative)
  16 * uint16 source BGR565
  unique masks/texels, columns left-to-right, rows top-to-bottom;
             mask LSB-first, opaque texels low nibble first, zero padding.
Aliases share exactly the same descriptor and payload ranges.
"""
from __future__ import annotations

import argparse
import hashlib
import io
import json
import re
import struct
import zlib
from pathlib import Path

from PIL import Image

from build_asset_pack import HEADER, ENTRY, MAGIC, VERSION, fnv1a32_name

ROOT = Path(__file__).resolve().parents[2]
SV_HEADER = struct.Struct("<8sHHHHI")
SV_FRAME = struct.Struct("<BBBBIIHH")
SV_MAGIC = b"DRPGSV1\0"
SECTOR = 4096
MAX_ENTRIES = 4096


def require(condition, message):
    if not condition:
        raise ValueError(message)


def fnv(data):
    h = 0x811C9DC5
    for byte in data:
        h = ((h ^ byte) * 0x01000193) & 0xFFFFFFFF
    return f"{h:08x}"


def crc(data):
    return zlib.crc32(data) & 0xFFFFFFFF


def git_blob(data):
    return hashlib.sha1(f"blob {len(data)}\0".encode("ascii") + data).hexdigest()


def read_pack(data):
    require(len(data) >= HEADER.size, "truncated PAK header")
    magic, version, count, index, payload = HEADER.unpack_from(data)
    require(magic == MAGIC and version == VERSION, "not a PAK v2")
    require(0 < count <= MAX_ENTRIES and index == HEADER.size
            and payload == index + count * ENTRY.size <= len(data),
            "invalid PAK index bounds")
    entries = {}
    ranges = []
    previous = 0
    for i in range(count):
        name, offset, size, checksum, flags = ENTRY.unpack_from(data, index + i * ENTRY.size)
        require(name > previous and flags in (0, 1), "invalid PAK index record")
        require(payload <= offset <= len(data) and size <= len(data) - offset,
                "PAK entry out of bounds")
        require(flags == 0 or size == 0, "directory has payload")
        require(crc(data[offset:offset + size]) == checksum, "PAK entry CRC mismatch")
        if size:
            ranges.append((offset, offset + size))
        entries[name] = (offset, size, checksum, flags)
        previous = name
    cursor = payload
    for start, end in sorted(ranges):
        require(start == cursor, "PAK payload overlap or gap")
        cursor = end
    require(cursor == len(data), "unindexed PAK trailing bytes")
    return entries, payload


def entry_bytes(data, entries, name):
    key = fnv1a32_name(name)
    require(key in entries, f"missing PAK resource: {name}")
    offset, size, _, flags = entries[key]
    require(flags == 0, f"not a PAK file: {name}")
    return data[offset:offset + size]


def original_geometry(catalogue, logical):
    require(catalogue["schema_version"] == 1, "unsupported atelier schema")
    result = {}
    for shape in catalogue["shapes"]:
        for alias in shape["aliases"]:
            if alias["logical_id"] == logical:
                frame = alias["frame"]
                require(frame not in result, "duplicate original frame")
                result[frame] = tuple(shape[k] for k in ("x_min", "y_min", "width", "height"))
    require(0 < len(result) <= 16 and set(result) == set(range(len(result))),
            "unsupported or unknown original logical frame group")
    return result


def pack_pixels(indices, w, h):
    require(len(indices) == w * h and all(v <= 16 for v in indices),
            "invalid pixel indices")
    pitch = (h + 7) // 8
    mask = bytearray(w * pitch)
    texels = bytearray()
    count = 0
    for x in range(w):
        for y in range(h):
            v = indices[y * w + x]
            if v == 16:
                continue
            mask[x * pitch + y // 8] |= 1 << (y % 8)
            if count & 1:
                texels[-1] |= v << 4
            else:
                texels.append(v)
            count += 1
    require(0 < count <= 4096 and len(mask) <= 512 and len(texels) <= 2048,
            "sprite exceeds native bounds or is empty")
    return bytes(mask), bytes(texels), count


def unpack_pixels(mask, texels, w, h):
    """Independent row-major decoder using the rank of each opaque pixel."""
    pitch = (h + 7) // 8
    require(len(mask) == w * pitch, "mask length mismatch")
    columns = [int.from_bytes(mask[x*pitch:(x+1)*pitch], "little") for x in range(w)]
    require(all(c >> h == 0 for c in columns), "nonzero mask padding")
    prefixes = [0]
    for column in columns:
        prefixes.append(prefixes[-1] + column.bit_count())
    count = prefixes[-1]
    require(count > 0 and len(texels) == (count + 1) // 2, "texel length mismatch")
    require(not (count & 1) or texels[-1] >> 4 == 0, "nonzero nibble padding")
    result = bytearray([16]) * (w * h)
    for y in range(h):
        for x, column in enumerate(columns):
            if (column >> y) & 1:
                rank = prefixes[x] + (column & ((1 << y) - 1)).bit_count()
                result[y*w+x] = (texels[rank//2] >> (4*(rank & 1))) & 15
    return bytes(result)


def read_png(path, frame, geometry, expected_rgb):
    require(path.is_file() and path.parent == path.resolve().parent, "invalid PNG path")
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == frame["sha256"], "PNG SHA256 mismatch")
    if "git_blob_sha" in frame:
        require(git_blob(data) == frame["git_blob_sha"], "PNG blob SHA mismatch")
    _, _, w, h = geometry
    with Image.open(io.BytesIO(data)) as im:
        require(im.format == "PNG" and im.mode == "P" and im.size == (w, h)
                and getattr(im, "n_frames", 1) == 1, "not a matching indexed PNG")
        transparency = im.info.get("transparency")
        if isinstance(transparency, int):
            require(transparency == 16, "wrong transparent index")
        else:
            require(isinstance(transparency, bytes) and len(transparency) >= 17
                    and transparency[:16] == b"\xff"*16 and transparency[16] == 0,
                    "invalid palette alpha")
        palette = im.getpalette()
        require(palette is not None and len(palette) >= 51, "missing PNG palette")
        words = tuple((palette[i] >> 3) << 11 | (palette[i+1] >> 2) << 5 |
                      (palette[i+2] >> 3) for i in range(0, 48, 3))
        require(words == expected_rgb, "PNG palette mismatch")
        indices = im.tobytes()
    mask, texels, count = pack_pixels(indices, w, h)
    require(count == frame["opaque_pixels"], "opaque pixel count mismatch")
    for key, actual in (("mask_bytes_manifest_original", len(mask)),
                        ("packed_bytes_estimate", len(texels))):
        require(key not in frame or frame[key] == actual, f"{key} mismatch")
    require(unpack_pixels(mask, texels, w, h) == indices, "PNG roundtrip mismatch")
    return mask, texels, indices


def decode_variant(data):
    require(len(data) >= SV_HEADER.size, "truncated variant")
    magic, version, logical, count, words, size = SV_HEADER.unpack_from(data)
    require(magic == SV_MAGIC and version == 1 and 0 < logical < 256
            and 0 < count <= 16 and words == 16 and size == len(data),
            "invalid variant header")
    palette_at = SV_HEADER.size + count * SV_FRAME.size
    payload_at = palette_at + 32
    require(payload_at <= size, "truncated variant table")
    palette = struct.unpack_from("<16H", data, palette_at)
    frames, ranges, descriptors = {}, [], set()
    for i in range(count):
        d = SV_FRAME.unpack_from(data, SV_HEADER.size + i*SV_FRAME.size)
        x, y, w, h, mo, to, ml, tl = d
        require(0 < w <= 64 and 0 < h <= 64 and x+w <= 64 and y+h <= 64,
                "invalid frame geometry")
        require(payload_at <= mo <= size and 0 < ml <= min(512, size-mo)
                and payload_at <= to <= size and 0 < tl <= min(2048, size-to),
                "variant payload out of bounds")
        if d not in descriptors:
            ranges.extend(((mo, mo+ml), (to, to+tl)))
            descriptors.add(d)
        frames[i] = ((x, y, w, h), unpack_pixels(data[mo:mo+ml], data[to:to+tl], w, h))
    cursor = payload_at
    for start, end in sorted(ranges):
        require(start == cursor, "variant payload overlap or gap")
        cursor = end
    require(cursor == size, "unreferenced variant payload")
    return logical, palette, frames


def build_variant(directory, catalogue):
    directory = directory.resolve()
    manifest = json.loads((directory / "manifest.json").read_text(encoding="utf-8"))
    logical = manifest["base_logical_id"]
    require(type(logical) is int and 0 < logical < 256, "invalid base logical ID")
    expected = original_geometry(catalogue, logical)
    require(manifest["transparent_index"] == 16, "unsupported transparent index")
    rgb = tuple(int(v, 16) for v in manifest["palette_rgb565"])
    bgr = tuple(int(v, 16) for v in manifest["palette_source_bgr565"])
    require(len(rgb) == len(bgr) == 16 and all(0 <= v <= 65535 for v in rgb+bgr),
            "invalid palette size/word")
    require(bgr == tuple(((v & 31) << 11) | (v & 0x7e0) | (v >> 11) for v in rgb),
            "source BGR565 mismatch")
    offset = SV_HEADER.size + len(expected)*SV_FRAME.size + 32
    payload = bytearray()
    descriptors, originals = {}, {}
    mask_bytes = texel_bytes = 0
    for frame in sorted(manifest["frames"], key=lambda f: f["frame"]):
        i = frame["frame"]
        aliases = frame["aliases"]
        geometry = tuple(frame[k] for k in ("x_min", "y_min", "width", "height"))
        require(all(type(v) is int for v in geometry), "noninteger geometry")
        require(type(i) is int and i in expected and i in aliases
                and len(set(aliases)) == len(aliases), "invalid alias group")
        for a in aliases:
            require(type(a) is int and a in expected and a not in descriptors
                    and geometry == expected[a], "alias or original geometry mismatch")
        x, y, w, h = geometry
        require(0 < w <= 64 and 0 < h <= 64 and 0 <= x <= 64-w and 0 <= y <= 64-h,
                "sprite exceeds 64x64 canvas")
        filename = frame["png"]
        require(re.fullmatch(r"[a-zA-Z0-9_-]+\.png", filename) is not None,
                "invalid PNG filename")
        mask, texels, indices = read_png(directory / filename, frame, geometry, rgb)
        mo = offset + len(payload)
        payload.extend(mask)
        to = offset + len(payload)
        payload.extend(texels)
        mask_bytes += len(mask)
        texel_bytes += len(texels)
        d = SV_FRAME.pack(x, y, w, h, mo, to, len(mask), len(texels))
        for a in aliases:
            descriptors[a] = d
            originals[a] = (geometry, indices)
    require(set(descriptors) == set(expected), "variant must cover all original frames")
    result = (SV_HEADER.pack(SV_MAGIC, 1, logical, len(expected), 16, offset+len(payload))
              + b"".join(descriptors[i] for i in range(len(expected)))
              + struct.pack("<16H", *bgr) + payload)
    result = bytes(result)
    require(decode_variant(result) == (logical, bgr, originals), "wire roundtrip mismatch")
    return result, {"logical": logical, "frames": len(expected),
                    "physical_frames": len(set(descriptors.values())),
                    "mask_bytes": mask_bytes, "texel_bytes": texel_bytes,
                    "palette_bytes": 32, "metadata_bytes": offset-32,
                    "variant_bytes": len(result)}


def append_variant(data, name, variant, catalogue):
    require(re.fullmatch(r"[a-z][a-z0-9_]{0,47}", name) is not None, "invalid variant name")
    entries, payload = read_pack(data)
    for filename, info in catalogue["source_files"].items():
        original = entry_bytes(data, entries, filename)
        require(len(original) == info["bytes"] and git_blob(original) == info["git_blob_sha"],
                f"original resource differs from atelier: {filename}")
    decode_variant(variant)
    key = fnv1a32_name(f"variants/{name}.bin")
    require(key != 0 and key not in entries and len(entries) < MAX_ENTRIES,
            "variant hash already present or PAK index full")
    updated = {k: (o+ENTRY.size, s, c, f) for k, (o, s, c, f) in entries.items()}
    updated[key] = (len(data)+ENTRY.size, len(variant), crc(variant), 0)
    result = (HEADER.pack(MAGIC, VERSION, len(updated), HEADER.size, payload+ENTRY.size)
              + b"".join(ENTRY.pack(k, *updated[k]) for k in sorted(updated))
              + data[payload:] + variant)
    checked, new_payload = read_pack(result)
    require(checked == updated and result[new_payload:new_payload+len(data)-payload]
            == data[payload:] and entry_bytes(result, checked, f"variants/{name}.bin") == variant,
            "PAK preservation check failed")
    return result


def partition_capacity(csv_path):
    for line in csv_path.read_text(encoding="utf-8").splitlines():
        fields = [v.strip() for v in line.split(",")]
        if fields[0] == "spiffs":
            return int(fields[4], 0)
    raise ValueError("raw spiffs partition missing")


def pack_report(data, capacity):
    entries, payload = read_pack(data)
    index_bytes = payload - HEADER.size
    align = lambda n: (n + SECTOR - 1) // SECTOR * SECTOR
    metadata = align(SECTOR + index_bytes)
    staged = len(data) - payload
    erased = align(metadata + staged)
    require(capacity % SECTOR == 0 and erased <= capacity, "candidate exceeds raw PAK partition")
    return {"pack_bytes": len(data), "entries": len(entries),
            "index_fnv": fnv(data[HEADER.size:payload]), "payload_fnv": fnv(data[payload:]),
            "staged_bytes": staged, "metadata_bytes": metadata,
            "partition_bytes": capacity, "erase_bytes": erased,
            "raw_headroom": capacity-metadata-staged, "aligned_headroom": capacity-erased}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("variant", type=Path)
    parser.add_argument("--pak", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--catalogue", type=Path, default=ROOT/"bsp/atelier/mappings.json")
    parser.add_argument("--partition-csv", type=Path, default=ROOT/"ESP32/partitions_cyd_raw_pak.csv")
    args = parser.parse_args()
    try:
        require(not args.output.exists() and args.output.resolve() != args.pak.resolve(),
                "output must be a new file, never overwrite input")
        catalogue = json.loads(args.catalogue.read_text(encoding="utf-8"))
        source = args.pak.read_bytes()
        variant, details = build_variant(args.variant, catalogue)
        result = append_variant(source, args.variant.name, variant, catalogue)
        capacity = partition_capacity(args.partition_csv)
        before, after = pack_report(source, capacity), pack_report(result, capacity)
        with args.output.open("xb") as f:
            f.write(result)
        print(json.dumps({"variant": details, "before": before, "after": after,
                          "growth_bytes": len(result)-len(source),
                          "sha256": hashlib.sha256(result).hexdigest(),
                          "roundtrip": "PASS", "runtime_integration": False}, indent=2))
    except (OSError, ValueError, KeyError, TypeError, struct.error) as exc:
        parser.exit(1, f"[SPRITE-IMPORT] ERROR: {exc}\n")


if __name__ == "__main__":
    main()
