#!/usr/bin/env python3
"""Strict schema-2 CYD serial acceptance report. No dependencies."""
import argparse
import collections
import json
import re
from pathlib import Path

PREFIX = "[CYDTEST] "
BASE = {"bsp_catalog": (13, "runtime-only"), "runtime_replay": (13, "runtime-only")}
SCRIPT_MAPS = {3, 6, 7, 8, 10, 12}
HEX = re.compile(r"[0-9a-f]{8}")
SHA = re.compile(r"[0-9a-f]{40}")
NAME = re.compile(r"[a-z0-9_]{1,31}")

def require(ok, message):
    if not ok:
        raise ValueError(message)

def fields(line):
    out = {}
    for word in line.split():
        if "=" in word:
            k, v = word.split("=", 1)
            require(k not in out and v, "duplicate/empty field: " + k)
            out[k] = v
    return out

def num(d, k):
    require(k in d and d[k].isascii() and d[k].isdigit(), "invalid number: " + k)
    return int(d[k])

def parse(log, sha, profile, min_full=1, required=()):
    require(SHA.fullmatch(sha), "expected clean 40-character commit SHA")
    registry = {}
    boot = False
    current = None
    runs = []
    pak = None
    bsp = {}
    arena = {}
    audio_cold_seen = False
    resident_maps = [1,2,3,4,5,6,7,8,9,10,12]
    for n, line in enumerate(log.splitlines(), 1):
        try:
            require(not re.search(r"Guru Meditation|panic'ed|Brownout detector was triggered|Task watchdog got triggered", line, re.I), "hardware fault")
            if PREFIX not in line:
                if boot:
                    require(not re.search(r"\brst:0x|ets Jul 29 2019", line), "unexpected reboot")
                continue
            line = line.split(PREFIX, 1)[1]
            d = fields(line)
            if line.startswith("BOOT "):
                require(not boot and d.get("sha") == sha and d.get("profile") == profile and d.get("ready") == "1", "boot identity/readiness mismatch")
                require(d.get("saves") == "untouched" and d.get("gameplay") == "NOT_STARTED", "boot isolation mismatch")
                boot = True
            elif line.startswith("REGISTRY "):
                require(boot and not current and not runs, "late registry")
                name = d.get("suite", "")
                count = num(d, "cases")
                mode = d.get("mode")
                require(NAME.fullmatch(name) and name not in registry and num(d, "index") == len(registry), "invalid registry name/index")
                require(1 <= count <= 254 and mode in ("runtime-only", "live-gameplay") and 0 < num(d, "timeoutMs") < 2**31, "invalid suite metadata")
                if name=="live_session":
                    require((count,mode)==(2,"live-gameplay"),"invalid live session registry")
                if name=="live_turn":
                    require((count,mode)==(1,"live-gameplay"),"invalid live turn registry")
                registry[name] = (count, mode, num(d, "timeoutMs"))
            elif line.startswith("RUN BEGIN "):
                require(boot and not current and d.get("schema") == "2", "missing boot/schema or unfinished run")
                require(d.get("sha") == sha and d.get("profile") == profile, "run identity mismatch")
                for name, spec in BASE.items():
                    require(name in registry and registry[name][:2] == spec, "missing or changed baseline suite: " + name)
                require(all(name in registry for name in required), "required suite absent")
                selection = num(d, "selection")
                require(selection == 255 or selection < len(registry), "invalid selection")
                selected = list(registry) if selection == 255 else [list(registry)[selection]]
                expected = [(s, i) for s in selected for i in range(1, registry[s][0]+1)]
                modes = {registry[s][1] for s in selected}
                require(d.get("mode") == (next(iter(modes)) if len(modes)==1 else "mixed"), "run mode mismatch")
                require(num(d,"expected") == len(expected) and num(d,"run") == len(runs)+1, "run count/id mismatch")
                current = {"run":num(d,"run"), "selection":selection, "expected":expected,
                           "done":[], "active":None, "elapsed":0}
            elif line.startswith("CASE BEGIN "):
                require(current and current["active"] is None, "unexpected case begin")
                key = (d.get("suite"), num(d,"id"))
                pos = len(current["done"])
                require(pos < len(current["expected"]) and key == current["expected"][pos], "case order/coverage mismatch")
                require(num(d,"run")==current["run"] and d.get("mode")==registry[key[0]][1], "case identity/mode mismatch")
                current["active"] = {"key":key, "before":num(d,"heapBefore"),"clean":False,
                                     "resident":False,"rollback":False,"residentOwner":False,
                                     "saveIsolation":False,"saveOwner":False,
                                     "liveSpawn":False,"liveActive":False,"liveOwner":False,"liveReclaim":False,"turns":[],"lcdRollover":False,"lcdDone":False,"lcdModal":False,"lcdReturn":False,"audioBegin":False,"audioStream":False,"audioClean":False,"audioCold":None,"pdmBegin":False,"pdmStream":False,"pdmClean":False,"pdmSfx":False,"pdmResidentReady":False,"pdmResidentClean":False,
                                     "owner":False,"bsp":False,"replays":[], "scripts":[], "pak":False}
            elif line.startswith(("PAK ", "BSP ", "RUNTIME ", "SCRIPT-SOURCE ", "OWNER ", "RESIDENT ", "RESIDENT-ROLLBACK ", "RESIDENT-OWNER ", "SAVE-ISOLATION ", "SAVE-OWNER ", "LIVE-SPAWN ", "LIVE-ACTIVE ", "LIVE-RECLAIM ", "LIVE-TURN ", "LIVE-OWNER ", "LCD-BEGIN ", "LCD-ROLLOVER ",  "LCD-ENDURANCE ", "LCD-OWNER-BEGIN ", "LCD-OWNER-MODAL ", "LCD-OWNER-RETURN ", "AUDIO-NATIVE-COLD ", "AUDIO-NATIVE-BEGIN ", "AUDIO-NATIVE-STREAM ", "AUDIO-NATIVE-CLEAN ", "PDM-BEGIN ", "PDM-STREAM ",  "PDM-CLEAN ", "PDM-WORKER-BEGIN ", "PDM-LEASE ", "PDM-FIXTURE ", "PDM-ACTIVE-FIXTURE ", "PDM-ACTIVE-TURN ", "PDM-LIVE-TURN ", "PDM-LIVE-MOVE ", "PDM-WORKER-SFX ", "PDM-WORKER-STREAM ", "PDM-WORKER-CLEAN ", "PDM-RESIDENT-READY ", "PDM-RESIDENT-CLEAN ", "CLEAN ", "CASE ")):
                require(current and current["active"], "case record outside case")
                case = current["active"]
                suite, i = case["key"]
                baseline = suite in BASE
                require(not case["clean"] or line.startswith("CASE "), "record after cleanup")
                if line.startswith("PAK "):
                    identity = tuple(num(d,k) for k in ("bytes","entries","dataOffset"))
                    require(not case["pak"] and d.get("identity")=="structural" and identity[0]>identity[2]>0 and identity[1]>0, "bad PAK identity")
                    require(pak is None or pak==identity, "PAK identity changed")
                    pak = identity
                    case["pak"] = True
                elif line.startswith("BSP ") and baseline:
                    require(not case["bsp"] and num(d,"id")==i, "BSP mismatch")
                    witness = tuple(d.get(k,"") for k in ("path","crc","sourceFNV","arena","spawn","angle"))
                    require(witness[0].endswith(".bsp") and HEX.fullmatch(witness[1]) and HEX.fullmatch(witness[2]) and num(d,"arena")>0, "bad BSP witness")
                    num(d,"spawn"); num(d,"angle")
                    require(i not in bsp or bsp[i]==witness, "BSP witness drift")
                    bsp[i]=witness
                    case["bsp"]=True
                elif line.startswith("RUNTIME ") and baseline:
                    require(suite=="runtime_replay" and case["bsp"] and num(d,"map")==i and num(d,"replay")==len(case["replays"])<2, "unexpected runtime replay")
                    fnv=d.get("arenaFNV","")
                    require(HEX.fullmatch(fnv) and (i not in arena or arena[i]==fnv), "arena fingerprint drift")
                    require(num(d,"heap8")>0 and num(d,"largest8")>0, "invalid runtime memory")
                    arena[i]=fnv
                    case["replays"].append(num(d,"replay"))
                elif line.startswith("SCRIPT-SOURCE ") and baseline:
                    require(suite=="runtime_replay" and line.startswith("SCRIPT-SOURCE PASS ") and i in SCRIPT_MAPS and num(d,"map")==i and num(d,"replay")==len(case["scripts"])<2 and d.get("effects")=="NONE", "bad script witness")
                    case["scripts"].append(num(d,"replay"))
                elif line.startswith("OWNER ") and baseline:
                    require(not case["owner"] and num(d,"map")==i and d.get("idle")=="1", "unsafe runtime owner")
                    case["owner"]=True
                elif suite=="resident_rollback" and line.startswith("RESIDENT "):
                    require(not case["resident"] and i<=len(resident_maps) and num(d,"map")==resident_maps[i-1] and d.get("session")=="NOT_STARTED", "invalid resident witness")
                    fnv=d.get("arenaFNV","")
                    require(HEX.fullmatch(fnv) and (resident_maps[i-1] not in arena or arena[resident_maps[i-1]]==fnv), "resident immutable drift")
                    require(num(d,"payload")>0 and num(d,"scriptBytes")>0, "missing resident owners")
                    num(d,"entities"); num(d,"enemies")
                    arena[resident_maps[i-1]]=fnv
                    case["resident"]=True
                elif suite=="resident_rollback" and line.startswith("RESIDENT-ROLLBACK "):
                    require(case["resident"] and not case["rollback"] and line.startswith("RESIDENT-ROLLBACK PASS ") and num(d,"map")==resident_maps[i-1] and all(d.get(k)=="1" for k in ("exactScript","snapshot","rejectedForeign")) and d.get("effects")=="NONE", "invalid resident rollback")
                    case["rollback"]=True
                elif suite=="resident_rollback" and line.startswith("RESIDENT-OWNER "):
                    require(case["rollback"] and not case["residentOwner"] and num(d,"map")==resident_maps[i-1] and d.get("idle")=="1", "invalid resident handback")
                    case["residentOwner"]=True
                elif suite=="save_isolation" and line.startswith("SAVE-ISOLATION "):
                    require(not case["saveIsolation"] and line.startswith("SAVE-ISOLATION PASS ") and num(d,"slot")==i and d.get("namespace")=="CYDTEST" and d.get("legacy")=="disabled" and d.get("userIO")=="0" and all(d.get(k)=="1" for k in ("preview","rename","marker")), "invalid save isolation witness")
                    case["saveIsolation"]=True
                elif suite=="save_isolation" and line.startswith("SAVE-OWNER "):
                    require(case["saveIsolation"] and not case["saveOwner"] and num(d,"slot")==i and d.get("idle")=="1", "invalid save owner handback")
                    case["saveOwner"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners") and line.startswith("LIVE-SPAWN "):
                    map_id, tile, angle = [(9,943,64),(1,904,64)][i-1]
                    fnv=d.get("arenaFNV","")
                    require(not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and fnv=={9:"bc432a0f",1:"c3882516"}[map_id] and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none", "invalid real spawn witness")
                    case["liveSpawn"]=True
                elif suite in ("live_session","live_turn") and line.startswith("LIVE-ACTIVE "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("LIVE-ACTIVE PASS ") and num(d,"map")==[9,1][i-1] and all(d.get(k)=="1" for k in ("session","hud","resident","playerRollback")) and HEX.fullmatch(d.get("frameFNV","")) and d.get("frameFNV")!="00000000" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none", "invalid active session witness")
                    case["liveActive"]=True
                elif suite=="live_turn" and line.startswith("LIVE-TURN "):
                    k=len(case["turns"])
                    require(case["liveActive"] and not case["liveReclaim"] and k<2 and line.startswith("LIVE-TURN PASS ") and num(d,"map")==9 and num(d,"step")==k+1 and num(d,"angle")==[128,64][k] and num(d,"seq")>0 and (k==0 or num(d,"seq")==case["turns"][-1]+1) and HEX.fullmatch(d.get("frameFNV","")) and d.get("frameFNV")!="00000000" and d.get("position")=="stable" and d.get("player")=="exact" and d.get("immutable")=="1" and d.get("queue")=="empty", "invalid live turn")
                    case["turns"].append(num(d,"seq"))
                elif suite=="lcd_endurance" and line.startswith("LCD-BEGIN "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("LCD-BEGIN PASS ") and num(d,"map")==9 and d.get("session")=="1" and d.get("cold")=="1" and d.get("source")=="real-frame" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none", "invalid LCD live start")
                    case["liveActive"]=True
                elif suite=="lcd_endurance" and line.startswith("LCD-ROLLOVER "):
                    require(case["liveActive"] and not case["lcdRollover"] and not case["liveReclaim"] and line.startswith("LCD-ROLLOVER PASS ") and num(d,"frames")==1024 and num(d,"batch")==2 and 4<=num(d,"cached")<=20 and 0<num(d,"partialBeforeClose")<=959, "missing real LCD rollover")
                    case["lcdRollover"]=True
                elif suite=="lcd_endurance" and line.startswith("LCD-ENDURANCE "):
                    require(case["lcdRollover"] and not case["lcdDone"] and not case["liveReclaim"] and line.startswith("LCD-ENDURANCE PASS ") and num(d,"frames")==1155 and num(d,"batch")==2 and num(d,"tail")==131 and num(d,"force")==9 and num(d,"invalid")==1 and 0<num(d,"partial")<=121 and num(d,"bytes")<131*153600 and (131*153600-num(d,"bytes"))%1280==0 and 4*num(d,"partial")<=(131*153600-num(d,"bytes"))//1280<=20*num(d,"partial") and all(d.get(k)=="1" for k in ("coldFull","partialAfter","immutable")) and d.get("player")=="exact" and d.get("position")=="stable", "invalid LCD endurance or invalidation witness")
                    case["lcdDone"]=True
                elif suite=="audio_pdm_resident" and line.startswith("PDM-FIXTURE "):
                    require(i==3 and not case.get("pdmFixture") and not case["pdmResidentReady"] and not case["pdmBegin"] and line.startswith("PDM-FIXTURE PASS ") and num(d,"map")==1 and num(d,"seq")>0 and num(d,"from")==904 and num(d,"to")==872 and num(d,"next")==840 and num(d,"angle")==64 and d.get("worker")=="idle" and num(d,"sourceCommand")==262 and num(d,"opcode")==16 and num(d,"line")==258 and all(num(d,k)==1 for k in ("lineStable","monsterStable","preflight","closed")) and d.get("player")=="exact" and num(d,"active")==0 and 0<num(d,"us")<=2000000 and num(d,"heap")>=61440,"invalid PDM pre-worker fixture")
                    case["pdmFixture"]=num(d,"seq")
                elif suite=="audio_pdm_resident" and line.startswith("PDM-ACTIVE-FIXTURE "):
                    require(i==4 and not case.get("pdmActiveFixture") and not case["pdmResidentReady"] and not case["pdmBegin"] and line.startswith("PDM-ACTIVE-FIXTURE PASS ") and HEX.fullmatch(d.get("playerFNV","")) and num(d,"heap")>=61440 and d.get("worker")=="idle" and num(d,"immutable")==num(d,"closed")==1,"bad active fixture")
                    if d.get("route")=="spawn-north-v1":
                        require(num(d,"map")==10 and 0<=num(d,"steps")<=3 and num(d,"seq")==num(d,"steps") and (num(d,"tile"),num(d,"angle"))==[(665,128),(665,64),(633,64),(601,64)][num(d,"steps")] and num(d,"monsters")==44 and 1<=num(d,"active")<=44 and 0<=num(d,"sprite")<215,"bad Junction-destroyed active route")
                    else:
                        require("route" not in d and num(d,"map")==1 and 1<=num(d,"steps")<=9 and num(d,"seq")>0 and (num(d,"tile"),num(d,"angle"))==[(872,64),(840,64),(840,128),(839,128),(838,128),(838,128),(837,128),(836,128),(835,128)][num(d,"steps")-1] and 1<=num(d,"active")<=30 and 0<=num(d,"sprite")<344,"active route prefix mismatch")
                    case["pdmActiveFixture"]=d
                elif suite=="audio_pdm_resident" and line.startswith("PDM-RESIDENT-READY "):
                    expected_map=num(case["pdmActiveFixture"],"map") if i==4 and case.get("pdmActiveFixture") else (1 if i>=3 else 9)
                    require(not case["pdmResidentReady"] and not case["pdmBegin"] and line.startswith("PDM-RESIDENT-READY PASS ") and num(d,"map")==expected_map and d.get("arenaFNV")=={1:"c3882516",9:"bc432a0f",10:"ce8d49c7"}[expected_map] and HEX.fullmatch(d.get("playerFNV","")) and num(d,"epoch")>0 and num(d,"resident")==1 and d.get("gameplayService")=="paused" and d.get("checkpoint")=="none" and num(d,"rootHeap")==case["before"] and 61440<=num(d,"heapBefore")<num(d,"rootHeap") and num(d,"largest8")>=24576 and num(d,"largestDMA")>=24576,"invalid resident worker admission")
                    case["pdmResidentReady"]=True
                    case["pdmMap"]=expected_map
                    case["pdmResidentHeap"]=num(d,"heapBefore")
                    case["pdmPinned"]=d.get("lease","logical")=="pinned"
                    require(d.get("lease","logical") in ("logical","pinned") and (not case["pdmPinned"] or case["key"][1] in (2,3,4)),"invalid resident pin mode")
                    case["pdmStackPolicy"]=d.get("stackPolicy","legacy")
                    require(case["pdmStackPolicy"] in ("legacy","split-v1") and (case["pdmStackPolicy"]!="split-v1" or case["pdmPinned"]),"invalid PDM runner stack policy")
                    case["pdmEpoch"]=num(d,"epoch")
                    case["pdmWorkload"]=d.get("workload","synthetic")
                    case["pdmTurns"]=[]
                    case["pdmMoves"]=[]
                    case["pdmOrigin"]=int(d.get("fixture","904" if i==3 else "943"))
                    if i==4:
                        f=case.get("pdmActiveFixture")
                        require(f and case["pdmPinned"] and case["pdmStackPolicy"]=="split-v1" and case["pdmWorkload"]=="active-turn" and case["pdmOrigin"]==num(f,"tile") and d["playerFNV"]==f["playerFNV"],"missing active fixture admission")
                    else:
                        require(case["pdmOrigin"]==(872 if case.get("pdmFixture") else (904 if i==3 else 943)) and (not case.get("pdmFixture") or case["pdmWorkload"]=="turn-move-pair"),"missing or mismatched PDM fixture")
                    require(case["pdmWorkload"] in (("active-turn",) if i==4 else ("synthetic","turn-pair","turn-move-pair")) and (case["pdmWorkload"]=="synthetic" or case["pdmPinned"]) and (not case["pdmPinned"] or case["key"][1]!=3 or case["pdmWorkload"] in ("turn-pair","turn-move-pair")) and (case["pdmWorkload"]!="turn-move-pair" or case["key"][1]==3),"invalid PDM workload")
                elif suite in ("audio_pdm_worker","audio_pdm_resident") and line.startswith("PDM-WORKER-BEGIN "):
                    if suite=="audio_pdm_resident":
                        require(case["pdmResidentReady"] and num(d,"heapBefore")==case["pdmResidentHeap"],"worker not charged to resident heap")
                    require(not case["pdmBegin"] and line.startswith("PDM-WORKER-BEGIN PASS ") and num(d,"core")==0 and num(d,"rate")==22050 and num(d,"gain") in ((100,250,300) if suite=="audio_pdm_resident" and case["key"][1] in (2,3,4) else (100,)) and num(d,"dmaCount")== (4 if suite=="audio_pdm_resident" and case["key"][1] in (2,3,4) else 10) and num(d,"dmaFrames")==480 and num(d,"stackBytes")==4096 and num(d,"heapBefore")>=61440 and num(d,"heapBefore")>num(d,"heapTask")>num(d,"heapOpen")>num(d,"heapDriver")>=46080 and num(d,"largest8")>=16384 and num(d,"largestDMA")>=16384 and num(d,"sourceFrames")>=264000,"bad PDM worker admission")
                    case["pdmBegin"]=True
                    case["pdmHeap"]=num(d,"heapBefore")
                    case["pdmCount"]=num(d,"dmaCount")
                    case["pdmGain"]=num(d,"gain")
                elif suite=="audio_pdm_resident" and line.startswith("PDM-LIVE-TURN "):
                    turns=case["pdmTurns"]
                    require(case["pdmWorkload"] in ("turn-pair","turn-move-pair") and case["pdmBegin"] and not case["pdmSfx"] and "pdmLeaseCycles" not in case and len(turns)<2 and line.startswith("PDM-LIVE-TURN PASS ") and num(d,"step")==len(turns)+1 and num(d,"angle")== (128 if not turns else 64) and num(d,"seq")> (turns[-1] if turns else 0) and num(d,"epoch")==case["pdmEpoch"] and 0<num(d,"us")<=2000000 and num(d,"heap")>=46080 and HEX.fullmatch(d.get("frameFNV","")) and HEX.fullmatch(d.get("beforeFNV","")) and d["frameFNV"]!=d["beforeFNV"] and all(d.get(k)=="1" for k in ("playing","immutable","closed")) and d.get("position")=="stable" and d.get("player")=="exact" and d.get("queue")=="empty","invalid PDM concurrent turn")
                    if case["key"][1]==3 or "map" in d:
                        count=30 if case["key"][1]==3 else 0
                        require(num(d,"map")== (1 if count else 9) and num(d,"monsters")==count and num(d,"monsterStable")==1 and 0<=num(d,"activeBefore")<=num(d,"activeAfter")<=count,"bad resident monster rotation witness")
                    require(case["pdmWorkload"]!="turn-move-pair" or not turns or (len(case["pdmMoves"])==2 and num(d,"seq")>case["pdmMoves"][-1][0]),"concurrent move order")
                    if case.get("pdmFixture"):
                        require(num(d,"seq")>case["pdmFixture"] and num(d,"activeBefore")==num(d,"activeAfter")==0,"PDM fixture rotation not isolated")
                    turns.append(num(d,"seq"))
                elif suite=="audio_pdm_resident" and line.startswith("PDM-LIVE-MOVE "):
                    moves=case["pdmMoves"]
                    seq,action,src,dst=num(d,"seq"),num(d,"action"),num(d,"from"),num(d,"to")
                    require(case["pdmWorkload"]=="turn-move-pair" and case["pdmBegin"] and not case["pdmSfx"] and "pdmLeaseCycles" not in case and len(case["pdmTurns"])==1 and len(moves)<2 and line.startswith("PDM-LIVE-MOVE PASS ") and num(d,"step")==len(moves)+1 and num(d,"map")==1 and action in (1,2,9,10) and 0<=src<1024 and 0<=dst<1024 and (abs(src%32-dst%32)+abs(src//32-dst//32))==1 and num(d,"x")==dst%32*64+32 and num(d,"y")==dst//32*64+32 and seq>(moves[-1][0] if moves else case["pdmTurns"][0]) and num(d,"epoch")==case["pdmEpoch"] and 0<num(d,"us")<=2000000 and num(d,"heap")>=46080 and all(d.get(k)=="1" for k in ("playing","monsterStable","empty","closed")) and d.get("player")=="exact" and num(d,"active")==num(d,"events")==0,"invalid concurrent move")
                    require((not moves and src==case["pdmOrigin"]) or (len(moves)==1 and src==moves[0][3] and dst==moves[0][2] and action=={1:2,2:1,9:10,10:9}[moves[0][1]]),"invalid concurrent move return")
                    if case.get("pdmFixture"):
                        require((src,dst,action)==((872,840,10) if not moves else (840,872,9)) and num(d,"lineStable")==1,"wrong PDM reviewed fixture edge")
                    moves.append((seq,action,src,dst))
                elif suite=="audio_pdm_resident" and line.startswith("PDM-ACTIVE-TURN "):
                    f=case.get("pdmActiveFixture")
                    require(i==4 and f and case["pdmBegin"] and not case.get("pdmActiveTurn") and not case["pdmSfx"] and "pdmLeaseCycles" not in case and line.startswith("PDM-ACTIVE-TURN PASS ") and num(d,"map")==num(f,"map") and num(d,"seq")>num(f,"seq") and num(d,"tile")==num(f,"tile") and num(d,"angle")==num(f,"angle") and num(d,"sprite")==num(f,"sprite") and num(d,"activeBefore")==num(f,"active") and num(d,"activeBefore")<=num(d,"activeAfter")<=(44 if num(f,"map")==10 else 30) and num(d,"scheduledAfter")==num(d,"scheduledBefore")+1 and num(d,"attacksAfter")>=num(d,"attacksBefore") and all(HEX.fullmatch(d.get(k,"")) for k in ("posBefore","posAfter","playerFNV")) and (d["posBefore"]!=d["posAfter"] or num(d,"attacksAfter")>num(d,"attacksBefore")) and 0<num(d,"hpAfter")<=num(d,"hpBefore")<=30 and num(d,"epoch")==case["pdmEpoch"] and 0<num(d,"us")<=5000000 and num(d,"heap")>=46080 and all(num(d,k)==1 for k in ("playing","immutable","closed","settled")),"invalid active monster turn")
                    if num(f,"map")==10 and num(d,"attacksAfter")>num(d,"attacksBefore"):
                        require(num(d,"resolved")==num(d,"attacksAfter"),"active attack not resolved")
                    case["pdmActiveTurn"]=True
                elif suite=="audio_pdm_resident" and line.startswith("PDM-LEASE "):
                    require(case.get("pdmPinned") and case["pdmBegin"] and not case["pdmSfx"] and "pdmLeaseCycles" not in case and line.startswith("PDM-LEASE PASS ") and num(d,"epoch")==case["pdmEpoch"] and num(d,"cycles")>=15 and num(d,"refusals")==6 and num(d,"closed")==num(d,"valid")==1,"bad PDM generation pin witness")
                    require(case.get("pdmActiveTurn") if i==4 else (case["pdmWorkload"]=="synthetic" or len(case["pdmTurns"])==2),"missing concurrent gameplay witness")
                    require(case["pdmWorkload"]!="turn-move-pair" or len(case["pdmMoves"])==2,"missing concurrent move pair")
                    case["pdmLeaseCycles"]=num(d,"cycles")
                elif suite in ("audio_pdm_worker","audio_pdm_resident") and line.startswith("PDM-WORKER-SFX "):
                    require(case["pdmBegin"] and not case["pdmSfx"] and line.startswith("PDM-WORKER-SFX PASS ") and num(d,"sent")==num(d,"started")==num(d,"completed")==num(d,"matched")==2 and num(d,"mixed")>0 and num(d,"flashReads")>=2 and num(d,"mainFlashReads")>=15 and 0<num(d,"musicPeak")<=32768 and HEX.fullmatch(d.get("mainFlashFNV","")),"bad PDM worker SFX isolation")
                    if case["pdmGain"] in (250,300):
                        require(0<num(d,"rawPeak")<=32768 and num(d,"musicPeak")>num(d,"rawPeak") and 0<=num(d,"musicLimited")<=264000,"bad boosted music witness")
                        require(num(d,"fontReads")== (num(d,"mainFlashReads") if case["key"][1]==2 else 0) and HEX.fullmatch(d.get("fontFNV","")) and (d.get("fontFNV")!="00000000" if case["key"][1]==2 else d.get("fontFNV")=="00000000"),"bad shared font SD witness")
                    if case.get("pdmPinned"):
                        require(case["pdmGain"] in (250,300) and case.get("pdmLeaseCycles")==num(d,"mainFlashReads"),"missing pin cycles")
                    case["pdmSfx"]=True
                    case["pdmMainFlash"]=num(d,"mainFlashReads")
                elif suite in ("audio_pdm_worker","audio_pdm_resident") and line.startswith("PDM-WORKER-STREAM "):
                    require(case["pdmBegin"] and case["pdmSfx"] and not case["pdmStream"] and num(d,"mainReads")==case["pdmMainFlash"] and line.startswith("PDM-WORKER-STREAM PASS ") and num(d,"submitted")==264000 and num(d,"txBytes")==num(d,"txEvents")*960 and num(d,"txBytes")>=528000 and num(d,"overflow")==num(d,"dmaErrors")==num(d,"shortWrites")==0 and 11700<=num(d,"elapsedMs")<=13500 and 0<num(d,"maxGapUs")<(case["pdmCount"]-1)*480*1000000//22050 and num(d,"stackHwm")>=512 and num(d,"mainBursts")==num(d,"mainReads")>=15 and num(d,"mainMaxBusyUs")>=450000 and HEX.fullmatch(d.get("sourceFNV","")) and HEX.fullmatch(d.get("mainFNV","")),"bad PDM worker continuity")
                    if case.get("pdmStackPolicy")=="split-v1":
                        require(num(d,"runnerHwm")>=1024,"PDM runner stack margin below 1024 bytes")
                    case["pdmStream"]=True
                elif suite in ("audio_pdm_worker","audio_pdm_resident") and line.startswith("PDM-WORKER-CLEAN "):
                    require(case["pdmBegin"] and case["pdmStream"] and not case["pdmClean"] and num(d,"idle")==1 and num(d,"heapBefore")==case["pdmHeap"] and num(d,"heapAfter")+512>=case["pdmHeap"],"bad PDM worker cleanup")
                    case["pdmClean"]=True
                elif suite=="audio_pdm_resident" and line.startswith("PDM-RESIDENT-CLEAN "):
                    require(case["pdmClean"] and not case["pdmResidentClean"] and num(d,"map")==case["pdmMap"] and all(num(d,k)==1 for k in ("workerIdle","worldIdle","baseline","immutable")) and num(d,"rootHeap")==case["before"] and num(d,"heapAfter")+512>=case["before"],"invalid resident worker handback")
                    case["pdmResidentClean"]=True
                elif suite=="audio_pdm" and line.startswith("PDM-BEGIN "):
                    require(not case["pdmBegin"] and line.startswith("PDM-BEGIN PASS ") and num(d,"sourceFrames")>=264704 and num(d,"rate")==22050 and num(d,"gain")==100 and num(d,"gpio")==26 and num(d,"slots")==2 and num(d,"dmaCount")==4 and num(d,"dmaFrames")==256 and num(d,"heapBefore")>=61440 and num(d,"heapDriver")>=46080 and num(d,"largestDMA")>=16384 and d.get("driver")=="legacy-idf44","bad PDM admission")
                    case["pdmBegin"]=True
                    case["pdmHeap"]=num(d,"heapBefore")
                    case["pdmDma"]=num(d,"dmaBefore")
                elif suite=="audio_pdm" and line.startswith("PDM-STREAM "):
                    require(case["pdmBegin"] and not case["pdmStream"] and line.startswith("PDM-STREAM PASS ") and num(d,"submitted")==264704 and num(d,"sourceBytes")==529408 and HEX.fullmatch(d.get("sourceFNV","")) and num(d,"txBytes")==num(d,"txEvents")*1024 and num(d,"txBytes")>=1058816 and 11800<=num(d,"elapsedMs")<=13000 and num(d,"overflow")==num(d,"dmaErrors")==0 and 0<num(d,"nonzero")<=264704 and num(d,"drain")==5,"bad PDM stream")
                    case["pdmStream"]=True
                elif suite=="audio_pdm" and line.startswith("PDM-CLEAN "):
                    require(case["pdmBegin"] and case["pdmStream"] and not case["pdmClean"] and num(d,"idle")==num(d,"ok")==1 and num(d,"heapBefore")==case["pdmHeap"] and num(d,"dmaBefore")==case["pdmDma"] and num(d,"heapAfter")+512>=case["pdmHeap"] and num(d,"dmaAfter")+512>=case["pdmDma"],"bad PDM cleanup")
                    case["pdmClean"]=True
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-COLD "):
                    require(i==1 and not audio_cold_seen and case["audioCold"] is None and not case["audioBegin"] and num(d,"map")==9 and num(d,"mode")==2 and num(d,"retained") in (0,480) and num(d,"heapBefore")-num(d,"heapAfter")==num(d,"retained") and d.get("idle")=="1" and num(d,"frames")>=420000 and num(d,"listenMs")>=20000 and num(d,"mixed")>0 and d.get("recheck")=="required", "invalid cold audio observation")
                    case["audioCold"]=(num(d,"heapAfter"),num(d,"retained"))
                    audio_cold_seen=True
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-BEGIN "):
                    require(not case["audioBegin"] and line.startswith("AUDIO-NATIVE-BEGIN PASS ") and num(d,"map")== (9 if i<=2 else 3) and num(d,"mode")== (2 if i%2 else 1) and (num(d,"sourceFrames")>=457384 if i%2 else num(d,"sourceFrames")==3353363) and num(d,"volume")==100 and num(d,"effectiveVolume")==100 and d.get("checkpoint")=="none" and num(d,"heapBefore")>=61440 and num(d,"heapPlay")>=46080 and num(d,"largestBefore")>=24576 and num(d,"largestPlay")>=16384, "invalid native audio admission")
                    require(audio_cold_seen and (case["audioCold"] is None or num(d,"heapBefore")==case["audioCold"][0]), "cold audio baseline not rechecked")
                    case["audioBegin"]=True
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-STREAM "):
                    require(case["audioBegin"] and not case["audioStream"] and line.startswith("AUDIO-NATIVE-STREAM PASS ") and num(d,"map")== (9 if i<=2 else 3) and num(d,"mode")== (2 if i%2 else 1) and num(d,"frames")>=420000 and num(d,"listenMs")>=20000 and 0<num(d,"nonMid")<=num(d,"frames") and 0<=num(d,"produced")-num(d,"frames")<=16384 and 0<=num(d,"queued")<=16384 and num(d,"bytes")>0 and num(d,"refills")>0 and num(d,"underruns")==num(d,"recoveries")==0 and num(d,"mixed")>0 and d.get("immutable")=="1" and d.get("player")=="exact" and num(d,"effectiveVolume")==100 and 16<=num(d,"musicMin")<128<num(d,"musicMax")<=240 and 0<num(d,"musicEnergy")<=num(d,"produced")*112**2 and 0<num(d,"musicPositive")+num(d,"musicNegative")<=num(d,"produced")*112 and (num(d,"musicPositive")-num(d,"musicNegative"))**2<=num(d,"musicEnergy")*num(d,"produced"), "invalid native audio stream")
                    case["audioStream"]=True
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-CLEAN "):
                    require(case["audioStream"] and not case["audioClean"] and num(d,"map")== (9 if i<=2 else 3) and num(d,"mode")== (2 if i%2 else 1) and all(d.get(k)=="1" for k in ("audioIdle","worldIdle","exact")) and num(d,"heapBefore")==num(d,"heapAfter"), "invalid native audio cleanup")
                    require(num(d,"coldRetained")== (case["audioCold"][1] if case["audioCold"] else 0) and (case["audioCold"] is None or num(d,"heapAfter")==case["audioCold"][0]), "cold audio handback drift")
                    case["audioClean"]=True
                elif suite=="lcd_owners" and line.startswith("LCD-OWNER-BEGIN "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("LCD-OWNER-BEGIN PASS ") and num(d,"map")==9 and d.get("session")=="1" and d.get("cold")=="1" and d.get("source")=="real-frame" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none", "invalid LCD owner start")
                    case["liveActive"]=True
                elif suite=="lcd_owners" and line.startswith("LCD-OWNER-MODAL "):
                    require(case["liveActive"] and not case["lcdModal"] and not case["liveReclaim"] and line.startswith("LCD-OWNER-MODAL PASS ") and num(d,"map")==9 and num(d,"frames")==2 and num(d,"invalid")==1 and d.get("valid")=="0" and d.get("world")=="0" and d.get("player")=="exact" and d.get("position")=="stable", "invalid LCD modal boundary")
                    case["lcdModal"]=True
                elif suite=="lcd_owners" and line.startswith("LCD-OWNER-RETURN "):
                    require(case["lcdModal"] and not case["lcdReturn"] and not case["liveReclaim"] and line.startswith("LCD-OWNER-RETURN PASS ") and num(d,"map")==9 and num(d,"frames")==4 and all(d.get(k)=="1" for k in ("fullReturn","partialAfter","forceUnchanged","rejectedWorldTap","immutable")) and d.get("player")=="exact" and d.get("position")=="stable" and d.get("queue")=="empty", "invalid LCD world return")
                    case["lcdReturn"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners") and line.startswith("LIVE-RECLAIM "):
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")==[9,1][i-1] and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1", "missing clean lazy-owner handback")
                    require(0 < num(d,"heapBefore") <= num(d,"afterWeapon") <= num(d,"afterFont"), "invalid lazy-owner reclamation accounting")
                    case["liveReclaim"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners") and line.startswith("LIVE-OWNER "):
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")==[9,1][i-1] and d.get("idle")=="1" and d.get("root")=="retained", "invalid session handback")
                    case["liveOwner"]=True
                elif line.startswith("CLEAN "):
                    require(not case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"heapBefore")==case["before"] and d.get("memory")=="1", "invalid cleanup")
                    require(num(d,"heapAfter")+512>=case["before"] and num(d,"stackHWM")>0, "memory guard violation")
                    if not current["done"]:
                        current["heapStart"]=case["before"]
                    require(num(d,"heapAfter")+1024>=current["heapStart"], "cumulative memory guard violation")
                    if case.get("pdmStackPolicy")=="split-v1":
                        require(num(d,"stackHWM")>=1024,"PDM runner cleanup stack margin below 1024 bytes")
                    case["clean"]=True
                elif line.startswith("CASE "):
                    require(case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"run")==current["run"], "case result identity/cleanup mismatch")
                    require(d.get("result")=="PASS" and num(d,"reason")==0 and num(d,"ms")<registry[suite][2], "case not PASS or timeout")
                    if baseline:
                        require(case["bsp"] and case["owner"] and (i!=1 or case["pak"]), "missing baseline witnesses")
                        require(case["replays"]==([0,1] if suite=="runtime_replay" else []), "missing replay")
                        require(case["scripts"]==([0,1] if suite=="runtime_replay" and i in SCRIPT_MAPS else []), "missing script witness")
                    if suite=="resident_rollback":
                        require(registry[suite][:2]==(11,"runtime-only") and case["resident"] and case["rollback"] and case["residentOwner"], "missing resident lifecycle witnesses")
                    if suite=="save_isolation":
                        require(registry[suite][:2]==(10,"runtime-only") and case["saveIsolation"] and case["saveOwner"], "missing save isolation witnesses")
                    if suite=="live_session":
                        require(registry[suite][:2]==(2,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"], "missing live session witnesses")
                    if suite=="live_turn":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"] and len(case["turns"])==2,"missing live turn witnesses")
                    if suite=="lcd_endurance":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["lcdRollover"] and case["lcdDone"] and case["liveReclaim"] and case["liveOwner"], "missing LCD endurance lifecycle witnesses")
                    if suite=="audio_pdm_worker":
                        require(registry[suite][:2]==(1,"runtime-only") and case["pdmBegin"] and case["pdmStream"] and case["pdmClean"],"missing PDM worker lifecycle witnesses")
                    if suite=="audio_pdm_resident":
                        require(registry[suite][:2] in ((2,"live-gameplay"),(3,"live-gameplay"),(4,"live-gameplay")) and case["pdmResidentReady"] and case["pdmBegin"] and case["pdmSfx"] and case["pdmStream"] and case["pdmClean"] and case["pdmResidentClean"],"missing resident worker lifecycle witnesses")
                    if suite=="audio_pdm":
                        require(registry[suite][:2]==(1,"runtime-only") and case["pdmBegin"] and case["pdmStream"] and case["pdmClean"],"missing PDM lifecycle witnesses")
                    if suite=="audio_native":
                        require(registry[suite][:2]==(4,"live-gameplay") and case["audioBegin"] and case["audioStream"] and case["audioClean"], "missing native audio lifecycle witnesses")
                    if suite=="lcd_owners":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["lcdModal"] and case["lcdReturn"] and case["liveReclaim"] and case["liveOwner"], "missing LCD owner lifecycle witnesses")
                    current["done"].append(case["key"])
                    current["elapsed"]+=num(d,"ms")
                    current["active"]=None
            elif line.startswith("RUN "):
                require(current and not current["active"] and line.startswith("RUN PASS "), "run failed/incomplete")
                require(current["done"]==current["expected"] and num(d,"run")==current["run"], "run coverage/id mismatch")
                require(num(d,"pass")==num(d,"expected")==len(current["done"]) and all(num(d,k)==0 for k in ("fail","skip","unsafe")), "bad aggregate")
                summary = {"run":current["run"],"selection":current["selection"],"pass":len(current["done"]),
                           "case_ms":current["elapsed"],"suites":dict(collections.Counter(s for s,i in current["done"]))}
                for k in ("heapMin","largestMin","stackMin"):
                    summary[k]=num(d,k)
                    require(summary[k]>0, "invalid run memory")
                runs.append(summary)
                current=None
            elif line.startswith(("ASSERT FAIL", "BOOT FAIL")) or "FAIL" in line.split()[:2]:
                raise ValueError("firmware failure: "+line)
        except (ValueError, KeyError) as e:
            raise ValueError(f"line {n}: {e}") from e
    require(boot and current is None and runs, "empty or truncated capture")
    require(sum(x["selection"]==255 for x in runs)>=min_full, "not enough complete FULL runs")
    executed = {name for run in runs for name in run["suites"]}
    require(all(name in executed for name in required), "required suite registered but not executed")
    return {"status":"PASS", "sha":sha, "profile":profile,
            "registry":registry, "runs":runs, "cases":sum(x["pass"] for x in runs),
            "coverage":"registered suites only"}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("log",type=Path)
    p.add_argument("--sha",required=True)
    p.add_argument("--profile",choices=["normal","inverted"],required=True)
    p.add_argument("--min-full",type=int,default=1)
    p.add_argument("--require-suite",action="append",default=[])
    a=p.parse_args()
    try:
        require(a.min_full>=0,"negative minimum")
        result=parse(a.log.read_text(encoding="utf-8",errors="replace"),a.sha,a.profile,a.min_full,a.require_suite)
    except (ValueError,OSError) as e:
        print(json.dumps({"status":"FAIL","error":str(e)},indent=2))
        return 1
    print(json.dumps(result,indent=2))
    return 0

if __name__=="__main__":
    raise SystemExit(main())
