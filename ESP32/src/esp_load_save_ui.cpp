#include "esp_load_save_ui.h"
#include <Arduino.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <stdio.h>
#include <string.h>
#include "esp_asset_pack.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_crisp_font.h"
#include "esp_native_font_sd.h"
#include "esp_load_save_assets.generated.h"

namespace {
constexpr int W=320,H=240,B=8;
constexpr size_t kBandBytes=W*B*2, kOverlayBytes=185*B*2;
constexpr size_t kScratchBytes=kBandBytes+kOverlayBytes;
constexpr uint32_t kBaseBytes=153600U,kPackBytes=37100U;
static_assert(kScratchBytes==8080U,"bounded draw scratch");
struct Part {uint32_t offset;int w,h;const uint32_t* crc;};
constexpr Part parts[]={
    {0,185,35,kLoadPart0Crc},{12950,185,35,kLoadPart1Crc},
    {25900,47,28,kLoadPart2Crc},{28532,106,28,kLoadPart3Crc},
    {34468,47,28,kLoadPart4Crc}
};
static_assert(sizeof(kLoadBaseCrc)/sizeof(uint32_t)==30,"base band CRC count");
static_assert(sizeof(kLoadPart0Crc)/sizeof(uint32_t)==35 &&
              sizeof(kLoadPart1Crc)/sizeof(uint32_t)==35 &&
              sizeof(kLoadPart2Crc)/sizeof(uint32_t)==28 &&
              sizeof(kLoadPart3Crc)/sizeof(uint32_t)==28 &&
              sizeof(kLoadPart4Crc)/sizeof(uint32_t)==28,"overlay row CRC counts");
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
bool overlay(File& pack,uint16_t* band,uint8_t* scratch,int top,
             unsigned id,int x,int y,unsigned& reads) {
    const Part& p=parts[id];
    const int first=top>y?top:y, last=top+B<y+p.h?top+B:y+p.h;
    if(first>=last)return true;
    const unsigned row=(unsigned)(first-y), count=(unsigned)(last-first);
    const size_t stride=(size_t)p.w*2U, bytes=count*stride;
    ++reads;
    if(bytes>kOverlayBytes || !pack.seek(p.offset+row*stride) ||
       pack.read(scratch,bytes)!=bytes)return false;
    for(unsigned i=0;i<count;++i)
        if(crc32(scratch+i*stride,stride)!=p.crc[row+i])return false;
    for(unsigned i=0;i<count;++i)
        memcpy(band+(first-top+i)*W+x,scratch+i*stride,stride);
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
void paint(uint16_t* band,int top,const EspLoadSaveReport& r) {
    constexpr uint16_t white=0xffffU, green=0x77e0U, amber=0xfd20U, grey=0x9cd3U;
    char v[24];
    for(unsigned i=0;i<ESP_LOAD_SAVE_ROWS;++i){
        const EspLoadSaveRow& row=r.rows[i];
        const int y=58+35*i;
        if(!row.slot || top>=y+35 || top+B<=y)continue;
        snprintf(v,sizeof(v),"%02u",(unsigned)row.slot);
        text(band,top,v,24,y+16,50,7,9,i==r.focus?amber:white,true);
        if(row.status==ESP_LOAD_SAVE_HEADER){
            snprintf(v,sizeof(v),"NIVEAU %u",(unsigned)row.level);
            text(band,top,v,55,y+3,188,7,9,white);
            text(band,top,row.map,70,y+13,188,6,7,green);
        }else{
            text(band,top,row.status==ESP_LOAD_SAVE_EMPTY?"VIDE":"EN-TETE INVALIDE",
                 55,y+3,188,6,9,grey);
            text(band,top,"--",70,y+13,188,6,7,grey);
        }
        text(band,top,"--:--:--",70,y+23,188,6,7,grey);
    }
    const EspLoadSaveRow& selected=r.rows[r.focus];
    text(band,top,"APERCU",206,68,306,6,8,grey,true);
    text(band,top,"INDISPONIBLE",206,79,306,6,7,grey,true);
    snprintf(v,sizeof(v),"PAGE %u/3",(unsigned)r.page+1U);
    if(!r.rejected)text(band,top,v,206,92,306,6,7,amber,true);
    const bool known=selected.status==ESP_LOAD_SAVE_HEADER;
    text(band,top,known?selected.map:"--",222,118,307,6,7,green);
    text(band,top,known && !strncmp(selected.map,"SECTOR ",7)?selected.map:"--",
         222,136,307,6,7,green);
    for(int i=0;i<3;++i){
        if(!known)strcpy(v,"--");
        else if(i==0)snprintf(v,sizeof(v),"%u/%u",(unsigned)selected.hp,(unsigned)selected.maxHp);
        else if(i==1)snprintf(v,sizeof(v),"%u/%u",(unsigned)selected.armor,(unsigned)selected.maxArmor);
        else snprintf(v,sizeof(v),"%lu",(unsigned long)selected.credits);
        const int a=strlen(v)>7?4:6;
        text(band,top,v,267,152+13*i,311,a,7,green);
    }
    if(r.rejected)text(band,top,"SAVE INVALIDE",205,92,308,6,7,amber,true);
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
    uint16_t* band=reinterpret_cast<uint16_t*>(scratch);
    uint8_t* overlayScratch=scratch+kBandBytes;
    unsigned bands=0,reads=0,pumps=0,blocks=0;
    EspNativeFontSd_suspend();
    File base,pack;
    bool ok=openExact(base,"/doomrpg/img/load_save/base_320.rgb565",kBaseBytes) &&
            openExact(pack,"/doomrpg/img/load_save/overlays.rgb565",kPackBytes);
    for(int top=0;ok && top<H;top+=B){
        ++reads;
        ok=base.read(scratch,kBandBytes)==kBandBytes &&
           crc32(scratch,kBandBytes)==kLoadBaseCrc[top/B];
        for(unsigned row=0;ok && row<ESP_LOAD_SAVE_ROWS;++row)
            if(r->rows[row].slot)
                ok=overlay(pack,band,overlayScratch,top,row==r->focus?1U:0U,8,58+35*row,reads);
        if(ok && r->page==0U)ok=overlay(pack,band,overlayScratch,top,2,8,201,reads);
        if(ok && !r->loadEnabled)ok=overlay(pack,band,overlayScratch,top,3,58,201,reads);
        if(ok && r->page==ESP_LOAD_SAVE_PAGES-1)ok=overlay(pack,band,overlayScratch,top,4,265,201,reads);
        if(!ok)break;
        paint(band,top,*r);
        display->startWrite();
        display->setAddrWindow(0,top,W,B);
        display->pushPixels(band,W*B);
        display->endWrite();
        ++bands;++pumps;blocks+=EspEntranceMusic_pumpMenuPreview();
    }
    if(base)base.close();
    if(pack)pack.close();
    heap_caps_free(scratch);
    Serial.printf("[LOADUI] DRAW %s page=%u slot=%u load=%u bands=%u/30 reads=%u scratch=%u totalUs=%lu audioPumps=%u audioBlocks=%u heap8=%u->%u->%u largest8=%u->%u->%u file=NONE scratch=FREE\n",
        ok?"PASS":"FALLBACK",(unsigned)r->page+1U,(unsigned)r->rows[r->focus].slot,
        (unsigned)r->loadEnabled,bands,reads,(unsigned)kScratchBytes,(unsigned long)(micros()-started),
        pumps,blocks,before,during,heap8(),largestBefore,largestDuring,largest8());
    return ok?1:0;
}
