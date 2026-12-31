#!/usr/bin/env python3
"""Actual PDM route schema and opt-in exact P7 registry acceptance."""
from pathlib import Path
import json
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from cyd_test_report import parse,manifest_registry

sha="a"*40
root=Path(__file__).resolve().parents[1]
manifest=json.loads((root/"test/cyd_test_p7_baseline.json").read_text())
expected=manifest_registry(manifest)
assert len(expected)==32 and sum(v[0] for _,v in expected)==122
reg=[f"REGISTRY index={j} suite={name} cases={n} mode={mode} timeoutMs={ms}"
     for j,(name,(n,mode,ms)) in enumerate(expected)]
selection=next(j for j,(name,_) in enumerate(expected) if name=="audio_native")
header=[f"BOOT sha={sha} profile=inverted ready=1 saves=untouched gameplay=NOT_STARTED"]+reg
routes=[(9,943,64,"bc432a0f","M_DEAD.wav",5822598,75),
        (1,904,64,"c3882516","M_STALKS.wav",6455296,100),
        (3,93,128,"e1cc1826","M_E2M2.wav",3403776,100),
        (2,477,192,"82d2ee25","M_E1M3.wav",6060288,100)]
def campaign(retained,run=1):
    lines=[f"RUN BEGIN run={run} sha={sha} profile=inverted mode=live-gameplay selection={selection} expected=4 schema=2"]
    for i,(m,t,a,fnv,path,frames,vol) in enumerate(routes,1):
        loss=retained if i==1 else 0
        lines += [f"CASE BEGIN run={run} suite=audio_native id={i} mode=live-gameplay heapBefore=113000",
            f"ENTRY-STATUS map={m} ready=1 active=0 stage=before-entry",
            f"LIVE-SPAWN map={m} tile={t} angle={a} arenaFNV={fnv} source=header entry=real checkpoint=none"]
        def playback(before,after):
            return [f"PDM-ROUTE BEGIN PASS case={i} map={m} path=/doomrpg/music/pcm/{path} sourceFrames={frames} heapBefore={before} heapPlay=50000",
              f"PDM-ROUTE STREAM PASS case={i} map={m} frames=440000 tx=917 overflow=0 dmaErrors=0 shortWrites=0 sdWaitMiss=0 maxGapUs=65000 stackHwm=1024 rawPeak=99 musicPeak=88 mixed=1 rejected=0 volume={vol} heapBefore={before} heapAfter={after} immutable=1 player=exact listenMs=20000"]
        lines += playback(73000,73000-loss)
        if loss:
            lines += [f"PDM-ROUTE COLD retained={loss} recheck=required"]+playback(73000-loss,73000-loss)+[f"PDM-ROUTE COLD REPLAY PASS baseline={73000-loss} after={73000-loss}"]
        lines += [f"LIVE-RECLAIM map={m} weaponIdle=1 fontIdle=1 heapBefore=70000 afterWeapon=71000 afterFont=72000",
            f"PDM-ROUTE CLEAN case={i} audioIdle=1 worldIdle=1 memory=1 rootBefore=112800 rootAfter={112800-loss} retained={loss}",
            f"CLEAN suite=audio_native id={i} heapBefore=113000 heapAfter={113000-loss} memory=1 stackHWM=2716",
            f"CASE run={run} suite=audio_native id={i} result=PASS reason=0 ms=47000"]
    lines += [f"RUN PASS run={run} pass=4 fail=0 skip=0 expected=4 unsafe=0 heapMin=50000 largestMin=30000 stackMin=2716"]
    return lines
def capture(lines):
    return "\n".join("[CYDTEST] "+l for l in lines)
def check(lines):
    return parse(capture(lines),sha,"inverted",min_full=0,manifest=manifest)
def reject(lines):
    try:
        check(lines)
    except ValueError:
        return
    raise AssertionError("accepted corrupt PDM route or registry")
for loss in (0,28,472,476,480):
    assert check(header+campaign(loss)+campaign(0,2))["cases"]==8
