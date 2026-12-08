#include "esp_arsenal_ui.h"
#include <Arduino.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <cstdio>
#include <cstring>
#include "esp_sd_audio_gate.h"
#include "esp_native_crisp_font.h"
#include "esp_native_gameplay_combat_math.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_font_sd.h"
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
struct Io {
    unsigned reads=0,bytes=0,baseReads=0,opens=0,seeks=0;
    uint32_t waitUs=0,sdUs=0,maxReadUs=0;
    // A published reserve encodes queued blocks + 1. Wait outside the
    // mutex for three queued blocks before starting each artwork transaction.
    // If playback cannot refill in time, keep sound and use the logical UI.
    bool prefill(){
        const uint32_t start=micros();
        unsigned level=EspSdAudioGate::reserveStatus();
        while(level&&level<4U&&(uint32_t)(micros()-start)<45000U){
            vTaskDelay(1);
            level=EspSdAudioGate::reserveStatus();
        }
        waitUs+=micros()-start;
        return !level||level>=4U;
    }
    bool open(File& f,const char* path,unsigned size){
        if(!prefill())return false;
        EspSdAudioGate::MainGuard g;
        const uint32_t at=micros();++opens;
        f=SD.open(path,FILE_READ);
        const bool ok=f&&!f.isDirectory()&&f.size()==size;
        sdUs+=micros()-at;return ok;
    }
    bool read(File& f,unsigned pos,void* p,unsigned n,bool base){
        if(!prefill())return false;
        EspSdAudioGate::MainGuard g;
        if(!f)return false;
        const uint32_t at=micros();
        if(f.position()!=pos){++seeks;if(!f.seek(pos))return false;}
        ++reads;if(base)++baseReads;bytes+=n;
        const bool ok=f.read((uint8_t*)p,n)==n;
        const uint32_t elapsed=micros()-at;sdUs+=elapsed;
        if(elapsed>maxReadUs)maxReadUs=elapsed;
        return ok;
    }
    void close(File& f){EspSdAudioGate::MainGuard g;f.close();}
};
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
    if(!dry)EspNativeFontSd_suspend();
    uint16_t* scratch=(uint16_t*)heap_caps_malloc(Scratch,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch||heap_caps_get_free_size(MALLOC_CAP_8BIT)<32768U||heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)<16384U){
        if(scratch)heap_caps_free(scratch);Serial.printf("[ARSENAL] FALLBACK reason=heap free=%u\n",before);return 0;
    }
    uint16_t* art=scratch+BandBytes/2U;
    const int ah=slot<3U?18:19;const unsigned ab=50U*ah*2U;
    const uint32_t start=micros();File base,icon;Io io;
    char path[80];snprintf(path,sizeof(path),"/doomrpg/img/arsenal/art_%s.rgb565",files[slot]);
    bool ok=io.open(icon,path,ab)&&io.read(icon,0,art,ab,false)&&crc(art,ab)==artCrc[slot];
    io.close(icon);
    unsigned bands=0,lcdBytes=0;uint32_t fnv=2166136261U;
    // Same compositor for full and cropped output. No separate texture/owner
    // and no second framebuffer. Dirty patch chunks are at most 5 rows.
    auto emit=[&](int x,int y,int w,int h){
        Band band{scratch,y,x,w,h};compose(band,*p,focus,art,ah);
        const uint8_t* data=(const uint8_t*)scratch;const unsigned n=w*h*2U;
        for(unsigned i=0;i<n;++i){fnv^=data[i];fnv*=16777619U;}
        if(!dry){display->startWrite();display->setAddrWindow(x,y,w,h);display->pushPixels(scratch,w*h);display->endWrite();EspEntranceMusic_pumpGameplay();}
        ++bands;lcdBytes+=n;
    };
    if(full){
        if(ok)ok=io.open(base,"/doomrpg/img/arsenal/background.rgb565",153600U);
        for(int top=0;ok&&top<H;top+=B){
            ok=io.read(base,top*W*2U,scratch,BandBytes,true)&&crc(scratch,BandBytes)==baseCrc[top/B];
            if(ok)emit(0,top,W,B);
        }
        io.close(base);
    }else{
        // Restore the old ring from the exact neutral source and paint the
        // new ring. All other card pixels and top HUD stay on LCD.
        auto patch=[&](unsigned index){
            if(!ok)return;
            const auto& q=kArsenalFocusPatches[index];
            const unsigned n=q.w*q.h*2U;
            if(q.offset+n>sizeof(kArsenalFocusRom)||crc(kArsenalFocusRom+q.offset,n)!=q.crc){ok=false;return;}
            for(int y=0;y<q.h;y+=B){
                const int rows=q.h-y<B?q.h-y:B;
                memcpy(scratch,kArsenalFocusRom+q.offset+y*q.w*2U,rows*q.w*2U);
                emit(q.x,q.y+y,q.w,rows);
            }
        };
        const unsigned old=EspArsenalUi_slotForWeapon(prior);
        if(old>=12U)ok=false;
        if(ok)for(unsigned j=0;j<4U;++j)patch(old*4U+j);
        if(ok&&slot!=old)for(unsigned j=0;j<4U;++j)patch(slot*4U+j);
        for(unsigned i=48U;ok&&i<sizeof(kArsenalFocusPatches)/sizeof(kArsenalFocusPatches[0]);++i)patch(i);
        // Detail artwork covers every pixel of its destination, no base read.
        for(int y=55;ok&&y<94;y+=B){
            const int rows=94-y<B?94-y:B;memset(scratch,0,103*rows*2U);emit(208,y,103,rows);
        }
    }
    heap_caps_free(scratch);
    Serial.printf("[ARSENAL] %s mode=%s focus=%u prior=%u owned=%03x bands=%u scratch=%u FNV=%08lx heap8=%u->%u us=%lu asset=%s file=CLOSED scratch=FREE turn=no\n",ok?"PASS":"FALLBACK",dry?"verify":full?"full":"regional",(unsigned)focus,(unsigned)prior,(unsigned)p->weapons,bands,Scratch,(unsigned long)fnv,before,(unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),(unsigned long)(micros()-start),full?"SD":"ROM+SD-icon");
    Serial.printf("[ARSENAL-IO] %s baseSdReads=%u assetSdReads=%u assetSdBytes=%u opens=%u seeks=%u lcdBytes=%u sdUs=%lu reserveWaitUs=%lu maxReadUs=%lu romBytes=%u\n",ok?"PASS":"FAIL",io.baseReads,io.reads,io.bytes,io.opens,io.seeks,lcdBytes,(unsigned long)io.sdUs,(unsigned long)io.waitUs,(unsigned long)io.maxReadUs,(unsigned)sizeof(kArsenalFocusRom));
    return ok?1:0;
}
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
namespace {
CydTestResult setup(void*,uint8_t id){return id>=1U&&id<=2U&&CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;}
CydTestResult step(void*,uint8_t id){
    if(id==1U){
        unsigned seen=0;
        for(unsigned s=0;s<12U;++s){int x,y,h;EspArsenalUi_bounds(s,&x,&y,&h);const unsigned w=EspArsenalUi_weaponForSlot(s);
            if(w>=12U||(seen&(1U<<w))||EspArsenalUi_slotForWeapon(w)!=s||EspArsenalUi_hit((x+29)/2,(y+h/2)/2)!=w)return CYD_TEST_FAIL;
            seen|=1U<<w;}
        return seen==0xfffU&&EspArsenalUi_hit(80,110)==ESP_ARSENAL_CONFIRM&&EspArsenalUi_hit(110,110)==ESP_ARSENAL_BACK&&EspArsenalUi_hit(100,50)==ESP_ARSENAL_MISS?CYD_TEST_PASS:CYD_TEST_FAIL;
    }
    EspNativeGameplayPlayerState p{};p.active=1;p.weapon=2;p.weapons=4;p.param1=30U|(30U<<8);p.ammo[1]=8;
    const auto before=p;
    return EspArsenalUi_draw(nullptr,&p,2,255,true)&&EspArsenalUi_draw(nullptr,&p,9,2,true)&&memcmp(&before,&p,sizeof(p))==0?CYD_TEST_PASS:CYD_TEST_FAIL;
}
int teardown(void*,uint8_t){return CydTestFixture_idle();}
}
extern const CydTestSuite cydTestArsenalUiSuite={"arsenal_ui",2U,15000U,setup,step,teardown,"ARSENAL UI",CYD_TEST_RUNTIME_ONLY,nullptr};
#endif
