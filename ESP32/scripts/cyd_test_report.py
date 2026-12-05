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
RES60_BASE = {**BASE, "resident_rollback": (11, "runtime-only"),
              "save_isolation": (10, "runtime-only"), "res60_doors": (4, "runtime-only")}
# Frozen independent P70 physical log, 2 Dec 2026; never derive from candidate.
RES60_DOORS = (
    (3,5,0,15,225,81,2,95,"144/432/144","51f19f0b/e67837ba/51f19f0b","814551c4/71c60142",126,"e1cc1826"),
    (8,3,2,15,406,58,0,95,"80/304/80","c69c7a77/9bc27acb/c69c7a77","9b92ad70/b2b065b0",170,"cec370dd"),
    (10,9,0,15,432,578,2,95,"80/144/80","2b97b697/2bf2206c/2b97b697","7d27236d/f1bfd6b4",120,"ce8d49c7"),
    (12,3,1,15,518,165,0,95,"80/400/80","0ce857c9/d20d797c/0ce857c9","f291f75c/e6c2b89c",132,"1dfcf8c7"),
)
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

def parse(log, sha, profile, min_full=1, required=(), resolution="160x120"):
    require(resolution in ("160x120", "192x144"), "invalid resolution")
    require(SHA.fullmatch(sha), "expected clean 40-character commit SHA")
    registry = {}
    boot = False
    current = None
    runs = []
    pak = None
    bsp = {}
    arena = {}
    resident_maps = [1,2,3,4,5,6,7,8,9,10,12]
    for n, line in enumerate(log.splitlines(), 1):
        try:
            require(not re.search(r"Guru Meditation|panic'ed|Brownout detector was triggered|Task watchdog got triggered", line, re.I), "hardware fault")
            if PREFIX not in line:
                if current and current["active"] and current["active"]["key"][0]=="res60_prime" and "[RES60P1] PRESENT " in line:
                    case=current["active"]
                    case["primeLcd"]=case.get("primeLcd",0)+1
                if boot:
                    require(not re.search(r"\brst:0x|ets Jul 29 2019", line), "unexpected reboot")
                continue
            line = line.split(PREFIX, 1)[1]
            d = fields(line)
            if line.startswith("BOOT "):
                require(not boot and d.get("sha") == sha and d.get("profile") == profile and d.get("ready") == "1", "boot identity/readiness mismatch")
                require(d.get("resolution", "160x120")==resolution, "boot resolution mismatch")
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
                require(d.get("resolution", "160x120")==resolution, "run resolution mismatch")
                hd_base = dict(RES60_BASE)
                if "res60_resident" in registry:
                    hd_base["res60_resident"]=(1,"runtime-only")
                if "res60_entry" in registry:
                    require("res60_resident" in registry, "HD entry requires resident baseline")
                    hd_base["res60_entry"]=(1,"runtime-only")
                if resolution=="192x144" and "res60_prime" in registry:
                    require("res60_prime" in required and set(registry)=={"res60_prime"},
                            "HD prime requires explicit isolated suite selection")
                    hd_base={"res60_prime":(1,"runtime-only")}
                if resolution=="192x144":
                    require(set(registry)==set(hd_base), "RES60 registered-only coverage mismatch")
                else:
                    require("res60_doors" not in registry and "res60_resident" not in registry and "res60_entry" not in registry and "res60_prime" not in registry, "RES60 suite on Classic")
                for name, spec in (hd_base if resolution=="192x144" else BASE).items():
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
                                     "liveSpawn":False,"liveActive":False,"liveOwner":False,"liveReclaim":False,"turns":[],"lcdRollover":False,"lcdDone":False,"lcdModal":False,"lcdReturn":False,
                                     "res60Door":False,"res60Owner":False,"hdResident":False,"hdOwner":False,"hdEntry":False,"hdMove":False,"hdCache":False,"hdEntryOwner":False,
                                     "owner":False,"bsp":False,"replays":[], "scripts":[], "pak":False}
            elif line.startswith(("PAK ", "BSP ", "RUNTIME ", "SCRIPT-SOURCE ", "OWNER ", "RESIDENT ", "RESIDENT-ROLLBACK ", "RESIDENT-OWNER ", "SAVE-ISOLATION ", "SAVE-OWNER ", "LIVE-SPAWN ", "LIVE-ACTIVE ", "LIVE-RECLAIM ", "LIVE-TURN ",  "LIVE-OWNER ", "LCD-BEGIN ", "LCD-ROLLOVER ", "LCD-ENDURANCE ", "LCD-OWNER-BEGIN ", "LCD-OWNER-MODAL ", "LCD-OWNER-RETURN ", "RES60-DOOR ", "RES60-OWNER ", "RES60-RESIDENT ", "RES60-RESIDENT-OWNER ", "RES60-ENTRY ", "RES60-MOVE ", "RES60-CACHE ", "RES60-ENTRY-OWNER ", "RES60-PRIME ", "RES60-PRIME-PHASE ", "RES60-PRIME-PRESENT ", "RES60-PRIME-OWNER ", "CLEAN ", "CASE ")):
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
                elif suite=="res60_prime" and line.startswith("LIVE-SPAWN "):
                    require(not case["liveSpawn"] and num(d,"map")==1 and num(d,"tile")==904 and
                            num(d,"angle")==64 and d.get("arenaFNV")=="c3882516" and
                            d.get("source")=="header" and d.get("entry")=="real" and
                            d.get("checkpoint")=="none", "invalid HD session spawn")
                    case["liveSpawn"]=True
                elif suite=="res60_prime" and line.startswith("RES60-PRIME-PHASE "):
                    phases=case.setdefault("primePhases",[])
                    require(case["liveSpawn"] and not case.get("primePublished") and
                            len(phases)<4 and d.get("phase")==("SMALL-COLD","SMALL-WARM","LARGE-LEARN","LARGE-WARM")[len(phases)] and
                            d.get("raw")=="8dad14a5" and d.get("world")=="3d3c7da5" and
                            d.get("weapon")=="c883cc79" and d.get("top")=="40324299" and
                            all(HEX.fullmatch(d.get(k,"")) and d[k]!="00000000" for k in ("bottom","final")) and
                            d.get("font") in ("PAK","SD") and num(d,"us")>0 and
                            num(d,"present")==num(d,"opens")==num(d,"validations")==0 and
                            case.get("primeLcd",0)==0 and num(d,"large")==int(len(phases)>=2),
                            "invalid HD session cache phase")
                    if d["font"]=="PAK":
                        require(d["bottom"]=="fad33665" and d["final"]=="7ecd9ced","HD PAK frame mismatch")
                    if phases:
                        require(all(d[k]==phases[0][k] for k in ("font","bottom","final")),"HD cache frame drift")
                    if not phases:
                        require(num(d,"stores")>0,"HD cold cache did not learn")
                    if len(phases) in (1,3):
                        require(num(d,"hits")>0 and num(d,"entryHits")>0,"HD warm cache did not reuse")
                    num(d,"reads")
                    phases.append(d)
                elif suite=="res60_prime" and line.startswith("RES60-PRIME-PRESENT "):
                    phases=case.get("primePhases",[])
                    require(len(phases)==4 and not case.get("primePublished") and
                            case.get("primeLcd")==1 and num(d,"map")==1 and num(d,"present")==1 and
                            d.get("frame")==phases[0]["final"] and d.get("root")=="real" and
                            d.get("gameplay")=="NOT_STARTED" and num(d,"heap8")>0 and num(d,"largest8")>0,
                            "invalid final HD publication")
                    case["primePublished"]=True
                elif suite=="res60_prime" and line.startswith("RES60-PRIME "):
                    require(case["liveSpawn"] and case.get("primePublished") and case.get("primeLcd")==1 and
                            d.get("frame")==case["primePhases"][0]["final"] and not case.get("hdPrime") and
                            line.startswith("RES60-PRIME PASS ") and num(d,"map")==1 and
                            d.get("root")==d.get("coordinator")=="real" and d.get("session")=="primed" and
                            d.get("gameplay")=="NOT_STARTED" and num(d,"classicFrame")==0 and
                            d.get("input")=="empty" and d.get("player")=="exact" and
                            num(d,"immutable")==num(d,"idleRepeat")==1 and
                            HEX.fullmatch(d.get("frame","")) and d.get("frame")!="00000000" and
                            num(d,"heap")>0, "invalid HD session priming witness")
                    case["hdPrime"]=True
                elif suite=="res60_prime" and line.startswith("LIVE-RECLAIM "):
                    require(case.get("hdPrime") and not case["liveReclaim"] and num(d,"map")==1 and
                            d.get("weaponIdle")==d.get("fontIdle")=="1" and
                            0<num(d,"heapBefore")<=num(d,"afterWeapon")<=num(d,"afterFont"),
                            "invalid HD prime lazy-owner release")
                    case["liveReclaim"]=True
                elif suite=="res60_prime" and line.startswith("RES60-PRIME-OWNER "):
                    require(case["liveReclaim"] and not case.get("hdPrimeOwner") and num(d,"map")==1 and
                            d.get("root")=="retained" and d.get("idle")=="1" and
                            num(d,"heapBefore")==num(d,"heapAfter")==case["before"],
                            "invalid HD prime owner handback")
                    case["hdPrimeOwner"]=True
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
                elif suite=="res60_doors" and line.startswith("RES60-DOOR "):
                    require(resolution=="192x144" and not case["res60Door"] and line.startswith("RES60-DOOR PASS ") and 1<=i<=len(RES60_DOORS), "invalid RES60 door witness")
                    got=tuple(num(d,k) for k in ("map","event","offset","opcode","line","tile","turn","col")) + tuple(d.get(k,"") for k in ("depth","frame","state")) + (num(d,"bytes"),d.get("arenaFNV",""))
                    require(got==RES60_DOORS[i-1] and d.get("exact")=="1" and d.get("released")=="1" and d.get("gameplay")=="NOT_STARTED", "RES60 frozen door evidence mismatch")
                    case["res60Door"]=True
                elif suite=="res60_doors" and line.startswith("RES60-OWNER "):
                    require(case["res60Door"] and not case["res60Owner"] and num(d,"map")==RES60_DOORS[i-1][0] and d.get("idle")=="1" and d.get("root")=="none", "unsafe RES60 owner")
                    case["res60Owner"]=True
                elif suite=="res60_resident" and line.startswith("RES60-RESIDENT "):
                    frames=d.get("frame","").split("/")
                    require(resolution=="192x144" and i==1 and not case["hdResident"] and line.startswith("RES60-RESIDENT PASS ") and num(d,"map")==1 and num(d,"tile")==904 and num(d,"angle")==64 and d.get("camera")=="544,1840" and d.get("arenaFNV")=="c3882516" and len(frames)==2 and HEX.fullmatch(frames[0]) and frames[0]=="8dad14a5" and frames[0]==frames[1] and d.get("owners")==d.get("player")=="exact" and num(d,"negative")==2 and num(d,"pending")==4 and d.get("gameplay")=="NOT_STARTED", "invalid HD resident witness")
                    case["hdResident"]=True
                elif suite=="res60_resident" and line.startswith("RES60-RESIDENT-OWNER "):
                    require(case["hdResident"] and not case["hdOwner"] and num(d,"map")==1 and d.get("idle")=="1" and d.get("root")=="none", "unsafe HD resident handback")
                    case["hdOwner"]=True
                elif suite=="res60_entry" and line.startswith("RES60-ENTRY "):
                    frames=d.get("frame","").split("/")
                    require(resolution=="192x144" and i==1 and not case["hdEntry"] and line.startswith("RES60-ENTRY PASS ") and num(d,"map")==1 and d.get("source")=="header" and d.get("entry")=="real" and d.get("arenaFNV")=="c3882516" and num(d,"pending")==0 and d.get("turn")=="64/128/64" and d.get("move")=="904/872/904" and d.get("turnCamera")=="560,1824" and d.get("moveCamera")=="544,1776" and d.get("seq")=="1/2" and len(frames)==5 and all(HEX.fullmatch(v) and v!="00000000" for v in frames) and frames[0]==frames[2]==frames[4]=="8dad14a5" and frames[1]=="4700f9f3" and frames[3]=="dbd82939" and d.get("owners")==d.get("rollback")=="exact" and num(d,"negative")==2 and d.get("gameplay")=="NOT_STARTED", "invalid HD entry/action witness")
                    # Only exact historical firmware SHAs predate the base HUD witness.
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a",
                                   "3c71aaeabc3592eb02860e22fe4e7b50561f525f",
                                   "a1141181890775fd1fadbc8e53eeb17d79ec47c5",
                                   "f09ed7f0802bdabd980de9b8dae8f3c3c922efd0",
                                   "7720daa18ba443fe0f58b6506f6e09209d74c0ff",
                                   "92537972849abf673f2e14c8f334bfa2bdfd58e0"):
                        world=d.get("hudWorld","").split("/")
                        hudframe=d.get("hudFrame","").split("/")
                        require(d.get("hud")=="base" and len(world)==2 and world[0]==world[1] and len(hudframe)==2 and hudframe[0]==hudframe[1] and hudframe[0]!="8dad14a5" and all(HEX.fullmatch(v) and v!="00000000" for v in (world[0],hudframe[0],d.get("hudTop",""),d.get("hudBottom",""))) and num(d,"hudNegative")==2 and d.get("hudDirty")=="pending" and d.get("hudPack")=="closed" and num(d,"hudReads")>0, "invalid HD base HUD witness")
                    if d.get("hud")=="base":
                        require(d.get("hudWorld")=="3d3c7da5/3d3c7da5" and d.get("hudTop")=="40324299" and d.get("hudBottom")=="fad33665" and d.get("hudFrame")=="23cbc781/23cbc781" and num(d,"hudReads")==72, "P76 physical HUD golden drift")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a",
                                   "3c71aaeabc3592eb02860e22fe4e7b50561f525f",
                                   "a1141181890775fd1fadbc8e53eeb17d79ec47c5",
                                   "f09ed7f0802bdabd980de9b8dae8f3c3c922efd0",
                                   "7720daa18ba443fe0f58b6506f6e09209d74c0ff",
                                   "92537972849abf673f2e14c8f334bfa2bdfd58e0",
                                   "1a94ba65694e2de279bb138377ebde04501bf549",
                                   "66c9628016eaf543355d35747bc5b0a59d85c20c",
                                   "5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c"):
                        require(d.get("hudOwner")=="retained" and d.get("hudPaint")=="consumed" and d.get("hudRepaint")=="exact" and num(d,"hudOwnerNegative")==2, "invalid HD retained HUD witness")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f"):
                        ww=d.get("weaponWorld","").split("/")
                        wf=d.get("weaponFrame","").split("/")
                        reads=d.get("weaponReads","").split("/")
                        require(d.get("weapon")=="idle" and num(d,"weaponLogical")==242 and num(d,"weaponActual")>0 and d.get("weaponAnchor")=="48,22" and num(d,"weaponPixels")>0 and len(reads)==2 and reads[0].isdigit() and int(reads[0])>0 and reads[1]=="0" and len(ww)==len(wf)==2 and ww[0]==ww[1] and wf[0]==wf[1] and ww[0] not in ("00000000","3d3c7da5") and wf[0] not in ("00000000","23cbc781") and HEX.fullmatch(ww[0]) and HEX.fullmatch(wf[0]) and d.get("weaponHud")=="exact" and num(d,"weaponNegative")==2 and d.get("weaponPack")=="closed", "invalid HD native weapon witness")
                    if d.get("weapon")=="idle":
                        require(num(d,"weaponActual")==610 and num(d,"weaponPixels")==213 and d.get("weaponReads")=="10/0" and d.get("weaponWorld")=="c883cc79/c883cc79" and d.get("weaponFrame")=="7ecd9ced/7ecd9ced", "P78 physical weapon golden drift")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f"):
                        require(d.get("publishRoute")=="native" and num(d,"publishCompose")==0 and num(d,"publishCount")==1 and num(d,"publishNegative")==2 and num(d,"publishSuppressed")==0 and num(d,"composeUs")>0 and num(d,"publishUs")>=num(d,"presentUs")>0, "invalid HD native frame publication witness")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f","6aaa427938ed9219b32167e6c490b0c605e2c10e","07850a2b34003a49ffafdc8957076a2e3b73495a","6bcaf4673b1d7ae98c040f51b1490af1e0af136b","1396b7a3b55d531c762564518d986cf2fb66bdf7"):
                        require(d.get("resourceProjection")=="consumed" and 0<=num(d,"resourceIndex")<344 and num(d,"resourceType") in (3,4,5,6,16) and num(d,"resourcePixels")>0 and d.get("resourceHidden")=="0/1/0" and d.get("resourceHud")=="exact" and d.get("resourceOwners")=="exact" and num(d,"resourcePresent")==2 and num(d,"resourceNegative")==1, "invalid HD consumed resource witness")
                        for key,baseline in (("resourceRaw","8dad14a5"),("resourceWorld","3d3c7da5"),("resourceFrame","7ecd9ced")):
                            values=d.get(key,"").split("/")
                            require(len(values)==3 and values[0]==values[2]==baseline and HEX.fullmatch(values[1]) and values[1] not in ("00000000",baseline), "invalid HD resource projection "+key)
                    if d.get("resourceProjection")=="consumed":
                        require(num(d,"resourceIndex")==99 and num(d,"resourceType")==3 and num(d,"resourcePixels")==133 and d.get("resourceRaw")=="8dad14a5/d22b3f57/8dad14a5" and d.get("resourceWorld")=="3d3c7da5/e0243a57/3d3c7da5" and d.get("resourceFrame")=="7ecd9ced/f92ebb33/7ecd9ced", "P80 physical resource golden drift")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f","6aaa427938ed9219b32167e6c490b0c605e2c10e","07850a2b34003a49ffafdc8957076a2e3b73495a","6bcaf4673b1d7ae98c040f51b1490af1e0af136b","1396b7a3b55d531c762564518d986cf2fb66bdf7","7b0212644079c62c3affc17bec38a67a3af71d7e","04ed928a3f7ad957645589f6b04819d862d27a4f","b1b55092c9322f4f786c9da65dde8cd2316d9396"):
                        require(d.get("hdTurn")=="native" and num(d,"hdTurnSeq")==3 and d.get("hdTurnAngle")=="64/128/64" and d.get("hdTurnRaw")=="8dad14a5/4700f9f3/8dad14a5" and d.get("hdTurnWorld")=="3d3c7da5/e48151f3/3d3c7da5" and d.get("hdTurnTop")=="40324299" and d.get("hdTurnOwners")=="exact" and num(d,"hdTurnPresent")==2 and num(d,"hdTurnUs")>0, "invalid HD full native turn witness")
                        for key,baseline in (("hdTurnWeapon","c883cc79"),("hdTurnBottom","fad33665"),("hdTurnFrame","7ecd9ced")):
                            values=d.get(key,"").split("/")
                            require(len(values)==3 and values[0]==values[2]==baseline and HEX.fullmatch(values[1]) and values[1] not in ("00000000",baseline), "invalid HD full turn "+key)
                    if d.get("hdTurn")=="native":
                        require(d.get("hdTurnWeapon")=="c883cc79/f8121d4f/c883cc79" and d.get("hdTurnBottom")=="fad33665/6475d944/fad33665" and d.get("hdTurnFrame")=="7ecd9ced/990bf59e/7ecd9ced", "P81 physical full turn golden drift")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f","6aaa427938ed9219b32167e6c490b0c605e2c10e","07850a2b34003a49ffafdc8957076a2e3b73495a","6bcaf4673b1d7ae98c040f51b1490af1e0af136b","1396b7a3b55d531c762564518d986cf2fb66bdf7","7b0212644079c62c3affc17bec38a67a3af71d7e","04ed928a3f7ad957645589f6b04819d862d27a4f","b1b55092c9322f4f786c9da65dde8cd2316d9396","a62ed6fa32a4824880e7d946246a702b086f1097","d7afd8f321a3ea8bd24d22ba80e5937e2a381fe3"):
                        require(d.get("hdInput")=="panel-mapped" and d.get("hdInputPanel")=="54,119" and d.get("hdInputLogical")=="26,59" and num(d,"hdInputZones")==13 and num(d,"hdInputSamples")==28 and num(d,"hdInputNegative")==7 and num(d,"hdInputBusy")==1, "invalid HD panel input witness")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f","6aaa427938ed9219b32167e6c490b0c605e2c10e","07850a2b34003a49ffafdc8957076a2e3b73495a","6bcaf4673b1d7ae98c040f51b1490af1e0af136b","1396b7a3b55d531c762564518d986cf2fb66bdf7","7b0212644079c62c3affc17bec38a67a3af71d7e","04ed928a3f7ad957645589f6b04819d862d27a4f","b1b55092c9322f4f786c9da65dde8cd2316d9396","a62ed6fa32a4824880e7d946246a702b086f1097","d7afd8f321a3ea8bd24d22ba80e5937e2a381fe3","35c87dc65f490afd358026a7d66e85e78b87ab09","9f5d768b285b0a2dcedf0f9df1c83f6465ea3890"):
                        require(case.get("hdMove"), "missing HD full native MOVE witness")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f","3818402622966f81316c1544f5e4a2b652803f59","8109c958f4ec601eb0255ce6aa453c874c94cc0b","8f5bbd3dcd43f86a322bca45da97a0f2d98b517f","6aaa427938ed9219b32167e6c490b0c605e2c10e","07850a2b34003a49ffafdc8957076a2e3b73495a","6bcaf4673b1d7ae98c040f51b1490af1e0af136b","1396b7a3b55d531c762564518d986cf2fb66bdf7","7b0212644079c62c3affc17bec38a67a3af71d7e","04ed928a3f7ad957645589f6b04819d862d27a4f","b1b55092c9322f4f786c9da65dde8cd2316d9396","a62ed6fa32a4824880e7d946246a702b086f1097","d7afd8f321a3ea8bd24d22ba80e5937e2a381fe3","35c87dc65f490afd358026a7d66e85e78b87ab09","9f5d768b285b0a2dcedf0f9df1c83f6465ea3890","f07e73e9584c5405a9d5fff2faba571a1cdc0801","e9640dff53ec48ca047dc082903f89ca09c2ccb5","1e02b3177b32f0e61b91ff999bae7ebe62b6f23c","0dda7f7c4a43e1242d1a22012a9c2afab36f95a4","83202ed7e096b452117f3f70e648730ed1a4319a","ea162080c0ad8a6afc03ee446064e06256bc7fbc"):
                        require(case.get("hdCache"), "missing HD flash resident cache witness")
                    case["hdEntry"]=True
                elif suite=="res60_entry" and line.startswith("RES60-MOVE "):
                    require(not case.get("hdMove") and not case["hdEntry"] and line.startswith("RES60-MOVE PASS "), "duplicate or invalid HD MOVE witness")
                    require(d.get("hdMove")=="native" and num(d,"hdMoveSeq")==4 and d.get("hdMovePanel")=="160,66" and d.get("hdMoveLogical")=="80,32" and d.get("hdMoveTile")=="904/872/904" and d.get("hdMoveCamera")=="544,1776" and d.get("hdMoveRaw")=="8dad14a5/dbd82939/8dad14a5" and d.get("hdMoveWorld")=="3d3c7da5/15333f39/3d3c7da5" and d.get("hdMoveTop")=="40324299" and d.get("hdMoveBottom")=="fad33665" and d.get("hdMoveOwners")=="exact" and d.get("hdMoveLease")=="1/0" and num(d,"hdMoveNegative")==4 and num(d,"hdMovePresent")==2 and num(d,"hdMoveUs")>0, "invalid HD full native MOVE witness")
                    for key,baseline in (("hdMoveWeapon","c883cc79"),("hdMoveFrame","7ecd9ced")):
                        values=d.get(key,"").split("/")
                        require(len(values)==3 and values[0]==values[2]==baseline and HEX.fullmatch(values[1]) and values[1] not in ("00000000",baseline), "invalid HD full MOVE "+key)
                    require(d.get("hdMoveWeapon")=="c883cc79/a374253d/c883cc79" and d.get("hdMoveFrame")=="7ecd9ced/94556239/7ecd9ced", "P83a physical MOVE golden drift")
                    case["hdMove"]=True
                elif suite=="res60_entry" and line.startswith("RES60-CACHE "):
                    require(case.get("hdMove") and not case.get("hdCache") and not case["hdEntry"] and line.startswith("RES60-CACHE PASS "), "invalid HD cache witness order")
                    require(d.get("hdCache")=="flash-resident" and num(d,"hdCachePhases")==4 and num(d,"hdCacheLargeDelta")==0 and num(d,"hdCachePresent")==0 and num(d,"hdCacheReleased")==1, "invalid HD cache contract")
                    font=d.get("hdCacheFont")
                    frame=d.get("hdCacheFrame","")
                    bottom=d.get("hdCacheBottom","")
                    require(font in ("SD","PAK") and d.get("hdCacheTop")=="40324299" and HEX.fullmatch(frame) and frame!="00000000" and HEX.fullmatch(bottom) and bottom!="00000000", "HD font-dependent pixels")
                    require(d.get("hdCacheFrameRepeat")=="/".join([frame]*4) and d.get("hdCacheRestore")=="7ecd9ced" and num(d,"hdCacheFontIdle")==1, "HD cache font/frame handback")
                    if font=="PAK":
                        require(frame=="7ecd9ced" and bottom=="fad33665", "HD cache PAK golden drift")
                    def cache_values(key,count):
                        values=d.get(key,"").split("/")
                        require(len(values)==count and all(x.isdigit() for x in values), "invalid HD cache "+key)
                        return [int(x) for x in values]
                    heap=cache_values("hdCacheHeap",3)
                    require(num(d,"hdCacheOwner")>0 and heap[0]==heap[2] and heap[0]-heap[1]>=num(d,"hdCacheOwner"), "HD cache heap drift")
                    require(all(x>0 for x in cache_values("hdCacheUs",4)), "HD cache phase timings")
                    cache_values("hdCacheReads",4)
                    hits=cache_values("hdCacheHits",4)
                    require(hits[1]>0 and hits[3]>0 and num(d,"hdCacheColdStores")>0 and all(x>0 for x in cache_values("hdCacheWarmEntry",2)), "HD cache reuse missing")
                    case["hdCache"]=True
                elif suite=="res60_entry" and line.startswith("RES60-ENTRY-OWNER "):
                    require(case["hdEntry"] and not case["hdEntryOwner"] and num(d,"map")==1 and d.get("idle")=="1" and d.get("root")=="none", "unsafe HD entry handback")
                    if sha!="9f96a7656090a2a6ea72bbafe7d2712130d6498a":
                        require(d.get("crateIdle")=="1" and num(d,"heapBefore")==num(d,"heapAfter")==case["before"], "HD entry crate/heap handback not exact")
                    if sha not in ("9f96a7656090a2a6ea72bbafe7d2712130d6498a","3c71aaeabc3592eb02860e22fe4e7b50561f525f","a1141181890775fd1fadbc8e53eeb17d79ec47c5","f09ed7f0802bdabd980de9b8dae8f3c3c922efd0","7720daa18ba443fe0f58b6506f6e09209d74c0ff","92537972849abf673f2e14c8f334bfa2bdfd58e0","1a94ba65694e2de279bb138377ebde04501bf549","66c9628016eaf543355d35747bc5b0a59d85c20c","5c1d020fbda3e5c1c6bee8d84fabdb2d7655184c","a8c91365d29f7942fbbd4e22dba49bf840c75288","24987c562fa18542197c94e9ea22c8f54b35de2f"):
                        require(d.get("weaponIdle")=="1", "HD weapon owner retained")
                    case["hdEntryOwner"]=True
                elif line.startswith("CLEAN "):
                    require(not case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"heapBefore")==case["before"] and d.get("memory")=="1", "invalid cleanup")
                    require(num(d,"heapAfter")+512>=case["before"] and num(d,"stackHWM")>0, "memory guard violation")
                    if suite=="res60_entry" and sha!="9f96a7656090a2a6ea72bbafe7d2712130d6498a":
                        require(num(d,"heapAfter")==case["before"], "HD entry CLEAN heap not exact")
                    if not current["done"]:
                        current["heapStart"]=case["before"]
                    require(num(d,"heapAfter")+1024>=current["heapStart"], "cumulative memory guard violation")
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
                    if suite=="lcd_owners":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["lcdModal"] and case["lcdReturn"] and case["liveReclaim"] and case["liveOwner"], "missing LCD owner lifecycle witnesses")
                    if suite=="res60_doors":
                        require(case["res60Door"] and case["res60Owner"], "missing RES60 door/owner witnesses")
                    if suite=="res60_resident":
                        require(case["hdResident"] and case["hdOwner"], "missing HD resident witnesses")
                    if suite=="res60_entry":
                        require(case["hdEntry"] and case["hdEntryOwner"], "missing HD entry witnesses")
                    if suite=="res60_prime":
                        require(case.get("hdPrime") and case.get("hdPrimeOwner") and case.get("primeLcd")==1,
                                "missing HD prime witnesses")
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
    return {"status":"PASS", "sha":sha, "profile":profile, "resolution":resolution,
            "registry":registry, "runs":runs, "cases":sum(x["pass"] for x in runs),
            "coverage":"registered suites only"}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("log",type=Path)
    p.add_argument("--sha",required=True)
    p.add_argument("--profile",choices=["normal","inverted"],required=True)
    p.add_argument("--resolution",choices=["160x120","192x144"],default="160x120")
    p.add_argument("--min-full",type=int,default=1)
    p.add_argument("--require-suite",action="append",default=[])
    a=p.parse_args()
    try:
        require(a.min_full>=0,"negative minimum")
        result=parse(a.log.read_text(encoding="utf-8",errors="replace"),a.sha,a.profile,a.min_full,a.require_suite,a.resolution)
    except (ValueError,OSError) as e:
        print(json.dumps({"status":"FAIL","error":str(e)},indent=2))
        return 1
    print(json.dumps(result,indent=2))
    return 0

if __name__=="__main__":
    raise SystemExit(main())
