#!/usr/bin/env python3
"""Pin the original Sector1 subtype10 source geometry; not a live collision oracle."""
import argparse
import hashlib
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from game_complete_script_p3_inventory import PACK_SHA, entity_defs, name_hash, parse_bsp, parse_pack, require

def verify(raw):
    require(hashlib.sha256(raw).hexdigest()==PACK_SHA,"original PAK SHA256")
    entries=parse_pack(raw)
    crc,flags,bsp=entries[name_hash("level01.bsp")]
    require((crc,flags,len(bsp))==(0xf60dfb2b,0,16521),"Sector1 BSP identity")
    events,sprites,lines=parse_bsp(bsp)
    require((len(events),len(sprites),len(lines))==(84,278,448),"Sector1 counts")
    _,flags,defs_raw=entries[name_hash("entities.db")]
    require(flags==0,"entity definitions missing")
    defs=entity_defs(defs_raw)
    require(sprites[133]==bytes([92,68,85,0,0]) and defs[85]==(6,2),"Shell Clip133 identity")
    require(sprites[149]==bytes([100,68,47,0,0]) and defs[47]==(1,10),"Infernis149 identity")
    require(sprites[147]==bytes([100,60,130,0,0]) and defs[130]==(12,1),"north barrel147")
    require(sprites[158]==bytes([108,68,20,0,0]) and defs[20]==(1,1),"east Hellhound158")
    def tile(s): return (s[1]>>3)*32+(s[0]>>3)
    require([i for i,s in enumerate(sprites) if tile(s)==267]==[133],"spawn only Shell Clip")
    require([i for i,s in enumerate(sprites) if tile(s)==268]==[149],"target only Infernis")
    require(not any(e["tile"] in (267,268) for e in events),"pair event free")
    block=bsp[-2304:-2048]
    def cell(i): return (block[i>>2]>>((i&3)*2))&3
    require(tuple(cell(i) for i in (267,268,236,269,300))==(0,0,0,0,1),"block cells")
    print("[SUBTYPE10-SPAWN-SOURCE] PASS map=2 spawn=267 angle=0 pickup=133 target=268 monster=149 scope=immutable-only")

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--pak",type=Path,required=True)
    verify(p.parse_args().pak.read_bytes())
