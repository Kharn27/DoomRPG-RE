#!/usr/bin/env python3
"""P91b actual native wall raster vs independent ray/segment oracle, no PAK."""
from pathlib import Path
import subprocess
import tempfile
ROOT=Path(__file__).resolve().parents[2]
HARNESS=r"""
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_res60_world_preview.h"
#include "esp_native_trig.h"
extern int EspRes60Preview_renderCardinal(uint16_t*,size_t,const EspRes60PreviewCamera*,
    uint32_t,EspRes60PreviewReadLine,void*,EspRes60PreviewStats*);
static const EspRes60PreviewLine lines[]={
    {0,0,2048,0,10,0},{2048,0,2048,2048,11,0},
    {2048,2048,0,2048,12,0},{0,2048,0,0,13,0},
    {1300,600,1300,1350,14,0},{400,1450,900,1200,15,0},
    {150,400,900,400,16,0},{800,500,700,780,17,0}
};
static uint16_t a[192*144+2],b[192*144+2];
static int readLine(uint32_t i,EspRes60PreviewLine* out,void* ctx){
    (void)ctx;if(i>=sizeof(lines)/sizeof(lines[0]))return 0;*out=lines[i];return 1;
}
static void expected(const EspRes60PreviewCamera* c,int32_t s,int32_t co,
    unsigned col,uint32_t* depth,uint32_t* winner){
    const long double k=(int32_t)(2*col)-191;
    const long double rx=(192*co+k*s)/65536.0L,ry=(-192*s+k*co)/65536.0L;
    long double best=1e30L;*winner=UINT32_MAX;
    for(unsigned i=0;i<sizeof(lines)/sizeof(lines[0]);++i){
        const EspRes60PreviewLine l=lines[i];
        const long double sx=(int32_t)l.x2-l.x1,sy=(int32_t)l.y2-l.y1;
        const long double dx=(int32_t)l.x1-c->worldX,dy=(int32_t)l.y1-c->worldY;
        const long double den=rx*sy-ry*sx;
        if(!den)continue;
        const long double d=192*(dx*sy-dy*sx)/den,u=(dx*ry-dy*rx)/den;
        if(d<4||d>4096||u<0||u>1)continue;
        if(d<best){best=d;*winner=i;}
    }
    assert(*winner!=UINT32_MAX);*depth=(uint32_t)best;
}
int main(void){
    int32_t trig[256];uint8_t le[1024];
    for(unsigned i=0;i<256;++i){
        trig[i]=(int32_t)llround(sin((double)i*acos(-1.0)/128.0)*65536.0);
        const uint32_t bits=(uint32_t)trig[i];
        for(unsigned j=0;j<4;++j)le[i*4+j]=(uint8_t)(bits>>(8*j));
    }
    EspRes60PreviewCamera cam={1024,1024,32,36,0x4444,0x2222};
    EspRes60PreviewStats st,old;
    for(unsigned i=0;i<192*144+2;++i)a[i]=0xdead;
    assert(!EspRes60Preview_render(a+1,55296,&cam,8,readLine,NULL,&st));
    for(unsigned i=0;i<192*144+2;++i)assert(a[i]==0xdead);
    assert(EspNativeTrig_installLe(le,sizeof(le)));
    uint32_t hashes[256];
    for(unsigned angle=0;angle<256;++angle){
        cam.angle=(uint8_t)angle;
        assert(EspRes60Preview_render(a+1,55296,&cam,8,readLine,NULL,&st));
        assert(st.visibleColumns==192&&a[0]==0xdead&&a[192*144+1]==0xdead);
        uint32_t d,w;
        expected(&cam,trig[angle],trig[(angle+64)&255],96,&d,&w);
        assert(st.centerDepth==d&&st.centerLineIndex==w);
        hashes[angle]=st.frameFNV;
        if(!(angle&63)){
            assert(EspRes60Preview_renderCardinal(b+1,55296,&cam,8,readLine,NULL,&old));
            assert(!memcmp(a+1,b+1,55296)&&!memcmp(&st,&old,sizeof(st)));
        }
    }
    unsigned distinct=0;
    for(unsigned i=1;i<256;++i)distinct+=hashes[i]!=hashes[i-1];
    assert(distinct>200);
    puts("PASS P91b actual wall raster: 256 angles, four exact cardinal frames, canaries");
    return 0;
}
"""
defs=["-DDOOMRPG_RES60_"+v+"=1" for v in ("P1_DIAGNOSTIC","P2_LAYOUT","P3_WORLD","P5_TITLE","P6_MENU","P7_NAV","P8_TEXEL","P9_WEDGE")]
with tempfile.TemporaryDirectory(prefix="res60-p91-wall-") as d:
    p=Path(d); (p/"test.c").write_text(HARNESS)
    cc=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-fsanitize=undefined","-fno-sanitize-recover=all","-I"+str(ROOT/"ESP32/include"),*defs]
    world=str(ROOT/"ESP32/src/esp_res60_world_preview.c")
    subprocess.run(cc+["-DEspRes60Preview_render=EspRes60Preview_renderCardinal","-c",world,"-o",str(p/"old.o")],check=True)
    subprocess.run(cc+["-DDOOMRPG_RES60_LIVE_PRIME=1","-c",world,"-o",str(p/"live.o")],check=True)
    exe=p/"test"
    subprocess.run(cc+[str(p/"test.c"),str(p/"old.o"),str(p/"live.o"),str(ROOT/"ESP32/src/esp_native_trig.c"),"-lm","-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)


# P92b: independently compile the actual compact path and the actual
# uncached P91 path with the same arbitrary-angle, material and time ABI.
RANGE_HARNESS=HARNESS.split("int main(void){")[0]+r"""
#include "esp_res60_wall_material.h"
#include "esp_res60_hud_retention.h"
/* The original lease is valid only when logically open, exactly as on
 * hardware. Test the actual adapter, balanced ownership and rejection. */
static int packOpen,resident=1,flash=1,sourceProbe,refuseOpen;
static unsigned opens,closes;
static uint32_t epoch=7;
int EspAssetPack_isOpen(void){return packOpen;}
int EspAssetPack_isResident(void){return resident;}
int EspAssetPack_isMapFlashActive(void){return flash;}
int EspAssetPack_isSourceProbeActive(void){return sourceProbe;}
int EspAssetPack_open(const char* path){
    assert(!packOpen&&resident&&flash&&!sourceProbe);
    assert(strcmp(path,ESP_ASSET_PACK_DEFAULT_PATH)==0);
    ++opens;
    if(refuseOpen)return 0;
    packOpen=1;return 1;
}
void EspAssetPack_close(void){assert(packOpen);++closes;packOpen=0;}
uint32_t EspAssetPack_verifiedFlashLeaseEpoch(void){return packOpen?epoch:0U;}
static void testResidentHudEpoch(void){
    EspRes60HudRetention cache={0};
    EspNativeGameplayHudModel model={0};
    assert(!EspAssetPack_verifiedFlashLeaseEpoch());
    uint32_t e=EspRes60Hud_residentEpoch();
    assert(e==7&&opens==1&&closes==1&&!packOpen);
    EspRes60Hud_rememberBottom(&cache,a+1,e,&model);
    assert(EspRes60Hud_canRetainBottom(&cache,a+1,EspRes60Hud_residentEpoch(),&model));
    ++epoch;
    assert(!EspRes60Hud_canRetainBottom(&cache,a+1,EspRes60Hud_residentEpoch(),&model));
    assert(opens==3&&closes==3&&!packOpen);
    resident=0;assert(!EspRes60Hud_residentEpoch());resident=1;
    flash=0;assert(!EspRes60Hud_residentEpoch());flash=1;
    sourceProbe=1;assert(!EspRes60Hud_residentEpoch());sourceProbe=0;
    packOpen=1;assert(!EspRes60Hud_residentEpoch()&&packOpen);packOpen=0;
    assert(opens==3&&closes==3);
    refuseOpen=1;assert(!EspRes60Hud_residentEpoch()&&!packOpen);refuseOpen=0;
    epoch=0;assert(!EspRes60Hud_residentEpoch()&&!packOpen);
    assert(opens==5&&closes==4);
    epoch=7;
    puts("PASS P92f resident HUD epoch: logical reopen/close, reuse and revocation");
}
extern int EspRes60Preview_renderWithPlanesRetainBottom(uint16_t*,size_t,const EspRes60PreviewCamera*,uint32_t,EspRes60PreviewReadLine,void*,EspRes60PreviewStats*);
extern int EspRes60Preview_renderUnculled(uint16_t*,size_t,const EspRes60PreviewCamera*,
    uint32_t,EspRes60PreviewReadLine,void*,EspRes60PreviewStats*);
uint32_t EspRes60Profile_nowUs(void){static uint32_t t;return ++t;}
static void paint(uint16_t* fb){
    uint8_t tex[2048];uint16_t pal[16];
    for(unsigned i=0;i<2048;++i)tex[i]=(uint8_t)((i*13U)^(i>>3U));
    for(unsigned i=0;i<16;++i)pal[i]=(uint16_t)(i*4093U);
    for(unsigned i=10;i<18;++i){
        EspRes60WallMaterialStats st;
        assert(EspRes60WallMaterial_overlay(fb,55296,tex,2048,pal,(uint16_t)i,&st));
    }
}
int main(void){
    testResidentHudEpoch();
    uint8_t le[1024];
    for(unsigned i=0;i<256;++i){
        const uint32_t bits=(uint32_t)(int32_t)llround(sin((double)i*acos(-1.0)/128.0)*65536.0);
        for(unsigned j=0;j<4;++j)le[i*4+j]=(uint8_t)(bits>>(8*j));
    }
    assert(EspNativeTrig_installLe(le,sizeof(le)));
    uint64_t full=0,fast=0;
    for(unsigned pos=0;pos<3;++pos)
    for(unsigned angle=0;angle<256;++angle){
        EspRes60PreviewCamera cam={(uint16_t)(1024+pos*113),(uint16_t)(1024-pos*73),(uint8_t)angle,36,0x4444,0x2222};
        EspRes60PreviewStats s,t;
        a[0]=b[0]=a[192*144+1]=b[192*144+1]=0xdead;
        assert(EspRes60Preview_renderUnculled(a+1,55296,&cam,8,readLine,NULL,&s));
        paint(a+1);
        assert(EspRes60Preview_render(b+1,55296,&cam,8,readLine,NULL,&t));
        paint(b+1);
        assert(!memcmp(a,b,sizeof(a)));
        assert(a[0]==0xdead&&a[192*144+1]==0xdead);
        assert(s.frameFNV==t.frameFNV&&s.intersections==t.intersections&&
            s.visibleColumns==t.visibleColumns&&s.centerDepth==t.centerDepth&&
            s.centerLineIndex==t.centerLineIndex&&s.wallPixels==t.wallPixels&&
            s.minDepth==t.minDepth&&s.maxDepth==t.maxDepth&&t.rayTests<=s.rayTests);
        full+=s.rayTests;fast+=t.rayTests;
        uint32_t d,w;const int32_t si=(int32_t)llround(sin((double)angle*acos(-1.0)/128.0)*65536.0);
        const int32_t co=(int32_t)llround(sin((double)((angle+64)&255)*acos(-1.0)/128.0)*65536.0);
        expected(&cam,si,co,96,&d,&w);
        assert(t.centerDepth==d&&t.centerLineIndex==w);
        /* Same synthetic textured background in both buffers; no real HUD
         * writes allowed in the retained path, raw stripe hash unchanged. */
        for(unsigned i=0;i<192*144;++i)a[i+1]=b[i+1]=(uint16_t)(i*137U+angle);
        const uint32_t bottom=EspRes60Hud_bottomFNV(b+1);
        assert(EspRes60Preview_renderWithPlanesRetainBottom(b+1,55296,&cam,8,readLine,NULL,&t));
        assert(EspRes60Hud_bottomFNV(b+1)==bottom);
        for(unsigned i=0;i<192*120;++i)a[i+1]=b[i+1];
        for(unsigned y=0;y<24;++y)for(unsigned x=0;x<192;++x)
            a[1+192*(120+y)+x]=y==0?0xffffU:((x/16)&1)?0xfd20U:0xffe0U;
        assert(t.frameFNV==EspRes60Layout_fnv(a+1,55296));
        assert(b[0]==0xdead&&b[192*144+1]==0xdead);
    }
    assert(fast<full);
    printf("PASS P92b: 768 exact raw/material frames, ray tests %llu -> %llu\n",
        (unsigned long long)full,(unsigned long long)fast);
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p92-span-") as d:
    p=Path(d); (p/"test.c").write_text(RANGE_HARNESS)
    cc=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-fsanitize=undefined",
        "-fno-sanitize-recover=all","-I"+str(ROOT/"ESP32/include"),*defs,
        "-DDOOMRPG_RES60_LIVE_PRIME=1","-DDOOMRPG_RES60_P10_WALL_MATERIAL=1",
        "-DDOOMRPG_RES60_P11_PROFILE=1"]
    world=str(ROOT/"ESP32/src/esp_res60_world_preview.c")
    subprocess.run(cc+["-DEspRes60Preview_render=EspRes60Preview_renderUnculled","-DEspRes60Preview_renderWithPlanesRetainBottom=EspRes60Preview_renderRetainUnculled","-c",world,"-o",str(p/"old.o")],check=True)
    compact=["-DDOOMRPG_RES60_"+v+"=1" for v in ("P12_INVENTORY_CACHE","P13_MAP_LEASE","P14_LINE_SNAPSHOT","P15_COMPACT_SNAPSHOT")]
    subprocess.run(cc+compact+["-c",world,"-o",str(p/"live.o")],check=True)
    exe=p/"test"
    subprocess.run(cc+[str(p/"test.c"),str(p/"old.o"),str(p/"live.o"),
        str(ROOT/"ESP32/src/esp_res60_wall_material.c"),str(ROOT/"ESP32/src/esp_native_trig.c"),"-lm","-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
