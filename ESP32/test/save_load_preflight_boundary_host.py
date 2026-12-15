#!/usr/bin/env python3
"""P0f-b: real LOAD prefix and BSP identity predicate before teardown.

Only the executable prefix up to loadFromEmpty is compiled. Controlled leaves
represent read, PAK transport, presentation and destructive owners; this is
NOT a real map restore or a physical PAK/SD proof. Invert all P0f-a destructive
witnesses and refuse existing PAK leases before opening a new logical lease.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text(encoding="utf-8")
HEADER = (ROOT / "include/esp_native_gameplay_save_ui.h").read_text(encoding="utf-8")
RESULT = HEADER[HEADER.index("typedef enum EspNativeSaveLoadResult_e {"):
                HEADER.index("} EspNativeSaveLoadResult;")+len("} EspNativeSaveLoadResult;")]

PRE = r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "esp_bsp_reader.h"
#include "esp_save_resume.h"

struct NativeSaveCore {
    uint32_t targetMapId, sourceBytes, sourceCrc32;
    uint16_t version;
    uint32_t recordCrc32;
};
struct LoadedSaveRecord { NativeSaveCore core; uint16_t fileBytes; };
struct EspMapResidentSnapshot { uint32_t unused; };
struct EspNativeGameplaySessionConfig { uint32_t unused; };
struct EspMapRuntimeView {};
using EspMapResidentLifecycleStatus = int;
static struct { LoadedSaveRecord loaded; } saveWorkspace;
static EspSaveResumeReceipt resumeReceipt{};
static bool loadRecoveryQueued;
static char kSavePath[48]="/slot01.sav";
static char kBackupPath[52]="/slot01.sav.bak";
static constexpr char kLegacySavePath[]="/legacy.sav";
static constexpr char kLegacyBackupPath[]="/legacy.sav.bak";
static uint8_t activeSlot=1;
static const char* activeReadPath = nullptr;
static const char* kLogPath = "host-checkpoint";
static constexpr char ESP_ASSET_PACK_DEFAULT_PATH[] = "/DoomRPG-ESP32.pak";
static constexpr NativeSaveCore candidate{1U, 1024U, 0x12345678U, 12U, 0x456789abU};
enum class Fault {
    None, Read, MapName, EmptyName, MapId, Open, Inventory,
    Bytes, Crc, Expected, Consumed, Trailing, Plan, Close
};
static Fault fault;
static bool oldSession, oldMap, oldPose, packOpen, loading, deferLoading;
static bool sourceProbe, residentPack;
static unsigned sessionResets, mapResets, spawnResets, opens, closes, reads;
static unsigned begins, aborts, progress;
static void fixture(Fault f = Fault::None) {
    fault=f;resumeReceipt={};loadRecoveryQueued=false;
    oldSession=oldMap=oldPose=true;
    packOpen=loading=deferLoading=sourceProbe=false;
    residentPack=true;
    sessionResets=mapResets=spawnResets=opens=closes=reads=0;
    begins=aborts=progress=0;
    activeReadPath=nullptr;
    activeSlot=1;
    std::strcpy(kSavePath,"/slot01.sav");
    std::strcpy(kBackupPath,"/slot01.sav.bak");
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
    out->fileBytes=5604;
    activeReadPath=kSavePath;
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
static bool EspAssetPack_isSourceProbeActive() { return sourceProbe; }
static bool EspAssetPack_isResident() { return residentPack; }
static bool EspNativeGameplaySession_isActive() { return oldSession; }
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
static bool captureLoadRollback() {return true;}
static void EspNativeGameplaySessionCoordinator_reset() {
    assert(oldSession && oldMap && reads==1 && !packOpen);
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
[[maybe_unused]] static void EspNativeTransitionPresentation_abortLoading(const char* reason) {
    assert(loading && !strcmp(reason,"BSP_ID"));
    ++aborts;
    loading=false;
}
'''

POST = r'''
static void pathIdentity() {
    unsigned preservedPaths=0;
    for(unsigned role=0;role<4;++role) {
        fixture();
        activeReadPath=role==0?kSavePath:role==1?kBackupPath:
            role==2?kLegacySavePath:kLegacyBackupPath;
        const auto selected=freezeSelectedLoadPath();
        assert(selected.slot==1&&static_cast<unsigned>(selected.role)==role);
        const char* expected=role==0?"/slot01.sav":role==1?"/slot01.sav.bak":
            role==2?"/legacy.sav":"/legacy.sav.bak";
        activeSlot=2;
        std::strcpy(kSavePath,"/slot02.sav");
        std::strcpy(kBackupPath,"/slot02.sav.bak");
        activeReadPath=kSavePath;
        assert(selected.slot==1&&!std::strcmp(selected.path,expected));
        ++preservedPaths;
    }
    fixture();assert(!freezeSelectedLoadPath().slot);
    activeReadPath="/unrecognized.sav";assert(!freezeSelectedLoadPath().slot);
    activeSlot=2;activeReadPath=kLegacySavePath;assert(!freezeSelectedLoadPath().slot);
    activeSlot=0;activeReadPath=kSavePath;assert(!freezeSelectedLoadPath().slot);
    std::printf("PASS P0f-c frozen-paths=%u refused=4\n",preservedPaths);
}
int main() {
    pathIdentity();
    // Leaf validation: injected transport/identity faults never touch the
    // resident owners. An already-open PAK is not adopted or closed.
    unsigned leafRefusals=0, early=0, preservedRefusals=0, leaseRefusals=0;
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

    // Actual LOAD prefix: read/map-ID/name failures preserve the old owners.
    for (Fault f : {Fault::Read,Fault::MapId,Fault::MapName,Fault::EmptyName}) {
        fixture(f);
        assert(loadNow()==ESP_NATIVE_SAVE_LOAD_REJECTED && preserved() &&
               !begins && !opens && !aborts);
        ++early;
    }
    // Invert every P0f-a destructive witness, independent of presentation.
    // Synthetic close failure leaves the modeled pack open; the production
    // resident close is a logical flag clear, tested separately.
    for (Fault f : {Fault::Open,Fault::Inventory,Fault::Bytes,Fault::Crc,
                    Fault::Expected,Fault::Consumed,Fault::Trailing,
                    Fault::Plan,Fault::Close}) {
        for (bool deferred : {false,true}) {
            fixture(f);
            deferLoading=deferred;
            assert(loadNow()==ESP_NATIVE_SAVE_LOAD_REJECTED && preserved());
            assert(!begins && !loading && !aborts && !progress);
            assert(packOpen==(f==Fault::Close));
            ++preservedRefusals;
        }
    }
    for (unsigned busy=0;busy<3;++busy) {
        fixture();
        packOpen=busy==0;sourceProbe=busy==1;residentPack=busy!=2;
        assert(loadNow()==ESP_NATIVE_SAVE_LOAD_REJECTED && preserved());
        assert(!begins && !opens && !closes && !reads && !aborts);
        assert(packOpen==(busy==0) && sourceProbe==(busy==1));
        ++leaseRefusals;
    }
    for (bool deferred : {false,true}) {
        fixture();
        deferLoading=deferred;
        // Pending here ONLY means the extracted prefix reached loadFromEmpty.
        assert(loadNow()==ESP_NATIVE_SAVE_LOAD_RESUME_PENDING && destroyed());
        assert(!packOpen && begins==1 && !aborts && opens==1 && closes==1);
        assert(progress==(deferred?0U:30U));
    }
    std::printf("PASS P0f-b leafRefusals=%u earlyPreserved=%u "
                "inverted=%u leaseRefusals=%u prefixReached=2 NOT-restored\n",
                leafRefusals,early,preservedRefusals,leaseRefusals);
}
'''

def main():
    start = SOURCE.index("EspNativeSaveLoadResult loadNow(void) {")
    end = SOURCE.index("    residentStatus = EspMapResidentLifecycle_loadFromEmpty(", start)
    leaf = SOURCE[SOURCE.index("bool inventoryForRecord("):SOURCE.index("void resetSpawnOwners(")]
    path_identity = SOURCE[SOURCE.index("enum class LoadPathRole"):start]
    prefix = SOURCE[start:end] + "    return ESP_NATIVE_SAVE_LOAD_RESUME_PENDING;\n}\n"
    # Compile the real prefix including its local declarations. Unused locals
    # are expected because the suffix is deliberately not executed here.
    with tempfile.TemporaryDirectory(prefix="doom-save-load-p0fa-") as directory:
        root = Path(directory)
        cpp, exe = root / "load_prefix.cpp", root / "load_prefix"
        cpp.write_text(RESULT + "\n" + PRE + leaf + path_identity + prefix + POST, encoding="utf-8")
        subprocess.run(["c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        "-Wno-unused-variable", "-Wno-unused-but-set-variable",
                        "-I" + str(ROOT / "include"), str(cpp), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)


if __name__ == "__main__":
    main()