base=header+campaign(480)
for prefix in ("ENTRY-STATUS ","LIVE-SPAWN ","PDM-ROUTE BEGIN ","PDM-ROUTE STREAM ","PDM-ROUTE COLD ","PDM-ROUTE COLD REPLAY ","LIVE-RECLAIM ","PDM-ROUTE CLEAN "):
    j=next(j for j,l in enumerate(base) if l.startswith(prefix))
    reject(base[:j]+base[j+1:])
for old,new in (("sourceFrames=5822598","sourceFrames=5822597"),("maxGapUs=65000","maxGapUs=65307"),
                ("stackHwm=1024","stackHwm=1023"),("volume=75","volume=100"),("mixed=1","mixed=0"),
                ("immutable=1","immutable=0"),("tx=917","tx=1"),("listenMs=20000","listenMs=19999"),
                ("audioIdle=1","audioIdle=0"),("rootAfter=112320","rootAfter=112319"),
                ("baseline=72520","baseline=72521"),("timeoutMs=30000","timeoutMs=29999"),
                ("suite=inventory_ui cases=6","suite=inventory_ui cases=5")):
    log=capture(base)
    assert old in log
    reject([l.replace(old,new) for l in base])
reject(header+campaign(480)+campaign(480,2))
reject(header+campaign(29))
# Truncated registry, even for an isolated selection that still exists.
reject(header[:-1]+campaign(0))
print("P7 PDM route and strict 32-suite/122-case registry: cold/no-cold, repeat and negative witnesses PASS")

