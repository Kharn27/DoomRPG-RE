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
