#!/usr/bin/env python3
"""Wire syntax, exact source inversion and old/new report equivalence."""
from pathlib import Path
import hashlib
import json
import re
import runpy
import sys
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"ESP32/scripts"))
from cyd_test_wire import FORMATS, SPEC, decode, wire_format, fixture_encoder
import cyd_test_report as report

SOURCE_BLOBS = {
    "ESP32/src/cyd_test_script_cursor.c": "afbf418af4d1ea8bf6d577f2d05bce71dc8f37f4",
    "ESP32/src/cyd_test_script_dialog.c": "04e36d4250dafe5ded023254c2efe6a005aa8d22",
    "ESP32/src/cyd_test_script_entry.c": "3925e3dd49e6bbdf350fe86c0fa659600aff1cab",
    "ESP32/src/cyd_test_script_preview.c": "f81b9641aea2125698c112344d097bc4f607bae6",
    "ESP32/src/cyd_test_script_sprite.c": "76ebb0911ff24515e031cfe77d29a16be1a488d4",
    "ESP32/src/cyd_test_pickup_blink_suite.cpp": "05629a587d2c4d866026b093933e54503123da5f",
    "ESP32/src/cyd_test_mission_monster_suite.cpp": "7eeeafb6c009d4af8d6d0932970b9a0f68a95fb7"
}

def rejects_wire(line):
    try:
        decode(line)
    except ValueError:
        return
    raise AssertionError("accepted corrupt wire: "+line)

literal=r'"(?:[^"\\]|\\.)*"'
call=re.compile(r'CYD_TEST_WIRE\(('+literal+r'), ('+literal+r')\)')
seen=set()
for path,sha in SOURCE_BLOBS.items():
    text=(root/path).read_text()
    def restore(m):
        old,wire=map(json.loads,m.groups())
        code=int(wire.split()[2])
        assert old=="[CYDTEST] "+FORMATS[code]+"\n",(path,code)
        assert wire==wire_format(code),(path,code)
        assert not SPEC.sub("",FORMATS[code]).count("%")
        seen.add(code)
        return m.group(1)
    restored=call.sub(restore,text)
    include='#include "cyd_test_wire.h"\n'
    assert restored.count(include)==1
    data=restored.replace(include,"",1).encode()
    assert hashlib.sha1(b"blob "+str(len(data)).encode()+b"\0"+data).hexdigest()==sha,path
assert seen==set(FORMATS)

for code,fmt in FORMATS.items():
    specs=SPEC.findall(fmt)
    values=[]
    for spec in specs:
        width=re.search(r"%0([1-8])",spec)
        values.append("1".zfill(int(width.group(1))) if width else "-1" if spec.endswith("d") else "1")
    line="W1 "+str(code)+(" "+" ".join(values) if values else "")+" !"
    assert decode(line)==SPEC.sub(lambda _: values.pop(0),fmt)
    rejects_wire(line[:-1])
    rejects_wire(line[:-1]+"1 !")
    rejects_wire(line.replace("W1","W2",1))
    rejects_wire(line.replace("W1 ","W1  ",1))
    if specs:
        tokens=line.split()
        tokens[2]="not-a-number"
        rejects_wire(" ".join(tokens))
        tokens=line.split()
        tokens[2]="4294967296"
        rejects_wire(" ".join(tokens))
rejects_wire("W1 999999 !")
rejects_wire("W1 01 !")

# Run all historical parser fixtures again. For each original call, compare
# acceptance, rejection and result to the compact representation. No host
# simulation of the actual hardware assertion.
original=report.parse
encode=fixture_encoder()
matched=set()
def compact_capture(log):
    out=[]
    for line in log.splitlines():
        if report.PREFIX in line:
            prefix,body=line.split(report.PREFIX,1)
            compact=encode(body)
            if compact!=body:
                matched.add(int(compact.split()[1]))
                line=prefix+report.PREFIX+compact
        out.append(line)
    return "\n".join(out)
def both(log,*args,**kw):
    compact=compact_capture(log)
    try:
        expected=original(log,*args,**kw)
    except ValueError:
        try:
            original(compact,*args,**kw)
        except ValueError:
            raise
        raise AssertionError("compact representation accepted a rejected historical capture")
    actual=original(compact,*args,**kw)
    assert actual==expected
    return actual
report.parse=both
ns=runpy.run_path(str(root/"ESP32/test/cyd_test_report_host.py"))
assert matched,"no historical fixture was compacted"
# Missing, truncated and out-of-case compact witness are independently rejected.
blink=compact_capture(ns["capture"](ns["blink"]))
lines=blink.splitlines()
idx=next(i for i,line in enumerate(lines) if " W1 " in line)
for bad in (lines[:idx]+lines[idx+1:],
            lines[:idx]+[lines[idx][:-1]]+lines[idx+1:],
            lines[:idx]+[lines[idx].replace(" !"," 0 !")]+lines[idx+1:],
            [lines[idx]]+lines):
    try:
        original("\n".join(bad),ns["sha"],"inverted",min_full=0)
    except ValueError:
        pass
    else:
        raise AssertionError("accepted missing/corrupt/out-of-case wire witness")
print("P7 W1 exact source inversion and historical/compact parser equivalence PASS",
      "formats",len(FORMATS),"fixture-matched",len(matched))
