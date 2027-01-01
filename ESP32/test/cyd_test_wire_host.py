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
from cyd_test_lazy_inverse import MIGRATIONS, restore_lazy
from cyd_test_res60_live_inverse import restore_res60_live, EDITS as RES60_EDITS
from cyd_test_subtype10_runner_inverse import restore_subtype10_live
from cyd_test_mission_inverse import MIGRATIONS as MISSION_MIGRATIONS, restore_mission
from cyd_test_script_inverse import (MIGRATIONS as SCRIPT_MIGRATIONS, MODAL_MIGRATIONS,
                                     restore_script_latest, restore_script_prior)
from cyd_test_pdm_inverse import MIGRATIONS as PDM_MIGRATIONS, restore_pdm
from cyd_test_ui_inverse import MIGRATIONS as UI_MIGRATIONS, restore_ui

SOURCE_BLOBS = {
    "ESP32/src/cyd_test_script_cursor.c": "afbf418af4d1ea8bf6d577f2d05bce71dc8f37f4",
    "ESP32/src/cyd_test_script_dialog.c": "04e36d4250dafe5ded023254c2efe6a005aa8d22",
    "ESP32/src/cyd_test_script_entry.c": "3925e3dd49e6bbdf350fe86c0fa659600aff1cab",
    "ESP32/src/cyd_test_script_preview.c": "f81b9641aea2125698c112344d097bc4f607bae6",
    "ESP32/src/cyd_test_script_sprite.c": "76ebb0911ff24515e031cfe77d29a16be1a488d4",
    "ESP32/src/cyd_test_pickup_blink_suite.cpp": "05629a587d2c4d866026b093933e54503123da5f",
    "ESP32/src/cyd_test_mission_monster_suite.cpp": "7eeeafb6c009d4af8d6d0932970b9a0f68a95fb7",
    "ESP32/src/cyd_test_pdm_worker_suite.cpp": "8bb99bd22ed7f29b069639f9d996663a97b790a6",
    "ESP32/src/cyd_test_pdm_suite.cpp": "a08966c9d2a9f36f79ba04e8f0d3e3759475302b",
    "ESP32/src/cyd_test_mission_stats_suite.cpp": "0a0c5c7f6d093ad8f3336c243121be0dfc5dcc87",
    "ESP32/src/cyd_test_mission_crate_suite.cpp": "5161654834f23fa3712cee1362ae87cb64f30d25",
    "ESP32/src/cyd_test_mission_secret_suite.cpp": "a0c66c8253118c07bcfbb3f889a97f36f75951fd",
    "ESP32/src/cyd_test_lcd_suite.cpp": "e740d2b545721b66e20a05e560a75c398b0f2403",
    "ESP32/src/cyd_test_live.c": "92ca162620d602bfcd055367aa6290d26c6d6807",
    "ESP32/src/cyd_test_audio_native_suite.cpp": "2a79514cea3185e6b5003d5635e5dcbc51e2bb33",
    "ESP32/src/cyd_test_runtime_suite.cpp": "1381ab249eb173b4e3a9a38350b56efb9579094a",
    "ESP32/src/cyd_test_resident_suite.cpp": "ee4a366b121ce2d784f2ef0b939a95504c892529",
    "ESP32/src/cyd_test_save_suite.cpp": "553909f2577e793015fa8f64eb5dfacd3bbeff5b",
    "ESP32/src/cyd_test_sd_gate_suite.cpp": "e4f52aee9ba7a3dc68b3cbac482dc0a58c01c938",
    "ESP32/src/esp_load_save_ui.cpp": "4f36f23947fb5c6300cc6922a20b90bfeaf8bcec"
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
    raw=(root/path).read_text()
    if path=="ESP32/src/cyd_test_live.c":
        for modern, original in RES60_EDITS:
            assert raw.count(modern)==1
            try:
                restore_res60_live(path, raw.replace(modern, "!"+modern[1:], 1))
            except AssertionError:
                pass
            else:
                raise AssertionError("changed RES60 owner leaf accepted")
    current=restore_subtype10_live(path,restore_res60_live(path,raw))
    for old,new,count in UI_MIGRATIONS.get(path,()):
        assert current.count(new)==count, path
        mutant=current.replace(new,'\x01'+new[1:],1)
        assert mutant!=current, (path,new)
        try:
            restore_ui(path,mutant)
        except AssertionError:
            pass
        else:
            raise AssertionError('changed UI executor leaf accepted: '+path)
    current=restore_ui(path,current)
    for old,new,count in PDM_MIGRATIONS.get(path,()):
        assert current.count(new)==count, path
        # Some call sites already begin with '!'; prepend an impossible
        # token inside the leaf and verify that the mutation is not a no-op.
        mutant=current.replace(new,'\x01'+new[1:],1)
        assert mutant!=current, (path,new)
        try:
            restore_pdm(path,mutant)
        except AssertionError:
            pass
        else:
            raise AssertionError('changed PDM transport leaf accepted: '+path)
    current=restore_pdm(path,current)
    for old,new,count in MODAL_MIGRATIONS.get(path,()):
        assert current.count(new)==count, path
        mutant=current.replace(new,'\x01'+new[1:],1)
        assert mutant!=current, (path,new)
        try:
            restore_script_latest(path,mutant)
        except AssertionError:
            pass
        else:
            raise AssertionError('changed modal leaf accepted: '+path)
    current=restore_script_latest(path,current)
    for old,new,count in SCRIPT_MIGRATIONS.get(path,()):
        assert current.count(new)==count, path
        mutant=current.replace(new,'\x01'+new[1:],1)
        assert mutant!=current, (path,new)
        try:
            restore_script_prior(path,mutant)
        except AssertionError:
            pass
        else:
            raise AssertionError('changed script common leaf accepted: '+path)
    current=restore_script_prior(path,current)
    source=restore_mission(path,current)
    for old,new in MISSION_MIGRATIONS.get(path,()):
        try:
            restore_mission(path,current.replace(new,'!'+new[1:],1))
        except AssertionError:
            pass
        else:
            raise AssertionError('changed mission leaf accepted: '+path)
    text=restore_lazy(path,source)
    for old,new in MIGRATIONS.get(path,()):
        mutant=source.replace(new,'!'+new[1:],1)
        try:
            restore_lazy(path,mutant)
        except AssertionError:
            pass
        else:
            raise AssertionError('changed lazy adapter accepted: '+path)
    def restore(m):
        old,wire=map(json.loads,m.groups())
        code=int(wire.split()[2])
        assert old.endswith("\n")==wire.endswith("\n"),(path,code)
        if not old.endswith("\n"):
            old += "\n"
            wire += "\n"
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
        values.append("1".zfill(int(width.group(1))) if width else "-1" if spec.endswith("d") else "token" if spec=="%s" else "18446744073709551615" if spec=="%llu" else "1")
    line="W1 "+str(code)+(" "+" ".join(values) if values else "")+" !"
    assert decode(line)==SPEC.sub(lambda _: values.pop(0),fmt)
    rejects_wire(line[:-1])
    rejects_wire(line[:-1]+"1 !")
    rejects_wire(line.replace("W1","W2",1))
    rejects_wire(line.replace("W1 ","W1  ",1))
    for index,spec in enumerate(specs,2):
        tokens=line.split()
        tokens[index]="bad=field" if spec=="%s" else "not-a-number"
        rejects_wire(" ".join(tokens))
        tokens=line.split()
        tokens[index]="x"*97 if spec=="%s" else "18446744073709551616" if spec=="%llu" else "4294967296"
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
runpy.run_path(str(root/"ESP32/test/cyd_test_p7_report_host.py"))
assert any(code<1038 for code in matched) and any(1038<=code<1080 for code in matched) and any(code>=1080 for code in matched), "all wire lots need fixture coverage"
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
