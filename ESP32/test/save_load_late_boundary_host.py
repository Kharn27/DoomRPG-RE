#!/usr/bin/env python3
"""P0f-d1: actual full synchronous LOAD coordinator and cleanup dispatch.

Every post-teardown decision is exercised with counted, deliberately
controlled leaves. This is not a real map/owner restoration, physical SD,
or proof of complete rollback. Separate codec and resident PAK oracles
retain responsibility for their own actual leaf behavior.
"""
from pathlib import Path
import subprocess
import tempfile
from save_load_preflight_boundary_host import ROOT, SOURCE, RESULT

def extract(signature):
    start = SOURCE.index(signature)
    begin = SOURCE.index("{", start)
    depth = 1
    end = begin + 1
    while depth:
        depth += (SOURCE[end] == "{") - (SOURCE[end] == "}")
        end += 1
    return SOURCE[start:end] + "\n"

PRE = r'''
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include <initializer_list>
#include "esp_bsp_reader.h"

// Deliberately small controlled test types, not claims about production ABI.
// Actual V1-V12 ABI and shape validation are exercised by the codec oracle.
constexpr uint16_t kVersionV6=6, kVersionV7=7, kVersionV8=8, kVersionV9=9,
                   kVersionV10=10, kVersionV11=11, kVersionV12=12;
struct Player { uint32_t xpGained; };
struct View { int32_t viewX,viewY,viewAngle; };
struct NativeSaveCore {
    uint32_t targetMapId,gameplayLoadMapId,sourceBytes,sourceCrc32,
             runtimeFNV1a,playerFNV1a,recordCrc32;
    uint16_t version;
    Player player;
    View view;
};
struct Resources { uint16_t consumedCount,consumedBytes; };
struct Script { uint8_t storage[4];uint32_t storageBytes,eventCount,byteCodeCount; };
struct Lines {
    uint8_t openBits[2],lockedBits[2],texture10Bits[2];
    uint32_t bitsetBytes,lineCount,lineStateFNV1a,textureStateFNV1a;
};
struct Removed { uint8_t removedBits[2];uint32_t removedBytes,stateFNV1a; };
struct Progress { uint8_t complete; };
struct LoadedSaveRecord {
    NativeSaveCore core;
    Resources resources;
    Script script;
    Lines lines;
    Removed actionRemoved;
    Progress levelProgress;
    uint16_t fileBytes;
    uint8_t hasResources,hasScript,hasLines,hasActionRemoved;
    uint32_t crateRawFNV,automapRawFNV,monsterRawFNV,dropsRawFNV;
};
struct EspMapResidentSnapshot { uint32_t unused; };
struct EspNativeGameplaySessionConfig { uint32_t unused; };
struct EspMapRuntimeView { uint32_t sourceBytes,sourceCrc32,arenaFNV1a; };
using EspMapResidentLifecycleStatus = int;
constexpr int ESP_MAP_RESIDENT_OK=0;
static struct { LoadedSaveRecord loaded; } saveWorkspace;
static char kSavePath[48]="/slot01.sav", kBackupPath[52]="/slot01.sav.bak";
static constexpr char kLegacySavePath[]="/legacy.sav";
static constexpr char kLegacyBackupPath[]="/legacy.sav.bak";
static uint8_t activeSlot;
static const char* activeReadPath;
static const char* kLogPath="host-checkpoint";
static constexpr char ESP_ASSET_PACK_DEFAULT_PATH[]="/DoomRPG-ESP32.pak";
static constexpr uint32_t sourceBytes=1024,sourceCrc=0x12345678,arena=0x34567890,
                          playerHash=0x87654321,removedHash=0x11122233;
static const uint16_t lengths[]={0,132,276,808,1212,1356,1532,1936,3548,5444,5460,5604,5604};
enum Gate {
    NoFault, ResidentStatus, RuntimeMissing, RuntimeBytes, RuntimeCRC,
    RuntimeArena, ResidentReady, PlayerRestore, PlayerFingerprint, ViewRestore,
    LevelProgress, Hud, ResourceRestore, ScriptRestore, ScriptFingerprint,
    LineRestore, RemovedRestore, RemovedFingerprint, Crate, Automap,
    V8Replay, V8Monster, Spatial, Drops, Config, Resume
};
static Gate fault;
static unsigned version,role;
static bool oldSession,packOpen,oldMap,newMap,pose,loading,deferred,configured;
static unsigned sessionResets,mapResets,spawnResets,aborts,begins,legacyProgress,
                dropResets,unknownDrops,residentLoads,packReads,packOpens,packCloses;
static std::vector<unsigned> progress,spawnOrder;
static std::vector<Gate> trace;
static EspMapRuntimeView runtime;
static bool playerTouched; // intentionally NOT cleared by map/spawn cleanup mock
static const char* originalPath;
static uint32_t fnv1aBytes(const uint8_t*,size_t); // defined by extracted body below

static void fixture(unsigned v,bool defer,Gate f=NoFault) {
    version=v;role=(v-1)%4;fault=f;
    oldSession=oldMap=pose=true;
    packOpen=newMap=loading=configured=playerTouched=false;
    deferred=defer;
    sessionResets=mapResets=spawnResets=aborts=begins=legacyProgress=0;
    dropResets=unknownDrops=residentLoads=packReads=packOpens=packCloses=0;
    progress.clear();spawnOrder.clear();trace.clear();
    activeSlot=1;activeReadPath=nullptr;
    std::strcpy(kSavePath,"/slot01.sav");
    std::strcpy(kBackupPath,"/slot01.sav.bak");
    originalPath=role==0?"/slot01.sav":role==1?"/slot01.sav.bak":
                 role==2?"/legacy.sav":"/legacy.sav.bak";
    runtime={sourceBytes,sourceCrc,arena};
}
static bool hit(Gate g) {
    assert(!oldSession&&!oldMap&&newMap&&mapResets==1&&spawnResets==1);
    assert(!configured);
    trace.push_back(g);
    return fault!=g;
}
static bool readBestRecord(LoadedSaveRecord* out,bool* backup) {
    assert(oldSession&&oldMap&&pose&&!sessionResets);
    out->core={1,1,sourceBytes,sourceCrc,arena,playerHash,0x44455566,
               static_cast<uint16_t>(version),{8},{32,96,0}};
    out->fileBytes=lengths[version];
    out->hasResources=version>=2;out->hasScript=version>=3;
    out->hasLines=version>=4;out->hasActionRemoved=version>=5;
    out->script.storageBytes=4;out->script.storage[0]=1;
    out->lines.bitsetBytes=2;out->actionRemoved.removedBytes=2;
    out->actionRemoved.stateFNV1a=removedHash;
    out->crateRawFNV=0x1111;out->automapRawFNV=0x2222;
    out->monsterRawFNV=0x3333;out->dropsRawFNV=0x4444;
    activeReadPath=role==0?kSavePath:role==1?kBackupPath:
                   role==2?kLegacySavePath:kLegacyBackupPath;
    *backup=(role==1||role==3);
    return true;
}
static bool EspMapCatalog_isValidId(uint32_t id) {return id==1;}
static const char* EspMapCatalog_nameForId(uint32_t id) {return id==1?"intro.bsp":nullptr;}
static bool EspAssetPack_isOpen(){return packOpen;}
static bool EspAssetPack_isSourceProbeActive(){return false;}
static bool EspAssetPack_isResident(){return oldSession;}
static bool EspNativeGameplaySession_isActive(){return oldSession;}
static bool EspAssetPack_open(const char* path) {
    assert(oldSession&&!packOpen&&!strcmp(path,ESP_ASSET_PACK_DEFAULT_PATH));
    ++packOpens;return packOpen=true;
}
static void EspAssetPack_close(){assert(packOpen);++packCloses;packOpen=false;}
int EspBspReader_inventoryPackEntry(const char* name,EspBspInventory* out) {
    assert(oldSession&&packOpen&&!strcmp(name,"intro.bsp"));
    ++packReads;
    out->sourceBytes=out->consumedBytes=sourceBytes;
    out->crc32=out->expectedCrc32=sourceCrc;
    out->trailingBytes=0;out->plan.persistentBytes=512;return 1;
}
static void EspNativeGameplaySessionCoordinator_reset() {
    assert(oldSession&&oldMap&&pose&&!packOpen&&packReads==1);
    ++sessionResets;oldSession=false;
    // Simulate selector mutation after candidate capture; every later reader
    // must still receive the frozen original path and raw identity.
    activeSlot=2;std::strcpy(kSavePath,"/slot02.sav");
    std::strcpy(kBackupPath,"/slot02.sav.bak");activeReadPath=kSavePath;
}
static int EspNativeTransitionPresentation_beginLoading(uint32_t map) {
    assert(!oldSession&&oldMap&&map==1&&!begins);
    ++begins;loading=!deferred;return loading;
}
static void EspNativeTransitionPresentation_deferFlashUntilCache(){assert(loading);}
static void EspNativeTransitionPresentation_checkpointProgress(unsigned p,const char*) {
    assert(loading&&(progress.empty()||p>progress.back()));progress.push_back(p);
}
static void EspNativeTransitionPresentation_abortLoading(const char* reason) {
    assert(loading&&mapResets==2&&spawnResets==2&&!configured);
    assert(!strcmp(reason,fault>=ResidentStatus&&fault<=ResidentReady?"RESIDENT":"RESTORE"));
    ++aborts;loading=false;
}
static void EspMapResidentLifecycle_resetAll() {
    assert(!oldSession);++mapResets;oldMap=newMap=false;
}
static void resetOwner(unsigned n) {
    assert(!oldMap&&!newMap&&mapResets>0);
    assert(n==spawnOrder.size()%9);
    spawnOrder.push_back(n);
    if(n==0)pose=false;
    if(n==8)++spawnResets;
}
static void EspPlayerView_reset(){resetOwner(0);}
static void EspHudRefresh_reset(){resetOwner(1);}
static void EspPlayerFreshMap_reset(){resetOwner(2);}
static void EspPlayerInitialTile_reset(){resetOwner(3);}
static void EspPlayerOrientation_reset(){resetOwner(4);}
static void EspPlayerFinishRotationTile_reset(){resetOwner(5);}
static void EspPlayerFacing_reset(){resetOwner(6);}
static void EspHudPostLoadClear_reset(){resetOwner(7);}
static void EspNativeGameplayDispatch_reset(){resetOwner(8);}
static int EspMapResidentLifecycle_loadFromEmpty(const char* name,
    const EspBspInventory* inventory,EspMapResidentSnapshot* snapshot) {
    assert(!oldMap&&!newMap&&!pose&&mapResets==1&&spawnResets==1);
    assert(!strcmp(name,"intro.bsp")&&inventory->crc32==sourceCrc&&snapshot);
    ++residentLoads;
    newMap=true; // model partially built map even on failure
    if(fault==RuntimeBytes)++runtime.sourceBytes;
    if(fault==RuntimeCRC)++runtime.sourceCrc32;
    if(fault==RuntimeArena)++runtime.arenaFNV1a;
    return fault==ResidentStatus?1:ESP_MAP_RESIDENT_OK;
}
static const EspMapRuntimeView* EspMapRuntime_view() {
    return fault==RuntimeMissing?nullptr:&runtime;
}
static bool EspMapResidentLifecycle_isReady(){return fault!=ResidentReady;}
static bool EspNativeGameplayPlayerState_restore(const Player*) {
    playerTouched=true;return hit(PlayerRestore);
}
static uint32_t EspNativeGameplayPlayerState_fingerprint() {
    return hit(PlayerFingerprint)?playerHash:0;
}
static bool restoreView(const NativeSaveCore&){pose=true;return hit(ViewRestore);}
static bool EspPlayerFreshMap_restoreProgress(const Progress*){return hit(LevelProgress);}
static bool reprimeHudOwners(const NativeSaveCore&){return hit(Hud);}
static bool EspNativeGameplayPlayerResources_restore(const Resources*){return hit(ResourceRestore);}
static bool EspMapScriptState_restore(const Script*){return hit(ScriptRestore);}
static uint32_t EspMapScriptState_fingerprint() {
    const auto& s=saveWorkspace.loaded.script;
    const auto f=fnv1aBytes(s.storage,s.storageBytes);
    return hit(ScriptFingerprint)?f:f^1U;
}
static bool EspMapLineCheckpoint_restore(const Lines*){return hit(LineRestore);}
static bool EspNativeGameplayActionEngine_restoreRemoved(const Removed*){return hit(RemovedRestore);}
static uint32_t EspNativeGameplayActionEngine_removedFingerprint() {
    return hit(RemovedFingerprint)?removedHash:0;
}
static void pathCheck(const char* path,const NativeSaveCore& core,uint32_t raw,uint32_t expected) {
    assert(activeSlot==2&&!strcmp(path,originalPath)&&core.version==version&&raw==expected);
}
static bool restoreCrateSection(const char* p,const NativeSaveCore& c,uint32_t raw,
                                uint16_t*,uint32_t*) {
    pathCheck(p,c,raw,0x1111);return hit(Crate);
}
static bool restoreAutomapSection(const char* p,const NativeSaveCore& c,uint32_t raw,
                                  uint16_t*,uint16_t*,uint16_t*,uint32_t*) {
    pathCheck(p,c,raw,0x2222);return hit(Automap);
}
static bool recoverOneShotTopologyFromScript(const NativeSaveCore&,uint16_t*,uint16_t*,uint16_t*) {
    return hit(V8Replay);
}
static bool stageV8MonsterSection(const char* p,const NativeSaveCore& c,uint32_t raw,
                                  uint16_t*,uint32_t*) {
    pathCheck(p,c,raw,0x3333);return hit(V8Monster);
}
static bool restoreV9MonsterSpatialSections(const char* p,const NativeSaveCore& c,uint32_t raw,
                                           uint16_t*,uint32_t*,uint32_t*,uint32_t*,uint32_t*) {
    pathCheck(p,c,raw,0x3333);return hit(Spatial);
}
static bool restoreMonsterDropSection(const char* p,const NativeSaveCore& c,uint32_t raw,
                                      uint8_t*,uint32_t*,uint32_t*,uint8_t*) {
    pathCheck(p,c,raw,0x4444);return hit(Drops);
}
static bool sessionConfigForPlayer(const Player&,EspNativeGameplaySessionConfig*) {
    return hit(Config);
}
static bool EspNativeGameplaySession_configureResume(const EspNativeGameplaySessionConfig*) {
    if(!hit(Resume))return false;
    configured=true;return true;
}
static void EspPlayerFreshMap_resumeLegacy(uint32_t map,uint32_t xp) {
    assert(configured&&map==1&&xp==8);++legacyProgress;
}
static void EspNativeGameplayMonsterDrop_reset(){assert(configured);++dropResets;}
static void EspNativeGameplayMonsterDrop_markPickupHistoryUnknown() {
    assert(configured&&dropResets==1);++unknownDrops;
}
'''

