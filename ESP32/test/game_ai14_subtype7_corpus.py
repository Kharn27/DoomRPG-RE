#!/usr/bin/env python3
"""A2 subtype7: verify authored pairs in the original and shipped PAK."""
import hashlib
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tools"))
from game_complete_script_p3_inventory import PACK_SHA, MAPS, PROOF, parse_pack, parse_bsp, name_hash, entity_defs, require
EXPECTED={
    "level02":((59,38,291,0),(171,38,907,0)),
    "level06":((208,39,690,0),(267,39,377,0)),
    "level07":((8,40,332,1),(11,40,401,1),(31,40,716,1),(39,40,488,1),(245,40,757,0),(273,40,88,0)),
    "junction_destroyed":((16,40,592,1),(24,40,852,1),(30,40,642,0),(76,40,297,0)),
    "reactor":((85,40,45,0),(158,40,339,0)),
    "endgame":((34,38,918,0),(37,39,919,0),(40,40,920,0)),
}
def info(raw):
    return raw[2]|raw[3]<<16|raw[4]<<24
def key(raw):
    v=info(raw)
    return (v&511)+(305 if v&0x40000 else 0)
def audit(entries):
    crc,flags,data=entries[name_hash("entities.db")]
    require(crc==0x4f2be32d and flags==0,"entity DB identity")
    defs=entity_defs(data)
    result=[]
    for name,proof in zip(MAPS,PROOF):
        crc,flags,data=entries[name_hash(name+".bsp")]
        events,sprites,lines=parse_bsp(data)
        require(flags==0 and (crc,len(events),sum(len(e["commands"]) for e in events))==proof,"BSP identity "+name)
        found=[]; used=set()
        for i,s in enumerate(sprites):
            k=key(s)
            if defs.get(k)!=(1,7) or info(s)&0x1000000:
                continue
            require(k in (38,39,40) and i+2<len(sprites),"parent identity")
            require(info(s) in (k,k|0x10000),"parent flags")
            tile=s[0]//8+32*(s[1]//8)
            found.append((i,k,tile,int(bool(info(s)&0x10000))))
            for j in (i+1,i+2):
                child=sprites[j]
                require(j not in used and defs.get(key(child))==(1,4),"unique subtype4 child")
                require(info(child)==((k-9)|0x10000) and child[:2]==s[:2],"hidden authored child")
                used.add(j)
        require(tuple(found)==EXPECTED.get(name,()),"parent census "+name)
        result.extend((name,*x) for x in found)
    require(len(result)==19,"total parents")
    return result
if __name__=="__main__":
    original=Path(sys.argv[1]).read_bytes()
    shipped=Path(sys.argv[2]).read_bytes()
    require(hashlib.sha256(original).hexdigest()==PACK_SHA,"original PAK SHA")
    original_entries=parse_pack(original)
    shipped_entries=parse_pack(shipped)
    require(len(original_entries)==241,"original PAK entry count")
    # Delivery may add/remove unrelated assets. Require byte-exact gameplay
    # resources independently of the archive-wide index count.
    for name in ("entities.db", *(m+".bsp" for m in MAPS)):
        h=name_hash(name)
        require(h in original_entries and h in shipped_entries,"missing gameplay resource "+name)
        require(original_entries[h]==shipped_entries[h],"gameplay resource drift "+name)
    require(audit(original_entries)==audit(shipped_entries),"shipped pair drift")
    print(f"[SUBTYPE7-CORPUS] PAK entries original={len(original_entries)} shipped={len(shipped_entries)}",flush=True)
    print("[SUBTYPE7-CORPUS] PASS maps=13 parents=19 children=38 affectedMaps=6 original+shipped",flush=True)
