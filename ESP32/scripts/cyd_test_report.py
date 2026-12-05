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
    storage_seen = False
    reload_seen = False
    pickup_seen = False
    crate_seen = False
    monster_seen = False
    pak = None
    bsp = {}
    arena = {}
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
                                     "liveSpawn":False,"liveActive":False,"liveOwner":False,"liveReclaim":False,"turns":[],"lcdRollover":False,"lcdDone":False,"lcdModal":False,"lcdReturn":False,"missionResource":False,"missionDynamic":False,"missionFinal":False,"missionStorageStage":0,"missionReloadStage":0,"pickupStage":0,"pickupTile":0,"pickupSeq":0,"pickupOrigin":0,"crateSprite":-1,"secretFixture":False,"secretCommand":False,"secretLine":-1,"secretFNV":"","monsterVisibility":False,"monsterHp":0,"monsterShots":0,"monsterRng":0,
                                     "owner":False,"bsp":False,"replays":[], "scripts":[], "pak":False}
            elif line.startswith(("PAK ", "BSP ", "RUNTIME ", "SCRIPT-SOURCE ", "OWNER ", "RESIDENT ", "RESIDENT-ROLLBACK ", "RESIDENT-OWNER ", "SAVE-ISOLATION ", "SAVE-OWNER ", "LIVE-SPAWN ", "LIVE-ACTIVE ", "LIVE-RECLAIM ", "LIVE-TURN ", "LIVE-OWNER ", "LCD-BEGIN ", "LCD-ROLLOVER ",  "LCD-ENDURANCE ", "LCD-OWNER-BEGIN ", "LCD-OWNER-MODAL ", "LCD-OWNER-RETURN ", "MISSION-RESOURCE ", "MISSION-DYNAMIC ", "MISSION-FINAL ", "MISSION-V12 ", "MISSION-REJECT ", "MISSION-V11 ", "MISSION-UPGRADE ", "MISSION-STORAGE ", "MISSION-RELOAD-SAVE ", "MISSION-RELOAD-LOAD ",  "MISSION-RELOAD-ACTIVE ", "MISSION-PICKUP-SEED ", "MISSION-PICKUP-MOVE ", "MISSION-CRATE-ARM ", "MISSION-CRATE-HIT ",  "MISSION-CRATE-MOVE ",   "MISSION-SECRET ", "MISSION-SECRET-COMMAND ", "MISSION-SECRET-LIVE-ARM ", "MISSION-SECRET-LIVE ", "MISSION-MONSTER-VISIBILITY ", "MISSION-MONSTER-ARM ", "MISSION-MONSTER-HIT ",  "MISSION-MONSTER-FINAL ", "MISSION-MONSTER-SAVE ", "MISSION-MONSTER-LOAD ", "MISSION-MONSTER-RESUME ", "CLEAN ", "CASE ")):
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
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners","mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-SPAWN "):
                    map_id, tile, angle = (9,943,64) if suite=="mission_reload" else [(9,943,64),(1,904,64)][i-1]
                    fnv=d.get("arenaFNV","")
                    source="header"
                    if suite in ("mission_monster","mission_secret"):
                        map_id=1
                    if suite in ("mission_pickup","mission_crate","mission_monster"):
                        tile=num(d,"tile")
                        pair=num(d,"pairTile")
                        require(0<=tile<1024 and 0<=pair<1024 and abs(tile%32-pair%32)+abs(tile//32-pair//32)==1, "invalid pickup pair")
                        case["pickupOrigin"]=tile
                        case["pickupTile"]=pair
                        source="fixture-pair"
                        if suite=="mission_monster":
                            source="fixture-monster"
                            angle=num(d,"angle")
                            require(angle in (0,64,128,192) and pair-tile=={0:1,64:-32,128:-1,192:32}[angle] and 0<=num(d,"monsterSprite")<344,"invalid monster placement")
                            case["crateSprite"]=num(d,"monsterSprite")
                        if suite=="mission_crate":
                            source="fixture-crate"
                            angle=num(d,"angle")
                            require(angle in (0,64,128,192) and pair-tile=={0:1,64:-32,128:-1,192:32}[angle] and num(d,"crateSprite")<48,"invalid crate placement")
                            case["crateSprite"]=num(d,"crateSprite")
                    if suite=="mission_secret":
                        tile=num(d,"tile"); pair=num(d,"pairTile"); angle=num(d,"angle")
                        require(0<=tile<1024 and 0<=pair<1024 and angle in (0,64,128,192) and pair-tile=={0:1,64:-32,128:-1,192:32}[angle] and abs(tile%32-pair%32)+abs(tile//32-pair//32)==1 and 0<=num(d,"event")<93 and 1<=num(d,"secrets")<=min(6,num(d,"doors")) and num(d,"doors")<=8,"invalid secret placement")
                        source="fixture-secret"
                        case["pickupTile"]=pair
                        case["secretEvent"]=num(d,"event")
                        case["secretDoors"]=num(d,"doors")
                        case["secretCount"]=num(d,"secrets")
                    require(not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and fnv=={9:"bc432a0f",1:"c3882516"}[map_id] and (map_id not in arena or arena[map_id]==fnv) and d.get("source")==source and d.get("entry")=="real" and d.get("checkpoint")=="none", "invalid real spawn witness")
                    case["liveSpawn"]=True
                elif suite in ("live_session","live_turn") and line.startswith("LIVE-ACTIVE "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("LIVE-ACTIVE PASS ") and num(d,"map")== (1 if suite in ("mission_monster","mission_secret") else 9 if suite=="mission_reload" else [9,1][i-1]) and all(d.get(k)=="1" for k in ("session","hud","resident","playerRollback")) and HEX.fullmatch(d.get("frameFNV","")) and d.get("frameFNV")!="00000000" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none", "invalid active session witness")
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
                elif suite=="mission_stats" and line.startswith("MISSION-RESOURCE "):
                    require(case["liveSpawn"] and not case["missionResource"] and not case["liveReclaim"] and line.startswith("MISSION-RESOURCE PASS ") and num(d,"accepted")==8 and num(d,"refused")==4 and num(d,"rollbackCount")==6 and d.get("restored")=="1", "invalid mission resource fixture")
                    case["missionResource"]=True
                elif suite=="mission_stats" and line.startswith("MISSION-DYNAMIC "):
                    require(case["missionResource"] and not case["missionDynamic"] and not case["liveReclaim"] and line.startswith("MISSION-DYNAMIC PASS ") and num(d,"spawned")==12 and num(d,"picked")==11 and num(d,"slots")==8 and d.get("legacyUnknown")=="1" and d.get("restored")=="1", "invalid mission dynamic fixture")
                    case["missionDynamic"]=True
                elif suite=="mission_stats" and line.startswith("MISSION-FINAL "):
                    require(case["missionDynamic"] and not case["missionFinal"] and not case["liveReclaim"] and line.startswith("MISSION-FINAL PASS ") and num(d,"map")==9 and d.get("player")=="exact" and d.get("drops")=="exact" and d.get("immutable")=="1" and d.get("queue")=="empty" and d.get("checkpoint")=="none", "invalid mission restoration")
                    case["missionFinal"]=True
                    case["liveActive"]=True
                elif suite=="mission_storage" and line.startswith(("MISSION-V12 ","MISSION-REJECT ","MISSION-V11 ","MISSION-UPGRADE ","MISSION-STORAGE ")):
                    stage=case["missionStorageStage"]
                    expected=[
                        ("MISSION-V12 PASS ",{"bytes":"5604","picked":"1","code":"2","restore":"exact","atomic":"1"}),
                        ("MISSION-REJECT PASS ",{"v11Padding":"1","crc":"1"}),
                        ("MISSION-V11 PASS ",{"bytes":"5604","history":"unknown","restore":"exact","source":"generated"}),
                        ("MISSION-UPGRADE PASS ",{"version":"12","bytes":"5604","history":"unknown","restore":"exact"}),
                        ("MISSION-STORAGE PASS ",{"map":"9","slot":"10","namespace":"CYDTEST","player":"exact","drops":"exact","immutable":"1","queue":"empty","removed":"1","userIO":"0","load":"section-only"})]
                    require(case["liveSpawn"] and not case["liveReclaim"] and stage<len(expected) and line.startswith(expected[stage][0]) and all(d.get(k)==v for k,v in expected[stage][1].items()), "invalid mission storage witness")
                    case["missionStorageStage"]+=1
                    if stage==4:
                        case["liveActive"]=True
                elif suite=="mission_pickup" and line.startswith("MISSION-PICKUP-SEED "):
                    require(case["liveSpawn"] and case["pickupStage"]==0 and line.startswith("MISSION-PICKUP-SEED PASS ") and num(d,"map")==9 and num(d,"tile")==case["pickupTile"] and num(d,"seq")>0 and d.get("serial")=="1" and d.get("picked")=="0" and d.get("credits")=="5" and d.get("source")=="synthetic-drop", "invalid pickup seed")
                    case["pickupTile"]=num(d,"tile")
                    case["pickupSeq"]=num(d,"seq")
                    case["pickupStage"]=1
                elif suite=="mission_pickup" and line.startswith("MISSION-PICKUP-MOVE "):
                    stage=case["pickupStage"]
                    require(1<=stage<=3 and not case["liveReclaim"] and line.startswith("MISSION-PICKUP-MOVE PASS ") and num(d,"map")==9 and num(d,"step")==stage and num(d,"seq")==case["pickupSeq"]+stage-1 and num(d,"tile")== (case["pickupOrigin"] if stage==2 else case["pickupTile"]) and all(d.get(k)==v for k,v in {"picked":"1","bsp":"0","creditDelta":"5","serial":"1","taken":"1","immutable":"1","queue":"empty","script":"exact","sound":"off"}.items()), "invalid pickup move")
                    case["pickupStage"]+=1
                    if stage==3: case["liveActive"]=True
                elif suite=="mission_crate" and line.startswith(("MISSION-CRATE-ARM ","MISSION-CRATE-HIT ","MISSION-CRATE-MOVE ")):
                    stage=case["pickupStage"]
                    require(case["liveSpawn"] and not case["liveReclaim"] and num(d,"map")==9 and num(d,"sprite")==case["crateSprite"],"invalid crate identity")
                    if stage==0:
                        require(line.startswith("MISSION-CRATE-ARM PASS ") and num(d,"tile")==case["pickupTile"] and num(d,"seq")>0 and all(d.get(k)==v for k,v in {"source":"bsp","rng":"fixture-no-refill","weapon":"2","bsp":"0","dynamic":"0"}.items()),"invalid crate arm")
                        case["pickupSeq"]=num(d,"seq")
                    elif stage==1:
                        require(line.startswith("MISSION-CRATE-HIT PASS ") and num(d,"seq")==case["pickupSeq"] and num(d,"tile")==case["pickupOrigin"] and num(d,"def")==96 and all(d.get(k)==v for k,v in {"transformed":"1","bsp":"0","dynamic":"0","ammoDelta":"1","creditDelta":"0","rngBytes":"3","immutable":"1","script":"exact"}.items()),"invalid crate hit")
                    else:
                        require(2<=stage<=4 and line.startswith("MISSION-CRATE-MOVE PASS ") and num(d,"step")==stage-1 and num(d,"seq")==case["pickupSeq"]+stage-1 and num(d,"tile")== (case["pickupOrigin"] if stage==3 else case["pickupTile"]) and all(d.get(k)==v for k,v in {"bsp":"1","dynamic":"0","creditDelta":"5","ammoDelta":"1","consumed":"1","rngBytes":"3","immutable":"1","script":"exact","queue":"empty"}.items()),"invalid crate pickup")
                        if stage==4: case["liveActive"]=True
                    case["pickupStage"]+=1
                elif suite=="mission_secret" and line.startswith(("MISSION-SECRET-LIVE-ARM ","MISSION-SECRET-LIVE ")):
                    require(case["liveSpawn"] and not case["liveReclaim"] and num(d,"map")==1 and num(d,"event")==case["secretEvent"] and num(d,"tile")==case["pickupTile"] and num(d,"doors")==case["secretDoors"] and num(d,"total")==6,"invalid live secret identity")
                    if line.startswith("MISSION-SECRET-LIVE-ARM PASS "):
                        require(case["pickupStage"]==0 and num(d,"secrets")==case["secretCount"] and num(d,"initial")==0 and num(d,"seq")>0 and d.get("source")=="filtered-bsp-select","invalid secret arm")
                        case["pickupSeq"]=num(d,"seq")
                        case["pickupStage"]=1
                    else:
                        require(case["pickupStage"]==1 and line.startswith("MISSION-SECRET-LIVE PASS ") and num(d,"found")==case["secretCount"] and num(d,"seq")==case["pickupSeq"] and HEX.fullmatch(d.get("fnv","")) and all(d.get(k)==v for k,v in {"xpDelta":"5","lines":"exact","script":"expected","locks":"exact","pose":"exact","ammo":"exact","repeat":"exact","queue":"empty","animation":"settled","immutable":"1"}.items()),"invalid live secret commit")
                        case["pickupStage"]=2
                        case["liveActive"]=True
                elif suite=="mission_monster" and line.startswith("MISSION-SECRET "):
                    require(case["liveSpawn"] and not case["secretFixture"] and not case["monsterVisibility"] and not case["liveReclaim"] and case["pickupStage"]==0 and line.startswith("MISSION-SECRET PASS ") and 0<num(d,"total")<=480 and num(d,"all")==num(d,"total") and 0<=num(d,"line")<480 and 0<=num(d,"ordinary")<480 and num(d,"line")!=num(d,"ordinary") and all(d.get(k)==v for k,v in {"map":"1","initial":"0","ordinaryOnly":"0","opened":"1","duplicate":"1","closed":"0","reopened":"1","markAll":"1","suppressed":"1","rollback":"exact","locked":"exact","player":"exact","script":"exact","topology":"exact","immutable":"1","source":"line-fixture"}.items()),"invalid secret line witness")
                    case["secretFixture"]=True
                elif suite=="mission_monster" and line.startswith("MISSION-MONSTER-VISIBILITY "):
                    require(case["secretFixture"] and case["liveSpawn"] and not case["monsterVisibility"] and case["pickupStage"]==0 and not case["liveReclaim"] and line.startswith("MISSION-MONSTER-VISIBILITY PASS ") and num(d,"sprite")==case["crateSprite"] and all(d.get(k)==v for k,v in {"map":"1","total":"30","dead":"0","hidden":"1","alive":"1","linked":"0","source":"topology-fixture","rollback":"exact","records":"exact","player":"exact","script":"exact","immutable":"1"}.items()),"invalid monster visibility witness")
                    case["monsterVisibility"]=True
                elif suite=="mission_monster" and line.startswith(("MISSION-MONSTER-ARM ","MISSION-MONSTER-HIT ","MISSION-MONSTER-FINAL ")):
                    stage=case["pickupStage"]
                    require(case["liveSpawn"] and not case["liveReclaim"] and num(d,"map")==1 and num(d,"sprite")==case["crateSprite"] and num(d,"total")==30,"invalid monster identity")
                    if stage==0:
                        require(case["monsterVisibility"] and line.startswith("MISSION-MONSTER-ARM PASS ") and num(d,"tile")==case["pickupTile"] and num(d,"seq")>0 and 0<num(d,"hp")<=255 and all(d.get(k)==v for k,v in {"dead":"0","ammo":"8","source":"bsp","rng":"fixture-no-refill"}.items()),"invalid monster arm")
                        case["monsterHp"]=num(d,"hp")
                        case["pickupSeq"]=num(d,"seq")
                        case["pickupStage"]=1
                    elif stage==1:
                        shot=case["monsterShots"]+1
                        hp=num(d,"hpAfter")
                        require(line.startswith("MISSION-MONSTER-HIT PASS ") and 1<=shot<=4 and num(d,"shot")==shot and num(d,"seq")==case["pickupSeq"]+shot-1 and num(d,"hpBefore")==case["monsterHp"] and 0<=hp<case["monsterHp"] and num(d,"dead")==int(hp==0) and num(d,"ammo")==8-shot and case["monsterRng"]<num(d,"rngBytes")<127 and d.get("immutable")=="1" and d.get("script")=="exact","invalid monster hit")
                        case["monsterHp"]=hp
                        case["monsterShots"]=shot
                        case["monsterRng"]=num(d,"rngBytes")
                        if hp==0: case["pickupStage"]=2
                    else:
                        require(stage==2 and line.startswith("MISSION-MONSTER-FINAL PASS ") and num(d,"shots")==case["monsterShots"] and d.get("visual") in ("corpse","hidden") and all(d.get(k)==v for k,v in {"dead":"1","repeat":"exact","immutable":"1","script":"exact","queue":"empty","alive":"0","linked":"0"}.items()),"invalid monster final")
                        case["pickupStage"]=3
                elif suite=="mission_monster" and line.startswith("MISSION-SECRET-COMMAND "):
                    require(case["pickupStage"]==3 and not case["secretCommand"] and not case["liveReclaim"] and line.startswith("MISSION-SECRET-COMMAND PASS ") and 0<=num(d,"line")<480 and 0<=num(d,"event")<93 and 0<=num(d,"command")<265 and num(d,"opcode") in (6,15,17) and len(d.get("fnv",""))==8 and all(c in "0123456789abcdef" for c in d["fnv"]) and all(d.get(k)==v for k,v in {"map":"1","before":"0","after":"1","found":"1","total":"6","source":"bsp-command-base","player":"exact","script":"exact","locks":"exact","immutable":"1"}.items()),"invalid secret command witness")
                    case["secretCommand"]=True
                    case["secretLine"]=num(d,"line")
                    case["secretFNV"]=d["fnv"]
                elif suite=="mission_monster" and line.startswith(("MISSION-MONSTER-SAVE ","MISSION-MONSTER-LOAD ","MISSION-MONSTER-RESUME ")):
                    stage=case["pickupStage"]-3
                    expected=[
                        ("MISSION-MONSTER-SAVE PASS ",{"map":"1","version":"12","bytes":"5604","slot":"10","dirtyCredits":"7","namespace":"CYDTEST","secretLine":str(case["secretLine"]),"savedSecrets":"1","dirtySecrets":"0"}),
                        ("MISSION-MONSTER-LOAD PASS ",{"map":"1","version":"12","player":"exact","resume":"pending","removed":"1","userIO":"0","secretLine":str(case["secretLine"]),"open":"1"}),
                        ("MISSION-MONSTER-RESUME PASS ",{"map":"1","sprite":str(case["crateSprite"]),"total":"30","dead":"1","records":"exact","player":"exact","pose":"exact","script":"exact","immutable":"1","repeat":"exact","queue":"empty","freshFrame":"skipped","sound":"off","visual":"corpse","alive":"0","linked":"0","secrets":"1","secretTotal":"6","lines":"exact","secretLine":str(case["secretLine"]),"lineFNV":case["secretFNV"]})]
                    require(case["secretCommand"] and case["liveSpawn"] and not case["liveReclaim"] and 0<=stage<len(expected) and line.startswith(expected[stage][0]) and all(d.get(k)==v for k,v in expected[stage][1].items()),"invalid monster reload witness")
                    case["pickupStage"]+=1
                    if stage==2: case["liveActive"]=True
                elif suite=="mission_reload" and line.startswith(("MISSION-RELOAD-SAVE ","MISSION-RELOAD-LOAD ","MISSION-RELOAD-ACTIVE ")):
                    stage=case["missionReloadStage"]
                    version,picked=("12","1") if i==1 else ("11","unknown")
                    expected=[
                        ("MISSION-RELOAD-SAVE PASS ",{"version":version,"bytes":"5604","slot":"10","picked":picked,"dirtyPicked":"2","savedSerial":"1","dirtySerial":"2","creditDelta":"9","namespace":"CYDTEST",**({"source":"generated"} if i==2 else {})}),
                        ("MISSION-RELOAD-LOAD PASS ",{"version":version,"picked":picked,"player":"exact","drops":"exact","resume":"pending","removed":"1","userIO":"0"}),
                        ("MISSION-RELOAD-ACTIVE PASS ",{"map":"9","session":"1","loading":"0","picked":picked,"bsp":"0","player":"exact","drops":"exact","pose":"exact","immutable":"1","queue":"empty","freshFrame":"skipped","sound":"off"})]
                    require(case["liveSpawn"] and not case["liveReclaim"] and stage<len(expected) and line.startswith(expected[stage][0]) and all(d.get(k)==v for k,v in expected[stage][1].items()), "invalid mission reload witness")
                    case["missionReloadStage"]+=1
                    if stage==2:
                        case["liveActive"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners","mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-RECLAIM "):
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")== (1 if suite in ("mission_monster","mission_secret") else 9 if suite=="mission_reload" else [9,1][i-1]) and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1", "missing clean lazy-owner handback")
                    require(0 < num(d,"heapBefore") <= num(d,"afterWeapon") <= num(d,"afterFont"), "invalid lazy-owner reclamation accounting")
                    case["liveReclaim"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners","mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-OWNER "):
                    if suite in ("mission_reload","mission_pickup","mission_crate","mission_monster"):
                        require(d.get("soundRestored")=="1", "mission sound setting not restored")
                    if suite=="mission_secret":
                        require(d.get("soundRestored")=="1","secret sound owner not restored")
                    if suite in ("mission_crate","mission_monster"):
                        require(d.get("rngRestored")=="1","mission crate RNG not restored")
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")== (1 if suite in ("mission_monster","mission_secret") else 9 if suite=="mission_reload" else [9,1][i-1]) and d.get("idle")=="1" and d.get("root")=="retained", "invalid session handback")
                    case["liveOwner"]=True
                elif line.startswith("CLEAN "):
                    require(not case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"heapBefore")==case["before"] and d.get("memory")=="1", "invalid cleanup")
                    require(num(d,"heapAfter")+512>=case["before"] and num(d,"stackHWM")>0, "memory guard violation")
                    if suite=="mission_storage":
                        require(not storage_seen or num(d,"heapAfter")==case["before"], "mission storage repeat must return exact heap")
                        storage_seen=True
                    if suite=="mission_reload":
                        require(not reload_seen or num(d,"heapAfter")==case["before"], "mission reload repeat must return exact heap")
                        reload_seen=True
                    if suite=="mission_pickup":
                        require(not pickup_seen or num(d,"heapAfter")==case["before"], "mission pickup repeat must return exact heap")
                        pickup_seen=True
                    if suite=="mission_crate":
                        require(not crate_seen or num(d,"heapAfter")==case["before"],"mission crate repeat must return exact heap")
                        crate_seen=True
                    if suite=="mission_monster":
                        require(not monster_seen or num(d,"heapAfter")==case["before"],"mission monster repeat must return exact heap")
                        monster_seen=True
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
                    if suite=="mission_reload":
                        require(registry[suite][:2] in ((1,"live-gameplay"),(2,"live-gameplay")) and case["liveSpawn"] and case["missionReloadStage"]==3 and case["liveReclaim"] and case["liveOwner"], "missing mission reload lifecycle witnesses")
                    if suite=="mission_storage":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["missionStorageStage"]==5 and case["liveReclaim"] and case["liveOwner"], "missing mission storage lifecycle witnesses")
                    if suite=="mission_secret":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==2 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"],"missing live secret lifecycle witnesses")
                    if suite=="mission_monster":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==6 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"],"missing monster lifecycle witnesses")
                    if suite=="mission_crate":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==5 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"],"missing crate lifecycle witnesses")
                    if suite=="mission_pickup":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==4 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"], "missing live pickup lifecycle witnesses")
                    if suite=="mission_stats":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["missionResource"] and case["missionDynamic"] and case["missionFinal"] and case["liveReclaim"] and case["liveOwner"], "missing mission fixture lifecycle witnesses")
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
