#!/usr/bin/env python3
"""RES60-P12: compile the real compact inventory snapshot C owner with mocks.

The new cache may skip only the full BSP inventory scan on warm turns. Every
turn still goes through EspMapRuntime_loadPackEntry (native PAK CRC/size check,
compact arena rebuilt) and must verify the rebuilt arena's FNV before raster.
"""
from pathlib import Path
import configparser
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
INI = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=(";",))
assert INI.read(ROOT/"ESP32/platformio.ini")
assert "-D DOOMRPG_RES60_P12_INVENTORY_CACHE=1" in INI["env:esp32-cyd-res60"]["build_flags"]
assert INI["env:esp32-cyd-res60-inverted"]["extends"]=="env:esp32-cyd-res60"
for env in ("env:esp32-cyd","env:esp-cyd-inverted","env:esp32-cyd-bringup",
            "env:esp32-cyd-trace"):
    assert "DOOMRPG_RES60_P12_INVENTORY_CACHE" not in INI[env]["build_flags"]
config = (ROOT/"ESP32/include/platform_video_config.h").read_text()
assert "RES60-P12 requires isolated P11/P10" in config
probe = (ROOT/"ESP32/src/esp_res60_world_probe.c").read_text()
main = (ROOT/"ESP32/src/main.cpp").read_text()
video = (ROOT/"ESP32/src/platform_video.cpp").read_text()
runtime = (ROOT/"ESP32/src/esp_map_runtime.c").read_text()
assert "EspRes60InventoryCache_read(mapName, &inv, &inventoryHit)" in probe
assert "EspMapRuntime_loadPackEntry(mapName, &inv)" in probe
assert "EspRes60InventoryCache_verify(mapName, &inv," in probe
assert "EspRes60InventoryCache_commit(mapName, &inv," in probe
assert "EspMapRuntime_reset();" in probe
assert "EspAssetPack_isOpen()" in probe
assert "entry.crc32 != inventory->crc32" in runtime
assert "entry.size != inventory->sourceBytes" in runtime
assert main.count("EspRes60InventoryCache_reset();") >= 2
assert "[RES60P12] INVENTORY cache=%s" in video

