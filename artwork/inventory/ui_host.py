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
    # Verify the checked-in SYSTEM ROM exactly mirrors the frozen pack;
    # all expanded CRCs are independently recomputed before C++ runs.
    import base64, re, struct, zlib
    system=json.loads((ROOT/"artwork/system/pack.json").read_text())
    payload=base64.b64decode(system["data"],validate=True)
    header=(ROOT/"ESP32/include/esp_system_art.h").read_text()
    assert len(payload)==2665 and len(system["blocks"])==24 and len(system["palettes"])==3
    rom=header.split("kSystemRom[2665]={",1)[1].split("};",1)[0]
    assert bytes(int(v,16) for v in re.findall(r"0x([0-9a-f]{2})",rom))==payload
    end=0
    for i,(off,crc,stored) in enumerate(system["blocks"]):
        assert off==end and 0<stored<=112
        end=off+stored
        packed=g["decode"](payload[off:end],112)
        pal=system["palettes"][i//8]
        assert len(pal)==16
        rgb=struct.pack("<224H",*(pal[n] for v in packed for n in (v>>4,v&15)))
        assert zlib.crc32(rgb)==crc
        assert "{%d,0x%xU,224,%d,%d}"%(off,crc,stored,i//8) in header
    assert end==len(payload)
    for pal in system["palettes"]:
        assert "{"+",".join(map(str,pal))+"}" in header
    print("[SYSTEM-ROM-AUDIT] assets=3145 strips=24 CRC=24 palettes=3 exact-header=PASS")

    lu=runpy.run_path(str(ROOT/"ESP32/scripts/generate_level_up_rom.py"))
    lu["generate"](ROOT,tmp/"esp_level_up_rom.generated.h")
    # Compile the exact production LEVEL UP ROM decode leaf with real CRC
    # and shared LZ4 primitives, rather than a synthetic art fixture.
    flash=(ROOT/"ESP32/src/esp_level_up_ui_flash.cpp").read_text()
    start=flash.index('extern "C" int EspLevelUpUi_decodeArtworkBand(')
    stop=flash.index("\nint EspLevelUpUi_draw(",start)
    decode=flash[start:stop]
    # Exact unmodified compositor source; only external LCD/heap/clock/audio
    # adapters are replaced. No fake asset decoder or fake font.
    renderer=(ROOT/"ESP32/src/esp_inventory_ui.cpp").read_text()
    hub=(ROOT/"ESP32/src/esp_native_gameplay_hub.c").read_text()
    guard=hub.index("if (!EspInventoryUi_canUse(&before, slot))")
    assert guard<hub.index("EspNativeGameplayMonsterTurn_canRequestPassTurn()",guard)
    assert guard<hub.index("--after.inventory[slot]",guard)

    # Independently unpack the committed canonical BMP and compare the exact
    # native atlas cells with the renderer's immutable INDEX4 data.
    from PIL import Image
    with Image.open(ROOT/"sdroot/doomrpg/img/a.bmp") as font:
        assert font.size==(144,72) and font.mode=="P"
        chars=re.search(r'kSystemFontChars\[\]="([^"]+)"',renderer).group(1)
        packed=renderer.split("kSystemFontGlyphs[][60]={",1)[1].split("};",1)[0]
        actual=bytes(int(v,16) for v in re.findall(r"0x([0-9a-f]{2})",packed))
        expected=bytearray()
        for ch in chars:
            cell=ord(ch)-33
            for y in range(12):
                row=[font.getpixel((cell%16*9+x,cell//16*12+y)) for x in range(9)]+[0]
                expected.extend(row[x]*16+row[x+1] for x in range(0,10,2))
        assert actual==expected and len(actual)==60*len(chars)
    (tmp/"renderer.cpp").write_text(renderer)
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
    assert((n==3200U||n==4720U||n==5120U)&&!live);
    if(failAlloc)return nullptr;
    void* p=malloc(n);if(p)live=(unsigned)n;return p;
}
inline void heap_caps_free(void* p){assert(p&&(live==3200U||live==4720U||live==5120U));free(p);live=0;}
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
    with (tmp/"esp_level_up_ui.h").open("a") as out:
        out.write('\n#include "esp_level_up_rom.generated.h"\n#include "esp_level_up_index_lz4.h"\n'
                  'enum {ESP_LU_ROWS=8,ESP_LU_PIXELS=2560,ESP_LU_BYTES=5120,ESP_LU_BANDS=30};\n'
                  +decode.replace('extern "C" int','inline int',1)+"\n")
    (tmp/"test.cpp").write_text(r'''
#include "esp_inventory_ui.h"
#include "esp_main_menu_skin.h"
#include "TFT_eSPI.h"
#include "layout.h"
#include "esp_native_gameplay_hub_theme.h"
#include "esp_inventory.generated.h"
#include <cassert>
#include <cstring>
#include <cstdio>
bool failAlloc=false;
unsigned live=0,pumps=0;
static unsigned theme=0;
static uint32_t hostDeaths=0;
extern "C" uint32_t EspNativeGameplayPlayerDeath_count(void){return hostDeaths;}
extern "C" uint8_t EspMainMenuSkin_getTheme(void){return (uint8_t)theme;}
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
    EspNativeGameplayPlayerState p{};p.active=1;p.param1=20U|(30U<<8)|(8U<<16)|(15U<<24);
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
    // Two distinct touch edges: initial highlight does not arm READ; changing
    // slot arms the new target, never consumes the former. Footer stays valid.
    for(unsigned mask=0;mask<32;++mask){
        for(unsigned i=0;i<5;++i)p.inventory[i]=(mask&(1U<<i))?1:0;
        const auto before=p;
        for(uint8_t first=0;first<6;++first)for(uint8_t next=0;next<6;++next){
            uint8_t focus=5,armed=0;
            assert(EspInventoryUi_tap(&p,first,&focus,&armed)==ESP_INVENTORY_TAP_FOCUS);
            assert(focus==first&&armed==EspInventoryUi_canUse(&p,first));
            const bool confirm=first==next&&EspInventoryUi_canUse(&p,next);
            assert(EspInventoryUi_tap(&p,next,&focus,&armed)==
                   (confirm?ESP_INVENTORY_TAP_ACTIVATE:ESP_INVENTORY_TAP_FOCUS));
            assert(focus==next);
            if(confirm){
                assert(!armed);
                assert(EspInventoryUi_tap(&p,next,&focus,&armed)==ESP_INVENTORY_TAP_FOCUS);
            }
            assert(EspInventoryUi_tap(&p,ESP_INVENTORY_USE,&focus,&armed)==
                   (EspInventoryUi_canUse(&p,next)?ESP_INVENTORY_TAP_ACTIVATE:ESP_INVENTORY_TAP_IGNORE));
        }
        assert(!memcmp(&before,&p,sizeof(p)));
    }
    // Full HP blocks both medkits; sphere remains eligible with either
    // missing HP or armor. Exercise both touch confirmations and footer.
    for(unsigned mask=0;mask<8;++mask)
        for(unsigned hpFull=0;hpFull<2;++hpFull)
            for(unsigned armorFull=0;armorFull<2;++armorFull){
                p.param1=(hpFull?30U:29U)|(30U<<8)|((armorFull?15U:14U)<<16)|(15U<<24);
                for(unsigned i=0;i<3;++i)p.inventory[i]=(mask&(1U<<i))?1:0;
                for(uint8_t slot=0;slot<3;++slot){
                    const bool eligible=p.inventory[slot]&&(!hpFull||(slot==2&&!armorFull));
                    assert(EspInventoryUi_canUse(&p,slot)==eligible);
                    const auto before=p;
                    uint8_t focus=5,armed=0;
                    assert(EspInventoryUi_tap(&p,slot,&focus,&armed)==ESP_INVENTORY_TAP_FOCUS);
                    assert(armed==eligible);
                    assert(EspInventoryUi_tap(&p,slot,&focus,&armed)==
                           (eligible?ESP_INVENTORY_TAP_ACTIVATE:ESP_INVENTORY_TAP_FOCUS));
                    assert(EspInventoryUi_tap(&p,ESP_INVENTORY_USE,&focus,&armed)==
                           (eligible?ESP_INVENTORY_TAP_ACTIVATE:ESP_INVENTORY_TAP_IGNORE));
                    assert(!memcmp(&before,&p,sizeof(p)));
                }
            }
    p.param1=20U|(30U<<8)|(8U<<16)|(15U<<24);
    TFT_eSPI zero,one,max,ref,regional;
    memset(p.inventory,0,5);draw(zero,p,5,255,true);
    memset(p.inventory,1,5);draw(one,p,5,255,true);
    memset(p.inventory,99,5);draw(max,p,5,255,true);
    for(unsigned i=0;i<5;++i){
        const auto q=expectedRects[11+i];
        assert(!equalRect(zero,one,q)&&!equalRect(one,max,q));
    }
    assert(equalRect(zero,max,expectedRects[5])); // no Notebook counter
    p.keys=0;draw(ref,p,5,255,true);
    // Equal neutral pixels, including logo/chassis, for all unavailable cards.
    // The second slot's extra edge row repeats the canonical final row.
    const auto canonical=expectedRects[16];
    for(unsigned i=0;i<4;++i){
        const auto q=expectedRects[16+i];
        for(int y=0;y<q.b-q.t;++y)for(int x=0;x<q.r-q.l;++x){
            const auto v=ref.pixels[(q.t+y)*320+q.l+x];
            assert(v==ref.pixels[(canonical.t+std::min(y,21))*320+canonical.l+x]);
            assert((v>>11)==(v&31)); // neutral RGB565 red/blue
        }
    }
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
    // Every HD page uses precisely the same tab and BACK hitboxes.
    for(unsigned page: {2U,3U})for(int y=-1;y<=120;++y)for(int x=-1;x<=160;++x){
        unsigned e=255;
        if(x>=0&&x<160&&y>=0&&y<120){
            for(unsigned i=6;i<=9;++i)if(inside(expectedRects[i],x*2,y*2))e=i;
            if(page==3)for(unsigned i=0;i<3;++i){
                const int t=48+48*i;
                if(x*2>=20&&x*2<300&&y*2>=t&&y*2<t+40){assert(e==255);e=20+i;}
            }
        }
        assert(EspHubHd_hit(page,x,y)==e);
    }
    EspHubHdSystemView sys={{"SAVE","LOAD","EXIT TO MENU"},{0xffff,0xffff,0xffff},0,0};
    for(theme=0;theme<3;++theme){
        p.param1=38U|(45U<<8)|(15U<<16)|(27U<<24);
        p.param2=11U|(12U<<8)|(13U<<16)|(14U<<24);
        p.level=3;p.currentXP=123;p.nextLevelXP=456;p.credits=47;p.keys=5;
        const auto snapshot=p;
        draw(zero,p,5,255,true);
        const unsigned statusBytes=one.bytes;
        assert(EspHubHd_draw(&one,&p,2,nullptr));
        assert(one.bytes-statusBytes==153600U&&!live&&!memcmp(&p,&snapshot,sizeof p));
        const unsigned systemBytes=max.bytes;
        assert(EspHubHd_draw(&max,&p,3,&sys));
        assert(max.bytes-systemBytes==153600U&&!live&&!memcmp(&p,&snapshot,sizeof p));
        assert(equalRect(zero,one,expectedRects[9])&&equalRect(one,max,expectedRects[9]));
        assert(!equalRect(one,max,expectedRects[10])); // death count replaces blank STATUS footer
        assert(!equalRect(zero,one,expectedRects[6])&&!equalRect(one,max,expectedRects[7]));
        // The shared illuminated plate is always on, independent of page.
        // Only the baked glyph silhouettes within the label region may vary.
        const TFT_eSPI* pages[]={&zero,&one,&max};
        unsigned changed[3]={};
        uint16_t band[1600];
        for(unsigned block=0;block<8;++block){
            assert(EspArsenalAsset::decode(kInventoryBlocks[block],kInventoryRom,sizeof(kInventoryRom),
                       kInventoryPalettes,kInventoryPaletteCount,band,1600,1600));
            for(int y=block*5;y<(int)(block*5+5);++y)if(y>=3&&y<37){
                for(unsigned tab=0;tab<3;++tab)for(int x=0;x<100;++x){
                    const int pos=y*320+5+tab*105+x;
                    const bool label=y>=12&&y<27&&x>=12&&x<94;
                    const auto a=pages[tab]->pixels[pos];
                    const auto b=pages[(tab+1)%3]->pixels[pos];
                    const auto c=pages[(tab+2)%3]->pixels[pos];
                    assert(b==c);
                    if(!label)assert(a==b&&a==band[(y-block*5)*320+5+x]);
                    else if(a!=b)++changed[tab];
                }
            }
        }
        for(unsigned n:changed)assert(n>40U);
        p.param1=1U|(99U<<8)|(99U<<24);p.param2=0xffffffffU;p.currentXP=0xffffffffU;p.nextLevelXP=0;
        p.credits=0xffffffffU;p.keys=15;
        assert(EspHubHd_draw(&ref,&p,2,nullptr));
        const EspInventoryRect stats[4]={{60,99,152,114},{209,99,302,114},{60,142,152,157},{211,142,303,157}};
        for(const auto& q:stats)assert(!equalRect(one,ref,q));
        // Each param2 byte owns exactly one of the enlarged cards.
        for(unsigned i=0;i<4;++i){
            auto single=snapshot;single.param2^=(0xffU<<(8U*i));
            assert(EspHubHd_draw(&regional,&single,2,nullptr));
            for(unsigned j=0;j<4;++j)assert(equalRect(one,regional,stats[j])==(i!=j));
            assert(equalRect(one,regional,{0,40,320,80}));
            assert(equalRect(one,regional,{0,170,320,240}));
        }
        assert(!equalRect(one,ref,{98,50,137,71})&&!equalRect(one,ref,{186,50,220,61}));
        assert(!equalRect(one,ref,{267,50,301,61})&&!equalRect(one,ref,{78,174,303,185}));
        assert(equalRect(one,ref,{0,0,320,40})&&equalRect(one,ref,expectedRects[9]));
        assert(equalRect(one,ref,{169,200,311,210}));
        // Keys belong to inventory; changing them cannot affect STATUS.
        for(unsigned mask=0;mask<16U;++mask){
            p.keys=mask;assert(EspHubHd_draw(&regional,&p,2,nullptr));
            assert(ref.pixels==regional.pixels);
        }
        // Count is read-only and affects only its reserved numeral rectangle.
        for(uint32_t count: {1U,17U,UINT32_MAX}){
            hostDeaths=count;assert(EspHubHd_draw(&regional,&p,2,nullptr));
            assert(!equalRect(ref,regional,{169,211,311,231}));
            assert(equalRect(ref,regional,{0,0,320,211}));
            assert(equalRect(ref,regional,{0,231,320,240}));
            assert(EspHubHd_hit(2,120,110)==ESP_INVENTORY_MISS);
        }
        hostDeaths=0;
        // SYSTEM: all three source icons, dynamic captions, passive footer.
        for(unsigned i=0;i<3;++i){
            const int16_t y=(int16_t)(52+48*i);
            const EspInventoryRect icon={28,y,84,(int16_t)(y+32)};
            unsigned colors=0;const auto first=max.pixels[y*320+28];
            for(int yy=icon.t;yy<icon.b;++yy)for(int x=icon.l;x<icon.r;++x)
                colors+=max.pixels[yy*320+x]!=first;
            assert(colors>400U);
        }
        // Changing selection alone may recolor the old/new glyphs only.
        for(unsigned row=1;row<3;++row){
            auto v=sys;v.selected=(uint8_t)row;
            assert(EspHubHd_draw(&regional,&p,3,&v)&&!live);
            unsigned changed=0;
            for(int y=0;y<240;++y)for(int x=0;x<320;++x){
                if(max.pixels[y*320+x]==regional.pixels[y*320+x])continue;
                ++changed;
                const bool labelX=x>=100&&x<288;
                const int t=48+48*(int)row;
                assert(labelX&&((y>=54&&y<82)||(y>=t+6&&y<t+34)));
            }
            assert(changed>100U);
        }
        const char* labels[3][3]={{"SAVE?","SAVED","FAILED"},{"LOAD?","NO SAVE","FAILED"},{"EXIT TO MENU?","EXIT FAILED","EXIT TO MENU"}};
        for(unsigned row=0;row<3;++row)for(unsigned j=0;j<3;++j){
            auto v=sys;v.selected=(uint8_t)row;
            TFT_eSPI baseline=max;
            assert(EspHubHd_draw(&baseline,&p,3,&v)&&!live);
            v.labels[row]=labels[row][j];
            assert(EspHubHd_draw(&regional,&p,3,&v)&&!live);
            const int16_t t=(int16_t)(48+48*row);
            const EspInventoryRect caption={100,(int16_t)(t+6),288,(int16_t)(t+34)};
            if(row!=2||j!=2)assert(!equalRect(baseline,regional,caption));
            for(unsigned k=0;k<3;++k)if(k!=row){
                const int16_t ty=(int16_t)(48+48*k);
                assert(equalRect(baseline,regional,{100,(int16_t)(ty+6),288,(int16_t)(ty+34)}));
            }
            for(unsigned i=0;i<3;++i){
                const int16_t y=(int16_t)(52+48*i);
                assert(equalRect(max,regional,{28,y,84,(int16_t)(y+32)}));
            }
            assert(equalRect(max,regional,{0,0,320,40})&&equalRect(max,regional,expectedRects[9]));
        }
        for(int y=194;y<237;++y)for(int x=163;x<315;++x)
            assert(max.pixels[y*320+x]==0x1082);
        // The common BACK press affects exactly the footer button, not any
        // live player values, tab, adjacent footer, or body pixel.
        for(const auto* page : {&zero,&one,&max}){
            regional=*page;
            const auto priorBytes=regional.bytes;
            assert(EspHubHd_drawBack(&regional)&&!live);
            assert(regional.bytes-priorBytes==13072U);
            assert(!equalRect(*page,regional,expectedRects[9]));
            unsigned changed=0;
            uint32_t hash=2166136261U;
            for(int y=0;y<240;++y)for(int x=0;x<320;++x){
                const auto beforePixel=page->pixels[y*320+x];
                const auto afterPixel=regional.pixels[y*320+x];
                // Explicit independently specified sprite envelope; no writes
                // to surrounding chassis, other footer or live body pixels.
                bool face=false;
                if(y>=200&&y<=230){
                    const int d=y-200<230-y?y-200:230-y;
                    const int margin=d==0?7:d==1?5:d<6?6-d:0;
                    face=x>=8+margin&&x<156-margin;
                }
                if(!face)assert(beforePixel==afterPixel);
                else {
                    if(beforePixel!=afterPixel)++changed;
                    hash=(hash^(afterPixel&255U))*16777619U;
                    hash=(hash^(afterPixel>>8))*16777619U;
                }
            }
            // Offline RGB565 hashes pin the actual sprite, including the
            // dark textured interior, illuminated rim and glyph silhouettes.
            static const uint32_t expected[]={0x81aa7793U,0x29ab3e44U,0x01fab748U};
            assert(hash==expected[theme]&&changed>1000U);
        }
        sys.selected=2;sys.confirmExit=1;sys.labels[2]="EXIT TO MENU?";
        assert(EspHubHd_draw(&ref,&p,3,&sys));
        assert(!equalRect(ref,max,EspHubHd_systemRect(2))&&equalRect(ref,max,{0,0,320,40}));
        sys.selected=0;sys.confirmExit=0;sys.labels[2]="EXIT TO MENU";
    }
    failAlloc=true;assert(!EspHubHd_draw(&ref,&p,2,nullptr)&&!live);
    const auto backBefore=ref.pixels;
    const auto backWrites=ref.writes;
    assert(!EspHubHd_drawBack(&ref)&&!live&&ref.pixels==backBefore&&ref.writes==backWrites);
    failAlloc=false;
    assert(!EspHubHd_draw(&ref,&p,3,nullptr)&&!live);
    puts("PASS HUB HD STATUS/SYSTEM: actual INDEX4 art CRCs, live values, all touch coordinates, shared BACK, 16 passive key masks, three themes, confirmation display, scratch release");
    const auto before=regional.pixels;
    const unsigned writes=regional.writes;
    failAlloc=true;assert(!EspInventoryUi_draw(&regional,&p,5,255,true,false));
    assert(!live&&regional.pixels==before&&regional.writes==writes);
    failAlloc=false;
    assert(!EspInventoryUi_draw(&regional,&p,6,255,true,false));
    assert(!EspInventoryUi_draw(&regional,&p,5,6,true,false));
    assert(regional.writes==writes&&pumps>0);
    puts("PASS INVENTORY production compositor: all 19200 touch positions, 32 ownership masks, 1152 two-tap paths, identical neutral key faces, 0/1/99 counters, 16 key masks, 3 themes, all regional/pulse pixel parity, exact scratch release, allocation refusal");
    // Same selected slot, same label, ownership changes only its enabled state.
    // The disabled face may change, the chassis outside its chamfer must not.
    for(theme=0;theme<3;++theme){
        EspNativeGameplayPlayerState owned=p,empty=p;
        owned.inventory[0]=1;empty.inventory[0]=0;
        TFT_eSPI enabled,disabled;
        draw(enabled,owned,0,255,true);
        draw(disabled,empty,0,255,true);
        unsigned changed=0;
        for(int y=194;y<237;++y)for(int x=163;x<315;++x){
            bool face=false;
            if(y>=200&&y<=230){
                const int d=y-200<230-y?y-200:230-y;
                const int margin=d==0?7:d==1?5:d<6?6-d:0;
                face=x>=166+margin&&x<314-margin;
            }
            if(!face)assert(enabled.pixels[y*320+x]==disabled.pixels[y*320+x]);
            else if(enabled.pixels[y*320+x]!=disabled.pixels[y*320+x])++changed;
        }
        assert(changed>0U);
    }
    // Notebook uses exact shared shell geometry, with two distinct footer
    // targets. Check every possible touch including the center gap and edges.
    for(int y=-1;y<=120;++y)for(int x=-1;x<=160;++x){
        unsigned e=255;
        if(x>=0&&x<160&&y>=0&&y<120){
            for(unsigned i=6;i<=9;++i)if(inside(expectedRects[i],x*2,y*2))e=i;
            if(inside({163,194,239,237},x*2,y*2))e=ESP_NOTEBOOK_PREV;
            if(inside({241,194,315,237},x*2,y*2))e=ESP_NOTEBOOK_NEXT;
        }
        assert(EspNotebookUi_hit(x,y)==e);
    }
    std::array<uint16_t,160*120> logical{};
    for(int y=49;y<97;++y)for(int x=9;x<151;++x)
        logical[y*160+x]=((y-49)/12)&1?ESP_HUB_COLOR_PANEL:ESP_HUB_COLOR_BG;
    logical[49*160+9]=0xffff;
    logical[96*160+150]=0xf800;
    const auto witness=logical;
    for(theme=0;theme<3;++theme){
        TFT_eSPI first,middle,last,inventory;
        assert(EspNotebookUi_draw(&first,logical.data(),0,3,true)&&!live&&!first.open);
        assert(EspNotebookUi_draw(&middle,logical.data(),1,3,true)&&!live&&!middle.open);
        assert(EspNotebookUi_draw(&last,logical.data(),2,3,true)&&!live&&!last.open);
        assert(first.bytes==153600U&&middle.bytes==153600U&&last.bytes==153600U);
        assert(logical==witness);
        assert(first.pixels[72*320+70]==0xffff&&first.pixels[167*320+282]==0xf800);
        assert(!equalRect(first,middle,{163,194,239,237}));
        assert(equalRect(first,middle,{241,194,315,237}));
        assert(equalRect(middle,last,{163,194,239,237}));
        assert(!equalRect(middle,last,{241,194,315,237}));
        draw(inventory,p,5,255,true);
        assert(equalRect(first,inventory,{0,0,320,40}));
        assert(equalRect(first,inventory,expectedRects[9]));
        TFT_eSPI empty;
        assert(EspNotebookUi_draw(&empty,logical.data(),0,1,false)&&!live);
        assert(empty.pixels[72*320+70]!=0xffff);
        unsigned emptyInk=0;
        for(int y=72;y<160;++y)for(int x=70;x<296;++x)
            if(empty.pixels[y*320+x]==ESP_HUB_COLOR_IVORY)++emptyInk;
        assert(emptyInk>0U);
        const auto untouched=first.pixels;const auto count=first.writes;
        failAlloc=true;assert(!EspNotebookUi_draw(&first,logical.data(),0,3,true)&&!live);
        failAlloc=false;
        assert(!EspNotebookUi_draw(&first,logical.data(),3,3,true)&&!live);
        assert(first.pixels==untouched&&first.writes==count);
    }
    puts("PASS NOTEBOOK HD: 40 art CRCs, all touch coordinates, exact glyph source, shared shell, disabled boundaries, allocation refusal, three themes");
}
''')
    exe=tmp/"inventory-host"
    subprocess.run(["c++","-std=c++11","-O2","-Wall","-Wextra","-Werror",
                    "-DDOOMRPG_NOTEBOOK_HOST_TEST=1","-I",str(tmp),"-I",str(ROOT/"ESP32/include"),str(tmp/"renderer.cpp"),
                    str(tmp/"test.cpp"),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    route=tmp/"sys-touch-hd"
    subprocess.run(["cc","-std=c11","-O2","-Wall","-Wextra","-Werror",
                    "-DARDUINO=1","-DDOOMRPG_ESP32=1",
                    "-I",str(ROOT/"ESP32/test/oracles"),"-I",str(ROOT/"ESP32/include"),
                    str(ROOT/"ESP32/test/test_sys_touch.c"),
                    str(ROOT/"ESP32/src/esp_native_gameplay_save_touch.c"),"-o",str(route)],check=True)
    subprocess.run([str(route)],check=True)
