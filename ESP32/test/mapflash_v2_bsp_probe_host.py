#!/usr/bin/env python3
"""P3: exercise actual exact-entry BSP probe and payload routing against fake storage."""
from pathlib import Path
import os
import shlex
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = (root / "ESP32/src/esp_asset_pack.cpp").read_text()

def body(sig):
    start = src.index(sig)
    brace = src.index("{", start)
    depth = 0
    for i in range(brace, len(src)):
        if src[i] == "{":
            depth += 1
        elif src[i] == "}":
            depth -= 1
            if depth == 0:
                return src[start:i+1]
    raise AssertionError(sig)

core = body("int readRangeCore(")
assert "if (!readSourceProbePayload(absoluteOffset, destination, length)) return 0;" in core
assert "cacheableSmall = !sourceProbeExact" in core and "cacheableLarge = !sourceProbeExact" in core
assert "sourceProbeHash && !sourceProbeExact" in core

layout = src[src.index("struct MapFlashHeader {"):src.index("File packFile;")]
constants = src[src.index("constexpr uint32_t kMapFlashMagic"):src.index("constexpr uint32_t kMapFlashEraseChunkBytes")]
harness = r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include "esp_asset_pack.h"
constexpr uint32_t ESP_MAP_CATALOG_COUNT=13, ESP_MAP_CATALOG_FIRST_ID=1, ESP_MAP_CATALOG_LAST_ID=13;
constexpr size_t kHeaderBytes=24, kEntryBytes=20;
constexpr uint32_t kVersion=2;
constexpr uint8_t kMagic[8]={'D','R','P','G','E','S','P','2'};
struct esp_partition_t { uint32_t size; };
""" + constants + layout + r"""
static esp_partition_t part{65536};
static uint8_t sd[8192], flash[65536];
static size_t sdSize=128, sdDataOffset=44;
static unsigned sdIndexReads=0, failIndexRead=0, sdOpens=0, sdCloses=0;
static int64_t esp_timer_get_time(){return 100;}
static uint32_t sdPayloadReads=0, flashPayloadReads=0, verifiedFlashEpoch=1;
static bool flashReadFails=false, openReady=false, residentEnabled=true, physicalUsesMapFlash=true;
constexpr int FILE_READ=0;
struct File {
    bool live=false;
    size_t pos=0;
    explicit operator bool() const {return live;}
    void close(){if(live)++sdCloses;live=false;}
    size_t size(){return sdSize;}
    bool seek(size_t at){pos=at;return live && at<=sdSize;}
    size_t read(uint8_t* dst,size_t len){
        if(!live || pos>sdSize || len>sdSize-pos) return 0;
        if(pos>=sdDataOffset) ++sdPayloadReads;
        else if(pos>=24){++sdIndexReads;if(sdIndexReads==failIndexRead)return len-1;}
        memcpy(dst,sd+pos,len);pos+=len;return len;
    }
};
struct SDType { File open(const char*,int){++sdOpens;File f;f.live=true;return f;} } SD;
static File sourceProbeFile;
static EspAssetPackEntry sourceProbeEntry{};
static bool sourceProbeReady=false;
static uint32_t sourceProbeFlashEpoch=0;
static uint8_t sourceProbeReadLogged=0;
static MapFlashState mapFlash{};
static void suspendFontSdBeforePackOpen(){}
static const char* names[13]={"m1","/level01.bsp","m3","m4","m5","m6","m7","m8","m9","m10","m11","m12","m13"};
static bool EspMapCatalog_isValidId(uint8_t id){return id>=1 && id<=13;}
static const char* EspMapCatalog_nameForId(uint8_t id){return EspMapCatalog_isValidId(id)?names[id-1]:nullptr;}
uint32_t EspAssetPack_nameHash(const char* name){if(!name||!*name)return 0;for(unsigned i=0;i<13;++i)if(i!=1&&!strcmp(name,names[i]))return 0x9000U+i;return 0x1234U;}
static bool EspMapCatalog_idForName(const char* name,uint8_t* id){*id=2;return !strcmp(name,"/level01.bsp");}
int EspAssetPack_isMapFlashActive(){return mapFlash.active;}
int EspAssetPack_isResident(){return residentEnabled;}
static bool mapFlashRead(uint32_t off,void* dst,size_t len,bool runtime){
    assert(!runtime); // bypass L1 and gameplay counters
    if(flashReadFails || !mapFlash.active || off>part.size || len>part.size-off)return false;
    if(off>=8192) ++flashPayloadReads;
    memcpy(dst,flash+off,len);return true;
}
""" + "\n".join(body(x) for x in (
    "uint32_t readLe32(", "uint32_t fnv1aUpdate(", "uint32_t alignSector(",
    "void clearSourceProbe(", "void decodeEntry(", "bool mapFlashHeaderLooksValid(",
    "bool mapFlashBuildSourcePlan(",
    "bool mapFlashTranslate(", "bool readSourceProbePayload(",
    "int EspAssetPack_sourceProbeBegin(", "void EspAssetPack_sourceProbeEnd(",
    "int EspAssetPack_isSourceProbeActive(", "int EspAssetPack_musicSdSafe("
)) + r"""
static void put(uint8_t* p,uint32_t v){for(int i=0;i<4;++i)p[i]=(uint8_t)(v>>(8*i));}
static void setup(){
    clearSourceProbe();openReady=false;flashReadFails=false;physicalUsesMapFlash=true;
    sdOpens=sdCloses=0;
    verifiedFlashEpoch=1;sdPayloadReads=flashPayloadReads=0;
    sdSize=128;sdDataOffset=44;sdIndexReads=failIndexRead=0;
    memset(sd,0,sizeof(sd));memset(flash,0,sizeof(flash));
    memcpy(sd,kMagic,8);put(sd+8,2);put(sd+12,1);put(sd+16,24);put(sd+20,44);
    put(sd+24,0x1234);put(sd+28,44);put(sd+32,84);put(sd+36,0xabcdef);put(sd+40,0);
    for(size_t i=44;i<sdSize;++i) sd[i]=(uint8_t)i;
    memcpy(flash+4096,sd+24,20);memcpy(flash+8192,sd+44,84);
    mapFlash={};mapFlash.partition=&part;mapFlash.active=1;mapFlash.stats.verified=1;
    auto& h=mapFlash.header;
    h.magic=kMapFlashMagic;h.version=kMapFlashVersion;h.headerBytes=sizeof(h);
    h.committed=kMapFlashCommitted;h.sourcePackBytes=128;h.sourceIndexOffset=24;
    h.sourceDataOffset=44;h.entryCount=1;h.indexFlashOffset=4096;h.indexBytes=20;
    h.payloadFlashOffset=8192;h.stagedBytes=84;h.indexFNV1a=fnv1aUpdate(2166136261U,sd+24,20);
}
static void setupBatch(){
    setup();sdDataOffset=24+241*20;sdSize=sdDataOffset+241;
    put(sd+12,241);put(sd+20,(uint32_t)sdDataOffset);
    for(unsigned i=0;i<241;++i){
        uint8_t* p=sd+24+i*20;
        put(p,i<125?i+1:(i==125?0x1234U:0x2000U+i));
        put(p+4,(uint32_t)sdDataOffset+i);put(p+8,1);put(p+12,0xabcdef);put(p+16,0);
    }
    memcpy(flash+4096,sd+24,241*20);
    memcpy(flash+12288,sd+sdDataOffset,241);
    auto& h=mapFlash.header;
    h.sourcePackBytes=(uint32_t)sdSize;h.sourceDataOffset=(uint32_t)sdDataOffset;
    h.entryCount=241;h.indexBytes=4820;h.payloadFlashOffset=12288;h.stagedBytes=241;
    h.indexFNV1a=fnv1aUpdate(2166136261U,sd+24,4820);
}
static void testBatch(){
    MapFlashPlan plan{};const char* reason=nullptr;
    setupBatch();assert(mapFlashBuildSourcePlan(2,&part,&plan,&reason));
    assert(sdIndexReads==10 && sdPayloadReads==0 && plan.indexFNV1a==mapFlash.header.indexFNV1a);
    assert(plan.bspSourceOffset[1]==sdDataOffset+125 && plan.bspBytes[1]==1 && plan.allBspBytes==1 && plan.commonBytes==240);
    setupBatch();assert(EspAssetPack_sourceProbeBegin("/level01.bsp"));
    assert(sdIndexReads==10 && sdPayloadReads==0 && sourceProbeFlashEpoch==1);
    assert(!sourceProbeFile && EspAssetPack_isSourceProbeActive() && sdOpens==1 && sdCloses==1);
    uint8_t v=0;assert(readSourceProbePayload((uint32_t)sdDataOffset+125,&v,1) && sdPayloadReads==0);
    EspAssetPack_sourceProbeEnd();
    for(unsigned i=1;i<=10;++i){
        setupBatch();failIndexRead=i;assert(!mapFlashBuildSourcePlan(2,&part,&plan,&reason));
        assert(!strcmp(reason,"source-index-read") && sdIndexReads==i && sdPayloadReads==0);
        setupBatch();failIndexRead=i;assert(!EspAssetPack_sourceProbeBegin("/level01.bsp"));
        assert(!sourceProbeFile && !EspAssetPack_isSourceProbeActive() && sdIndexReads==i && sdPayloadReads==0);
    }
    setupBatch();put(sd+24+25*20,25);
    assert(!mapFlashBuildSourcePlan(2,&part,&plan,&reason) && !strcmp(reason,"source-index-entry"));
    setupBatch();put(sd+24+25*20,25);
    assert(!EspAssetPack_sourceProbeBegin("/level01.bsp") && !sourceProbeFile);
    setupBatch();put(sd+24+240*20+8,UINT32_MAX);
    assert(!mapFlashBuildSourcePlan(2,&part,&plan,&reason) && !strcmp(reason,"source-index-entry"));
    setupBatch();put(sd+24+240*20+8,UINT32_MAX);
    assert(!EspAssetPack_sourceProbeBegin("/level01.bsp") && !sourceProbeFile);
    puts("PASS MAPFLASH P6c authoritative SD plan and probe: 241 -> 10 reads, exact FNV, target past five windows, all short reads rejected, cross-window order and tail bounds");
}
int main(){
    testBatch();
    uint8_t dst[32]{};
    setup();assert(EspAssetPack_sourceProbeBegin("/level01.bsp"));
    assert(EspAssetPack_isSourceProbeActive() && sourceProbeFlashEpoch==1);
    assert(!sourceProbeFile && sdOpens==1 && sdCloses==1);
    assert(!EspAssetPack_sourceProbeBegin("/level01.bsp") && sdOpens==1);
    openReady=true;assert(!EspAssetPack_musicSdSafe());openReady=false;
    assert(EspAssetPack_musicSdSafe());
    assert(readSourceProbePayload(44,dst,32) && !memcmp(dst,sd+44,32));
    assert(sdPayloadReads==0 && flashPayloadReads==1);
    flashReadFails=true;assert(!readSourceProbePayload(44,dst,32) && sdPayloadReads==0);
    flashReadFails=false;++verifiedFlashEpoch;
    assert(!readSourceProbePayload(44,dst,32) && sdPayloadReads==0);
    assert(EspAssetPack_isSourceProbeActive() && !sourceProbeFile && sdOpens==1 && sdCloses==1);
    EspAssetPack_sourceProbeEnd();assert(!sourceProbeFlashEpoch && !EspAssetPack_isSourceProbeActive());
    EspAssetPack_sourceProbeEnd();assert(sdCloses==1);
    openReady=true;assert(EspAssetPack_musicSdSafe());openReady=false;
    setup();mapFlash.active=0;assert(EspAssetPack_sourceProbeBegin("/level01.bsp"));
    assert(sourceProbeFile && EspAssetPack_isSourceProbeActive() && sdOpens==1 && sdCloses==0);
    assert(!sourceProbeFlashEpoch && readSourceProbePayload(44,dst,32) && sdPayloadReads==1);
    EspAssetPack_sourceProbeEnd();assert(!sourceProbeFile && !EspAssetPack_isSourceProbeActive() && sdCloses==1);
    setup();sd[36]^=1;assert(EspAssetPack_sourceProbeBegin("/level01.bsp"));
    assert(sourceProbeFile && sdCloses==0 && !sourceProbeFlashEpoch && readSourceProbePayload(44,dst,32) && sdPayloadReads==1);
    setup();flash[4096]^=1;assert(!EspAssetPack_sourceProbeBegin("/level01.bsp"));
    assert(!EspAssetPack_isSourceProbeActive() && sdPayloadReads==0);
    setup();flashReadFails=true;assert(!EspAssetPack_sourceProbeBegin("/level01.bsp"));
    setup();assert(EspAssetPack_sourceProbeBegin("/not-bsp.bin"));
    assert(!sourceProbeFlashEpoch && readSourceProbePayload(44,dst,32) && sdPayloadReads==1);
    setup();openReady=true;assert(!EspAssetPack_sourceProbeBegin("/level01.bsp"));
    puts("PASS MAPFLASH P7c physical SD closure, logical lease, duplicate begin, idempotent end, preserved audio gate, epoch invalidation and no fallback");
}
"""
with tempfile.TemporaryDirectory(prefix="mapflash-p3-") as tmp:
    path = Path(tmp) / "test.cpp"
    exe = Path(tmp) / "test"
    path.write_text(harness)
    subprocess.run(shlex.split(os.environ.get("CXX","c++")) +
                   ["-std=c++11","-O2","-Wall","-Wextra","-Werror",
                    "-I",str(root/"ESP32/include"),str(path),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
