#!/usr/bin/env python3
"""SPRITE-REMASTER P2a host: actual atelier PNGs and original PAK."""
import copy
import json
import struct
import os
import shlex
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/"ESP32/tools"))
import import_sprite_variant as sv


class VariantHost(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dir = ROOT/"bsp/atelier/variantes/shotgun_guy"
        cls.catalogue = json.loads((ROOT/"bsp/atelier/mappings.json").read_text())
        cls.original = (ROOT/"sdroot/DoomRPG-ESP32-original.pak").read_bytes()
        cls.delivered = (ROOT/"sdroot/DoomRPG-ESP32.pak").read_bytes()
        cls.capacity = sv.partition_capacity(ROOT/"ESP32/partitions_cyd_raw_pak.csv")
        cls.variant, cls.details = sv.build_variant(cls.dir, cls.catalogue)

    def test_native_wire_and_alias(self):
        logical, palette, frames = sv.decode_variant(self.variant)
        self.assertEqual(logical, 17)
        self.assertEqual(len(palette), 16)
        self.assertEqual(len(frames), 7)
        self.assertEqual(frames[1], frames[5])
        d = lambda i: sv.SV_FRAME.unpack_from(self.variant, sv.SV_HEADER.size+i*sv.SV_FRAME.size)
        self.assertEqual(d(1), d(5))
        self.assertEqual(self.details["physical_frames"], 6)
        self.assertEqual(self.details["mask_bytes"], 1825)
        self.assertEqual(self.details["texel_bytes"], 3030)
        self.assertEqual(len(self.variant), 5019)

    def test_column_and_nibble_order(self):
        # row-major [0, transparent; 1, 2; transparent, 3]
        mask, packed, count = sv.pack_pixels(bytes([0,16,1,2,16,3]), 2, 3)
        self.assertEqual((mask, packed, count), (b"\x03\x06", b"\x10\x32", 4))
        self.assertEqual(sv.unpack_pixels(mask, packed, 2, 3), bytes([0,16,1,2,16,3]))
        mask, packed, count = sv.pack_pixels(bytes([15,16,3,7]), 2, 2)
        self.assertEqual((mask, packed, count), (b"\x03\x02", b"\x3f\x07", 3))
        with self.assertRaises(ValueError):
            sv.unpack_pixels(mask, b"\x3f\xf7", 2, 2)
        with self.assertRaises(ValueError):
            sv.unpack_pixels(b"\x83\x02", packed, 2, 2)
        with self.assertRaises(ValueError):
            sv.pack_pixels(bytes([17]), 1, 1)

    def test_preservation_and_capacity(self):
        output = sv.append_variant(self.original, "shotgun_guy", self.variant, self.catalogue)
        old, p = sv.read_pack(self.original)
        new, q = sv.read_pack(output)
        self.assertEqual(output, self.delivered, "checked-in SD PAK must match approved PNGs")
        self.assertEqual(len(new), len(old)+1)
        self.assertEqual(len(output)-len(self.original), 5039)
        self.assertEqual(output[q:q+len(self.original)-p], self.original[p:])
        for key, (o, s, c, f) in old.items():
            self.assertEqual(new[key], (o+sv.ENTRY.size,s,c,f))
        self.assertEqual(sv.entry_bytes(output, new, "variants/shotgun_guy.bin"), self.variant)
        before = sv.pack_report(self.original, self.capacity)
        after = sv.pack_report(output, self.capacity)
        self.assertEqual((before["entries"], before["pack_bytes"]), (241,2457398))
        self.assertEqual(before["index_fnv"], "3a51cc4d")
        self.assertEqual(before["payload_fnv"], "4eb90778")
        self.assertEqual(after["metadata_bytes"], before["metadata_bytes"])
        # Main and the subtype10 combined runner have two explicitly qualified
        # partition sizes. Preserve exact PAK bytes/erase footprint for both;
        # do not weaken the capacity gate or enlarge the partition here.
        expected_headroom = {0x270000: 86016, 0x260000: 20480}
        self.assertIn(self.capacity, expected_headroom)
        self.assertEqual(after["erase_bytes"], 0x25b000)
        self.assertEqual(after["aligned_headroom"], expected_headroom[self.capacity])
        for capacity, headroom in expected_headroom.items():
            report = sv.pack_report(output, capacity)
            self.assertEqual(report["erase_bytes"], 0x25b000)
            self.assertEqual(report["aligned_headroom"], headroom)
        self.assertEqual(after["index_fnv"], "f3354d5d")
        self.assertEqual(after["payload_fnv"], "8c750b5b")
        self.assertEqual(output, sv.append_variant(self.original, "shotgun_guy", self.variant, self.catalogue))
        with self.assertRaises(ValueError):
            sv.append_variant(output, "shotgun_guy", self.variant, self.catalogue)
        with self.assertRaises(ValueError):
            sv.pack_report(output, after["erase_bytes"]-4096)
        print("[SPRITE-IMPORT] before", before, "after", after)

    def test_c_runtime(self):
        # The C reader consumes the actual SV1 entry and compares reconstructed
        # row-major palette indices directly to the approved PNGs (not to the
        # Python decoder). The production selection policy is compiled too.
        manifest = json.loads((self.dir/"manifest.json").read_text())
        by_frame = {alias: frame for frame in manifest["frames"] for alias in frame["aliases"]}
        expected = bytearray(struct.pack("<16H", *(int(v,16) for v in manifest["palette_rgb565"])))
        for i in range(7):
            frame = by_frame[i]
            expected.extend(bytes(frame[k] for k in ("x_min","y_min","width","height")))
            with sv.Image.open(self.dir/frame["png"]) as im:
                expected.extend(im.tobytes())
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp)
            asset, pixels, exe = (directory/name for name in ("variant.bin","pixels.bin","test"))
            asset.write_bytes(self.variant)
            pixels.write_bytes(expected)
            subprocess.run(shlex.split(os.environ.get("CC","cc")) + [
                "-std=c11","-O2","-Wall","-Wextra","-Werror",
                "-I", str(ROOT/"ESP32/include"),
                str(ROOT/"ESP32/src/esp_native_sprite_variant.c"),
                str(ROOT/"ESP32/test/sprite_variant_runtime_host.c"),
                "-o", str(exe)], check=True)
            subprocess.run([str(exe),str(asset),str(pixels)], check=True)
        renderer = (ROOT/"ESP32/src/esp_native_sprite_renderer.c").read_text()
        self.assertIn("EspNativeSpriteVariant_select(logical, entityType,",renderer)
        self.assertIn("return loadFramePayload(sources, glow, frame, location, seenLogical, stats);",renderer)
        self.assertIn("loadMapFramePayload(sources, glow, frame, &deferredLocation,",renderer)
        self.assertIn("VariantContext variants = {0};",renderer)

    def test_fail_closed(self):
        broken = bytearray(self.original)
        broken[-1] ^= 1
        with self.assertRaises(ValueError):
            sv.append_variant(bytes(broken), "shotgun_guy", self.variant, self.catalogue)
        broken = bytearray(self.variant)
        # First frame mask offset outside entry.
        struct.pack_into("<I", broken, sv.SV_HEADER.size+4, len(broken))
        with self.assertRaises(ValueError):
            sv.decode_variant(bytes(broken))
        bad_catalogue = copy.deepcopy(self.catalogue)
        bad_catalogue["source_files"]["mappings.bin"]["git_blob_sha"] = "0"*40
        with self.assertRaises(ValueError):
            sv.append_variant(self.original, "shotgun_guy", self.variant, bad_catalogue)
        manifest = json.loads((self.dir/"manifest.json").read_text())
        for edit in ("anchor", "alias", "palette", "digest", "missing"):
            with tempfile.TemporaryDirectory() as tmp:
                directory = Path(tmp)
                for png in self.dir.glob("*.png"):
                    (directory/png.name).write_bytes(png.read_bytes())
                m = copy.deepcopy(manifest)
                if edit == "anchor":
                    m["frames"][0]["x_min"] += 1
                elif edit == "alias":
                    m["frames"][0]["aliases"].append(1)
                elif edit == "palette":
                    m["palette_source_bgr565"][0] = "ffff"
                elif edit == "digest":
                    m["frames"][0]["sha256"] = "0"*64
                else:
                    m["frames"].pop()
                (directory/"manifest.json").write_text(json.dumps(m))
                with self.subTest(edit=edit), self.assertRaises(ValueError):
                    sv.build_variant(directory, self.catalogue)


if __name__ == "__main__":
    unittest.main(verbosity=2)
