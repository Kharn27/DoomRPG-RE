#!/usr/bin/env python3
"""P0f-b: actual resident PAK logical lease path used by LOAD preflight.

Compile the real resident fast path and close/pin predicates plus the actual
SAVE inventory leaf. The BSP reader and hardware IO are controlled leaves.
The slow open path deliberately stops at resetPhysicalState: this test is
about preserving an existing valid resident owner, not cold PAK startup.
"""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PACK = (ROOT / "src/esp_asset_pack.cpp").read_text()
SAVE = (ROOT / "src/esp_native_gameplay_save.cpp").read_text()

def body(source, signature):
    start = source.index(signature)
    begin = source.index("{", start)
    depth = 0
    for i in range(begin, len(source)):
        depth += (source[i] == "{") - (source[i] == "}")
        if depth == 0:
            return source[start:i+1] + "\n"
    raise AssertionError(signature)

PRE = r'''
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "esp_bsp_reader.h"
#define ARDUINO_ARCH_ESP32 1
static constexpr char ESP_ASSET_PACK_DEFAULT_PATH[]="/DoomRPG-ESP32.pak";
static constexpr unsigned kHeaderBytes=24;
static bool residentEnabled,physicalReady,physicalIsDefault,physicalUsesMapFlash;
static bool openReady,sourceProbeReady;
static uint32_t pdmPinnedEpoch,verifiedFlashEpoch;
static int cacheOwner;
static int* residentCache;
static struct {unsigned logicalOpens,residentReuses;} residentStats;
static struct {bool active;void* partition;struct {bool verified;} stats;} mapFlash;
static unsigned physicalResets,slowOpens,inventoryCalls;
static unsigned fault;
static void resetPhysicalState() {
    ++physicalResets;
    physicalReady=physicalIsDefault=physicalUsesMapFlash=openReady=false;
}
'''

POST = r'''
struct NativeSaveCore {uint32_t targetMapId,sourceBytes,sourceCrc32;};
static constexpr NativeSaveCore record{1U,1024U,0x12345678U};
static bool EspNativeGameplaySession_isActive(){return true;}
static bool EspMapCatalog_isValidId(uint32_t id){return id==record.targetMapId;}
static const char* EspMapCatalog_nameForId(uint32_t id){
    return id==record.targetMapId ? "/intro.bsp" : nullptr;
}
int EspBspReader_inventoryPackEntry(const char* name,EspBspInventory* out) {
    assert(openReady && !strcmp(name,"/intro.bsp") && residentCache==&cacheOwner);
    assert(!sourceProbeReady);
    assert(bool(EspAssetPack_musicSdSafe())==physicalUsesMapFlash);
    if(pdmPinnedEpoch)assert(EspAssetPack_pdmPinValid(pdmPinnedEpoch));
    ++inventoryCalls;
    if(fault==1)return 0;
    out->sourceBytes=out->consumedBytes=record.sourceBytes;
    out->crc32=out->expectedCrc32=record.sourceCrc32+(fault==2);
    out->plan.persistentBytes=512;
    return 1;
}
'''
CHECK = r'''
static void fixture(unsigned mode) {
    residentEnabled=physicalReady=physicalIsDefault=true;
    openReady=sourceProbeReady=false;
    physicalUsesMapFlash=mode!=0;
    residentCache=&cacheOwner;
    mapFlash={mode!=0,mode!=0?static_cast<void*>(&cacheOwner):nullptr,{mode!=0}};
    verifiedFlashEpoch=mode!=0?17U:0U;
    pdmPinnedEpoch=mode==2?17U:0U;
    residentStats={0,0};
    physicalResets=slowOpens=inventoryCalls=fault=0;
}
static void preserved(unsigned mode) {
    assert(EspAssetPack_isResident() && residentCache==&cacheOwner);
    assert(physicalUsesMapFlash==(mode!=0) && mapFlash.active==(mode!=0));
    assert(pdmPinnedEpoch==(mode==2?17U:0U));
    assert(verifiedFlashEpoch==(mode!=0?17U:0U));
    assert(!physicalResets && !slowOpens);
}
int main() {
    EspBspInventory out{};
    unsigned settled=0,refused=0;
    for(unsigned mode=0;mode<3;++mode) {
        for(unsigned failure=0;failure<3;++failure) {
            fixture(mode);fault=failure;
            assert(inventoryForRecord(record,&out)==(failure==0));
            preserved(mode);
            assert(!openReady && !sourceProbeReady && EspAssetPack_musicSdSafe());
            assert(residentStats.logicalOpens==1 && residentStats.residentReuses==1);
            assert(inventoryCalls==1);
            if(mode==2)assert(EspAssetPack_pdmPinValid(17));
            ++settled;
        }
    }
    for(unsigned mode=0;mode<3;++mode) {
        for(unsigned busy=0;busy<2;++busy) {
            fixture(mode);openReady=busy==0;sourceProbeReady=busy==1;
            assert(!inventoryForRecord(record,&out));
            preserved(mode);
            assert(openReady==(busy==0) && sourceProbeReady==(busy==1));
            assert(!residentStats.logicalOpens && !residentStats.residentReuses && !inventoryCalls);
            ++refused;
        }
    }
    fixture(0);residentCache=nullptr;
    assert(!inventoryForRecord(record,&out) && !openReady && !physicalResets &&
           !slowOpens && !residentStats.logicalOpens && !inventoryCalls);
    ++refused;
    fixture(2);verifiedFlashEpoch=18;
    assert(!inventoryForRecord(record,&out) && !openReady && !physicalResets &&
           !slowOpens && !residentStats.logicalOpens && !inventoryCalls);
    assert(pdmPinnedEpoch==17 && verifiedFlashEpoch==18 && residentCache==&cacheOwner);
    ++refused;
    fixture(2);mapFlash.active=false;
    assert(!inventoryForRecord(record,&out) && !openReady && !physicalResets &&
           !slowOpens && !residentStats.logicalOpens && !inventoryCalls);
    assert(pdmPinnedEpoch==17 && residentCache==&cacheOwner);
    ++refused;
    std::printf("PASS P0f-b resident PAK settled=%u refused=%u physicalResets=0 slowOpens=0\n",
                settled,refused);
}
'''
def main():
    start = PACK.index("int EspAssetPack_open(const char* path)")
    end = PACK.index("    resetPhysicalState();", start)
    # Exact resident admission, including production PDM pin guard.
    fast = PACK[start:end] + "    ++slowOpens; return 0;\n}\n"
    leaves = "".join(body(PACK, name) for name in (
        "bool isDefaultPath(", "void EspAssetPack_close(", "int EspAssetPack_isOpen(",
        "int EspAssetPack_isResident(", "int EspAssetPack_isSourceProbeActive(",
        "int EspAssetPack_musicSdSafe(", "bool EspAssetPack_pdmPinValid("))
    leaf = body(SAVE, "bool inventoryForRecord(")
    # Scope: pointer/lease/epoch retention, not exact cache contents or timing.
    with tempfile.TemporaryDirectory(prefix="doom-save-load-pack-") as directory:
        root=Path(directory)
        cpp,exe=root/"pack.cpp",root/"pack"
        cpp.write_text(PRE+leaves+fast+POST+leaf+CHECK)
        subprocess.run(["c++","-std=c++17","-Wall","-Wextra","-Werror",
                        "-Wno-unused-variable","-I"+str(ROOT/"include"),
                        str(cpp),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)

if __name__=="__main__":
    main()