# Credits already has physical witnesses and a handler; ensure its dispatch
# cannot silently discard the witnesses before the handler.
credits_selection=next(j for j,(name,_) in enumerate(expected) if name=="credits_scroll")
credits=header+[f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection={credits_selection} expected=2 schema=2"]
for i,witness in enumerate(("CREDITS-SCROLL PASS case=1 header=1 negative=14",
                           "CREDITS-SCROLL PASS case=2 holds=4 transitions=3 wrap=1 delayedPresent=1"),1):
    credits += [f"CASE BEGIN run=1 suite=credits_scroll id={i} mode=runtime-only heapBefore=113000",
                witness,
                f"CLEAN suite=credits_scroll id={i} heapBefore=113000 heapAfter=113000 memory=1 stackHWM=2716",
                f"CASE run=1 suite=credits_scroll id={i} result=PASS reason=0 ms=100"]
credits += ["RUN PASS run=1 pass=2 fail=0 skip=0 expected=2 unsafe=0 heapMin=110000 largestMin=80000 stackMin=2716"]
assert check(credits)["cases"]==2
for i in (1,2):
    reject([l for l in credits if not l.startswith(f"CREDITS-SCROLL PASS case={i} ")])
reject([l.replace("negative=14","negative=13") for l in credits])
reject([l.replace("delayedPresent=1","delayedPresent=0") for l in credits])
print("P7 credits dispatch: both existing witnesses required")

# UI qualification: no generic CASE PASS can substitute for the suite witness.
def ui_campaign(name, witnesses):
    j=next(j for j,(n,_) in enumerate(expected) if n==name)
    n=len(witnesses)
    lines=header+[f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection={j} expected={n} schema=2"]
    for i, records in enumerate(witnesses,1):
        lines += [f"CASE BEGIN run=1 suite={name} id={i} mode=runtime-only heapBefore=113000", *records,
                  f"CLEAN suite={name} id={i} heapBefore=113000 heapAfter=113000 memory=1 stackHWM=2716",
                  f"CASE run=1 suite={name} id={i} result=PASS reason=0 ms=100"]
    return lines+[f"RUN PASS run=1 pass={n} fail=0 skip=0 expected={n} unsafe=0 heapMin=110000 largestMin=80000 stackMin=2716"]

for name,tag,n in (("arsenal_ui","ARSENAL-UI",4),("inventory_ui","INVENTORY-UI",6),("level_up_ui","LEVEL-UP-UI",3)):
    log=ui_campaign(name,[[f"{tag} PASS case={i}"] for i in range(1,n+1)])
    assert check(log)["cases"]==n
    j=next(j for j,l in enumerate(log) if l.startswith(tag))
    reject(log[:j]+log[j+1:])
    reject(log[:j]+[log[j],log[j]]+log[j+1:])
    reject(log[:j]+[log[j].replace("case=1","case=2")]+log[j+1:])
    reject(log[:j]+["LEVEL-UP-UI PASS case=1" if name!="level_up_ui" else "ARSENAL-UI PASS case=1"]+log[j+1:])
    assert parse(capture([l for l in log if not l.startswith(tag)]),sha,"inverted",min_full=0)["cases"]==n

load=[]
# Independently pinned geometry: focus 0,1,2 pulse bands 6,6,7;
# region masks derived from source rows 58..102,104..148,150..194.
for i,(page,mode,focus) in enumerate([(1,"LOAD",0),(2,"LOAD",1),(3,"LOAD",2),(4,"LOAD",0),(1,"SAVE",1),(2,"SAVE",2),(3,"SAVE",0),(4,"SAVE",0),(5,"LOAD",2),(6,"LOAD",0),(7,"LOAD",0),(5,"SAVE",2),(6,"SAVE",0),(7,"SAVE",0)],1):
    row_masks=(0x00001f80,0x0007e000,0x01fc0000)
    row=row_masks[focus]
    nxt=row_masks[(focus+1)%3] if page!=4 else row
    masks=(row|0x00300000,row|nxt|(0x003fff00 if nxt!=row else 0x00300000))
    records=[]
    for pulse,bright,cap in ((0,1,2960),(0,1,640),(1,1,2960),(1,0,2960)):
        records.append(f"LOADUI-RGB PASS page={page} mode={mode} pulse={pulse} bright={bright} bands={row.bit_count() if pulse else 30} fastReads={100 if cap==640 else 20} rowReads=100 capacity={cap} fastSource=ROM referenceSource=SD userIO=0")
    for mask in masks:
        records.append(f"LOADUI-REGION PASS page={page} mode={mode} mask={mask:08x} bands={mask.bit_count()} skipped={30-mask.bit_count()} fastSource=ROM referenceSource=SD userIO=0")
    records.append("LOADUI-LEASE PASS reads=3 open=0 userIO=0")
    load.append(records)
log=ui_campaign("load_ui_rgb",load[:8])
assert check(log)["cases"]==8
for j,l in enumerate(log):
    if l.startswith("LOADUI-"):
        reject(log[:j]+log[j+1:])
        reject(log[:j]+[l,l]+log[j+1:])
for old,new in (("capacity=2960","capacity=2961"),("fastSource=ROM","fastSource=SD"),("userIO=0","userIO=1"),("reads=3","reads=2"),("mask=00301f80","mask=00301f81"),("bright=0","bright=1")):
    assert old in capture(log)
    reject([l.replace(old,new) for l in log])
# Current 20-slot layout extends the same suite IDs, with a two-row last page.
import copy
expanded=copy.deepcopy(manifest)
for item in expanded["suites"]:
    if item["name"]=="load_ui_rgb":item.update(cases=14,case_ids=list(range(1,15)))
    if item["name"]=="save_isolation":item.update(cases=20,case_ids=list(range(1,21)))
expanded["registered_cases"]+=16
current=[l.replace("suite=load_ui_rgb cases=8 ","suite=load_ui_rgb cases=14 ")
          .replace("suite=save_isolation cases=10 ","suite=save_isolation cases=20 ")
         for l in ui_campaign("load_ui_rgb",load)]
assert parse(capture(current),sha,"inverted",min_full=0,manifest=expanded)["cases"]==14
for original,wrong in (("page=7 mode=SAVE","page=8 mode=SAVE"),("page=7 mode=LOAD","page=6 mode=LOAD")):
    try:
        parse(capture([l.replace(original,wrong) for l in current]),sha,"inverted",min_full=0,manifest=expanded)
    except ValueError:
        pass
    else:
        raise AssertionError("accepted wrong expanded UI page")
print("P7 UI suite witnesses: 21 historical cases and 6 new RGB cases, exact order and negative mutations PASS")


# P7 strict MONSTER-REVEAL: source event 71, both activation samples,
# exact action sequence, before the final secret commit; no new SLA.
secret_selection=next(j for j,(name,_) in enumerate(expected) if name=="mission_secret")
def secret_campaign(run=1):
    return [
        f"RUN BEGIN run={run} sha={sha} profile=inverted mode=live-gameplay selection={secret_selection} expected=1 schema=2",
        f"CASE BEGIN run={run} suite=mission_secret id=1 mode=live-gameplay heapBefore=113000",
        "ENTRY-STATUS map=1 ready=1 active=0 stage=before-entry",
        "LIVE-SPAWN map=1 tile=656 angle=0 arenaFNV=c3882516 source=fixture-secret entry=real checkpoint=none pairTile=657 event=71 doors=2 secrets=2",
        "MISSION-SECRET-LIVE-ARM PASS map=1 event=71 tile=657 doors=2 secrets=2 total=6 initial=0 seq=1 source=filtered-bsp-select",
        "MONSTER-REVEAL PASS event=71 seq=1 sound=OFF activate220Us=123 activate264Us=456 settledUs=789",
        "MISSION-SECRET-LIVE PASS map=1 event=71 tile=657 doors=2 found=2 total=6 seq=1 xpDelta=5 lines=exact script=expected locks=exact pose=exact ammo=exact repeat=exact queue=empty animation=settled immutable=1 fnv=12345678",
        "LIVE-RECLAIM map=1 weaponIdle=1 fontIdle=1 heapBefore=70000 afterWeapon=71000 afterFont=72000",
        "LIVE-OWNER map=1 idle=1 root=retained soundRestored=1",
        "CLEAN suite=mission_secret id=1 heapBefore=113000 heapAfter=113000 memory=1 stackHWM=2716",
        f"CASE run={run} suite=mission_secret id=1 result=PASS reason=0 ms=100",
        f"RUN PASS run={run} pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=50000 largestMin=30000 stackMin=2716"]
secret=header+secret_campaign()
j=next(j for j,l in enumerate(secret) if l.startswith("MONSTER-REVEAL "))
witness=secret[j]
missing=secret[:j]+secret[j+1:]
assert check(secret)["cases"]==1
assert check(secret+secret_campaign(2))["cases"]==2
assert parse(capture(missing),sha,"inverted",min_full=0)["cases"]==1
reject(missing)
reject(secret[:j]+[witness,witness]+secret[j+1:])
reject(secret[:j-1]+[witness,secret[j-1]]+secret[j+1:])
reject(secret[:j]+[secret[j+1],witness]+secret[j+2:])
reject(secret+[witness])
for old,new in (("PASS","FAIL"),("event=71","event=70"),("seq=1","seq=2"),("sound=OFF","sound=ON"),
                ("activate220Us=123","activate220Us=4294967295"),
                ("activate264Us=456","activate264Us=4294967295"),
                ("activate220Us=123","activate220Us=790"),
                ("activate264Us=456","activate264Us=790"),
                ("settledUs=789","settledUs=4294967296"),
                ("activate264Us=456","activate264Us=-1"),
                ("activate264Us=456",""),("sound=OFF","sound=OFF unknown=1")):
    reject(secret[:j]+[witness.replace(old,new,1)]+secret[j+1:])
# Independent sampling order: either monster may activate first; equal
# samples and zero elapsed are not prohibited by the firmware contract.
for timing in ("activate220Us=456 activate264Us=123 settledUs=789",
               "activate220Us=0 activate264Us=0 settledUs=0"):
    assert check(secret[:j]+[witness.split("activate220Us=")[0]+timing]+secret[j+1:])["cases"]==1
wrong_suite=header+campaign(0)
k=next(k for k,l in enumerate(wrong_suite) if l.startswith("PDM-ROUTE BEGIN "))
reject(wrong_suite[:k]+[witness]+wrong_suite[k:])
print("P7 strict monster reveal: required ordered paired activation, negative mutants and legacy compatibility PASS")
