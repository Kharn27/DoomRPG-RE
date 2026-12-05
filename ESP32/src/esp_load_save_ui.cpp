#include "esp_load_save_ui.h"
#include <Arduino.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <stdio.h>
#include <string.h>
#include "esp_asset_pack.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_audio_intent.h"
#include "esp_native_crisp_font.h"
#include "esp_native_font_sd.h"
#include "esp_load_save_assets.generated.h"

namespace {
constexpr int W=320,H=240,B=8;
constexpr size_t kBandBytes=W*B*2, kOverlayBytes=W*2;
constexpr size_t kScratchBytes=kBandBytes+kOverlayBytes;
constexpr uint32_t kBaseBytes=153600U,kPackBytes=41520U;
static_assert(kScratchBytes==5760U,"bounded draw scratch");
struct Part {uint32_t offset;int w,h;const uint32_t* crc;};
constexpr Part parts[]={
    {0,185,ESP_LOAD_SAVE_ROW_H,kLoadPart0Crc},{16280,185,ESP_LOAD_SAVE_ROW_H,kLoadPart1Crc},
    {32560,80,28,kLoadPart2Crc},{37040,80,28,kLoadPart3Crc}
};
static_assert(sizeof(kLoadBaseCrc)/sizeof(uint32_t)==30,"base band CRC count");
static_assert(sizeof(kLoadPart0Crc)/sizeof(uint32_t)==ESP_LOAD_SAVE_ROW_H &&
              sizeof(kLoadPart1Crc)/sizeof(uint32_t)==ESP_LOAD_SAVE_ROW_H &&
              sizeof(kLoadPart2Crc)/sizeof(uint32_t)==28 &&
              sizeof(kLoadPart3Crc)/sizeof(uint32_t)==28,"overlay row CRC counts");
uint32_t crc32(const uint8_t* p,size_t n) {
    uint32_t c=0xffffffffU;
    while(n--){c^=*p++;for(int i=0;i<8;++i)c=(c>>1)^(0xedb88320U&(0U-(c&1U)));}
    return c^0xffffffffU;
}
unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
bool openExact(File& f,const char* path,uint32_t bytes) {
    f=SD.open(path,FILE_READ);
    return f && !f.isDirectory() && f.size()==bytes;
}
// P7a: wall-clock phases on the existing single Arduino owner. No new I/O.
struct DrawTiming {
    uint32_t sd=0, crc=0, compose=0, lcd=0, audio=0, maxAudio=0;
};
bool readChecked(File& file,uint8_t* dst,size_t n,uint32_t expected,DrawTiming& t) {
    uint32_t at=micros();
    const bool full=file.read(dst,n)==n;
    t.sd+=micros()-at;
    if(!full)return false;
    at=micros();
    const bool valid=crc32(dst,n)==expected;
    t.crc+=micros()-at;
    return valid;
}
bool overlay(File& pack,uint16_t* band,uint8_t* scratch,int top,
             unsigned id,int x,int y,unsigned& reads,DrawTiming& t) {
    const Part& p=parts[id];
    const int first=top>y?top:y, last=top+B<y+p.h?top+B:y+p.h;
    if(first>=last)return true;
    const unsigned row=(unsigned)(first-y), count=(unsigned)(last-first);
    const size_t stride=(size_t)p.w*2U;
    if(stride>kOverlayBytes)return false;
    uint32_t at=micros();
    const bool seekOK=pack.seek(p.offset+row*stride);
    t.sd+=micros()-at;
    if(!seekOK)return false;
    for(unsigned i=0;i<count;++i){
        ++reads;
        if(!readChecked(pack,scratch,stride,p.crc[row+i],t))return false;
        at=micros();
        memcpy(band+(first-top+i)*W+x,scratch,stride);
        t.compose+=micros()-at;
    }
    return true;
}
/* Shared crisp font, bounded half-open text corridor. No dynamic atlas or
 * unbounded string draw; 7 px ink, larger title/number where room permits. */
void text(uint16_t* band,int top,const char* s,int x,int y,int right,
          int advance,int height,uint16_t color,bool center=false) {
    if(y>=top+B || y+height<=top || right<=x)return;
    const int capacity=(right-x+1)/advance;
    int len=0;while(len<capacity && s[len])++len;
    if(center)x+=(right-x-(len?len*advance-1:0))/2;
    for(int i=0;i<len;++i){
        uint8_t glyph[7];
        if(!crispRows(s[i],glyph))continue;
        for(int dy=0;dy<height;++dy){
            int py=y+dy;if(py<top||py>=top+B)continue;
            for(int dx=0;dx<advance-1;++dx){
                int px=x+i*advance+dx;
                if(px<right && (glyph[dy*7/height]&(1U<<(4-dx*5/(advance-1)))))
                    band[(py-top)*W+px]=color;
            }
        }
    }
}
void formatSlotDuration(const EspLoadSaveRow& row,char* out,size_t capacity) {
    if(row.elapsedStatus!=ESP_LOAD_SAVE_TIME_COMPLETE &&
       row.elapsedStatus!=ESP_LOAD_SAVE_TIME_PARTIAL){
        snprintf(out,capacity,"--:--:--");
        return;
    }
    const unsigned long seconds=row.elapsedMs/1000UL;
    snprintf(out,capacity,"%02lu:%02lu:%02lu%s",seconds/3600UL,
             (seconds/60UL)%60UL,seconds%60UL,
             row.elapsedStatus==ESP_LOAD_SAVE_TIME_PARTIAL?"+":"");
}
void paint(uint16_t* band,int top,const EspLoadSaveReport& r) {
    constexpr uint16_t white=0xffffU, green=0x77e0U, amber=0xfd20U, grey=0x9cd3U;
    char v[24];
    if(r.saving){
        for(int y=0;y<B;++y)if(top+y>=33 && top+y<46)
            for(int x=51;x<269;++x)band[y*W+x]=band[y*W+49];
        text(band,top,"SAUVEGARDER LA PARTIE",45,33,275,10,13,amber,true);
    }
    for(unsigned i=0;i<ESP_LOAD_SAVE_ROWS;++i){
        const EspLoadSaveRow& row=r.rows[i];
        const int y=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*i;
        if(!row.slot || top>=y+ESP_LOAD_SAVE_ROW_H || top+B<=y)continue;
        snprintf(v,sizeof(v),"%02u",(unsigned)row.slot);
        text(band,top,v,24,y+20,50,8,11,i==r.focus && r.armed && r.bright?amber:white,true);
        if(row.status==ESP_LOAD_SAVE_HEADER){
            snprintf(v,sizeof(v),"NIVEAU %u",(unsigned)row.level);
            text(band,top,v,55,y+4,188,9,12,white);
            text(band,top,row.map,70,y+20,188,8,11,green);
        }else{
            text(band,top,row.status==ESP_LOAD_SAVE_EMPTY?"VIDE":"INVALIDE",
                 55,y+4,188,9,12,grey);
            text(band,top,"--",70,y+20,188,8,11,grey);
        }
    }
    const EspLoadSaveRow& selected=r.rows[r.focus];
    const bool known=selected.status==ESP_LOAD_SAVE_HEADER;
    snprintf(v,sizeof(v),"SLOT %02u",(unsigned)selected.slot);
    text(band,top,v,206,64,306,8,10,amber,true);
    if(known)formatSlotDuration(selected,v,sizeof(v));
    else strcpy(v,selected.status==ESP_LOAD_SAVE_EMPTY?"VIDE":"INVALIDE");
    text(band,top,v,206,80,306,8,11,
         known && selected.elapsedStatus!=ESP_LOAD_SAVE_TIME_UNKNOWN?green:grey,true);
    const char* labels[]={"SANTE","ARMURE","CREDITS"};
    for(int i=0;i<3;++i){
        if(!known)strcpy(v,"--");
        else if(i==0)snprintf(v,sizeof(v),"%u/%u",(unsigned)selected.hp,(unsigned)selected.maxHp);
        else if(i==1)snprintf(v,sizeof(v),"%u/%u",(unsigned)selected.armor,(unsigned)selected.maxArmor);
        else snprintf(v,sizeof(v),"%lu",(unsigned long)selected.credits);
        text(band,top,labels[i],222,104+14*i,265,6,9,white);
        const int a=strlen(v)>7?4:6;
        text(band,top,v,267,104+14*i,309,a,9,known?green:grey,true);
    }
    const char* prompt=r.rejected?"SAVE INVALIDE":!r.armed?"CHOISIR SLOT":
        !r.saving?"CONFIRMER LOAD":selected.status==ESP_LOAD_SAVE_EMPTY?"CONFIRMER SAVE":"ECRASER SAVE";
    text(band,top,prompt,204,160,308,7,10,amber,true);
    snprintf(v,sizeof(v),"PAGE %u/%u",(unsigned)r.page+1U,(unsigned)ESP_LOAD_SAVE_PAGES);
    text(band,top,v,206,180,306,8,10,white,true);
}
}

