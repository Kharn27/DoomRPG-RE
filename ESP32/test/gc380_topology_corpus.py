#!/usr/bin/env python3
"""GC380 census of the original 13 BSPs, using the existing verified PAK parser."""
from pathlib import Path
import hashlib
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from game_complete_script_p3_inventory import (PACK_SHA, MAPS, PROOF, parse_pack,
    parse_bsp, name_hash, entity_defs)
EXPECTED = [(30,13,15),(50,15,6),(47,17,3),(52,27,5),(37,54,10),
            (85,48,7),(43,22,30),(58,12,15),(0,3,12),(44,0,7),
            (0,13,0),(50,5,2),(44,2,0)]
def main():
    raw = Path(sys.argv[1]).read_bytes()
    assert hashlib.sha256(raw).hexdigest() == PACK_SHA
    entries = parse_pack(raw)
    assert len(entries) == 241
    defs = entity_defs(entries[name_hash("entities.db")][2])
    maximum = 0
    for name, proof, expected in zip(MAPS, PROOF, EXPECTED):
        crc, flags, data = entries[name_hash(name + ".bsp")]
        assert crc == proof[0] and flags == 0
        _, sprites, _ = parse_bsp(data)
        counts = {1:0,12:0,2:0}
        indices = []
        for i, sprite in enumerate(sprites):
            info = sprite[2] | sprite[3] << 16 | sprite[4] << 24
            key = (info & 511) + (305 if info & 0x40000 else 0)
            kind = defs.get(key, (255,0))[0]
            if not info & 0x1000000 and kind in counts:
                counts[kind] += 1
                indices.append(i)
        actual = tuple(counts[k] for k in (1,12,2))
        assert actual == expected, (name,actual,expected)
        assert len(indices) <= 147 and max(indices, default=0) < 512
        maximum = max(maximum,len(indices))
        print("[GC380-CORPUS]", name, f"crc={crc:08x}", "sprites", len(sprites),
              "enemy/destructible/human", actual, "tracked", len(indices))
    assert maximum == 140
    print("[GC380-CORPUS] PASS 13/13 max=140 capacity=147 section=816")
if __name__ == "__main__":
    main()
