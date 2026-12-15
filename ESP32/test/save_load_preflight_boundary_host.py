#!/usr/bin/env python3
"""P0f-a characterization: real LOAD prefix and BSP identity predicate.

Only the executable prefix up to loadFromEmpty is compiled. Controlled leaves
represent read, PAK transport, presentation and destructive owners; this is
NOT a real map restore or a physical PAK/SD proof. The destructive failures
are expected witnesses of the existing bug, to be inverted by P0f-b.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")

PRE = r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "esp_bsp_reader.h"

struct NativeSaveCore { uint32_t targetMapId, sourceBytes, sourceCrc32; };
struct LoadedSaveRecord { NativeSaveCore core; };
struct EspMapResidentSnapshot { uint32_t unused; };
struct EspNativeGameplaySessionConfig { uint32_t unused; };
struct EspMapRuntimeView {};
using EspMapResidentLifecycleStatus = int;
static struct { LoadedSaveRecord loaded; } saveWorkspace;
static const char* activeReadPath = nullptr;
static const char* kLogPath = "host-checkpoint";
static constexpr char ESP_ASSET_PACK_DEFAULT_PATH[] = "/DoomRPG-ESP32.pak";
static constexpr NativeSaveCore candidate{1U, 1024U, 0x12345678U};
enum class Fault {
    None, Read, MapName, EmptyName, MapId, Open, Inventory,
    Bytes, Crc, Expected, Consumed, Trailing, Plan, Close
};
static Fault fault;
static bool oldSession, oldMap, oldPose, packOpen, loading, deferLoading;
static unsigned sessionResets, mapResets, spawnResets, opens, closes, reads;
static unsigned begins, aborts, progress;
static void fixture(Fault f = Fault::None) {
    fault=f;
    oldSession=oldMap=oldPose=true;
    packOpen=loading=deferLoading=false;
    sessionResets=mapResets=spawnResets=opens=closes=reads=0;
    begins=aborts=progress=0;
    activeReadPath=nullptr;
}
static bool preserved() {
    return oldSession && oldMap && oldPose &&
           sessionResets==0 && mapResets==0 && spawnResets==0;
}
static bool destroyed() {
    return !oldSession && !oldMap && !oldPose &&
           sessionResets==1 && mapResets==1 && spawnResets==1;
}
static bool readBestRecord(LoadedSaveRecord* out, bool* backup) {
    if (fault==Fault::Read) return false;
    out->core=candidate;
    *backup=false;
    activeReadPath=kLogPath;
    return true;
}
static bool EspMapCatalog_isValidId(uint32_t id) {
    return id==candidate.targetMapId && fault!=Fault::MapId;
}
static const char* EspMapCatalog_nameForId(uint32_t id) {
    if (id!=candidate.targetMapId || fault==Fault::MapName) return nullptr;
    return fault==Fault::EmptyName ? "" : "intro.bsp";
}
static bool EspAssetPack_isOpen() { return packOpen; }
static bool EspAssetPack_open(const char* path) {
    assert(!packOpen && !strcmp(path, ESP_ASSET_PACK_DEFAULT_PATH));
    ++opens;
    if (fault==Fault::Open) return false;
    return packOpen=true;
}
static void EspAssetPack_close() {
    assert(packOpen);
    ++closes;
    // Defensive close postcondition witness, not a physical FAT simulation.
    if (fault!=Fault::Close) packOpen=false;
}
int EspBspReader_inventoryPackEntry(const char* name, EspBspInventory* out) {
    assert(packOpen && !strcmp(name, "intro.bsp") && out);
    ++reads;
    if (fault==Fault::Inventory) return 0;
    out->sourceBytes=candidate.sourceBytes+(fault==Fault::Bytes);
    out->crc32=candidate.sourceCrc32+(fault==Fault::Crc);
    out->expectedCrc32=out->crc32+(fault==Fault::Expected);
    out->consumedBytes=out->sourceBytes-(fault==Fault::Consumed);
    out->trailingBytes=(fault==Fault::Trailing);
    out->plan.persistentBytes=(fault==Fault::Plan)?0U:512U;
    return 1;
}
static void EspNativeGameplaySessionCoordinator_reset() {
    assert(oldSession && oldMap);
    ++sessionResets;
    oldSession=false;
    packOpen=false;
}
static void EspMapResidentLifecycle_resetAll() {
    assert(!oldSession && oldMap);
    ++mapResets;
    oldMap=false;
}
static void resetSpawnOwners() {
    assert(!oldMap && oldPose);
    ++spawnResets;
    oldPose=false;
}
static int EspNativeTransitionPresentation_beginLoading(uint32_t id) {
    assert(!oldSession && id==candidate.targetMapId);
    ++begins;
    loading=!deferLoading;
    return loading;
}
static void EspNativeTransitionPresentation_deferFlashUntilCache() {
    assert(loading);
}
static void EspNativeTransitionPresentation_checkpointProgress(unsigned p, const char*) {
    assert(loading && p>progress);
    progress=p;
}
static void EspNativeTransitionPresentation_abortLoading(const char* reason) {
    assert(loading && !strcmp(reason,"BSP_ID"));
    ++aborts;
    loading=false;
}
'''

POST = r'''
int main() {
    // Leaf validation: injected transport/identity faults never touch the
    // resident owners. An already-open PAK is not adopted or closed.
    unsigned leafRefusals=0, early=0, destructive=0;
    EspBspInventory inventory{};
    fixture();
    assert(inventoryForRecord(candidate,&inventory));
    assert(preserved() && opens==1 && reads==1 && closes==1 && !packOpen);
    fixture();
    assert(!inventoryForRecord(candidate,nullptr) && preserved() && !opens);
    ++leafRefusals;
    fixture();
    packOpen=true;
    assert(!inventoryForRecord(candidate,&inventory));
    assert(preserved() && packOpen && !opens && !reads && !closes);
    ++leafRefusals;
    for (Fault f : {Fault::MapId,Fault::MapName,Fault::EmptyName,Fault::Open,
                    Fault::Inventory,Fault::Bytes,Fault::Crc,Fault::Expected,
                    Fault::Consumed,Fault::Trailing,Fault::Plan,Fault::Close}) {
        fixture(f);
        assert(!inventoryForRecord(candidate,&inventory) && preserved());
        assert(packOpen==(f==Fault::Close));
        if (f==Fault::MapId || f==Fault::MapName || f==Fault::EmptyName)
            assert(!opens && !reads && !closes);
        else if (f==Fault::Open)
            assert(opens==1 && !reads && !closes);
        else
            assert(opens==1 && reads==1 && closes==1);
        ++leafRefusals;
    }

    // Actual LOAD prefix: read/map-name failures preserve the old owners.
    for (Fault f : {Fault::Read,Fault::MapName,Fault::EmptyName}) {
        fixture(f);
        assert(!loadNow() && preserved() && !begins && !opens && !aborts);
        ++early;
    }
    // Current bug characterization, not the desired final contract:
    // all these refusals occur AFTER destruction of the resident session.
    for (Fault f : {Fault::Open,Fault::Inventory,Fault::Bytes,Fault::Crc,
                    Fault::Expected,Fault::Consumed,Fault::Trailing,
                    Fault::Plan,Fault::Close}) {
        for (bool deferred : {false,true}) {
            fixture(f);
            deferLoading=deferred;
            assert(!loadNow() && destroyed() && begins==1 && !loading);
            assert(aborts==(deferred?0U:1U));
            assert(progress==(deferred?0U:10U));
            ++destructive;
        }
    }
    for (bool deferred : {false,true}) {
        fixture();
        deferLoading=deferred;
        // true here ONLY means the extracted prefix reached loadFromEmpty.
        assert(loadNow() && destroyed() && !packOpen && begins==1 && !aborts);
        assert(progress==(deferred?0U:30U));
    }
    std::printf("PASS P0f-a characterization leafRefusals=%u earlyPreserved=%u "
                "destructiveWitnesses=%u prefixReached=2 NOT-restored\n",
                leafRefusals,early,destructive);
}
'''

def main():
    start = SOURCE.index("bool loadNow(void) {")
    end = SOURCE.index("    residentStatus = EspMapResidentLifecycle_loadFromEmpty(", start)
    leaf = SOURCE[SOURCE.index("bool inventoryForRecord("):SOURCE.index("void resetSpawnOwners(")]
    prefix = SOURCE[start:end] + "    return true;\n}\n"
    # Compile the real prefix including its local declarations. Unused locals
    # are expected because the suffix is deliberately not executed here.
    with tempfile.TemporaryDirectory(prefix="doom-save-load-p0fa-") as directory:
        root = Path(directory)
        cpp, exe = root / "load_prefix.cpp", root / "load_prefix"
        cpp.write_text(PRE + leaf + prefix + POST, encoding="utf-8")
        subprocess.run(["c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        "-Wno-unused-variable", "-Wno-unused-but-set-variable",
                        "-I" + str(ROOT / "include"), str(cpp), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)


if __name__ == "__main__":
    main()
