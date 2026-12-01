#!/usr/bin/env python3
"""Build a script coverage worklist from GAME-COMPLETE-A0/1 (host only).
No original asset text is copied, no runtime ZIP or PAK dependency is added.
Static presence and flags do not imply reachability or CYD validation.
"""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path

# Narrow, source-backed classifications, not claims of complete opcode support.
# Unknown stays unknown until the relevant native owner and witnesses are audited.
COVERAGE = {
    1: ("unknown", "P0", "GOTO; Reactor/Sector 7 long control-flow paths"),
    2: ("partial", "P0", "native transition; Reactor->Endgame contract tracked #381"),
    3: ("unknown", "P0", "TRIGGER; nested event execution"),
    8: ("partial", "P1", "native modal; eligible suffix must pass preflight"),
    11: ("partial", "P1", "native state executor; context admission separate"),
    19: ("partial", "P1", "native state executor; context admission separate"),
    20: ("partial", "P1", "native state executor; context admission separate"),
    21: ("partial", "P0", "P1 positive health/credits in bounded continuations; other resources rejected"),
    22: ("partial", "P1", "paid interaction credit debit only"),
    23: ("partial", "P1", "bounded paid interaction closure only"),
    26: ("partial", "P1", "native no-back modal; context admission separate"),
    27: ("partial", "P0", "native save/transition; final route special"),
    33: ("partial", "P1", "native STORE owner; route and vendor validation separate"),
    37: ("partial", "P0", "paid interaction WAIT only, general continuations unaudited"),
    38: ("unknown", "P0", "ACTIVE_PORTAL; Reactor final sequence"),
    39: ("partial", "P0", "native completed-level gate; campaign witness missing"),
}
PAUSES = {1, 2, 8, 10, 23, 26, 27, 33, 37, 39}

def require(ok, message):
    if not ok:
        raise ValueError(message)

def matrix(report):
    require(report.get("schema") == "GAME-COMPLETE-A0/1", "wrong A0 schema")
    maps = report["maps"]
    require(sorted(m["map_id"] for m in maps) == list(range(1, 14)), "need all 13 catalogue maps")
    entries = {}
    witness = {}
    for m in maps:
        mid = m["map_id"]
        require(m.get("present") and "parse_error" not in m and not m.get("warnings"),
                f"map {mid}: unavailable or invalid")
        require(len(m["events"]) == m["counts"]["events"], f"map {mid}: event count")
        require(not m["unlinked_bytecode_indexes"], f"map {mid}: unlinked code; incomplete matrix")
        seen = set()
        counts = Counter()
        for event in m["events"]:
            prior = []
            require(len(event["commands"]) == event["command_count"], f"map {mid}: event length")
            for cmd in event["commands"]:
                op = cmd["id"]
                require(cmd["index"] == event["first_command"] + cmd["offset"], "bad command index")
                require(cmd["index"] not in seen, f"map {mid}: duplicate bytecode link")
                seen.add(cmd["index"])
                counts[f"{op:02d}_{cmd['name']}"] += 1
                a1, a2 = int(cmd["arg1"], 16), int(cmd["arg2"], 16)
                require(0 <= a1 <= 0xffffffff and 0 <= a2 <= 0xffffffff, "invalid operands")
                status, priority, reason = COVERAGE.get(op, ("unknown", "review", "native admission not yet audited"))
                entry = entries.setdefault(op, dict(id=op, name=cmd["name"], count=0,
                    maps=Counter(), variants=Counter(), occurrences=[], native=status,
                    priority=priority, evidence=reason,
                    legacy_source="src/Game.c:Game_executeEvent; operand owners as applicable",
                    host="P1 real EventChain + PlayerState, credit oracle and Junction witness; CYD pending" if op == 21 else "not mapped in P1",
                    hardware="not validated by P1"))
                require(entry["name"] == cmd["name"], "opcode name mismatch")
                entry["count"] += 1
                entry["maps"][mid] += 1
                entry["variants"][f"{a1:08x}/{a2:08x}"] += 1
                occurrence = dict(map=mid, event=event["index"], tile=event["tile"],
                    offset=cmd["offset"], global_index=cmd["index"], arg1=f"{a1:08x}",
                    arg2=f"{a2:08x}", event_initial_state=event["initial_state"],
                    event_flags=event["flags"], state_mask=(a2 >> 16) & 0x1ff,
                    key_mask=a2 & 0xf000, raw_low_flags=a2 & 0xfff,
                    select_flag=bool(a2 & 0x100), remove_flag=bool(a2 & 0x200),
                    preceding_pause_candidates=list(prior))
                if op in (21, 22):
                    occurrence.update(resource=a1 & 255, amount=(a1 >> 8) & 255,
                                      ignored_high_bits=a1 >> 16)
                entry["occurrences"].append(occurrence)
                if mid == 9 and event["index"] in (0, 1):
                    witness.setdefault(str(event["index"]), []).append(dict(opcode=op, **occurrence))
                if op in PAUSES:
                    prior.append(dict(offset=cmd["offset"], opcode=op))
        require(seen == set(range(m["counts"]["bytecodes"])), f"map {mid}: bytecode coverage")
        require(dict(counts) == m["opcode_counts"], f"map {mid}: opcode totals disagree")
    return dict(schema="GAME-COMPLETE-SCRIPT/1", map_count=len(maps),
        event_count=sum(m["counts"]["events"] for m in maps),
        command_count=sum(e["count"] for e in entries.values()),
        opcodes=[entries[k] for k in sorted(entries)], junction_witness=witness,
        absent_opcode_ids=sorted(set(range(1,43))-set(entries)),
        note="Raw flags and preceding pauses are candidates, not executed SELECT/MOVE or reachable continuations.")

