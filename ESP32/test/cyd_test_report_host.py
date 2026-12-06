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

# Native audio: cold observation is not a pass; same-map exact recheck mandatory.
audio_lines=lines[:3]+["REGISTRY index=2 suite=audio_native cases=4 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=4 schema=2"]
for i in range(1,5):
    m=9 if i<=2 else 3
    mode=2 if i%2 else 1
    frames=4454100 if mode==2 else 3353363
    audio_lines.append(f"CASE BEGIN run=1 suite=audio_native id={i} mode=live-gameplay heapBefore=113000")
    if i==1:
        audio_lines.append("AUDIO-NATIVE-COLD map=9 mode=2 heapBefore=74188 heapAfter=73708 retained=480 idle=1 frames=440000 mixed=1 listenMs=20000 recheck=required")
    audio_lines += [
        f"AUDIO-NATIVE-BEGIN PASS map={m} mode={mode} sourceFrames={frames} heapBefore=73708 heapPlay=52388 largestBefore=55284 largestPlay=38900 volume=100 effectiveVolume=100 checkpoint=none",
        f"AUDIO-NATIVE-STREAM PASS map={m} mode={mode} frames=440000 nonMid=120000 produced=454000 queued=14000 bytes=280000 readUs=120000 produceUs=200000 refills=137 maxReadUs=3000 maxProduceUs=4000 underruns=0 recoveries=0 mixed=1 immutable=1 player=exact musicEnergy=300000000 musicMin=32 musicMax=236 effectiveVolume=100 musicPositive=10000000 musicNegative=5000000 listenMs=20000",
        f"AUDIO-NATIVE-CLEAN map={m} mode={mode} audioIdle=1 worldIdle=1 heapBefore=73708 heapAfter=73708 exact=1 coldRetained={480 if i==1 else 0}",
        f"CLEAN suite=audio_native id={i} heapBefore=113000 heapAfter=112520 memory=1 stackHWM=2716",
        f"CASE run=1 suite=audio_native id={i} result=PASS reason=0 ms=47000"]
audio_lines.append("RUN PASS run=1 pass=4 fail=0 skip=0 expected=4 unsafe=0 heapMin=52388 largestMin=38900 stackMin=2716")
audio_log=capture(audio_lines)
assert parse(audio_log,sha,"inverted",min_full=0,required=("audio_native",))["cases"]==4
for prefix in ("AUDIO-NATIVE-COLD ","AUDIO-NATIVE-BEGIN ","AUDIO-NATIVE-STREAM ","AUDIO-NATIVE-CLEAN "):
    rejects(capture([l for l in audio_lines if not l.startswith(prefix)]),min_full=0)
for old,new in (("retained=480","retained=481"),("recheck=required","recheck=none"),("coldRetained=480","coldRetained=0"),("underruns=0","underruns=1"),("effectiveVolume=100","effectiveVolume=75"),("musicEnergy=300000000","musicEnergy=0"),("listenMs=20000","listenMs=19999"),("frames=440000","frames=419999"),("musicPositive=10000000","musicPositive=1000000000"),("musicMin=32","musicMin=15"),("sourceFrames=4454100","sourceFrames=457383"),("sourceFrames=3353363","sourceFrames=3353362"),("heapBefore=73708 heapAfter=73708 exact=1","heapBefore=73708 heapAfter=73228 exact=1")):
    rejects(audio_log.replace(old,new,1),min_full=0)
for pcm_frames in (457384, 3403776, 6455296):
    assert parse(audio_log.replace("sourceFrames=4454100", f"sourceFrames={pcm_frames}"),sha,"inverted",min_full=0,required=("audio_native",))["cases"]==4
print("CYD report native audio cold/recheck witnesses PASS")