POST = r'''
static std::vector<Gate> expected(unsigned v) {
    std::vector<Gate> e={PlayerRestore,PlayerFingerprint,ViewRestore};
    if(v>=10)e.push_back(LevelProgress);
    e.push_back(Hud);
    if(v>=2)e.push_back(ResourceRestore);
    if(v>=3){e.push_back(ScriptRestore);e.push_back(ScriptFingerprint);}
    if(v>=4)e.push_back(LineRestore);
    if(v>=5){e.push_back(RemovedRestore);e.push_back(RemovedFingerprint);}
    if(v>=6)e.push_back(Crate);
    if(v>=7)e.push_back(Automap);
    if(v==8){e.push_back(V8Replay);e.push_back(V8Monster);}
    if(v>=9)e.push_back(Spatial);
    if(v>=11)e.push_back(Drops);
    e.push_back(Config);e.push_back(Resume);
    return e;
}
static void common() {
    assert(!oldSession&&!oldMap&&!packOpen&&sessionResets==1&&residentLoads==1);
    assert(packOpens==1&&packCloses==1&&packReads==1&&begins==1);
}
static void failed(bool defer,const std::vector<unsigned>& expectedProgress) {
    common();
    assert(!newMap&&!pose&&!configured&&!loading);
    assert(mapResets==2&&spawnResets==2&&spawnOrder.size()==18);
    assert(aborts==(defer?0U:1U));
    assert(progress==(defer?std::vector<unsigned>{}:expectedProgress));
    assert(!legacyProgress&&!dropResets&&!unknownDrops);
}
int main() {
    unsigned controls=0,resident=0,restore=0,mutableResidueWitnesses=0;
    for(unsigned v=1;v<=12;++v)for(bool defer:{false,true}) {
        const auto stages=expected(v);
        fixture(v,defer);
        assert(loadNow()==ESP_NATIVE_SAVE_LOAD_RESUME_PENDING);
        common();
        assert(trace==stages&&configured&&newMap&&pose&&loading!=defer);
        assert(mapResets==1&&spawnResets==1&&spawnOrder.size()==9&&!aborts);
        assert(progress==(defer?std::vector<unsigned>{}:std::vector<unsigned>{10,30,60,75,85}));
        assert(legacyProgress==(v<10?1U:0U)&&dropResets==(v<11?1U:0U)&&unknownDrops==dropResets);
        ++controls;
        for(Gate g:{ResidentStatus,RuntimeMissing,RuntimeBytes,RuntimeCRC,RuntimeArena,ResidentReady}) {
            fixture(v,defer,g);
            assert(loadNow()==ESP_NATIVE_SAVE_LOAD_FAILED_AFTER_RESET);
            failed(defer,{10,30});assert(trace.empty()&&!playerTouched);++resident;
        }
        for(size_t i=0;i<stages.size();++i) {
            fixture(v,defer,stages[i]);
            assert(loadNow()==ESP_NATIVE_SAVE_LOAD_FAILED_AFTER_RESET);
            failed(defer,{10,30,60});
            assert(trace==std::vector<Gate>(stages.begin(),stages.begin()+i+1));
            // The real cleanup dispatch has no direct player-state reset.
            // A controlled leaf can have mutated before returning failure.
            // This witness is not a claim about actual surviving player bytes.
            assert(playerTouched);++mutableResidueWitnesses;++restore;
        }
    }
    assert(controls==24&&resident==144&&restore==304&&mutableResidueWitnesses==304);
    std::printf("PASS P0f-d1 full dispatch controls=%u resident=%u restore=%u cleanup-residue-model=%u NOT-playable\n",
                controls,resident,restore,mutableResidueWitnesses);
}
'''

def main():
    start=SOURCE.index("enum class LoadPathRole")
    end=SOURCE.index("\n/*\n * V1..V12",start)
    load=SOURCE[start:end]
    assert load.count("return ESP_NATIVE_SAVE_LOAD_FAILED_AFTER_RESET;")==2
    assert load.count("return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;")==1
    actual="".join(extract(s) for s in (
        "uint32_t fnv1aBytes(", "uint32_t countBits(", "constexpr bool versionHasDrops(",
        "bool inventoryForRecord(", "void resetSpawnOwners(", "void resetFailedLoad("))
    with tempfile.TemporaryDirectory(prefix="doom-save-load-late-") as directory:
        root=Path(directory)
        cpp,exe=root/"late.cpp",root/"late"
        cpp.write_text(RESULT+"\n"+PRE+actual+load+POST,encoding="utf-8")
        subprocess.run(["c++","-std=c++17","-Wall","-Wextra","-Werror",
                        "-I"+str(ROOT/"include"),str(cpp),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)

if __name__=="__main__":
    main()
