#!/usr/bin/env python3
"""Actual SD reader + prefix painter against bounded host filesystem mocks."""
from pathlib import Path
import json, hashlib, subprocess, tempfile
ROOT=Path(__file__).resolve().parents[2]
manifest=json.loads((ROOT/"artwork/loading/manifest.json").read_text())["variants"][0]
for item in (manifest["frame"],manifest["bar"]):
    data=(ROOT/item["repo_path"]).read_bytes()
    assert len(data)==item["bytes"]
    assert hashlib.sha256(data).hexdigest()==item["sha256"]
assert manifest["bar"]["rect"]==[30,86,100,10]
assert manifest["bar"]["segments"]==21
source=(ROOT/"ESP32/src/esp_native_transition_presentation.c").read_text()
assert "EspLoadingArt_release(presentation.artStrip);" in source
assert "if (percent < presentation.lastPercent) percent = presentation.lastPercent;" in source
assert source.index("EspLoadingArt_begin(framebuffer()") < source.index("if (!Esp32PlatformVideo_presentBase()) goto done;")
with tempfile.TemporaryDirectory() as d:
    d=Path(d)
    (d/"Arduino.h").write_text(r"""
#pragma once
struct FakeSerial { template<class... T> void printf(const char*, T...) {} };
extern FakeSerial Serial;
""")
    (d/"SD.h").write_text(r"""
#pragma once
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
extern int openFiles, failAfter, reads, mode;
extern std::string root;
#define FILE_READ 0
struct File {
    FILE* f=nullptr;
    explicit operator bool() const { return f!=nullptr; }
    bool isDirectory() const {return false;}
    size_t size() { auto pos=ftell(f); fseek(f,0,SEEK_END); auto n=ftell(f);fseek(f,pos,SEEK_SET); return (size_t)n;}
    size_t read(uint8_t* out,size_t n) {
        ++reads; if(failAfter==reads)return 0;
        const size_t got=fread(out,1,n,f);
        if(mode==3 && reads==2 && got)out[0]^=1;
        if(mode==4 && reads==1 && got)out[0]^=1;
        return got;
    }
    void close(){if(f){fclose(f);f=nullptr;--openFiles;}}
};
struct FakeSD {
    File open(const char* path,int) {
        File f;
        if(mode==1 || (mode==2 && strstr(path,"frame")))return f;
        f.f=fopen((root+"/sdroot"+path).c_str(),"rb");
        if(f.f)++openFiles;
        return f;
    }
};
extern FakeSD SD;
""")
    (d/"esp_heap_caps.h").write_text(r"""
#pragma once
#include <cstdlib>
#define MALLOC_CAP_8BIT 1
#define MALLOC_CAP_INTERNAL 2
extern unsigned allocs, heapLeft;
inline void* heap_caps_malloc(size_t n,int) {if(heapLeft<n)return nullptr; ++allocs; heapLeft-=n; return malloc(n);}
inline void heap_caps_free(void* p){if(p){--allocs;heapLeft+=2000;free(p);}}
inline size_t heap_caps_get_free_size(int){return heapLeft;}
inline size_t heap_caps_get_largest_free_block(int){return heapLeft;}
""")
    (d/"main.cpp").write_text(r"""
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <string>
#include <algorithm>
#include <vector>
#include "Arduino.h"
#include "SD.h"
#include "esp_loading_art.h"
FakeSerial Serial; FakeSD SD;
int openFiles=0, failAfter=0, reads=0, mode=0;
unsigned allocs=0, heapLeft=64000;
bool safe=true;
std::string root;
extern "C" int EspAssetPack_musicSdSafe(){return safe;}
extern "C" void EspNativeFontSd_suspend(){}
static uint16_t fb[160*120];
int main(int argc,char** argv){
    assert(argc==2);root=argv[1];
    const unsigned edges[]={0,6,11,16,20,25,30,35,39,44,49,53,58,63,68,72,77,81,85,90,94,100};
    uint16_t* strip=nullptr;
    std::fill_n(fb,160*120,0x1234);
    assert(EspLoadingArt_begin(fb,&strip)==1 && strip && !openFiles && allocs==1);
    FILE* f=fopen((root+"/sdroot/doomrpg/img/loading_160_frame.rgb565").c_str(),"rb");
    std::vector<uint16_t> expected(160*120);
    assert(f && fread(expected.data(),2,expected.size(),f)==expected.size());fclose(f);
    for(unsigned i=0;i<expected.size();++i)
        assert(fb[i]==(expected[i]==0xf81f?0x1234:expected[i]));
    const int readCount=reads;
    for(unsigned p=0;p<=110;++p){
        std::fill_n(fb,160*120,0xeeee); // BSP may overwrite every pixel
        const unsigned w=edges[std::min(p,100U)*21/100];
        assert(EspLoadingArt_paint(fb,strip,p)==w);
        for(unsigned y=0;y<120;++y)for(unsigned x=0;x<160;++x)
            assert(fb[y*160+x]==(x>=30 && x<30+w && y>=86 && y<96
                ?strip[(y-86)*100+x-30]:0xeeee));
    }
    assert(reads==readCount);
    EspLoadingArt_release(strip);strip=nullptr;
    assert(!allocs && heapLeft==64000);
    for(int m=1;m<=4;++m){
        mode=m; reads=0; std::fill_n(fb,160*120,0x1234);
        assert(EspLoadingArt_begin(fb,&strip)==(m==3?-1:0));
        assert(!strip && !openFiles && !allocs);
        if(m!=3)for(auto pixel:fb)assert(pixel==0x1234);
    }
    mode=0;reads=0;failAfter=3;
    assert(EspLoadingArt_begin(fb,&strip)==-1 && !strip && !openFiles && !allocs);
    failAfter=0; safe=false;
    assert(EspLoadingArt_begin(fb,&strip)==0 && !allocs);
    safe=true;heapLeft=33000;
    assert(EspLoadingArt_begin(fb,&strip)==0 && !allocs && heapLeft==33000);
    puts("PASS LOADING ART: exact colorkey, all percentages, overwritten FB, zero progress I/O, missing/corrupt/short read/SD/heap fallback");
}
""")
    exe=d/"test"
    subprocess.run(["c++","-std=c++11","-Wall","-Wextra","-Werror","-I",str(d),"-I",str(ROOT/"ESP32/include"),str(ROOT/"ESP32/src/esp_loading_art.cpp"),str(d/"main.cpp"),"-o",str(exe)],check=True)
    subprocess.run([str(exe),str(ROOT)],check=True)