def self_test():
    maps = [dict(map_id=i, present=True, counts=dict(events=0, bytecodes=0),
                 events=[], unlinked_bytecode_indexes=[], opcode_counts={})
            for i in range(1,14)]
    m = maps[8]
    m.update(counts=dict(events=1,bytecodes=2), opcode_counts={"08_DIALOG":1,"21_INCSTAT":1},
             events=[dict(index=1,tile=558,initial_state=1,flags=0,first_command=0,
                          command_count=2,commands=[
                              dict(index=0,offset=0,id=8,name="DIALOG",arg1="00000000",arg2="00010100"),
                              dict(index=1,offset=1,id=21,name="INCSTAT",arg1="a5bc0f02",arg2="00010300")])])
    report = dict(schema="GAME-COMPLETE-A0/1",maps=maps)
    result = matrix(report)
    credit = result["opcodes"][1]["occurrences"][0]
    assert result["command_count"] == 2 and credit["resource"] == 2 and credit["amount"] == 15
    assert credit["preceding_pause_candidates"] == [{"offset":0,"opcode":8}]
    assert credit["remove_flag"] and credit["ignored_high_bits"] == 0xa5bc
    m["opcode_counts"]["21_INCSTAT"] = 2
    try:
        matrix(report)
    except ValueError:
        pass
    else:
        raise AssertionError("incorrect totals accepted")
    print("[GC-SCRIPT-INVENTORY] PASS synthetic schema/coverage/operand guards")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--a0", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        self_test()
        return
    if not args.a0 or not args.output:
        parser.error("--a0 and --output are required")
    raw = args.a0.read_bytes()
    result = matrix(json.loads(raw))
    result["source_report_sha256"] = hashlib.sha256(raw).hexdigest()
    args.output.write_text(json.dumps(result, indent=2, sort_keys=True) + "\n")
    print("[GC-SCRIPT-INVENTORY] maps=%d events=%d commands=%d opcodes=%d" %
          (result["map_count"], result["event_count"],result["command_count"],len(result["opcodes"])))
    print("[GC-SCRIPT-INVENTORY] JUNCTION", json.dumps(result["junction_witness"],sort_keys=True))

if __name__ == "__main__":
    main()
