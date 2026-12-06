#!/usr/bin/env python3
"""P72 strict report: frozen physical door cases, profile and owner negatives."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from cyd_test_report import parse

sha="a"*40
lines=[f"BOOT sha={sha} profile=inverted ready=1 saves=untouched gameplay=NOT_STARTED resolution=192x144"]
for n,(s,count) in enumerate((("bsp_catalog",13),("runtime_replay",13),("resident_rollback",11),("save_isolation",10),("res60_doors",4))):
    lines.append(f"REGISTRY index={n} suite={s} cases={count} mode=runtime-only timeoutMs=60000")
lines.append(f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=4 expected=4 schema=2 resolution=192x144")
# Independent transcription from P70 Serial, not generated from parser constants.
witnesses=[
    "map=3 event=5 offset=0 opcode=15 line=225 tile=81 turn=2 col=95 depth=144/432/144 frame=51f19f0b/e67837ba/51f19f0b state=814551c4/71c60142 bytes=126 arenaFNV=e1cc1826",
    "map=8 event=3 offset=2 opcode=15 line=406 tile=58 turn=0 col=95 depth=80/304/80 frame=c69c7a77/9bc27acb/c69c7a77 state=9b92ad70/b2b065b0 bytes=170 arenaFNV=cec370dd",
    "map=10 event=9 offset=0 opcode=15 line=432 tile=578 turn=2 col=95 depth=80/144/80 frame=2b97b697/2bf2206c/2b97b697 state=7d27236d/f1bfd6b4 bytes=120 arenaFNV=ce8d49c7",
    "map=12 event=3 offset=1 opcode=15 line=518 tile=165 turn=0 col=95 depth=80/400/80 frame=0ce857c9/d20d797c/0ce857c9 state=f291f75c/e6c2b89c bytes=132 arenaFNV=1dfcf8c7",
]
for i,(mapid,witness) in enumerate(zip((3,8,10,12),witnesses),1):
    lines += [f"CASE BEGIN run=1 suite=res60_doors id={i} mode=runtime-only heapBefore=140000",
              f"RES60-DOOR PASS {witness} exact=1 released=1 gameplay=NOT_STARTED",
              f"RES60-OWNER map={mapid} idle=1 root=none",
              f"CLEAN suite=res60_doors id={i} heapBefore=140000 heapAfter=140000 memory=1 stackHWM=3000",
              f"CASE run=1 suite=res60_doors id={i} result=PASS reason=0 ms=100"]
lines.append("RUN PASS run=1 pass=4 fail=0 skip=0 expected=4 unsafe=0 heapMin=82968 largestMin=57332 stackMin=3000")
def capture(seq):
    return "\n".join("[CYDTEST] "+l for l in seq)
good=capture(lines)
def check(log,res="192x144"):
    return parse(log,sha,"inverted",0,("res60_doors",),resolution=res)
assert check(good)["cases"]==4
def rejects(log,res="192x144"):
    try: check(log,resolution=res)
    except ValueError: return
    raise AssertionError("corrupt RES60 capture accepted")
for old,new in (("resolution=192x144","resolution=160x120"),
                ("line=225","line=226"),("depth=144/432/144","depth=144/432/145"),
                ("frame=51f19f0b/e67837ba/51f19f0b","frame=51f19f0b/e67837ba/51f19f0c"),
                ("state=814551c4/71c60142","state=814551c4/71c60143"),
                ("arenaFNV=e1cc1826","arenaFNV=e1cc1827"),("exact=1","exact=0"),
                ("released=1","released=0"),("root=none","root=retained"),
                ("suite=save_isolation cases=10","suite=live_session cases=2"),
                ("suite=res60_doors cases=4","suite=res60_doors cases=3")):
    assert old in good
    rejects(good.replace(old,new,1))
for needle in ("RES60-DOOR PASS map=3","RES60-OWNER map=3"):
    rejects(capture([l for l in lines if not l.startswith(needle)]))
rejects(good,"160x120")
print("RES60 report P70 independent frozen evidence and profile/owner negatives PASS")

# P73 keeps the old 51-case profile readable; new 52-case registry explicitly
# requires a separate resident witness and real cleanup before PASS.
hd=lines[:6]+["REGISTRY index=5 suite=res60_resident cases=1 mode=runtime-only timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=5 expected=1 schema=2 resolution=192x144",
    "CASE BEGIN run=1 suite=res60_resident id=1 mode=runtime-only heapBefore=140000",
    "RES60-RESIDENT PASS map=1 tile=904 angle=64 camera=544,1840 arenaFNV=c3882516 frame=8dad14a5/8dad14a5 owners=exact player=exact negative=2 pending=4 gameplay=NOT_STARTED",
    "RES60-RESIDENT-OWNER map=1 idle=1 root=none",
    "CLEAN suite=res60_resident id=1 heapBefore=140000 heapAfter=140000 memory=1 stackHWM=3000",
    "CASE run=1 suite=res60_resident id=1 result=PASS reason=0 ms=100",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=120000 largestMin=80000 stackMin=3000"]
def check_resident(log):
    return parse(log,sha,"inverted",0,("res60_resident",),resolution="192x144")
assert check_resident(capture(hd))["cases"]==1
for old,new in (("544,1840","544,1824"),("8dad14a5/8dad14a5","8dad14a5/8dad14a6"),
                ("owners=exact","owners=changed"),("negative=2","negative=1"),
                ("pending=4","pending=0"),("root=none","root=retained")):
    try: check_resident(capture(hd).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt HD resident capture accepted")
print("P73 resident witness negative report PASS")

# P74 independent spawn fingerprint from the P73 CYD, 904->872 from Classic.
entry=hd[:7]+["REGISTRY index=6 suite=res60_entry cases=1 mode=runtime-only timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=6 expected=1 schema=2 resolution=192x144",
    "CASE BEGIN run=1 suite=res60_entry id=1 mode=runtime-only heapBefore=140000",
    "RES60-MOVE PASS hdMove=native hdMoveSeq=4 hdMovePanel=160,66 hdMoveLogical=80,32 hdMoveTile=904/872/904 hdMoveCamera=544,1776 hdMoveRaw=8dad14a5/dbd82939/8dad14a5 hdMoveWorld=3d3c7da5/15333f39/3d3c7da5 hdMoveWeapon=c883cc79/a374253d/c883cc79 hdMoveTop=40324299 hdMoveBottom=fad33665 hdMoveFrame=7ecd9ced/94556239/7ecd9ced hdMoveOwners=exact hdMoveLease=1/0 hdMoveNegative=4 hdMovePresent=2 hdMoveUs=1000000",
    "RES60-CACHE PASS hdCache=flash-resident hdCachePhases=4 hdCacheFont=PAK hdCacheTop=40324299 hdCacheBottom=fad33665 hdCacheFrame=7ecd9ced hdCacheFrameRepeat=7ecd9ced/7ecd9ced/7ecd9ced/7ecd9ced hdCacheRestore=7ecd9ced hdCacheFontIdle=1 hdCacheOwner=22000 hdCacheHeap=124000/101900/124000 hdCacheUs=200000/180000/170000/160000 hdCacheReads=120/110/100/90 hdCacheHits=10/20/30/40 hdCacheColdStores=15 hdCacheWarmEntry=10/10 hdCacheLargeDelta=0 hdCachePresent=0 hdCacheReleased=1",
    "RES60-ENTRY PASS map=1 source=header entry=real arenaFNV=c3882516 pending=0 turn=64/128/64 move=904/872/904 turnCamera=560,1824 moveCamera=544,1776 seq=1/2 frame=8dad14a5/4700f9f3/8dad14a5/dbd82939/8dad14a5 owners=exact rollback=exact negative=2 gameplay=NOT_STARTED hud=base hudWorld=3d3c7da5/3d3c7da5 hudTop=40324299 hudBottom=fad33665 hudFrame=23cbc781/23cbc781 hudNegative=2 hudDirty=pending hudPack=closed hudReads=72 hudOwner=retained hudPaint=consumed hudRepaint=exact hudOwnerNegative=2 weapon=idle weaponLogical=242 weaponActual=610 weaponAnchor=48,22 weaponPixels=213 weaponReads=10/0 weaponWorld=c883cc79/c883cc79 weaponFrame=7ecd9ced/7ecd9ced weaponHud=exact weaponNegative=2 weaponPack=closed publishRoute=native publishCompose=0 publishCount=1 publishNegative=2 publishSuppressed=0 composeUs=1000000 publishUs=1040000 presentUs=37000 resourceProjection=consumed resourceIndex=99 resourceType=3 resourcePixels=133 resourceHidden=0/1/0 resourceRaw=8dad14a5/d22b3f57/8dad14a5 resourceWorld=3d3c7da5/e0243a57/3d3c7da5 resourceFrame=7ecd9ced/f92ebb33/7ecd9ced resourceHud=exact resourceOwners=exact resourcePresent=2 resourceNegative=1 hdTurn=native hdTurnSeq=3 hdTurnAngle=64/128/64 hdTurnRaw=8dad14a5/4700f9f3/8dad14a5 hdTurnWorld=3d3c7da5/e48151f3/3d3c7da5 hdTurnWeapon=c883cc79/f8121d4f/c883cc79 hdTurnBottom=fad33665/6475d944/fad33665 hdTurnTop=40324299 hdTurnFrame=7ecd9ced/990bf59e/7ecd9ced hdTurnOwners=exact hdTurnPresent=2 hdTurnUs=500000 hdInput=panel-mapped hdInputPanel=54,119 hdInputLogical=26,59 hdInputZones=13 hdInputSamples=28 hdInputNegative=7 hdInputBusy=1",
    "RES60-ENTRY-OWNER map=1 idle=1 root=none crateIdle=1 heapBefore=140000 heapAfter=140000 weaponIdle=1",
    "CLEAN suite=res60_entry id=1 heapBefore=140000 heapAfter=140000 memory=1 stackHWM=3000",
    "CASE run=1 suite=res60_entry id=1 result=PASS reason=0 ms=100",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=120000 largestMin=80000 stackMin=3000"]
def check_entry(log):
    return parse(log,sha,"inverted",0,("res60_entry",),resolution="192x144")
assert check_entry(capture(entry))["cases"]==1
for old,new in (("hudOwner=retained","hudOwner=none"),("hudPaint=consumed","hudPaint=pending"),("hudRepaint=exact","hudRepaint=changed"),("hudOwnerNegative=2","hudOwnerNegative=1"),("hud=base","hud=fake"),("hudWorld=3d3c7da5/3d3c7da5","hudWorld=3d3c7da5/3d3c7da6"),("hudFrame=23cbc781/23cbc781","hudFrame=23cbc781/23cbc782"),("hudTop=40324299","hudTop=00000000"),("hudBottom=fad33665","hudBottom=00000000"),("hudNegative=2","hudNegative=1"),("hudDirty=pending","hudDirty=consumed"),("hudPack=closed","hudPack=open"),("hudReads=72","hudReads=0"),("pending=0","pending=1"),("entry=real","entry=fake"),("64/128/64","64/128/128"),("904/872/904","904/873/904"),("544,1776","544,1775"),("seq=1/2","seq=1/1"),("4700f9f3","8dad14a5"),("dbd82939","00000000"),("8dad14a5/dbd82939/8dad14a5","8dad14a5/dbd82939/8dad14a6"),("rollback=exact","rollback=changed"),("crateIdle=1","crateIdle=0"),("heapAfter=140000","heapAfter=139708"),("4700f9f3","4700f9f4"),("dbd82939","dbd82938"),("negative=2","negative=1"),("root=none","root=retained"),("gameplay=NOT_STARTED","gameplay=ST_PLAYING")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P74 entry witness accepted: "+old)
for old,new in (("weapon=idle","weapon=attack"),("weaponLogical=242","weaponLogical=243"),("weaponAnchor=48,22","weaponAnchor=48,20"),("weaponPixels=213","weaponPixels=0"),("weaponReads=10/0","weaponReads=12/1"),("weaponWorld=c883cc79/c883cc79","weaponWorld=12345678/12345679"),("weaponFrame=7ecd9ced/7ecd9ced","weaponFrame=23cbc781/23cbc781"),("weaponHud=exact","weaponHud=changed"),("weaponNegative=2","weaponNegative=1"),("weaponPack=closed","weaponPack=open"),("weaponIdle=1","weaponIdle=0")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P78 weapon witness accepted: "+old)
for old,new in (("publishRoute=native","publishRoute=direct"),("publishCompose=0","publishCompose=1"),("publishCount=1","publishCount=0"),("publishNegative=2","publishNegative=1"),("publishSuppressed=0","publishSuppressed=1"),("composeUs=1000000","composeUs=0"),("presentUs=37000","presentUs=0"),("weaponActual=610","weaponActual=611"),("weaponWorld=c883cc79/c883cc79","weaponWorld=c883cc7a/c883cc7a")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P79 witness accepted: "+old)
for old,new in (("resourceProjection=consumed","resourceProjection=static"),("resourceIndex=99","resourceIndex=344"),("resourceType=3","resourceType=1"),("resourcePixels=133","resourcePixels=0"),("resourceHidden=0/1/0","resourceHidden=0/0/0"),("resourceRaw=8dad14a5/d22b3f57/8dad14a5","resourceRaw=8dad14a5/8dad14a5/8dad14a5"),("resourceWorld=3d3c7da5/e0243a57/3d3c7da5","resourceWorld=3d3c7da5/22222222/3d3c7da6"),("resourceFrame=7ecd9ced/f92ebb33/7ecd9ced","resourceFrame=7ecd9ced/00000000/7ecd9ced"),("resourceHud=exact","resourceHud=changed"),("resourceOwners=exact","resourceOwners=changed"),("resourcePresent=2","resourcePresent=1"),("resourceNegative=1","resourceNegative=0")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P80 witness accepted: "+old)
for old,new in (("hdTurn=native","hdTurn=direct"),("hdTurnSeq=3","hdTurnSeq=2"),("hdTurnAngle=64/128/64","hdTurnAngle=64/128/128"),("hdTurnRaw=8dad14a5/4700f9f3/8dad14a5","hdTurnRaw=8dad14a5/4700f9f4/8dad14a5"),("hdTurnWorld=3d3c7da5/e48151f3/3d3c7da5","hdTurnWorld=3d3c7da5/e48151f4/3d3c7da5"),("hdTurnWeapon=c883cc79/f8121d4f/c883cc79","hdTurnWeapon=c883cc79/c883cc79/c883cc79"),("hdTurnBottom=fad33665/6475d944/fad33665","hdTurnBottom=fad33665/fad33665/fad33665"),("hdTurnTop=40324299","hdTurnTop=00000000"),("hdTurnFrame=7ecd9ced/990bf59e/7ecd9ced","hdTurnFrame=7ecd9ced/990bf59e/7ecd9cee"),("hdTurnOwners=exact","hdTurnOwners=changed"),("hdTurnPresent=2","hdTurnPresent=1"),("hdTurnUs=500000","hdTurnUs=0")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P81 witness accepted: "+old)
for old,new in (("hdInput=panel-mapped","hdInput=canonical"),("hdInputPanel=54,119","hdInputPanel=53,119"),("hdInputLogical=26,59","hdInputLogical=25,59"),("hdInputZones=13","hdInputZones=12"),("hdInputSamples=28","hdInputSamples=27"),("hdInputNegative=7","hdInputNegative=6"),("hdInputBusy=1","hdInputBusy=0")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P82 witness accepted: "+old)
# P83a moved weapon/final middle values are now physical CYD goldens.
for old,new in (("hdMove=native","hdMove=direct"),("hdMoveSeq=4","hdMoveSeq=3"),("hdMovePanel=160,66","hdMovePanel=160,65"),("hdMoveLogical=80,32","hdMoveLogical=79,32"),("hdMoveTile=904/872/904","hdMoveTile=904/872/872"),("hdMoveCamera=544,1776","hdMoveCamera=544,1760"),("hdMoveRaw=8dad14a5/dbd82939/8dad14a5","hdMoveRaw=8dad14a5/00000000/8dad14a5"),("hdMoveWorld=3d3c7da5/15333f39/3d3c7da5","hdMoveWorld=3d3c7da5/15333f38/3d3c7da5"),("hdMoveWeapon=c883cc79/a374253d/c883cc79","hdMoveWeapon=c883cc79/c883cc79/c883cc79"),("hdMoveFrame=7ecd9ced/94556239/7ecd9ced","hdMoveFrame=7ecd9ced/00000000/7ecd9ced"),("hdMoveTop=40324299","hdMoveTop=00000000"),("hdMoveBottom=fad33665","hdMoveBottom=00000000"),("hdMoveOwners=exact","hdMoveOwners=changed"),("hdMoveLease=1/0","hdMoveLease=1/1"),("hdMoveNegative=4","hdMoveNegative=3"),("hdMovePresent=2","hdMovePresent=1"),("hdMoveUs=1000000","hdMoveUs=0")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P83 witness accepted: "+old)
# P84a cache counters and SD-font hashes below are synthetic parser fixtures, not CYD measurements.
# PAK hashes are the existing physical goldens.
font_fixture=capture(entry).replace("hdCacheFont=PAK","hdCacheFont=SD").replace("hdCacheBottom=fad33665","hdCacheBottom=12345678").replace("hdCacheFrame=7ecd9ced ","hdCacheFrame=87654321 ").replace("hdCacheFrameRepeat=7ecd9ced/7ecd9ced/7ecd9ced/7ecd9ced","hdCacheFrameRepeat=87654321/87654321/87654321/87654321")
assert check_entry(font_fixture)
for old,new in (("hdCacheFont=SD","hdCacheFont=PAK"),("hdCacheTop=40324299","hdCacheTop=40324298"),("hdCacheFrameRepeat=87654321/87654321/87654321/87654321","hdCacheFrameRepeat=87654321/87654321/87654321/87654322"),("hdCacheRestore=7ecd9ced","hdCacheRestore=87654321"),("hdCacheFontIdle=1","hdCacheFontIdle=0")):
    assert old in font_fixture
    try: check_entry(font_fixture.replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P84a font witness accepted: "+old)
for old,new in (("hdCache=flash-resident","hdCache=sd"),("hdCachePhases=4","hdCachePhases=3"),("hdCacheFrame=7ecd9ced","hdCacheFrame=7ecd9cee"),("hdCacheHeap=124000/101900/124000","hdCacheHeap=124000/101900/123999"),("hdCacheHits=10/20/30/40","hdCacheHits=10/0/30/40"),("hdCacheLargeDelta=0","hdCacheLargeDelta=1"),("hdCachePresent=0","hdCachePresent=1"),("hdCacheReleased=1","hdCacheReleased=0"),("hdMoveWeapon=c883cc79/a374253d/c883cc79","hdMoveWeapon=c883cc79/a374253e/c883cc79"),("hdMoveFrame=7ecd9ced/94556239/7ecd9ced","hdMoveFrame=7ecd9ced/94556238/7ecd9ced")):
    assert old in capture(entry)
    try: check_entry(capture(entry).replace(old,new,1))
    except ValueError: pass
    else: raise AssertionError("corrupt P84 witness accepted: "+old)
for prefix in ("RES60-MOVE PASS ","RES60-CACHE PASS ","RES60-ENTRY PASS ","RES60-ENTRY-OWNER "):
    try: check_entry(capture([line for line in entry if not line.startswith(prefix)]))
    except ValueError: pass
    else: raise AssertionError("missing P74 witness accepted: "+prefix)
print("P74 entry/dispatch rollback report negatives PASS")


# P79: compile the actual C translation unit with the real RES60 profile
# feature flags. Derived P37/P43 flags come from platform_video_config.h,
# not a hand-maintained test define list. Only the SDK timer is stubbed.
# An include-order regression must fail before PlatformIO's long builds.
import re
import subprocess
import tempfile
from pathlib import Path
_p79_root = Path(__file__).resolve().parents[2]
_p79_ini = (_p79_root / "ESP32/platformio.ini").read_text()
_p79_profile = _p79_ini.split("[env:esp32-cyd-res60]", 1)[1].split("[env:", 1)[0]
_p79_flags = ["-D" + flag for flag in re.findall(
    r"(?m)^\s*-D\s+(DOOMRPG_RES60_[A-Z0-9_]+=1)\s*$", _p79_profile)]
assert "-DDOOMRPG_RES60_P40_FULL_WALLS=1" in _p79_flags
assert not any("P37_WALL_COVERAGE" in flag for flag in _p79_flags)
with tempfile.TemporaryDirectory(prefix="res60-p79-c11-") as _p79_tmp:
    Path(_p79_tmp, "esp_timer.h").write_text(
        "#include <stdint.h>\nint64_t esp_timer_get_time(void);\n")
    _p79_cmd = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
        "-fsyntax-only", "-I" + _p79_tmp, "-IESP32/include", "-IESP32/src",
        "-Isrc", "-DDOOMRPG_ESP32=1"]
    _p79_c = "ESP32/src/esp_native_gameplay_frame_hd.c"
    subprocess.run(_p79_cmd + [_p79_c], cwd=_p79_root, check=True)
    subprocess.run(_p79_cmd + _p79_flags + ["-DDOOMRPG_CYD_TEST_RUNNER=1",
        "-DDOOMRPG_RES60_TEST_RUNNER=1", _p79_c], cwd=_p79_root, check=True)
print("P79 actual C11 backend syntax: Classic excluded / HD derived guards PASS")

# P82: exhaustive actual C mapping and inverse orientation parity.
with tempfile.TemporaryDirectory(prefix="res60-p82-input-") as tmp:
    source=Path(tmp,"input.c")
    source.write_text(r'''
#include <assert.h>
#include "esp_res60_input.h"
#include "esp_native_orientation.h"
int main(void){
    unsigned different=0;
    for(int py=0;py<240;++py)for(int px=0;px<320;++px){
        int x=-1,y=-1;
        assert(EspRes60Input_mapPanel(px,py,&x,&y));
        assert(x==(px*3/5)*5/6 && y==(py*3/5)*5/6);
        assert(x>=0&&x<160&&y>=0&&y<120);
        different+=(x!=px/2||y!=py/2);
        int16_t ix=(int16_t)(319-px),iy=(int16_t)(239-py);
        assert(Esp32Orientation_transformTouch(ESP32_ORIENTATION_INVERSE,&ix,&iy));
        int a=-1,b=-1;
        assert(EspRes60Input_mapPanel(ix,iy,&a,&b)&&a==x&&b==y);
    }
    assert(different>0);
    int x=7,y=9;
    assert(!EspRes60Input_mapPanel(-1,0,&x,&y)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(320,0,&x,&y)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(0,240,&x,&y)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(0,-1,&x,&y)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(0,0,0,&y)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(0,0,&x,0)&&x==7&&y==9);
    assert(!EspRes60Input_mapPanel(0,0,&x,&x)&&x==7&&y==9);
    return 0;
}
''')
    exe=Path(tmp,"input")
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-IESP32/include",str(source),"-o",str(exe)],cwd=_p79_root,check=True)
    subprocess.run([str(exe)],check=True)
print("P82 panel mapping exhaustive 76800 pixels x both orientations PASS")

# P85 isolated real-root prime: four ordered cache witnesses, exactly one LCD
# present, exact native owner return. A FULL1 cannot satisfy the FULL53 gate.
prime=[f"BOOT sha={sha} profile=inverted ready=1 saves=untouched gameplay=NOT_STARTED resolution=192x144",
       "REGISTRY index=0 suite=res60_prime cases=1 mode=runtime-only timeoutMs=90000",
       f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=255 expected=1 schema=2 resolution=192x144",
       "CASE BEGIN run=1 suite=res60_prime id=1 mode=runtime-only heapBefore=140000",
       "LIVE-SPAWN map=1 tile=904 angle=64 arenaFNV=c3882516 source=header entry=real checkpoint=none"]
for i,phase in enumerate(("SMALL-COLD","SMALL-WARM","LARGE-LEARN","LARGE-WARM")):
    prime.append(f"RES60-PRIME-PHASE phase={phase} raw=8dad14a5 world=3d3c7da5 weapon=c883cc79 top=40324299 bottom=fad33665 final=7ecd9ced font=PAK us=174000 present=0 reads=20 hits=175 stores={88 if i==0 else 0} entryHits=18 opens=0 validations=0 large={int(i>=2)}")
prime += ["RES60-PRIME-PRESENT map=1 frame=7ecd9ced present=1 root=real gameplay=NOT_STARTED heap8=96000 largest8=64000",
          "RES60-PRIME PASS map=1 root=real coordinator=real session=primed gameplay=NOT_STARTED classicFrame=0 input=empty frame=7ecd9ced player=exact immutable=1 idleRepeat=1 heap=96000",
          "LIVE-RECLAIM map=1 weaponIdle=1 fontIdle=1 heapBefore=130000 afterWeapon=134000 afterFont=140000",
          "RES60-PRIME-OWNER map=1 root=retained idle=1 heapBefore=140000 heapAfter=140000",
          "CLEAN suite=res60_prime id=1 heapBefore=140000 heapAfter=140000 memory=1 stackHWM=3000",
          "CASE run=1 suite=res60_prime id=1 result=PASS reason=0 ms=100",
          "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=96000 largestMin=64000 stackMin=3000"]
lcd="[RES60P1] PRESENT src=192x144 dst=320x240 method=floor-nearest lineBytes=640 us=37000\n"
primeLog=capture(prime).replace("[CYDTEST] RES60-PRIME-PRESENT ",lcd+"[CYDTEST] RES60-PRIME-PRESENT ")
def check_prime(log,required=("res60_prime",)):
    return parse(log,sha,"inverted",1,required,resolution="192x144")
assert check_prime(primeLog)["cases"]==1
for bad in (primeLog.replace(lcd,""),primeLog.replace(lcd,lcd+lcd),
            primeLog.replace("phase=SMALL-WARM","phase=LARGE-LEARN",1),
            primeLog.replace("opens=0","opens=1",1),
            primeLog.replace("final=7ecd9ced","final=7ecd9cee",1),
            primeLog.replace("classicFrame=0","classicFrame=1",1),
            primeLog.replace("heapAfter=140000","heapAfter=139996",1)):
    try: check_prime(bad)
    except ValueError: pass
    else: raise AssertionError("corrupt HD prime accepted")
try: check_prime(primeLog,())
except ValueError: pass
else: raise AssertionError("HD prime accepted as general full regression")
print("P85 isolated session prime strict witnesses PASS")
