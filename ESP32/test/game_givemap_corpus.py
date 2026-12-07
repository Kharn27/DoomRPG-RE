#!/usr/bin/env python3
"""Check all original GIVEMAP bytecode witnesses, not a runtime dispatch table."""
import argparse
import hashlib
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from game_complete_script_p3_inventory import MAPS, PROOF, PACK_SHA, parse_pack, parse_bsp, name_hash, require

def row(mid, crc, event, events):
    codes = event["commands"]
    require(event["state"] == 0 and codes[-1]["opcode"] == 8 and
            [c["arg2"] for c in codes] == [0x100]*(len(codes)-1)+[0x10100],
            "terminal state/flags")
    require(sum(c["opcode"] == 9 for c in codes) == 1, "one grant")
    require(next(c for c in codes if c["opcode"] == 9)["arg1"] == 0, "grant operand")
    dialog = next(i for i,c in enumerate(codes) if c["opcode"] in (8,26))
    targets = {e["tile"]:e["index"] for e in events}
    other, absent, final = [], [], 0
    for c in codes:
        if c["opcode"] not in (11,19,20):
            continue
        x,y = c["arg1"]&255, (c["arg1"]>>8)&255
        require(x<32 and y<32, "invalid target")
        tile = x+y*32
        if tile not in targets:
            absent.append(tile)
        elif tile != event["tile"]:
            other.append((targets[tile],tile))
        else:
            final = ((c["arg1"]>>16)&255) if c["opcode"]==11 else min(9,final+1) if c["opcode"]==19 else max(0,final-1)
    require(absent == ([217,248] if mid==6 else []), "legacy absent-target witness")
    require(len(other) == (1 if mid in (1,2) else 0), "other target witness")
    oi,ot = other[0] if other else (65535,0)
    prefix = [mid,len(codes),dialog,final,event["index"],event["tile"],event["first"],oi,ot]
    body = ",".join("{%dU,0x%xU,0x%xU}"%(c["opcode"],c["arg1"],c["arg2"]) for c in codes)
    return "    {"+",".join(str(v)+"U" for v in prefix)+",0x%08xU, {"%crc+body+"}},"

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pak",required=True,type=Path)
    args = parser.parse_args()
    raw=args.pak.read_bytes()
    require(hashlib.sha256(raw).hexdigest()==PACK_SHA,"original PAK SHA")
    entries=parse_pack(raw)
    require(len(entries)==241,"PAK count")
    rows, mids, total = [], [], 0
    for mid,(name,proof) in enumerate(zip(MAPS,PROOF),1):
        crc,flags,data=entries[name_hash(name+".bsp")]
        events,_,_=parse_bsp(data)
        count=sum(len(e["commands"]) for e in events)
        require(flags==0 and (crc,len(events),count)==proof,"BSP identity")
        total+=count
        for e in events:
            if any(c["opcode"]==9 for c in e["commands"]):
                rows.append(row(mid,crc,e,events)); mids.append(mid)
    require(total==3102 and mids==[1,2,3,4,5,6,7,8,12],"GIVEMAP census")
    header=(Path(__file__).resolve().parents[1]/"include"/"cyd_test_givemap_cases.h").read_text()
    actual=[l for l in header.splitlines() if l.startswith("    {")]
    require(rows==actual,"exact C fixture drift")
    print("[GIVEMAP-CORPUS] PASS maps=13 bytecodes=3102 terminals=9 missingTargets=2")
if __name__=="__main__":
    main()
