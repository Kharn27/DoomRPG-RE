#!/usr/bin/env python3
"""Exact RES60 P65b reader/runtime fixture extracted from #364."""
from pathlib import Path
import struct
import subprocess
import tempfile
import zlib
ROOT = Path(__file__).resolve().parents[2]
cc=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-I",str(ROOT/"ESP32/include")]
# P65b: compile the real reader AND compact runtime owner with zero-string
# BSPs of the same record counts as Items/Endgame (synthetic payloads).
# Nonempty/empty-string records remain distinct from a zero-count table.
def runtime_fixture(nodes, lines, sprites, strings):
    b=bytearray(33)
    b[:7]=b"Fixture"
    b[22]=145
    b[23]=112
    b[27]=1
    b[30]=64
    for count,stride in ((nodes,10),(lines,10),(sprites,5),(0,4),(0,9)):
        b+=struct.pack("<H",count)+bytes(count*stride)
    b+=struct.pack("<H",len(strings))
    for payload in strings:
        b+=struct.pack("<H",len(payload))+payload
    b+=bytes(256)+bytes(i%12 for i in range(2048))
    return b

runtime_fixtures=[runtime_fixture(1,4,179,[]),
                  runtime_fixture(17,28,49,[]),
                  runtime_fixture(1,4,1,[b"",b"abc"])]
runtime_harness=r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_asset_pack.h"
#include "esp_bsp_reader.h"
#include "esp_map_runtime.h"
#include "esp_heap_caps.h"
#include "runtime_fixture.h"
static unsigned opened, opens, allocs, live, reads, failRead, which;
static const uint8_t* const src[]={fixture0,fixture1,fixture2};
static const size_t sizes[]={sizeof(fixture0),sizeof(fixture1),sizeof(fixture2)};
static const uint32_t crcs[]={CRC0,CRC1,CRC2};
void* heap_caps_malloc(size_t size,uint32_t caps){
    assert(caps==MALLOC_CAP_8BIT&&!live);
    void* p=malloc(size);
    assert(p);++allocs;++live;return p;
}
void heap_caps_free(void* p){assert(p&&live==1);--live;free(p);}
int EspAssetPack_isOpen(void){return opened;}
int EspAssetPack_open(const char* p){
    assert(!opened&&!strcmp(p,ESP_ASSET_PACK_DEFAULT_PATH));
    ++opens;opened=1;return 1;
}
void EspAssetPack_close(void){assert(opened);opened=0;}
int EspAssetPack_findEntry(const char* name,EspAssetPackEntry* e){
    assert(opened&&!strcmp(name,"/fixture.bsp"));
    memset(e,0,sizeof(*e));e->size=sizes[which];e->crc32=crcs[which];return 1;
}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t off,void* dest,size_t n){
    assert(opened&&off<=e->size&&n<=e->size-off);
    if(++reads==failRead)return 0;
    memcpy(dest,src[which]+off,n);return 1;
}
static void rejectPlan(EspBspInventory* inv){
    unsigned beforeOpen=opens,beforeAlloc=allocs;
    assert(!EspMapRuntime_loadPackEntry("/fixture.bsp",inv));
    assert(!opened&&!live&&!EspMapRuntime_isLoaded());
    assert(opens==beforeOpen&&allocs==beforeAlloc);
}
int main(void){
    for(which=0;which<3;++which){
        EspBspInventory inv,bad;
        uint16_t off=0xffffU;
        assert(EspBspReader_inventoryPackEntry("/fixture.bsp",&inv));
        assert(inv.crc32==crcs[which]&&!opened);
        assert(inv.strings==(which<2?0U:2U));
        assert(inv.plan.persistentBytes==(which==0?3345U:which==1?3095U:2459U));
        assert(EspMapRuntime_loadPackEntry("/fixture.bsp",&inv));
        const EspMapRuntimeView* v=EspMapRuntime_view();
        assert(v&&live==1&&!opened&&v->arenaBytes==inv.plan.persistentBytes);
        assert(v->stringCount==inv.strings&&v->stringOffsetsBytes==inv.plan.stringOffsetsBytes);
        assert(!memcmp(v->blockMap,src[which]+inv.sections.blockMapOffset,256));
        assert(!memcmp(v->planeMap,src[which]+inv.sections.planeTexturesOffset,2048));
        if(which<2){
            assert(v->stringOffsetsLE==v->blockMap);
            assert(!EspMapRuntime_getStringSourceOffset(0,&off)&&off==0xffffU);
        }else{
            assert(EspMapRuntime_getStringSourceOffset(0,&off)&&off==inv.sections.stringsOffset+2U);
            assert(EspMapRuntime_getStringSourceOffset(1,&off)&&off==inv.sections.stringsOffset+4U);
            assert(!EspMapRuntime_getStringSourceOffset(2,&off));
        }
        uint32_t fnv=v->arenaFNV1a;
        EspMapRuntime_reset();assert(!live&&!EspMapRuntime_isLoaded());
        assert(EspMapRuntime_loadPackEntry("/fixture.bsp",&inv));
        assert(EspMapRuntime_view()->arenaFNV1a==fnv);
        EspMapRuntime_reset();
        bad=inv;bad.stringDataBytes++;rejectPlan(&bad);
        if(which<2){
            bad=inv;bad.sections.blockMapOffset++;bad.sections.planeTexturesOffset++;
            bad.sections.endOffset++;bad.sourceBytes++;rejectPlan(&bad);
        }else{
            bad=inv;bad.strings=0;bad.plan.stringOffsetsBytes=0;
            bad.plan.persistentBytes-=4;bad.stringDataBytes=0;rejectPlan(&bad);
        }
        bad=inv;bad.sections.stringsOffset=bad.sections.blockMapOffset+1U;rejectPlan(&bad);
        reads=0;failRead=1;
        assert(!EspMapRuntime_loadPackEntry("/fixture.bsp",&inv));
        assert(!opened&&!live&&!EspMapRuntime_isLoaded());
        failRead=0;
    }
    puts("RES60-P65b actual reader/runtime empty string table PASS");
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p65b-") as folder:
    d=Path(folder)
    (d/"esp_heap_caps.h").write_text("#pragma once\n#include <stddef.h>\n#include <stdint.h>\n#define MALLOC_CAP_8BIT 4U\nvoid* heap_caps_malloc(size_t,uint32_t);\nvoid heap_caps_free(void*);\n")
    (d/"runtime_fixture.h").write_text("\n".join(
        "static const uint8_t fixture%d[]={%s};\n#define CRC%d %dU" %
        (i,",".join(map(str,b)),i,zlib.crc32(b)) for i,b in enumerate(runtime_fixtures)))
    src=d/"runtime_test.c";src.write_text(runtime_harness)
    exe=d/"runtime_test"
    subprocess.run(cc+["-I",str(d),str(ROOT/"ESP32/src/esp_bsp_reader.c"),
                       str(ROOT/"ESP32/src/esp_map_runtime.c"),str(src),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