# Compile the production P3 painter with the real texture/palette definitions.
def body(signature):
    start=source.index(signature)
    depth=0
    for i in range(source.index("{",start),len(source)):
        if source[i]=="{": depth+=1
        elif source[i]=="}":
            depth-=1
            if depth==0: return source[start:i+1]
    raise AssertionError(signature)

assert "paintLoadingArtText(target);" in source
# ESP-IDF esp_timer.h includes stdbool.h in the production toolchain.
assert source.index('#include "DoomRPG.h"') < source.index("#include <esp_timer.h>")
with tempfile.TemporaryDirectory() as d:
    d=Path(d)
    c=d/"layout.c"
    c.write_text(r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_texture.h"
#include "esp_native_font_tint.h"
#include "esp_uac_font_theme.h"
static uint16_t fb[160*120];
static unsigned writes;
static int theme;
static void pixel(int x,int y,uint16_t ink){
    assert(x>=27 && x<133 && y>=38 && y<77);
    fb[y*160+x]=ink;++writes;
}
static uint16_t EspMainMenuSkin_letterTone(int row,int rows){
    assert(rows==9 && (row==1 || row==4 || row==7));
    return theme ? 0x07e0U : (row==1?0x7800U:row==4?0xf800U:0xffe0U);
}
""" + body("static int loadingDoomWidth(") +
    "\n" + body("static int paintLoadingDoomLine(") + r"""
int main(void){
    static uint8_t ink[72*72];
    static EspNativeImageColor palette[2]={{255,0,255,255},{255,255,255,255}};
    EspNativeTexture font={0};
    font.width=144;font.height=72;font.pitch=72;
    font.indexed=1;font.indexedBitsPerPixel=4;
    font.indexedPixels=ink;font.palette=palette;font.paletteSize=2;
    font.hasColorKey=1;font.colorKey=0xf81fU;font.sdFont=1;
    font.red=17;font.green=23;font.blue=29;
    memset(ink,0x11,sizeof(ink));
    assert(loadingDoomWidth("JUNCTION RUINS")==100);
    assert(paintLoadingDoomLine(&font,"ENTERING",42,1,NULL));
    assert(writes==8*9*12);
    assert(fb[42*160+51]!=fb[46*160+51]);
    const uint16_t classic=fb[42*160+51];
    theme=1;
    assert(paintLoadingDoomLine(&font,"ENTERING",42,1,NULL));
    assert(fb[42*160+51]!=classic);
    const uint16_t authored[16]={0,0x1234U};
    assert(paintLoadingDoomLine(&font,"ENTERING",42,1,authored));
    assert(fb[42*160+51]==0x1234U && fb[46*160+51]==0x1234U);
    assert(paintLoadingDoomLine(&font,"JUNCTION RUINS",57,0,authored));
    assert(fb[57*160+30]==0xffffU);
    assert(font.red==17 && font.green==23 && font.blue==29);
    const unsigned before=writes;
    assert(!paintLoadingDoomLine(&font,"ABCDEFGHIJKLMNO",57,0,NULL));
    assert(!paintLoadingDoomLine(0,"ENTRANCE",57,0,NULL));
    assert(!paintLoadingDoomLine(&font,"ENTRANCE",66,0,NULL));
    assert(writes==before);
    memset(ink,0,sizeof(ink));
    assert(paintLoadingDoomLine(&font,"ENTRANCE",57,0,NULL) && writes==before);
    memset(ink,0x22,sizeof(ink));
    assert(!paintLoadingDoomLine(&font,"ENTRANCE",57,0,NULL) && writes==before);
    puts("PASS LOADING ART P3: help geometry, theme, neutral ink, transparency, bounds, no atlas mutation");
}
""")
    exe=d/"layout"
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                    "-I",str(ROOT/"ESP32/include"),str(c),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
