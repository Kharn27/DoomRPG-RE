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
