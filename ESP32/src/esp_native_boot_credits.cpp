#include "esp_native_boot_legals.h"
#include "esp_native_boot_legals_sd.h"
#include "esp_boot_credits_scroll.h"
#include "esp_sd_audio_gate.h"
#include "esp_asset_pack.h"
#include "platform_video.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <cstring>

namespace {
using namespace EspBootCredits;
Clock clockState;
uint16_t* blocks[cacheBlocks]={};
constexpr uint32_t heapFloor=12288U;
uint32_t pixelOffset=0,frames=0,maxFrameUs=0,lastFrameMs=0;
uint32_t totalFrameUs=0,totalSdUs=0,totalLcdUs=0,sdReads=0,sdBytes=0;
uint32_t lastPageFrames=0,lastPageAt=0,heapBefore=0,heapDuring=0;
unsigned top=0,owned=0;
bool active=false,loaded=false;
uint32_t heap8(){return heap_caps_get_free_size(MALLOC_CAP_8BIT);}
void releaseCache(){
    for(unsigned i=borrowedBlocks;i<cacheBlocks;++i){
        if(blocks[i])heap_caps_free(blocks[i]);
    }
    for(auto& ptr:blocks)ptr=nullptr;
    owned=0;loaded=false;
    // The logical framebuffer is still owned by PlatformVideo.
    PlatformVideo_clear(0);
}
bool allocateCache(){
    uint16_t* fb=PlatformVideo_framebuffer();
    if(!fb||PlatformVideo_framebufferSizeBytes()!=borrowedBlocks*blockBytes||
       heap8()<ownedBytes+heapFloor+1024U)return false;
    for(unsigned i=0;i<borrowedBlocks;++i)blocks[i]=fb+i*blockBytes/2U;
    for(unsigned i=borrowedBlocks;i<cacheBlocks;++i){
        blocks[i]=static_cast<uint16_t*>(heap_caps_malloc(blockBytes,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
        if(!blocks[i]||heap8()<heapFloor){releaseCache();return false;}
        ++owned;
    }
    heapDuring=heap8();
    return true;
}
// Ring invariant: a source row always occupies sourceY % 240. A monotonic
// viewport never overwrites a row it still needs. SD reads only new rows.
bool fill(unsigned first,unsigned end){
    if(first>end||end>sheet)return false;
    while(first<end){
        const Span s=span(first,end-first);
        const uint32_t sdStart=micros();
        if(!EspNativeBootLegalsSd_read(pixelOffset+first*rowBytes,
            blocks[s.block]+s.within*width,s.rows*rowBytes))return false;
        totalSdUs+=micros()-sdStart;++sdReads;sdBytes+=s.rows*rowBytes;
        first+=s.rows;
    }
    return true;
}
bool draw(TFT_eSPI& lcd,unsigned sourceY){
    if(sourceY>sheet-height||EspAssetPack_isOpen()||EspSdAudioGate::active()||
       lcd.width()!=int(width)||lcd.height()!=int(height)||
       owned!=cacheBlocks-borrowedBlocks||(loaded&&sourceY<top))return false;
    const uint32_t start=micros();
    const unsigned first=loaded?incomingStart(top,sourceY):sourceY;
    if(!fill(first,sourceY+height))return false;
    top=sourceY;loaded=true;
    const uint32_t lcdStart=micros();
    // Single LCD address window per frame; no SD access while LCD owns it.
    lcd.startWrite();
    lcd.setAddrWindow(0,0,width,height);
    for(unsigned y=sourceY;y<sourceY+height;){
        const Span s=span(y,sourceY+height-y);
        lcd.pushPixels(blocks[s.block]+s.within*width,s.rows*width);
        y+=s.rows;
    }
    lcd.endWrite();
    totalLcdUs+=micros()-lcdStart;
    const uint32_t elapsed=micros()-start;
    if(elapsed>maxFrameUs)maxFrameUs=elapsed;
    totalFrameUs+=elapsed;++frames;lastFrameMs=millis();
    return true;
}
void finish(const char* reason){
    releaseCache();
    EspNativeBootLegalsSd_close();
    Serial.printf("[CREDITSSCROLL] END reason=%s frames=%u maxFrameUs=%u sd=closed audio=off frameUs=%u sdUs=%u lcdUs=%u bytes=%u sdReads=%u heapBefore=%u heapDuring=%u heapAfter=%u ownedBlocks=%u\n",
        reason,(unsigned)frames,(unsigned)maxFrameUs,(unsigned)totalFrameUs,
        (unsigned)totalSdUs,(unsigned)totalLcdUs,(unsigned)sdBytes,
        (unsigned)sdReads,(unsigned)heapBefore,(unsigned)heapDuring,(unsigned)heap8(),owned);
    active=false;
}
void pageLog(){
    Serial.printf("[CREDITSSCROLL] PAGE %u/4 y=%u holdMs=3000 at=%u holdStart=%u frames=%u maxFrameUs=%u\n",
        clockState.page+1U,clockState.shown,(unsigned)lastFrameMs,(unsigned)clockState.started,
        (unsigned)frames,(unsigned)maxFrameUs);
    if(lastPageFrames)
        Serial.printf("[CREDITSSCROLL] MOVE page=%u frames=%u elapsedMs=%u\n",
            clockState.page+1U,(unsigned)(frames-lastPageFrames),(unsigned)(lastFrameMs-lastPageAt));
    lastPageFrames=frames;lastPageAt=lastFrameMs;
}
}
bool EspNativeBootCredits_active(){return active;}
bool EspNativeBootCredits_begin(TFT_eSPI& lcd){
    if(active||EspAssetPack_isOpen()||EspSdAudioGate::active())return false;
    uint8_t header[66];uint32_t size=0;
    frames=maxFrameUs=totalFrameUs=totalSdUs=totalLcdUs=sdReads=sdBytes=0;
    lastPageFrames=lastPageAt=heapDuring=0;
    heapBefore=heap8();
    if(!EspNativeBootLegalsSd_open(&size)||
       !EspNativeBootLegalsSd_read(0,header,sizeof(header))||
       !EspBootCredits::parse(header,sizeof(header),size,pixelOffset)){
        EspNativeBootLegalsSd_close();
        Serial.println("[CREDITSSCROLL] FALLBACK reason=missing-invalid-or-read g.bmp");
        return false;
    }
    if(!allocateCache()){
        finish("cache-admission-failed");
        return false;
    }
    active=true;
    Serial.printf("[CREDITSSCROLL] BEGIN audio=off cache=ring-rgb565 bytes=%u borrowed=%u owned=%u blocks=%u heapBefore=%u heapDuring=%u\n",
        height*rowBytes,borrowedBlocks*blockBytes,ownedBytes,cacheBlocks,
        (unsigned)heapBefore,(unsigned)heapDuring);
    if(!draw(lcd,0)){finish("first-read-failed");return false;}
    clockState.reset(millis());pageLog();return true;
}
int EspNativeBootCredits_service(TFT_eSPI& lcd,bool touchEdge){
    if(!active)return 0;
    if(touchEdge){finish("touch");return 2;}
    const int y=clockState.target(millis());
    if(y==-2){finish("timer");return 2;}
    if(y<0)return 1;
    if(!draw(lcd,unsigned(y))){finish("read-failed");return 0;}
    if(clockState.presented(unsigned(y),millis()))pageLog();
    return 1;
}
