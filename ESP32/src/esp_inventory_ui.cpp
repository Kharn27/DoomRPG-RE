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
#include "esp_status.generated.h"
#include "esp_system_art.h"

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
// Every tab shares the illuminated INVENTORY steel plate. Preserve the
// original label silhouettes from the three immutable source tabs. Only the
// inset label ink responds to selection, never the outer metal or glow.
void shell(Band& b,unsigned page){
    const unsigned selected=page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY?0U:
        page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS?1U:2U;
    const uint16_t lit=EspMainMenuSkin_uiAccent(),idle=0xad55;
    for(int y=b.top;y<b.top+b.rows&&y<37;++y){
        if(y<3)continue;
        uint16_t* row=b.p+(y-b.top)*W;
        const uint16_t texture[3]={row[16],row[17],row[18]};
        for(int x=0;x<100;++x){
            const uint16_t source[3]={row[5+x],row[110+x],row[215+x]};
            const bool label=y>=12&&y<27&&x>=12&&x<94;
            const unsigned baseGreen=(source[0]>>5)&63U;
            // Remove the baked gold INVENTORY glyph before using this plate
            // under the other two labels. Sample adjacent unlettered texture.
            const uint16_t base=label&&baseGreen>18U?texture[(x+y)%3]:source[0];
            for(unsigned i=0;i<3U;++i){
                uint16_t color=base;
                const unsigned green=(source[i]>>5)&63U;
                if(label&&green>18U&&(source[i]>>11)>10U){
                    const uint16_t ink=i==selected?lit:idle;
                    const unsigned alpha=(green-18U)*2U>31U?31U:(green-18U)*2U;
                    const unsigned inv=31U-alpha;
                    color=(uint16_t)(((((base>>11)*inv+(ink>>11)*alpha)/31U)<<11)|
                         (((((base>>5)&63U)*inv+((ink>>5)&63U)*alpha)/31U)<<5)|
                         (((base&31U)*inv+(ink&31U)*alpha)/31U));
                }
                row[5+i*105+x]=color;
            }
        }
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
/* STATUS uses its dedicated, immutable INDEX4 artwork. The shell still
 * comes from INVENTORY; no additional framebuffer or runtime SD access. */
void gauge(Band& b,EspInventoryRect q,uint32_t value,uint32_t max,uint16_t color){
    b.fill(q,0x0000);
    if(!max)return;
    const uint32_t bounded=value>max?max:value;
    q.r=(int16_t)(q.l+(uint64_t)(q.r-q.l)*bounded/max);
    b.fill(q,color);
}
// Backward nibble expansion is safe in the caller's single RGB565 buffer.
bool decodeStatus(unsigned id,uint16_t* out,size_t pixels,size_t capacity){
    if(id>=34U||!out||pixels>capacity||!pixels||(pixels&1U))return false;
    const auto& q=kStatusBlocks[id];
    if(q.pixels!=pixels||q.palette>=5U||q.offset>sizeof(kStatusRom)||
       q.bytes>sizeof(kStatusRom)-q.offset)return false;
    auto* packed=reinterpret_cast<uint8_t*>(out);
    if(!EspUiAssetBlock::decode(kStatusRom,sizeof(kStatusRom),q.offset,
          size_t(q.offset)+q.bytes,packed,pixels/2U,capacity*2U))return false;
    const auto* palette=kStatusPalettes[q.palette];
    for(size_t i=pixels;i!=0;){
        --i;
        const uint8_t v=packed[i/2U];
        out[i]=palette[(i&1U)?v&15U:v>>4];
    }
    return EspLevelUpUi_crc(out,pixels*2U)==q.crc;
}
// 3x5 digits only for ratios that cannot fit the shared 5x7 face.
// Long XP values retain exact decimal digits on two lines, not rounded K/M.
void tinyNumber(Band& b,EspInventoryRect q,const char* s,uint16_t ink){
    static const uint16_t glyphs[]={0x7b6f,0x2492,0x73e7,0x73cf,0x5bc9,
                                   0x79cf,0x79ef,0x7249,0x7bef,0x7bcf,0x12a4};
    const int width=int(strlen(s))*4-1;
    if(width<=0||width>q.r-q.l||q.b-q.t<5||!overlaps(q,b.top,b.rows))return;
    int x=q.l+(q.r-q.l-width)/2;
    const int y=q.t+(q.b-q.t-5)/2;
    for(;*s;++s,x+=4){
        const unsigned n=*s=='/'?10U:unsigned(*s-'0');
        if(n>10U)continue;
        for(int j=0;j<5;++j)for(int i=0;i<3;++i)
            if(glyphs[n]&(1U<<(14-j*3-i)))b.pixel(x+i,y+j,ink);
    }
}
void statusRatio(Band& b,EspInventoryRect q,uint32_t now,uint32_t max,uint16_t ink){
    char s[24];
    snprintf(s,sizeof s,"%lu/%lu",(unsigned long)now,(unsigned long)max);
    if(strlen(s)*6U-1U<=unsigned(q.r-q.l)){b.text(q,s,1,ink);return;}
    if(strlen(s)*4U-1U<=unsigned(q.r-q.l)){tinyNumber(b,q,s,ink);return;}
    // The XP socket is 39 x 11: both uint32 decimal values fit exactly.
    const int16_t middle=(int16_t)(q.t+5);
    snprintf(s,sizeof s,"%lu",(unsigned long)now);
    tinyNumber(b,{q.l,q.t,q.r,middle},s,ink);
    snprintf(s,sizeof s,"%lu",(unsigned long)max);
    tinyNumber(b,{q.l,(int16_t)(middle+1),q.r,q.b},s,ink);
}
void statusBody(Band& b,const EspNativeGameplayPlayerState& p){
    const auto ink=EspMainMenuSkin_uiInk();
    const auto accent=EspMainMenuSkin_uiAccent();
    const unsigned hp=p.param1&255U,mhp=(p.param1>>8)&255U,ar=(p.param1>>16)&255U,mar=p.param1>>24;
    const uint16_t healthColor=mhp&&hp*4U<=mhp?0xf800:0x8fea;
    if(b.top<80){
        char s[12];snprintf(s,sizeof s,"%u",(unsigned)p.level);
        b.text({22,61,52,72},s,1,ink);
        statusRatio(b,{98,50,137,61},p.currentXP,p.nextLevelXP,ink);
        gauge(b,{70,65,137,71},p.currentXP,p.nextLevelXP,accent);
        statusRatio(b,{186,50,220,61},hp,mhp,healthColor);
        gauge(b,{153,65,221,71},hp,mhp,healthColor);
        statusRatio(b,{267,50,301,61},ar,mar,0x5dff);
        gauge(b,{236,65,302,71},ar,mar,0x5dff);
    }else if(b.top<170){
        // HP/MAX HP and armor/MAX ARM already appear in the live ratios.
        // Four enlarged cards retain the original param2 byte ordering.
        static const EspInventoryRect vals[4]={{60,99,152,114},{209,99,302,114},
                                             {60,142,152,157},{211,142,303,157}};
        for(unsigned i=0;i<4;++i){
            const auto q=vals[i];if(!overlaps(q,b.top,b.rows))continue;
            const unsigned v=(unsigned)((p.param2>>(8U*i))&255U);
            char s[12];snprintf(s,sizeof s,"%u",v);
            b.text(q,s,2,ink);
        }
    }else{
        char s[12];snprintf(s,sizeof s,"%lu",(unsigned long)p.credits);
        b.text({78,174,303,185},s,1,ink);
    }
}
bool statusFooter(Band& b,const EspNativeGameplayPlayerState& p,uint16_t* workspace){
    b.fill({169,200,311,234},Black);
    b.text({169,200,311,210},"ACCESS KEYS",1,EspMainMenuSkin_uiInk());
    for(unsigned i=0;i<4;++i){
        const int16_t x=(int16_t)(171+34*i);
        const EspInventoryRect q={x,211,(int16_t)(x+34),231};
        if(!overlaps(q,b.top,b.rows))continue;
        if(!decodeStatus(30U+i,workspace,680,960))return false;
        for(int y=q.t>b.top?q.t:b.top;y<q.b&&y<b.top+b.rows;++y)
            memcpy(b.p+(y-b.top)*W+q.l,workspace+(y-q.t)*34,34U*sizeof(uint16_t));
        if(!(p.keys&(1UL<<i)))b.dim(q);
    }
    return true;
}
// Three independent source icons. A single 448-byte stack strip is
// decoded and CRC-checked before copying its intersecting scanlines.
bool systemBody(Band& b,const EspHubHdSystemView& s){
    for(unsigned i=0;i<3U;++i){
        const auto q=EspHubHd_systemRect(i);if(!overlaps(q,b.top,b.rows))continue;
        const uint16_t edge=i==2?0xb104:0x9a83;
        const uint16_t light=i==2?0xfa28:0xfcc6;
        // Shared chamfered plate; no second full-screen artwork.
        for(int y=q.t;y<q.b;++y){
            const int d=y-q.t<q.b-1-y?y-q.t:q.b-1-y;
            const int inset=d<4?4-d:0;
            const int16_t l=(int16_t)(q.l+inset),r=(int16_t)(q.r-inset);
            const uint16_t rim=d==0?(y==q.t?0xce38:0x4208):
                d==1?edge:d==2?light:d==3?0x3186:
                (y<q.t+10?0x2945:y>=q.b-9?0x0861:0x10a2);
            b.fill({l,(int16_t)y,r,(int16_t)(y+1)},rim);
            if(d>=3){
                b.pixel(l,y,edge);b.pixel(l+1,y,light);
                b.pixel(r-2,y,edge);b.pixel(r-1,y,0x4208);
            }
        }
        // Four tiny steel fasteners in the shared plate, outside artwork
        // and captions; retain distinct warm/red industrial accents.
        for(int y=q.t+7;y<q.b-5;y+=24){
            for(int x=q.l+4;x<q.r-2;x+=q.r-q.l-9){
                b.fill({(int16_t)x,(int16_t)y,(int16_t)(x+3),(int16_t)(y+3)},0x4228);
                b.pixel(x,y,0xb596);b.pixel(x+1,y+1,0x8c71);
                b.pixel(x+2,y+2,0x0841);
            }
        }
        // Hazard-stripe divider, not a new texture.
        for(int y=q.t+7;y<q.b-7;++y){
            b.pixel(87,y,((y-q.t)/3)&1?0x2945:light);
            b.pixel(88,y,((y-q.t)/3)&1?0x2945:edge);
        }
        const int16_t t=(int16_t)(q.t+4);
        uint16_t strip[224];
        for(unsigned j=0;j<8U;++j){
            const int16_t y=(int16_t)(t+4*j);
            if(!overlaps({28,y,84,(int16_t)(y+4)},b.top,b.rows))continue;
            const auto& a=kSystemBlocks[i*8+j];
            auto* packed=reinterpret_cast<uint8_t*>(strip);
            if(a.pixels!=224U||a.palette!=i||
               !EspUiAssetBlock::decode(kSystemRom,sizeof(kSystemRom),a.offset,
                size_t(a.offset)+a.bytes,packed,112U,sizeof(strip)))return false;
            for(unsigned k=224U;k!=0;){--k;const uint8_t v=packed[k/2U];
                strip[k]=kSystemPalettes[i][(k&1U)?v&15U:v>>4];}
            if(EspLevelUpUi_crc(strip,sizeof(strip))!=a.crc)return false;
            for(int row=0;row<4;++row)for(int x=0;x<56;++x)
                b.pixel(28+x,y+row,strip[row*56+x]);
        }
        const EspInventoryRect field={92,(int16_t)(q.t+5),292,(int16_t)(q.b-5)};
        b.fill(field,0x6b6d);
        b.fill({93,(int16_t)(q.t+6),291,(int16_t)(q.b-6)},0x2104);
        b.fill({94,(int16_t)(q.t+7),290,(int16_t)(q.b-7)},0x0841);
        b.fill({94,(int16_t)(q.t+7),290,(int16_t)(q.t+8)},0x39c7);
        b.fill({94,(int16_t)(q.b-8),290,(int16_t)(q.b-7)},0x2104);
        // Keep all action plates lit; only a small selection marker and
        // live caption respond to state. Never change the save owner.
        if(s.selected==i){
            const uint16_t accent=EspMainMenuSkin_uiAccent();
            b.fill({94,(int16_t)(q.t+8),97,(int16_t)(q.b-8)},accent);
            b.fill({98,(int16_t)(q.b-6),286,(int16_t)(q.b-5)},accent);
        }
        EspInventoryRect label={100,(int16_t)(q.t+6),288,(int16_t)(q.b-6)};
        if(i==2&&s.confirmExit)label.b=(int16_t)(q.t+24);
        b.text(label,s.labels[i],2,s.colors[i]);
        if(i==2&&s.confirmExit)b.text({100,(int16_t)(q.t+24),288,(int16_t)(q.b-4)},"UNSAVED CHANGES LOST",1,0xf800);
    }
    return true;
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
// BACK feedback is a physical-only repaint of the common immutable button.
int EspHubHd_drawBack(TFT_eSPI* display,bool dry){
    if(!dry&&(!display||display->width()!=W||display->height()!=H||!display->getSwapBytes()))return 0;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(!dry)return 0;
#endif
    const auto q=EspInventoryUi_rect(ESP_INVENTORY_BACK);
    const unsigned before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    auto* scratch=(uint16_t*)heap_caps_malloc(Scratch,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch||heap_caps_get_free_size(MALLOC_CAP_8BIT)<32768U||
       heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<16384U){
        if(scratch)heap_caps_free(scratch);
        return 0;
    }
    const uint16_t accent=EspMainMenuSkin_uiAccent();
    bool ok=true;unsigned bytes=0;
    for(int top=q.t/B*B;ok&&top<q.b;top+=B){
        const auto& a=kInventoryBlocks[top/B];
        ok=EspArsenalAsset::decode(a,kInventoryRom,sizeof(kInventoryRom),
             kInventoryPalettes,kInventoryPaletteCount,scratch,Pixels,Pixels)&&
             EspLevelUpUi_crc(scratch,Scratch)==a.crc;
        if(!ok)break;
        const int first=top>q.t?top:q.t,last=top+B<q.b?top+B:q.b;
        if(!dry){display->startWrite();display->setAddrWindow(q.l,first,q.r-q.l,last-first);}
        for(int y=first;y<last;++y){
            auto* row=scratch+(y-top)*W+q.l;
            for(int x=q.l;x<q.r;++x){
                auto& c=row[x-q.l];
                // The approved 320x240 artwork has a chamfered inner
                // BACK face. Never tint its surrounding steel, bevel,
                // or background. Feather the light INSIDE the face.
                if(y<204||y>=226)continue;
                const int dy=y-204<225-y?y-204:225-y;
                const int inset=dy<4?4-dy:0;
                const int left=13+inset,right=149-inset;
                if(x<left||x>=right)continue;
                const int dx=x-left<right-1-x?x-left:right-1-x;
                const int d=dx<dy?dx:dy;
                const unsigned fade=d>=3?4U:(unsigned)(d+1);
                const unsigned green=(c>>5)&63U;
                // Bright original lettering/arrow gets a stronger glow;
                // dark textured metal receives a softer themed backlight.
                const unsigned strength=green>18U?28U:12U;
                const unsigned a=strength*fade/4U;
                const unsigned inv=31U-a;
                c=(uint16_t)(((((c>>11)*inv+(accent>>11)*a)/31U)<<11)|
                    (((((c>>5)&63U)*inv+((accent>>5)&63U)*a)/31U)<<5)|
                    (((c&31U)*inv+(accent&31U)*a)/31U));
            }
            if(!dry)display->pushPixels(row,q.r-q.l);
            bytes+=(q.r-q.l)*2U;
        }
        if(!dry){display->endWrite();EspEntranceMusic_pumpGameplay();}
    }
    heap_caps_free(scratch);
    Serial.printf("[HUB-BACK] %s paint=region bytes=%u heap8=%u->%u dry=%u\n",
        ok?"PASS":"FALLBACK",bytes,before,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned)dry);
    return ok&&bytes==13072U;
}
/* STATUS and SYSTEM share the original INVENTORY shell. STATUS uses the
 * same 5-row body band plus a bounded key sprite workspace (5120 B total). */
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
        }else if(status&&top>=40&&top<190){
            ok=decodeStatus((unsigned)(top-40)/5U,scratch,Pixels,Pixels);
            if(ok)++art;
        }else{
            if(top+rows>190)rows=190-top;
            for(int i=0;i<rows*W;++i)scratch[i]=Black;
        }
        if(!ok)break;
        Band b{scratch,top,rows};
        if(top<40||top>=190){
            shell(b,page);
            if(status&&top>=190&&!statusFooter(b,*p,scratch+Pixels)){ok=false;break;}
            if(!status&&top>=190)b.fill({163,194,315,237},Black);
        }else if(status)statusBody(b,*p);
        else if(!systemBody(b,*sys)){ok=false;break;}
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
    ok=ok&&rowsDone==240U&&art==(status?30U:0U);
    Serial.printf("[HUB-HD] %s page=%s dry=%u rows=%u bands=%u statusArtBands=%u scratch=%u freed=1 heap8=%u->%u us=%lu FNV=%08lx statusArtworkBytes=%u systemArtworkBytes=%u sdReads=0 mutation=no turn=no\n",
        ok?"PASS":"FALLBACK",status?"status":"system",(unsigned)dry,rowsDone,bands,art,scratchBytes,before,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned long)(micros()-start),(unsigned long)fnv,status?kStatusArtworkBytes:0U,status?0U:kSystemArtworkBytes);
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
