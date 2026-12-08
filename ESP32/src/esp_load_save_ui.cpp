#include "esp_load_save_ui.h"
#include <Arduino.h>
#include <SD.h>
#include "esp_sd_audio_gate.h"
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
#include "esp_load_save_rom.generated.h"

namespace {
constexpr int W=320,H=240,B=8;
constexpr size_t kBandBytes=W*B*2, kOverlayBytes=W*2;
constexpr size_t kScratchBytes=kBandBytes+kOverlayBytes;
constexpr size_t kBatchOverlayBytes=185U*B*2U;
constexpr size_t kBatchScratchBytes=kBandBytes+kBatchOverlayBytes;
constexpr uint32_t kBaseBytes=153600U,kPackBytes=41520U;
static_assert(kScratchBytes==5760U && kBatchScratchBytes==8080U,"bounded draw scratch");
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
// Reflected IEEE CRC32, same initial/final XOR and per-row witnesses.
// 16-entry table in read-only storage; no mutable table or asset changes.
uint32_t crc32(const uint8_t* p,size_t n) {
    static constexpr uint32_t table[16]={
        0x00000000U,0x1db71064U,0x3b6e20c8U,0x26d930acU,
        0x76dc4190U,0x6b6b51f4U,0x4db26158U,0x5005713cU,
        0xedb88320U,0xf00f9344U,0xd6d6a3e8U,0xcb61b38cU,
        0x9b64c2b0U,0x86d3d2d4U,0xa00ae278U,0xbdbdf21cU
    };
    uint32_t c=0xffffffffU;
    while(n--){
        c^=*p++;
        c=(c>>4)^table[c&15U];
        c=(c>>4)^table[c&15U];
    }
    return c^0xffffffffU;
}
unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
[[maybe_unused]] bool openExact(File& f,const char* path,uint32_t bytes) {
    f=SD.open(path,FILE_READ);
    return f && !f.isDirectory() && f.size()==bytes;
}
// P1b: at most one read-only handle lives between selector draws.
// The base remains draw-local; no pixel cache, no worker or SD lock change.
File retainedOverlay;
bool retainOverlay=false;
// Separate read-only production handles, released at selector exit or
// whenever the measured next-draw headroom cannot admit the lease.
File sdBase,sdPack;
bool selectorSd=false;
uint32_t modalSelectorSerial=0U; // diagnostic A/B, not persistent settings

// Physical LCD authority is separate from the optional filesystem lease.
// No pixel cache: one exact prior report, only during the selector lifetime.
bool selectorOwner=false, priorValid=false;
EspLoadSaveReport priorReport{};
constexpr uint32_t kAllBands=(1U<<(H/B))-1U;
uint32_t bandsFor(int first,int end){
    uint32_t mask=0;
    for(int y=first/B;y<(end+B-1)/B;++y)mask|=1U<<y;
    return mask;
}
bool sameRow(const EspLoadSaveRow& a,const EspLoadSaveRow& b){
    return memcmp(a.map,b.map,sizeof(a.map))==0 &&
        a.credits==b.credits && a.elapsedMs==b.elapsedMs &&
        a.slot==b.slot && a.status==b.status && a.level==b.level &&
        a.hp==b.hp && a.maxHp==b.maxHp && a.armor==b.armor &&
        a.maxArmor==b.maxArmor && a.elapsedStatus==b.elapsedStatus;
}
uint32_t selectionBands(const EspLoadSaveReport& old,const EspLoadSaveReport& next){
    if(old.page!=next.page || old.saving!=next.saving ||
       old.focus>=ESP_LOAD_SAVE_ROWS || next.focus>=ESP_LOAD_SAVE_ROWS)
        return kAllBands;
    for(unsigned i=0;i<ESP_LOAD_SAVE_ROWS;++i)
        if(!sameRow(old.rows[i],next.rows[i]))return kAllBands;
    // Only the two focus rows, the right-hand selected data and prompt
    // can differ. Whole 320px bands preserve all original CRC witnesses.
    const int oldY=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*old.focus;
    const int newY=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*next.focus;
    uint32_t mask=bandsFor(oldY,oldY+ESP_LOAD_SAVE_ROW_H) |
                  bandsFor(newY,newY+ESP_LOAD_SAVE_ROW_H);
    if(old.focus!=next.focus)mask|=bandsFor(64,170);
    else mask|=bandsFor(160,170);
    return mask;
}
// Reserve room for the NEXT full draw, not just the current idle lease.
// The CYD P1b resident PDM capture had 47292/20468 after page 1:
// retaining there made the next 8080 B scratch + base open fail.
[[maybe_unused]] bool overlayRetentionFits(unsigned free8,unsigned block8){
    return free8>=49152U && block8>=32768U;
}
void releaseOverlay(const char* reason){
    const bool wasOpen=(bool)retainedOverlay;
    if(wasOpen){EspSdAudioGate::MainGuard closeTransaction;retainedOverlay.close();}
    if(retainOverlay || wasOpen)
        Serial.printf("[LOADUI-LEASE] CLOSE reason=%s hadFile=%u open=0 heap8=%u largest8=%u\n",reason,wasOpen?1U:0U,heap8(),largest8());
    retainOverlay=false;
}
// P7a wall-clock observation, split by operation. One Arduino SD owner.
struct DrawTiming {
    uint32_t open=0, seek=0, read=0, close=0, crc=0, compose=0, lcd=0, audio=0, maxAudio=0;
    unsigned seeks=0, bytesRead=0, maxRead=0, opens=0;
    uint32_t sd() const {return open+seek+read+close;}
};
// Immutable, memory-mapped app flash; no handle, allocation, or raw PAK lease.
struct RomReader {
    const uint8_t* data;
    size_t size;
    size_t position;
    bool seek(uint32_t offset) {
        if(offset>size)return false;
        position=offset;return true;
    }
    size_t read(uint8_t* dst,size_t count) {
        if(!dst || position>size || count>size-position)return 0;
        memcpy(dst,data+position,count);
        position+=count;return count;
    }
};
static_assert(sizeof(kLoadBaseRom)==kBaseBytes && sizeof(kLoadPackRom)==kPackBytes,"exact ROM asset size");
// Each File has exactly one draw-local range cursor. No seek/read across
// LCD ownership or the worker ACK wait; only the FAT operation is locked.
struct SdReader {
    File* file;
    uint32_t size;
    uint32_t position;
    bool seek(uint32_t offset) {
        if(!file||offset>size)return false;
        if(position==offset)return true;
        EspSdAudioGate::MainGuard transaction;
        if(!file->seek(offset)){position=UINT32_MAX;return false;}
        position=offset;return true;
    }
    size_t read(uint8_t* dst,size_t count) {
        if(!file||!dst||position>size||count>size-position)return 0;
        EspSdAudioGate::MainGuard transaction;
        const int got=file->read(dst,count);
        if(got<0||(size_t)got!=count){position=UINT32_MAX;return got>0?(size_t)got:0U;}
        position+=(uint32_t)got;
        return count;
    }
};
// Both sources use the *same* readBaseBand/composeOverlays/paint/LCD path.
struct UiReader {
    RomReader rom;
    SdReader sd;
    bool useSd;
    bool seek(uint32_t offset){return useSd?sd.seek(offset):rom.seek(offset);}
    size_t read(uint8_t* dst,size_t n){return useSd?sd.read(dst,n):rom.read(dst,n);}
};
constexpr const char* kSdBasePath="/doomrpg/img/load_save/base_p3.rgb565";
constexpr const char* kSdPackPath="/doomrpg/img/load_save/overlays_p3.rgb565";
bool openArtFile(File& f,const char* path,uint32_t bytes,DrawTiming& timing) {
    if(f)return true;
    const uint32_t at=micros();
    bool ok;
    {
        EspSdAudioGate::MainGuard transaction;
        ok=openExact(f,path,bytes);
        if(!ok&&f)f.close();
    }
    timing.open+=micros()-at;++timing.opens;
    return ok;
}
void closeArtFiles(DrawTiming* timing=nullptr) {
    if(!sdBase&&!sdPack)return;
    const uint32_t at=micros();
    {
        EspSdAudioGate::MainGuard transaction;
        if(sdBase)sdBase.close();
        if(sdPack)sdPack.close();
    }
    if(timing)timing->close+=micros()-at;
}

template<class Reader>
bool readRaw(Reader& file,uint8_t* dst,size_t n,unsigned& reads,DrawTiming& t) {
    const uint32_t at=micros();
    const size_t got=file.read(dst,n);
    t.read+=micros()-at;
    ++reads;
    t.bytesRead+=(unsigned)got;
    if(n>t.maxRead)t.maxRead=(unsigned)n;
    return got==n;
}
bool checkCrc(const uint8_t* dst,size_t n,uint32_t expected,DrawTiming& t) {
    const uint32_t at=micros();
    const bool valid=crc32(dst,n)==expected;
    t.crc+=micros()-at;
    return valid;
}
template<class Reader>
bool readBaseBand(Reader& base,uint8_t* scratch,int top,uint32_t& cursor,
                  unsigned& reads,DrawTiming& t){
    const uint32_t offset=(uint32_t)(top/B)*kBandBytes;
    if(cursor!=offset){
        const uint32_t at=micros();
        const bool ok=base.seek(offset);
        t.seek+=micros()-at;++t.seeks;
        if(!ok)return false;
    }
    if(!readRaw(base,scratch,kBandBytes,reads,t) ||
       !checkCrc(scratch,kBandBytes,kLoadBaseCrc[top/B],t))return false;
    cursor=offset+kBandBytes;
    return true;
}
template<class Reader>
bool overlay(Reader& pack,uint16_t* band,uint8_t* scratch,size_t capacity,
             uint32_t& cursor,int top,unsigned id,int x,int y,unsigned& reads,DrawTiming& t) {
    const Part& p=parts[id];
    const int first=top>y?top:y, last=top+B<y+p.h?top+B:y+p.h;
    if(first>=last)return true;
    const unsigned row=(unsigned)(first-y), count=(unsigned)(last-first);
    const size_t stride=(size_t)p.w*2U;
    if(stride>capacity)return false;
    const uint32_t offset=p.offset+row*stride;
    // Cursor is local to this open pack, never shared across owners or draws.
    // The small-scratch path keeps the historical explicit seek per overlap.
    if(capacity==kOverlayBytes || cursor!=offset){
        const uint32_t at=micros();
        const bool seekOK=pack.seek(offset);
        t.seek+=micros()-at;
        ++t.seeks;
        if(!seekOK)return false;
        cursor=offset;
    }
    for(unsigned i=0;i<count;){
        unsigned chunk=capacity==kOverlayBytes?1U:(unsigned)(capacity/stride);
        if(chunk>count-i)chunk=count-i;
        const size_t bytes=chunk*stride;
        if(!readRaw(pack,scratch,bytes,reads,t))return false;
        cursor+=(uint32_t)bytes;
        // Every original row CRC is checked before any row in this chunk
        // is copied. A failing band is never sent to the LCD.
        for(unsigned j=0;j<chunk;++j)
            if(!checkCrc(scratch+j*stride,stride,p.crc[row+i+j],t))return false;
        const uint32_t at=micros();
        for(unsigned j=0;j<chunk;++j)
            memcpy(band+(first-top+i+j)*W+x,scratch+j*stride,stride);
        t.compose+=micros()-at;
        i+=chunk;
    }
    return true;
}
template<class Reader>
bool composeOverlays(Reader& pack,uint16_t* band,uint8_t* scratch,size_t capacity,
                     uint32_t& cursor,int top,const EspLoadSaveReport& r,
                     unsigned& reads,DrawTiming& t) {
    for(unsigned row=0;row<ESP_LOAD_SAVE_ROWS;++row)
        if(r.rows[row].slot && (!r.pulseOnly || row==r.focus))
            if(!overlay(pack,band,scratch,capacity,cursor,top,
                        row==r.focus && r.armed && r.bright?1U:0U,
                        8,ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*row,reads,t))return false;
    if(!r.pulseOnly && r.page==0U &&
       !overlay(pack,band,scratch,capacity,cursor,top,2,8,201,reads,t))return false;
    if(!r.pulseOnly && r.page==ESP_LOAD_SAVE_PAGES-1 &&
       !overlay(pack,band,scratch,capacity,cursor,top,3,232,201,reads,t))return false;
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

extern "C" void EspLoadSave_release(void){
    selectorOwner=false;priorValid=false;selectorSd=false;
    closeArtFiles();
    releaseOverlay("owner-release");
}
extern "C" void EspLoadSave_begin(void){
    closeArtFiles();
    releaseOverlay("owner-rebegin");
    selectorOwner=true;priorValid=false;
    // P0 one-flash paired test: odd gameplay selector visits use SD, even
    // visits use ROM, under the SAME HUB pause. MAIN and unsupported audio
    // routes remain ROM. Never switch source per band or per redraw.
    const bool ready=EspEntranceMusic_modalSdReady()!=0;
    selectorSd=ready&&((++modalSelectorSerial&1U)!=0U);
    if(ready)Serial.printf("[LOADUI-BACKING] visit=%u source=%s modal=acknowledged\n",
        (unsigned)modalSelectorSerial,selectorSd?"sd":"rom");
    // Legacy SD lease is retained solely for the Runner regression oracle.
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    retainOverlay=true;
#endif
}

int EspLoadSave_draw(TFT_eSPI* display,const EspLoadSaveReport* r) {
    if(!display || !r || r->page>=ESP_LOAD_SAVE_PAGES ||
       r->focus>=ESP_LOAD_SAVE_ROWS || !r->rows[r->focus].slot ||
       display->width()!=W || display->height()!=H ||
       !display->getSwapBytes() || !EspAssetPack_musicSdSafe()){
        priorValid=false;closeArtFiles();releaseOverlay("draw-guard");return 0;
    }
    // A lost ACK never grants SD permission. A full classic fallback is
    // safer than drawing another region from a different backing.
    if(selectorSd&&!EspEntranceMusic_modalSdReady()){
        closeArtFiles();priorValid=false;
        Serial.printf("[LOADUI-SD] FAIL reason=modal-lease-lost\n");
        return 0;
    }
    const bool useSd=selectorOwner&&selectorSd;
    const uint32_t dirty=!r->pulseOnly && selectorOwner && priorValid?
        selectionBands(priorReport,*r):kAllBands;
    const bool regional=!r->pulseOnly && dirty!=kAllBands;
    const unsigned before=heap8(), largestBefore=largest8();
    const uint32_t started=micros();
    const unsigned sound=EspNativeAudioIntent_isSoundEnabled()?1U:0U;
    DrawTiming timing;
    size_t scratchBytes=0;
    uint8_t* scratch=nullptr;
    unsigned during=0,largestDuring=0;
    unsigned bands=0,reads=0,pumps=0,blocks=0;
    uint32_t cursor=UINT32_MAX;
    UiReader base{{kLoadBaseRom,sizeof(kLoadBaseRom),0},{&sdBase,kBaseBytes,UINT32_MAX},useSd};
    UiReader pack{{kLoadPackRom,sizeof(kLoadPackRom),0},{&sdPack,kPackBytes,UINT32_MAX},useSd};
    bool ok=true;
    // Keep font/audio ownership and scratch floors. ROM never opens SD.
    if(!useSd)closeArtFiles(&timing);
    releaseOverlay(useSd?"sd-draw":"rom-draw");
    const uint32_t fontStart=micros();
    EspNativeFontSd_suspend();
    const uint32_t fontUs=micros()-fontStart;
    if(useSd){
        ok=(r->pulseOnly||openArtFile(sdBase,kSdBasePath,kBaseBytes,timing))&&
            openArtFile(sdPack,kSdPackPath,kPackBytes,timing);
        if(!ok){
            closeArtFiles(&timing);priorValid=false;
            Serial.printf("[LOADUI-SD] FAIL reason=open-or-size openUs=%u opens=%u\n",
                (unsigned)timing.open,timing.opens);
            return 0;
        }
    }
    scratchBytes=kBatchScratchBytes;
    scratch=(uint8_t*)heap_caps_malloc(scratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!scratch || heap8()<32768U || largest8()<16384U){
        if(scratch)heap_caps_free(scratch);
        scratchBytes=kScratchBytes;
        scratch=(uint8_t*)heap_caps_malloc(scratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    }
    if(!scratch || heap8()<32768U || largest8()<16384U){
        if(scratch)heap_caps_free(scratch);
        closeArtFiles(&timing);
        Serial.printf("[LOADUI] FALLBACK reason=heap heap8=%u largest8=%u source=%s\n",
            before,largestBefore,useSd?"sd":"rom");
        priorValid=false;return 0;
    }
    during=heap8();largestDuring=largest8();
    uint16_t* band=reinterpret_cast<uint16_t*>(scratch);
    uint8_t* overlayScratch=scratch+kBandBytes;
    const size_t overlayCapacity=scratchBytes-kBandBytes;
    uint32_t at=micros();
    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r->focus;
    const int first=r->pulseOnly?(rowTop/B)*B:0;
    const int end=r->pulseOnly?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;
    uint32_t baseCursor=useSd?UINT32_MAX:0U;
    uint32_t firstLcdUs=0U;
    unsigned expected=0;
    for(int top=first;top<end;top+=B)if(dirty&(1U<<(top/B)))++expected;
    for(int top=first;ok && top<end;top+=B){
        if(!(dirty&(1U<<(top/B))))continue;
        if(!r->pulseOnly){
            ok=readBaseBand(base,scratch,top,baseCursor,reads,timing);
        }else {
            at=micros();
            memset(band,0,kBandBytes);
            timing.compose+=micros()-at;
        }
        if(ok)ok=composeOverlays(pack,band,overlayScratch,overlayCapacity,cursor,top,*r,reads,timing);
        if(!ok)break;
        at=micros();
        paint(band,top,*r);
        timing.compose+=micros()-at;
        at=micros();
        display->startWrite();
        if(!bands)firstLcdUs=micros()-started; // first LCD transaction, not photodiode timing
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
    heap_caps_free(scratch);
    // Keep at most the two read-only handles, never pixel memory. Historical
    // P1b next-draw gate is intentionally NOT relaxed for this experiment.
    if(useSd&&(!ok||!selectorOwner||!EspEntranceMusic_modalSdReady()||
        !overlayRetentionFits(heap8(),largest8())))closeArtFiles(&timing);
    const uint32_t elapsed=micros()-started;
    const uint32_t accounted=fontUs+timing.sd()+timing.crc+timing.compose+timing.lcd+timing.audio;
    const uint32_t other=elapsed>=accounted?elapsed-accounted:0U;
    Serial.printf("[LOADUI] %s %s mode=%s page=%u slot=%u armed=%u load=%u bands=%u/%u reads=%u scratch=%u totalUs=%lu audioPumps=%u audioBlocks=%u heap8=%u->%u->%u largest8=%u->%u->%u file=%s scratch=FREE\n",
        r->pulseOnly?"PULSE":"DRAW",ok?"PASS":"FALLBACK",r->saving?"SAVE":"LOAD",
        (unsigned)r->page+1U,(unsigned)r->rows[r->focus].slot,(unsigned)r->armed,
        (unsigned)r->loadEnabled,bands,expected,reads,(unsigned)scratchBytes,(unsigned long)elapsed,
        pumps,blocks,before,during,heap8(),largestBefore,largestDuring,largest8(),
        sdBase&&sdPack?"BASE+OVERLAY":(sdPack||retainedOverlay)?"OVERLAY":"NONE");
    Serial.printf("[LOADUI-PERF] %s %s sound=%u mode=%s page=%u slot=%u armed=%u bright=%u bands=%u reads=%u totalUs=%lu sdUs=%lu flashUs=%lu fontUs=%lu crcUs=%lu composeUs=%lu lcdUs=%lu audioUs=%lu maxAudioUs=%lu otherUs=%lu\n",
        r->pulseOnly?"PULSE":"DRAW",ok?"PASS":"FALLBACK",sound,r->saving?"SAVE":"LOAD",
        (unsigned)r->page+1U,(unsigned)r->rows[r->focus].slot,(unsigned)r->armed,
        (unsigned)r->bright,bands,reads,(unsigned long)elapsed,
        useSd?(unsigned long)timing.sd():0UL,useSd?0UL:(unsigned long)(timing.read+timing.seek),(unsigned long)fontUs,
        (unsigned long)timing.crc,(unsigned long)timing.compose,(unsigned long)timing.lcd,
        (unsigned long)timing.audio,(unsigned long)timing.maxAudio,(unsigned long)other);
    Serial.printf("[LOADUI-IO] %s path=%s openUs=%lu seekUs=%lu readUs=%lu closeUs=%lu seeks=%u reads=%u bytes=%u maxRead=%u stackHWM=%lu\n",
        r->pulseOnly?"PULSE":"DRAW",scratchBytes==kBatchScratchBytes?"BATCH":"ROW",
        (unsigned long)timing.open,(unsigned long)timing.seek,(unsigned long)timing.read,
        (unsigned long)timing.close,timing.seeks,reads,timing.bytesRead,timing.maxRead,
        (unsigned long)uxTaskGetStackHighWaterMark(nullptr));
    if(useSd)Serial.printf("[LOADUI-SD] %s source=sd bytes=%u assetSdOpens=%u assetSdReads=%u residentRam=0 firstLcdUs=%u retainedBase=%u retainedPack=%u modal=%u\n",
        ok?"PASS":"FAIL",timing.bytesRead,timing.opens,reads,(unsigned)firstLcdUs,
        sdBase?1U:0U,sdPack?1U:0U,(unsigned)EspEntranceMusic_modalSdReady());
    else Serial.printf("[LOADUI-ROM] %s source=app-flash bytes=%u assetSdOpens=0 assetSdReads=0 residentRam=0 fontUs=%lu firstLcdUs=%u\n",
        ok?"PASS":"FAIL",timing.bytesRead,(unsigned long)fontUs,(unsigned)firstLcdUs);
    if(!ok || !selectorOwner)priorValid=false;
    else if(!r->pulseOnly){priorReport=*r;priorValid=true;}
    else if(priorValid && priorReport.page==r->page &&
            priorReport.focus==r->focus && priorReport.saving==r->saving)
        priorReport.bright=r->bright;
    else priorValid=false;
    if(!r->pulseOnly)
        Serial.printf("[LOADUI-REGION] %s mask=%08lx bands=%u/%u fullBands=30 bytes=%u owner=%u\n",
                      regional?"REGION":"FULL",(unsigned long)dirty,bands,expected,timing.bytesRead,selectorOwner?1U:0U);
    return ok?1:0;
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
namespace {
// Independent historical bitwise oracle, diagnostic ELF only.
uint32_t referenceCrc(const uint8_t* p,size_t n) {
    uint32_t c=0xffffffffU;
    while(n--){c^=*p++;for(int i=0;i<8;++i)c=(c>>1)^(0xedb88320U&(0U-(c&1U)));}
    return c^0xffffffffU;
}
bool referenceOverlay(File& pack,uint16_t* band,uint8_t* scratch,int top,
                      unsigned id,int x,int y,unsigned& reads) {
    const Part& p=parts[id];
    const int first=top>y?top:y, last=top+B<y+p.h?top+B:y+p.h;
    if(first>=last)return true;
    const unsigned row=(unsigned)(first-y), count=(unsigned)(last-first);
    const size_t stride=(size_t)p.w*2U;
    if(stride>kOverlayBytes || !pack.seek(p.offset+row*stride))return false;
    for(unsigned i=0;i<count;++i){
        ++reads;
        if(pack.read(scratch,stride)!=stride ||
           referenceCrc(scratch,stride)!=p.crc[row+i])return false;
        memcpy(band+(first-top+i)*W+x,scratch,stride);
    }
    return true;
}
bool referenceOverlays(File& pack,uint16_t* band,uint8_t* scratch,int top,
                       const EspLoadSaveReport& r,unsigned& reads) {
    for(unsigned row=0;row<ESP_LOAD_SAVE_ROWS;++row)
        if(r.rows[row].slot && (!r.pulseOnly || row==r.focus))
            if(!referenceOverlay(pack,band,scratch,top,
                row==r.focus && r.armed && r.bright?1U:0U,8,
                ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*row,reads))return false;
    if(!r.pulseOnly && r.page==0U &&
       !referenceOverlay(pack,band,scratch,top,2,8,201,reads))return false;
    if(!r.pulseOnly && r.page==ESP_LOAD_SAVE_PAGES-1 &&
       !referenceOverlay(pack,band,scratch,top,3,232,201,reads))return false;
    return true;
}
bool compareDraw(const EspLoadSaveReport& r,uint8_t* fast,uint8_t* slow,size_t capacity) {
    RomReader base{kLoadBaseRom,sizeof(kLoadBaseRom),0};
    RomReader pack{kLoadPackRom,sizeof(kLoadPackRom),0};
    File referenceBase,reference;
    bool ok=(r.pulseOnly || openExact(referenceBase,"/doomrpg/img/load_save/base_p3.rgb565",kBaseBytes)) &&
        openExact(reference,"/doomrpg/img/load_save/overlays_p3.rgb565",kPackBytes);
    unsigned fastReads=0,slowReads=0,bands=0;
    uint32_t cursor=UINT32_MAX;
    DrawTiming t;
    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r.focus;
    const int first=r.pulseOnly?(rowTop/B)*B:0;
    const int end=r.pulseOnly?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;
    auto* a=reinterpret_cast<uint16_t*>(fast);
    auto* b=reinterpret_cast<uint16_t*>(slow);
    for(int top=first;ok && top<end;top+=B){
        if(r.pulseOnly)memset(fast,0,kBandBytes);
        else {
            ok=readRaw(base,fast,kBandBytes,fastReads,t) &&
               checkCrc(fast,kBandBytes,kLoadBaseCrc[top/B],t) &&
               referenceCrc(fast,kBandBytes)==kLoadBaseCrc[top/B];
            ++slowReads; // same base bytes, one logical read per path
        }
        if(!ok)break;
        if(r.pulseOnly)memset(slow,0,kBandBytes);
        else ok=referenceBase.read(slow,kBandBytes)==kBandBytes &&
            referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&
            memcmp(fast,slow,kBandBytes)==0;
        if(!ok)break;
        ok=composeOverlays(pack,a,fast+kBandBytes,capacity,cursor,top,r,fastReads,t) &&
           referenceOverlays(reference,b,slow+kBandBytes,top,r,slowReads);
        if(!ok)break;
        paint(a,top,r);paint(b,top,r);
        ok=memcmp(fast,slow,kBandBytes)==0;
        if(ok)++bands;
    }
    if(referenceBase)referenceBase.close();
    if(reference)reference.close();
    ok=ok && bands==(unsigned)((end-first)/B) &&
        (capacity==kOverlayBytes?fastReads==slowReads:fastReads<slowReads);
    Serial.printf("[CYDTEST] LOADUI-RGB %s page=%u mode=%s pulse=%u bright=%u bands=%u fastReads=%u rowReads=%u capacity=%u fastSource=ROM referenceSource=SD userIO=0\n",
        ok?"PASS":"FAIL",(unsigned)r.page+1U,r.saving?"SAVE":"LOAD",(unsigned)r.pulseOnly,
        (unsigned)r.bright,bands,fastReads,slowReads,(unsigned)capacity);
    return ok;
}
// Same production SD reader + same production compositor versus ROM.
// No extra image buffer; exercise sparse regional ranges, grouped reads,
// pulse and both scratch capacities with the existing isolated fixture.
bool compareSdBatched(const EspLoadSaveReport& r,uint8_t* fast,uint8_t* slow,
                      size_t capacity,uint32_t mask){
    File fBase,fPack;
    DrawTiming sd,rom;
    bool ok=(r.pulseOnly||openArtFile(fBase,kSdBasePath,kBaseBytes,sd))&&
        openArtFile(fPack,kSdPackPath,kPackBytes,sd);
    SdReader base{&fBase,kBaseBytes,UINT32_MAX},pack{&fPack,kPackBytes,UINT32_MAX};
    RomReader rb{kLoadBaseRom,sizeof(kLoadBaseRom),0},rp{kLoadPackRom,sizeof(kLoadPackRom),0};
    uint32_t bc=UINT32_MAX,pc=UINT32_MAX,rbc=0,rpc=UINT32_MAX;
    unsigned reads=0,romReads=0,bands=0,expected=0;
    const int rowTop=ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROW_PITCH*r.focus;
    const int first=r.pulseOnly?(rowTop/B)*B:0;
    const int end=r.pulseOnly?((rowTop+ESP_LOAD_SAVE_ROW_H+B-1)/B)*B:H;
    for(int top=first;top<end;top+=B)if(mask&(1U<<(top/B)))++expected;
    for(int top=first;ok&&top<end;top+=B){
        if(!(mask&(1U<<(top/B))))continue;
        if(r.pulseOnly){memset(fast,0,kBandBytes);memset(slow,0,kBandBytes);}
        else ok=readBaseBand(base,fast,top,bc,reads,sd)&&
            readBaseBand(rb,slow,top,rbc,romReads,rom)&&memcmp(fast,slow,kBandBytes)==0;
        if(!ok)break;
        ok=composeOverlays(pack,reinterpret_cast<uint16_t*>(fast),fast+kBandBytes,
                           capacity,pc,top,r,reads,sd)&&
            composeOverlays(rp,reinterpret_cast<uint16_t*>(slow),slow+kBandBytes,
                            kOverlayBytes,rpc,top,r,romReads,rom);
        if(!ok)break;
        paint(reinterpret_cast<uint16_t*>(fast),top,r);
        paint(reinterpret_cast<uint16_t*>(slow),top,r);
        ok=memcmp(fast,slow,kBandBytes)==0;
        if(ok)++bands;
    }
    // Actual bounded reader must reject beyond EOF without a FAT read.
    ok=ok&&!pack.seek(kPackBytes+1U)&&pack.seek(kPackBytes-1U)&&
        pack.read(fast,2U)==0U&&pack.read(fast,1U)==1U&&pack.read(fast,1U)==0U;
    {EspSdAudioGate::MainGuard transaction;
        if(fBase)fBase.close();
        if(fPack)fPack.close();
    }
    ok=ok&&expected&&bands==expected&&sd.opens==(r.pulseOnly?1U:2U);
    Serial.printf("[CYDTEST] LOADUI-SD-RGB %s page=%u mode=%s mask=%08lx pulse=%u bands=%u/%u sdReads=%u romReads=%u bytes=%u openUs=%u seekUs=%u readUs=%u crcUs=%u capacity=%u userIO=0\n",
        ok?"PASS":"FAIL",(unsigned)r.page+1U,r.saving?"SAVE":"LOAD",(unsigned long)mask,
        (unsigned)r.pulseOnly,bands,expected,reads,romReads,sd.bytesRead,
        (unsigned)sd.open,(unsigned)sd.seek,(unsigned)sd.read,(unsigned)sd.crc,(unsigned)capacity);
    return ok;
}
// Bytewise old/new oracle: reconstruct the new screen using only the
// planned dirty bands; every omitted band must equal the previous image.
bool compareSelection(const EspLoadSaveReport& old,const EspLoadSaveReport& next,
                      uint8_t* fast,uint8_t* slow){
    const uint32_t mask=selectionBands(old,next);
    RomReader base{kLoadBaseRom,sizeof(kLoadBaseRom),0};
    RomReader pack{kLoadPackRom,sizeof(kLoadPackRom),0};
    File referenceBase,reference;
    bool ok=mask!=kAllBands && openExact(referenceBase,"/doomrpg/img/load_save/base_p3.rgb565",kBaseBytes) &&
        openExact(reference,"/doomrpg/img/load_save/overlays_p3.rgb565",kPackBytes);
    unsigned reads=0,refReads=0,bands=0,skips=0;
    uint32_t cursor=UINT32_MAX,baseCursor=0;
    DrawTiming t;
    for(int top=0;ok && top<H;top+=B){
        const bool dirty=(mask&(1U<<(top/B)))!=0;
        ok=readBaseBand(base,fast,top,baseCursor,reads,t);
        if(!ok)break;
        ok=referenceBase.read(slow,kBandBytes)==kBandBytes &&
           referenceCrc(slow,kBandBytes)==kLoadBaseCrc[top/B] &&
           memcmp(fast,slow,kBandBytes)==0;
        if(!ok)break;
        // Actual regional reader must also cope with gaps in the base.
        if(dirty){baseCursor=UINT32_MAX;ok=readBaseBand(base,fast,top,baseCursor,reads,t);}
        const EspLoadSaveReport& retained=dirty?next:old;
        ok=ok && composeOverlays(pack,reinterpret_cast<uint16_t*>(fast),fast+kBandBytes,
                   kBatchOverlayBytes,cursor,top,next,reads,t) &&
           referenceOverlays(reference,reinterpret_cast<uint16_t*>(slow),slow+kBandBytes,
                   top,retained,refReads);
        if(!ok)break;
        paint(reinterpret_cast<uint16_t*>(fast),top,next);
        paint(reinterpret_cast<uint16_t*>(slow),top,retained);
        ok=memcmp(fast,slow,kBandBytes)==0;
        if(dirty)++bands;else ++skips;
    }
    if(referenceBase)referenceBase.close();
    if(reference)reference.close();
    ok=ok && bands+skips==30U && skips>0U;
    Serial.printf("[CYDTEST] LOADUI-REGION %s page=%u mode=%s mask=%08lx bands=%u skipped=%u fastSource=ROM referenceSource=SD userIO=0\n",
                  ok?"PASS":"FAIL",(unsigned)next.page+1U,next.saving?"SAVE":"LOAD",
                  (unsigned long)mask,bands,skips);
    return ok;
}
CydTestResult setupUi(void*,uint8_t id){
    return id>=1U && id<=8U && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult stepUi(void*,uint8_t id){
    uint8_t* fast=(uint8_t*)heap_caps_malloc(kBatchScratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    uint8_t* slow=(uint8_t*)heap_caps_malloc(kScratchBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    bool ok=fast && slow;
    EspLoadSaveReport r{};
    r.page=(id-1U)%4U;
    r.saving=id>4U;
    r.focus=r.page==3U?0U:(id-1U)%3U;
    r.armed=1U;r.bright=1U;r.loadEnabled=1U;
    for(unsigned i=0;i<ESP_LOAD_SAVE_ROWS;++i){
        const unsigned slot=1U+r.page*ESP_LOAD_SAVE_ROWS+i;
        if(slot>ESP_LOAD_SAVE_SLOTS)continue;
        auto& row=r.rows[i];
        row.slot=slot;row.status=i==r.focus?ESP_LOAD_SAVE_HEADER:i==0?ESP_LOAD_SAVE_EMPTY:ESP_LOAD_SAVE_UNKNOWN;
        strcpy(row.map,"ENTRANCE");row.level=3;row.hp=17;row.maxHp=40;row.armor=8;row.maxArmor=50;
        row.credits=1234;row.elapsedMs=12345678U;row.elapsedStatus=r.saving?ESP_LOAD_SAVE_TIME_PARTIAL:ESP_LOAD_SAVE_TIME_COMPLETE;
    }
    if(ok){
        RomReader bounds{kLoadPackRom,sizeof(kLoadPackRom),0};
        ok=!bounds.seek(kPackBytes+1U) && bounds.seek(kPackBytes-1U) &&
            bounds.read(fast,2U)==0U && bounds.read(fast,1U)==1U && bounds.read(fast,1U)==0U;
        const uint8_t sample[]="123456789";
        ok=ok && crc32(sample,9)==0xcbf43926U && referenceCrc(sample,9)==crc32(sample,9) &&
           crc32(sample,8)!=0xcbf43926U &&
           compareDraw(r,fast,slow,kBatchOverlayBytes) &&
           compareDraw(r,fast,slow,kOverlayBytes) &&
           compareSdBatched(r,fast,slow,kBatchOverlayBytes,kAllBands) &&
           compareSdBatched(r,fast,slow,kOverlayBytes,kAllBands);
        r.pulseOnly=1U;
        ok=ok && compareDraw(r,fast,slow,kBatchOverlayBytes) &&
            compareSdBatched(r,fast,slow,kBatchOverlayBytes,kAllBands);
        r.bright=0U;
        ok=ok && compareDraw(r,fast,slow,kBatchOverlayBytes) &&
            compareSdBatched(r,fast,slow,kBatchOverlayBytes,kAllBands);
    }
    if(ok){
        r.pulseOnly=0U;r.armed=0U;r.bright=0U;
        EspLoadSaveReport next=r;
        next.armed=1U;next.bright=1U;
        ok=compareSelection(r,next,fast,slow) &&
            compareSdBatched(next,fast,slow,kBatchOverlayBytes,selectionBands(r,next));
        r=next;
        if(r.page!=3U)next.focus=(r.focus+1U)%ESP_LOAD_SAVE_ROWS;
        next.rejected=1U;next.armed=0U;next.bright=0U;
        ok=ok && compareSelection(r,next,fast,slow) &&
            compareSdBatched(next,fast,slow,kBatchOverlayBytes,selectionBands(r,next));
        next.rows[next.focus].credits++;
        ok=ok && selectionBands(r,next)==kAllBands;
        next=r;next.page=(r.page+1U)%ESP_LOAD_SAVE_PAGES;
        ok=ok && selectionBands(r,next)==kAllBands;
        next=r;next.saving=!r.saving;
        ok=ok && selectionBands(r,next)==kAllBands;
    }
    // Regression witness for the actual resident PDM page-1 handback.
    // These are policy inputs, not simulated hardware allocations.
    ok=ok && !overlayRetentionFits(47292U,20468U) &&
       !overlayRetentionFits(49151U,32768U) &&
       !overlayRetentionFits(49152U,32767U) &&
       overlayRetentionFits(49152U,32768U) &&
       overlayRetentionFits(79360U,59380U);
    // Exercise the real read-only lease twice across explicit offset changes.
    if(ok){
        EspLoadSave_begin();
        unsigned reads=0;DrawTiming lt;
        ok=retainOverlay && openExact(retainedOverlay,"/doomrpg/img/load_save/overlays_p3.rgb565",kPackBytes) &&
           readRaw(retainedOverlay,fast,370U,reads,lt) && checkCrc(fast,370U,kLoadPart0Crc[0],lt) &&
           retainedOverlay.seek(parts[1].offset) && readRaw(retainedOverlay,fast,370U,reads,lt) &&
           checkCrc(fast,370U,kLoadPart1Crc[0],lt) && retainedOverlay.seek(0U) &&
           readRaw(retainedOverlay,fast,370U,reads,lt) && checkCrc(fast,370U,kLoadPart0Crc[0],lt);
        EspLoadSave_release();
        ok=ok && !retainedOverlay && !retainOverlay;
        Serial.printf("[CYDTEST] LOADUI-LEASE %s reads=%u open=0 userIO=0\n",ok?"PASS":"FAIL",reads);
    }
    // Real read-only negative witnesses: a wrong row CRC and a short read at EOF.
    if(ok){
        File pack;
        unsigned reads=0;
        DrawTiming t;
        ok=openExact(pack,"/doomrpg/img/load_save/overlays_p3.rgb565",kPackBytes) &&
           readRaw(pack,fast,370U,reads,t) && checkCrc(fast,370U,kLoadPart0Crc[0],t);
        if(ok){
            fast[0]^=1U;
            ok=!checkCrc(fast,370U,kLoadPart0Crc[0],t) &&
               pack.seek(kPackBytes-1U) && !readRaw(pack,fast,370U,reads,t);
        }
        if(pack)pack.close();
    }
    if(fast)heap_caps_free(fast);
    if(slow)heap_caps_free(slow);
    return ok?CYD_TEST_PASS:CYD_TEST_FAIL;
}
int teardownUi(void*,uint8_t){EspLoadSave_release();return !retainedOverlay && !sdBase && !sdPack && !selectorSd && !retainOverlay && !selectorOwner && !priorValid && CydTestFixture_idle();}
}
extern const CydTestSuite cydTestLoadUiSuite={
    "load_ui_rgb",8,30000U,setupUi,stepUi,teardownUi,
    "LOAD UI RGB",CYD_TEST_RUNTIME_ONLY,nullptr
};
#endif
