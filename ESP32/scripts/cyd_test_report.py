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

def parse(log, sha, profile, min_full=1, required=(), first_suite=None):
    require(SHA.fullmatch(sha), "expected clean 40-character commit SHA")
    registry = {}
    boot = False
    current = None
    runs = []
    pak = None
    bsp = {}
    arena = {}
    resident_maps = [1,2,3,4,5,6,7,8,9,10,12]
    memory_spawns = [(1,"c3882516",904,64),(2,"82d2ee25",477,192),(3,"e1cc1826",93,128),(4,"8ebd1b09",638,64),(5,"f674ae16",880,128),(6,"3626820d",892,128),(7,"b7bfe544",120,0),(8,"cec370dd",764,0),(9,"bc432a0f",943,64),(10,"ce8d49c7",665,128),(12,"1dfcf8c7",229,192)]
    memory_tracks = {1:"M_STALKS.wav",2:"M_E1M3.wav",3:"M_E2M2.wav",9:"M_DEAD.wav"}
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
                if name in ("lcd_endurance","lcd_owners"):
                    require((count,mode)==(1,"live-gameplay"),"invalid LCD registry")
                if name=="audio_memory":
                    require((count,mode)==(11,"live-gameplay"),"invalid audio memory registry")
                if name=="scripts_audio":
                    require((count,mode)==(5,"live-gameplay"),"invalid audio registry")
                if name=="scripts_dialog":
                    require((count,mode)==(4,"live-gameplay"),"invalid dialog registry")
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
                for name, spec in BASE.items():
                    require(name in registry and registry[name][:2] == spec, "missing or changed baseline suite: " + name)
                require(all(name in registry for name in required), "required suite absent")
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
                                     "audioBegin":False,"audioPass":False,"audioOwner":False,"audioDoctor":[],"modalRecords":[],"modalWait":[],"modalCase":None,"modalCloses":[],"previewFrames":[],"poseBegin":False,"posePass":False,"poseVerified":False,"poseOwner":False,"cursorBegin":False,"cursorCorpus":False,"cursorRecords":[],"cursorPass":False,"cursorOwner":False,"spriteBefore":False,"corpses":[],"entryStatus":False,"scriptEntry":False,"liveSpawn":False,"liveActive":False,"liveOwner":False,"liveReclaim":False,"turns":[],"lcdRollover":False,"lcdDone":False,"lcdModal":False,"lcdReturn":False,"memoryBegin":False,"memoryMeasured":False,"memoryOwner":False,"memoryPre":0,
                                     "owner":False,"bsp":False,"replays":[], "scripts":[], "pak":False}
            elif line.startswith(("PAK ", "BSP ", "RUNTIME ", "SCRIPT-SOURCE ", "OWNER ", "RESIDENT ", "RESIDENT-ROLLBACK ", "RESIDENT-OWNER ", "SAVE-ISOLATION ", "SAVE-OWNER ", "LIVE-SPAWN ", "LIVE-ACTIVE ", "LIVE-RECLAIM ", "LIVE-TURN ", "LIVE-OWNER ", "ENTRY-STATUS ", "SCRIPT-ENTRY ", "SCRIPT-SPRITE ", "SCRIPT-CURSOR ", "SCRIPT-POSE ", "SCRIPT-PREVIEW ", "SCRIPT-MODAL ", "SCRIPT-DOCTOR ", "SCRIPT-DIALOG ", "SCRIPT-AUDIO ", "AUDIO-MEMORY ", "SCRIPT-ACTIVE ", "LCD-BEGIN ", "LCD-ROLLOVER ", "LCD-ENDURANCE ", "LCD-OWNER-BEGIN ", "LCD-OWNER-MODAL ", "LCD-OWNER-RETURN ", "CLEAN ", "CASE ")):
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
                    map_id,fnv,tile,angle=[(9,"bc432a0f",943,64),(3,"e1cc1826",93,128),(6,"3626820d",892,128),(10,"ce8d49c7",665,128)][i-1]
                    require(case["entryStatus"] and not case["liveSpawn"] and num(d,"map")==map_id and num(d,"tile")==tile and num(d,"angle")==angle and d.get("arenaFNV")==fnv and (map_id not in arena or arena[map_id]==fnv) and d.get("source")=="header" and d.get("entry")=="real" and d.get("checkpoint")=="none","invalid modal spawn")
                    case["liveSpawn"]=True
                elif suite=="scripts_dialog" and line.startswith(("SCRIPT-MODAL ","SCRIPT-DOCTOR ","SCRIPT-DIALOG ")):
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
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory") and line.startswith("ENTRY-STATUS "):
                    map_id=12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else [9,3,6,10][i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else [9,1][i-1]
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
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory") and line.startswith("LIVE-RECLAIM "):
                    require(suite!="scripts_audio" or case["audioOwner"],"audio must be released before map handback")
                    require(suite!="audio_memory" or case["memoryOwner"],"memory audio must be released before map handback")
                    require(case["liveActive"] and not case["liveReclaim"] and num(d,"map")==(12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else [9,3,6,10][i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else [9,1][i-1]) and d.get("weaponIdle")=="1" and d.get("fontIdle")=="1", "missing clean lazy-owner handback")
                    require(0 < num(d,"heapBefore") <= num(d,"afterWeapon") <= num(d,"afterFont"), "invalid lazy-owner reclamation accounting")
                    case["liveReclaim"]=True
                elif suite in ("live_session","live_turn","scripts_entry","scripts_sprite","scripts_preview","scripts_dialog","scripts_audio","lcd_endurance","lcd_owners","audio_memory") and line.startswith("LIVE-OWNER "):
                    require(case["liveReclaim"] and not case["liveOwner"] and num(d,"map")==(12 if suite=="scripts_entry" else 8 if suite=="scripts_sprite" else [8,12][i-1] if suite=="scripts_preview" else [9,3,6,10][i-1] if suite=="scripts_dialog" else [3,10,8,9,6][i-1] if suite=="scripts_audio" else memory_spawns[i-1][0] if suite=="audio_memory" else [9,1][i-1]) and d.get("idle")=="1" and d.get("root")=="retained", "invalid session handback")
                    case["liveOwner"]=True
                elif line.startswith("CLEAN "):
                    require(not case["clean"] and d.get("suite")==suite and num(d,"id")==i and num(d,"heapBefore")==case["before"] and d.get("memory")=="1", "invalid cleanup")
                    require(num(d,"heapAfter")+512>=case["before"] and num(d,"stackHWM")>0, "memory guard violation")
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
    p.add_argument("--first-suite",help="Require this isolated suite as the first selection after BOOT")
    a=p.parse_args()
    try:
        require(a.min_full>=0,"negative minimum")
        result=parse(a.log.read_text(encoding="utf-8",errors="replace"),a.sha,a.profile,a.min_full,a.require_suite,a.first_suite)
    except (ValueError,OSError) as e:
        print(json.dumps({"status":"FAIL","error":str(e)},indent=2))
        return 1
    print(json.dumps(result,indent=2))
    return 0

if __name__=="__main__":
    raise SystemExit(main())
