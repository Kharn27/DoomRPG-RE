#!/usr/bin/env python3
"""SAVE P0: current PAK census + real C snapshot oracle, no save file IO."""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "ESP32/tools"))
from game_complete_script_p3_inventory import MAPS, PROOF, parse_pack, parse_bsp, name_hash, require

# Sprites, enemies, destructibles, humans, crates, lines. Pin the observed
# original map payload identities separately from remastered non-BSP assets.
EXPECTED = (
    (344,30,13,15,10,480), (278,50,15,6,3,448),
    (377,47,17,3,11,500), (342,52,27,5,0,524),
    (408,37,54,10,16,572), (504,85,48,7,12,592),
    (336,43,22,30,6,638), (354,58,12,15,12,676),
    (48,0,3,12,3,207), (215,44,0,7,0,474),
    (179,0,13,0,8,4), (251,50,5,2,2,527), (49,44,2,0,0,28),
)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pak", type=Path, default=ROOT / "sdroot/DoomRPG-ESP32.pak")
    parser.add_argument("--oracle", type=Path, required=True)
    args = parser.parse_args()
    raw = args.pak.read_bytes()
    entries = parse_pack(raw)
    print(f"[SAVE-P0] pakSHA256={hashlib.sha256(raw).hexdigest()} entries={len(entries)}")
    _, flags, data = entries[name_hash("entities.db")]
    require(flags == 0 and len(data) >= 2, "entities.db")
    count = int.from_bytes(data[:2], "little")
    require(0 < count <= 1024 and len(data) == 2 + count*24, "entity records")
    # Match production esp_map_sprite_topology.c: 817-entry lookup,
    # first non-0xff type wins, four-bit subtype, skip no-entity flag.
    defs = {}
    for i in range(count):
        rec = data[2+i*24:2+(i+1)*24]
        key = int.from_bytes(rec[:2], "little")
        if key < 817 and rec[2] != 255:
            defs.setdefault(key, (rec[2], rec[3] & 15))
    exceeded = []
    for name, proof, expected in zip(MAPS, PROOF, EXPECTED):
        crc, flags, bsp = entries[name_hash(name + ".bsp")]
        events, sprites, lines = parse_bsp(bsp)
        commands = sum(len(e["commands"]) for e in events)
        require(flags == 0 and (crc,len(events),commands) == proof, name+" BSP identity")
        types = []
        crates = 0
        for sprite in sprites:
            info = sprite[2] | sprite[3]<<16 | sprite[4]<<24
            key = (info & 511) + (305 if info & 0x40000 else 0)
            t, sub = defs.get(key, (255,0)) if not info & 0x1000000 else (255,0)
            types.append({1:"E",2:"H",12:"D"}.get(t, "."))
            crates += (t,sub) == (12,2)
        vector = "".join(types)
        e,d,h = (vector.count(k) for k in "EDH")
        total = e+d+h
        script = (len(events)+1)//2 + (commands+7)//8
        require((len(sprites),e,d,h,crates,len(lines)) == expected, name+" census drift")
        require(len(sprites)<=1024 and len(lines)<=1024 and e<=100 and crates<=64
                and script<=512, name+" non-topology capacity")
        print(f"[SAVE-P0] {name} crc={crc:08x} sprites={len(sprites)} enemies={e} "
              f"destructibles={d} humans={h} topology={total} crates={crates} "
              f"lines={len(lines)} events={len(events)} commands={commands} scriptBytes={script} "
              f"activationPotentialExcess={max(0,e-64)}", flush=True)
        subprocess.run([str(args.oracle), vector], check=True)
        if total > 100:
            exceeded.append(name)
            # Same original index order, exact boundary 100 then 101.
            for cap in (100,101):
                seen=0
                prefix=[]
                for t in vector:
                    if t != ".":
                        seen += 1
                    prefix.append(t if seen <= cap else ".")
                subprocess.run([str(args.oracle), "".join(prefix)], check=True)
    require(exceeded == ["level04","level05"], "topology overflow set")
    # Static publication gate, NOT an SD fault-injection test.
    save = (ROOT / "ESP32/src/esp_native_gameplay_save.cpp").read_text()
    capture = save[save.index("bool captureRecord("):save.index("bool saveNow(void)")]
    require("!EspMapSpriteTopology_snapshotMonsters(" in capture and
            'V11-CAPTURE-FAILED stage=monster-topology' in capture, "capture gate")
    writer = save[save.index("bool saveNow(void)"):].split("const bool committed",1)[1]
    require(writer.lstrip().startswith("= captured &&"), "publication gate")
    print("[SAVE-P0] PASS corpus and production C capture boundary; SD publication guard static only")

if __name__ == "__main__":
    main()
