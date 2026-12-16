#!/usr/bin/env python3
"""Generate a host-only PASSWORD fixture from the current PAK (no string payload export)."""
from pathlib import Path
import struct
import sys
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "ESP32/tools"))
from game_complete_script_p3_inventory import MAPS, PROOF, Cursor, parse_pack, parse_bsp, name_hash, require, eligible

# No expected admission refusals after P0d2; execution and hardware separate.
DEFER = set()
def generate():
    entries = parse_pack((ROOT / "sdroot/DoomRPG-ESP32.pak").read_bytes())
    lines = ["/* Generated host-only from CRC-checked PAK; no string payloads. */"]
    cases = []
    observed_defer = set()
    for mid,(name,proof) in enumerate(zip(MAPS,PROOF),1):
        crc,flags,bsp = entries[name_hash(name+".bsp")]
        events,_,map_lines = parse_bsp(bsp)
        require(flags == 0 and (crc,len(events),sum(len(e["commands"]) for e in events)) == proof,name)
        cmds = [c for e in events for c in e["commands"]]
        sources = [(e,c) for e in events for c in e["commands"] if c["opcode"] == 10]
        if not sources: continue
        cur = Cursor(bsp); cur.take(33)
        for width in (10,10,5,4,9): cur.records(width)
        strings = [cur.take(cur.u16()) for _ in range(cur.u16())]
        cur.take(256+2048); require(cur.pos == len(bsp),name+" string bounds")
        tag = "pw_"+str(mid)
        values = [e["tile"] | (e["first"]<<10) | (len(e["commands"])<<19) |
                  (e["state"]<<25) | (e["flags"]<<29) for e in events]
        lines.append("static const uint32_t "+tag+"_events[]={"+",".join(hex(v)+"U" for v in values)+"};")
        cmds.sort(key=lambda c:c["global_index"])
        lines.append("static const EspMapByteCode "+tag+"_codes[]={"+",".join(
            "{%dU,0x%xU,0x%xU}"%(c["opcode"],c["arg1"],c["arg2"]) for c in cmds)+"};")
        lines.append("static const uint16_t "+tag+"_lengths[]={"+",".join(str(len(s))+"U" for s in strings)+"};")
        lines.append("static const uint32_t "+tag+"_flags[]={"+",".join(hex(struct.unpack_from("<I",l,6)[0])+"U" for l in map_lines)+"};")
        lines.append("static const uint16_t "+tag+"_textures[]={"+",".join(str(struct.unpack_from("<H",l,4)[0])+"U" for l in map_lines)+"};")
        for e,c in sources:
            states=[s for s in range(10) if c["offset"] in eligible(e,s,0,0x500)]
            require(len(states)==1,name+" ambiguous password source")
            state=states[0]
            key=(name,e["index"],c["offset"])
            denied=int(key in DEFER)
            if denied: observed_defer.add(key)
            tail=[x for x in e["commands"] if x["offset"]>c["offset"] and
                  x["offset"] in eligible(e,state,0,0x500)]
            boundary=next((x for x in tail if x["opcode"] in (8,26,37)),None)
            dialog=boundary if boundary and boundary["opcode"] in (8,26) else None
            code=c["arg1"]&255; prompt=(c["arg1"]>>8)&255
            require(0<len(strings[code])<=16 and strings[code].isdigit() and
                    0<len(strings[prompt])<384 and code!=prompt,name+" code/prompt shape")
            require(not (c["arg2"]&0x200),name+" source remove flag")
            cases.append("{%dU,%dU,%dU,%dU,%dU,%dU,%dU,%dU,%dU,%s_events,%dU,%s_codes,%dU,%s_lengths,%dU,%s_flags,%s_textures,%dU}" %
                (mid,e["index"],c["offset"],state,denied,dialog["offset"] if dialog else 255,
                 dialog["opcode"] if dialog else 0,code,prompt,tag,len(events),tag,len(cmds),tag,len(strings),tag,tag,len(map_lines)))
    require(len(cases)==31 and observed_defer==DEFER,"PASSWORD manifest drift")
    lines.append("static const PasswordCorpusCase passwordCorpus[]={"+",\n".join(cases)+"};")
    Path(sys.argv[1]).write_text("\n".join(lines)+"\n")
    print("[PASSWORD-FIXTURE] generated 31 commands, 31 expected admissions / 0 known refusals; no commercial text")
if __name__ == "__main__":
    generate()
