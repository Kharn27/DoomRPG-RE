#include "esp_inventory_ui.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <cstring>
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
bool overlaps(const EspInventoryRect& q,int top){
    return q.t<top+B&&q.b>top;
}
uint16_t grey(uint16_t c){
    const unsigned r=(c>>11)*255U/31U,g=((c>>5)&63U)*255U/63U,b=(c&31U)*255U/31U;
    const unsigned v=((77U*r+150U*g+29U*b)>>8)*3U/5U;
    return (uint16_t)(((v>>3)<<11)|((v>>2)<<5)|(v>>3));
}
struct Band {
    uint16_t* p;
    int top;
    void pixel(int x,int y,uint16_t c){
        if(x>=0&&x<W&&y>=top&&y<top+B)p[(y-top)*W+x]=c;
    }
    void fill(EspInventoryRect q,uint16_t c){
        if(!overlaps(q,top))return;
        for(int y=q.t>top?q.t:top;y<q.b&&y<top+B;++y)
            for(int x=q.l;x<q.r;++x)pixel(x,y,c);
    }
    void dim(EspInventoryRect q){
        if(!overlaps(q,top))return;
        for(int y=q.t>top?q.t:top;y<q.b&&y<top+B;++y)
            for(int x=q.l;x<q.r;++x){
                auto& c=p[(y-top)*W+x];c=grey(c);
            }
    }
    void frame(EspInventoryRect q,uint16_t c){
        if(!overlaps(q,top))return;
        fill({q.l,q.t,q.r,(int16_t)(q.t+2)},c);
        fill({q.l,(int16_t)(q.b-2),q.r,q.b},c);
        fill({q.l,(int16_t)(q.t+2),(int16_t)(q.l+2),(int16_t)(q.b-2)},c);
        fill({(int16_t)(q.r-2),(int16_t)(q.t+2),q.r,(int16_t)(q.b-2)},c);
    }
    void text(EspInventoryRect q,const char* s,unsigned scale,uint16_t color){
        const int tw=(int)((strlen(s)*6U-1U)*scale),th=(int)(7U*scale);
        if(tw>q.r-q.l||th>q.b-q.t||!overlaps(q,top))return;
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
    b.frame(EspInventoryUi_rect(ESP_INVENTORY_TAB_INV),accent);
    if(!EspInventoryUi_canUse(&p,focus))b.dim(EspInventoryUi_rect(ESP_INVENTORY_USE));
    // Keep the approved steel button, replace only its central label plate.
    constexpr EspInventoryRect label={179,201,299,230};
    b.fill(label,Black);
    b.text(label,focus==ESP_INVENTORY_NOTEBOOK?"READ":"USE",2U,
           EspInventoryUi_canUse(&p,focus)?ink:Muted);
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
        Band b{scratch,top};compose(b,*p,focus,bright);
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
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
namespace {
CydTestResult setup(void*,uint8_t id){return id>=1U&&id<=4U&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;}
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
    }else return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
int teardown(void*,uint8_t){return CydTestFixture_idle();}
}
extern const CydTestSuite cydTestInventoryUiSuite={"inventory_ui",4U,15000U,setup,step,teardown,"INVENTORY UI",CYD_TEST_RUNTIME_ONLY,nullptr};
#endif
