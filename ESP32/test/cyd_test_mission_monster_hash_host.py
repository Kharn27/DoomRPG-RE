"""Compile the actual P3c hash helper in an Arduino word-macro environment."""
from pathlib import Path
import struct
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = (root / "ESP32/src/cyd_test_mission_monster_suite.cpp").read_text()
start = src.index("uint32_t topologySnapshotFNV(")
end = src.index("\nbool projection(", start)
helper = src[start:end]

def fnv(records, order):
    h = 2166136261
    for b in b"".join(struct.pack("<HHHB", *r) for r in records) + struct.pack("<H", order):
        h = ((h ^ b) * 16777619) & 0xffffffff
    return h

records = [(89, 0x3d07, 41, 0), (179, 0x3900, 0, 0x80)]
changed = [(89, 0x3907, 0, 0x80), records[1]]
a, b = fnv(records, 209), fnv(changed, 209)
assert a != b
program = """
#include <stdint.h>
#include <assert.h>
#include "esp_map_sprite_topology.h"
inline uint16_t makeWord(uint16_t w) { return w; }
#define word(...) makeWord(__VA_ARGS__)
""" + helper + f"""
int main() {{
    EspMapSpriteTopologyMonsterSnapshot s{{}};
    s.count=2; s.nextLinkOrder=209;
    s.records[0]={{89,0x3d07,41,0,0}};
    s.records[1]={{179,0x3900,0,0x80,0}};
    assert(topologySnapshotFNV(s)==0x{a:08x}U);
    s.records[0].linkState=0x3907;
    s.records[0].linkOrder=0;
    s.records[0].visualState=0x80;
    assert(topologySnapshotFNV(s)==0x{b:08x}U);
}}
"""
with tempfile.TemporaryDirectory() as d:
    p = Path(d) / "hash.cpp"
    exe = Path(d) / "hash"
    p.write_text(program)
    subprocess.run(["c++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
                    "-I" + str(root / "ESP32/include"), str(p), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print("MISSION MONSTER topology hash: Arduino word macro, original and hidden/unlinked FNV PASS")
