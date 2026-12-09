#!/usr/bin/env python3
"""Real production inventory compositor with host LCD/heap transport doubles."""
import json
import runpy
import subprocess
import tempfile
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory(prefix="inventory-ui-") as directory:
    tmp=Path(directory)
    source=ROOT/"artwork/inventory/source.png"
    subprocess.run(["python3",str(ROOT/"artwork/inventory/compose.py"),
                    "--source",str(source),"--out",str(tmp)],check=True)
    layout=json.loads((tmp/"layout.json").read_text())
    rects=list(layout["items"].values())+list(layout["tabs"].values())+list(layout["actions"].values())+layout["counters"]+list(layout["passive_keys"].values())
    assert len(rects)==20
    (tmp/"layout.h").write_text("static const EspInventoryRect expectedRects[]={"+
        ",".join("{"+",".join(map(str,r))+"}" for r in rects)+"};\n")
    g=runpy.run_path(str(ROOT/"artwork/inventory/rom_audit.py"))
    g["generate"](ROOT,tmp/"esp_inventory.generated.h")
    # Exact unmodified compositor source; only external LCD/heap/clock/audio
    # adapters are replaced. No fake asset decoder or fake font.
    (tmp/"renderer.cpp").write_text((ROOT/"ESP32/src/esp_inventory_ui.cpp").read_text())
    (tmp/"Arduino.h").write_text(r'''
#pragma once
#include <cstdint>
struct HostSerial {template<class... T> void printf(const char*,T...) {}};
static HostSerial Serial;
inline uint32_t micros(){static uint32_t n=0;return ++n;}
''')
    (tmp/"TFT_eSPI.h").write_text(r'''
#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
struct TFT_eSPI {
    std::array<uint16_t,320*240> pixels{};
    unsigned writes=0,bytes=0;
    int x=0,y=0,w=0,h=0,row=0;
    bool open=false;
    int width()const{return 320;}
    int height()const{return 240;}
    bool getSwapBytes()const{return true;}
    void startWrite(){assert(!open);open=true;row=0;}
    void setAddrWindow(int X,int Y,int W,int H){
        assert(open&&X>=0&&Y>=0&&W>0&&H>0&&X+W<=320&&Y+H<=240);
        x=X;y=Y;w=W;h=H;
    }
    void pushPixels(uint16_t* p,int n){
        assert(open&&n==w&&row<h);
        std::copy(p,p+n,pixels.begin()+(y+row)*320+x);
        ++row;++writes;bytes+=n*2;
    }
    void endWrite(){assert(open&&row==h);open=false;}
};
''')
    (tmp/"esp_heap_caps.h").write_text(r'''
#pragma once
#include <cassert>
#include <cstdlib>
#include <cstddef>
#define MALLOC_CAP_8BIT 1
#define MALLOC_CAP_INTERNAL 2
extern bool failAlloc;
extern unsigned live;
inline unsigned heap_caps_get_free_size(unsigned){return 80000U-live;}
inline unsigned heap_caps_get_largest_free_block(unsigned){return 60000U-live;}
inline void* heap_caps_malloc(size_t n,unsigned){
    assert(n==3200U&&!live);
    if(failAlloc)return nullptr;
    void* p=malloc(n);if(p)live=(unsigned)n;return p;
}
inline void heap_caps_free(void* p){assert(p&&live==3200U);free(p);live=0;}
''')
    (tmp/"esp_audio_entrance_music.h").write_text(r'''
#pragma once
extern unsigned pumps;
inline void EspEntranceMusic_pumpGameplay(){++pumps;}
''')
    (tmp/"esp_level_up_ui.h").write_text(r'''
#pragma once
#include <cstddef>
#include <cstdint>
inline uint32_t EspLevelUpUi_crc(const void* ptr,size_t n){
    uint32_t crc=0xffffffffU;
    auto p=static_cast<const uint8_t*>(ptr);
    while(n--){crc^=*p++;for(int i=0;i<8;++i)crc=(crc>>1)^((crc&1U)?0xedb88320U:0U);}
    return ~crc;
}
''')
    (tmp/"test.cpp").write_text(r'''
#include "esp_inventory_ui.h"
#include "esp_main_menu_skin.h"
#include "TFT_eSPI.h"
#include "layout.h"
#include <cassert>
#include <cstring>
#include <cstdio>
bool failAlloc=false;
unsigned live=0,pumps=0;
static unsigned theme=0;
extern "C" uint16_t EspMainMenuSkin_uiAccent(void){
    static const uint16_t colors[]={0xff20,0xf900,0x07e0};return colors[theme];
}
extern "C" uint16_t EspMainMenuSkin_uiInk(void){return EspMainMenuSkin_uiAccent();}
static bool inside(const EspInventoryRect& r,int x,int y){return x>=r.l&&x<r.r&&y>=r.t&&y<r.b;}
static bool equalRect(const TFT_eSPI& a,const TFT_eSPI& b,const EspInventoryRect& r){
    for(int y=r.t;y<r.b;++y)for(int x=r.l;x<r.r;++x)
        if(a.pixels[y*320+x]!=b.pixels[y*320+x])return false;
    return true;
}
static void draw(TFT_eSPI& lcd,const EspNativeGameplayPlayerState& p,unsigned f,unsigned prior,bool bright){
    const auto before=p;
    assert(EspInventoryUi_draw(&lcd,&p,f,prior,bright,false));
    assert(!live&&!lcd.open&&!memcmp(&before,&p,sizeof(p)));
}
int main(){
    for(unsigned i=0;i<20;++i){
        auto a=EspInventoryUi_rect(i),b=expectedRects[i];
        assert(a.l==b.l&&a.t==b.t&&a.r==b.r&&a.b==b.b);
    }
    for(int y=-1;y<=120;++y)for(int x=-1;x<=160;++x){
        unsigned e=255;
        if(x>=0&&x<160&&y>=0&&y<120)
            for(unsigned i=0;i<=10;++i)if(inside(expectedRects[i],x*2,y*2)){assert(e==255);e=i;}
        assert(EspInventoryUi_hit(x,y)==e);
    }
    EspNativeGameplayPlayerState p{};p.active=1;
    for(unsigned mask=0;mask<32;++mask){
        for(unsigned i=0;i<5;++i)p.inventory[i]=(mask&(1U<<i))?99:0;
        unsigned row=1;
        for(unsigned i=0;i<5;++i){
            assert(EspInventoryUi_legacyRow(&p,i)==(p.inventory[i]?row++:255));
            assert(EspInventoryUi_canUse(&p,i)==(i<3&&p.inventory[i]));
        }
        assert(EspInventoryUi_legacyRow(&p,5)==0&&EspInventoryUi_canUse(&p,5));
        assert(!EspInventoryUi_canUse(&p,6)&&EspInventoryUi_legacyRow(&p,6)==255);
    }
    TFT_eSPI zero,one,max,ref,regional;
    memset(p.inventory,0,5);draw(zero,p,5,255,true);
    memset(p.inventory,1,5);draw(one,p,5,255,true);
    memset(p.inventory,99,5);draw(max,p,5,255,true);
    for(unsigned i=0;i<5;++i){
        const auto q=expectedRects[11+i];
        assert(!equalRect(zero,one,q)&&!equalRect(one,max,q));
    }
    assert(equalRect(zero,max,expectedRects[5])); // no Notebook counter
    for(unsigned mask=0;mask<16;++mask){
        p.keys=0;draw(ref,p,5,255,true);
        p.keys=mask;draw(regional,p,5,255,true);
        for(unsigned i=0;i<4;++i)
            assert(equalRect(ref,regional,expectedRects[16+i])==!(mask&(1U<<i)));
        for(int y=0;y<240;++y)for(int x=0;x<320;++x){
            bool key=false;
            for(unsigned i=16;i<20;++i)key|=inside(expectedRects[i],x,y);
            if(!key)assert(ref.pixels[y*320+x]==regional.pixels[y*320+x]);
        }
    }
    p.keys=5;p.inventory[0]=0;p.inventory[1]=1;p.inventory[2]=99;p.inventory[3]=0;p.inventory[4]=99;
    for(theme=0;theme<3;++theme)for(unsigned old=0;old<6;++old){
        for(unsigned f=0;f<6;++f){
            draw(regional,p,old,255,true);
            unsigned bytes=regional.bytes;
            draw(regional,p,f,old,true);
            assert(regional.bytes-bytes<320U*240U*2U);
            draw(ref,p,f,255,true);
            assert(ref.pixels==regional.pixels);
            bytes=regional.bytes;
            draw(regional,p,f,f,false);
            assert(regional.bytes-bytes<320U*240U*2U);
            draw(ref,p,f,255,false);
            assert(ref.pixels==regional.pixels);
        }
    }
    const auto before=regional.pixels;
    const unsigned writes=regional.writes;
    failAlloc=true;assert(!EspInventoryUi_draw(&regional,&p,5,255,true,false));
    assert(!live&&regional.pixels==before&&regional.writes==writes);
    failAlloc=false;
    assert(!EspInventoryUi_draw(&regional,&p,6,255,true,false));
    assert(!EspInventoryUi_draw(&regional,&p,5,6,true,false));
    assert(regional.writes==writes&&pumps>0);
    puts("PASS INVENTORY production compositor: all 19200 touch positions, 32 ownership masks, 0/1/99 counters, 16 key masks, 3 themes, all regional/pulse pixel parity, exact scratch release, allocation refusal");
}
''')
    exe=tmp/"inventory-host"
    subprocess.run(["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror",
                    "-I",str(tmp),"-I",str(ROOT/"ESP32/include"),str(tmp/"renderer.cpp"),
                    str(tmp/"test.cpp"),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
