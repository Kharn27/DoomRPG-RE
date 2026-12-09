#include "esp_inventory_ui.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <cstring>
#include <cstdio>
#include "esp_native_crisp_font.h"
#include "esp_main_menu_skin.h"
#include "esp_audio_entrance_music.h"
#include "esp_level_up_ui.h"
#include "esp_inventory.generated.h"

namespace {
constexpr int W=320,H=240,B=5;
constexpr unsigned Pixels=W*B,Scratch=Pixels*2;
static_assert(sizeof(EspArsenalAsset::Block)==16U,"shared ROM ABI");
static_assert(sizeof(kInventoryBlocks)/sizeof(kInventoryBlocks[0])==48U,"inventory bands");
static_assert(Scratch==3200U,"bounded scratch");
static_assert(kInventoryPaletteCount==1U,"one global palette");
constexpr uint16_t Black=0x1082,Muted=0x9492;
bool overlaps(const EspInventoryRect& q,int top,int rows=B){
    return q.t<top+rows&&q.b>top;
}
uint16_t grey(uint16_t c){
    const unsigned r=(c>>11)*255U/31U,g=((c>>5)&63U)*255U/63U,b=(c&31U)*255U/31U;
    const unsigned v=((77U*r+150U*g+29U*b)>>8)*3U/5U;
    return (uint16_t)(((v>>3)<<11)|((v>>2)<<5)|(v>>3));
}
struct Band {
    uint16_t* p;
    int top,rows;
    void pixel(int x,int y,uint16_t c){
        if(x>=0&&x<W&&y>=top&&y<top+rows)p[(y-top)*W+x]=c;
    }
    void fill(EspInventoryRect q,uint16_t c){
        if(!overlaps(q,top,rows))return;
        for(int y=q.t>top?q.t:top;y<q.b&&y<top+rows;++y)
            for(int x=q.l;x<q.r;++x)pixel(x,y,c);
    }
    void dim(EspInventoryRect q){
        if(!overlaps(q,top,rows))return;
        for(int y=q.t>top?q.t:top;y<q.b&&y<top+rows;++y)
            for(int x=q.l;x<q.r;++x){
                auto& c=p[(y-top)*W+x];c=grey(c);
            }
    }
    void frame(EspInventoryRect q,uint16_t c){
        if(!overlaps(q,top,rows))return;
        fill({q.l,q.t,q.r,(int16_t)(q.t+2)},c);
        fill({q.l,(int16_t)(q.b-2),q.r,q.b},c);
        fill({q.l,(int16_t)(q.t+2),(int16_t)(q.l+2),(int16_t)(q.b-2)},c);
        fill({(int16_t)(q.r-2),(int16_t)(q.t+2),q.r,(int16_t)(q.b-2)},c);
    }
    void text(EspInventoryRect q,const char* s,unsigned scale,uint16_t color){
        if(!s||!*s)return;
        const int tw=(int)((strlen(s)*6U-1U)*scale),th=(int)(7U*scale);
        if(tw>q.r-q.l||th>q.b-q.t||!overlaps(q,top,rows))return;
        int x=q.l+(q.r-q.l-tw)/2;
        const int y=q.t+(q.b-q.t-th)/2;
        for(;*s;++s,x+=6*(int)scale){
            uint8_t rows[7];
            if(!crispRows(*s,rows))continue;
            for(int j=0;j<7;++j)for(int i=0;i<5;++i)if(rows[j]&(16U>>i))
                for(unsigned dy=0;dy<scale;++dy)for(unsigned dx=0;dx<scale;++dx)
                    pixel(x+i*(int)scale+(int)dx,y+j*(int)scale+(int)dy,color);
        }
    }
};
void shell(Band& b,unsigned page){
    const unsigned selected=page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY?ESP_INVENTORY_TAB_INV:
        page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS?ESP_INVENTORY_TAB_STATUS:ESP_INVENTORY_TAB_SYSTEM;
    for(unsigned i=ESP_INVENTORY_TAB_INV;i<=ESP_INVENTORY_TAB_SYSTEM;++i){
        const auto q=EspInventoryUi_rect(i);
        // Active tab keeps its original artwork, never a theme outline.
        if(i!=selected)b.dim(q);
    }
    if(page!=ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY){
        b.dim(EspInventoryUi_rect(ESP_INVENTORY_USE));
        b.fill({179,201,299,230},Black);
    }
}
void compose(Band& b,const EspNativeGameplayPlayerState& p,unsigned focus,bool bright){
    const uint16_t accent=EspMainMenuSkin_uiAccent(),ink=EspMainMenuSkin_uiInk();
    for(unsigned i=0;i<6U;++i){
        const auto q=EspInventoryUi_rect(i);
        if(!overlaps(q,b.top))continue;
        if(i<5U){
            const unsigned qty=EspInventoryUi_quantity(&p,i);
            if(!qty)b.dim(q);
            const auto counter=EspInventoryUi_rect(11U+i);
            b.fill(counter,Black);
            char digits[3]={(char)('0'+qty/10U),(char)('0'+qty%10U),0};
            b.text(counter,qty<10U?digits+1:digits,1U,qty?ink:Muted);
        }
        if(i==focus&&bright)b.frame(q,accent);
    }
    for(unsigned i=0;i<4U;++i)if(!(p.keys&(1UL<<i)))b.dim(EspInventoryUi_rect(16U+i));
    shell(b,ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY);
    if(!EspInventoryUi_canUse(&p,focus))b.dim(EspInventoryUi_rect(ESP_INVENTORY_USE));
    // Keep the approved steel button, replace only its central label plate.
    constexpr EspInventoryRect label={179,201,299,230};
    b.fill(label,Black);
    b.text(label,focus==ESP_INVENTORY_NOTEBOOK?"READ":"USE",2U,
           EspInventoryUi_canUse(&p,focus)?ink:Muted);
}
/* Central STATUS art is the actual already-linked LEVEL UP card region.
 * No duplication of its palette, payload, CRCs, or level-up event logic. */
void gauge(Band& b,EspInventoryRect q,uint32_t value,uint32_t max,uint16_t color){
    b.fill(q,0x0000);
    if(!max)return;
    const uint32_t bounded=value>max?max:value;
    q.r=(int16_t)(q.l+(uint64_t)(q.r-q.l)*bounded/max);
    b.fill(q,color);
}
void plate(Band& b,EspInventoryRect q,bool selected){
    b.fill(q,0x2945);
    b.frame(q,selected?EspMainMenuSkin_uiAccent():0x6b4d);
    b.fill({(int16_t)(q.l+3),(int16_t)(q.t+3),(int16_t)(q.r-3),(int16_t)(q.t+5)},0x9492);
    b.fill({(int16_t)(q.l+4),(int16_t)(q.b-5),(int16_t)(q.r-4),(int16_t)(q.b-3)},0x1082);
    b.fill({(int16_t)(q.l+6),(int16_t)(q.t+7),(int16_t)(q.l+10),(int16_t)(q.t+11)},0x9cd3);
    b.fill({(int16_t)(q.r-10),(int16_t)(q.t+7),(int16_t)(q.r-6),(int16_t)(q.t+11)},0x9cd3);
}
void statusBody(Band& b,const EspNativeGameplayPlayerState& p){
    const auto ink=EspMainMenuSkin_uiInk();
    const auto accent=EspMainMenuSkin_uiAccent();
    const unsigned hp=p.param1&255U,mhp=(p.param1>>8)&255U,ar=(p.param1>>16)&255U,mar=p.param1>>24;
    if(b.top<80){
        plate(b,{9,42,311,79},false);
        char s[32];
        snprintf(s,sizeof s,"LEVEL %u",(unsigned)p.level);
        b.text({14,46,105,59},s,1,ink);
        snprintf(s,sizeof s,"XP %lu/%lu",(unsigned long)p.currentXP,(unsigned long)p.nextLevelXP);
        b.text({106,46,306,54},s,1,ink);
        gauge(b,{109,55,300,58},p.currentXP,p.nextLevelXP,accent);
        const uint16_t healthColor=mhp&&hp*4U<=mhp?0xf800:0x8fea;
        snprintf(s,sizeof s,"HP %u/%u",hp,mhp);
        b.text({16,59,153,70},s,1,healthColor);
        gauge(b,{17,70,153,74},hp,mhp,healthColor);
        snprintf(s,sizeof s,"ARMOR %u/%u",ar,mar);
        b.text({167,59,304,70},s,1,0x5dff);
        gauge(b,{167,70,303,74},ar,mar,0x5dff);
    }else if(b.top<176){
        // Preserve the actual six LEVEL UP cards and baked MAX HP / MAX ARM
        // labels. Remove only the empty +delta sockets by sampling the same
        // card's adjacent dark interior; no separate image or event overlay.
        static const EspInventoryRect sockets[6]={{83,102,108,121},{175,102,201,121},{267,102,294,121},
                                                {83,148,108,167},{175,148,201,167},{267,148,294,167}};
        static const EspInventoryRect vals[6]={{29,103,108,119},{119,103,201,119},{211,103,294,119},
                                             {29,149,108,165},{119,149,201,165},{211,149,294,165}};
        for(unsigned i=0;i<6;++i){
            const auto d=sockets[i];
            if(overlaps(d,b.top,b.rows)){
                const int width=d.r-d.l;
                for(int y=d.t>b.top?d.t:b.top;y<d.b&&y<b.top+b.rows;++y){
                    uint16_t* row=b.p+(y-b.top)*W;
                    memmove(row+d.l,row+d.l-width-3,(size_t)width*sizeof(uint16_t));
                }
            }
            const auto q=vals[i];if(!overlaps(q,b.top,b.rows))continue;
            const unsigned v=i==0?mhp:i==1?mar:(unsigned)((p.param2>>(8U*(i-2)))&255U);
            char s[12];snprintf(s,sizeof s,"%u",v);
            b.text(q,s,2,ink);
        }
    }else{
        char s[24];snprintf(s,sizeof s,"CREDITS %lu",(unsigned long)p.credits);
        b.text({10,177,177,190},s,1,ink);
        b.text({179,177,222,190},"KEYS",1,Muted);
        static const uint16_t colors[]={0x07e0,0xffe0,0x051f,0xf800};
        for(unsigned i=0;i<4;++i){
            const int16_t x=(int16_t)(225+20*i);
            const EspInventoryRect q={x,178,(int16_t)(x+15),189};
            b.fill(q,p.keys&(1UL<<i)?colors[i]:0x4208);b.frame(q,0x8410);
        }
    }
}
void systemBody(Band& b,const EspHubHdSystemView& s){
    for(unsigned i=0;i<3;++i){
        const auto q=EspHubHd_systemRect(i);if(!overlaps(q,b.top,b.rows))continue;
        plate(b,q,s.selected==i);
        EspInventoryRect label={(int16_t)(q.l+14),(int16_t)(q.t+6),(int16_t)(q.r-14),(int16_t)(q.b-6)};
        if(i==2&&s.confirmExit)label.b=(int16_t)(q.t+25);
        b.text(label,s.labels[i],2,s.colors[i]);
        if(i==2&&s.confirmExit)b.text({36,(int16_t)(q.t+26),284,(int16_t)(q.b-4)},"UNSAVED CHANGES LOST",1,0xf800);
    }
}
}
int EspInventoryUi_draw(TFT_eSPI* display,const EspNativeGameplayPlayerState* p,
                        uint8_t focus,uint8_t prior,bool bright,bool dry){
    if(!p||p->active!=1U||focus>5U||(prior>5U&&prior!=ESP_INVENTORY_MISS)||
       (!dry&&(!display||display->width()!=W||display->height()!=H||!display->getSwapBytes())))return 0;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(!dry)return 0;
#endif
    const bool full=prior==ESP_INVENTORY_MISS,pulse=!full&&prior==focus;
    EspInventoryRect dirty[3];unsigned count=0;
    if(full)dirty[count++]={0,0,W,H};
    else{
        dirty[count++]=EspInventoryUi_rect(focus);
        if(!pulse){dirty[count++]=EspInventoryUi_rect(prior);dirty[count++]=EspInventoryUi_rect(ESP_INVENTORY_USE);}
    }
    const unsigned before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    auto* scratch=(uint16_t*)heap_caps_malloc(Scratch,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch||heap_caps_get_free_size(MALLOC_CAP_8BIT)<32768U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<16384U){
        if(scratch)heap_caps_free(scratch);
        Serial.printf("[INVENTORY] FALLBACK reason=heap free=%u\n",before);
        return 0;
    }
    const uint32_t start=micros();
    unsigned bands=0,expected=0,lcdBytes=0,windows=0;uint32_t fnv=2166136261U;
    bool ok=true;
    for(int top=0;top<H;top+=B){
        bool needed=false;
        for(unsigned j=0;j<count;++j)if(overlaps(dirty[j],top))needed=true;
        if(needed)++expected;
    }
    for(int top=0;ok&&top<H;top+=B){
        bool needed=false;
        for(unsigned j=0;j<count;++j)if(overlaps(dirty[j],top))needed=true;
        if(!needed)continue;
        const auto& q=kInventoryBlocks[top/B];
        ok=EspArsenalAsset::decode(q,kInventoryRom,sizeof(kInventoryRom),
                kInventoryPalettes,kInventoryPaletteCount,scratch,Pixels,Pixels)&&
           EspLevelUpUi_crc(scratch,Scratch)==q.crc;
        if(!ok)break;
        ++bands;
        Band b{scratch,top,B};compose(b,*p,focus,bright);
        for(unsigned j=0;j<count;++j){
            const auto rect=dirty[j];
            if(!overlaps(rect,top))continue;
            const int y=rect.t>top?rect.t:top,bottom=rect.b<top+B?rect.b:top+B;
            const int width=rect.r-rect.l;
            if(!dry){display->startWrite();display->setAddrWindow(rect.l,y,width,bottom-y);}
            for(int row=y;row<bottom;++row){
                uint16_t* pixels=scratch+(row-top)*W+rect.l;
                const uint8_t* bytes=(const uint8_t*)pixels;
                for(int k=0;k<width*2;++k){fnv^=bytes[k];fnv*=16777619U;}
                if(!dry)display->pushPixels(pixels,width);
            }
            if(!dry)display->endWrite();
            ++windows;lcdBytes+=width*(bottom-y)*2U;
        }
        if(!dry)EspEntranceMusic_pumpGameplay();
    }
    ok=ok&&bands==expected;
    heap_caps_free(scratch);
    Serial.printf("[INVENTORY] %s mode=%s dry=%u focus=%u prior=%u bright=%u keys=%lx use=%u bands=%u/%u FNV=%08lx scratch=%u freed=1 heap8=%u->%u us=%lu asset=ROM-index8 sdReads=0 residentRam=0 windows=%u lcdBytes=%u mutation=no turn=no\n",
        ok?"PASS":"FALLBACK",full?"full":pulse?"pulse":"regional",(unsigned)dry,(unsigned)focus,(unsigned)prior,
        (unsigned)bright,(unsigned long)(p->keys&15U),(unsigned)EspInventoryUi_canUse(p,focus),
        bands,expected,(unsigned long)fnv,Scratch,before,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned long)(micros()-start),windows,lcdBytes);
    return ok?1:0;
}
/* STATUS and SYSTEM consume the existing shell bands and no new asset pack.
 * STATUS needs one 8-row buffer for LEVEL UP; SYSTEM uses the 5-row scratch.
 * Use one full physical draw on page entry, preserving logical fallback. */
