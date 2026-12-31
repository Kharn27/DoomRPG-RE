#!/usr/bin/env python3
"""Reject fake or incomplete subtype10 physical baseline reports."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from cyd_test_report import parse

sha="a"*40
lines=[
    f"BOOT sha={sha} profile=inverted ready=1 saves=untouched gameplay=NOT_STARTED",
    "REGISTRY index=0 suite=bsp_catalog cases=13 mode=runtime-only timeoutMs=30000",
    "REGISTRY index=1 suite=runtime_replay cases=13 mode=runtime-only timeoutMs=30000",
    "REGISTRY index=2 suite=subtype10 cases=1 mode=live-gameplay timeoutMs=60000",
    f"RUN BEGIN run=1 sha={sha} profile=inverted mode=live-gameplay selection=2 expected=1 schema=2",
    "CASE BEGIN run=1 suite=subtype10 id=1 mode=live-gameplay heapBefore=100000",
    "ENTRY-STATUS map=2 ready=1 active=0 stage=before-entry",
    "SUBTYPE10-PAIR PASS spawn=267 target=268 sprite=149 pickup=133 type=6 subtype=2 collision=exact mutation=no",
    "LIVE-SPAWN map=2 tile=267 angle=0 arenaFNV=82d2ee25 source=fixture-subtype10 entry=real checkpoint=none pairTile=268 monsterSprite=149",
    "SUBTYPE10-PREVIEW PASS sprite=149 cases=6 attacks=2 ranged=2 deferred=2 misses=1 weapon=15 alt=toggle rng=exact world=exact boundary=reject probes=0 publication=no",
    "SUBTYPE10-STATE BEFORE map=2 sprite=149 monsters=12345678 position=12345678 topology=12345678 activation=12345678 player=12345678 drops=00000000 script=12345678 target=12345678",
    "SUBTYPE10-ARM PASS map=2 sprite=149 tile=268 active=1 seq=2 turns=4 rng=fixture-no-refill source=bsp",
    "SUBTYPE10-STATE AFTER map=2 sprite=149 monsters=12345678 position=12345678 topology=12345678 activation=12345678 player=12345678 drops=00000000 script=12345678 target=12345678",
    "SUBTYPE10-BASELINE PASS map=2 sprite=149 seq=2 turns=4->5 target=exact position=exact link=exact visual=exact active=1 immutable=1 queue=empty rngBytes=0 probes=0 elapsedUs=1234 heapMin=60000 largestMin=50000 dmaMin=30000 lcdFrames=1 lcdBytes=153600 audio=not-serviced checkpoint=none",
    "LIVE-RECLAIM map=2 weaponIdle=1 fontIdle=1 heapBefore=99000 afterWeapon=99500 afterFont=100000",
    "LIVE-OWNER map=2 idle=1 root=retained soundRestored=1 rngRestored=1 heapBefore=100000 heapAfter=100000",
    "CLEAN suite=subtype10 id=1 heapBefore=100000 heapAfter=100000 memory=1 stackHWM=5900",
    "CASE run=1 suite=subtype10 id=1 result=PASS reason=0 ms=100",
    "RUN PASS run=1 pass=1 fail=0 skip=0 expected=1 unsafe=0 heapMin=60000 largestMin=50000 stackMin=5900",
]
def check(rows):
    return parse("\n".join("[CYDTEST] "+l for l in rows),sha,"inverted",0,("subtype10",),"subtype10")
def reject(rows):
    try:
        check(rows)
    except ValueError:
        return
    raise AssertionError("accepted corrupt subtype10 baseline")
assert check(lines)["cases"]==1
for i in range(6,16):
    reject(lines[:i]+lines[i+1:])
for old,new in (("monsterSprite=149","monsterSprite=148"),("turns=4->5","turns=4->4"),
                ("rngBytes=0","rngBytes=127"),("target=exact","target=changed"),
                ("rngRestored=1","rngRestored=0"),("pairTile=268","pairTile=269"),("pickup=133","pickup=132"),("collision=exact","collision=unchecked"),("spawn=267","spawn=269"),("publication=no","publication=yes"),("attacks=2","attacks=1"),("boundary=reject","boundary=accept")):
    reject([l.replace(old,new) for l in lines])
bad=lines.copy()
bad[12]=bad[12].replace("target=12345678","target=87654321")
reject(bad)
live=lines.copy()
live[11]=live[11].replace("fixture-no-refill","fixture-attack-no-refill")
live[12]=live[12].replace("monsters=12345678","monsters=23456789").replace("player=12345678","player=34567890").replace("target=12345678","target=45678901")
live[13]=live[13].replace("SUBTYPE10-BASELINE","SUBTYPE10-LIVE").replace("target=exact","target=alternate-only").replace("rngBytes=0","rngBytes=17").replace("probes=0","probes=1")+" weapon=15 damage=8 hpBefore=30 hpAfter=22 altBefore=0 altAfter=1 player=exact monsters=exact impact9=lease187"
live.insert(12,"SUBTYPE10-IMPACT PASS sprite=149 probe=1 logical=187 mode=7 frame=0 witness=committed-lease")
assert check(live)["cases"]==1
for old,new in (("rngBytes=17","rngBytes=16"),("hpAfter=22","hpAfter=23"),("altAfter=1","altAfter=0"),("probes=1","probes=0"),("impact9=lease187","impact9=done"),("logical=187","logical=184"),("mode=7","mode=0"),("target=45678901","target=12345678"),("SUBTYPE10-LIVE PASS","SUBTYPE10-BASELINE PASS")):
    reject([l.replace(old,new) for l in live])
reject([l for l in live if not l.startswith("SUBTYPE10-IMPACT ")])
miss=[l for l in live if not l.startswith("SUBTYPE10-IMPACT ")]
miss[11]=miss[11].replace("fixture-attack-no-refill","fixture-highroll-no-refill")+" hitByte=255 calcHit=245 expectedDamage=0"
miss[12]=miss[12].replace("player=34567890","player=12345678")
miss[13]=miss[13].replace("damage=8","damage=0").replace("hpAfter=22","hpAfter=30").replace("impact9=lease187","impact9=none")+" misses=1 hitByte=255 calcHit=245"
assert check(miss)["cases"]==1
for old,new in (("misses=1 hitByte","misses=0 hitByte"),("hpAfter=30","hpAfter=29"),("impact9=none","impact9=lease187"),("expectedDamage=0","expectedDamage=1"),("calcHit=245","calcHit=256")):
    reject([l.replace(old,new) for l in miss])
reject(miss[:12]+[live[12]]+miss[12:])
high=live.copy()
high[11]=high[11].replace("fixture-attack-no-refill","fixture-highroll-no-refill")+" hitByte=255 calcHit=300 expectedDamage=8"
high[14]+=" misses=0 hitByte=255 calcHit=300"
assert check(high)["cases"]==1
reject([l.replace("misses=0 hitByte","misses=1 hitByte") for l in high])
print("SUBTYPE10 report PASS: baseline, critical hit, high-roll hit/miss lifecycle, negative witnesses rejected")

# Refill witnesses are required only for the new fixture modes; historical
# P0/P1 reports still retain their original admission rules.
for mode,name,hit,damage,calc in ((1,"hit",0,8,300),(2,"miss",255,0,180),(3,"rollback",0,8,300)):
    rows=high.copy() if mode==1 else miss.copy()
    rows[11]=rows[11].replace("fixture-highroll-no-refill","fixture-refill-"+name).split(" hitByte=")[0]+f" hitByte={hit} calcHit={calc} expectedDamage={damage}"
    idx=next(i for i,l in enumerate(rows) if l.startswith("SUBTYPE10-STATE AFTER"))
    rows.insert(idx,f"SUBTYPE10-REPLAY PASS sprite=149 mode={mode} probe=1 refill=real hidden=exact table=exact prefix=retained suffix={'rollback' if mode==3 else 'commit'} cursor={126 if mode==3 else 9} tail={'none' if mode==3 else 'fixture7'} delayMs={1500 if mode==3 else 0}")
    i=next(i for i,l in enumerate(rows) if l.startswith("SUBTYPE10-LIVE PASS"))
    rows[i]=rows[i].replace("hitByte=255",f"hitByte={hit}").replace("calcHit=245",f"calcHit={calc}")+" outcome="+("rollback" if mode==3 else "commit")
    if mode==3:rows[i]=rows[i].replace("rngBytes=17","rngBytes=7").replace("misses=1","misses=0")
    assert check(rows)["cases"]==1
    reject([l for l in rows if not l.startswith("SUBTYPE10-REPLAY ")])
    reject([l.replace("hidden=exact","hidden=changed") for l in rows])
    reject([l.replace("refill=real","refill=fake") for l in rows])
    reject([l.replace("prefix=retained","prefix=rewound") for l in rows])
    reject([l.replace("outcome=rollback","outcome=commit") if mode==3 else l.replace("outcome=commit","outcome=rollback") for l in rows])
print("SUBTYPE10 refill report PASS: hit, miss, rollback and mandatory real-refill witnesses")

for close in (37,38):
    rows=lines.copy()
    rows[11]=rows[11].replace("fixture-no-refill","fixture-ranged-move")+f" aiByte=217 closeByte={close} tieByte=2"
    rows[12]=rows[12].replace("monsters=12345678","monsters=23456789").replace("target=12345678","target=23456789").replace("position=12345678","position=23456789").replace("topology=12345678","topology=23456789")
    rows[13]=f"SUBTYPE10-MOVE PASS map=2 sprite=149 seq=2 turns=4->5 sourceTile=268 destTile=300 aiByte=217 closeByte={close} targetX={864 if close==37 else 800} targetY=544 mask=fb87 tieByte=2 rngBytes=10 memberBytes=4 probes=0 player=exact monsters=exact link=destination projected=yes visual=exact immutable=1 prefix=5 suffix=not-executed lcdFrames=2 heapMin=60000 largestMin=50000 dmaMin=30000"
    assert check(rows)["cases"]==1
    for old,new in (("mask=fb87","mask=ff87"),("destTile=300","destTile=268"),("rngBytes=10","rngBytes=11"),("memberBytes=4","memberBytes=3"),("projected=yes","projected=no"),("suffix=not-executed","suffix=completed"),("probes=0","probes=1"),("targetX="+str(864 if close==37 else 800),"targetX=999")):
        reject([l.replace(old,new) for l in rows])
    reject(rows[:13]+rows[14:])
print("SUBTYPE10 P2a report PASS: both close thresholds, bounded prefix, negative witnesses")

for hit,damage,calc in ((0,8,300),(255,0,180)):
    rows=high.copy() if hit==0 else miss.copy()
    rows[11]=rows[11].split(" hitByte=")[0].replace("fixture-highroll-no-refill","fixture-fallback-"+("hit" if hit==0 else "miss"))+f" aiByte=217 closeByte=37 hitByte={hit} calcHit={calc} expectedDamage={damage}"
    idx=next(i for i,l in enumerate(rows) if l.startswith("SUBTYPE10-STATE AFTER"))
    rows.insert(idx,"SUBTYPE10-FALLBACK PASS sprite=149 probe=1 tile=268 targetX=864 targetY=544 mask=fb87 aiByte=217 closeByte=37 visitCount=0 prefixBytes=3 combatBytes=2 tieRng=0 aiReroll=no prefix=5 suffix=not-executed rng=exact")
    i=next(i for i,l in enumerate(rows) if l.startswith("SUBTYPE10-LIVE PASS"))
    rows[i]=rows[i].replace("rngBytes=17","rngBytes=11").replace("hitByte=255",f"hitByte={hit}").replace("calcHit=245",f"calcHit={calc}")+" outcome=commit"
    assert check(rows)["cases"]==1
    reject([l for l in rows if not l.startswith("SUBTYPE10-FALLBACK ")])
    for old,new in (("tieRng=0","tieRng=1"),("aiReroll=no","aiReroll=yes"),("prefixBytes=3","prefixBytes=2"),("combatBytes=2","combatBytes=3"),("visitCount=0","visitCount=1"),("rngBytes=11","rngBytes=12")):
        reject([l.replace(old,new) for l in rows])
print("SUBTYPE10 P2b fallback report PASS: hit/miss, exact prefix and combat suffix")

# Sector2 differential and real activation census. No turn or movement commit.
path=lines[:6]+[
    "ENTRY-STATUS map=3 ready=1 active=0 stage=before-entry",
    "SUBTYPE10-PATH-PAIR PASS spawn=839 target=871 sprite=129 pickup=128 goal=903 collision=exact mutation=no",
    "LIVE-SPAWN map=3 tile=839 angle=192 arenaFNV=e1cc1826 source=fixture-subtype10-path entry=real checkpoint=none pairTile=871 monsterSprite=129",
    "SUBTYPE10-PATH-MEMBER ordinal=1 sprite=117 subtype=3 tile=805 alive=1",
    "SUBTYPE10-PATH-MEMBER ordinal=2 sprite=129 subtype=10 tile=871 alive=1",
    "SUBTYPE10-PATH PASS sprite=129 close=37 targetX=480 targetY=1824 source=871 dest=903 mask=fb87 visits=1 choice=1 tie=2 localRng=1 status=1 publication=no",
    "SUBTYPE10-PATH PASS sprite=129 close=38 targetX=480 targetY=1760 source=871 dest=903 mask=fb87 visits=1 choice=1 tie=2 localRng=1 status=1 publication=no",
    "SUBTYPE10-PATH-CENSUS PASS map=3 sprite=129 ordinal=2 count=2 activation=12345678 world=exact rng=exact liveRng=0 turns=0 immutable=1 queue=empty heapMin=60000 largestMin=50000 dmaMin=30000",
]+[l.replace("map=2","map=3") for l in lines[14:]]
assert check(path)["cases"]==1
for i in range(6,14):
    reject(path[:i]+path[i+1:])
for old,new in (("dest=903","dest=871"),("mask=fb87","mask=f287"),("localRng=1","localRng=2"),("publication=no","publication=yes"),("close=38","close=37"),("count=2","count=3"),("ordinal=2","ordinal=1"),("liveRng=0","liveRng=1"),("turns=0","turns=1"),("arenaFNV=e1cc1826","arenaFNV=82d2ee25")):
    reject([l.replace(old,new) for l in path])
print("SUBTYPE10 P2c path report PASS: original geometry, two native path results, activation order, zero live draws")

livepath=[l.replace("dmaMin=30000","dmaMin=30000 next=live") if l.startswith("SUBTYPE10-PATH-CENSUS ") else l for l in path]
livepath=[l.replace("sprite=117 subtype=3 tile=805","sprite=109 subtype=1 tile=933") for l in livepath]
idx=next(i for i,l in enumerate(livepath) if l.startswith("LIVE-RECLAIM "))
livepath[idx:idx]=[
    "SUBTYPE10-PATH-LIVE-ARM PASS close=37 seq=2 turns=4",
    "SUBTYPE10-PATH-COMMIT PASS ordinal=2 delivered=2 cohortRng=1 memberRng=4 probes=0",
    "SUBTYPE10-PATH-LIVE PASS map=3 sprite=129 close=37 seq=2 turns=4->5 source=871 dest=903 cohortDest=901 cohortRng=1 memberRng=4 rngBytes=5 probes=0 player=exact monsters=exact positions=exact link=destination projected=yes visual=exact immutable=1 queue=empty lcdFrames=3",
]
assert check(livepath)["cases"]==1
for i in range(idx,idx+3):
    reject(livepath[:i]+livepath[i+1:])
for old,new in (("rngBytes=5","rngBytes=4"),("cohortDest=901","cohortDest=933"),("delivered=2","delivered=1"),("projected=yes","projected=no"),("memberRng=4","memberRng=3")):
    reject([l.replace(old,new) for l in livepath])
print("SUBTYPE10 P2d live path report PASS")

# P2f retains the complete P2d report contract, with a different source witness
# and no immediate-attack/close RNG. Both real cohort shapes are admissible.
diagonal=[]
for l in livepath:
    if l.startswith("SUBTYPE10-PATH-PAIR "):
        l="SUBTYPE10-DIAGONAL-PAIR PASS spawn=842 angle=128 target=871 sprite=129 goal=903 cells=exact mutation=no visibility=readonly count=2"
    elif l.startswith("LIVE-SPAWN "):
        l=l.replace("tile=839 angle=192","tile=842 angle=128").replace("fixture-subtype10-path","fixture-subtype10-diagonal")
    elif l.startswith("SUBTYPE10-PATH "):
        if "close=38" in l: continue
        l=l.replace("close=37 targetX=480 targetY=1824","close=0 targetX=608 targetY=1696").replace("visits=1","visits=2")
    elif l.startswith(("SUBTYPE10-PATH-LIVE-ARM ","SUBTYPE10-PATH-LIVE ","SUBTYPE10-PATH-COMMIT ")):
        l=l.replace("close=37","close=0").replace("memberRng=4","memberRng=2").replace("rngBytes=5","rngBytes=3")
    diagonal.append(l)
assert check(diagonal)["cases"]==1
solo=[l.replace("visibility=readonly count=2","visibility=readonly count=1").replace("ordinal=2","ordinal=1").replace("count=2 activation=","count=1 activation=").replace("delivered=2","delivered=1").replace("cohortRng=1","cohortRng=0").replace("cohortDest=901","cohortDest=933").replace("rngBytes=3","rngBytes=2") for l in diagonal if not l.startswith("SUBTYPE10-PATH-MEMBER ordinal=1 ")]
assert check(solo)["cases"]==1
for source,target in (("memberRng=2","memberRng=4"),("rngBytes=3","rngBytes=5"),("visits=2","visits=1"),("close=0","close=37"),("probes=0","probes=1")):
    try: check([l.replace(source,target) for l in diagonal])
    except ValueError: pass
    else: raise AssertionError("accepted diagonal mutant: "+target)
print("SUBTYPE10 P2f diagonal report PASS")

# P2g alternative actual source geometry and read-only visibility witness.
south=[l.replace("spawn=842 angle=128","spawn=934 angle=64").replace("tile=842 angle=128","tile=934 angle=64").replace("targetX=608 targetY=1696","targetX=416 targetY=1824") for l in solo]
assert check(south)["cases"]==1
for source,target in (("visibility=readonly","visibility=forced"),("spawn=934 angle=64","spawn=934 angle=0"),("targetY=1824","targetY=1696"),("visibility=readonly count=1","visibility=readonly count=2")):
    reject([l.replace(source,target) for l in south])
print("SUBTYPE10 P2g visibility-selected report PASS")

# P2h: original north-moving witness with pickup128 retained at tile839.
north=[l.replace("spawn=934 angle=64","spawn=837 angle=64").replace("tile=934 angle=64","tile=837 angle=64").replace("goal=903","goal=839").replace("targetX=416 targetY=1824","targetX=352 targetY=1632").replace("dest=903","dest=839").replace("visits=2","visits=1").replace("choice=1","choice=0") for l in south]
assert check(north)["cases"]==1
for source,target in (("goal=839","goal=903"),("dest=839","dest=903"),("choice=0","choice=1"),("targetY=1632","targetY=1696")):
    reject([l.replace(source,target) for l in north])
print("SUBTYPE10 P2h north/south report PASS")

# P2i: the new candidate explicitly requires a terminal record; old P2h
# logs without that admission marker remain historical evidence.
terminal_line="SUBTYPE10-TERMINAL PASS sprite=129 before=0 pose=3 frameTime=1 phase=129 delay=5032 sourceMs=1000 startedMs=1200 dueMs=6232 selected=1 selectedMs=1300 selectedPose=3 raster=0 committed=1 rng=unchanged"
terminal=[]
for l in north:
    if l.startswith("SUBTYPE10-PATH-LIVE-ARM "): l+=" terminal=required"
    if l.startswith("SUBTYPE10-PATH-LIVE "): terminal.append(terminal_line)
    terminal.append(l)
assert check(terminal)["cases"]==1
reject([l for l in terminal if l!=terminal_line])
for source,target in (("pose=3","pose=0"),("frameTime=1","frameTime=2"),("delay=5032","delay=5031"),("dueMs=6232","dueMs=6231"),("selectedPose=3","selectedPose=0"),("rng=unchanged","rng=changed")):
    reject([l.replace(source,target) if l==terminal_line else l for l in terminal])
print("SUBTYPE10 P2i terminal report PASS")

# P2j: actual clock hold and expiry, separate physical redraws, historic P2i preserved.
hold_line="SUBTYPE10-TERMINAL-HOLD PASS sprite=129 pose=3 sampleMs=2500 dueMs=6232 raster=0 lcdBefore=2 lcdAfter=3 world=exact rng=exact turns=unchanged"
expiry_line="SUBTYPE10-TERMINAL-EXPIRY PASS sprite=129 before=3 pose=0 sampleMs=6233 oldDueMs=6232 newDueMs=11265 delay=5032 frameTime=1 raster=0 lcdBefore=3 lcdAfter=4 world=exact rng=exact turns=unchanged"
expiry=[]
for l in terminal:
    if l.startswith("SUBTYPE10-PATH-LIVE-ARM "): l=l.replace("terminal=required","terminal=expiry")
    if l.startswith("SUBTYPE10-PATH-LIVE "):
        expiry.extend((hold_line,expiry_line))
        l=l.replace("lcdFrames=3","lcdFrames=4")
    expiry.append(l)
assert check(expiry)["cases"]==1
for bad in (hold_line,expiry_line): reject([l for l in expiry if l!=bad])
for source,target in (("sampleMs=6233","sampleMs=6232"),("newDueMs=11265","newDueMs=11264"),("pose=0","pose=3"),("lcdAfter=4","lcdAfter=3"),("rng=exact","rng=changed")):
    reject([l.replace(source,target) if l==expiry_line else l for l in expiry])
print("SUBTYPE10 P2j terminal hold/expiry report PASS")

# P2l-b uses the physical solo spawn, four independently rolled-back native
# plans, then a distinct real no-immediate/no-path publication and delivery.
blocked=[]
native=[]
for occupancy,dest in enumerate((839,903,839,871)):
    open_path=int(occupancy!=3)
    native.append(f"SUBTYPE10-BLOCKED-NATIVE PASS occupancy={occupancy} north=25 south=44 source=871 dest={dest} status={open_path} visits={open_path} localRng={1+open_path} tieUsed={open_path} restored=1 publication=no")
native.append("SUBTYPE10-BLOCKED-NATIVE-CENSUS PASS open=3 blocked=1 topology=exact localPrefix=84 liveRng=0 turns=0 publication=no")
live_blocked=[
    "SUBTYPE10-BLOCKED-LIVE-ARM PASS sprite=129 seq=2 turns=0 altBefore=0 occupancy=3",
    "SUBTYPE10-BLOCKED-LIVE-PLAN PASS sprite=129 north=25 south=44 source=871 dest=871 status=0 visits=0 suffixRng=0 tieUsed=0 restored=1",
    "SUBTYPE10-BLOCKED-LIVE-PUBLISH PASS sprite=129 tile=871 suffixRng=0 tieRng=0 fallback=none move=0",
    "SUBTYPE10-BLOCKED-LIVE-COMMIT PASS ordinal=1 delivered=1 memberRng=1 probes=0 movement=none",
    "SUBTYPE10-BLOCKED-LIVE PASS map=3 sprite=129 seq=2 turns=0->1 source=871 dest=871 altBefore=0 altAfter=1 rngBytes=1 probes=0 player=exact monsters=exact positions=exact topology=exact order=exact activation=exact projected=no terminal=none immutable=1 queue=empty lcdFrames=1",
]
for l in north:
    l=l.replace("spawn=837 angle=64","spawn=805 angle=0").replace("tile=837 angle=64","tile=805 angle=0").replace("targetX=352 targetY=1632","targetX=416 targetY=1632")
    if l.startswith("SUBTYPE10-PATH-CENSUS "): blocked.extend(native)
    if l.startswith("SUBTYPE10-PATH-LIVE-ARM "): blocked.extend(live_blocked); continue
    if l.startswith(("SUBTYPE10-PATH-COMMIT ","SUBTYPE10-PATH-LIVE ")): continue
    blocked.append(l)
assert check(blocked)["cases"]==1
for row in native+live_blocked: reject([l for l in blocked if l!=row])
for old,new in (("suffixRng=0","suffixRng=1"),("tieUsed=0","tieUsed=1"),("fallback=none","fallback=attack"),("movement=none","movement=committed"),("rngBytes=1","rngBytes=2"),("altAfter=1","altAfter=0"),("order=exact","order=changed"),("projected=no","projected=yes"),("terminal=none","terminal=lease"),("restored=1","restored=0")):
    reject([l.replace(old,new) for l in blocked])
print("SUBTYPE10 P2l-b report PASS: exact planner, no-move publication, delivered member and negative witnesses")

# P3b-a extends the solo fresh-map census; older captures retain their ABI.
p3b_row="SUBTYPE10-P3B-ORDER PASS map=3 sprite=129 total=47 inactive=46 active=1 lifecycle=4 selection=5 rejects=2 near=4 far=15 initial=12345678 reordered=87654321 order=exact fixture=synthetic publication=no"
p3b=[]
for l in blocked:
    if l.startswith("SUBTYPE10-PATH-CENSUS "):
        p3b.append(p3b_row)
        l+=" p3b=required"
    p3b.append(l)
assert check(p3b)["cases"]==1
reject([l for l in p3b if l!=p3b_row])
for old,new in (("inactive=46","inactive=45"),("lifecycle=4","lifecycle=3"),("selection=5","selection=4"),("fixture=synthetic","fixture=real"),("reordered=87654321","reordered=12345678"),("near=4","near=15"),("publication=no","publication=yes")):
    reject([l.replace(old,new) if l==p3b_row else l for l in p3b])
print("SUBTYPE10 P3b-a report PASS: fresh roster, controlled order, selection and fail-closed witness")

# P3b-b1: real death projection in a cancellable native splash sequence.
death_row="SUBTYPE10-P3B-DEATH PASS map=3 first=77 second=109 deaths=2 pending=4 settled=2 linked=masked cursor=10 rollback=1 rng=exact scope=splash-probe publication=no"
p3death=[]
for l in p3b:
    if l.startswith("SUBTYPE10-PATH-CENSUS "):
        p3death.append(death_row)
        l+=" p3death=required"
    p3death.append(l)
assert check(p3death)["cases"]==1
reject([l for l in p3death if l!=death_row])
for old,new in (("second=109","second=77"),("deaths=2","deaths=1"),("pending=4","pending=2"),("settled=2","settled=4"),("linked=masked","linked=yes"),("cursor=10","cursor=64"),("rollback=1","rollback=0"),("rng=exact","rng=changed"),("publication=no","publication=yes")):
    reject([l.replace(old,new) if l==death_row else l for l in p3death])
print("SUBTYPE10 P3b-b1 report PASS: real native death projection and cancellation witness")

# P3b-b3: the real combat owner distinguishes origin from visual pose.
origin_row=death_row+" origin=normal4-normal2-normal4 roster=47 rollbackOrigin=alive47 eligibility=unqualified"
p3origin=[origin_row if l==death_row else l+" p3origin=required" if l.startswith("SUBTYPE10-PATH-CENSUS ") else l for l in p3death]
assert check(p3origin)["cases"]==1
reject([death_row if l==origin_row else l for l in p3origin])
for old,new in (("normal4-normal2-normal4","normal2-normal2-normal4"),("roster=47","roster=46"),("rollbackOrigin=alive47","rollbackOrigin=alive45"),("eligibility=unqualified","eligibility=qualified"),("p3origin=required","p3origin=none")):
    reject([l.replace(old,new) for l in p3origin])
print("SUBTYPE10 P3b-b3 report PASS: normal origin before/after settle, full roster rollback, no eligibility claim")
