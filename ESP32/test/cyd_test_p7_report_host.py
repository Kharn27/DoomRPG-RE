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
