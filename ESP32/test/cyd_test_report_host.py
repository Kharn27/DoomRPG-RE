#!/usr/bin/env python3
"""Synthetic schema-2 reports + adversarial mutations, no original assets."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from cyd_test_report import parse

sha="a"*40
lines=[f"BOOT sha={sha} profile=inverted ready=1 saves=untouched gameplay=NOT_STARTED"]
specs=[("bsp_catalog",13,"runtime-only"),("runtime_replay",13,"runtime-only"),("live_example",1,"live-gameplay")]
for n,(s,count,mode) in enumerate(specs):
    lines.append(f"REGISTRY index={n} suite={s} cases={count} mode={mode} timeoutMs=30000")
lines.append(f"RUN BEGIN run=1 sha={sha} profile=inverted mode=mixed selection=255 expected=27 schema=2")
for s,count,mode in specs:
    for i in range(1,count+1):
        lines.append(f"CASE BEGIN run=1 suite={s} id={i} mode={mode} heapBefore=208856")
        if s!="live_example":
            if i==1:
                lines.append("PAK bytes=2457398 entries=241 dataOffset=4844 identity=structural")
            lines.append(f"BSP id={i} path=/map{i}.bsp crc={i:08x} sourceFNV={i:08x} arena=1000 spawn=12 angle=64")
            if s=="runtime_replay":
                for j in range(2):
                    if i in (3,6,7,8,10,12):
                        lines.append(f"SCRIPT-SOURCE PASS map={i} replay={j} effects=NONE")
                    lines.append(f"RUNTIME map={i} replay={j} arenaFNV={i:08x} heap8=200000 largest8=110580")
            lines.append(f"OWNER map={i} idle=1")
        lines.append(f"CLEAN suite={s} id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900")
        lines.append(f"CASE run=1 suite={s} id={i} result=PASS reason=0 ms=100")
lines.append("RUN PASS run=1 pass=27 fail=0 skip=0 expected=27 unsafe=0 heapMin=190728 largestMin=110580 stackMin=5900")
def capture(seq):
    return "\n".join("[CYDTEST] "+l for l in seq)
good=capture(lines)
assert parse(good,sha,"inverted",required=("live_example",))["cases"]==27
def rejects(s,**kw):
    try:
        parse(s,sha,"inverted",**kw)
    except ValueError:
        return
    raise AssertionError("accepted corrupt log")
for old,new in [
    ("pass=27 fail=0","pass=26 fail=0"),
    ("unsafe=0","unsafe=1"),
    ("result=PASS reason=0","result=SKIP reason=5"),
    ("mode=mixed","mode=runtime-only"),
    ("replay=1 arenaFNV=00000001","replay=0 arenaFNV=00000001"),
    ("replay=1 arenaFNV=00000001","replay=1 arenaFNV=deadbeef"),
    ("OWNER map=1 idle=1","OWNER map=1 idle=0"),
    ("heapAfter=208856","heapAfter=207000"),
    ("SCRIPT-SOURCE PASS map=3","SCRIPT-SOURCE FAIL map=3"),
    ("suite=live_example cases=1","suite=live_example cases=2"),
    ("schema=2","schema=1"),
    ("sha="+sha,"sha="+"b"*40),
]:
    assert old in good
    rejects(good.replace(old,new,1))
for needle in ("BSP id=1 ","RUNTIME map=1 replay=0","SCRIPT-SOURCE PASS map=3 replay=0","OWNER map=1 ","CLEAN suite=bsp_catalog id=1 ","CASE run=1 suite=bsp_catalog id=1 ","CASE BEGIN run=1 suite=bsp_catalog id=1 "):
    idx=next(i for i,l in enumerate(lines) if l.startswith(needle))
    rejects(capture(lines[:idx]+lines[idx+1:]))
rejects(capture(lines[:-1]))
rejects(good+"\nrst:0x1")
rejects(good+"\nGuru Meditation Error")
rejects(good,min_full=2)
rejects(good,required=("missing_suite",))
print("CYD report schema 2 synthetic PASS and adversarial rejection PASS")

# Verify resident-specific witness omission is not accepted. The real suite
# is runtime-only; it must never be reported as live script dispatch.
extra=["REGISTRY index=3 suite=resident_rollback cases=11 mode=runtime-only timeoutMs=30000"]
base=lines[:4]+extra+lines[4:]
base=[l.replace("expected=27","expected=38").replace("pass=27","pass=38") for l in base]
resident=[]
for i,m in enumerate([1,2,3,4,5,6,7,8,9,10,12],1):
    resident += [f"CASE BEGIN run=1 suite=resident_rollback id={i} mode=runtime-only heapBefore=208856",
                 f"RESIDENT map={m} arenaFNV={m:08x} payload=2000 entities=10 enemies=1 scriptBytes=20 session=NOT_STARTED",
                 f"RESIDENT-ROLLBACK PASS map={m} exactScript=1 snapshot=1 rejectedForeign=1 effects=NONE",
                 f"RESIDENT-OWNER map={m} idle=1",
                 f"CLEAN suite=resident_rollback id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
                 f"CASE run=1 suite=resident_rollback id={i} result=PASS reason=0 ms=100"]
base=base[:-1]+resident+base[-1:]
assert parse(capture(base),sha,"inverted",required=("resident_rollback",))["cases"]==38
rejects(capture([l for l in base if not l.startswith("RESIDENT-ROLLBACK PASS map=12 ")]))
rejects(capture(base).replace("exactScript=1","exactScript=0",1))
print("CYD report resident owner and exact rollback witnesses PASS")

# Save path isolation must have both witnesses for all ten slots.
save_reg="REGISTRY index=4 suite=save_isolation cases=10 mode=runtime-only timeoutMs=30000"
save_base=base[:5]+[save_reg]+base[5:]
save_base=[l.replace("expected=38","expected=48").replace("pass=38","pass=48") for l in save_base]
save_cases=[]
for i in range(1,11):
    save_cases += [f"CASE BEGIN run=1 suite=save_isolation id={i} mode=runtime-only heapBefore=208856",
        f"SAVE-ISOLATION PASS slot={i} namespace=CYDTEST legacy=disabled preview=1 rename=1 marker=1 userIO=0",
        f"SAVE-OWNER slot={i} idle=1",
        f"CLEAN suite=save_isolation id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=save_isolation id={i} result=PASS reason=0 ms=100"]
save_base=save_base[:-1]+save_cases+save_base[-1:]
assert parse(capture(save_base),sha,"inverted",required=("save_isolation",))["cases"]==48
rejects(capture(save_base).replace("userIO=0","userIO=1",1))
rejects(capture([l for l in save_base if not l.startswith("SAVE-OWNER slot=10 ")]))
rejects(capture([l for l in save_base if not l.startswith("SAVE-ISOLATION PASS slot=1 ")]))
print("CYD report save isolation witnesses PASS")

# Isolated live selection uses exact source fingerprints and real spawn.
live_specs=lines[:3]+["REGISTRY index=2 suite=live_session cases=2 mode=live-gameplay timeoutMs=60000"]
live_specs += [f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=2 schema=2"]
for i,(m,tile,angle,fnv) in enumerate(((9,943,64,"bc432a0f"),(1,904,64,"c3882516")),1):
    live_specs += [f"CASE BEGIN run=1 suite=live_session id={i} mode=live-gameplay heapBefore=208856",
        f"LIVE-SPAWN map={m} tile={tile} angle={angle} arenaFNV={fnv} source=header entry=real checkpoint=none",
        f"LIVE-ACTIVE PASS map={m} session=1 hud=1 resident=1 frameFNV=abcdef01 playerRollback=1 audio=not-serviced checkpoint=none",
        f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        f"LIVE-OWNER map={m} idle=1 root=retained",
        f"CLEAN suite=live_session id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=live_session id={i} result=PASS reason=0 ms=100"]
live_specs += ["RUN PASS run=1 pass=2 fail=0 skip=0 expected=2 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(live_specs),sha,"inverted",min_full=0,required=("live_session",))["cases"]==2
for old,new in (("entry=real","entry=bypassed"),("session=1","session=0"),("playerRollback=1","playerRollback=0"),("arenaFNV=bc432a0f","arenaFNV=deadbeef"),("root=retained","root=lost")):
    rejects(capture(live_specs).replace(old,new,1),min_full=0)
rejects(capture([l for l in live_specs if not l.startswith("LIVE-ACTIVE PASS map=9 ")]),min_full=0)
print("CYD report live session and exact rollback witnesses PASS")

# P5a physical TNR: active frame + ordinary owner idle alone are insufficient.
for old,new in (("weaponIdle=1","weaponIdle=0"),("fontIdle=1","fontIdle=0"),("afterWeapon=204492","afterWeapon=199000"),("heapAfter=208856","heapAfter=201832")):
    rejects(capture(live_specs).replace(old,new,1),min_full=0)
rejects(capture([l for l in live_specs if not l.startswith("LIVE-RECLAIM map=9 ")]),min_full=0)
print("CYD report rejects P5a retained lazy owners and missing reclamation evidence")

# P6 real-turn witness: no extra input may be queued or pose silently skipped.
turn_case=[l.replace("live_session","live_turn").replace("cases=2","cases=1").replace("expected=2","expected=1").replace("pass=2","pass=1") for l in live_specs[:12]+live_specs[-1:]]
# Insert before the lazy-owner reclaim record (only first Junction case).
idx=next(i for i,l in enumerate(turn_case) if l.startswith("LIVE-RECLAIM "))
turn_case[idx:idx]=["LIVE-TURN PASS map=9 step=1 seq=1 angle=128 frameFNV=abcdef02 position=stable player=exact immutable=1 queue=empty","LIVE-TURN PASS map=9 step=2 seq=2 angle=64 frameFNV=abcdef03 position=stable player=exact immutable=1 queue=empty"]
assert parse(capture(turn_case),sha,"inverted",min_full=0,required=("live_turn",))["cases"]==1
for old,new in (("angle=128","angle=64"),("seq=2","seq=3"),("queue=empty","queue=pending"),("player=exact","player=changed")):
    rejects(capture(turn_case).replace(old,new,1),min_full=0)
rejects(capture([l for l in turn_case if not l.startswith("LIVE-TURN PASS map=9 step=2 ")]),min_full=0)
print("CYD report live turn witness PASS")

# A required suite must actually have run, not merely appear in REGISTRY.
rejects(capture(live_specs),min_full=0,required=("bsp_catalog",))
assert parse(capture(live_specs),sha,"inverted",min_full=0,required=("live_session",))["cases"]==2
print("CYD report rejects registered-only required-suite coverage")

# P3h TNR: a live Reactor case needs the real original entry + session +
# cleanup witnesses. A census, generic PASS, or pre-entry bypass is not enough.
entry=lines[:3]+["REGISTRY index=2 suite=scripts_entry cases=1 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=1 schema=2",
    "CASE BEGIN run=1 suite=scripts_entry id=1 mode=live-gameplay heapBefore=208856",
    "ENTRY-STATUS map=12 ready=1 active=0 stage=before-entry",
    "SCRIPT-ENTRY PASS map=12 tile=229 angle=192 event=4 global=83 initial=1 rotation=1 flags=4000040f/40000400 string=2 empty=yes state=0 script=exact world=exact facing=real hudClear=real override=no",
    "LIVE-SPAWN map=12 tile=229 angle=192 arenaFNV=1dfcf8c7 source=header entry=real checkpoint=none",
    "SCRIPT-ACTIVE PASS map=12 session=1 immutable=1 framebuffer=38400 audio=not-serviced checkpoint=none",
    "LIVE-RECLAIM map=12 weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
    "LIVE-OWNER map=12 idle=1 root=retained",
    "CLEAN suite=scripts_entry id=1 heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
    "CASE run=1 suite=scripts_entry id=1 result=PASS reason=0 ms=100",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(entry),sha,"inverted",min_full=0,required=("scripts_entry",))["cases"]==1
for old,new in (("global=83","global=82"),("initial=1","initial=0"),("rotation=1","rotation=0"),("string=2","string=1"),("empty=yes","empty=no"),("script=exact","script=changed"),("world=exact","world=changed"),("override=no","override=yes"),("entry=real","entry=bypassed"),("arenaFNV=1dfcf8c7","arenaFNV=deadbeef"),("immutable=1","immutable=0"),("weaponIdle=1","weaponIdle=0"),("idle=1","idle=0")):
    rejects(capture(entry).replace(old,new,1),min_full=0)
for needle in ("ENTRY-STATUS ","SCRIPT-ENTRY ","LIVE-SPAWN ","SCRIPT-ACTIVE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([line for line in entry if not line.startswith(needle)]),min_full=0)
print("P3h Reactor report TNR PASS")

# Cold-first P3h-R physical TNR: two later successes cannot conceal a failed
# first run, and the fixture must log the initialized status before entry.
assert parse(capture(entry),sha,"inverted",min_full=0,required=("scripts_entry",),first_suite="scripts_entry")["cases"]==1
rejects(capture(entry),min_full=0,first_suite="live_turn")
rejects(good,min_full=0,first_suite="scripts_entry")
for old,new in (("ready=1 active=0 stage=before-entry","ready=0 active=0 stage=before-entry"),
                ("ready=1 active=0 stage=before-entry","ready=1 active=1 stage=before-entry"),
                ("stage=before-entry","stage=after-entry")):
    rejects(capture(entry).replace(old,new,1),min_full=0)
print("P3h-R cold-first status owner report TNR PASS")

# P3g-R report TNR: require all twelve original identities and marker bits.
sprite=[l.replace("scripts_entry","scripts_sprite").replace("map=12","map=8").replace("tile=229 angle=192","tile=764 angle=0").replace("arenaFNV=1dfcf8c7","arenaFNV=cec370dd") for l in entry if not l.startswith("SCRIPT-ENTRY ")]
j=next(i for i,l in enumerate(sprite) if l.startswith("LIVE-SPAWN "))
records=["SCRIPT-SPRITE BEFORE map=8 tile=764 angle=0 event=53 state=0 linked=214 override=no"]
for k,(sp,g) in enumerate(zip([307,318,346,319,331,308,320,321,333,343,330,281],[17,18,19,17,19,17,18,17,19,17,18,17])):
    tile=100+k # synthetic report only; firmware checks actual BSP tile and exact topology hash
    records.append(f"SCRIPT-SPRITE CORPSE PASS event=53 offset={3+k} global={222+k} sprite={sp} tile={tile} graphic={g} info={0x80000400|g:08x} link={((g-16)<<14)|0x2800|tile:04x} order=0 visual=2")
records.append("SCRIPT-SPRITE SPAWN PASS map=8 event=53 executed=14 corpse=12 state=0->1 linked=214->202 topology=19f40a1b checkpointMarkers=12 checkpointBytes=816 saveFileIO=none")
sprite[j:j]=records
assert parse(capture(sprite),sha,"inverted",min_full=0,required=("scripts_sprite",),first_suite="scripts_sprite")["cases"]==1
for old,new in (("sprite=307","sprite=306"),("global=222","global=223"),("visual=2","visual=1"),("link=6864","link=2864"),("topology=19f40a1b","topology=deadbeef"),("checkpointMarkers=12","checkpointMarkers=11"),("linked=214->202","linked=214->203"),("state=0->1","state=0->0"),("saveFileIO=none","saveFileIO=write")):
    assert old in capture(sprite)
    rejects(capture(sprite).replace(old,new,1),min_full=0)
for record in records:
    rejects(capture([l for l in sprite if l!=record]),min_full=0)
print("P3g-R Sector7 twelve-corpse report TNR PASS")

# P3c-R: actual cursor record order, original counts and rollback, no effects.
cursor=lines[:3]+["REGISTRY index=2 suite=scripts_cursor cases=3 mode=runtime-only timeoutMs=30000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=2 expected=3 schema=2"]
for i,(m,fnv,g,t,p,records) in enumerate((
    (7,"b7bfe544",0,2,0,["NESTED PASS parent=36 child=4 commands=23 pauses=7 removed=0 frozen=yes","NESTED PASS parent=37 child=4 commands=22 pauses=7 removed=0 frozen=yes"]),
    (8,"cec370dd",15,1,0,["NESTED PASS parent=15 child=0 commands=81 pauses=1 removed=67 frozen=no","FLOW PASS tile=53 cmds=29 goto=14 wait=13 portal=0 pauses=13 replaced=1","FLOW PASS tile=882 cmds=12 goto=1 wait=4 portal=0 pauses=4 replaced=0"]),
    (12,"1dfcf8c7",45,0,1,["FLOW PASS tile=143 cmds=55 goto=22 wait=25 portal=0 pauses=25 replaced=0","FLOW PASS tile=688 cmds=10 goto=1 wait=1 portal=0 pauses=2 replaced=0","FLOW PASS tile=958 cmds=46 goto=22 wait=22 portal=0 pauses=22 replaced=0","FLOW PASS tile=622 cmds=21 goto=0 wait=5 portal=1 pauses=7 replaced=0"])
),1):
    cursor += [f"CASE BEGIN run=1 suite=scripts_cursor id={i} mode=runtime-only heapBefore=208856",
        f"SCRIPT-CURSOR BEGIN map={m} arenaFNV={fnv} effects=modeled session=NOT_STARTED",
        f"SCRIPT-CURSOR CORPUS map={m} goto={g} trigger={t} portal={p} cursorBytes=236"]
    cursor += ["SCRIPT-CURSOR "+record+" rollback=exact" for record in records]
    cursor += [f"SCRIPT-CURSOR PASS map={m} rollback=exact immutable=1 effects=not-dispatched",
        f"SCRIPT-CURSOR OWNER map={m} idle=1",
        f"CLEAN suite=scripts_cursor id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=scripts_cursor id={i} result=PASS reason=0 ms=100"]
cursor += ["RUN PASS run=1 pass=3 fail=0 skip=0 expected=3 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(cursor),sha,"inverted",min_full=0,required=("scripts_cursor",),first_suite="scripts_cursor")["cases"]==3
for old,new in (("parent=36","parent=35"),("removed=67","removed=66"),("replaced=1","replaced=0"),("effects=not-dispatched","effects=dispatched"),("rollback=exact","rollback=changed"),("portal=1 pauses=7","portal=0 pauses=7"),("immutable=1","immutable=0"),("idle=1","idle=0")):
    assert old in capture(cursor)
    rejects(capture(cursor).replace(old,new,1),min_full=0)
for record in cursor:
    if record.startswith("SCRIPT-CURSOR "):
        rejects(capture([l for l in cursor if l!=record]),min_full=0)
print("P3c-R cursor report TNR PASS")

# P3d-R: strict actual native pose and rollback report.
pose=lines[:3]+["REGISTRY index=2 suite=scripts_pose cases=2 mode=runtime-only timeoutMs=30000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=2 expected=2 schema=2"]
for i,(m,fnv,tile,angle,lm,n) in enumerate(((8,"cec370dd",764,0,9,15),(12,"1dfcf8c7",229,192,11,45)),1):
    pose += [f"CASE BEGIN run=1 suite=scripts_pose id={i} mode=runtime-only heapBefore=208856",
        f"SCRIPT-POSE BEGIN map={m} arenaFNV={fnv} tile={tile} angle={angle} loadMap={lm} session=NOT_STARTED",
        f"SCRIPT-POSE PASS map={m} goto={n} rollback={n} rejected={5*n} txBytes=176 script=exact settledPose=real render=no arrival=no",
        f"SCRIPT-POSE VERIFIED map={m} immutable=1 script=exact replacement={int(m==8)} viewIdle=1 turnIdle=1",
        f"SCRIPT-POSE OWNER map={m} idle=1",
        f"CLEAN suite=scripts_pose id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=scripts_pose id={i} result=PASS reason=0 ms=100"]
pose += ["RUN PASS run=1 pass=2 fail=0 skip=0 expected=2 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(pose),sha,"inverted",min_full=0,required=("scripts_pose",),first_suite="scripts_pose")["cases"]==2
for old,new in (("tile=764","tile=765"),("rejected=75","rejected=74"),("rollback=45","rollback=44"),("txBytes=176","txBytes=175"),("script=exact","script=changed"),("replacement=1","replacement=0"),("viewIdle=1","viewIdle=0"),("turnIdle=1","turnIdle=0"),("arrival=no","arrival=yes"),("idle=1","idle=0")):
    assert old in capture(pose)
    rejects(capture(pose).replace(old,new,1),min_full=0)
for record in pose:
    if record.startswith("SCRIPT-POSE "):
        rejects(capture([l for l in pose if l!=record]),min_full=0)
for old,new in (("cursorBytes=236","cursorBytes=235"),("portal=1 pauses=7","portal=1 pauses=6"),("tile=688 cmds=10 goto=1 wait=1 portal=0 pauses=2","tile=688 cmds=10 goto=1 wait=1 portal=0 pauses=1")):
    assert old in capture(cursor)
    rejects(capture(cursor).replace(old,new,1),min_full=0)
print("P3d-R pose and exact cursor report TNR PASS")

# P3e-R synthetic transcript (not physical operands beyond known targets).
preview=lines[:3]+["REGISTRY index=2 suite=scripts_preview cases=2 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=2 schema=2"]
for i,(m,fnv,tile,angle,n,targets) in enumerate(((8,"cec370dd",764,0,14,{0x00800109:0,0x00801c07:65,0x00800115:1}),(12,"1dfcf8c7",229,192,45,{0x00401510:30,0x00401d1e:37,0x00400518:2})),1):
    preview += [f"CASE BEGIN run=1 suite=scripts_preview id={i} mode=live-gameplay heapBefore=208856",
        f"ENTRY-STATUS map={m} ready=1 active=0 stage=before-entry",
        f"LIVE-SPAWN map={m} tile={tile} angle={angle} arenaFNV={fnv} source=header entry=real checkpoint=none",
        f"SCRIPT-PREVIEW BEGIN map={m} session=1 framebuffer=38400 entry=real audio=not-serviced checkpoint=none baselineBytes=1280"]
    ops=[(j,0x00000201+j%10) for j in range(n-3)]
    ops += [(80+k if i==1 else 80+k,op) for k,op in enumerate(targets)]
    if i==1: ops=[(g,o) for g,o in ops if o!=0x00801c07]+[(86,0x00801c07)]
    for g,op in ops:
        event=targets.get(op,65535)
        preview.append(f"SCRIPT-PREVIEW FRAME map={m} global={g} operand={op:08x} tile={((op>>8)&255)*32+(op&255)} flags={'8000040f' if i==1 else '1000040f'} event={event} gate=0 eligible=0 viewport=11111111/22222222/33333333 poseRollback=exact")
    preview += [f"SCRIPT-PREVIEW PASS map={m} raw={n+int(i==1)} destinations={n} replaced={int(i==1)} targetEvents=3 changedViews={n} presentations={3*n} owners=exact arrival=classified-only immutable=1",
        f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        f"LIVE-OWNER map={m} idle=1 root=retained",
        f"CLEAN suite=scripts_preview id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=scripts_preview id={i} result=PASS reason=0 ms=100"]
preview += ["RUN PASS run=1 pass=2 fail=0 skip=0 expected=2 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(preview),sha,"inverted",min_full=0,required=("scripts_preview",),first_suite="scripts_preview")["cases"]==2
for old,new in (("global=86","global=87"),("event=65","event=64"),("poseRollback=exact","poseRollback=changed"),("presentations=42","presentations=41"),("arrival=classified-only","arrival=executed"),("viewport=11111111/22222222/33333333","viewport=11111111/00000000/33333333")):
    assert old in capture(preview)
    rejects(capture(preview).replace(old,new,1),min_full=0)
for record in preview:
    if record.startswith("SCRIPT-PREVIEW "):
        rejects(capture([l for l in preview if l!=record]),min_full=0)
print("P3e-R LCD report TNR PASS")

# P1/P2-R synthetic modal witness, no physical evidence.
modal=lines[:3]+["REGISTRY index=2 suite=scripts_dialog cases=4 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=4 schema=2"]
for i,(m,fnv,tile,angle,records) in enumerate((
    (9,"bc432a0f",943,64,[("rollback-injured",0,18,0),("commit-injured",1,30,1),("dialog-state1",2,30,0),("dialog-state2",3,30,0),("dialog-state3",0,30,0),("heal-at-full",1,30,1),("store",1,30,0)]),
    (3,"e1cc1826",93,128,[("sector2-intro",1,0,0,1000,29,[0,3]),("sector2-armor-refused",1,1,9,0,29,[0]),("sector2-armor-paid",2,1,5,0,29,[10])]),
    (6,"3626820d",892,128,[("sector5-credit-refused",2,2,19,0,26,[0]),("sector5-credit-paid",3,2,11,0,26,[5]),("sector5-credit-grant",6,2,31,500,26,[12,15])]),
    (10,"ce8d49c7",665,128,[("junction-destroyed-heal",2,3,30,300,44,[2,6])])
),1):
    modal += [f"CASE BEGIN run=1 suite=scripts_dialog id={i} mode=live-gameplay heapBefore=208856",
        f"ENTRY-STATUS map={m} ready=1 active=0 stage=before-entry",
        f"LIVE-SPAWN map={m} tile={tile} angle={angle} arenaFNV={fnv} source=header entry=real checkpoint=none",
        f"SCRIPT-MODAL BEGIN map={m} cases={len(records)} session=1 audio=intents-only checkpoint=none baselineBytes=1800"]
    for rec in records:
        if i==1:
            name,state,hp,delta=rec
            modal.append(f"SCRIPT-DOCTOR PASS name={name} state={state} hp={hp} audioDelta={delta} rng=exact")
        else:
            name,state,res,value,wait,event,offsets=rec
            modal.append(f"SCRIPT-DIALOG CASE name={name} map={m} event={event}")
            for j,off in enumerate(offsets):
                modal.append(f"SCRIPT-DIALOG CLOSE event={event} offset={off} input=3 expectedResume=1 packOpen=0")
                if j==0 and wait:
                    modal.append(f"SCRIPT-DIALOG WAIT minimum={wait} elapsed={wait+150}")
            modal.append(f"SCRIPT-DIALOG PASS name={name} state={state} resource={res} value={value} noteBytes=0 rng=exact")
    modal += [f"SCRIPT-MODAL PASS map={m} cases={len(records)} player=exact script=exact world=exact rng=exact immutable=1 audio=intents-only",
        f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        f"LIVE-OWNER map={m} idle=1 root=retained",
        f"CLEAN suite=scripts_dialog id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=scripts_dialog id={i} result=PASS reason=0 ms=100"]
modal += ["RUN PASS run=1 pass=4 fail=0 skip=0 expected=4 unsafe=0 heapMin=100000 largestMin=65536 stackMin=5900"]
assert parse(capture(modal),sha,"inverted",min_full=0,required=("scripts_dialog",),first_suite="scripts_dialog")["cases"]==4
for old,new in (("hp=18","hp=19"),("audioDelta=1","audioDelta=2"),("minimum=1000 elapsed=1150","minimum=1000 elapsed=999"),("value=31","value=30"),("script=exact","script=changed"),("audio=intents-only","audio=played")):
    assert old in capture(modal)
    rejects(capture(modal).replace(old,new,1),min_full=0)
for record in modal:
    if record.startswith(("SCRIPT-MODAL ","SCRIPT-DOCTOR ","SCRIPT-DIALOG ")):
        rejects(capture([l for l in modal if l!=record]),min_full=0)
print("P1/P2-R modal report TNR PASS")

# P3f-R synthetic report: ACK-only, missing drain, wrong identity, losses,
# under-reserve admission and missing owner must fail closed.
audio=lines[:3]+["REGISTRY index=2 suite=scripts_audio cases=5 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=5 schema=2"]
for i,(m,fnv,tile,angle,sound) in enumerate(((3,"e1cc1826",93,128,5071),(10,"ce8d49c7",665,128,5125),(8,"cec370dd",764,0,5087),(9,"bc432a0f",943,64,5134),(6,"3626820d",892,128,0)),1):
    audio += [f"CASE BEGIN run=1 suite=scripts_audio id={i} mode=live-gameplay heapBefore=208856",
        f"ENTRY-STATUS map={m} ready=1 active=0 stage=before-entry",
        f"LIVE-SPAWN map={m} tile={tile} angle={angle} arenaFNV={fnv} source=header entry=real checkpoint=none",
        f"SCRIPT-AUDIO BEGIN map={m} owner=production checkpoint=none"]
    if i==4:
        for name,state,hp,delta in (("rollback-injured",0,18,0),("commit-injured",1,30,1),("dialog-state1",2,30,0),("dialog-state2",3,30,0),("dialog-state3",0,30,0),("heal-at-full",1,30,1),("store",1,30,0)):
            audio.append(f"SCRIPT-DOCTOR PASS name={name} state={state} hp={hp} audioDelta={delta} rng=exact")
    if i==5:
        audio.append("SCRIPT-AUDIO RESERVE PASS map=6 guard=2 preHeap=62000 preLargest=30000 postHeap=45000 postLargest=17000 allocated=1 playback=no")
    else:
        audio.append(f"SCRIPT-AUDIO PASS map={m} kind={'heal' if i==4 else 'sight'} id={sound} elapsed=4000 consumed={2 if i==4 else 1} mixed={2 if i==4 else 1} non128=1234 reader=80000 fence=79000 discarded=0 drop=0 gap=0 overflow=0 pending=0 underruns=0 recoveries=0 preHeap=65000 preLargest=35000 postHeap=48000 postLargest=18000 sfxOnly={int(i not in (1,4))} track={'M_E2M2.wav' if i==1 else 'M_DEAD.wav' if i==4 else 'none'} musicReads={50 if i in (1,4) else 0} musicNon128={40000 if i in (1,4) else 0} witness=mix-plus-reader-not-speaker")
    audio += [f"SCRIPT-AUDIO OWNER map={m} idle=1 pending=0 discardDelta=0 heapBefore=65000 heapAfter=65000 underruns=0 recoveries=0",
        f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        f"LIVE-OWNER map={m} idle=1 root=retained",
        f"CLEAN suite=scripts_audio id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=scripts_audio id={i} result=PASS reason=0 ms=100"]
audio += ["RUN PASS run=1 pass=5 fail=0 skip=0 expected=5 unsafe=0 heapMin=46080 largestMin=16384 stackMin=5900"]
assert parse(capture(audio),sha,"inverted",min_full=0,required=("scripts_audio",),first_suite="scripts_audio")["cases"]==5
for old,new in (("track=M_E2M2.wav","track=none"),("musicReads=50","musicReads=0"),("musicNon128=40000","musicNon128=0"),("sfxOnly=0 track=M_E2M2.wav","sfxOnly=1 track=M_E2M2.wav"),("id=5071 elapsed","id=5072 elapsed"),("mixed=1","mixed=0"),("non128=1234","non128=0"),("reader=80000","reader=78999"),("discarded=0","discarded=1"),("drop=0","drop=1"),("gap=0","gap=1"),("overflow=0","overflow=1"),("underruns=0","underruns=1"),("recoveries=0","recoveries=1"),("postHeap=48000","postHeap=46079"),("postLargest=18000","postLargest=16383"),("guard=2","guard=3"),("discardDelta=0","discardDelta=1"),("idle=1 pending","idle=0 pending"),("audioDelta=1","audioDelta=0")):
    assert old in capture(audio)
    rejects(capture(audio).replace(old,new,1),min_full=0)
for record in audio:
    if record.startswith(("SCRIPT-AUDIO ","SCRIPT-DOCTOR ")):
        rejects(capture([l for l in audio if l!=record]),min_full=0)
for replacement in ("guard=1 preHeap=60000 preLargest=30000 postHeap=0 postLargest=0 allocated=0 playback=no","guard=3 preHeap=65000 preLargest=35000 postHeap=48000 postLargest=18000 allocated=1 playback=midpoint"):
    alt=capture(audio).replace("guard=2 preHeap=62000 preLargest=30000 postHeap=45000 postLargest=17000 allocated=1 playback=no",replacement)
    assert parse(alt,sha,"inverted",min_full=0,required=("scripts_audio",),first_suite="scripts_audio")["cases"]==5
print("P3f-R audio report TNR PASS")

# LCD cap TNR: a generic PASS or only one batch cannot satisfy the adapter.
lcd_case=[l.replace("live_session","lcd_endurance").replace("cases=2","cases=1").replace("expected=2","expected=1").replace("pass=2","pass=1").replace("timeoutMs=60000","timeoutMs=180000") for l in live_specs[:12]+live_specs[-1:]]
idx=next(i for i,l in enumerate(lcd_case) if l.startswith("LIVE-ACTIVE "))
lcd_case[idx:idx+1]=[
    "LCD-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none",
    "LCD-ROLLOVER PASS frames=1024 batch=2 cached=20 partialBeforeClose=959",
    "LCD-ENDURANCE PASS frames=1155 batch=2 tail=131 partial=121 force=9 bytes=17024000 invalid=1 coldFull=1 partialAfter=1 player=exact position=stable immutable=1"]
# 121 partial frames * 20 rows * 1280 bytes saved from 131 full frames.
lcd_case=[l.replace("bytes=17024000","bytes="+str(131*153600-121*20*1280)) for l in lcd_case]
assert parse(capture(lcd_case),sha,"inverted",min_full=0,required=("lcd_endurance",))["cases"]==1
for old,new in (("frames=1024","frames=976"),("batch=2","batch=1"),("coldFull=1","coldFull=0"),("partialAfter=1","partialAfter=0"),("invalid=1","invalid=0"),("player=exact","player=changed"),("partial=121","partial=0")):
    rejects(capture(lcd_case).replace(old,new,1),min_full=0)
for prefix in ("LCD-BEGIN ","LCD-ROLLOVER ","LCD-ENDURANCE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in lcd_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects LCD rollover/invalidation witness omissions")

# Real Automap ownership transition TNR: no PASS from a missing modal,
# periodic refresh or admission bypass.
owner_case=[l.replace("lcd_endurance","lcd_owners").replace("timeoutMs=180000","timeoutMs=60000") for l in lcd_case]
idx=next(i for i,l in enumerate(owner_case) if l.startswith("LCD-BEGIN "))
owner_case[idx:idx+3]=[
    "LCD-OWNER-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none",
    "LCD-OWNER-MODAL PASS map=9 frames=2 invalid=1 valid=0 world=0 player=exact position=stable",
    "LCD-OWNER-RETURN PASS map=9 frames=4 fullReturn=1 partialAfter=1 forceUnchanged=1 rejectedWorldTap=1 player=exact position=stable immutable=1 queue=empty"]
assert parse(capture(owner_case),sha,"inverted",min_full=0,required=("lcd_owners",))["cases"]==1
for old,new in (("valid=0","valid=1"),("world=0","world=1"),("invalid=1","invalid=0"),("fullReturn=1","fullReturn=0"),("forceUnchanged=1","forceUnchanged=0"),("rejectedWorldTap=1","rejectedWorldTap=0"),("partialAfter=1","partialAfter=0")):
    rejects(capture(owner_case).replace(old,new,1),min_full=0)
for prefix in ("LCD-OWNER-BEGIN ","LCD-OWNER-MODAL ","LCD-OWNER-RETURN "):
    rejects(capture([l for l in owner_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects LCD modal ownership regressions")

# AUDIO-MEMORY: measurement PASS is not a playback PASS on refusal.
mem=lines[:3]+["REGISTRY index=2 suite=audio_memory cases=11 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=11 schema=2"]
for i,(m,fnv,tile,angle) in enumerate(((1,"c3882516",904,64),(2,"82d2ee25",477,192),(3,"e1cc1826",93,128),(4,"8ebd1b09",638,64),(5,"f674ae16",880,128),(6,"3626820d",892,128),(7,"b7bfe544",120,0),(8,"cec370dd",764,0),(9,"bc432a0f",943,64),(10,"ce8d49c7",665,128),(12,"1dfcf8c7",229,192)),1):
    track={1:"M_STALKS.wav",2:"M_E1M3.wav",9:"M_DEAD.wav"}.get(m,"M_E2M2.wav")
    route="assigned" if m in (1,2,3,9) else "test-only"
    pre=60000 if m==6 else 70000
    if m==6:
        decision="result=pre-reject guard=1 wav=0 allocated=0 pre=60000 preLargest=30000 file=0 decode=0 post=0 postLargest=0 reader=0 fence=0 reads=0 musicNon128=0 non128=0 mixed=0 consumed=0"
    elif m==8:
        decision="result=post-reject guard=2 wav=1 allocated=1 pre=70000 preLargest=40000 file=65000 decode=62000 post=45600 postLargest=23000 reader=0 fence=0 reads=0 musicNon128=0 non128=0 mixed=0 consumed=0"
    else:
        decision="result=playing guard=3 wav=1 allocated=1 pre=70000 preLargest=40000 file=68000 decode=65000 post=48600 postLargest=23000 reader=80000 fence=79000 reads=50 musicNon128=40000 non128=40000 mixed=1 consumed=1"
    mem += [f"CASE BEGIN run=1 suite=audio_memory id={i} mode=live-gameplay heapBefore=208856",
        f"ENTRY-STATUS map={m} ready=1 active=0 stage=before-entry",
        f"LIVE-SPAWN map={m} tile={tile} angle={angle} arenaFNV={fnv} source=header entry=real checkpoint=none",
        f"AUDIO-MEMORY BEGIN map={m} track={track} route={route} heap={pre} checkpoint=none",
        f"AUDIO-MEMORY MEASURE map={m} track={track} {decision} pending=0 drop=0 gap=0 overflow=0 discarded=0 underruns=0 recoveries=0 immutable=1",
        f"AUDIO-MEMORY OWNER map={m} idle=1 before={pre} after={pre} pending=0 discardDelta=0",
        f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        f"LIVE-OWNER map={m} idle=1 root=retained",
        f"CLEAN suite=audio_memory id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=audio_memory id={i} result=PASS reason=0 ms=100"]
mem += ["RUN PASS run=1 pass=11 fail=0 skip=0 expected=11 unsafe=0 heapMin=45000 largestMin=23000 stackMin=5900"]
assert parse(capture(mem),sha,"inverted",min_full=0,required=("audio_memory",),first_suite="audio_memory")["cases"]==11
for old,new in (("result=post-reject","result=playing"),("result=pre-reject","result=playing"),("wav=1","wav=0"),("reads=50","reads=0"),("post=48600","post=46079"),("decode=65000","decode=69000"),("file=68000","file=71000"),("reader=80000","reader=78999"),("route=test-only","route=assigned"),("discardDelta=0","discardDelta=1"),("immutable=1","immutable=0")):
    rejects(capture(mem).replace(old,new,1),min_full=0)
for prefix in ("AUDIO-MEMORY BEGIN ","AUDIO-MEMORY MEASURE ","AUDIO-MEMORY OWNER "):
    rejects(capture([l for l in mem if not l.startswith(prefix)]),min_full=0)
print("CYD report AUDIO-MEMORY: 11 real-spawn fixtures, refusal classification and playback witnesses")

# P1-R: both exact production-owner fixtures and real session handback.
mission_case=[l.replace("lcd_owners","mission_stats") for l in owner_case]
idx=next(i for i,l in enumerate(mission_case) if l.startswith("LCD-OWNER-BEGIN "))
mission_case[idx:idx+3]=[
    "MISSION-RESOURCE PASS accepted=8 refused=4 rollbackCount=6 restored=1",
    "MISSION-DYNAMIC PASS spawned=12 picked=11 slots=8 legacyUnknown=1 restored=1",
    "MISSION-FINAL PASS map=9 player=exact drops=exact immutable=1 queue=empty checkpoint=none"]
assert parse(capture(mission_case),sha,"inverted",min_full=0,required=("mission_stats",))["cases"]==1
for old,new in (("accepted=8","accepted=7"),("rollbackCount=6","rollbackCount=8"),("picked=11","picked=8"),("legacyUnknown=1","legacyUnknown=0"),("restored=1","restored=0"),("drops=exact","drops=changed"),("checkpoint=none","checkpoint=user")):
    rejects(capture(mission_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-RESOURCE ","MISSION-DYNAMIC ","MISSION-FINAL ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in mission_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects incomplete mission stats evidence")

# P2a real transport witness sequence, including negative validation.
storage_case=[l.replace("mission_stats","mission_storage") for l in mission_case]
idx=next(i for i,l in enumerate(storage_case) if l.startswith("MISSION-RESOURCE "))
storage_case[idx:idx+3]=[
    "MISSION-V12 PASS bytes=5604 picked=1 code=2 restore=exact atomic=1",
    "MISSION-REJECT PASS v11Padding=1 crc=1",
    "MISSION-V11 PASS bytes=5604 history=unknown restore=exact source=generated",
    "MISSION-UPGRADE PASS version=12 bytes=5604 history=unknown restore=exact",
    "MISSION-STORAGE PASS map=9 slot=10 namespace=CYDTEST player=exact drops=exact immutable=1 queue=empty removed=1 userIO=0 load=section-only"]
assert parse(capture(storage_case),sha,"inverted",min_full=0,required=("mission_storage",))["cases"]==1
for old,new in (("code=2","code=1"),("v11Padding=1","v11Padding=0"),("crc=1","crc=0"),("history=unknown","history=known"),("removed=1","removed=0"),("userIO=0","userIO=1"),("load=section-only","load=full")):
    rejects(capture(storage_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-V12 ","MISSION-REJECT ","MISSION-V11 ","MISSION-UPGRADE ","MISSION-STORAGE ","LIVE-OWNER "):
    rejects(capture([l for l in storage_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects incomplete mission storage evidence")

# P2a-R1: a first cold acquisition can use the unchanged shared guard,
# but a subsequent mission-storage case on the same boot must be exact.
run_start=next(i for i,l in enumerate(storage_case) if l.startswith("RUN BEGIN "))
storage_second=[l.replace("run=1 ","run=2 ") for l in storage_case[run_start:]]
assert parse(capture(storage_case+storage_second),sha,"inverted",min_full=0,required=("mission_storage",))["cases"]==2
for i,l in enumerate(storage_second):
    if l.startswith("CLEAN "):
        import re
        before=int(re.search(r"heapBefore=(\d+)",l).group(1))
        storage_second[i]=re.sub(r"heapAfter=\d+",f"heapAfter={before-4}",l)
        break
else:
    raise AssertionError("missing storage cleanup")
rejects(capture(storage_case+storage_second),min_full=0)
print("CYD mission storage repeated heap handback must be exact")

# P2b: exact dirty -> saved -> resumed owner witnesses.
reload_case=[l.replace("mission_stats","mission_reload") for l in mission_case]
idx=next(i for i,l in enumerate(reload_case) if l.startswith("MISSION-RESOURCE "))
reload_case[idx:idx+3]=[
    "MISSION-RELOAD-SAVE PASS version=12 bytes=5604 slot=10 picked=1 dirtyPicked=2 savedSerial=1 dirtySerial=2 creditDelta=9 namespace=CYDTEST",
    "MISSION-RELOAD-LOAD PASS version=12 picked=1 player=exact drops=exact resume=pending removed=1 userIO=0",
    "MISSION-RELOAD-ACTIVE PASS map=9 session=1 loading=0 picked=1 bsp=0 player=exact drops=exact pose=exact immutable=1 queue=empty freshFrame=skipped sound=off"]
reload_case=[l+" soundRestored=1" if l.startswith("LIVE-OWNER ") else l for l in reload_case]
assert parse(capture(reload_case),sha,"inverted",min_full=0,required=("mission_reload",))["cases"]==1
for old,new in (("dirtyPicked=2","dirtyPicked=1"),("savedSerial=1","savedSerial=2"),("dirtySerial=2","dirtySerial=1"),("creditDelta=9","creditDelta=0"),("resume=pending","resume=active"),("removed=1","removed=0"),("userIO=0","userIO=1"),("loading=0","loading=1"),("pose=exact","pose=changed"),("bsp=0","bsp=1"),("freshFrame=skipped","freshFrame=presented"),("sound=off","sound=on"),("soundRestored=1","soundRestored=0")):
    rejects(capture(reload_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-RELOAD-SAVE ","MISSION-RELOAD-LOAD ","MISSION-RELOAD-ACTIVE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in reload_case if not l.startswith(prefix)]),min_full=0)
run_start=next(i for i,l in enumerate(reload_case) if l.startswith("RUN BEGIN "))
reload_second=[l.replace("run=1 ","run=2 ") for l in reload_case[run_start:]]
assert parse(capture(reload_case+reload_second),sha,"inverted",min_full=0,required=("mission_reload",))["cases"]==2
for i,l in enumerate(reload_second):
    if l.startswith("CLEAN "):
        import re
        before=int(re.search(r"heapBefore=(\d+)",l).group(1))
        reload_second[i]=re.sub(r"heapAfter=\d+",f"heapAfter={before-4}",l)
        break
rejects(capture(reload_case+reload_second),min_full=0)
print("CYD report rejects incomplete mission reload and repeat heap loss")

# P2c: two cases in the same suite, second is generated V11, never known zero.
start=next(i for i,l in enumerate(reload_case) if l.startswith("CASE BEGIN "))
end=next(i for i,l in enumerate(reload_case) if l.startswith("RUN PASS "))
v11=[]
for l in reload_case[start:end]:
    l=l.replace("id=1 ","id=2 ")
    if l.startswith("MISSION-RELOAD-"):
        l=l.replace("version=12","version=11").replace("picked=1","picked=unknown")
        if l.startswith("MISSION-RELOAD-SAVE "): l+=" source=generated"
    v11.append(l)
dual=[l.replace("suite=mission_reload cases=1","suite=mission_reload cases=2").replace("expected=1 schema=2","expected=2 schema=2") for l in reload_case[:end]]+v11+[reload_case[end].replace("pass=1 ","pass=2 ").replace("expected=1 ","expected=2 ")]
assert parse(capture(dual),sha,"inverted",min_full=0,required=("mission_reload",))["cases"]==2
for old,new in (("picked=unknown","picked=0"),("picked=unknown","picked=1"),("version=11","version=12"),("source=generated","source=historical")):
    rejects(capture(dual).replace(old,new,1),min_full=0)
print("CYD report rejects invented V11 pickup history")

# P2d1: seed visible credits only; three real moves, no double count.
pickup_case=[l.replace("mission_stats","mission_pickup") for l in mission_case]
pickup_case=[l.replace("source=header","source=fixture-pair").replace("tile=943","tile=910")+" pairTile=911" if l.startswith("LIVE-SPAWN ") else l+" soundRestored=1" if l.startswith("LIVE-OWNER ") else l for l in pickup_case]
idx=next(i for i,l in enumerate(pickup_case) if l.startswith("MISSION-RESOURCE "))
pickup_case[idx:idx+3]=[
    "MISSION-PICKUP-SEED PASS map=9 tile=911 serial=1 picked=0 credits=5 source=synthetic-drop seq=1",
    *[f"MISSION-PICKUP-MOVE PASS map=9 step={i} seq={i} tile={910 if i==2 else 911} picked=1 bsp=0 creditDelta=5 serial=1 taken=1 immutable=1 queue=empty script=exact sound=off" for i in (1,2,3)]]
assert parse(capture(pickup_case),sha,"inverted",min_full=0,required=("mission_pickup",))["cases"]==1
for old,new in (("picked=1","picked=5"),("creditDelta=5","creditDelta=10"),("step=3","step=2"),("tile=910","tile=911"),("taken=1","taken=0"),("seq=3","seq=4"),("pairTile=911","pairTile=912"),("script=exact","script=changed"),("soundRestored=1","soundRestored=0")):
    rejects(capture(pickup_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-PICKUP-SEED ","MISSION-PICKUP-MOVE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in pickup_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects missing live pickup or repeated count")

# P2d2: actual crate transformed by combat, then counted as one BSP pickup.
crate_case=[l.replace("mission_pickup","mission_crate") for l in pickup_case]
crate_case=[l.replace("source=fixture-pair","source=fixture-crate").replace("angle=64","angle=0")+" crateSprite=7" if l.startswith("LIVE-SPAWN ") else l+" rngRestored=1" if l.startswith("LIVE-OWNER ") else l for l in crate_case]
idx=next(i for i,l in enumerate(crate_case) if l.startswith("MISSION-PICKUP-SEED "))
crate_case[idx:idx+4]=[
    "MISSION-CRATE-ARM PASS map=9 sprite=7 tile=911 seq=1 source=bsp rng=fixture-no-refill weapon=2 bsp=0 dynamic=0",
    "MISSION-CRATE-HIT PASS map=9 sprite=7 seq=1 tile=910 def=96 transformed=1 bsp=0 dynamic=0 ammoDelta=1 creditDelta=0 rngBytes=3 immutable=1 script=exact",
    *[f"MISSION-CRATE-MOVE PASS map=9 sprite=7 step={i} seq={i+1} tile={910 if i==2 else 911} bsp=1 dynamic=0 creditDelta=5 ammoDelta=1 consumed=1 rngBytes=3 immutable=1 script=exact queue=empty" for i in (1,2,3)]]
assert parse(capture(crate_case),sha,"inverted",min_full=0,required=("mission_crate",))["cases"]==1
for old,new in (("transformed=1","transformed=0"),("def=96","def=95"),("bsp=1","bsp=0"),("dynamic=0","dynamic=1"),("rngBytes=3","rngBytes=4"),("rngRestored=1","rngRestored=0"),("creditDelta=5","creditDelta=10"),("sprite=7","sprite=8")):
    rejects(capture(crate_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-CRATE-ARM ","MISSION-CRATE-HIT ","MISSION-CRATE-MOVE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in crate_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects crate provenance/count and RNG restoration errors")

# P3a: ordinary real combat evidence must include an actual lethal transition.
monster_case=[l.replace("mission_stats","mission_monster") for l in mission_case]
monster_case=[l.replace("map=9 tile=943 angle=64 arenaFNV=bc432a0f source=header","map=1 tile=646 angle=0 arenaFNV=c3882516 source=fixture-monster")+" pairTile=647 monsterSprite=179" if l.startswith("LIVE-SPAWN ") else l.replace("map=9","map=1")+" soundRestored=1 rngRestored=1" if l.startswith("LIVE-OWNER ") else l.replace("map=9","map=1") if l.startswith("LIVE-RECLAIM ") else l for l in monster_case]
idx=next(i for i,l in enumerate(monster_case) if l.startswith("MISSION-RESOURCE "))
monster_case[idx:idx+3]=[
    "MISSION-SECRET PASS map=1 total=3 line=10 ordinary=11 initial=0 ordinaryOnly=0 opened=1 duplicate=1 closed=0 reopened=1 all=3 markAll=1 suppressed=1 rollback=exact locked=exact player=exact script=exact topology=exact immutable=1 source=line-fixture",
    "MISSION-MONSTER-VISIBILITY PASS map=1 sprite=179 total=30 dead=0 hidden=1 alive=1 linked=0 source=topology-fixture rollback=exact records=exact player=exact script=exact immutable=1",
    "MISSION-MONSTER-ARM PASS map=1 sprite=179 tile=647 seq=1 hp=9 total=30 dead=0 ammo=8 source=bsp rng=fixture-no-refill",
    "MISSION-MONSTER-HIT PASS map=1 sprite=179 seq=1 shot=1 hpBefore=9 hpAfter=0 dead=1 total=30 ammo=7 rngBytes=7 immutable=1 script=exact",
    "MISSION-MONSTER-FINAL PASS map=1 sprite=179 shots=1 total=30 dead=1 repeat=exact immutable=1 script=exact queue=empty visual=hidden alive=0 linked=0",
    "MISSION-SECRET-COMMAND PASS map=1 line=39 event=5 command=12 opcode=15 before=0 after=1 found=1 total=6 source=bsp-command-base player=exact script=exact locks=exact immutable=1 fnv=12345678",
    "MISSION-MONSTER-SAVE PASS map=1 version=12 bytes=5604 slot=10 dirtyCredits=7 namespace=CYDTEST secretLine=39 savedSecrets=1 dirtySecrets=0",
    "MISSION-MONSTER-LOAD PASS map=1 version=12 player=exact resume=pending removed=1 userIO=0 secretLine=39 open=1",
    "MISSION-MONSTER-RESUME PASS map=1 sprite=179 total=30 dead=1 records=exact player=exact pose=exact script=exact immutable=1 repeat=exact queue=empty freshFrame=skipped sound=off visual=corpse alive=0 linked=0 secrets=1 secretTotal=6 lines=exact secretLine=39 lineFNV=12345678"]
assert parse(capture(monster_case),sha,"inverted",min_full=0,required=("mission_monster",))["cases"]==1
for old,new in (("hpAfter=0","hpAfter=1"),("total=30","total=29"),("ammo=7","ammo=8"),("dead=1","dead=0"),("repeat=exact","repeat=changed"),("rngRestored=1","rngRestored=0")):
    rejects(capture(monster_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-SECRET ","MISSION-SECRET-COMMAND ","MISSION-MONSTER-VISIBILITY ","MISSION-MONSTER-ARM ","MISSION-MONSTER-HIT ","MISSION-MONSTER-FINAL ","MISSION-MONSTER-SAVE ","MISSION-MONSTER-LOAD ","MISSION-MONSTER-RESUME ","LIVE-OWNER "):
    rejects(capture([l for l in monster_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects invented or incomplete monster kill witnesses")

for old,new in (("records=exact","records=changed"),("dirtyCredits=7","dirtyCredits=0"),("freshFrame=skipped","freshFrame=present"),("removed=1","removed=0"),("userIO=0","userIO=1")):
    rejects(capture(monster_case).replace(old,new,1),min_full=0)
print("CYD report rejects incomplete real monster checkpoint witnesses")

for old,new in (("hidden=1 alive=1","hidden=1 alive=0"),("source=topology-fixture","source=real-script"),("rollback=exact records=exact","rollback=changed records=exact"),("visual=hidden alive=0 linked=0","visual=hidden alive=1 linked=0"),("visual=corpse alive=0","visual=hidden alive=0")):
    rejects(capture(monster_case).replace(old,new,1),min_full=0)
print("CYD report rejects conflated visibility and death evidence")

for old,new in (("ordinaryOnly=0","ordinaryOnly=1"),("duplicate=1","duplicate=2"),("closed=0","closed=1"),("all=3 markAll=1","all=2 markAll=1"),("suppressed=1","suppressed=0"),("locked=exact","locked=changed"),("line=10 ordinary=11","line=10 ordinary=10")):
    rejects(capture(monster_case).replace(old,new,1),min_full=0)
print("CYD report rejects incorrect current-open secret semantics")

for old,new in (("opcode=15","opcode=16"),("dirtySecrets=0","dirtySecrets=1"),("savedSecrets=1","savedSecrets=0"),("secretLine=39 open=1","secretLine=39 open=0"),("lines=exact","lines=changed"),("lineFNV=12345678","lineFNV=87654321"),("secretLine=39","secretLine=40")):
    rejects(capture(monster_case).replace(old,new,1),min_full=0)
print("CYD report rejects inconsistent secret command/checkpoint evidence")

# P4c: separate real SELECT route, not a fixture changing OPEN bits.
secret_case=[l.replace("mission_stats","mission_secret") for l in mission_case]
secret_case=[l.replace("map=9 tile=943 angle=64 arenaFNV=bc432a0f source=header","map=1 tile=231 angle=192 arenaFNV=c3882516 source=fixture-secret")+" pairTile=263 event=10 doors=2 secrets=2" if l.startswith("LIVE-SPAWN ") else l.replace("map=9","map=1")+" soundRestored=1" if l.startswith("LIVE-OWNER ") else l.replace("map=9","map=1") if l.startswith("LIVE-RECLAIM ") else l for l in secret_case]
idx=next(i for i,l in enumerate(secret_case) if l.startswith("MISSION-RESOURCE "))
secret_case[idx:idx+3]=[
    "MISSION-SECRET-LIVE-ARM PASS map=1 event=10 tile=263 doors=2 secrets=2 total=6 initial=0 seq=1 source=filtered-bsp-select",
    "MISSION-SECRET-LIVE PASS map=1 event=10 tile=263 doors=2 found=2 total=6 seq=1 xpDelta=5 lines=exact script=expected locks=exact pose=exact ammo=exact repeat=exact queue=empty animation=settled immutable=1 fnv=12345678"]
assert parse(capture(secret_case),sha,"inverted",min_full=0,required=("mission_secret",))["cases"]==1
for old,new in (("xpDelta=5","xpDelta=10"),("found=2","found=1"),("script=expected","script=changed"),("animation=settled","animation=pending"),("soundRestored=1","soundRestored=0"),("source=filtered-bsp-select","source=fixture")):
    rejects(capture(secret_case).replace(old,new,1),min_full=0)
for prefix in ("MISSION-SECRET-LIVE-ARM ","MISSION-SECRET-LIVE ","LIVE-RECLAIM ","LIVE-OWNER "):
    rejects(capture([l for l in secret_case if not l.startswith(prefix)]),min_full=0)
print("CYD report rejects incomplete live secret SELECT evidence")

# PICKUP BLINK: each edge must have both composition and transport evidence.
blink=lines[:3]+["REGISTRY index=2 suite=pickup_blink cases=5 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=5 schema=2"]
for i in range(1,6):
    blink += [f"CASE BEGIN run=1 suite=pickup_blink id={i} mode=live-gameplay heapBefore=208856",
        "ENTRY-STATUS map=9 ready=1 active=0 stage=before-entry",
        ("LIVE-SPAWN map=9 tile=910 angle=64 arenaFNV=bc432a0f source=fixture-pair entry=real checkpoint=none pairTile=911" if i==5 else "LIVE-SPAWN map=9 tile=943 angle=64 arenaFNV=bc432a0f source=header entry=real checkpoint=none")]
    if i==5:
        blink.append("PICKUP-BLINK REAL PASS case=5 tile=911 seq=1 logical=120 picked=1 creditDelta=5 serial=1 taken=1 source=synthetic-drop script=exact")
    if i==3:
        blink.append("PICKUP-BLINK DELAY PASS case=3 phase=0 acks=0 lcd=1 wait=500 suppressed=1")
    seq=[(0,0),(0,1),(1,0),(1,1)]+[(2,q) for q in range(6)] if i==2 else [(0,q) for q in range(6)]
    at=1000
    lcd=1
    for k,(item,q) in enumerate(seq):
        dt=0 if k==0 else 500 if i==3 else 105 if q&1 else 60
        at+=dt
        lcd+=1
        blink.append(f"PICKUP-BLINK EDGE PASS case={i} item={item} logical={120 if i==5 else [81,83,85][item]} phase={q} lit={1-(q&1)} at={at} dt={dt} mask={(1<<(q+1))-1} acks={q+1+int(i==4 and k>0)} lcd={lcd} pending={2-item if i==2 else 0} pixels=exact")
        if i==4 and k==0:
            at+=600
            lcd+=1
            blink.append(f"PICKUP-BLINK MODAL PASS case=4 phase=0 mask=1 acks=2 lcd={lcd} at={at} dt=600 hidden=500 pixels=exact")
    blink += [f"PICKUP-BLINK DONE PASS case={i} edges={len(seq)} lcd={lcd+1} player=exact turns=exact rng=exact immutable=1 fifo=empty restored=1 source={'real-pickup' if i==5 else 'visual-fixture'} checkpoint=none",
        "LIVE-RECLAIM map=9 weaponIdle=1 fontIdle=1 heapBefore=201832 afterWeapon=204492 afterFont=208856",
        "LIVE-OWNER map=9 idle=1 root=retained soundRestored=1",
        f"CLEAN suite=pickup_blink id={i} heapBefore=208856 heapAfter=208856 memory=1 stackHWM=5900",
        f"CASE run=1 suite=pickup_blink id={i} result=PASS reason=0 ms=4000"]
blink.append("RUN PASS run=1 pass=5 fail=0 skip=0 expected=5 unsafe=0 heapMin=47528 largestMin=36852 stackMin=1728")
assert parse(capture(blink),sha,"inverted",min_full=0,required=("pickup_blink",),first_suite="pickup_blink")["cases"]==5
for prefix in ("PICKUP-BLINK EDGE ","PICKUP-BLINK DELAY ","PICKUP-BLINK MODAL ","PICKUP-BLINK REAL ","PICKUP-BLINK DONE ","LIVE-RECLAIM ","LIVE-OWNER "):
    idx=next(j for j,l in enumerate(blink) if l.startswith(prefix))
    rejects(capture(blink[:idx]+blink[idx+1:]),min_full=0)
for old,new in (("mask=1 acks=1","mask=1 acks=0"),("lcd=2 pending=0","lcd=1 pending=0"),("logical=81 phase=0","logical=83 phase=0"),("wait=500 suppressed=1","wait=499 suppressed=1"),("hidden=500","hidden=499"),("pixels=exact","pixels=bad"),("restored=1 source=visual-fixture","restored=0 source=visual-fixture"),("rng=exact","rng=changed"),("picked=1 creditDelta=5","picked=0 creditDelta=5"),("soundRestored=1","soundRestored=0"),("result=PASS reason=0","result=SKIP reason=5")):
    rejects(capture(blink).replace(old,new,1),min_full=0)
rejects(capture(blink[:-1]),min_full=0)
print("CYD report rejects missing, skipped or unacknowledged pickup edges")
