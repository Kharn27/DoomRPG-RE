#!/usr/bin/env python3
"""All 13 original BSPs and first-wins entity metadata, then real C radius cells."""
import argparse
import hashlib
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tools"))
from game_complete_script_p3_inventory import PACK_SHA, MAPS, PROOF, parse_pack, parse_bsp, name_hash, require

EXPECTED_DEFS={135:(7,0,0),139:(7,0,0),140:(7,0,0),142:(7,0,0),
               338:(7,4,0),339:(7,3,0),359:(7,5,0),360:(7,0,0)}
COUNTS=((15,10),(14,13),(15,11),(14,14),(11,9),(0,18),(22,11),
        (7,24),(12,6),(6,6),(0,0),(5,30),(0,6))

def metadata(data):
    count=struct.unpack_from("<H",data)[0]
    require(count==115 and len(data)==2+24*count,"entity record layout")
    result={}
    for i in range(count):
        key,t,sub,parm=struct.unpack_from("<HBBi",data,2+i*24)
        if key<817:
            result.setdefault(key,(t,sub,parm))
    return result

def sprite_info(raw):
    return raw[2]|raw[3]<<16|raw[4]<<24

def sprite_def(raw):
    info=sprite_info(raw)
    return (info&511)+(305 if info&0x40000 else 0)

def audit(pak):
    raw=pak.read_bytes()
    require(hashlib.sha256(raw).hexdigest()==PACK_SHA,"original PAK SHA")
    entries=parse_pack(raw)
    require(len(entries)==241,"PAK count")
    crc,flags,data=entries[name_hash("entities.db")]
    require(crc==0x4f2be32d and flags==0,"entity DB identity")
    defs=metadata(data)
    require({k:v for k,v in defs.items() if v[0]==7}==EXPECTED_DEFS,"type7 metadata")
    rows=[]
    for mid,(name,proof,expected) in enumerate(zip(MAPS,PROOF,COUNTS),1):
        crc,flags,data=entries[name_hash(name+".bsp")]
        events,sprites,lines=parse_bsp(data)
        require(flags==0 and (crc,len(events),sum(len(e["commands"]) for e in events))==proof,"BSP identity")
        sp=[(i,sprite_def(b)) for i,b in enumerate(sprites) if defs.get(sprite_def(b),(255,))[0]==7]
        li=[(i,305+struct.unpack_from("<H",b,4)[0]) for i,b in enumerate(lines) if defs.get(305+struct.unpack_from("<H",b,4)[0],(255,))[0]==7]
        require((len(sp),len(li))==expected,"type7 census "+name)
        require(all(not sprite_info(sprites[i])&0x1010000 for i,k in sp),"original visible/linked sprites")
        require(all(defs[k][2]==0 for i,k in sp+li),"hurtable decoration requires a native owner")
        if mid==4:
            require(sprites[156]==bytes([100,196,135,0,0]) and sprites[166]==bytes([108,204,130,0,0]) and sprite_def(sprites[182])==130 and (sprites[182][0]//8,sprites[182][1]//8)==(14,26),"original Sector3 fixture")
            require(defs[130]==(12,1,4095),"barrel definition")
        rows.append((mid,len(sp),len(li)))
    print("[BARREL-CORPUS] PASS maps=13 defs=8 sprites=121 lines=158 nonzeroParm=0 fixture=4/156/166/182",rows,flush=True)
    return defs

def extract(source,sig):
    require(source.count(sig)==1,"actual C signature "+sig)
    start=source.index(sig)
    left=source.index("{",start)
    depth=0
    for end in range(left,len(source)):
        depth+=(source[end]=="{")-(source[end]=="}")
        if depth==0:
            return source[start:end+1]
    raise AssertionError(sig)

def run_c(defs):
    source=(ROOT/"src/esp_native_gameplay_action_engine.c").read_text()
    names=("ACTION_TRACE_MASK","ACTION_SPRITE_DEF_MASK","ACTION_SPRITE_DEF_TILE_FLAG","ACTION_SPRITE_DEF_TILE_BASE","ACTION_ENTITY_ENEMY","ACTION_ENTITY_DESTRUCTIBLE","ACTION_DESTRUCTIBLE_BARREL_SUBTYPE","ACTION_DESTRUCTIBLE_CRATE_SUBTYPE","ACTION_BARREL_CHAIN_MAX","ACTION_BARREL_RADIUS_NEIGHBORS","MAP_WIDTH","LINE_ENTITY_DEF_BASE","LINE_ENTITY_FALLBACK_FLAGS","LINE_GEOMETRY_AXIS_X","LINE_GEOMETRY_AXIS_NEG","LINE_GEOMETRY_Y_NUDGE","LINE_GEOMETRY_X_NUDGE","LINE_ENTITY_NUDGE_Y_NEG","LINE_ENTITY_NUDGE_X_POS","LINE_ENTITY_NUDGE_Y_POS","LINE_ENTITY_NUDGE_X_NEG")
    definitions="\n".join(next(l for l in source.splitlines() if l.startswith("#define "+n+" ")) for n in names)
    actual="\n".join(extract(source,sig) for sig in (
        "static int entityTypeInTraceMask(", "static int lineEntityTile(",
        "static int findLinkedLineBlocker(", "static int findRadiusSpriteOnTile(",
        "static int spriteDefinition(", "static int radiusDecorationNoop(",
        "static int barrelRadiusCellSupportedExcept(", "static int barrelChainContains(",
        "static int barrelChainPreflight("))
    host=(ROOT/"test/game_barrel_radius_corpus_host.c").read_text()
    host=host.replace("__DEFINES__",definitions).replace("__ACTUAL__",actual)
    host=host.replace("__DEFS__",",".join("{%d,%d,%d,%d}"%(k,*v) for k,v in sorted(defs.items()) if v[0] in (7,12)))
    with tempfile.TemporaryDirectory() as d:
        src=Path(d)/"radius.c"; exe=Path(d)/"radius"
        src.write_text(host)
        for flags in ([],["-DDOOMRPG_NATIVE_DEATH_TEST=1"]):
            subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",*flags,"-I"+str(ROOT/"include"),str(src),"-o",str(exe)],check=True)
            subprocess.run([str(exe)],check=True)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--pak",required=True,type=Path)
    run_c(audit(p.parse_args().pak))