flags=[
  "-DDOOMRPG_RES60_P1_DIAGNOSTIC=1",
  "-DDOOMRPG_RES60_P2_LAYOUT=1",
  "-DDOOMRPG_RES60_P3_WORLD=1",
  "-DDOOMRPG_RES60_P5_TITLE=1",
  "-DDOOMRPG_RES60_P6_MENU=1",
  "-DDOOMRPG_RES60_P7_NAV=1",
  "-DDOOMRPG_RES60_P8_TEXEL=1",
  "-DDOOMRPG_RES60_P9_WEDGE=1",
  "-DDOOMRPG_RES60_P10_WALL_MATERIAL=1",
  "-DDOOMRPG_RES60_P11_PROFILE=1",
  "-DDOOMRPG_RES60_P12_INVENTORY_CACHE=1",
]
cc=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-I",str(ROOT/"ESP32/include")]
owner=ROOT/"ESP32/src/esp_res60_inventory_cache.c"
harness=r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_res60_inventory_cache.h"
static int inventoryReads;
static uint32_t expectedCrc=0x623f34e4U;
static int malformed;
int EspBspReader_inventoryPackEntry(const char* resourceName,
                                    EspBspInventory* inventory) {
    assert(strcmp(resourceName, "/intro.bsp") == 0 || strcmp(resourceName, "/junction.bsp") == 0 || strcmp(resourceName, "/level01.bsp") == 0 || strcmp(resourceName, "/level02.bsp") == 0 || strcmp(resourceName, "/level03.bsp") == 0 || strcmp(resourceName, "/level04.bsp") == 0 || strcmp(resourceName, "/level05.bsp") == 0 || strcmp(resourceName, "/level06.bsp") == 0 || strcmp(resourceName, "/level07.bsp") == 0 || strcmp(resourceName, "/junction_destroyed.bsp") == 0 || strcmp(resourceName, "/reactor.bsp") == 0 || strcmp(resourceName, "/items.bsp") == 0 || strcmp(resourceName, "/endgame.bsp") == 0);
    ++inventoryReads;
    memset(inventory, 0, sizeof(*inventory));
    inventory->sourceBytes=21823U;
    inventory->crc32=expectedCrc;
    inventory->expectedCrc32=malformed ? 0xdeadbeefU : expectedCrc;
    inventory->plan.persistentBytes=14095U;
    inventory->nodes=223U;
    inventory->lines=480U;
    inventory->spawnIndex=904U;
    inventory->spawnDirection=64U;
    return 1;
}
int main(void) {
    EspBspInventory a,b;
    uint8_t hit=99U;
    assert(!EspRes60InventoryCache_read(NULL,&a,&hit) && hit==0U);
    assert(!EspRes60InventoryCache_read("/not-intro.bsp",&a,&hit));
    assert(!EspRes60InventoryCache_read("/intro.bsp",NULL,&hit));
    assert(!EspRes60InventoryCache_read("/intro.bsp",&a,NULL));
    assert(EspRes60InventoryCache_read("/intro.bsp",&a,&hit));
    assert(inventoryReads==1 && hit==0U);
    assert(!EspRes60InventoryCache_commit("/intro.bsp",&a,0U));
    assert(!EspRes60InventoryCache_commit("/wrong.bsp",&a,0xc3882516U));
    assert(EspRes60InventoryCache_commit("/intro.bsp",&a,0xc3882516U));
    for(unsigned turn=0U;turn<12U;++turn) {
        memset(&b,0xa5,sizeof(b));
        assert(EspRes60InventoryCache_read("/intro.bsp",&b,&hit));
        assert(hit==1U && inventoryReads==1);
        assert(memcmp(&a,&b,sizeof(a))==0);
        assert(EspRes60InventoryCache_verify("/intro.bsp",&b,0xc3882516U));
        assert(EspRes60InventoryCache_commit("/intro.bsp",&b,0xc3882516U));
    }
    assert(!EspRes60InventoryCache_verify("/intro.bsp",&b,0x33333333U));
    assert(!EspRes60InventoryCache_commit("/intro.bsp",&b,0x33333333U));
    b.sourceBytes++;
    assert(!EspRes60InventoryCache_verify("/intro.bsp",&b,0xc3882516U));
    EspRes60InventoryCache_reset(); /* successful MENU or fail-closed */
    expectedCrc=0x22334455U; /* new source after user changes PAK */
    assert(EspRes60InventoryCache_read("/intro.bsp",&b,&hit));
    assert(hit==0U && inventoryReads==2 && b.crc32==expectedCrc);
    assert(EspRes60InventoryCache_commit("/intro.bsp",&b,0xaabbccddU));
    /* If PAK entry changes DURING session, the production map loader must
       reject CRC/size mismatch before verify; our mismatch guard rejects FNV. */
    assert(!EspRes60InventoryCache_verify("/intro.bsp",&b,0xc3882516U));
    EspRes60InventoryCache_reset();
    malformed=1;
    assert(EspRes60InventoryCache_read("/intro.bsp",&b,&hit));
    assert(hit==0U && inventoryReads==3);
    assert(!EspRes60InventoryCache_commit("/intro.bsp",&b,0xaabbccddU));
    b.expectedCrc32=b.crc32;
    b.lines=513U;
    assert(!EspRes60InventoryCache_commit("/intro.bsp",&b,0xaabbccddU));
    b.lines=480U;
    assert(EspRes60InventoryCache_commit("/intro.bsp",&b,0xaabbccddU));
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_read("/intro.bsp",&a,&hit));
    assert(hit==0U && inventoryReads==4);
    /* P58: same CRC and same arena are NOT sufficient for a foreign map. */
    assert(EspRes60InventoryCache_commit("/intro.bsp",&a,0xaabbccddU)==0); /* malformed fixture */
    a.expectedCrc32=a.crc32;
    assert(EspRes60InventoryCache_commit("/intro.bsp",&a,0xaabbccddU));
    assert(!EspRes60InventoryCache_read("/junction.bsp",&b,&hit)&&hit==0U);
    assert(!EspRes60InventoryCache_verify("/junction.bsp",&a,0xaabbccddU));
    assert(!EspRes60InventoryCache_commit("/junction.bsp",&a,0xaabbccddU));
    EspRes60InventoryCache_reset();
    malformed=0;
    assert(EspRes60InventoryCache_read("/junction.bsp",&b,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/junction.bsp",&b,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/junction.bsp",&a,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/intro.bsp",&a,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_mapKey("/level01.bsp")==ESP_MAP_ID_SECTOR_1);
    assert(EspRes60InventoryCache_mapKey("/level02.bsp")==ESP_MAP_ID_SECTOR_2);
    assert(EspRes60InventoryCache_mapKey("/level03.bsp")==ESP_MAP_ID_SECTOR_3);
    assert(EspRes60InventoryCache_mapKey("/level04.bsp")==ESP_MAP_ID_SECTOR_4);
    assert(EspRes60InventoryCache_mapKey("/unknown.bsp")==0U);
    assert(EspRes60InventoryCache_read("/junction.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/junction.bsp",&a,0xaabbccddU));
    assert(!EspRes60InventoryCache_read("/level01.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_read("/level01.bsp",&a,&hit)&&hit==0U);
    a.lines=513U;
    assert(!EspRes60InventoryCache_commit("/level01.bsp",&a,0xaabbccddU));
    a.lines=512U;
    assert(EspRes60InventoryCache_commit("/level01.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/level01.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/intro.bsp",&a,&hit)&&hit==0U);
    assert(!EspRes60InventoryCache_verify("/junction.bsp",&b,0xaabbccddU));
    EspRes60InventoryCache_reset();
    puts("RES60-P60 three-map inventory PASS");
    assert(EspRes60InventoryCache_read("/level02.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level02.bsp",&a,0xaabbccddU));
    assert(!EspRes60InventoryCache_read("/level03.bsp",&b,&hit)&&hit==0U);
    assert(!EspRes60InventoryCache_commit("/level03.bsp",&a,0xaabbccddU));
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_read("/level03.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level03.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/level03.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_verify("/level02.bsp",&b,0xaabbccddU));
    EspRes60InventoryCache_reset();
    puts("RES60-P61 five-map inventory PASS");
    assert(EspRes60InventoryCache_mapKey("/level07.bsp")==ESP_MAP_ID_SECTOR_7);
    assert(EspMapCatalog_isRes60Sector(ESP_MAP_ID_SECTOR_7));
    assert(!EspMapCatalog_isRes60Sector(10U));
    assert(EspRes60InventoryCache_read("/level07.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level07.bsp",&a,0xaabbccddU));
    assert(!EspRes60InventoryCache_read("/level03.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    puts("RES60-P62 six-map key isolation PASS");
    assert(EspRes60InventoryCache_mapKey("/level04.bsp")==ESP_MAP_ID_SECTOR_4);
    assert(EspMapCatalog_isRes60Sector(ESP_MAP_ID_SECTOR_4));
    assert(EspRes60InventoryCache_read("/level04.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level04.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/level04.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_mapKey("/level05.bsp")==ESP_MAP_ID_SECTOR_5);
    assert(EspMapCatalog_isRes60Sector(ESP_MAP_ID_SECTOR_5));
    assert(EspRes60InventoryCache_read("/level05.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level05.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/level05.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_mapKey("/level06.bsp")==ESP_MAP_ID_SECTOR_6);
    assert(EspMapCatalog_isRes60Sector(ESP_MAP_ID_SECTOR_6));
    assert(EspRes60InventoryCache_read("/level06.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/level06.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/level06.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    puts("RES60-P63 nine-map inventory isolation PASS");
    assert(EspRes60InventoryCache_mapKey("/junction_destroyed.bsp")==ESP_MAP_ID_JUNCTION_DESTROYED);
    assert(EspMapCatalog_isRes60SweepMap(ESP_MAP_ID_JUNCTION_DESTROYED));
    assert(!EspMapCatalog_isRes60Sector(ESP_MAP_ID_JUNCTION_DESTROYED));
    assert(EspRes60InventoryCache_read("/junction_destroyed.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/junction_destroyed.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/junction_destroyed.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_mapKey("/reactor.bsp")==ESP_MAP_ID_REACTOR);
    assert(EspMapCatalog_isRes60SweepMap(ESP_MAP_ID_REACTOR));
    assert(!EspMapCatalog_isRes60Sector(ESP_MAP_ID_REACTOR));
    assert(EspRes60InventoryCache_read("/reactor.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/reactor.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/reactor.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(!EspMapCatalog_isRes60SweepMap(0U));
    assert(!EspMapCatalog_isRes60SweepMap(14U));
    puts("RES60-P64 eleven-map inventory isolation PASS");
    assert(EspRes60InventoryCache_mapKey("/items.bsp")==ESP_MAP_ID_ITEMS);
    assert(EspMapCatalog_isRes60SweepMap(ESP_MAP_ID_ITEMS));
    assert(EspMapCatalog_isRes60SmallMap(ESP_MAP_ID_ITEMS));
    assert(!EspMapCatalog_isRes60Sector(ESP_MAP_ID_ITEMS));
    assert(EspRes60InventoryCache_read("/items.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/items.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/items.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    assert(EspRes60InventoryCache_mapKey("/endgame.bsp")==ESP_MAP_ID_END_GAME);
    assert(EspMapCatalog_isRes60SweepMap(ESP_MAP_ID_END_GAME));
    assert(EspMapCatalog_isRes60SmallMap(ESP_MAP_ID_END_GAME));
    assert(!EspMapCatalog_isRes60Sector(ESP_MAP_ID_END_GAME));
    assert(EspRes60InventoryCache_read("/endgame.bsp",&a,&hit)&&hit==0U);
    assert(EspRes60InventoryCache_commit("/endgame.bsp",&a,0xaabbccddU));
    assert(EspRes60InventoryCache_read("/endgame.bsp",&b,&hit)&&hit==1U);
    assert(!EspRes60InventoryCache_read("/level07.bsp",&b,&hit)&&hit==0U);
    EspRes60InventoryCache_reset();
    puts("RES60-P65 thirteen-map inventory isolation PASS");
    puts("RES60-P58 map-keyed inventory PASS");
    puts("RES60-P12 native inventory cache PASS: cold/warm/reset, CRC, arena FNV, bounds");
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p12-") as d:
    d=Path(d)
    source=d/"test.c";source.write_text(harness)
    exe=d/"test"
    subprocess.run(cc+flags+[str(owner),str(source),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    # Compiling production mode must emit no P12 owner, no cache or timer.
    obj=d/"prod.o"
    subprocess.run(cc+["-DDOOMRPG_RES60_P12_INVENTORY_CACHE=0",
                        "-c",str(owner),"-o",str(obj)],check=True)
    symbols=subprocess.check_output(["nm","-g",str(obj)],text=True)
    assert "EspRes60InventoryCache_" not in symbols
    for p12,p11 in ((1,0),(1,1)):
        invalid=subprocess.run(cc+[
            "-DDOOMRPG_RES60_P12_INVENTORY_CACHE=%d"%p12,
            "-DDOOMRPG_RES60_P11_PROFILE=%d"%p11,
            "-fsyntax-only",str(owner)],capture_output=True,text=True)
        assert invalid.returncode!=0
        assert "requires isolated" in invalid.stderr
print("RES60-P12 HOST PASS: actual C owner, warm no BSP inventory, fail-closed, session reset, prod isolation")

# P35: execute the real reader over an independent synthetic BSP with
# records and strings crossing both window sizes. The entire inventory
# except the intentionally changed readCalls must match byte for byte.
import re
import struct
import zlib
fixture=bytearray(33)
fixture[:8]=b"Fixture!"
fixture[22]=145
fixture[23]=112
fixture[27]=1
fixture[30]=64
# nodes, lines, sprites, events, bytecodes, strings; then block/plane maps.
for count, stride in ((223,10),(480,10),(344,5),(93,4),(265,9)):
    fixture+=struct.pack("<H",count)+bytes(count*stride)
fixture+=struct.pack("<H",3)
for n in (2051,313,4095):
    fixture+=struct.pack("<H",n)+bytes((i*37)&255 for i in range(n))
fixture+=bytes(256)+bytes(i%12 for i in range(2048))
real=r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_bsp_reader.h"
#include "esp_asset_pack.h"
#include "fixture.h"
static unsigned reads, failAt, opened, corrupt;
static uint8_t loan[2050];
uint32_t EspRes60Profile_nowUs(void){
 static uint32_t tick=UINT32_MAX-20U;
 tick+=7U;return tick;
}
int EspAssetPack_isOpen(void){return opened;}
int EspAssetPack_open(const char* p){assert(!opened && !strcmp(p,ESP_ASSET_PACK_DEFAULT_PATH));opened=1;return 1;}
void EspAssetPack_close(void){assert(opened);opened=0;}
int EspAssetPack_findEntry(const char* name,EspAssetPackEntry* e){
 assert(opened && !strcmp(name,"/intro.bsp"));
 memset(e,0,sizeof(*e));e->size=sizeof(fixture);e->crc32=FIXTURE_CRC^(corrupt?1U:0U);return 1;
}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t off,void* dest,size_t n){
 assert(opened && off<=e->size && n<=e->size-off);
 if(++reads==failAt)return 0;
 memcpy(dest,fixture+off,n);return 1;
}
int main(void){
 EspBspInventory a,b;
 assert(EspBspReader_inventoryPackEntry("/intro.bsp",&a));
 assert(!opened && a.readCalls==reads && a.crc32==FIXTURE_CRC);
 unsigned direct=reads;
 reads=0;memset(loan,0xa5,sizeof(loan));
 assert(!EspBspReader_inventoryPackEntryWithScratch("/intro.bsp",&b,loan+1,2047));
 assert(!opened && !reads);
 assert(EspBspReader_inventoryPackEntryWithScratch("/intro.bsp",&b,loan+1,2048));
 unsigned wide=reads;
 assert(!opened && b.readCalls==wide && wide==(sizeof(fixture)+2047)/2048 && wide<direct);
 assert(loan[0]==0xa5 && loan[2049]==0xa5);
 b.readCalls=a.readCalls;
 assert(!memcmp(&a,&b,sizeof(a)));
 for(unsigned i=1;i<=wide;i++){
   reads=0;failAt=i;
   assert(!EspBspReader_inventoryPackEntryWithScratch("/intro.bsp",&b,loan+1,2048));
   assert(!opened);
 }
 failAt=0;corrupt=1;
 assert(!EspBspReader_inventoryPackEntryWithScratch("/intro.bsp",&b,loan+1,2048));
 assert(!opened);
 corrupt=0;opened=1;
 assert(EspBspReader_inventoryPackEntryWithScratch("/intro.bsp",&b,loan+1,2048));
 assert(opened);EspAssetPack_close();
 printf("P35 real BSP parity PASS reads=%u/%u\n",direct,wide);
 return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p35-") as d:
    d=Path(d);src=d/"test.c";src.write_text(real)
    (d/"fixture.h").write_text("static const uint8_t fixture[]={"+",".join(map(str,fixture))+"};\n#define FIXTURE_CRC "+str(zlib.crc32(fixture))+"U\n")
    fullflags=["-D"+f for f in re.findall(r"-D\s+(DOOMRPG_RES60_[A-Z0-9_]+=1)",INI["env:esp32-cyd-res60"]["build_flags"])]
    # P36 on/off is a historical BSP-reader comparison, not the P40 owner.
    # Disable only the downstream feature explicitly pinned in platformio.ini.
    fullflags=[f for f in fullflags if f!="-DDOOMRPG_RES60_P40_FULL_WALLS=1"]
    exe=d/"test"
    for profile in (0,1):
        subprocess.run(cc+fullflags+[f"-DDOOMRPG_RES60_P36_BSP_PROFILE={profile}",
            str(ROOT/"ESP32/src/esp_bsp_reader.c"),str(src),"-o",str(exe)],check=True)
        output=subprocess.check_output([str(exe)],text=True)
        streams=[line for line in output.splitlines() if "[BSPREAD] STREAM" in line]
        assert len(streams)==3
        assert sum("window=2048B" in line for line in streams)==2
        assert output.count("[BSPREAD] HEADER")== (1 if profile else 3)
        if profile:
            for line in streams:
                phase=re.search(r"parseUs=(\d+) readUs=(\d+) hashUs=(\d+)",line)
                assert phase, line
                parse,read,hash_us=map(int,phase.groups())
                calls=int(re.search(r"readCalls=(\d+)",line)[1])
                assert read==hash_us==7*calls and parse>=read+hash_us
        else:
            assert "parseUs=" not in output
        print(output.splitlines()[-1], "P36=",profile)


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
