#!/usr/bin/env python3
"""Pin the source-side Entrance #503 door/monster fixture (not a visibility oracle)."""
import argparse
import hashlib
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from game_complete_script_p3_inventory import (  # noqa: E402
    PACK_SHA, entity_defs, name_hash, parse_bsp, parse_pack, require, eligible,
)


def verify(raw):
    require(hashlib.sha256(raw).hexdigest() == PACK_SHA, "original PAK SHA256")
    entries = parse_pack(raw)
    require(len(entries) == 241, "original PAK entry count")
    crc, flags, bsp = entries[name_hash("intro.bsp")]
    require((crc, flags, len(bsp)) == (0x623f34e4, 0, 21823), "Entrance identity")
    events, sprites, lines = parse_bsp(bsp)
    require((len(events), len(sprites), len(lines)) == (93, 344, 480), "Entrance counts")
    event = events[71]
    require((event["tile"], event["first"], event["state"], event["flags"]) ==
            (657, 199, 0, 0), "event71 identity")
    require([(c["global_index"], c["opcode"], c["arg1"], c["arg2"])
             for c in event["commands"]] ==
            [(199, 15, 68, 0x300), (200, 15, 67, 0x300)], "event71 commands")
    require(eligible(event, 0, 0, 0x200) == [0, 1], "event71 SELECT eligibility")
    require(lines[67] == bytes([144,168,144,160,48,0,48,34,0,0]) and
            lines[68] == bytes([136,160,136,168,48,0,8,66,0,0]), "door line geometry")
    _, flags, definitions = entries[name_hash("entities.db")]
    require(flags == 0, "entity definitions missing")
    defs = entity_defs(definitions)
    require(sprites[220] == bytes([148,164,17,0,0]) and defs[17] == (1,0),
            "Zombie220 immutable source")
    require(sprites[264] == bytes([180,172,26,0,0]) and defs[26] == (1,3),
            "Imp264 immutable source")
    # Same cell unpacking as EspMapRuntime_getBlockCell; source, not dynamic state.
    block = bsp[-2304:-2048]
    def cell(i):
        return (block[i >> 2] >> ((i & 3) * 2)) & 3
    require((cell(656), cell(657), cell(658), cell(694)) == (0,2,2,0),
            "source block cells")
    require(all(e["tile"] != 656 for e in events), "approach has event")
    require(all((s[1] >> 3) * 32 + (s[0] >> 3) != 656 for s in sprites),
            "approach has base sprite")
    print("[MONSTER-REVEAL-FIXTURE] PASS pak=original map=Entrance crc=623f34e4 "
          "event=71 tile=657 commands=199,200 lines=68,67 "
          "sprites=220,264 approach=656 angle=0 scope=static-only")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pak", type=Path, required=True)
    verify(parser.parse_args().pak.read_bytes())
