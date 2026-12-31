#!/usr/bin/env python3
"""Strict schema-2 CYD serial acceptance report. No dependencies."""
import argparse
import collections
import json
import re
from pathlib import Path
from cyd_test_wire import decode as decode_wire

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

def manifest_registry(manifest):
    suites = manifest["suites"]
    expected = [(x["name"], (x["cases"], x["mode"].lower().replace("_","-"), x["timeout_ms"])) for x in suites]
    require(len(expected)==manifest["registered_suites"] and len(dict(expected))==len(expected)
            and sum(v[0] for _,v in expected)==manifest["registered_cases"], "invalid registry manifest")
    return expected

UI_CASE_TAGS = {"level_up_ui":"LEVEL-UP-UI", "arsenal_ui":"ARSENAL-UI", "inventory_ui":"INVENTORY-UI"}
UI_TAGS = tuple(tag+" " for tag in UI_CASE_TAGS.values()) + ("LOADUI-RGB ", "LOADUI-REGION ", "LOADUI-LEASE ")

def ui_witness(case, suite, i, line, d):
    stage = case.get("uiStage", 0)
    if suite in UI_CASE_TAGS:
        require(stage==0 and line==f"{UI_CASE_TAGS[suite]} PASS case={i}", "invalid UI completion witness")
    else:
        require(suite=="load_ui_rgb" and 1<=i<=14 and stage<7, "unexpected UI witness")
        page=(i-1)%4+1 if i<=8 else 5+(i-9)%3
        focus=0 if page in (4,7) else (i-1)%3
        mode="SAVE" if 5<=i<=8 or i>=12 else "LOAD"
        def row_mask(f):
            return sum(1<<b for b in range((58+46*f)//8,(58+46*f+44+7)//8))
        def band_mask(lo,hi):
            return sum(1<<b for b in range(lo//8,(hi+7)//8))
        if stage<4:
            pulse,bright,capacity=((0,1,2960),(0,1,640),(1,1,2960),(1,0,2960))[stage]
            require(line.startswith("LOADUI-RGB PASS ") and num(d,"page")==page and d.get("mode")==mode
                    and num(d,"pulse")==pulse and num(d,"bright")==bright and num(d,"capacity")==capacity
                    and num(d,"bands")== (bin(row_mask(focus)).count("1") if pulse else 30)
                    and num(d,"fastReads")>0 and (num(d,"fastReads")==num(d,"rowReads") if capacity==640 else num(d,"fastReads")<num(d,"rowReads"))
                    and d.get("fastSource")=="ROM" and d.get("referenceSource")=="SD" and d.get("userIO")=="0",
                    "invalid load UI RGB oracle")
        elif stage<6:
            next_focus=(focus+1)%3 if stage==5 and page!=4 else focus
            mask=row_mask(focus)|row_mask(next_focus)|band_mask(64 if next_focus!=focus else 160,170)
            bands=bin(mask).count("1")
            require(line.startswith("LOADUI-REGION PASS ") and num(d,"page")==page and d.get("mode")==mode
                    and d.get("mask")==f"{mask:08x}" and num(d,"bands")==bands and num(d,"skipped")==30-bands
                    and d.get("fastSource")=="ROM" and d.get("referenceSource")=="SD" and d.get("userIO")=="0",
                    "invalid load UI regional oracle")
        else:
            require(line=="LOADUI-LEASE PASS reads=3 open=0 userIO=0", "invalid load UI lease")
    case["uiStage"]=stage+1

def parse(log, sha, profile, min_full=1, required=(), first_suite=None, manifest=None, resolution="160x120"):
    require(resolution in ("160x120", "192x144"), "invalid resolution")
    require(SHA.fullmatch(sha), "expected clean 40-character commit SHA")
    registry = {}
    expected_registry = manifest_registry(manifest) if manifest is not None else None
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
    audio_cold_seen = False
    pdm_route_cold_examined = False
    resident_maps = [1,2,3,4,5,6,7,8,9,10,12]
    memory_spawns = [(1,"c3882516",904,64),(2,"82d2ee25",477,192),(3,"e1cc1826",93,128),(4,"8ebd1b09",638,64),(5,"f674ae16",880,128),(6,"3626820d",892,128),(7,"b7bfe544",120,0),(8,"cec370dd",764,0),(9,"bc432a0f",943,64),(10,"ce8d49c7",665,128),(12,"1dfcf8c7",229,192)]
    give_witnesses = [(1,14,217,42,5,"623f34e4",0,1,4,0,"ignored"),(2,25,296,70,5,"f60dfb2b",2,1,4,0,"cancel"),(3,68,908,198,4,"f39f0256",0,1,3,0,"ignored"),(4,67,743,181,4,"08b56a9e",0,1,3,0,"ignored"),(5,12,169,17,4,"14e47619",0,1,3,0,"ignored"),(6,29,418,101,5,"58fbefae",0,0,0,2,"cancel"),(7,94,662,275,4,"867c5466",0,1,3,0,"ignored"),(8,36,558,191,4,"2ab2d682",0,1,3,0,"ignored"),(12,34,793,192,4,"982c391d",0,1,3,0,"ignored")]
    dialog_maps = [9,3,6,10] + [w[0] for w in give_witnesses]
    memory_tracks = {1:"M_STALKS.wav",2:"M_E1M3.wav",3:"M_E2M2.wav",9:"M_DEAD.wav"}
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
            if line == "W" or line.startswith("W ") or re.match(r"W\d",line):
                require(current and current["active"] and not current["active"]["clean"], "wire record outside active case")
                line = decode_wire(line)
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
                    require(count in (2,3) and mode=="live-gameplay","invalid live session registry")
                if name=="live_turn":
                    require((count,mode)==(1,"live-gameplay"),"invalid live turn registry")
                if name in ("lcd_endurance","lcd_owners"):
                    require((count,mode)==(1,"live-gameplay"),"invalid LCD registry")
                if name=="subtype10":
                    require((count,mode)==(1,"live-gameplay"),"invalid subtype10 registry")
                if name=="pickup_blink":
                    require((count,mode)==(5,"live-gameplay"),"invalid pickup blink registry")
                if name=="audio_memory":
                    require((count,mode)==(11,"live-gameplay"),"invalid audio memory registry")
                if name=="scripts_audio":
                    require((count,mode)==(5,"live-gameplay"),"invalid audio registry")
                if name=="scripts_dialog":
                    require(count in (4,13) and mode=="live-gameplay","invalid dialog registry")
                if name=="scripts_preview":
                    require((count,mode)==(2,"live-gameplay"),"invalid preview registry")
                if name=="scripts_pose":
                    require((count,mode)==(2,"runtime-only"),"invalid pose registry")
                if name=="scripts_cursor":
                    require((count,mode)==(3,"runtime-only"),"invalid cursor registry")
                if name=="scripts_sprite":
                    require((count,mode)==(1,"live-gameplay"),"invalid script sprite registry")
                if name=="scripts_entry":
                    require((count,mode)==(1,"live-gameplay"),"invalid script entry registry")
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
                if expected_registry is not None:
                    require(list(registry.items())==expected_registry, "registry differs from qualification manifest")
                selection = num(d, "selection")
                require(selection == 255 or selection < len(registry), "invalid selection")
                selected = list(registry) if selection == 255 else [list(registry)[selection]]
                if not runs and first_suite is not None:
                    require(selection!=255 and selected==[first_suite], "required cold suite must run first, in isolation")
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
                                     "audioBegin":False,"audioPass":False,"audioOwner":False,"audioDoctor":[],"modalRecords":[],"modalWait":[],"modalCase":None,"modalCloses":[],"previewFrames":[],"poseBegin":False,"posePass":False,"poseVerified":False,"poseOwner":False,"cursorBegin":False,"cursorCorpus":False,"cursorRecords":[],"cursorPass":False,"cursorOwner":False,"spriteBefore":False,"corpses":[],"entryStatus":False,"scriptEntry":False,"liveSpawn":False,"liveActive":False,"liveOwner":False,"liveReclaim":False,"turns":[],"blinkEdges":[],"blinkReal":False,"blinkLogical":-1,"blinkDelay":False,"blinkModal":False,"blinkAt":0,"blinkLcd":1,"lcdRollover":False,"lcdDone":False,"lcdModal":False,"lcdReturn":False,"missionResource":False,"missionDynamic":False,"missionFinal":False,"missionStorageStage":0,"missionReloadStage":0,"pickupStage":0,"pickupTile":0,"pickupSeq":0,"pickupOrigin":0,"crateSprite":-1,"secretFixture":False,"secretCommand":False,"secretLine":-1,"secretFNV":"","monsterVisibility":False,"monsterHp":0,"monsterShots":0,"monsterRng":0,"memoryBegin":False,"memoryMeasured":False,"memoryOwner":False,"memoryPre":0,"audioStream":False,"audioClean":False,"audioCold":None,"pdmBegin":False,"pdmStream":False,"pdmClean":False,"pdmSfx":False,"pdmResidentReady":False,"pdmResidentClean":False,
                                     "res60Door":False,"res60Owner":False,"hdResident":False,"hdOwner":False,"hdEntry":False,"hdMove":False,"hdCache":False,"hdEntryOwner":False,
                                     "owner":False,"bsp":False,"replays":[], "scripts":[], "pak":False}
            elif line.startswith(("PAK ", "BSP ", "RUNTIME ", "SCRIPT-SOURCE ", "OWNER ", "RESIDENT ", "RESIDENT-ROLLBACK ", "RESIDENT-OWNER ", "SAVE-ISOLATION ", "SAVE-OWNER ", "LIVE-SPAWN ", "LIVE-ACTIVE ", "BARREL-RADIUS ", "LIVE-RECLAIM ", "LIVE-TURN ", "LIVE-OWNER ", "ENTRY-STATUS ", "SCRIPT-ENTRY ", "SCRIPT-SPRITE ", "SCRIPT-CURSOR ", "SCRIPT-POSE ", "SCRIPT-PREVIEW ", "SCRIPT-GIVEMAP ", "SCRIPT-MODAL ", "SCRIPT-DOCTOR ", "SCRIPT-DIALOG ", "SCRIPT-AUDIO ", "AUDIO-MEMORY ", "SCRIPT-ACTIVE ", "LCD-BEGIN ", "LCD-ROLLOVER ", "LCD-ENDURANCE ", "LCD-OWNER-BEGIN ", "LCD-OWNER-MODAL ", "LCD-OWNER-RETURN ", "PICKUP-BLINK ", "SUBTYPE10-PAIR ", "SUBTYPE10-PREVIEW ", "SUBTYPE10-STATE ", "SUBTYPE10-ARM ", "SUBTYPE10-BASELINE ", "SUBTYPE10-LIVE ", "SUBTYPE10-IMPACT ", "SUBTYPE10-REPLAY ", "SUBTYPE10-MOVE ", "SUBTYPE10-FALLBACK ", "SUBTYPE10-DIAGONAL-PAIR ", "SUBTYPE10-PATH-PAIR ", "SUBTYPE10-PATH-MEMBER ", "SUBTYPE10-PATH ", "SUBTYPE10-BLOCKED-NATIVE ", "SUBTYPE10-BLOCKED-NATIVE-CENSUS ", "SUBTYPE10-P3B-ORDER ", "SUBTYPE10-P3B-DEATH ", "SUBTYPE10-BLOCKED-LIVE-ARM ", "SUBTYPE10-BLOCKED-LIVE-PLAN ", "SUBTYPE10-BLOCKED-LIVE-PUBLISH ", "SUBTYPE10-BLOCKED-LIVE-COMMIT ", "SUBTYPE10-BLOCKED-LIVE ", "SUBTYPE10-PATH-CENSUS ", "SUBTYPE10-PATH-LIVE-ARM ", "SUBTYPE10-PATH-COMMIT ", "SUBTYPE10-TERMINAL ", "SUBTYPE10-TERMINAL-HOLD ", "SUBTYPE10-TERMINAL-EXPIRY ", "SUBTYPE10-PATH-LIVE ", "MISSION-RESOURCE ", "MISSION-DYNAMIC ", "MISSION-FINAL ", "MISSION-V12 ", "MISSION-REJECT ", "MISSION-V11 ", "MISSION-UPGRADE ", "MISSION-STORAGE ", "MISSION-RELOAD-SAVE ", "MISSION-RELOAD-LOAD ",  "MISSION-RELOAD-ACTIVE ", "MISSION-PICKUP-SEED ", "MISSION-PICKUP-MOVE ", "MISSION-CRATE-ARM ", "MISSION-CRATE-HIT ",  "MISSION-CRATE-MOVE ",   "MISSION-SECRET ", "MISSION-SECRET-COMMAND ", "MISSION-SECRET-LIVE-ARM ", "MISSION-SECRET-LIVE ", "MISSION-MONSTER-VISIBILITY ", "MISSION-MONSTER-ARM ", "MISSION-MONSTER-HIT ",  "MISSION-MONSTER-FINAL ", "MISSION-MONSTER-SAVE ", "MISSION-MONSTER-LOAD ", "MISSION-MONSTER-RESUME ", "PDM-ROUTE ", "AUDIO-NATIVE-COLD ", "AUDIO-NATIVE-BEGIN ", "AUDIO-NATIVE-STREAM ", "AUDIO-NATIVE-CLEAN ", "PDM-BEGIN ", "PDM-STREAM ", "PDM-CLEAN ", "PDM-WORKER-BEGIN ", "PDM-LEASE ", "PDM-FIXTURE ", "PDM-ACTIVE-FIXTURE ", "PDM-ACTIVE-TURN ", "PDM-LIVE-TURN ", "PDM-LIVE-MOVE ", "PDM-WORKER-SFX ", "PDM-WORKER-STREAM ", "PDM-WORKER-CLEAN ", "PDM-RESIDENT-READY ", "PDM-RESIDENT-CLEAN ", "AUDIO-SD-GATE ", "CREDITS-SCROLL ", "RES60-DOOR ", "RES60-OWNER ", "RES60-RESIDENT ", "RES60-RESIDENT-OWNER ", "RES60-ENTRY ", "RES60-MOVE ", "RES60-CACHE ", "RES60-ENTRY-OWNER ", "RES60-PRIME ", "RES60-PRIME-PHASE ", "RES60-PRIME-PRESENT ", "RES60-PRIME-OWNER ", "CLEAN ", "CASE ") + UI_TAGS + (("MONSTER-REVEAL ",) if manifest is not None else ())):
                require(current and current["active"], "case record outside case")
                case = current["active"]
                suite, i = case["key"]
                baseline = suite in BASE
                require(not case["clean"] or line.startswith("CASE "), "record after cleanup")
                if line.startswith(UI_TAGS):
                    ui_witness(case,suite,i,line,d)
                elif line.startswith("PAK "):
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
                elif suite=="scripts_pose" and line.startswith("SCRIPT-POSE "):
                    map_id,fnv,tile,angle,loadmap,count=[(8,"cec370dd",764,0,9,15),(12,"1dfcf8c7",229,192,11,45)][i-1]
                    require(num(d,"map")==map_id,"invalid pose map")
                    if line.startswith("SCRIPT-POSE BEGIN "):
                        require(not case["poseBegin"] and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and num(d,"tile")==tile and num(d,"angle")==angle and num(d,"loadMap")==loadmap and d.get("session")=="NOT_STARTED","invalid pose fixture")
                        case["poseBegin"]=True
                    elif line.startswith("SCRIPT-POSE PASS "):
                        require(case["poseBegin"] and not case["posePass"] and num(d,"goto")==count and num(d,"rollback")==count and num(d,"rejected")==5*count and num(d,"txBytes")==176 and d.get("script")=="exact" and d.get("settledPose")=="real" and d.get("render")=="no" and d.get("arrival")=="no","invalid pose transaction proof")
                        case["posePass"]=True
                    elif line.startswith("SCRIPT-POSE VERIFIED "):
                        require(case["posePass"] and not case["poseVerified"] and d.get("immutable")=="1" and d.get("script")=="exact" and num(d,"replacement")==int(map_id==8) and d.get("viewIdle")=="1" and d.get("turnIdle")=="1","invalid pose final owner proof")
                        case["poseVerified"]=True
                    elif line.startswith("SCRIPT-POSE OWNER "):
                        require(case["poseVerified"] and not case["poseOwner"] and d.get("idle")=="1","invalid pose handback")
                        case["poseOwner"]=True
                    else:
                        raise ValueError("unexpected pose record")
                elif suite=="audio_memory" and line.startswith("LIVE-SPAWN "):
                    map_id,fnv,tile,angle=memory_spawns[i-1]
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid memory spawn")
                    case["liveSpawn"]=True
                elif suite=="audio_memory" and line.startswith("AUDIO-MEMORY "):
                    map_id=memory_spawns[i-1][0]
                    track=memory_tracks.get(map_id,"M_E2M2.wav")
                    require(num(d,"map")==map_id,"invalid memory map")
                    if line.startswith("AUDIO-MEMORY BEGIN "):
                        require(case["liveSpawn"] and not case["memoryBegin"] and d.get("track")==track and d.get("route")==("assigned" if map_id in memory_tracks else "test-only") and num(d,"heap")>0 and d.get("checkpoint")=="none","invalid memory lease")
                        case["memoryBegin"]=True
                        case["memoryPre"]=num(d,"heap")
                    elif line.startswith("AUDIO-MEMORY MEASURE "):
                        require(case["memoryBegin"] and not case["memoryMeasured"] and d.get("track")==track and num(d,"pre")==case["memoryPre"] and d.get("immutable")=="1","invalid memory measurement")
                        g=num(d,"guard"); allocated=num(d,"allocated"); valid=num(d,"wav")
                        pre=num(d,"pre")>=61440 and num(d,"preLargest")>=24576
                        post=allocated==1 and num(d,"post")>=46080 and num(d,"postLargest")>=16384
                        require(allocated in (0,1) and valid in (0,1) and all(num(d,k)==0 for k in ("pending","drop","gap","overflow","discarded","underruns","recoveries")),"memory transport loss")
                        if g==1:
                            require(not pre and d.get("result")=="pre-reject" and not allocated and not valid and all(num(d,k)==0 for k in ("file","decode","post","postLargest")),"invalid memory pre rejection")
                        else:
                            require(pre and valid==1 and 0<num(d,"post")<=num(d,"decode")<=num(d,"file")<=num(d,"pre") and num(d,"postLargest")>0,"invalid memory cost accounting")
                            require((g==2 and not post and d.get("result")=="post-reject") or (g==3 and post and d.get("result")=="playing"),"invalid memory post decision")
                        if g==3:
                            require(num(d,"reader")>=num(d,"fence")>0 and num(d,"reader")>=44000 and all(num(d,k)>0 for k in ("reads","musicNon128","non128")) and num(d,"mixed")==num(d,"consumed"),"missing memory playback witness")
                        else:
                            require(all(num(d,k)==0 for k in ("reader","fence","reads","musicNon128","non128","mixed","consumed")),"refusal cannot certify playback")
                        case["memoryMeasured"]=case["liveActive"]=True
                    elif line.startswith("AUDIO-MEMORY OWNER "):
                        require(case["memoryMeasured"] and not case["memoryOwner"] and not case["liveReclaim"] and d.get("idle")=="1" and num(d,"before")==case["memoryPre"] and num(d,"after")>0 and num(d,"pending")==num(d,"discardDelta")==0,"invalid memory audio handback")
                        case["memoryOwner"]=True
                    else:
                        raise ValueError("unexpected memory record")
                elif suite=="scripts_audio" and line.startswith("LIVE-SPAWN "):
                    map_id,fnv,tile,angle=[(3,"e1cc1826",93,128),(10,"ce8d49c7",665,128),(8,"cec370dd",764,0),(9,"bc432a0f",943,64),(6,"3626820d",892,128)][i-1]
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid audio spawn")
                    case["liveSpawn"]=True
                elif suite=="scripts_audio" and line.startswith("SCRIPT-DOCTOR "):
                    require(i==4 and case["audioBegin"] and not case["audioPass"],"unexpected audio doctor")
                    if line.startswith("SCRIPT-DOCTOR DETAIL "):
                        require(d.get("rng")=="exact","invalid audio doctor detail")
                    else:
                        records=[("rollback-injured",0,18,0),("commit-injured",1,30,1),("dialog-state1",2,30,0),("dialog-state2",3,30,0),("dialog-state3",0,30,0),("heal-at-full",1,30,1),("store",1,30,0)]
                        j=len(case["audioDoctor"])
                        require(line.startswith("SCRIPT-DOCTOR PASS ") and j<len(records) and (d.get("name"),num(d,"state"),num(d,"hp"),num(d,"audioDelta"))==records[j] and d.get("rng")=="exact","invalid audio doctor result")
                        case["audioDoctor"].append(records[j])
                elif suite=="scripts_audio" and line.startswith("SCRIPT-AUDIO "):
                    map_id=[3,10,8,9,6][i-1]
                    require(num(d,"map")==map_id,"invalid audio map")
                    if line.startswith("SCRIPT-AUDIO BEGIN "):
                        require(case["liveSpawn"] and not case["audioBegin"] and d.get("owner")=="production" and d.get("checkpoint")=="none","invalid audio lease")
                        case["audioBegin"]=True
                    elif line.startswith("SCRIPT-AUDIO PASS "):
                        require(case["audioBegin"] and not case["audioPass"] and i<=4,"unexpected audio pass")
                        require(d.get("kind")==("heal" if i==4 else "sight") and num(d,"id") in ((5070,5071),(5125,),(5087,),(5134,))[i-1],"invalid cue identity")
                        require(num(d,"consumed")==num(d,"mixed")==(2 if i==4 else 1) and num(d,"non128")>0 and num(d,"reader")>=num(d,"fence")>0 and num(d,"elapsed")>=(0 if i==4 else 4000),"missing actual mix/reader witness")
                        require(all(num(d,k)==0 for k in ("discarded","drop","gap","overflow","pending","underruns","recoveries")) and d.get("witness")=="mix-plus-reader-not-speaker" and num(d,"sfxOnly")==int(i not in (1,4)),"invalid audio accounting")
                        require(d.get("track")==("M_E2M2.wav" if i==1 else "M_DEAD.wav" if i==4 else "none"),"invalid music route")
                        require((num(d,"musicReads")>0 and num(d,"musicNon128")>0) if i in (1,4) else (num(d,"musicReads")==num(d,"musicNon128")==0),"missing actual music producer witness")
                        require(num(d,"preHeap")>=61440 and num(d,"preLargest")>=24576 and num(d,"postHeap")>=46080 and num(d,"postLargest")>=16384,"audio reserve violation")
                        require(len(case["audioDoctor"])==(7 if i==4 else 0),"missing doctor transactions")
                        case["audioPass"]=case["liveActive"]=True
                    elif line.startswith("SCRIPT-AUDIO RESERVE PASS "):
                        require(i==5 and case["audioBegin"] and not case["audioPass"],"unexpected reserve record")
                        g=num(d,"guard"); allocated=num(d,"allocated")
                        pre=num(d,"preHeap")>=61440 and num(d,"preLargest")>=24576
                        post=allocated==1 and num(d,"postHeap")>=46080 and num(d,"postLargest")>=16384
                        require(allocated in (0,1) and ((g==1 and not pre and not allocated and num(d,"postHeap")==num(d,"postLargest")==0) or (g==2 and pre and not post) or (g==3 and pre and post)) and d.get("playback")==("midpoint" if g==3 else "no"),"incorrect reserve decision")
                        case["audioPass"]=case["liveActive"]=True
                    elif line.startswith("SCRIPT-AUDIO OWNER "):
                        require(case["audioPass"] and not case["audioOwner"] and not case["liveReclaim"] and d.get("idle")=="1" and all(num(d,k)==0 for k in ("pending","discardDelta","underruns","recoveries")),"unsafe audio handback")
                        require(num(d,"heapBefore")>0 and num(d,"heapAfter")>0,"missing audio heap handback measurement")
                        case["audioOwner"]=True
                    else:
                        raise ValueError("unexpected audio record")
                elif suite=="scripts_dialog" and line.startswith("LIVE-SPAWN "):
                    map_id,fnv,tile,angle=next(w for w in memory_spawns if w[0]==dialog_maps[i-1])
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid modal spawn")
                    case["liveSpawn"]=True
                elif suite=="scripts_dialog" and line.startswith("SCRIPT-GIVEMAP "):
                    require(i>4,"unexpected terminal case")
                    m,e,t,g,count,crc,offset,state,repeat,missing,back=give_witnesses[i-5]
                    require(num(d,"map")==m and num(d,"event")==e,"wrong terminal identity")
                    stage=case.get("giveStage",0)
                    if line.startswith("SCRIPT-GIVEMAP BEGIN "):
                        require(stage==0 and case["liveSpawn"] and not case["liveActive"] and (num(d,"tile"),num(d,"first"),num(d,"count"),d.get("crc"),num(d,"firstDialog"))==(t,g,count,crc,offset) and d.get("session")=="1" and d.get("checkpoint")=="none" and 0<num(d,"baselineBytes")<=4096,"invalid terminal begin")
                        case["liveActive"]=True
                    elif line.startswith("SCRIPT-GIVEMAP ROLLBACK "):
                        require(stage==1 and d.get("prefix")=="exact" and d.get("back")==back,"invalid terminal rollback")
                    elif line.startswith("SCRIPT-GIVEMAP COMMIT "):
                        require(stage==2 and num(d,"state")==state and d.get("reveal")=="exact","invalid terminal commit")
                    elif line.startswith("SCRIPT-GIVEMAP PASS "):
                        require(stage==3 and (num(d,"state"),num(d,"repeat"),num(d,"missingTargets"))==(state,repeat,missing) and all(d.get(f)=="exact" for f in ("reveal","script","player","rng","rollback")) and d.get("immutable")=="1" and d.get("saveFileIO")=="none","invalid terminal result")
                        case["posePass"]=True
                    else:
                        raise ValueError("unexpected terminal record")
                    case["giveStage"]=stage+1
                elif suite=="scripts_dialog" and line.startswith(("SCRIPT-MODAL ","SCRIPT-DOCTOR ","SCRIPT-DIALOG ")):
                    require(i<=4,"unexpected legacy modal case")
                    map_id=[9,3,6,10][i-1]
                    cases=[
                        [("rollback-injured",0,18,0),("commit-injured",1,30,1),("dialog-state1",2,30,0),("dialog-state2",3,30,0),("dialog-state3",0,30,0),("heal-at-full",1,30,1),("store",1,30,0)],
                        [("sector2-intro",1,0,0,1000,29,[0,3]),("sector2-armor-refused",1,1,9,0,29,[0]),("sector2-armor-paid",2,1,5,0,29,[10])],
                        [("sector5-credit-refused",2,2,19,0,26,[0]),("sector5-credit-paid",3,2,11,0,26,[5]),("sector5-credit-grant",6,2,31,500,26,[12,15])],
                        [("junction-destroyed-heal",2,3,30,300,44,[2,6])]
                    ][i-1]
                    k=len(case["modalRecords"])
                    if line.startswith("SCRIPT-MODAL BEGIN "):
                        require(case["liveSpawn"] and not case["liveActive"] and num(d,"map")==map_id and num(d,"cases")==len(cases) and d.get("session")=="1" and d.get("audio")=="intents-only" and d.get("checkpoint")=="none" and 0<num(d,"baselineBytes")<=2048,"invalid modal begin")
                        case["liveActive"]=True
                    elif line.startswith("SCRIPT-MODAL PASS "):
                        require(case["liveActive"] and not case["posePass"] and k==len(cases) and case["modalCase"] is None and num(d,"map")==map_id and num(d,"cases")==k and all(d.get(f)=="exact" for f in ("player","script","world","rng")) and d.get("immutable")=="1" and d.get("audio")=="intents-only","incomplete modal suite")
                        case["posePass"]=True
                    else:
                        require(case["liveActive"] and not case["posePass"] and k<len(cases),"unexpected modal record")
                        expected=cases[k]
                        if i==1:
                            if line.startswith("SCRIPT-DOCTOR DETAIL "):
                                require(k in (1,2,3,4,5) and num(d,"offset")==[0,0,5,7,9,0,0][k] and d.get("hp")==("18->30/30" if k==1 else "30->30/30") and num(d,"state")==expected[1] and num(d,"audioDelta")==expected[3] and d.get("rng")=="exact","invalid doctor detail")
                            else:
                                require(line.startswith("SCRIPT-DOCTOR PASS ") and d.get("name")==expected[0] and num(d,"state")==expected[1] and num(d,"hp")==expected[2] and num(d,"audioDelta")==expected[3] and d.get("rng")=="exact","invalid doctor result")
                                case["modalRecords"].append(expected[0])
                        elif line.startswith("SCRIPT-DIALOG CASE "):
                            require(case["modalCase"] is None and d.get("name")==expected[0] and num(d,"map")==map_id and num(d,"event")==expected[5],"invalid original modal descriptor")
                            case["modalCase"]=expected[0]
                            case["modalWait"]=[]
                            case["modalCloses"]=[]
                        elif line.startswith("SCRIPT-DIALOG CLOSE "):
                            closes=case["modalCloses"]
                            require(case["modalCase"]==expected[0] and len(closes)<len(expected[6]) and num(d,"event")==expected[5] and num(d,"offset")==expected[6][len(closes)] and num(d,"packOpen")==0,"invalid dialog close")
                            closes.append(num(d,"offset"))
                        elif line.startswith("SCRIPT-DIALOG WAIT "):
                            require(case["modalCase"]==expected[0] and expected[4]>0 and not case["modalWait"] and len(case["modalCloses"])==1 and num(d,"minimum")==expected[4] and expected[4]<=num(d,"elapsed")<=15000,"invalid WAIT")
                            case["modalWait"].append(num(d,"elapsed"))
                        elif line.startswith("SCRIPT-DIALOG PASS "):
                            require(case["modalCase"]==expected[0] and d.get("name")==expected[0] and num(d,"state")==expected[1] and num(d,"resource")==expected[2] and num(d,"value")==expected[3] and len(case["modalWait"])==int(expected[4]>0) and case["modalCloses"]==expected[6] and d.get("rng")=="exact","invalid modal result")
                            num(d,"noteBytes")
                            case["modalRecords"].append(expected[0])
                            case["modalCase"]=None
                        else:
                            raise ValueError("unexpected dialog record")
                elif suite=="scripts_preview" and line.startswith("LIVE-SPAWN "):
                    map_id,fnv,tile,angle=[(8,"cec370dd",764,0),(12,"1dfcf8c7",229,192)][i-1]
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid preview spawn")
                    case["liveSpawn"]=True
                elif suite=="scripts_preview" and line.startswith("SCRIPT-PREVIEW "):
                    map_id=[8,12][i-1]
                    count=[14,45][i-1]
                    targets={0x00800109:0,0x00801c07:65,0x00800115:1} if i==1 else {0x00401510:30,0x00401d1e:37,0x00400518:2}
                    require(num(d,"map")==map_id,"invalid preview map")
                    if line.startswith("SCRIPT-PREVIEW BEGIN "):
                        require(case["liveSpawn"] and not case["liveActive"] and d.get("session")=="1" and num(d,"framebuffer")==38400 and d.get("entry")=="real" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none" and 0<num(d,"baselineBytes")<=2048,"invalid preview begin")
                        case["liveActive"]=True
                    elif line.startswith("SCRIPT-PREVIEW FRAME "):
                        records=case["previewFrames"]
                        require(case["liveActive"] and not case["posePass"] and len(records)<count,"unexpected preview frame")
                        require(HEX.fullmatch(d.get("operand","")),"invalid operand")
                        op=int(d["operand"],16); glob=num(d,"global")
                        require((not records or glob>records[-1][0]) and glob<(290 if i==1 else 270),"preview bytecode order")
                        require((op&255)<32 and ((op>>8)&255)<32 and num(d,"tile")==((op>>8)&255)*32+(op&255),"preview tile mismatch")
                        require(d.get("flags")==("8000040f" if i==1 else "1000040f") and num(d,"event")==targets.get(op,65535) and d.get("poseRollback")=="exact","invalid preview arrival")
                        require(num(d,"gate") in (0,1) and (num(d,"event")!=65535 or num(d,"gate")==0) and (num(d,"gate") or num(d,"eligible")==0),"invalid arrival gate")
                        require(i!=1 or (glob!=87 and op!=0x00800108 and (glob!=86 or op==0x00801c07)),"canceled preview published")
                        views=d.get("viewport","").split("/")
                        require(len(views)==3 and all(HEX.fullmatch(v) and v!="00000000" for v in views),"invalid LCD witness")
                        records.append((glob,op,views[0]!=views[1]))
                    elif line.startswith("SCRIPT-PREVIEW PASS "):
                        records=case["previewFrames"]
                        require(case["liveActive"] and not case["posePass"] and len(records)==count and sorted(op for _,op,_ in records if op in targets)==sorted(targets) and (i!=1 or (86,0x00801c07) in [(g,o) for g,o,_ in records]),"missing preview destinations")
                        require(num(d,"raw")==[15,45][i-1] and num(d,"destinations")==count and num(d,"replaced")==int(i==1) and num(d,"targetEvents")==3 and num(d,"changedViews")==sum(c for _,_,c in records)>0 and num(d,"presentations")==3*count and d.get("owners")=="exact" and d.get("arrival")=="classified-only" and d.get("immutable")=="1","invalid preview summary")
                        case["posePass"]=True
                    else:
                        raise ValueError("unexpected preview record")
                elif suite=="scripts_cursor" and line.startswith("SCRIPT-CURSOR "):
                    map_id=[7,8,12][i-1]
                    fnv={7:"b7bfe544",8:"cec370dd",12:"1dfcf8c7"}[map_id]
                    records={
                        7:[("NESTED",{"parent":"36","child":"4","commands":"23","pauses":"7","removed":"0","frozen":"yes"}),("NESTED",{"parent":"37","child":"4","commands":"22","pauses":"7","removed":"0","frozen":"yes"})],
                        8:[("NESTED",{"parent":"15","child":"0","commands":"81","pauses":"1","removed":"67","frozen":"no"}),("FLOW",{"tile":"53","cmds":"29","goto":"14","wait":"13","portal":"0","replaced":"1"}),("FLOW",{"tile":"882","cmds":"12","goto":"1","wait":"4","portal":"0"})],
                        12:[("FLOW",{"tile":"143","cmds":"55","goto":"22","wait":"25","portal":"0"}),("FLOW",{"tile":"688","cmds":"10","goto":"1","wait":"1","portal":"0"}),("FLOW",{"tile":"958","cmds":"46","goto":"22","wait":"22","portal":"0"}),("FLOW",{"tile":"622","cmds":"21","goto":"0","wait":"5","portal":"1"})]
                    }[map_id]
                    if line.startswith("SCRIPT-CURSOR BEGIN "):
                        require(not case["cursorBegin"] and num(d,"map")==map_id and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("effects")=="modeled" and d.get("session")=="NOT_STARTED","invalid cursor fixture")
                        case["cursorBegin"]=True
                    elif line.startswith("SCRIPT-CURSOR CORPUS "):
                        require(case["cursorBegin"] and not case["cursorCorpus"] and num(d,"map")==map_id and tuple(num(d,k) for k in ("goto","trigger","portal"))=={7:(0,2,0),8:(15,1,0),12:(45,0,1)}[map_id] and num(d,"cursorBytes")==236,"invalid cursor census")
                        case["cursorCorpus"]=True
                    elif line.startswith(("SCRIPT-CURSOR NESTED ","SCRIPT-CURSOR FLOW ")):
                        j=len(case["cursorRecords"])
                        require(case["cursorCorpus"] and not case["cursorPass"] and j<len(records),"unexpected cursor record")
                        kind, expected=records[j]
                        require(line.startswith("SCRIPT-CURSOR "+kind+" PASS ") and all(d.get(k)==v for k,v in expected.items()) and d.get("rollback")=="exact","invalid cursor record")
                        if kind=="FLOW":
                            require(num(d,"pauses")=={53:13,882:4,143:25,688:2,958:22,622:7}[num(d,"tile")] and num(d,"replaced")==int(num(d,"tile")==53),"invalid cursor pauses/replacement")
                        case["cursorRecords"].append(kind)
                    elif line.startswith("SCRIPT-CURSOR PASS "):
                        require(case["cursorCorpus"] and len(case["cursorRecords"])==len(records) and not case["cursorPass"] and num(d,"map")==map_id and d.get("rollback")=="exact" and d.get("immutable")=="1" and d.get("effects")=="not-dispatched","invalid cursor summary")
                        case["cursorPass"]=True
                    elif line.startswith("SCRIPT-CURSOR OWNER "):
                        require(case["cursorPass"] and not case["cursorOwner"] and num(d,"map")==map_id and d.get("idle")=="1","invalid cursor handback")
                        case["cursorOwner"]=True
                    else:
                        raise ValueError("unexpected cursor record")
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
                elif suite=="res60_prime" and line.startswith("ENTRY-STATUS "):
                    require(not case["liveSpawn"] and not case.get("hdEntryStatus") and num(d,"map")==1 and d.get("ready")=="1" and d.get("active")=="0" and d.get("stage")=="before-entry", "invalid HD fresh status")
                    case["hdEntryStatus"]=True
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
                elif suite=="subtype10" and line.startswith("ENTRY-STATUS "):
                    require(not case["entryStatus"] and num(d,"map") in (2,3) and d.get("ready")=="1" and d.get("active")=="0" and d.get("stage")=="before-entry","invalid subtype10 entry")
                    case["sub10map"]=num(d,"map")
                    case["entryStatus"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-DIAGONAL-PAIR "):
                    candidates={(837,0):(416,1696,2,903,1),(837,64):(352,1632,1,839,0),(837,128):(288,1696,2,903,1),(837,192):(352,1760,2,903,1),(901,0):(416,1824,2,903,1),(901,64):(352,1760,2,903,1),(901,128):(288,1824,1,903,1),(901,192):(352,1888,1,903,1),(934,0):(480,1888,1,903,1),(934,64):(416,1824,2,903,1),(934,128):(352,1888,2,903,1),(934,192):(416,1952,1,903,1),(805,0):(416,1632,1,839,0),(805,64):(352,1568,1,839,0),(805,128):(288,1632,1,839,0),(805,192):(352,1696,2,903,1),(836,0):(352,1696,2,903,1),(836,64):(288,1632,1,839,0),(836,128):(224,1696,2,903,1),(836,192):(288,1760,2,903,1),(842,0):(736,1696,2,903,1),(842,64):(672,1632,2,903,1),(842,128):(608,1696,2,903,1),(842,192):(672,1760,2,903,1),(900,0):(352,1824,1,903,1),(900,64):(288,1760,2,903,1),(900,128):(224,1824,1,903,1),(900,192):(288,1888,1,903,1),(804,0):(352,1632,1,839,0),(804,64):(288,1568,1,839,0),(804,128):(224,1632,1,839,0),(804,192):(288,1696,2,903,1),(835,0):(288,1696,2,903,1),(835,64):(224,1632,1,839,0),(835,128):(160,1696,2,903,1),(835,192):(224,1760,2,903,1),(899,0):(288,1824,1,903,1),(899,64):(224,1760,2,903,1),(899,128):(160,1824,1,903,1),(899,192):(224,1888,1,903,1),(803,0):(288,1632,1,839,0),(803,64):(224,1568,1,839,0),(803,128):(160,1632,1,839,0),(803,192):(224,1696,2,903,1)}
                    pose=(num(d,"spawn"),num(d,"angle"))
                    require(case["entryStatus"] and case.get("sub10map")==3 and not case["liveSpawn"] and not case.get("sub10pair") and pose in candidates and num(d,"count") in (1,2) and line.startswith("SUBTYPE10-DIAGONAL-PAIR PASS ") and all(d.get(k)==v for k,v in {"target":"871","sprite":"129","goal":str(candidates[pose][3]),"cells":"exact","mutation":"no","visibility":"readonly"}.items()),"invalid subtype10 diagonal pair")
                    case["sub10diagPose"]=pose
                    case["sub10diagGoal"]=candidates[pose]
                    case["sub10diagCount"]=num(d,"count")
                    require(case["sub10diagCount"]==1 or (pose[0]%32!=933%32 and pose[0]//32!=933//32),"cardinal Hellhound prefix not qualified")
                    case["sub10pair"]=True
                    case["sub10diagonal"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-PAIR "):
                    require(case["entryStatus"] and case.get("sub10map")==3 and not case["liveSpawn"] and not case.get("sub10pair") and line.startswith("SUBTYPE10-PATH-PAIR PASS ") and all(d.get(k)==v for k,v in {"spawn":"839","target":"871","sprite":"129","pickup":"128","goal":"903","collision":"exact","mutation":"no"}.items()),"invalid subtype10 path pair")
                    case["sub10pair"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PAIR "):
                    require(case["entryStatus"] and case.get("sub10map")==2 and not case["liveSpawn"] and not case.get("sub10pair") and line.startswith("SUBTYPE10-PAIR PASS ") and all(d.get(k)==v for k,v in {"spawn":"267","target":"268","sprite":"149","pickup":"133","type":"6","subtype":"2","collision":"exact","mutation":"no"}.items()),"invalid subtype10 source pair")
                    case["sub10pair"]=True
                elif suite=="subtype10" and line.startswith("LIVE-SPAWN "):
                    path=case.get("sub10map")==3
                    require(case["entryStatus"] and case.get("sub10pair") and not case["liveSpawn"] and num(d,"map")==case.get("sub10map") and num(d,"monsterSprite")== (129 if path else 149) and d.get("arenaFNV")==("e1cc1826" if path else "82d2ee25") and d.get("source")==("fixture-subtype10-diagonal" if case.get("sub10diagonal") else "fixture-subtype10-path" if path else "fixture-subtype10") and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid subtype10 spawn")
                    tile,target,angle=(num(d,k) for k in ("tile","pairTile","angle"))
                    require((tile,target,angle)==((case["sub10diagPose"][0],871,case["sub10diagPose"][1]) if case.get("sub10diagonal") else (839,871,192) if path else (267,268,0)),"invalid subtype10 firing pair")
                    case["liveSpawn"]=True
                    case["sub10tile"]=target
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-MEMBER "):
                    members=case.setdefault("sub10members",[])
                    sprite,sub,tile,alive=(num(d,k) for k in ("sprite","subtype","tile","alive"))
                    require(case.get("sub10map")==3 and case["liveSpawn"] and not case["liveActive"] and not case.get("sub10paths") and num(d,"ordinal")==len(members)+1 and len(members)<64 and 0<=sprite<377 and sprite not in [m[0] for m in members] and 0<=sub<14 and 0<=tile<1024 and alive in (0,1),"invalid subtype10 activation order")
                    require(sprite!=129 or (sub,tile,alive)==(10,871,1),"invalid subtype10 path target member")
                    members.append((sprite,sub,tile,alive))
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH "):
                    paths=case.setdefault("sub10paths",[])
                    diagonal=case.get("sub10diagonal",False)
                    close=0 if diagonal else 37+len(paths)
                    require(case.get("sub10map")==3 and case["liveSpawn"] and not case["liveActive"] and case.get("sub10members") and len(paths)<(1 if diagonal else 2) and line.startswith("SUBTYPE10-PATH PASS ") and num(d,"close")==close and num(d,"targetY")== (case["sub10diagGoal"][1] if diagonal else 1824 if close==37 else 1760) and all(d.get(k)==v for k,v in {"sprite":"129","targetX":str(case["sub10diagGoal"][0]) if diagonal else "480","source":"871","dest":str(case["sub10diagGoal"][3]) if diagonal else "903","mask":"fb87","visits":str(case["sub10diagGoal"][2]) if diagonal else "1","choice":str(case["sub10diagGoal"][4]) if diagonal else "1","tie":"2","localRng":"1","status":"1","publication":"no"}.items()),"invalid subtype10 native path")
                    paths.append(close)
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-NATIVE "):
                    rows=case.setdefault("sub10blockedNative",[])
                    occupancy=num(d,"occupancy")
                    require(case.get("sub10diagPose")== (805,0) and case.get("sub10paths")==[0] and not case.get("sub10pathCensus") and occupancy==len(rows) and 0<=occupancy<=3 and line.startswith("SUBTYPE10-BLOCKED-NATIVE PASS "),"invalid native blocked planner lifecycle")
                    blocked=occupancy==3
                    require(num(d,"north")==25 and num(d,"south")==44 and num(d,"source")==871 and num(d,"dest")==[839,903,839,871][occupancy] and num(d,"status")==int(not blocked) and num(d,"visits")==int(not blocked) and num(d,"localRng")==1+int(not blocked) and num(d,"tieUsed")==int(not blocked) and d.get("restored")=="1" and d.get("publication")=="no","invalid native blocked planner")
                    rows.append(occupancy)
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-NATIVE-CENSUS "):
                    require(case.get("sub10blockedNative")==[0,1,2,3] and not case.get("sub10blockedNativeCensus") and not case.get("sub10pathCensus") and line.startswith("SUBTYPE10-BLOCKED-NATIVE-CENSUS PASS ") and all(d.get(k)==v for k,v in {"open":"3","blocked":"1","topology":"exact","localPrefix":"84","liveRng":"0","turns":"0","publication":"no"}.items()),"invalid native blocked census")
                    case["sub10blockedNativeCensus"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-P3B-ORDER "):
                    require(case.get("sub10blockedNativeCensus") and not case.get("sub10pathCensus") and not case.get("sub10p3b") and case.get("sub10members")==[(129,10,871,1)] and line.startswith("SUBTYPE10-P3B-ORDER PASS ") and all(d.get(k)==v for k,v in {"map":"3","sprite":"129","total":"47","inactive":"46","active":"1","lifecycle":"4","selection":"5","rejects":"2","order":"exact","fixture":"synthetic","publication":"no"}.items()) and 0<=num(d,"near")<num(d,"far")<377 and 129 not in (num(d,"near"),num(d,"far")) and all(HEX.fullmatch(d.get(k,"")) and d[k]!="00000000" for k in ("initial","reordered")) and d["initial"]!=d["reordered"],"invalid P3b inactive order census")
                    case["sub10p3b"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-P3B-DEATH "):
                    require(case.get("sub10p3b") and not case.get("sub10p3death") and not case.get("sub10pathCensus") and line.startswith("SUBTYPE10-P3B-DEATH PASS ") and all(d.get(k)==v for k,v in {"map":"3","first":"77","second":"109","deaths":"2","pending":"4","settled":"2","linked":"masked","rollback":"1","rng":"exact","scope":"splash-probe","publication":"no"}.items()) and 0<num(d,"cursor")<64,"invalid P3b death projection")
                    case["sub10p3death"]=True
                    if any(k in d for k in ("origin","roster","rollbackOrigin","eligibility")):
                        require(all(d.get(k)==v for k,v in {"origin":"normal4-normal2-normal4","roster":"47","rollbackOrigin":"alive47","eligibility":"unqualified"}.items()),"invalid P3b death origin")
                        case["sub10p3origin"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-CENSUS "):
                    members=case.get("sub10members",[])
                    ordinal=num(d,"ordinal")
                    require(case.get("sub10map")==3 and case["liveSpawn"] and not case["liveActive"] and not case.get("sub10pathCensus") and case.get("sub10paths")==([0] if case.get("sub10diagonal") else [37,38]) and line.startswith("SUBTYPE10-PATH-CENSUS PASS ") and num(d,"count")==len(members) and (not case.get("sub10diagonal") or len(members)==case["sub10diagCount"]) and 1<=ordinal<=len(members) and members[ordinal-1]==(129,10,871,1) and HEX.fullmatch(d.get("activation","")) and d["activation"]!="00000000" and all(d.get(k)==v for k,v in {"map":"3","sprite":"129","world":"exact","rng":"exact","liveRng":"0","turns":"0","immutable":"1","queue":"empty"}.items()) and all(num(d,k)>0 for k in ("heapMin","largestMin","dmaMin")),"invalid subtype10 path census")
                    require(d.get("p3b","none") in ("none","required") and bool(case.get("sub10p3b"))==(d.get("p3b")=="required"),"missing or unexpected P3b order census")
                    require(d.get("p3death","none") in ("none","required") and bool(case.get("sub10p3death"))==(d.get("p3death")=="required"),"missing or unexpected P3b death projection")
                    require(d.get("p3origin","none") in ("none","required") and bool(case.get("sub10p3origin"))==(d.get("p3origin")=="required"),"missing or unexpected P3b death origin")
                    case["sub10pathCensus"]=True
                    case["sub10pathLive"]=d.get("next","none")=="live"
                    require(d.get("next","none") in (("live",) if case.get("sub10diagonal") else ("none","live")),"invalid path next")
                    if not case["sub10pathLive"]:
                        case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-LIVE-ARM "):
                    require(case.get("sub10pathLive") and case.get("sub10pathCensus") and case.get("sub10blockedNativeCensus") and case.get("sub10members")==[(129,10,871,1)] and case.get("sub10diagPose")== (805,0) and not case.get("sub10pathArm") and not case.get("sub10blockedArm") and not case["liveActive"] and line.startswith("SUBTYPE10-BLOCKED-LIVE-ARM PASS ") and num(d,"sprite")==129 and num(d,"seq")>0 and num(d,"turns")==0 and num(d,"altBefore") in (0,1) and num(d,"occupancy")==3,"invalid blocked live arm")
                    case["sub10blockedArm"]=(num(d,"seq"),num(d,"turns"),num(d,"altBefore"))
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-LIVE-PLAN "):
                    require(case.get("sub10blockedArm") and not case.get("sub10blockedPlan") and not case["liveActive"] and line.startswith("SUBTYPE10-BLOCKED-LIVE-PLAN PASS ") and all(d.get(k)==v for k,v in {"sprite":"129","north":"25","south":"44","source":"871","dest":"871","status":"0","visits":"0","suffixRng":"0","tieUsed":"0","restored":"1"}.items()),"invalid blocked live plan")
                    case["sub10blockedPlan"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-LIVE-PUBLISH "):
                    require(case.get("sub10blockedPlan") and not case.get("sub10blockedPublish") and not case["liveActive"] and line.startswith("SUBTYPE10-BLOCKED-LIVE-PUBLISH PASS ") and all(d.get(k)==v for k,v in {"sprite":"129","tile":"871","suffixRng":"0","tieRng":"0","fallback":"none","move":"0"}.items()),"invalid blocked live publisher")
                    case["sub10blockedPublish"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-LIVE-COMMIT "):
                    require(case.get("sub10blockedPublish") and not case.get("sub10blockedCommit") and not case["liveActive"] and line.startswith("SUBTYPE10-BLOCKED-LIVE-COMMIT PASS ") and all(d.get(k)==v for k,v in {"ordinal":"1","delivered":"1","memberRng":"1","probes":"0","movement":"none"}.items()),"invalid blocked live delivery")
                    case["sub10blockedCommit"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BLOCKED-LIVE "):
                    require(case.get("sub10blockedCommit") and not case["liveActive"] and line.startswith("SUBTYPE10-BLOCKED-LIVE PASS "),"invalid blocked live result lifecycle")
                    seq,start,alt=case["sub10blockedArm"]
                    require(num(d,"seq")==seq and d.get("turns")==f"{start}->{start+1}" and num(d,"altBefore")==alt and num(d,"altAfter")==1-alt and num(d,"lcdFrames")>0 and all(d.get(k)==v for k,v in {"map":"3","sprite":"129","source":"871","dest":"871","rngBytes":"1","probes":"0","player":"exact","monsters":"exact","positions":"exact","topology":"exact","order":"exact","activation":"exact","projected":"no","terminal":"none","immutable":"1","queue":"empty"}.items()),"invalid blocked live result")
                    case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-LIVE-ARM "):
                    require(case.get("sub10pathLive") and case.get("sub10pathCensus") and not case.get("sub10pathArm") and not case.get("sub10blockedArm") and not case["liveActive"] and line.startswith("SUBTYPE10-PATH-LIVE-ARM PASS ") and case["sub10members"] in ([[(129,10,871,1)],[(109,1,933,1),(129,10,871,1)]] if case.get("sub10diagonal") else [[(109,1,933,1),(129,10,871,1)]]) and num(d,"close") in ((0,) if case.get("sub10diagonal") else (37,38)) and num(d,"seq")>0,"invalid path live arm")
                    case["sub10pathArm"]=(num(d,"close"),num(d,"seq"),num(d,"turns"))
                    require(d.get("terminal","none") in (("none","required","expiry") if case.get("sub10diagonal") else ("none",)),"invalid terminal admission")
                    case["sub10terminalRequired"]=d.get("terminal") in ("required","expiry")
                    case["sub10expiryRequired"]=d.get("terminal")=="expiry"
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-COMMIT "):
                    require(case.get("sub10pathArm") and not case["liveActive"] and "sub10pathCommit" not in case and line.startswith("SUBTYPE10-PATH-COMMIT PASS ") and num(d,"ordinal")==len(case["sub10members"]) and num(d,"delivered")==len(case["sub10members"]) and num(d,"memberRng")==(2 if case.get("sub10diagonal") else 4) and num(d,"cohortRng") in ((0,) if len(case["sub10members"])==1 else (0,1)) and num(d,"probes")==0,"invalid path live commit")
                    case["sub10pathCommit"]=num(d,"cohortRng")
                elif suite=="subtype10" and line.startswith("SUBTYPE10-TERMINAL "):
                    require(case.get("sub10terminalRequired") and "sub10pathCommit" in case and not case.get("sub10terminal") and not case["liveActive"] and line.startswith("SUBTYPE10-TERMINAL PASS "),"invalid terminal lifecycle")
                    before,pose,phase,delay=(num(d,k) for k in ("before","pose","phase","delay"))
                    source,start,due=(num(d,k) for k in ("sourceMs","startedMs","dueMs"))
                    selected,selected_ms,selected_pose,raster=(num(d,k) for k in ("selected","selectedMs","selectedPose","raster"))
                    require(before in (0,3) and pose==3-before and phase==129 and delay==4000+8*phase and (due-start)&0xffffffff==delay and (start-source)&0xffffffff<delay and selected in (0,1) and raster in (0,1) and (selected_pose==pose and ((selected_ms-start)&0xffffffff)<=delay if selected else not (selected_ms or selected_pose or raster)) and all(d.get(k)==v for k,v in {"sprite":"129","frameTime":"1","committed":"1","rng":"unchanged"}.items()),"invalid terminal state")
                    case["sub10terminal"]=True
                    case["sub10terminalFields"]=(pose,start,due,delay,selected)
                elif suite=="subtype10" and line.startswith("SUBTYPE10-TERMINAL-HOLD "):
                    require(case.get("sub10expiryRequired") and case.get("sub10terminal") and not case.get("sub10hold") and not case["liveActive"] and line.startswith("SUBTYPE10-TERMINAL-HOLD PASS "),"invalid terminal hold lifecycle")
                    pose,start,due,delay,selected=case["sub10terminalFields"]
                    elapsed=(num(d,"sampleMs")-start)&0xffffffff
                    require(selected==1 and num(d,"pose")==pose and num(d,"dueMs")==due and 1000<=elapsed<=delay and num(d,"raster") in (0,1) and 0<num(d,"lcdBefore")<num(d,"lcdAfter") and all(d.get(k)==v for k,v in {"sprite":"129","world":"exact","rng":"exact","turns":"unchanged"}.items()),"invalid terminal hold")
                    case["sub10hold"]=num(d,"lcdAfter")
                elif suite=="subtype10" and line.startswith("SUBTYPE10-TERMINAL-EXPIRY "):
                    require(case.get("sub10expiryRequired") and case.get("sub10hold") and not case.get("sub10expiry") and not case["liveActive"] and line.startswith("SUBTYPE10-TERMINAL-EXPIRY PASS "),"invalid terminal expiry lifecycle")
                    pose,start,due,delay,selected=case["sub10terminalFields"]
                    sample=num(d,"sampleMs")
                    require(num(d,"before")==pose and num(d,"pose")==3-pose and num(d,"oldDueMs")==due and delay<((sample-start)&0xffffffff)<=delay+2000 and ((num(d,"newDueMs")-sample)&0xffffffff)==delay and num(d,"delay")==delay and num(d,"raster") in (0,1) and case["sub10hold"]<=num(d,"lcdBefore")<num(d,"lcdAfter") and all(d.get(k)==v for k,v in {"sprite":"129","frameTime":"1","world":"exact","rng":"exact","turns":"unchanged"}.items()),"invalid terminal expiry")
                    case["sub10expiry"]=num(d,"lcdAfter")
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PATH-LIVE "):
                    require("sub10pathCommit" in case and not case["liveActive"] and line.startswith("SUBTYPE10-PATH-LIVE PASS "),"invalid path live lifecycle")
                    require(not case.get("sub10terminalRequired") or case.get("sub10terminal"),"missing terminal witness")
                    require(not case.get("sub10expiryRequired") or (case.get("sub10expiry") and num(d,"lcdFrames")>=case["sub10expiry"]),"missing terminal expiry witness")
                    close,seq,start=case["sub10pathArm"]
                    prefix=case["sub10pathCommit"]
                    require(num(d,"close")==close and num(d,"seq")==seq and d.get("turns")==f"{start}->{start+1}" and num(d,"cohortRng")==prefix and num(d,"rngBytes")==prefix+(2 if case.get("sub10diagonal") else 4) and num(d,"cohortDest") in ((933,) if prefix==0 else (901,965,932,934)) and (not case.get("sub10diagonal") or num(d,"cohortDest")!=case["sub10diagPose"][0]) and num(d,"lcdFrames")>0 and all(d.get(k)==val for k,val in {"map":"3","sprite":"129","source":"871","dest":str(case["sub10diagGoal"][3]) if case.get("sub10diagonal") else "903","memberRng":"2" if case.get("sub10diagonal") else "4","probes":"0","player":"exact","monsters":"exact","positions":"exact","link":"destination","projected":"yes","visual":"exact","immutable":"1","queue":"empty"}.items()),"invalid path live result")
                    case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-PREVIEW "):
                    require(case["liveSpawn"] and not case.get("sub10preview") and "sub10before" not in case and line.startswith("SUBTYPE10-PREVIEW PASS ") and all(d.get(k)==v for k,v in {"sprite":"149","cases":"6","attacks":"2","ranged":"2","deferred":"2","weapon":"15","alt":"toggle","rng":"exact","world":"exact","boundary":"reject","probes":"0","publication":"no"}.items()) and 0<=num(d,"misses")<=1,"invalid subtype10 ordinary preview")
                    case["sub10preview"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-STATE "):
                    require(case["liveSpawn"] and not case["liveActive"] and num(d,"map")==2 and num(d,"sprite")==149,"invalid subtype10 state identity")
                    keys=("monsters","position","topology","activation","player","drops","script","target")
                    require(all(HEX.fullmatch(d.get(k,"")) and (k=="drops" or d[k]!="00000000") for k in keys),"invalid subtype10 fingerprints")
                    if line.startswith("SUBTYPE10-STATE BEFORE "):
                        require(case.get("sub10preview") and "sub10before" not in case and "sub10arm" not in case,"missing preview or duplicate subtype10 before")
                        case["sub10before"]={k:d[k] for k in keys}
                    else:
                        require(line.startswith("SUBTYPE10-STATE AFTER ") and "sub10arm" in case and "sub10after" not in case,"invalid subtype10 after")
                        before=case["sub10before"]
                        require(d["script"]==before["script"],"subtype10 script divergence")
                        if case.get("sub10move"):
                            require(all(d[k]!=before[k] for k in ("target","monsters","position","topology")) and all(d[k]==before[k] for k in ("player","activation","drops")),"subtype10 move fingerprint divergence")
                        elif case.get("sub10live"):
                            require(all(d[k]!=before[k] for k in ("target","monsters")) and (d["player"]!=before["player"])==(case.get("sub10damage",1)>0) and all(d[k]==before[k] for k in ("activation","drops")),"subtype10 live fingerprint divergence")
                        else:
                            require(d["target"]==before["target"],"subtype10 baseline divergence")
                        case["sub10after"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-ARM "):
                    require(line.startswith("SUBTYPE10-ARM PASS ") and "sub10before" in case and "sub10arm" not in case and num(d,"map")==2 and num(d,"sprite")==149 and num(d,"tile")==case["sub10tile"] and num(d,"seq")>0 and d.get("active")=="1" and d.get("rng") in ("fixture-no-refill","fixture-attack-no-refill","fixture-highroll-no-refill","fixture-refill-hit","fixture-refill-miss","fixture-refill-rollback","fixture-ranged-move","fixture-fallback-hit","fixture-fallback-miss") and d.get("source")=="bsp","invalid subtype10 arm")
                    case["sub10move"]=d["rng"]=="fixture-ranged-move"
                    if case["sub10move"]:
                        require(num(d,"aiByte")==217 and num(d,"closeByte") in (37,38) and num(d,"tieByte")==2,"invalid subtype10 movement fixture")
                        case["sub10close"]=num(d,"closeByte")
                    case["sub10live"]=d["rng"] not in ("fixture-no-refill","fixture-ranged-move")
                    if d["rng"].startswith("fixture-fallback-"):
                        hit=0 if d["rng"]=="fixture-fallback-hit" else 255
                        damage,calc=(num(d,k) for k in ("expectedDamage","calcHit"))
                        require(num(d,"aiByte")==217 and num(d,"closeByte")==37 and num(d,"hitByte")==hit and calc>0 and 0<=damage<30 and (damage>0)==(hit<calc)==(hit==0),"invalid subtype10 fallback plan")
                        case["sub10fallback"],case["sub10damage"],case["sub10calc"],case["sub10hit"]=True,damage,calc,hit
                    if d["rng"]=="fixture-highroll-no-refill":
                        damage,calc=(num(d,k) for k in ("expectedDamage","calcHit"))
                        require(num(d,"hitByte")==255 and calc>0 and 0<=damage<30 and (damage>0)==(255<calc),"invalid subtype10 high roll plan")
                        case["sub10damage"],case["sub10calc"]=damage,calc
                    if d["rng"].startswith("fixture-refill-"):
                        mode={"fixture-refill-hit":1,"fixture-refill-miss":2,"fixture-refill-rollback":3}[d["rng"]]
                        damage,calc=(num(d,k) for k in ("expectedDamage","calcHit"))
                        hit=255 if mode==2 else 0
                        require(num(d,"hitByte")==hit and calc>0 and 0<=damage<30 and (damage>0)==(hit<calc) and (damage==0)==(mode==2),"invalid subtype10 refill plan")
                        case["sub10mode"],case["sub10calc"],case["sub10hit"]=mode,calc,hit
                        case["sub10damage"]=0 if mode==3 else damage
                    case["sub10arm"]=(num(d,"seq"),num(d,"turns"))
                elif suite=="subtype10" and line.startswith("SUBTYPE10-REPLAY "):
                    mode=case.get("sub10mode",0)
                    require(mode in (1,2,3) and "sub10arm" in case and "sub10after" not in case and not case.get("sub10replay") and line.startswith("SUBTYPE10-REPLAY PASS ") and num(d,"sprite")==149 and num(d,"mode")==mode and num(d,"probe")>0 and num(d,"cursor")== (126 if mode==3 else 9) and num(d,"delayMs")>= (1500 if mode==3 else 0) and all(d.get(k)==v for k,v in {"refill":"real","hidden":"exact","table":"exact","prefix":"retained","suffix":"rollback" if mode==3 else "commit","tail":"none" if mode==3 else "fixture7"}.items()),"invalid subtype10 replay witness")
                    case["sub10replay"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-IMPACT "):
                    require(case.get("sub10live") and case.get("sub10damage",1)>0 and "sub10arm" in case and "sub10after" not in case and not case.get("sub10impact") and line.startswith("SUBTYPE10-IMPACT PASS ") and num(d,"sprite")==149 and num(d,"probe")>0 and num(d,"logical")==187 and num(d,"mode")==7 and 0<=num(d,"frame")<=2 and d.get("witness")=="committed-lease","invalid subtype10 impact owner")
                    case["sub10impact"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-FALLBACK "):
                    require(case.get("sub10fallback") and not case.get("sub10fallbackWitness") and "sub10after" not in case and line.startswith("SUBTYPE10-FALLBACK PASS ") and num(d,"probe")>0 and all(d.get(k)==v for k,v in {"sprite":"149","tile":"268","targetX":"864","targetY":"544","mask":"fb87","aiByte":"217","closeByte":"37","visitCount":"0","prefixBytes":"3","combatBytes":"2","tieRng":"0","aiReroll":"no","prefix":"5","suffix":"not-executed","rng":"exact"}.items()),"invalid subtype10 fallback witness")
                    case["sub10fallbackWitness"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-MOVE "):
                    require(line.startswith("SUBTYPE10-MOVE PASS ") and case.get("sub10move") and case.get("sub10after") and not case["liveActive"] and num(d,"map")==2 and num(d,"sprite")==149 and num(d,"seq")==case["sub10arm"][0],"invalid subtype10 movement lifecycle")
                    start=case["sub10arm"][1]
                    close=case["sub10close"]
                    require(d.get("turns")==f"{start}->{start+1}" and num(d,"sourceTile")==268 and num(d,"destTile") in (236,300,267,269) and num(d,"aiByte")==217 and num(d,"closeByte")==close and num(d,"targetX")== (864 if close==37 else 800) and num(d,"targetY")==544 and num(d,"tieByte")==2 and num(d,"rngBytes")==10 and num(d,"memberBytes")==4 and num(d,"probes")==0 and all(num(d,k)>0 for k in ("lcdFrames","heapMin","largestMin","dmaMin")) and all(d.get(k)==v for k,v in {"mask":"fb87","player":"exact","monsters":"exact","link":"destination","projected":"yes","visual":"exact","immutable":"1","prefix":"5","suffix":"not-executed"}.items()),"invalid subtype10 move commit")
                    case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-LIVE "):
                    require(line.startswith("SUBTYPE10-LIVE PASS ") and case.get("sub10live") and bool(case.get("sub10impact"))==(case.get("sub10damage",1)>0) and case.get("sub10after") and not case["liveActive"] and num(d,"map")==2 and num(d,"sprite")==149 and num(d,"seq")==case["sub10arm"][0],"invalid subtype10 live attack")
                    start=case["sub10arm"][1]
                    mode=case.get("sub10mode",0)
                    if mode:
                        require(case.get("sub10replay") and d.get("outcome")==("rollback" if mode==3 else "commit") and num(d,"damage")==case["sub10damage"] and num(d,"calcHit")==case["sub10calc"] and num(d,"hitByte")==case["sub10hit"] and num(d,"misses")==int(mode==2),"subtype10 refill outcome divergence")
                    elif case.get("sub10fallback"):
                        require(case.get("sub10fallbackWitness") and d.get("outcome")=="commit" and num(d,"damage")==case["sub10damage"] and num(d,"calcHit")==case["sub10calc"] and num(d,"hitByte")==case["sub10hit"] and num(d,"misses")==int(case["sub10hit"]==255),"subtype10 fallback outcome divergence")
                    elif "sub10damage" in case:
                        require(num(d,"damage")==case["sub10damage"] and num(d,"calcHit")==case["sub10calc"] and num(d,"hitByte")==255 and num(d,"misses")==int(case["sub10damage"]==0),"subtype10 high roll divergence")
                    else:
                        require(num(d,"damage")>0,"old subtype10 hit must deal damage")
                    require(d.get("turns")==f"{start}->{start+1}" and num(d,"rngBytes")== (11 if case.get("sub10fallback") else 7 if mode==3 else 17) and num(d,"probes")==1 and num(d,"weapon")==15 and 0<=num(d,"damage")<30 and num(d,"hpBefore")==30 and num(d,"hpAfter")==30-num(d,"damage") and num(d,"altBefore") in (0,1) and num(d,"altAfter")==1-num(d,"altBefore") and all(num(d,k)>0 for k in ("elapsedUs","heapMin","largestMin","dmaMin","lcdFrames","lcdBytes")) and all(d.get(k)==v for k,v in {"target":"alternate-only","position":"exact","link":"exact","visual":"exact","active":"1","immutable":"1","queue":"empty","audio":"not-serviced","checkpoint":"none","player":"exact","monsters":"exact","impact9":"lease187" if case.get("sub10damage",1)>0 else "none"}.items()),"invalid subtype10 live commit")
                    case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("SUBTYPE10-BASELINE "):
                    require(line.startswith("SUBTYPE10-BASELINE PASS ") and not case.get("sub10live") and not case.get("sub10move") and case.get("sub10after") and not case["liveActive"] and num(d,"map")==2 and num(d,"sprite")==149 and num(d,"seq")==case["sub10arm"][0],"invalid subtype10 baseline")
                    start=case["sub10arm"][1]
                    require(d.get("turns")==f"{start}->{start+1}" and 0<=num(d,"rngBytes")<127 and all(num(d,k)>0 for k in ("elapsedUs","heapMin","largestMin","dmaMin")) and all(d.get(k)==v for k,v in {"target":"exact","position":"exact","link":"exact","visual":"exact","active":"1","immutable":"1","queue":"empty","audio":"not-serviced","checkpoint":"none"}.items()),"invalid subtype10 settled turn")
                    for k in ("probes","lcdFrames","lcdBytes"): num(d,k)
                    case["liveActive"]=True
                elif suite=="subtype10" and line.startswith("LIVE-RECLAIM "):
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")==case.get("sub10map") and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1" and 0<num(d,"heapBefore")<=num(d,"afterWeapon")<=num(d,"afterFont"),"invalid subtype10 reclaim")
                    case["liveReclaim"]=True
                elif suite=="subtype10" and line.startswith("LIVE-OWNER "):
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")==case.get("sub10map") and all(d.get(k)==v for k,v in {"idle":"1","root":"retained","soundRestored":"1","rngRestored":"1"}.items()),"invalid subtype10 owner")
                    require(0<num(d,"heapBefore")<=num(d,"heapAfter")+512,"invalid subtype10 handback")
                    case["liveOwner"]=True
                elif suite in ("mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("ENTRY-STATUS "):
                    map_id=1 if suite in ("mission_monster","mission_secret") else 9
                    require(not case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and d.get("ready")=="1" and d.get("active")=="0" and d.get("stage")=="before-entry","invalid mission fresh status owner")
                    case["entryStatus"]=True
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory","pickup_blink") and line.startswith("ENTRY-STATUS "):
                    map_id=12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else dialog_maps[i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else 9 if suite=="pickup_blink" else [9,1,4][i-1]
                    require(not case["entryStatus"] and not case["liveSpawn"] and not case["scriptEntry"] and num(d,"map")==map_id and d.get("ready")=="1" and d.get("active")=="0" and d.get("stage")=="before-entry","invalid fresh status owner")
                    case["entryStatus"]=True
                elif suite=="scripts_sprite" and line.startswith("SCRIPT-SPRITE BEFORE "):
                    require(case["entryStatus"] and not case["spriteBefore"] and not case["liveSpawn"] and all(d.get(k)==v for k,v in {"map":"8","tile":"764","angle":"0","event":"53","state":"0","linked":"214","override":"no"}.items()),"invalid Sector7 before witness")
                    case["spriteBefore"]=True
                elif suite=="scripts_sprite" and line.startswith("SCRIPT-SPRITE CORPSE "):
                    j=len(case["corpses"])
                    sprites=[307,318,346,319,331,308,320,321,333,343,330,281]
                    graphics=[17,18,19,17,19,17,18,17,19,17,18,17]
                    require(case["spriteBefore"] and not case["scriptEntry"] and j<12 and line.startswith("SCRIPT-SPRITE CORPSE PASS "), "unexpected corpse")
                    tile=num(d,"tile")
                    graphic=graphics[j]
                    require(tile<1024 and all(d.get(k)==v for k,v in {"event":"53","offset":str(3+j),"global":str(222+j),"sprite":str(sprites[j]),"graphic":str(graphic),"info":f"{0x80000400|graphic:08x}","order":"0","visual":"2"}.items()),"invalid corpse projection")
                    require(re.fullmatch(r"[0-9a-f]{4}",d.get("link","")) and int(d["link"],16)==(((graphic-16)<<14)|0x2800|tile),"invalid corpse link marker")
                    case["corpses"].append(sprites[j])
                elif suite=="scripts_sprite" and line.startswith("SCRIPT-SPRITE SPAWN "):
                    require(case["spriteBefore"] and len(case["corpses"])==12 and not case["scriptEntry"] and line.startswith("SCRIPT-SPRITE SPAWN PASS ") and all(d.get(k)==v for k,v in {"map":"8","event":"53","executed":"14","corpse":"12","state":"0->1","linked":"214->202","topology":"19f40a1b","checkpointMarkers":"12","checkpointBytes":"816","saveFileIO":"none"}.items()),"invalid Sector7 spawn summary")
                    case["scriptEntry"]=True
                elif suite=="scripts_sprite" and line.startswith("LIVE-SPAWN "):
                    require(case["scriptEntry"] and not case["liveSpawn"] and num(d,"map")==8 and num(d,"tile")==764 and num(d,"angle")==0 and d.get("arenaFNV")=="cec370dd" and (8 not in arena or arena[8]=="cec370dd") and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid Sector7 real spawn")
                    case["liveSpawn"]=True
                elif suite=="scripts_entry" and line.startswith("SCRIPT-ENTRY "):
                    expected={"map":"12","tile":"229","angle":"192","event":"4","global":"83","initial":"1","rotation":"1","flags":"4000040f/40000400","string":"2","empty":"yes","state":"0","script":"exact","world":"exact","facing":"real","hudClear":"real","override":"no"}
                    require(case["entryStatus"] and not case["scriptEntry"] and not case["liveSpawn"] and line.startswith("SCRIPT-ENTRY PASS ") and all(d.get(k)==v for k,v in expected.items()),"invalid Reactor entry witness")
                    case["scriptEntry"]=True
                elif suite=="scripts_entry" and line.startswith("LIVE-SPAWN "):
                    require(case["scriptEntry"] and not case["liveSpawn"] and num(d,"map")==12 and num(d,"tile")==229 and num(d,"angle")==192 and d.get("arenaFNV")=="1dfcf8c7" and (12 not in arena or arena[12]=="1dfcf8c7") and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid Reactor spawn")
                    case["liveSpawn"]=True
                elif suite in ("scripts_entry","scripts_sprite") and line.startswith("SCRIPT-ACTIVE "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("SCRIPT-ACTIVE PASS ") and num(d,"map")==(12 if suite=="scripts_entry" else 8) and d.get("session")=="1" and d.get("immutable")=="1" and num(d,"framebuffer")==38400 and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none","invalid Reactor active session")
                    case["liveActive"]=True
                elif suite in ("mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-SPAWN "):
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
                    require(not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and fnv=={9:"bc432a0f",1:"c3882516",4:"8ebd1b09"}[map_id] and (map_id not in arena or arena[map_id]==fnv) and d.get("source")==source and d.get("entry")=="real" and d.get("checkpoint")=="none", "invalid real spawn witness")
                    case["liveSpawn"]=True
                elif suite=="pickup_blink" and line.startswith("LIVE-SPAWN "):
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==9 and num(d,"angle")==64 and d.get("arenaFNV")=="bc432a0f" and (9 not in arena or arena[9]=="bc432a0f") and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid blink spawn")
                    if i==5:
                        origin,pair=num(d,"tile"),num(d,"pairTile")
                        require(d.get("source")=="fixture-pair" and 0<=origin<1024 and 0<=pair<1024 and abs(origin%32-pair%32)+abs(origin//32-pair//32)==1,"invalid real blink pickup placement")
                        case["pickupTile"]=pair
                    else:
                        require(d.get("source")=="header" and num(d,"tile")==943,"invalid blink header spawn")
                    case["liveSpawn"]=True
                elif suite in ("live_session","live_turn","lcd_endurance","lcd_owners") and line.startswith("LIVE-SPAWN "):
                    map_id, tile, angle = [(9,943,64),(1,904,64),(4,638,64)][i-1]
                    fnv=d.get("arenaFNV","")
                    require(not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and fnv=={9:"bc432a0f",1:"c3882516",4:"8ebd1b09"}[map_id] and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none", "invalid real spawn witness")
                    case["liveSpawn"]=True
                elif suite in ("live_session","live_turn") and line.startswith("LIVE-ACTIVE "):
                    require(case["liveSpawn"] and not case["liveActive"] and line.startswith("LIVE-ACTIVE PASS ") and num(d,"map")==[9,1,4][i-1] and all(d.get(k)=="1" for k in ("session","hud","resident","playerRollback")) and HEX.fullmatch(d.get("frameFNV","")) and d.get("frameFNV")!="00000000" and d.get("audio")=="not-serviced" and d.get("checkpoint")=="none", "invalid active session witness")
                    case["liveActive"]=True
                elif suite=="live_session" and line.startswith("BARREL-RADIUS "):
                    require(i==3 and case["liveActive"] and not case["liveReclaim"] and not case.get("barrelRadius") and line.startswith("BARREL-RADIUS PASS "), "unexpected barrel radius witness")
                    require(tuple(num(d,k) for k in ("map","root","second","lamp","tile","def","parm","chain","rngBytes"))==(4,166,182,156,780,135,0,2,8) and all(d.get(k)=="exact" for k in ("player","topology","script","lampState","removed")) and all(d.get(k)=="1" for k in ("immutable","soundRestored","rngRestored")) and d.get("route")=="enemy-origin","invalid barrel radius witness")
                    case["barrelRadius"]=True
                elif suite=="live_turn" and line.startswith("LIVE-TURN "):
                    k=len(case["turns"])
                    require(case["liveActive"] and not case["liveReclaim"] and k<2 and line.startswith("LIVE-TURN PASS ") and num(d,"map")==9 and num(d,"step")==k+1 and num(d,"angle")==[128,64][k] and num(d,"seq")>0 and (k==0 or num(d,"seq")==case["turns"][-1]+1) and HEX.fullmatch(d.get("frameFNV","")) and d.get("frameFNV")!="00000000" and d.get("position")=="stable" and d.get("player")=="exact" and d.get("immutable")=="1" and d.get("queue")=="empty", "invalid live turn")
                    case["turns"].append(num(d,"seq"))
                elif suite=="pickup_blink" and line.startswith("PICKUP-BLINK "):
                    require(case["liveSpawn"] and not case["liveActive"] and not case["liveReclaim"] and num(d,"case")==i,"unexpected blink record")
                    edges=case["blinkEdges"]
                    expected=[(0,0),(0,1),(1,0),(1,1)]+[(2,q) for q in range(6)] if i==2 else [(0,q) for q in range(6)]
                    if line.startswith("PICKUP-BLINK REAL PASS "):
                        logical=num(d,"logical")
                        require(i==5 and not edges and not case["blinkReal"] and num(d,"tile")==case["pickupTile"] and num(d,"seq")>0 and 0<=logical<256 and all(d.get(k)==v for k,v in {"picked":"1","creditDelta":"5","serial":"1","taken":"1","source":"synthetic-drop","script":"exact"}.items()),"missing actual pickup transaction")
                        case["blinkReal"]=True
                        case["blinkLogical"]=logical
                    elif line.startswith("PICKUP-BLINK DELAY PASS "):
                        require(i==3 and not edges and not case["blinkDelay"] and num(d,"phase")==num(d,"acks")==0 and num(d,"lcd")==1 and num(d,"wait")>=500 and d.get("suppressed")=="1","missing unacknowledged composition")
                        case["blinkDelay"]=True
                    elif line.startswith("PICKUP-BLINK MODAL PASS "):
                        at=num(d,"at")
                        require(i==4 and len(edges)==1 and not case["blinkModal"] and num(d,"phase")==0 and num(d,"mask")==1 and num(d,"acks")==2 and num(d,"lcd")==case["blinkLcd"]+1 and 0<=at<2**32 and num(d,"dt")==((at-case["blinkAt"])&0xffffffff) and num(d,"dt")>=num(d,"hidden")>=500 and d.get("pixels")=="exact","invalid modal replay")
                        case["blinkModal"]=True
                        case["blinkAt"]=at
                        case["blinkLcd"]+=1
                    elif line.startswith("PICKUP-BLINK EDGE PASS "):
                        require(len(edges)<len(expected) and (i!=3 or case["blinkDelay"]) and (i!=4 or not edges or case["blinkModal"]) and (i!=5 or case["blinkReal"]),"unexpected phase or missing delay/modal/pickup witness")
                        item,phase=expected[len(edges)]
                        at=num(d,"at")
                        dt=num(d,"dt")
                        minimum=0 if not edges else 55 if phase==0 else 105 if phase&1 else 60
                        require(num(d,"item")==item and num(d,"phase")==phase and num(d,"logical")== (case["blinkLogical"] if i==5 else [81,83,85][item]) and num(d,"lit")==1-(phase&1) and num(d,"mask")==((1<<(phase+1))-1) and num(d,"acks")==phase+1+int(case["blinkModal"]) and num(d,"pending")==(2-item if i==2 else 0) and (d.get("pixels")=="exact" or (i==5 and phase&1 and d.get("pixels")=="fresh")),"invalid blink phase identity/composition")
                        require(0<=at<2**32 and dt==(((at-case["blinkAt"])&0xffffffff) if edges else 0) and dt>=minimum and (i!=3 or not edges or dt>=500) and (num(d,"lcd")>case["blinkLcd"] if i==5 else num(d,"lcd")==case["blinkLcd"]+1),"invalid physical edge/dwell")
                        edges.append((item,phase))
                        case["blinkAt"]=at
                        case["blinkLcd"]=num(d,"lcd")
                    elif line.startswith("PICKUP-BLINK DONE PASS "):
                        require(edges==expected and num(d,"edges")==len(expected) and (num(d,"lcd")>=case["blinkLcd"] if i==5 else num(d,"lcd")==case["blinkLcd"]+1) and case["blinkDelay"]==(i==3) and case["blinkModal"]==(i==4) and case["blinkReal"]==(i==5) and all(d.get(k)==v for k,v in {"player":"exact","turns":"exact","rng":"exact","immutable":"1","fifo":"empty","restored":"1","source":"real-pickup" if i==5 else "visual-fixture","checkpoint":"none"}.items()),"incomplete blink/restore witness")
                        case["liveActive"]=True
                    else:
                        raise ValueError("unexpected blink witness")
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
                elif suite=="credits_scroll" and line.startswith("CREDITS-SCROLL "):
                    require(not case.get("creditsScroll") and line.startswith("CREDITS-SCROLL PASS ") and num(d,"case")==i, "invalid credits contract witness")
                    if i==1:
                        require(num(d,"header")==1 and num(d,"negative")==14,"invalid BMP witness")
                    elif i==2:
                        require(num(d,"holds")==4 and num(d,"transitions")==3 and num(d,"wrap")==1 and num(d,"delayedPresent")==1,"invalid clock witness")
                    else:
                        require(False,"invalid credits case")
                    case["creditsScroll"]=i
                elif suite=="audio_sd_gate" and line.startswith("AUDIO-SD-GATE "):
                    require(not case.get("sdGate") and line.startswith("AUDIO-SD-GATE PASS ") and num(d,"core")==0 and all(num(d,k)==1 for k in ("blocked","granted","outerHeld","depthRestored","joined","gateIdle","prefill")),"invalid SD checkpoint handoff")
                    case["sdGate"]=True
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
                elif suite=="audio_native" and line.startswith(("ENTRY-STATUS ","LIVE-SPAWN ")):
                    # The historic DAC route used a different map order. Retain
                    # the entry records until the current PDM schema is identified.
                    require(case.get("routeStage") is None, "late PDM route spawn")
                    case.setdefault("routeEntryRecords",[]).append((line.split()[0],d))
                elif suite=="audio_native" and line.startswith("LIVE-RECLAIM "):
                    if case.get("routeStage") is not None:
                        require(case["routeStage"] in ("stream","replay") and not case["liveReclaim"]
                                and num(d,"map")== (9,1,3,2)[i-1]
                                and num(d,"weaponIdle")==num(d,"fontIdle")==1
                                and 0<num(d,"heapBefore")<=num(d,"afterWeapon")<=num(d,"afterFont"),
                                "invalid PDM route reclaim")
                        case["liveReclaim"]=True
                elif line.startswith("PDM-ROUTE "):
                    require(suite=="audio_native" and not case["audioBegin"] and not case["audioClean"] and case["audioCold"] is None,
                            "unexpected PDM route witness")
                    if not line.startswith(("PDM-ROUTE COLD ","PDM-ROUTE COLD REPLAY ")):
                        require(num(d,"case")==i, "wrong PDM route case")
                    route = (("M_DEAD.wav",9,5822598,75),("M_STALKS.wav",1,6455296,100),
                             ("M_E2M2.wav",3,3403776,100),("M_E1M3.wav",2,6060288,100))[i-1]
                    path,map_id,frames,volume=route
                    stage=case.get("routeStage")
                    if line.startswith("PDM-ROUTE BEGIN PASS "):
                        if stage is None:
                            records=case.get("routeEntryRecords",[])
                            require([tag for tag,_ in records]==["ENTRY-STATUS","LIVE-SPAWN"], "missing or duplicated PDM route entry")
                            entry,spawn=(data for _,data in records)
                            _,fnv,tile,angle=next(w for w in memory_spawns if w[0]==map_id)
                            require(num(entry,"map")==map_id and entry.get("ready")=="1"
                                    and entry.get("active")=="0" and entry.get("stage")=="before-entry",
                                    "invalid PDM route entry owner")
                            require(num(spawn,"map")==map_id and num(spawn,"tile")==tile and num(spawn,"angle")==angle
                                    and spawn.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv)
                                    and spawn.get("source")=="header" and spawn.get("entry")=="real"
                                    and spawn.get("checkpoint")=="none", "invalid PDM route spawn")
                            case["liveSpawn"]=True
                        require(case["liveSpawn"] and stage in (None,"cold") and not case["liveReclaim"]
                                and num(d,"map")==map_id and d.get("path")=="/doomrpg/music/pcm/"+path
                                and num(d,"sourceFrames")==frames and num(d,"heapBefore")>0 and num(d,"heapPlay")>0,
                                "invalid PDM route admission")
                        if stage=="cold":
                            require(num(d,"heapBefore")==case["routeAfter"], "PDM cold replay baseline drift")
                        case["routeBefore"]=num(d,"heapBefore")
                        case["routeStage"]="begin-replay" if stage=="cold" else "begin"
                    elif line.startswith("PDM-ROUTE STREAM PASS "):
                        require(stage in ("begin","begin-replay") and num(d,"map")==map_id
                                and num(d,"frames")>=420000 and num(d,"tx")+4>=num(d,"frames")//480
                                and all(num(d,k)==0 for k in ("overflow","dmaErrors","shortWrites","sdWaitMiss","rejected"))
                                and num(d,"maxGapUs")<=65306 and num(d,"stackHwm")>=1024
                                and num(d,"rawPeak")>0 and num(d,"musicPeak")>0 and num(d,"mixed")==1
                                and num(d,"volume")==volume and num(d,"listenMs")>=20000
                                and d.get("immutable")=="1" and d.get("player")=="exact"
                                and num(d,"heapBefore")==case["routeBefore"] and num(d,"heapAfter")>0,
                                "invalid PDM route transport")
                        retained=case["routeBefore"]-num(d,"heapAfter")
                        require(retained==0 or (stage=="begin" and i==1 and not pdm_route_cold_examined
                                and retained in (28,472,476,480)), "invalid PDM route retention")
                        case["routeAfter"]=num(d,"heapAfter")
                        if stage=="begin":
                            case["routeRetained"]=retained
                            case["routeStage"]="needs-cold" if retained else "stream"
                        else:
                            case["routeStage"]="needs-replay"
                    elif line.startswith("PDM-ROUTE COLD REPLAY PASS "):
                        require(stage=="needs-replay" and num(d,"baseline")==num(d,"after")==case["routeAfter"],
                                "missing exact cold replay")
                        case["routeStage"]="replay"
                    elif line.startswith("PDM-ROUTE COLD "):
                        require(stage=="needs-cold" and num(d,"retained")==case["routeRetained"]
                                and d.get("recheck")=="required", "invalid cold route observation")
                        case["routeStage"]="cold"
                    elif line.startswith("PDM-ROUTE CLEAN "):
                        require(stage in ("stream","replay") and case["liveReclaim"]
                                and all(num(d,k)==1 for k in ("audioIdle","worldIdle","memory"))
                                and num(d,"retained")==case["routeRetained"]
                                and num(d,"rootBefore")-num(d,"rootAfter")==case["routeRetained"]
                                and num(d,"rootAfter")>0, "invalid PDM route handback")
                        case["routeStage"]="done"
                        if i==1:
                            pdm_route_cold_examined=True
                    else:
                        raise ValueError("invalid or failed PDM route witness")
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-COLD "):
                    require(case.get("routeStage") is None and i==1 and not audio_cold_seen and case["audioCold"] is None and not case["audioBegin"] and num(d,"map")==9 and num(d,"mode")==2 and num(d,"retained") in (0,480) and num(d,"heapBefore")-num(d,"heapAfter")==num(d,"retained") and d.get("idle")=="1" and num(d,"frames")>=420000 and num(d,"listenMs")>=20000 and num(d,"mixed")>0 and d.get("recheck")=="required", "invalid cold audio observation")
                    case["audioCold"]=(num(d,"heapAfter"),num(d,"retained"))
                    audio_cold_seen=True
                elif suite=="audio_native" and line.startswith("AUDIO-NATIVE-BEGIN "):
                    require(case.get("routeStage") is None and not case["audioBegin"] and line.startswith("AUDIO-NATIVE-BEGIN PASS ") and num(d,"map")== (9 if i<=2 else 3) and num(d,"mode")== (2 if i%2 else 1) and (num(d,"sourceFrames")>=457384 if i%2 else num(d,"sourceFrames")==3353363) and num(d,"volume")==100 and num(d,"effectiveVolume")==100 and d.get("checkpoint")=="none" and num(d,"heapBefore")>=61440 and num(d,"heapPlay")>=46080 and num(d,"largestBefore")>=24576 and num(d,"largestPlay")>=16384, "invalid native audio admission")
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
                elif line.startswith("MONSTER-REVEAL "):
                    # Only strict P7 captures require this currently emitted
                    # regression witness; older captures retain their parser.
                    require(suite=="mission_secret" and i==1 and case["liveSpawn"] and
                            case["pickupStage"]==1 and not case.get("monsterReveal") and
                            not case["liveReclaim"] and line.startswith("MONSTER-REVEAL PASS ") and
                            set(d)=={"event","seq","sound","activate220Us","activate264Us","settledUs"} and
                            num(d,"event")==case["secretEvent"]==71 and num(d,"seq")==case["pickupSeq"] and
                            d.get("sound")=="OFF", "invalid monster reveal identity/order")
                    a,b,settled=(num(d,k) for k in ("activate220Us","activate264Us","settledUs"))
                    # No performance threshold: only causal ordering and the
                    # UINT32_MAX missing-activation sentinel from the firmware.
                    require(0<=a<=settled<=0xffffffff and 0<=b<=settled and
                            a!=0xffffffff and b!=0xffffffff, "invalid monster reveal timings")
                    case["monsterReveal"]=True
                elif suite=="mission_secret" and line.startswith(("MISSION-SECRET-LIVE-ARM ","MISSION-SECRET-LIVE ")):
                    require(case["liveSpawn"] and not case["liveReclaim"] and num(d,"map")==1 and num(d,"event")==case["secretEvent"] and num(d,"tile")==case["pickupTile"] and num(d,"doors")==case["secretDoors"] and num(d,"total")==6,"invalid live secret identity")
                    if line.startswith("MISSION-SECRET-LIVE-ARM PASS "):
                        require(case["pickupStage"]==0 and num(d,"secrets")==case["secretCount"] and num(d,"initial")==0 and num(d,"seq")>0 and d.get("source")=="filtered-bsp-select","invalid secret arm")
                        case["pickupSeq"]=num(d,"seq")
                        case["pickupStage"]=1
                    else:
                        require(manifest is None or case.get("monsterReveal"), "missing monster reveal before secret commit")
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
                        ("MISSION-MONSTER-SAVE PASS ",{"map":"1","version":"13","bytes":"6036","slot":"10","dirtyCredits":"7","namespace":"CYDTEST","secretLine":str(case["secretLine"]),"savedSecrets":"1","dirtySecrets":"0"}),
                        ("MISSION-MONSTER-LOAD PASS ",{"map":"1","version":"13","player":"exact","resume":"pending","removed":"1","userIO":"0","secretLine":str(case["secretLine"]),"open":"1"}),
                        ("MISSION-MONSTER-RESUME PASS ",{"map":"1","sprite":str(case["crateSprite"]),"total":"30","dead":"1","records":"exact","player":"exact","pose":"exact","script":"exact","immutable":"1","repeat":"exact","queue":"empty","freshFrame":"skipped","sound":"off","visual":"corpse","alive":"0","linked":"0","secrets":"1","secretTotal":"6","lines":"exact","secretLine":str(case["secretLine"]),"lineFNV":case["secretFNV"]})]
                    require(case["secretCommand"] and case["liveSpawn"] and not case["liveReclaim"] and 0<=stage<len(expected) and line.startswith(expected[stage][0]) and all(d.get(k)==v for k,v in expected[stage][1].items()),"invalid monster reload witness")
                    case["pickupStage"]+=1
                    if stage==2: case["liveActive"]=True
                elif suite=="mission_reload" and line.startswith(("MISSION-RELOAD-SAVE ","MISSION-RELOAD-LOAD ","MISSION-RELOAD-ACTIVE ")):
                    stage=case["missionReloadStage"]
                    version,picked=("13","1") if i==1 else ("11","unknown")
                    expected=[
                        ("MISSION-RELOAD-SAVE PASS ",{"version":version,"bytes":"6036" if i==1 else "5604","slot":"10","picked":picked,"dirtyPicked":"2","savedSerial":"1","dirtySerial":"2","creditDelta":"9","namespace":"CYDTEST",**({"source":"generated"} if i==2 else {})}),
                        ("MISSION-RELOAD-LOAD PASS ",{"version":version,"picked":picked,"player":"exact","drops":"exact","resume":"pending","removed":"1","userIO":"0"}),
                        ("MISSION-RELOAD-ACTIVE PASS ",{"map":"9","session":"1","loading":"0","picked":picked,"bsp":"0","player":"exact","drops":"exact","pose":"exact","immutable":"1","queue":"empty","freshFrame":"skipped","sound":"off"})]
                    require(case["liveSpawn"] and not case["liveReclaim"] and stage<len(expected) and line.startswith(expected[stage][0]) and all(d.get(k)==v for k,v in expected[stage][1].items()), "invalid mission reload witness")
                    case["missionReloadStage"]+=1
                    if stage==2:
                        case["liveActive"]=True
                elif suite in ("mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-RECLAIM "):
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")== (1 if suite in ("mission_monster","mission_secret") else 9 if suite=="mission_reload" else [9,1,4][i-1]) and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1", "missing clean lazy-owner handback")
                    require(0 < num(d,"heapBefore") <= num(d,"afterWeapon") <= num(d,"afterFont"), "invalid lazy-owner reclamation accounting")
                    case["liveReclaim"]=True
                elif suite in ("mission_stats","mission_storage","mission_reload","mission_pickup","mission_crate","mission_monster","mission_secret") and line.startswith("LIVE-OWNER "):
                    if suite in ("mission_reload","mission_pickup","mission_crate","mission_monster"):
                        require(d.get("soundRestored")=="1", "mission sound setting not restored")
                    if suite=="mission_secret":
                        require(d.get("soundRestored")=="1","secret sound owner not restored")
                    if suite in ("mission_crate","mission_monster"):
                        require(d.get("rngRestored")=="1","mission crate RNG not restored")
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")== (1 if suite in ("mission_monster","mission_secret") else 9 if suite=="mission_reload" else [9,1,4][i-1]) and d.get("idle")=="1" and d.get("root")=="retained", "invalid session handback")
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
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory","pickup_blink") and line.startswith("LIVE-RECLAIM "):
                    require(suite!="scripts_audio" or case["audioOwner"],"audio must be released before map handback")
                    require(suite!="audio_memory" or case["memoryOwner"],"memory audio must be released before map handback")
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")==(12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else dialog_maps[i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else 9 if suite=="pickup_blink" else [9,1,4][i-1]) and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1", "missing clean lazy-owner handback")
                    require(0 < num(d,"heapBefore") <= num(d,"afterWeapon") <= num(d,"afterFont"), "invalid lazy-owner reclamation accounting")
                    case["liveReclaim"]=True
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory","pickup_blink") and line.startswith("LIVE-OWNER "):
                    if suite=="pickup_blink":
                        require(d.get("soundRestored")=="1","blink audio setting not restored")
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")==(12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else dialog_maps[i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else 9 if suite=="pickup_blink" else [9,1,4][i-1]) and d.get("idle")=="1" and d.get("root")=="retained", "invalid session handback")
                    case["liveOwner"]=True
                elif line.startswith("CLEAN "):
                    require(not case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"heapBefore")==case["before"] and d.get("memory")=="1", "invalid cleanup")
                    require(num(d,"heapAfter")+512>=case["before"] and num(d,"stackHWM")>0, "memory guard violation")
                    if suite=="res60_entry" and sha!="9f96a7656090a2a6ea72bbafe7d2712130d6498a":
                        require(num(d,"heapAfter")==case["before"], "HD entry CLEAN heap not exact")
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
                        require(registry[suite][:2] in ((10,"runtime-only"),(20,"runtime-only")) and case["saveIsolation"] and case["saveOwner"], "missing save isolation witnesses")
                    if suite=="subtype10":
                        require(case["entryStatus"] and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"],"missing subtype10 baseline lifecycle")
                    if suite=="pickup_blink":
                        require(case["entryStatus"] and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"],"missing blink lifecycle witnesses")
                    if suite=="live_session":
                        require(registry[suite][0] in (2,3) and registry[suite][1]=="live-gameplay" and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"] and (i!=3 or case.get("barrelRadius")), "missing live session witnesses")
                    if suite=="live_turn":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"] and len(case["turns"])==2,"missing live turn witnesses")
                    if suite=="audio_memory":
                        require(case["liveSpawn"] and case["memoryBegin"] and case["memoryMeasured"] and case["memoryOwner"] and case["liveReclaim"] and case["liveOwner"],"missing memory witnesses")
                    if suite=="scripts_audio":
                        require(case["liveSpawn"] and case["audioBegin"] and case["audioPass"] and case["audioOwner"] and case["liveReclaim"] and case["liveOwner"],"missing audio lease witnesses")
                    if suite=="scripts_dialog":
                        require(case["liveSpawn"] and case["liveActive"] and case["posePass"] and case["liveReclaim"] and case["liveOwner"],"missing modal witnesses")
                    if suite=="scripts_preview":
                        require(case["liveSpawn"] and case["liveActive"] and case["posePass"] and case["liveReclaim"] and case["liveOwner"],"missing preview witnesses")
                    if suite=="scripts_pose":
                        require(case["poseBegin"] and case["posePass"] and case["poseVerified"] and case["poseOwner"],"missing pose witnesses")
                    if suite=="scripts_cursor":
                        require(case["cursorBegin"] and case["cursorCorpus"] and case["cursorPass"] and case["cursorOwner"],"missing cursor witnesses")
                    if suite=="scripts_sprite":
                        require(case["spriteBefore"] and len(case["corpses"])==12 and case["scriptEntry"] and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"],"missing Sector7 sprite/ownership witnesses")
                    if suite=="scripts_entry":
                        require(case["scriptEntry"] and case["liveSpawn"] and case["liveActive"] and case["liveReclaim"] and case["liveOwner"],"missing Reactor entry/ownership witnesses")
                    if suite=="lcd_endurance":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["liveActive"] and case["lcdRollover"] and case["lcdDone"] and case["liveReclaim"] and case["liveOwner"], "missing LCD endurance lifecycle witnesses")
                    if suite=="mission_reload":
                        require(registry[suite][:2] in ((1,"live-gameplay"),(2,"live-gameplay")) and case["liveSpawn"] and case["missionReloadStage"]==3 and case["liveReclaim"] and case["liveOwner"], "missing mission reload lifecycle witnesses")
                    if suite=="mission_storage":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["missionStorageStage"]==5 and case["liveReclaim"] and case["liveOwner"], "missing mission storage lifecycle witnesses")
                    if suite=="mission_secret":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==2 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"] and (manifest is None or case.get("monsterReveal")),"missing live secret lifecycle witnesses")
                    if suite=="mission_monster":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==6 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"],"missing monster lifecycle witnesses")
                    if suite=="mission_crate":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==5 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"],"missing crate lifecycle witnesses")
                    if suite=="mission_pickup":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["pickupStage"]==4 and case["liveSpawn"] and case["liveReclaim"] and case["liveOwner"], "missing live pickup lifecycle witnesses")
                    if suite=="mission_stats":
                        require(registry[suite][:2]==(1,"live-gameplay") and case["liveSpawn"] and case["missionResource"] and case["missionDynamic"] and case["missionFinal"] and case["liveReclaim"] and case["liveOwner"], "missing mission fixture lifecycle witnesses")
                    if suite in UI_CASE_TAGS or suite=="load_ui_rgb":
                        if suite=="load_ui_rgb":
                            require(registry[suite][:2] in ((8,"runtime-only"),(14,"runtime-only")), "invalid load UI case count")
                        if manifest is not None or case.get("uiStage",0):
                            require(case.get("uiStage",0)==(7 if suite=="load_ui_rgb" else 1), "missing UI witnesses")
                    if suite=="credits_scroll":
                        require(registry[suite][:2]==(2,"runtime-only") and case.get("creditsScroll")==i,"missing credits contract witness")
                    if suite=="audio_sd_gate":
                        require(registry[suite][:2]==(1,"runtime-only") and case.get("sdGate"),"missing SD checkpoint handoff witness")
                    if suite=="audio_pdm_worker":
                        require(registry[suite][:2]==(1,"runtime-only") and case["pdmBegin"] and case["pdmStream"] and case["pdmClean"],"missing PDM worker lifecycle witnesses")
                    if suite=="audio_pdm_resident":
                        require(registry[suite][:2] in ((2,"live-gameplay"),(3,"live-gameplay"),(4,"live-gameplay")) and case["pdmResidentReady"] and case["pdmBegin"] and case["pdmSfx"] and case["pdmStream"] and case["pdmClean"] and case["pdmResidentClean"],"missing resident worker lifecycle witnesses")
                    if suite=="audio_pdm":
                        require(registry[suite][:2]==(1,"runtime-only") and case["pdmBegin"] and case["pdmStream"] and case["pdmClean"],"missing PDM lifecycle witnesses")
                    if suite=="audio_native":
                        route_ok=case.get("routeStage")=="done"
                        legacy_ok=case.get("routeStage") is None and case["audioBegin"] and case["audioStream"] and case["audioClean"]
                        require(registry[suite][:2]==(4,"live-gameplay") and
                                (route_ok or (manifest is None and legacy_ok)), "missing native audio lifecycle witnesses")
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
    p.add_argument("--manifest",type=Path,help="Require exact ordered registry and current P7 audio route witnesses")
    p.add_argument("--first-suite",help="Require this isolated suite as the first selection after BOOT")
    a=p.parse_args()
    try:
        require(a.min_full>=0,"negative minimum")
        manifest=json.loads(a.manifest.read_text()) if a.manifest else None
        result=parse(a.log.read_text(encoding="utf-8",errors="replace"),a.sha,a.profile,a.min_full,a.require_suite,a.first_suite,manifest,resolution=a.resolution)
    except (ValueError,OSError,KeyError,TypeError) as e:
        print(json.dumps({"status":"FAIL","error":str(e)},indent=2))
        return 1
    print(json.dumps(result,indent=2))
    return 0

if __name__=="__main__":
    raise SystemExit(main())