int EspLoadSave_draw(TFT_eSPI* display,const EspLoadSaveReport* r) {
    if(!display || !r || r->page>=ESP_LOAD_SAVE_PAGES ||
       r->focus>=ESP_LOAD_SAVE_ROWS || !r->rows[r->focus].slot ||
       display->width()!=W || display->height()!=H ||
       !display->getSwapBytes() || !EspAssetPack_musicSdSafe())return 0;
    const unsigned before=heap8(), largestBefore=largest8();
    uint8_t* scratch=(uint8_t*)heap_caps_malloc(kScratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch || heap8()<32768U || largest8()<16384U){
        if(scratch)heap_caps_free(scratch);
        Serial.printf("[LOADUI] FALLBACK reason=heap heap8=%u largest8=%u\n",before,largestBefore);
        return 0;
    }
    const unsigned during=heap8(),largestDuring=largest8();
    const uint32_t started=micros();
    const unsigned sound=EspNativeAudioIntent_isSoundEnabled()?1U:0U;
    DrawTiming timing;
    uint16_t* band=reinterpret_cast<uint16_t*>(scratch);
    uint8_t* overlayScratch=scratch+kBandBytes;
    unsigned bands=0,reads=0,pumps=0,blocks=0;
    EspNativeFontSd_suspend();
    File base,pack;
    uint32_t at=micros();
    bool ok=(r->pulseOnly || openExact(base,"/doomrpg/img/load_save/base_p3.rgb565",kBaseBytes)) &&
            openExact(pack,"/doomrpg/img/load_save/overlays_p3.rgb565",kPackBytes);
    timing.sd+=micros()-at;
    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r->focus;
    const int first=r->pulseOnly?(rowTop/B)*B:0;
    const int end=r->pulseOnly?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;
    for(int top=first;ok && top<end;top+=B){
        if(!r->pulseOnly){
            ++reads;
            ok=readChecked(base,scratch,kBandBytes,kLoadBaseCrc[top/B],timing);
        }else {
            at=micros();
            memset(band,0,kBandBytes);
            timing.compose+=micros()-at;
        }
        for(unsigned row=0;ok && row<ESP_LOAD_SAVE_ROWS;++row)
            if(r->rows[row].slot && (!r->pulseOnly || row==r->focus))
                ok=overlay(pack,band,overlayScratch,top,row==r->focus && r->armed && r->bright?1U:0U,8,ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*row,reads,timing);
        if(ok && !r->pulseOnly && r->page==0U)ok=overlay(pack,band,overlayScratch,top,2,8,201,reads,timing);
        if(ok && !r->pulseOnly && r->page==ESP_LOAD_SAVE_PAGES-1)ok=overlay(pack,band,overlayScratch,top,3,232,201,reads,timing);
        if(!ok)break;
        at=micros();
        paint(band,top,*r);
        timing.compose+=micros()-at;
        at=micros();
        display->startWrite();
        if(r->pulseOnly){
            const int y0=top>rowTop?top:rowTop;
            const int y1=top+B<rowTop+ESP_LOAD_SAVE_ROW_H?top+B:rowTop+ESP_LOAD_SAVE_ROW_H;
            display->setAddrWindow(8,y0,185,y1-y0);
            for(int y=y0;y<y1;++y)display->pushPixels(band+(y-top)*W+8,185);
        }else{
            display->setAddrWindow(0,top,W,B);
            display->pushPixels(band,W*B);
        }
        display->endWrite();
        timing.lcd+=micros()-at;
        at=micros();
        ++bands;++pumps;blocks+=EspEntranceMusic_pumpMenuPreview();
        // Gameplay soundtrack also shares this main-task SD boundary.
        EspEntranceMusic_pumpGameplay();
        const uint32_t audioUs=micros()-at;
        timing.audio+=audioUs;
        if(audioUs>timing.maxAudio)timing.maxAudio=audioUs;
    }
    at=micros();
    if(base)base.close();
    if(pack)pack.close();
    timing.sd+=micros()-at;
    heap_caps_free(scratch);
    const uint32_t elapsed=micros()-started;
    const uint32_t accounted=timing.sd+timing.crc+timing.compose+timing.lcd+timing.audio;
    const uint32_t other=elapsed>=accounted?elapsed-accounted:0U;
    Serial.printf("[LOADUI] %s %s mode=%s page=%u slot=%u armed=%u load=%u bands=%u/%u reads=%u scratch=%u totalUs=%lu audioPumps=%u audioBlocks=%u heap8=%u->%u->%u largest8=%u->%u->%u file=NONE scratch=FREE\n",
        r->pulseOnly?"PULSE":"DRAW",ok?"PASS":"FALLBACK",r->saving?"SAVE":"LOAD",
        (unsigned)r->page+1U,(unsigned)r->rows[r->focus].slot,(unsigned)r->armed,
        (unsigned)r->loadEnabled,bands,(unsigned)((end-first)/B),reads,(unsigned)kScratchBytes,(unsigned long)elapsed,
        pumps,blocks,before,during,heap8(),largestBefore,largestDuring,largest8());
    Serial.printf("[LOADUI-PERF] %s %s sound=%u mode=%s page=%u slot=%u armed=%u bright=%u bands=%u reads=%u totalUs=%lu sdUs=%lu crcUs=%lu composeUs=%lu lcdUs=%lu audioUs=%lu maxAudioUs=%lu otherUs=%lu\\n",
        r->pulseOnly?"PULSE":"DRAW",ok?"PASS":"FALLBACK",sound,r->saving?"SAVE":"LOAD",
        (unsigned)r->page+1U,(unsigned)r->rows[r->focus].slot,(unsigned)r->armed,
        (unsigned)r->bright,bands,reads,(unsigned long)elapsed,(unsigned long)timing.sd,
        (unsigned long)timing.crc,(unsigned long)timing.compose,(unsigned long)timing.lcd,
        (unsigned long)timing.audio,(unsigned long)timing.maxAudio,(unsigned long)other);
    return ok?1:0;
}
