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

def fnv_words(values):
    value = 0x811c9dc5
    for word in values:
        for byte in struct.pack("<I", word):
            value = ((value ^ byte) * 0x01000193) & 0xffffffff
    return value

def continuation_oracle(events, map_lines, source, password, state):
    """Independent Game_runEvent closure model: freeze state at each entry,
    refresh after each pause. Topology is an ordered command trace, NOT an
    entity/visibility model. Door predicates follow Game_performDoorEvent and
    Game_setLineLocked; missing state targets are legacy handled no-ops.
    Start from authored line bits and event states except source state."""
    states = [e["state"] for e in events]
    states[source["index"]] = state
    removed = [0] * sum(len(e["commands"]) for e in events)
    line_flags = [struct.unpack_from("<I",l,6)[0] for l in map_lines]
    textures = [struct.unpack_from("<H",l,4)[0] for l in map_lines]
    opened = [int(bool(f&64)) for f in line_flags]
    locked = [int(bool(f&1024)) for f in line_flags]
    by_tile = {e["tile"]:e["index"] for e in events}
    dialogs, waits, topology, sounds, messages = [], [], [], [], []
    restored = False
    start = password["offset"]+1
    while start < len(source["commands"]):
        admitted = set(eligible(source, states[source["index"]], 0, 0x500))
        first_segment = start == password["offset"]+1
        feedback_staged = False
        for c in source["commands"][start:]:
            op, arg, g = c["opcode"], c["arg1"], c["global_index"]
            if c["offset"] not in admitted or removed[g]: continue
            handled = True
            if op in (8,26,37):
                require(not c["arg2"]&0x200,"unexpected modal removal")
                if op==37: waits.append(arg)
                else: dialogs.append(c["offset"])
                start = c["offset"]+1
                break
            if op in (11,19,20):
                target = by_tile.get((arg&255)+32*((arg>>8)&255))
                if target is not None:
                    states[target] = ((arg>>16)&255) if op==11 else (
                        min(9,states[target]+1) if op==19 and states[target]<9 else
                        max(0,states[target]-1) if op==20 else states[target])
            elif op in (12,13):
                locked[arg] = int(op==12)
                if op==12 and textures[arg]==10: textures[arg]=9
                elif op==13 and textures[arg]==9:
                    textures[arg]=10
                    sounds.append(5067)
            elif op in (15,16):
                target = int(op==15)
                handled = not locked[arg] and opened[arg]!=target
                if handled:
                    opened[arg]=target
                    sounds.append(5063 if target else 5064)
            elif op in (7,18): topology.append(g)
            elif op==4:
                if first_segment and not feedback_staged:
                    messages.append(-1) # Correct code!, native journal admission
                    feedback_staged=True
                messages.append(arg) # converted to string length below
            elif op==29:
                require(first_segment,"unexpected shake placement")
                messages.append(-1)
                feedback_staged=True
            elif op==32:
                require(arg==1,"unexpected weapon operand")
                restored=True
            elif op==42: sounds.append(arg&65535)
            elif op==36: pass
            else: raise ValueError(f"unmodeled suffix opcode {op}")
            if handled and c["arg2"]&0x200: removed[g]=1
        else:
            break
    return states, removed, opened, locked, textures, dialogs, waits, topology, sounds, messages, restored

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
            expected = continuation_oracle(events,map_lines,e,c,state)
            st,rm,opn,lck,tex,dl,wt,top,au,msg,restore = expected
            msg = [len("Correct code!") if m==-1 else len(strings[m]) for m in msg]
            witnesses = [fnv_words(x) for x in (st,rm,opn,lck,tex,dl,top,au,msg)]
            tail_values = [len(dl),len(wt),len(top),len(au),len(msg),int(restore)]
            cases.append(("{%dU,%dU,%dU,%dU,%dU,%dU,%dU,%dU,%dU,%s_events,%dU,%s_codes,%dU,%s_lengths,%dU,%s_flags,%s_textures,%dU," %
                (mid,e["index"],c["offset"],state,denied,dialog["offset"] if dialog else 255,
                 dialog["opcode"] if dialog else 0,code,prompt,tag,len(events),tag,len(cmds),tag,len(strings),tag,tag,len(map_lines)))
                 +"{"+",".join(hex(x)+"U" for x in witnesses)+"},"+
                 ",".join(str(x)+"U" for x in tail_values)+"}")
    require(len(cases)==31 and observed_defer==DEFER,"PASSWORD manifest drift")
    lines.append("static const PasswordCorpusCase passwordCorpus[]={"+",\n".join(cases)+"};")
    Path(sys.argv[1]).write_text("\n".join(lines)+"\n")
    print("[PASSWORD-FIXTURE] generated 31 commands, 31 expected admissions / 0 known refusals; no commercial text")
if __name__ == "__main__":
    generate()
