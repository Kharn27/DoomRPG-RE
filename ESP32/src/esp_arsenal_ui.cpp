#include "esp_arsenal_ui.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <cstdio>
#include <cstring>
#include "esp_native_crisp_font.h"
#include "esp_native_gameplay_combat_math.h"
#include "esp_audio_entrance_music.h"
#include "esp_level_up_ui.h" // shared read-only IEEE CRC32 implementation
#include "esp_arsenal_focus.generated.h"
namespace {
constexpr int W=320,H=240,B=5;
constexpr unsigned BandBytes=W*B*2,ArtBytes=50*19*2,Scratch=BandBytes+ArtBytes;
static_assert(Scratch==5100U,"bounded scratch");
constexpr uint16_t Ivory=0xffbd,Gold=0xff20,Red=0xf904,Green=0x8fe0;
const char* const files[12]={"pistol","shotgun","super_shotgun","chaingun","rocket_launcher","plasma_gun","bfg9000","axe","extinguisher","hellhound_collar","cerberus_collar","demon_wolf_collar"};
const char* const labels[12]={"PISTOL","SHOTGUN","SUPER SHOTGUN","CHAINGUN","ROCKET LAUNCHER","PLASMA GUN","BFG 9000","AXE","EXTINGUISHER","HELLHOUND COLLAR","CERBERUS COLLAR","DEMON WOLF COLLAR"};
const uint32_t baseCrc[48]={0x5c816996U,0xcad82334U,0x4e5f5664U,0x98c94dddU,0xb236a6f9U,0xc2f11f59U,0x5194f3c8U,0x9a91ba1aU,0x1a3399f4U,0xb91318b3U,0x0555d68aU,0x0612ab84U,0x6005c837U,0x36263d88U,0x844751bcU,0x33f3e399U,0xf2caa427U,0x1c0b445eU,0xe6cf3b1dU,0xf413038eU,0x56c2608eU,0xb31e1678U,0x96b28a81U,0x0adf65f0U,0xddc0cb75U,0x69af656cU,0x5b7f6053U,0x5c2a6597U,0xc0d97f6fU,0x7c74ab23U,0xe539704eU,0xd7be49c3U,0xeeabc56bU,0xec90ba08U,0xea53734cU,0x147f63a0U,0xdd79b916U,0x873a6e34U,0x32159af6U,0xca8a9c43U,0x48d91a90U,0x38d57e98U,0x0008d308U,0xc6a750a4U,0x39e9a768U,0x7a7db8c9U,0x7afdbf35U,0xc84fa579U};
const uint32_t artCrc[12]={0x3bdddaa9U,0xb6018deaU,0x79a7e315U,0x1e328a2eU,0x9bfed859U,0xfae944ffU,0xaba02603U,0xb5c1f5cfU,0x56c3b4c7U,0xcd9fa6b6U,0xb1354d6bU,0xe787e44cU};
uint32_t crc(const void* ptr,unsigned n){return EspLevelUpUi_crc(ptr,n);}
// Every production and runner block uses the same P5 primitive; base CRCs are reconstructed, detail CRCs remain exact.
static_assert(sizeof(EspArsenalAsset::Block)==16U,"ROM descriptor ABI");
static_assert(sizeof(kArsenalBlocks)/sizeof(kArsenalBlocks[0])==60U,"ROM block count");
bool decodeBlock(unsigned index,uint16_t* out,unsigned pixels){
    if(index>=60U)return false;
    const auto& q=kArsenalBlocks[index];
    return EspArsenalAsset::decode(q,kArsenalRom,sizeof(kArsenalRom),
             kArsenalPalettes,kArsenalPaletteCount,out,pixels,pixels) &&
           crc(out,pixels*2U)==q.crc;
}
uint16_t grey(uint16_t c){
    unsigned v=(((c>>11)*77U+((c>>5)&63U)*75U+(c&31U)*29U)>>8)*3U/5U;
    return (uint16_t)((v<<11)|(v<<6)|v);
}
// A few source icons were already grey in the concept art. Give their owned
// versions a restrained material tint, without changing the source art files.
uint16_t ownedTint(uint16_t c,unsigned slot){
    if(slot!=2U&&slot!=7U&&slot!=8U&&slot!=10U)return c;
    unsigned r=c>>11,g=(c>>5)&63U,b=c&31U;
    if(r<6U||g<10U||b<5U||r>g/2U+4U||b>r+5U||r>b+5U)return c;
    if(slot==8U){r=r+8U>31U?31U:r+8U;g=g*3U/4U;b=b/2U;}
    else if(slot==7U){r=r+3U>31U?31U:r+3U;b=b*3U/4U;}
    else{g=g+5U>63U?63U:g+5U;b=b+3U>31U?31U:b+3U;}
    return (uint16_t)((r<<11)|(g<<5)|b);
}
struct Band {
    uint16_t* p;int top,left,width,rows;
    bool contains(int x,int y)const{return x>=left&&x<left+width&&y>=top&&y<top+rows;}
    uint16_t& at(int x,int y){return p[(y-top)*width+x-left];}
    void pixel(int x,int y,uint16_t c){if(contains(x,y))at(x,y)=c;}
    void box(int x,int y,int w,int h,uint16_t c){for(int yy=y;yy<y+h;++yy)if(yy>=top&&yy<top+rows)for(int xx=x;xx<x+w;++xx)pixel(xx,yy,c);}
    void text(int x,int y,const char* s,uint16_t color){
        for(;*s;++s,x+=6){uint8_t rows[7];if(!crispRows(*s,rows))continue;
            for(int j=0;j<7;++j)for(int i=0;i<5;++i)if(rows[j]&(16U>>i))pixel(x+i,y+j,color);}
    }
    void center(int l,int w,int y,const char* s,uint16_t c){
        const int tw=(int)strlen(s)*6-1;if(tw<=w)text(l+(w-tw)/2,y,s,c);
    }
};
bool intersects(const Band& b,int x,int y,int w,int h){return b.top<y+h&&b.top+b.rows>y&&b.left<x+w&&b.left+b.width>x;}
void compose(Band& b,const EspNativeGameplayPlayerState& p,unsigned focus,const uint16_t* art,int ah){
    const unsigned slot=EspArsenalUi_slotForWeapon(focus);
    for(unsigned s=0;s<12U;++s){
        int x,y,h;EspArsenalUi_bounds(s,&x,&y,&h);
        if(!intersects(b,x,y,59,h))continue;
        const bool owned=(p.weapons&(1U<<EspArsenalUi_weaponForSlot(s)))!=0;
        for(int yy=y+3;yy<y+23;++yy)if(yy>=b.top&&yy<b.top+b.rows)
            for(int xx=x+3;xx<x+56;++xx)if(b.contains(xx,yy)){
                uint16_t& c=b.at(xx,yy);
                c=owned?ownedTint(c,s):grey(c);
            }
        if(s==slot){
            b.box(x+2,y,55,2,Gold);b.box(x+2,y+h-2,55,2,Gold);
            b.box(x,y+2,2,h-4,Gold);b.box(x+57,y+2,2,h-4,Gold);
        }
    }
    const EspNativeGameplayWeaponSpec* spec=EspNativeGameplayCombatMath_weapon(focus);
    // Original Combat_init rows for dog familiars, not fabricated damage rolls.
    static const uint8_t dogMin[]={5,8,15},dogMax[]={9,12,18};
    const unsigned lo=spec?spec->strMin:dogMin[focus-9U];
    const unsigned hi=spec?spec->strMax:dogMax[focus-9U];
    const unsigned ammo=spec?spec->ammoType:5U;
    const unsigned usage=spec?spec->ammoUsage:0U;
    unsigned hp=p.param1&255U,maxhp=(p.param1>>8)&255U;
    unsigned pct=maxhp?hp*100U/maxhp:0U;if(pct>100U)pct=100U;
    char str[24];unsigned total=0;for(unsigned i=0;i<5;++i)total+=p.ammo[i];
    snprintf(str,sizeof(str),"%u",total);b.center(173,37,14,str,Gold);
    snprintf(str,sizeof(str),"%lu",(unsigned long)p.credits);b.center(228,32,14,str,Gold);
    b.center(267,19,10,"HP",Ivory);
    snprintf(str,sizeof(str),"%u%%",pct);b.center(287,32,6,str,Red);
    b.box(287,17,31,5,0x4208);b.box(287,17,(int)(31U*pct/100U),5,Green);
    b.center(207,104,40,labels[slot],Red);
    const bool owned=(p.weapons&(1U<<focus))!=0;
    for(int y=55;y<94;++y)if(y>=b.top&&y<b.top+b.rows)
        for(int x=208;x<311;++x)if(b.contains(x,y)){
            uint16_t c=art[((y-55)*ah/39)*50+(x-208)*50/103];
            b.pixel(x,y,owned?ownedTint(c,slot):grey(c));
        }
    b.box(210,100,101,11,0x2104);b.text(211,101,"BASE STR",Ivory);
    snprintf(str,sizeof(str),"%u-%u",lo,hi);b.center(262,45,101,str,Gold);
    if(focus==0U)b.center(276,34,113,"--",Gold);
    else{snprintf(str,sizeof(str),"%u/99",(unsigned)p.ammo[ammo]);b.center(274,37,113,str,Gold);}
    // Never present internal rangeMin/rangeMax as maximum distance.
    // attackLoops is the original wpinfo attack cadence, not guaranteed hits.
    b.box(210,124,101,12,0x2104);b.text(211,126,"ATTACKS",Ivory);
    snprintf(str,sizeof(str),"%u",spec?(unsigned)spec->attackLoops:1U);
    b.center(262,45,126,str,Gold);
    b.center(211,98,145,owned?"AVAILABLE":"NOT OWNED",owned?Green:Ivory);
    if(p.weapon==focus)b.center(211,98,156,"EQUIPPED",Gold);
    else b.center(211,98,156,owned?"SELECT TO EQUIP":"UNAVAILABLE",Ivory);
    if(spec&&usage){snprintf(str,sizeof(str),"COST %u",usage);b.center(211,98,167,str,Ivory);}
    else if(focus>=9U)b.center(211,98,167,"FAMILIAR HP",Ivory);
    else b.center(211,98,167,"NO AMMO COST",Ivory);
    if(!owned){b.box(52,214,119,15,0x39e7);b.center(52,119,218,"NOT OWNED",Ivory);}
}
}
int EspArsenalUi_draw(TFT_eSPI* display,const EspNativeGameplayPlayerState* p,uint8_t focus,uint8_t prior,bool dry){
    if(!p||p->active!=1U||focus>=12U||(!dry&&(!display||display->width()!=W||display->height()!=H||!display->getSwapBytes())))return 0;
    const unsigned slot=EspArsenalUi_slotForWeapon(focus);
    const bool full=prior>=12U;
    const unsigned before=heap_caps_get_free_size(MALLOC_CAP_8BIT);
    uint16_t* scratch=(uint16_t*)heap_caps_malloc(Scratch,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch||heap_caps_get_free_size(MALLOC_CAP_8BIT)<32768U||heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<16384U){
        if(scratch)heap_caps_free(scratch);Serial.printf("[ARSENAL] FALLBACK reason=heap free=%u\n",before);return 0;
    }
    uint16_t* art=scratch+BandBytes/2U;
    const int ah=slot<3U?18:19;const unsigned ab=50U*ah*2U;
    const uint32_t start=micros();
    bool ok=decodeBlock(48U+slot,art,ab/2U);
    uint32_t decodeUs=micros()-start;
    unsigned bands=0,windows=0,lcdBytes=0,decodeBytes=0;uint32_t fnv=2166136261U;
    const unsigned old=EspArsenalUi_slotForWeapon(prior);
    if(!full&&old>=12U)ok=false;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    // Keep historical runner LCD ownership; dry draws use the full production pack.
    if(!dry)ok=false;
#endif
    for(int top=0;ok&&top<H;top+=B){
        struct Rect {int x,y,w,h;};
        Rect rects[4];unsigned count=0;
        if(full)rects[count++]={0,0,W,H};
        else {
            int x,y,h;EspArsenalUi_bounds(old,&x,&y,&h);rects[count++]={x,y,59,h};
            if(slot!=old){EspArsenalUi_bounds(slot,&x,&y,&h);rects[count++]={x,y,59,h};}
            rects[count++]={207,40,104,134};
            rects[count++]={52,214,119,15};
        }
        bool dirty=false;
        for(unsigned j=0;j<count;++j)if(top<rects[j].y+rects[j].h&&top+B>rects[j].y)dirty=true;
        if(!dirty)continue;
        const uint32_t decodeAt=micros();
        ok=decodeBlock(top/B,scratch,W*B);
        decodeUs+=micros()-decodeAt;
        if(!ok)break;
        ++bands;decodeBytes+=BandBytes;
        Band band{scratch,top,0,W,B};compose(band,*p,focus,art,ah);
        for(unsigned j=0;j<count;++j){
            const auto& q=rects[j];
            const int y=q.y>top?q.y:top;
            const int bottom=q.y+q.h<top+B?q.y+q.h:top+B;
            if(y>=bottom)continue;
            if(!dry){display->startWrite();display->setAddrWindow(q.x,y,q.w,bottom-y);}
            for(int row=y;row<bottom;++row){
                uint16_t* pixels=scratch+(row-top)*W+q.x;
                const uint8_t* bytes=(const uint8_t*)pixels;
                for(int k=0;k<q.w*2;++k){fnv^=bytes[k];fnv*=16777619U;}
                if(!dry)display->pushPixels(pixels,q.w);
            }
            if(!dry)display->endWrite();
            ++windows;lcdBytes+=q.w*(bottom-y)*2U;
        }
        if(!dry)EspEntranceMusic_pumpGameplay();
    }
    // Independently count the vertical union of the requested regions.
    unsigned expectedBands=H/B;
    if(!full && old<12U){
        int x0,y0,h0,x1,y1,h1;
        EspArsenalUi_bounds(old,&x0,&y0,&h0);
        EspArsenalUi_bounds(slot,&x1,&y1,&h1);
        expectedBands=0;
        for(int y=0;y<H;y+=B)
            if((y<174&&y+B>40)||(y<229&&y+B>214)||
               (y<y0+h0&&y+B>y0)||(y<y1+h1&&y+B>y1))++expectedBands;
    }
    ok=ok&&bands==expectedBands;
    heap_caps_free(scratch);
    Serial.printf("[ARSENAL] %s mode=%s focus=%u prior=%u owned=%03x bands=%u scratch=%u FNV=%08lx heap8=%u->%u us=%lu asset=ROM-index8-base details=lossless file=NONE scratch=FREE turn=no\n",ok?"PASS":"FALLBACK",dry?"verify":full?"full":"regional",(unsigned)focus,(unsigned)prior,(unsigned)p->weapons,bands,Scratch,(unsigned long)fnv,before,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned long)(micros()-start));
    Serial.printf("[ARSENAL-IO] %s baseSdReads=0 assetSdReads=0 assetSdBytes=0 opens=0 seeks=0 lcdBytes=%u windows=%u decodeBytes=%u romBytes=%u\n",ok?"PASS":"FAIL",lcdBytes,windows,decodeBytes,(unsigned)sizeof(kArsenalRom));
    Serial.printf("[ARSENAL-LZ4] %s mode=%s decodedBands=%u expectedBands=%u detailBlocks=1 decodeCrcUs=%lu paletteBytes=%u descriptorBytes=%u workspace=0 residentRam=0\n",
                  ok?"PASS":"FAIL",full?"full":"regional",bands,expectedBands,(unsigned long)decodeUs,
                  (unsigned)sizeof(kArsenalPalettes),(unsigned)sizeof(kArsenalBlocks));
    return ok?1:0;
}
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
namespace {
CydTestResult setup(void*,uint8_t id){return CydTestFixture_idleCase(id,4U);}
CydTestResult step(void*,uint8_t id){
    if(id==1U){
        unsigned seen=0;
        for(unsigned s=0;s<12U;++s){int x,y,h;EspArsenalUi_bounds(s,&x,&y,&h);const unsigned w=EspArsenalUi_weaponForSlot(s);
            if(w>=12U||(seen&(1U<<w))||EspArsenalUi_slotForWeapon(w)!=s||EspArsenalUi_hit((x+29)/2,(y+h/2)/2)!=w)return CYD_TEST_FAIL;
            seen|=1U<<w;}
        if(!(seen==0xfffU&&EspArsenalUi_hit(80,110)==ESP_ARSENAL_CONFIRM&&EspArsenalUi_hit(110,110)==ESP_ARSENAL_BACK&&EspArsenalUi_hit(100,50)==ESP_ARSENAL_MISS))return CYD_TEST_FAIL;
        Serial.printf("[CYDTEST] ARSENAL-UI PASS case=%u\n",(unsigned)id);
        return CYD_TEST_PASS;
    }
    if(id<2U||id>4U)return CYD_TEST_FAIL;
    // All twelve IDs, each owned and unowned, with a different previous row.
    for(unsigned focus=(id-2U)*4U;focus<(id-1U)*4U;++focus){
        for(unsigned owned=0;owned<2U;++owned){
            EspNativeGameplayPlayerState p{};
            p.active=1;p.weapon=(focus==2U?0U:2U);
            p.weapons=(1U<<p.weapon)|(owned?(1U<<focus):0U);
            p.param1=30U|(30U<<8);p.ammo[1]=8;
            const auto before=p;
            if(!EspArsenalUi_draw(nullptr,&p,focus,255,true)||
               !EspArsenalUi_draw(nullptr,&p,focus,(focus+5U)%12U,true)||
               !CydTestFixture_uiPlayerExact(&before,&p,nullptr))return CYD_TEST_FAIL;
        }
    }
    Serial.printf("[CYDTEST] ARSENAL-UI PASS case=%u\n",(unsigned)id);
    return CYD_TEST_PASS;
}
// Shared read-only idle teardown; never releases a foreign owner.
}
extern const CydTestSuite cydTestArsenalUiSuite={"arsenal_ui",4U,15000U,setup,step,CydTestFixture_idleTeardown,"ARSENAL UI",CYD_TEST_RUNTIME_ONLY,nullptr};
#endif