int EspHubHd_draw(TFT_eSPI* display,const EspNativeGameplayPlayerState* p,uint8_t page,
                 const EspHubHdSystemView* sys,bool dry){
    const bool status=page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS;
    if(!p||p->active!=1U||(!status&&(page!=ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM||!sys||sys->selected>=3U))||
       (!dry&&(!display||display->width()!=W||display->height()!=H||!display->getSwapBytes())))return 0;
    if(!status)for(unsigned i=0;i<3;++i)if(!sys->labels[i]||strlen(sys->labels[i])>20U)return 0;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(!dry)return 0;
#endif
    const unsigned scratchBytes=status?(unsigned)ESP_LU_BYTES:Scratch,before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    auto* scratch=(uint16_t*)heap_caps_malloc(scratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch||heap_caps_get_free_size(MALLOC_CAP_8BIT)<32768U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<16384U){
        if(scratch)heap_caps_free(scratch);
        Serial.printf("[HUB-HD] FALLBACK page=%u reason=heap free=%u\n",(unsigned)page,before);
        return 0;
    }
    const uint32_t start=micros();uint32_t fnv=2166136261U;unsigned bands=0,art=0,rowsDone=0;
    bool ok=true;
    for(int top=0;ok&&top<H;){
        int rows=B;
        if(top<40||top>=190){
            const auto& q=kInventoryBlocks[top/B];
            ok=EspArsenalAsset::decode(q,kInventoryRom,sizeof(kInventoryRom),
                kInventoryPalettes,kInventoryPaletteCount,scratch,Pixels,Pixels)&&EspLevelUpUi_crc(scratch,Scratch)==q.crc;
        }else if(status&&top>=80&&top<176){
            rows=ESP_LU_ROWS;
            ok=EspLevelUpUi_decodeArtworkBand(scratch,ESP_LU_PIXELS,(unsigned)top/ESP_LU_ROWS);
            if(ok)++art;
        }else{
            if(top+rows>190)rows=190-top;
            for(int i=0;i<rows*W;++i)scratch[i]=Black;
        }
        if(!ok)break;
        Band b{scratch,top,rows};
        if(top<40||top>=190)shell(b,page);
        else if(status)statusBody(b,*p);
        else systemBody(b,*sys);
        const uint8_t* bytes=(const uint8_t*)scratch;
        for(int i=0;i<rows*W*2;++i){fnv^=bytes[i];fnv*=16777619U;}
        if(!dry){
            display->startWrite();display->setAddrWindow(0,top,W,rows);
            for(int y=0;y<rows;++y)display->pushPixels(scratch+y*W,W);
            display->endWrite();EspEntranceMusic_pumpGameplay();
        }
        top+=rows;rowsDone+=rows;++bands;
    }
    heap_caps_free(scratch);
    ok=ok&&rowsDone==240U&&art==(status?12U:0U);
    Serial.printf("[HUB-HD] %s page=%s dry=%u rows=%u bands=%u reusedLevelUpBands=%u scratch=%u freed=1 heap8=%u->%u us=%lu FNV=%08lx newArtwork=0 sdReads=0 mutation=no turn=no\n",
        ok?"PASS":"FALLBACK",status?"status":"system",(unsigned)dry,rowsDone,bands,art,scratchBytes,before,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned long)(micros()-start),(unsigned long)fnv);
    return ok?1:0;
}
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
namespace {
CydTestResult setup(void*,uint8_t id){return id>=1U&&id<=6U&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;}
CydTestResult step(void*,uint8_t id){
    EspNativeGameplayPlayerState p{};p.active=1;
    if(id==1U){
        for(unsigned i=0;i<=ESP_INVENTORY_USE;++i){
            const auto r=EspInventoryUi_rect(i);
            if(EspInventoryUi_hit((r.l+1)/2,(r.t+1)/2)!=i||
               EspInventoryUi_hit((r.r-1)/2,(r.b-1)/2)!=i)return CYD_TEST_FAIL;
        }
        for(unsigned i=16;i<20;++i){
            const auto r=EspInventoryUi_rect(i);
            if(EspInventoryUi_hit((r.l+r.r)/4,(r.t+r.b)/4)!=ESP_INVENTORY_MISS)return CYD_TEST_FAIL;
        }
        return CYD_TEST_PASS;
    }
    auto draw=[&](uint8_t f,uint8_t prior,bool bright){
        const auto before=p;
        const unsigned heap=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        return EspInventoryUi_draw(nullptr,&p,f,prior,bright,true)&&
            !memcmp(&before,&p,sizeof(p))&&heap==heap_caps_get_free_size(MALLOC_CAP_8BIT);
    };
    if(id==2U){
        const unsigned quantities[]={0U,1U,99U};
        for(unsigned qty: quantities){
            memset(p.inventory,(int)qty,sizeof(p.inventory));
            for(unsigned s=0;s<6U;++s){
                if(EspInventoryUi_canUse(&p,s)!=(s==5U||(s<3U&&qty!=0U))||
                   !draw((uint8_t)s,ESP_INVENTORY_MISS,true))return CYD_TEST_FAIL;
            }
        }
    }else if(id==3U){
        for(unsigned mask=0;mask<16U;++mask){
            p.keys=mask;
            if(!draw(5,ESP_INVENTORY_MISS,true))return CYD_TEST_FAIL;
        }
    }else if(id==4U){
        p.inventory[1]=1;p.inventory[4]=99;p.keys=5;
        for(unsigned s=0;s<6U;++s){
            if(!draw((uint8_t)s,(uint8_t)((s+1U)%6U),true)||
               !draw((uint8_t)s,(uint8_t)s,false))return CYD_TEST_FAIL;
        }
    }else if(id==5U||id==6U){
        const unsigned page=id==5U?ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS:ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM;
        for(unsigned t=ESP_INVENTORY_TAB_INV;t<=ESP_INVENTORY_BACK;++t){
            const auto q=EspInventoryUi_rect(t);
            if(EspHubHd_hit(page,(q.l+q.r)/4,(q.t+q.b)/4)!=t)return CYD_TEST_FAIL;
        }
        const auto footer=EspInventoryUi_rect(ESP_INVENTORY_USE);
        if(EspHubHd_hit(page,(footer.l+footer.r)/4,(footer.t+footer.b)/4)!=ESP_INVENTORY_MISS)return CYD_TEST_FAIL;
        EspHubHdSystemView sys={{"SAVE","LOAD","EXIT TO MENU"},{0xffff,0xffff,0xffff},0,0};
        const unsigned heap=heap_caps_get_free_size(MALLOC_CAP_8BIT);
        for(unsigned i=0;i<3U;++i){
            p.param1=(i==0U?0U:38U)|(45U<<8)|(15U<<16)|(27U<<24);
            p.param2=i==2U?0xffffffffU:0x0e0d0c0bU;
            p.currentXP=i==2U?0xffffffffU:123U;p.nextLevelXP=i==2U?0U:456U;
            p.credits=i==2U?0xffffffffU:47U;p.keys=i==2U?15U:5U;
            p.level=i==2U?99U:3U;
            sys.selected=(uint8_t)i;sys.confirmExit=(i==2U);sys.labels[2]=i==2U?"EXIT TO MENU?":"EXIT TO MENU";
            const auto q=EspHubHd_systemRect(i);
            if(page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM&&
               EspHubHd_hit(page,(q.l+q.r)/4,(q.t+q.b)/4)!=ESP_HUB_HD_SYS_FIRST+i)return CYD_TEST_FAIL;
            const auto before=p;
            if(!EspHubHd_draw(nullptr,&p,(uint8_t)page,id==5U?nullptr:&sys,true)||
               memcmp(&before,&p,sizeof(p))||heap!=heap_caps_get_free_size(MALLOC_CAP_8BIT))return CYD_TEST_FAIL;
        }
    }else return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
int teardown(void*,uint8_t){return CydTestFixture_idle();}
}
extern const CydTestSuite cydTestInventoryUiSuite={"inventory_ui",6U,15000U,setup,step,teardown,"INVENTORY UI",CYD_TEST_RUNTIME_ONLY,nullptr};
#endif
