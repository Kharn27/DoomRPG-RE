#!/usr/bin/env python3
"""SAVE P0: current PAK census + real C snapshot oracle, no save file IO."""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "ESP32/tools"))
from game_complete_script_p3_inventory import MAPS, PROOF, Cursor, parse_pack, parse_bsp, name_hash, require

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

# Count of authored NOTE commands, sum of their C-string payload + "||",
# maximum raw string length. This is a conservative one-shot upper bound,
# not a proof that every command can execute on one gameplay route.
NOTE_EXPECTED = (
    (7,270,54), (6,259,61), (3,133,51), (8,300,50),
    (3,88,38), (13,522,71), (2,56,38), (3,110,47),
    (0,0,0), (4,175,46), (0,0,0), (1,54,52), (0,0,0),
)


def audit_notes(name, bsp, events, expected):
    cur = Cursor(bsp)
    cur.take(33)
    for width in (10,10,5,4,9):
        cur.records(width)
    strings = [cur.take(cur.u16()) for _ in range(cur.u16())]
    cur.take(256 + 2048)
    require(cur.pos == len(bsp), name+" NOTE string layout")
    notes = [c for e in events for c in e["commands"] if c["opcode"] == 40]
    total = max_raw = 0
    for cmd in notes:
        idx = cmd["arg1"]
        require(idx < len(strings), name+" NOTE string index")
        require(cmd["arg2"] & 0x200, name+" NOTE not one-shot")
        raw = strings[idx]
        max_raw = max(max_raw, len(raw))
        total += len(raw.split(b"\x00", 1)[0]) + 2
    require((len(notes),total,max_raw) == expected, name+" NOTE census drift")
    require(max_raw + 1 <= 384, name+" NOTE read scratch capacity")
    print(f"[SAVE-P0b] {name} notes={len(notes)} oneShotBytesUpper={total} "
          f"maxRaw={max_raw} historicalPayload=511 "
          f"upperExcess={max(0,total-511)}", flush=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pak", type=Path, default=ROOT / "sdroot/DoomRPG-ESP32.pak")
    parser.add_argument("--oracle", type=Path, required=True)
    parser.add_argument("--activation-oracle", type=Path, required=True)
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
    password_counts = []
    password_message_events = []
    password_opcode_count = 0
    for name, proof, expected, note_expected in zip(MAPS, PROOF, EXPECTED, NOTE_EXPECTED):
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
        subprocess.run([str(args.activation_oracle), vector], check=True)
        audit_notes(name, bsp, events, note_expected)
        terminals = [e for e in events if any(c["opcode"] == 10 for c in e["commands"])]
        password_counts.append(len(terminals))
        for event in terminals:
            offsets = [c["offset"] for c in event["commands"] if c["opcode"] == 10]
            password_opcode_count += len(offsets)
            # Census only. Do not equate authored commands with reachable or tested paths.
            sequence = [c["opcode"] for c in event["commands"]]
            print(f"[PASSWORD-CORPUS] {name} event={event['index']} tile={event['tile']} "
                  f"passwordOffsets={offsets} opcodes={sequence}", flush=True)
            if 4 in sequence:
                password_message_events.append((name,event["index"]))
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
    require(password_counts == [2,2,5,5,1,10,2,1,0,2,0,0,0] and
            password_opcode_count == 31, "PASSWORD census drift")
    require(password_message_events == [("level02",0),("level02",70),
            ("level03",69),("level07",13)], "PASSWORD MESSAGE corpus drift")
    print("[PASSWORD-CORPUS] PASS census events=30 commands=31 messageEvents=4 qualification=not-implied")
    # Static publication gate, NOT an SD fault-injection test.
    save = (ROOT / "ESP32/src/esp_native_gameplay_save.cpp").read_text()
    capture = save[save.index("bool captureRecord("):save.index("bool saveNow(void)")]
    require("!EspMapSpriteTopology_snapshotMonsters(" in capture and
            'V11-CAPTURE-FAILED stage=monster-topology' in capture, "capture gate")
    # Follow the real V12 path across the owner and the adapter. Keep the
    # capture failure gate (including topology overflow) before publication;
    # dynamic SD faults are exercised by the separate transaction oracle.
    owner = save[save.index("struct SaveCurrentRecords {"):save.index("bool saveNow(void)")]
    capture_leaf = owner[owner.index("bool capture(uint8_t selected)"):owner.index("bool writeTemp(")]
    require("const bool ok = captureRecord(" in capture_leaf and
            "return ok;" in capture_leaf, "owner capture result")
    require("return adapter.run();" in owner and
            "EspSaveSdBackend<SaveCurrentRecords> backend(selected, *this);" in owner,
            "owner publication delegation")
    writer = save[save.index("bool saveNow(void)"):save.index("bool inventoryForRecord(")]
    require("SaveCurrentRecords transaction(activeSlot);" in writer and
            "const auto result = transaction.publish();" in writer and
            "const bool committed = result == EspSavePublishResult::Committed ||" in writer and
            "result == EspSavePublishResult::CommittedCleanupPending;" in writer and
            "if (!committed)" in writer, "writer publication result gate")
    backend = (ROOT / "ESP32/src/esp_save_sd_backend.h").read_text()
    require("captured = records.capture(number) && mounted();" in backend and
            "return captured;" in backend, "backend capture result")
    adapter = (ROOT / "ESP32/include/esp_save_slot_adapter.h").read_text()
    run = adapter[adapter.index("EspSavePublishResult run()"):adapter.index("EspSaveFileState classify(")]
    require(" ".join(run.split()).find(
        "if (primary == S::Indeterminate || backup == S::Indeterminate || !io.capture(slot.number)) return R::RefusedPreserved; captured = true; return EspSave_publish(*this);"
    ) >= 0, "capture refusal before publication")
    publication = (ROOT / "ESP32/include/esp_save_publication.h").read_text()
    require(publication.index("State::Indeterminate") < publication.index("io.erase(File::Temp)"),
            "classification before first mutation")
    print("[SAVE-P0] PASS corpus and production C capture boundary; SD publication guard static only")

if __name__ == "__main__":
    main()
