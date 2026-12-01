#!/usr/bin/env python3
"""P6b: real production flash-open index scanner, exact bounded I/O and faults."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = (root / "ESP32/src/esp_asset_pack.cpp").read_text()
def body(sig):
    start = src.index(sig)
    depth = 0
    for i in range(src.index("{", start), len(src)):
        if src[i] == "{": depth += 1
        elif src[i] == "}":
            depth -= 1
            if depth == 0: return src[start:i+1]
    raise AssertionError(sig)

op = body("int EspAssetPack_open(")
assert op.index("if (!mapFlashValidateOpenIndex())") < op.index("physicalReady = true;")
assert "mapFlash.bootProofEligible = 0U;\n            resetPhysicalState();\n            return 0;" in op
assert op.index("if (!mapFlashValidateOpenIndex())") < op.index("SD.open(")
assert "readEntryAt(" not in body("bool mapFlashValidateOpenIndex(")
assert op.index("if (!validateSdOpenIndex(") < op.index("mapFlashTryBootVerified(plan)")
assert "resetPhysicalState();" in op[op.index("if (!validateSdOpenIndex("):op.index("mapFlashTryBootVerified(plan)")]

code = r"""
#include <cassert>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include "esp_asset_pack.h"
constexpr size_t kEntryBytes=20;
static uint32_t entryCount,packSize,dataOffset;
static bool residentEnabled=true;
static struct {struct {uint32_t indexFlashOffset,indexFNV1a;} header;} mapFlash;
static uint8_t indexData[4096*20];
static uint32_t calls,readBytes,failAt;
static int64_t esp_timer_get_time(){return 100;}
static bool mapFlashRead(uint32_t off,void* dst,size_t len,bool counted){
    assert(counted && off==4096+readBytes && len>0 && len<=500 && len%20==0);
    assert(readBytes+len<=entryCount*20);
    ++calls;
    if(calls==failAt)return false;
    memcpy(dst,indexData+readBytes,len);
    readBytes+=(uint32_t)len;
    return true;
}
static bool readSdExact(void* dst,size_t len){
    return mapFlashRead(4096+readBytes,dst,len,true);
}
""" + "\n".join(body(x) for x in ("uint32_t readLe32(", "uint32_t fnv1aUpdate(", "void decodeEntry(", "bool validateEntry(", "bool mapFlashValidateOpenIndex(", "bool validateSdOpenIndex(")) + r"""
static void put(unsigned off,uint32_t val){for(unsigned i=0;i<4;++i)indexData[off+i]=(uint8_t)(val>>(8*i));}
static void seal(){mapFlash.header.indexFNV1a=fnv1aUpdate(2166136261U,indexData,entryCount*20);}
static void setup(unsigned n){
    entryCount=n;dataOffset=24+n*20;packSize=dataOffset+1024;
    memset(indexData,0,sizeof(indexData));
    for(unsigned i=0;i<n;++i){
        put(i*20,i+1);put(i*20+4,dataOffset);put(i*20+8,1);
    }
    mapFlash.header.indexFlashOffset=4096;seal();
    calls=readBytes=failAt=0;
}
int main(){
    const unsigned counts[]={1,24,25,26,50,241,4096};
    for(unsigned n:counts){
        setup(n);assert(mapFlashValidateOpenIndex());
        assert(calls==(n+24)/25 && readBytes==n*20);
    }
    for(unsigned n=1;n<=10;++n){
        setup(241);failAt=n;assert(!mapFlashValidateOpenIndex());assert(calls==n);
    }
    setup(241);put(25*20,25);seal(); // duplicate across batch boundary
    assert(!mapFlashValidateOpenIndex() && calls==2);
    setup(241);put(25*20,24);seal(); // descending across boundary
    assert(!mapFlashValidateOpenIndex() && calls==2);
    setup(241);put(0,0);seal();assert(!mapFlashValidateOpenIndex());
    setup(241);put(240*20+4,dataOffset-1);seal();assert(!mapFlashValidateOpenIndex());
    setup(241);put(240*20+8,UINT32_MAX);seal();assert(!mapFlashValidateOpenIndex());
    setup(241);put(240*20+12,99); // structurally valid corruption, stale index FNV
    assert(!mapFlashValidateOpenIndex() && calls==10);
    for(unsigned n:counts){
        setup(n);uint32_t hash=0;
        assert(validateSdOpenIndex(true,&hash));
        assert(calls==(n+24)/25 && readBytes==n*20 && hash==mapFlash.header.indexFNV1a);
        setup(n);hash=123;assert(validateSdOpenIndex(false,&hash));
        assert(calls==(n+24)/25 && readBytes==n*20 && hash==0);
    }
    for(unsigned n=1;n<=10;++n){
        setup(241);failAt=n;uint32_t hash=123;
        assert(!validateSdOpenIndex(true,&hash) && calls==n && hash==123);
    }
    uint32_t hash=0;
    setup(241);put(25*20,25);assert(!validateSdOpenIndex(false,&hash) && calls==2);
    setup(241);put(25*20,24);assert(!validateSdOpenIndex(true,&hash) && calls==2);
    setup(241);put(0,0);assert(!validateSdOpenIndex(true,&hash));
    setup(241);put(240*20+4,dataOffset-1);assert(!validateSdOpenIndex(true,&hash));
    setup(241);put(240*20+8,UINT32_MAX);assert(!validateSdOpenIndex(false,&hash));
    puts("PASS MAPFLASH P7a ordinary SD index: exact batching, optional boot FNV, tail, all short reads, order, bounds");
    puts("PASS MAPFLASH P6b full index validation: 241 -> 10 reads, tail, max entries, all read faults, cross-batch order, bounds, FNV");
}
"""
with tempfile.TemporaryDirectory(prefix="mapflash-p6b-") as tmp:
    p=Path(tmp)/"test.cpp";p.write_text(code)
    exe=Path(tmp)/"test"
    subprocess.run(["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror","-I",str(root/"ESP32/include"),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