# Standalone PDM transport (not an acoustic quality oracle).
pdm_lines=lines[:3]+["REGISTRY index=2 suite=audio_pdm cases=1 mode=runtime-only timeoutMs=20000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=2 expected=1 schema=2",
    "CASE BEGIN run=1 suite=audio_pdm id=1 mode=runtime-only heapBefore=113000",
    "PDM-BEGIN PASS sourceFrames=4390302 rate=22050 gain=100 gpio=26 slots=2 dmaCount=4 dmaFrames=256 heapBefore=113000 heapOpen=108624 heapDriver=103000 dmaBefore=113000 dmaDriver=103000 largestDMA=75000 driver=legacy-idf44",
    "PDM-STREAM PASS submitted=264704 sourceBytes=529408 sourceFNV=abcdef01 txEvents=1035 txBytes=1059840 elapsedMs=12050 overflow=0 dmaErrors=0 nonzero=200000 min=-13000 max=12000 readUs=800000 prepareUs=250000 writeUs=11000000 maxReadUs=4000 maxWriteUs=12000 drain=5",
    "PDM-CLEAN idle=1 ok=1 heapBefore=113000 heapAfter=112980 dmaBefore=113000 dmaAfter=112980",
    "CLEAN suite=audio_pdm id=1 heapBefore=113000 heapAfter=112980 memory=1 stackHWM=2716",
    "CASE run=1 suite=audio_pdm id=1 result=PASS reason=0 ms=12200",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=103000 largestMin=75000 stackMin=2716"]
pdm_log=capture(pdm_lines)
assert parse(pdm_log,sha,"inverted",min_full=0,required=("audio_pdm",))["cases"]==1
for pcm_frames in (264704, 6455296):
    assert parse(pdm_log.replace("sourceFrames=4390302", f"sourceFrames={pcm_frames}"),sha,"inverted",min_full=0,required=("audio_pdm",))["cases"]==1
rejects(pdm_log.replace("sourceFrames=4390302","sourceFrames=264703"),min_full=0)
for prefix in ("PDM-BEGIN ","PDM-STREAM ","PDM-CLEAN "):
    rejects(capture([l for l in pdm_lines if not l.startswith(prefix)]),min_full=0)
for old,new in (("overflow=0","overflow=1"),("dmaErrors=0","dmaErrors=1"),("gpio=26","gpio=25"),("gain=100","gain=75"),("elapsedMs=12050","elapsedMs=6000"),("txBytes=1059840","txBytes=1024"),("dmaAfter=112980","dmaAfter=100000")):
    rejects(pdm_log.replace(old,new,1),min_full=0)
print("CYD report standalone PDM transport witnesses PASS")

# P5 separate core producer, actual hardware witnesses remain mandatory.
worker_lines=lines[:3]+["REGISTRY index=2 suite=audio_pdm_worker cases=1 mode=runtime-only timeoutMs=25000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=runtime-only selection=2 expected=1 schema=2",
    "CASE BEGIN run=1 suite=audio_pdm_worker id=1 mode=runtime-only heapBefore=113000",
    "PDM-WORKER-BEGIN PASS core=0 rate=22050 gain=100 dmaCount=10 dmaFrames=480 stackBytes=4096 heapBefore=113000 heapTask=108400 heapOpen=104000 heapDriver=93000 largest8=75000 largestDMA=75000 sourceFrames=4390302",
    "PDM-WORKER-SFX PASS sent=2 started=2 completed=2 matched=2 mixed=10000 clipped=0 flashReads=20 mainFlashReads=24 musicPeak=20000 mainFlashFNV=12345678",
    "PDM-WORKER-STREAM PASS submitted=264000 txEvents=555 txBytes=532800 overflow=0 dmaErrors=0 shortWrites=0 elapsedMs=12200 maxGapUs=40000 stackHwm=1000 mainBursts=24 mainReads=24 mainMaxBusyUs=450001 mainMaxLockUs=5000 maxReadUs=4500 maxLockUs=12000 maxWriteUs=30000 sourceFNV=abcdef01 mainFNV=abcdef02",
    "PDM-WORKER-CLEAN idle=1 heapBefore=113000 heapAfter=112980",
    "CLEAN suite=audio_pdm_worker id=1 heapBefore=113000 heapAfter=112980 memory=1 stackHWM=2716",
    "CASE run=1 suite=audio_pdm_worker id=1 result=PASS reason=0 ms=12600",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=93000 largestMin=75000 stackMin=2716"]
worker_log=capture(worker_lines)
assert parse(worker_log,sha,"inverted",min_full=0,required=("audio_pdm_worker",))["cases"]==1
for pcm_frames in (264000, 6455296):
    assert parse(worker_log.replace("sourceFrames=4390302", f"sourceFrames={pcm_frames}"),sha,"inverted",min_full=0,required=("audio_pdm_worker",))["cases"]==1
rejects(worker_log.replace("sourceFrames=4390302","sourceFrames=263999"),min_full=0)
for prefix in ("PDM-WORKER-BEGIN ","PDM-WORKER-SFX ","PDM-WORKER-STREAM ","PDM-WORKER-CLEAN "):
    rejects(capture([l for l in worker_lines if not l.startswith(prefix)]),min_full=0)
for old,new in (("core=0","core=1"),("dmaCount=10","dmaCount=16"),("overflow=0","overflow=1"),("shortWrites=0","shortWrites=1"),("dmaErrors=0","dmaErrors=1"),("mainBursts=24","mainBursts=0"),("mainReads=24","mainReads=23"),("mainMaxBusyUs=450001","mainMaxBusyUs=300000"),("stackHwm=1000","stackHwm=200"),("maxGapUs=40000","maxGapUs=200000"),("heapAfter=112980","heapAfter=107000")):
    rejects(worker_log.replace(old,new,1),min_full=0)
for old,new in (("matched=2","matched=1"),("mixed=10000","mixed=0"),("mainFlashReads=24","mainFlashReads=23"),("musicPeak=20000","musicPeak=0")):
    rejects(worker_log.replace(old,new,1),min_full=0)
print("CYD report PDM worker isolation and continuity witnesses PASS")

# Resident worker: same transport gates but charge real session heap, freeze
# gameplay service, verify immutable arena/player, release only after join.
resident_worker_lines=worker_lines[:3]+[l.replace("audio_pdm_worker","audio_pdm_resident").replace("mode=runtime-only","mode=live-gameplay").replace("timeoutMs=25000","timeoutMs=60000") for l in worker_lines[3:]]
resident_worker_lines=[l.replace("heapBefore=113000 heapTask=108400 heapOpen=104000 heapDriver=93000","heapBefore=68868 heapTask=64268 heapOpen=59868 heapDriver=48868").replace("largest8=75000 largestDMA=75000","largest8=38900 largestDMA=38900").replace("PDM-WORKER-CLEAN idle=1 heapBefore=113000 heapAfter=112980","PDM-WORKER-CLEAN idle=1 heapBefore=68868 heapAfter=68848").replace("heapMin=93000 largestMin=75000","heapMin=48868 largestMin=38900") for l in resident_worker_lines]
at=next(i for i,l in enumerate(resident_worker_lines) if l.startswith("PDM-WORKER-BEGIN "))
resident_worker_lines.insert(at,"PDM-RESIDENT-READY PASS map=9 arenaFNV=bc432a0f playerFNV=12345678 epoch=2 heapBefore=68868 largest8=55284 largestDMA=55284 rootHeap=113000 resident=1 gameplayService=paused checkpoint=none")
at=next(i for i,l in enumerate(resident_worker_lines) if l.startswith("CLEAN "))
resident_worker_lines.insert(at,"PDM-RESIDENT-CLEAN map=9 workerIdle=1 worldIdle=1 baseline=1 immutable=1 rootHeap=113000 heapAfter=112980")
# P7d selection contains a baseline and a compact resident case, in order.
# Reuse the same synthetic PCM witness; charge the smaller driver separately.
resident_worker_lines=[l.replace("suite=audio_pdm_resident cases=1","suite=audio_pdm_resident cases=2").replace("expected=1","expected=2").replace("RUN PASS run=1 pass=1","RUN PASS run=1 pass=2") for l in resident_worker_lines]
compact=[l.replace("id=1 ","id=2 ").replace("dmaCount=10","dmaCount=4").replace("heapDriver=48868","heapDriver=54868").replace("epoch=2","epoch=3") for l in resident_worker_lines[5:-1]]
resident_worker_lines=resident_worker_lines[:-1]+compact+resident_worker_lines[-1:]
resident_worker_log=capture(resident_worker_lines)
assert parse(resident_worker_log,sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==2
for old,new in (("dmaCount=4","dmaCount=10"),("dmaCount=4","dmaCount=3")):
    rejects(resident_worker_log.replace(old,new,1),min_full=0)
# 65.306ms is the compact 3-buffer service limit; baseline may tolerate it.
compact_bad=resident_worker_lines.copy()
idx=max(i for i,l in enumerate(compact_bad) if l.startswith("PDM-WORKER-STREAM "))
compact_bad[idx]=compact_bad[idx].replace("maxGapUs=40000","maxGapUs=65306")
rejects(capture(compact_bad),min_full=0)
for prefix in ("PDM-RESIDENT-READY ","PDM-WORKER-BEGIN ","PDM-WORKER-SFX ","PDM-WORKER-STREAM ","PDM-WORKER-CLEAN ","PDM-RESIDENT-CLEAN "):
    rejects(capture([l for l in resident_worker_lines if not l.startswith(prefix)]),min_full=0)
for old,new in (("arenaFNV=bc432a0f","arenaFNV=12345678"),("PDM-RESIDENT-READY PASS map=9","PDM-RESIDENT-READY PASS map=1"),("largestDMA=55284","largestDMA=24575"),("baseline=1","baseline=0"),("gameplayService=paused","gameplayService=running"),("epoch=2","epoch=0"),("resident=1","resident=0"),("heapBefore=68868 heapTask","heapBefore=70000 heapTask"),("workerIdle=1","workerIdle=0"),("worldIdle=1","worldIdle=0"),("immutable=1","immutable=0")):
    rejects(resident_worker_log.replace(old,new,1),min_full=0)
print("CYD report resident worker admission and ordered handback witnesses PASS")

# P7e adds compact Entrance as case 3; retain P7d historical report support.
entrance=[l.replace("id=2 ","id=3 ").replace("map=9 ","map=1 ").replace("arenaFNV=bc432a0f","arenaFNV=c3882516").replace("epoch=3","epoch=4") for l in compact]
p7e_lines=[l.replace("suite=audio_pdm_resident cases=2","suite=audio_pdm_resident cases=3").replace("expected=2","expected=3") for l in resident_worker_lines[:-1]]+entrance+[resident_worker_lines[-1].replace("pass=2","pass=3").replace("expected=2","expected=3")]
assert parse(capture(p7e_lines),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("arenaFNV=c3882516","arenaFNV=bc432a0f"),("PDM-RESIDENT-READY PASS map=1","PDM-RESIDENT-READY PASS map=9"),("PDM-RESIDENT-CLEAN map=1","PDM-RESIDENT-CLEAN map=9")):
    rejects(capture([l.replace(old,new) for l in p7e_lines]),min_full=0)
# Wrong DMA configuration and refusal of the unchanged pre-admission floor.
for old,new in (("dmaCount=4","dmaCount=10"),("heapBefore=68868","heapBefore=61439")):
    rejects(capture(p7e_lines[:-len(entrance)-1]+[l.replace(old,new) for l in entrance]+p7e_lines[-1:]),min_full=0)
print("CYD report P7e compact Entrance identity and admission witnesses PASS")

# P7f preserves historical unity reports; only compact resident cases may
# advertise boosted music and must include the new gain/font witnesses.
boosted=[]
case_id=0
for line in p7e_lines:
    if line.startswith("CASE BEGIN "):
        case_id=int(line.split("id=")[1].split()[0])
    if case_id in (2,3) and line.startswith("PDM-WORKER-BEGIN "):
        line=line.replace("gain=100","gain=300")
    if case_id in (2,3) and line.startswith("PDM-WORKER-SFX "):
        line=line.replace("musicPeak=20000","musicPeak=29000")+(" rawPeak=12158 musicLimited=100 fontReads=24 fontFNV=12345678" if case_id==2 else " rawPeak=12158 musicLimited=100 fontReads=0 fontFNV=00000000")
    boosted.append(line)
assert parse(capture(boosted),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("fontReads=24","fontReads=23"),("rawPeak=12158","rawPeak=30000"),("gain=300","gain=301"),("fontFNV=12345678","fontFNV=00000000")):
    rejects(capture([l.replace(old,new) for l in boosted]),min_full=0)
print("CYD report P7f music boost and shared SD font witnesses PASS")

# P7g pinned generation: logical closes are independent of the worker lease.
pinned=[]
case_id=0
for line in boosted:
    if line.startswith("CASE BEGIN "):
        case_id=int(line.split("id=")[1].split()[0])
    if line.startswith("PDM-RESIDENT-READY "):
        line+=" lease="+("pinned" if case_id==2 else "logical")
    if case_id==2 and line.startswith("PDM-WORKER-SFX "):
        pinned.append("PDM-LEASE PASS epoch=3 cycles=24 refusals=6 closed=1 valid=1")
    pinned.append(line)
assert parse(capture(pinned),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("cycles=24","cycles=23"),("refusals=6","refusals=5"),("closed=1","closed=0"),("valid=1","valid=0"),("PDM-LEASE PASS epoch=3","PDM-LEASE PASS epoch=2")):
    rejects(capture([l.replace(old,new) if l.startswith("PDM-LEASE ") else l for l in pinned]),min_full=0)
rejects(capture([l for l in pinned if not l.startswith("PDM-LEASE ")]),min_full=0)
print("CYD report P7g pinned generation and logical lease cycles PASS")

# P7h gain listening adjustment retains P7f/P7g historical reports.
gain250=[l.replace("gain=300","gain=250").replace("musicPeak=29000","musicPeak=27978") for l in pinned]
assert parse(capture(gain250),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("gain=250","gain=251"),("rawPeak=12158","rawPeak=30000"),("fontReads=24","fontReads=23")):
    rejects(capture([l.replace(old,new) for l in gain250]),min_full=0)
print("CYD report P7h 250% music gain and pin witnesses PASS")

# P7i actual rotations during compact pinned playback, historical captures remain valid.
turn_pair=[]
for line in gain250:
    if line.startswith("PDM-RESIDENT-READY ") and "lease=pinned" in line:
        line+=" workload=turn-pair"
    if line.startswith("PDM-LEASE "):
        turn_pair.extend(["PDM-LIVE-TURN PASS step=1 seq=7 angle=128 frameFNV=abcdef12 beforeFNV=12345678 us=190000 heap=53000 epoch=3 playing=1 position=stable player=exact immutable=1 queue=empty closed=1","PDM-LIVE-TURN PASS step=2 seq=8 angle=64 frameFNV=12345678 beforeFNV=abcdef12 us=190000 heap=53000 epoch=3 playing=1 position=stable player=exact immutable=1 queue=empty closed=1"])
    turn_pair.append(line)
assert parse(capture(turn_pair),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("angle=128","angle=192"),("playing=1","playing=0"),("closed=1","closed=0"),("seq=8","seq=7"),("heap=53000","heap=46079"),("player=exact","player=changed")):
    rejects(capture([l.replace(old,new) if l.startswith("PDM-LIVE-TURN ") else l for l in turn_pair]),min_full=0)
rejects(capture([l for l in turn_pair if not l.startswith("PDM-LIVE-TURN ")]),min_full=0)
print("CYD report P7i concurrent rotation witnesses PASS")

# P7j: pin and render Entrance as well, without extra synthetic font reads.
entrance_turns=[]
case_id=0
for line in turn_pair:
    if line.startswith("CASE BEGIN "):
        case_id=int(line.split("id=")[1].split()[0])
    if case_id==3 and line.startswith("PDM-RESIDENT-READY "):
        line=line.replace("lease=logical","lease=pinned workload=turn-pair")
    if case_id==3 and line.startswith("PDM-WORKER-SFX "):
        entrance_turns.extend(["PDM-LIVE-TURN PASS step=1 seq=7 angle=128 frameFNV=abcdef12 beforeFNV=12345678 us=190000 heap=48000 epoch=4 playing=1 position=stable player=exact immutable=1 queue=empty closed=1 map=1 monsters=30 monsterStable=1 activeBefore=0 activeAfter=1","PDM-LIVE-TURN PASS step=2 seq=8 angle=64 frameFNV=12345678 beforeFNV=abcdef12 us=190000 heap=48000 epoch=4 playing=1 position=stable player=exact immutable=1 queue=empty closed=1 map=1 monsters=30 monsterStable=1 activeBefore=1 activeAfter=1","PDM-LEASE PASS epoch=4 cycles=24 refusals=6 closed=1 valid=1"])
    entrance_turns.append(line)
assert parse(capture(entrance_turns),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("monsters=30","monsters=29"),("monsterStable=1","monsterStable=0"),("activeAfter=1","activeAfter=31"),("activeBefore=1","activeBefore=2"),("map=1 monsters=","map=9 monsters=")):
    rejects(capture([l.replace(old,new) if l.startswith("PDM-LIVE-TURN ") else l for l in entrance_turns]),min_full=0)
rejects(capture([l for l in entrance_turns if not(l.startswith("PDM-LIVE-TURN ") and "map=1" in l)]),min_full=0)
print("CYD report P7j Entrance concurrent rotation and monster-owner witnesses PASS")

# P7k: real event-free Entrance round trip between the two rotations.
move_pair=[]
for line in entrance_turns:
    if line.startswith("PDM-RESIDENT-READY ") and "map=1 " in line:
        line=line.replace("workload=turn-pair","workload=turn-move-pair")
    if line.startswith("PDM-LIVE-TURN ") and "map=1 " in line and "step=2 " in line:
        move_pair.extend(["PDM-LIVE-MOVE PASS step=1 seq=8 map=1 action=1 from=904 to=903 x=480 y=1824 us=190000 heap=48000 epoch=4 playing=1 player=exact monsterStable=1 active=0 empty=1 events=0 closed=1","PDM-LIVE-MOVE PASS step=2 seq=9 map=1 action=2 from=903 to=904 x=544 y=1824 us=190000 heap=48000 epoch=4 playing=1 player=exact monsterStable=1 active=0 empty=1 events=0 closed=1"])
        line=line.replace("seq=8","seq=10")
    move_pair.append(line)
assert parse(capture(move_pair),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for old,new in (("from=904","from=905"),("to=904","to=905"),("action=2","action=9"),("active=0","active=1"),("events=0","events=1"),("heap=48000","heap=46079")):
    rejects(capture([l.replace(old,new) if l.startswith("PDM-LIVE-MOVE ") else l for l in move_pair]),min_full=0)
rejects(capture([l for l in move_pair if not l.startswith("PDM-LIVE-MOVE ")]),min_full=0)
print("CYD report P7k concurrent event-free move pair PASS")

# P7l: physical header-spawn preparation precedes worker admission; no
# concurrent event exception, exact 872/840 edge and independent negative gates.
fixture_pair=[]
for line in move_pair:
    if line.startswith("PDM-RESIDENT-READY ") and "map=1 " in line:
        fixture_pair.append("PDM-FIXTURE PASS map=1 seq=6 from=904 to=872 next=840 angle=64 worker=idle sourceCommand=262 opcode=16 line=258 lineStable=1 player=exact monsterStable=1 active=0 preflight=1 closed=1 us=190000 heap=62224")
        line+=" fixture=872"
    if line.startswith("PDM-LIVE-TURN ") and "map=1 " in line:
        line=line.replace("activeBefore=1","activeBefore=0").replace("activeAfter=1","activeAfter=0")
    if line.startswith("PDM-LIVE-MOVE ") and "step=1 " in line:
        line=line.replace("action=1 from=904 to=903 x=480 y=1824","action=10 from=872 to=840 x=544 y=1696")+" lineStable=1"
    if line.startswith("PDM-LIVE-MOVE ") and "step=2 " in line:
        line=line.replace("action=2 from=903 to=904 x=544 y=1824","action=9 from=840 to=872 x=544 y=1760")+" lineStable=1"
    fixture_pair.append(line)
assert parse(capture(fixture_pair),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for prefix,old,new in (("PDM-FIXTURE ","worker=idle","worker=playing"),("PDM-FIXTURE ","sourceCommand=262","sourceCommand=261"),("PDM-FIXTURE ","seq=6","seq=7"),("PDM-RESIDENT-READY ","fixture=872","fixture=904"),("PDM-LIVE-MOVE ","lineStable=1","lineStable=0"),("PDM-LIVE-MOVE ","action=10","action=1"),("PDM-LIVE-MOVE ","to=840","to=841")):
    rejects(capture([l.replace(old,new) if l.startswith(prefix) else l for l in fixture_pair]),min_full=0)
rejects(capture([l for l in fixture_pair if not l.startswith("PDM-FIXTURE ")]),min_full=0)
print("CYD report P7l real fixture preparation and exact concurrent edge PASS")

# P7m: preserve historical captures, enforce the new stack budget on both pinned cases.
stack_pair=[]
case_id=0
for line in fixture_pair:
    if line.startswith("CASE BEGIN "):
        case_id=int(line.split("id=")[1].split()[0])
    if case_id in (2,3) and line.startswith("PDM-RESIDENT-READY "):
        line+=" stackPolicy=split-v1"
    if case_id in (2,3) and line.startswith("PDM-WORKER-STREAM "):
        line+=" runnerHwm=1200"
    if case_id in (2,3) and line.startswith("CLEAN "):
        line=line.split("stackHWM=")[0]+"stackHWM=1100"
    stack_pair.append(line)
assert parse(capture(stack_pair),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==3
for prefix,old,new in (("PDM-RESIDENT-READY ","stackPolicy=split-v1","stackPolicy=unknown"),("PDM-WORKER-STREAM ","runnerHwm=1200","runnerHwm=1023"),("PDM-WORKER-STREAM "," runnerHwm=1200",""),("CLEAN ","stackHWM=1100","stackHWM=1023")):
    rejects(capture([l.replace(old,new) if l.startswith(prefix) else l for l in stack_pair]),min_full=0)
print("CYD report P7m pinned runner stack budget PASS")

# P7n adds a distinct active case without changing historical 3-case captures.
active_case=[]
start=next(i for i,l in enumerate(stack_pair) if l.startswith("CASE BEGIN ") and "id=3 " in l)
for line in stack_pair[start:-1]:
    if line.startswith(("PDM-FIXTURE ","PDM-LIVE-TURN ","PDM-LIVE-MOVE ")):continue
    line=line.replace("id=3 ","id=4 ").replace("epoch=4","epoch=5")
    if line.startswith("PDM-RESIDENT-READY "):
        active_case.append("PDM-ACTIVE-FIXTURE PASS map=1 steps=9 seq=9 tile=835 angle=128 active=1 sprite=179 playerFNV=12345678 heap=62224 worker=idle immutable=1 closed=1")
        line=line.replace("workload=turn-move-pair fixture=872","workload=active-turn fixture=835")
    if line.startswith("PDM-LEASE "):
        active_case.append("PDM-ACTIVE-TURN PASS map=1 seq=10 tile=835 angle=128 sprite=179 activeBefore=1 activeAfter=1 scheduledBefore=5 scheduledAfter=6 attacksBefore=0 attacksAfter=1 posBefore=12345678 posAfter=12345678 hpBefore=30 hpAfter=29 playerFNV=abcdef12 epoch=5 us=900000 heap=48000 playing=1 immutable=1 closed=1 settled=1")
    active_case.append(line)
active_pair=[l.replace("suite=audio_pdm_resident cases=3","suite=audio_pdm_resident cases=4").replace("expected=3","expected=4") for l in stack_pair[:-1]]+active_case+[stack_pair[-1].replace("pass=3","pass=4").replace("expected=3","expected=4")]
assert parse(capture(active_pair),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==4
for prefix,old,new in (("PDM-ACTIVE-FIXTURE ","active=1","active=0"),("PDM-ACTIVE-FIXTURE ","worker=idle","worker=playing"),("PDM-ACTIVE-TURN ","attacksAfter=1","attacksAfter=0"),("PDM-ACTIVE-TURN ","scheduledAfter=6","scheduledAfter=5"),("PDM-ACTIVE-TURN ","settled=1","settled=0"),("PDM-ACTIVE-TURN ","epoch=5","epoch=4")):
    rejects(capture([l.replace(old,new) if l.startswith(prefix) else l for l in active_pair]),min_full=0)
rejects(capture([l for l in active_pair if not l.startswith("PDM-ACTIVE-TURN ")]),min_full=0)
print("CYD report P7n actual active monster fixture and turn PASS")

# P7o: original Junction-destroyed spawn/north route; old reports still parse.
spawn_case=[]
case_id=0
for line in active_pair:
    if line.startswith("CASE BEGIN "):case_id=int(line.split("id=")[1].split()[0])
    if case_id==4:
        line=line.replace("map=1 ","map=10 ").replace("arenaFNV=c3882516","arenaFNV=ce8d49c7").replace("fixture=835","fixture=665")
        if line.startswith("PDM-ACTIVE-FIXTURE "):
            line=line.replace("steps=9 seq=9 tile=835 angle=128","route=spawn-north-v1 steps=1 seq=1 tile=665 angle=64").replace("sprite=179","sprite=179 monsters=44")
        if line.startswith("PDM-ACTIVE-TURN "):
            line=line.replace("seq=10 tile=835 angle=128","seq=2 tile=665 angle=64")+" resolved=1"
    spawn_case.append(line)
assert parse(capture(spawn_case),sha,"inverted",min_full=0,required=("audio_pdm_resident",))["cases"]==4
for prefix,old,new in (("PDM-ACTIVE-FIXTURE ","monsters=44","monsters=30"),("PDM-ACTIVE-FIXTURE ","steps=1","steps=2"),("PDM-ACTIVE-FIXTURE ","tile=665","tile=633"),("PDM-ACTIVE-TURN ","resolved=1","resolved=0"),("PDM-RESIDENT-READY ","arenaFNV=ce8d49c7","arenaFNV=c3882516")):
    rejects(capture([l.replace(old,new) if l.startswith(prefix) else l for l in spawn_case]),min_full=0)
print("CYD report P7o source-bound Junction-destroyed route PASS")
