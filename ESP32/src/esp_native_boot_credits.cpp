#include <string.h>
#include "esp_native_boot_legals.h"
#include "esp_native_boot_legals_sd.h"
#include "esp_boot_credits_scroll.h"
#include "esp_boot_credits_jpeg.h"
#include "esp_jpeg_rgb565.h"
#include "esp_sd_audio_gate.h"
#include "esp_audio_entrance_music.h"
#include "esp_asset_pack.h"
#include "platform_video.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>

namespace {
using namespace EspBootCredits;
Clock clockState;
JpegIndex jpegIndex={};
EspJpegRgb565::Workspace* jpegWork=nullptr;
uint32_t jpegFileBytes=0,jpegDecodeUs=0,jpegDecodes=0,firstFrameUs=0;
bool jpeg=false,compareRequested=false;
struct Block { uint32_t* data; bool wordOnly; bool owned; };
Block blocks[maxBlocks]={};
uint32_t* staging=nullptr;
constexpr uint32_t heapFloor=12288U,execFloor=8192U;
// Boot-only coexistence: the already installed worker has its own reserve.
// Never change gameplay audio admission floors. Keep extra DRAM for SD/RTOS.
constexpr uint32_t audioHeapFloor=20480U,audioDmaFloor=8192U;
constexpr unsigned maxExecBlocks=5U;
constexpr uint32_t byteCaps=MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
constexpr uint32_t execCaps=MALLOC_CAP_INTERNAL|MALLOC_CAP_EXEC|MALLOC_CAP_32BIT;
uint32_t pixelOffset=0,frames=0,maxFrameUs=0,lastFrameMs=0;
uint32_t totalFrameUs=0,totalSdUs=0,totalLcdUs=0,sdReads=0,sdBytes=0,prefetchBytes=0;
uint32_t lastPageFrames=0,lastPageAt=0,heapBefore=0,heapDuring=0,execBefore=0;
unsigned top=0,loadedEnd=0,blockCount=0,owned=0,execCount=0;
bool active=false,audioActive=false,audioStarted=false;
uint32_t allocationFloor(){return audioActive?audioHeapFloor:heapFloor;}
uint32_t heap8(){return heap_caps_get_free_size(byteCaps);}
uint32_t heapExec(){return heap_caps_get_free_size(execCaps);}
bool allocationSafe(){return heap8()>=allocationFloor()&&
    (!audioActive||heap_caps_get_largest_free_block(MALLOC_CAP_DMA)>=audioDmaFloor);}
void releaseCache(){
    for(auto& block:blocks){
        if(block.owned)heap_caps_free(block.data);
        block=Block{};
    }
    blockCount=owned=execCount=0;loadedEnd=top=0;staging=nullptr;
    PlatformVideo_clear(0);
}
bool allocateCache(){
    uint16_t* fb=PlatformVideo_framebuffer();
    if(!fb||PlatformVideo_framebufferSizeBytes()!=borrowedBlocks*blockBytes||
       (reinterpret_cast<uintptr_t>(fb)&3U))return false;
    auto* words=reinterpret_cast<uint32_t*>(fb);
    // Last borrowed block is a staging strip for byte-only SD and LCD APIs.
    for(unsigned i=0;i<borrowedBlocks-stagingBlocks;++i)
        blocks[blockCount++]={words+i*blockBytes/4U,false,false};
    staging=words+(borrowedBlocks-stagingBlocks)*blockBytes/4U;
    while(execCount<maxExecBlocks&&blockCount<maxBlocks&&
          heapExec()>=execFloor+blockBytes+256U&&
          heap_caps_get_largest_free_block(execCaps)>=blockBytes){
        auto* mem=static_cast<uint32_t*>(heap_caps_malloc(blockBytes,execCaps));
        if(!mem)break;
        if(!allocationSafe()||heapExec()<execFloor){heap_caps_free(mem);break;}
        blocks[blockCount++]={mem,true,true};++execCount;++owned;
    }
    // With no word-only storage, the staging block is another ordinary block.
    if(!execCount){
        blocks[blockCount++]={staging,false,false};staging=nullptr;
    }
    while(blockCount<maxBlocks&&heap8()>=allocationFloor()+blockBytes+256U&&
          heap_caps_get_largest_free_block(byteCaps)>=blockBytes){
        auto* mem=static_cast<uint32_t*>(heap_caps_malloc(blockBytes,byteCaps));
        if(!mem)break;
        if(!allocationSafe()){heap_caps_free(mem);break;}
        blocks[blockCount++]={mem,false,true};++owned;
    }
    heapDuring=heap8();
    Serial.printf("[CREDITSSCROLL] CACHE blocks=%u execBlocks=%u heap8=%u execFree=%u largest8=%u ringRows=%u\n",
        blockCount,execCount,(unsigned)heapDuring,(unsigned)heapExec(),
        (unsigned)heap_caps_get_largest_free_block(byteCaps),blockCount*cacheRows);
    // Allocation pressure alone is not a reason to lose the HD asset.
    if(blockCount<cacheBlocks){releaseCache();return false;}
    return true;
}
bool readRange(uint32_t offset,void* dest,size_t bytes){
    const uint32_t t=micros();
    // Give the existing audio reserve first access between bounded reads.
    const uint32_t wait=millis();
    while(EspSdAudioGate::needsRefill()&&millis()-wait<30U)delay(1);
    {
        EspSdAudioGate::Guard guard(80U);
        if(!guard||!EspNativeBootLegalsSd_read(offset,dest,bytes))return false;
    } // SD released before copying to IRAM or presenting LCD.
    totalSdUs+=micros()-t;++sdReads;sdBytes+=bytes;return true;
}
bool readJpeg(void* opaque,uint32_t offset,void* dest,size_t bytes){
    const uint32_t base=*static_cast<const uint32_t*>(opaque);
    return readRange(base+offset,dest,bytes);
}
bool readPixels(unsigned first,unsigned count,void* dest){
    if(!jpeg)return readRange(pixelOffset+first*rowBytes,dest,count*rowBytes);
    auto* out=static_cast<uint16_t*>(dest);
    while(count){
        const unsigned band=first/cacheRows,within=first%cacheRows;
        if(band>=jpegBands||!jpegWork)return false;
        const unsigned n=count<cacheRows-within?count:cacheRows-within;
        uint32_t base=jpegIndex.offsets[band];
        const uint32_t t=micros();
        const int status=EspJpegRgb565::decode(*jpegWork,readJpeg,&base,
            jpegIndex.offsets[band+1U]-base,width,cacheRows,within,n,out);
        jpegDecodeUs+=micros()-t;++jpegDecodes;
        if(status){Serial.printf("[CREDITSJPEG] DECODE-FAIL band=%u status=%d\n",band,status);return false;}
        first+=n;count-=n;out+=n*width;
    }
    return true;
}
bool fill(unsigned first,unsigned end){
    if(first>end||end>sheet||blockCount<cacheBlocks)return false;
    while(first<end){
        const Span s=span(first,end-first,blockCount*cacheRows);
        const Block& block=blocks[s.block];
        auto* dst=block.data+s.within*rowBytes/4U;
        if(block.wordOnly){
            if(!staging||!readPixels(first,s.rows,staging))return false;
            copyWords(dst,staging,s.rows*rowBytes/4U);
        }else if(!readPixels(first,s.rows,dst))return false;
        first+=s.rows;
    }
    loadedEnd=end;return true;
}
bool draw(TFT_eSPI& lcd,unsigned sourceY){
    if(sourceY>sheet-height||EspAssetPack_isOpen()||
       (EspSdAudioGate::active()&&!audioActive)||
       lcd.width()!=int(width)||lcd.height()!=int(height)||sourceY<top)return false;
    const uint32_t start=micros();
    if(blockCount>=cacheBlocks){
        const unsigned end=sourceY+height;
        const unsigned fillEnd=jpeg?jpegFillEnd(sourceY,end,blockCount*cacheRows):end;
        if(loadedEnd<fillEnd&&!fill(readStart(loadedEnd,sourceY),fillEnd))return false;
        top=sourceY;
        const uint32_t lcdStart=micros();
        lcd.startWrite();
        lcd.setAddrWindow(0,0,width,height);
        for(unsigned y=sourceY;y<end;){
            const Span s=span(y,end-y,blockCount*cacheRows);
            const Block& block=blocks[s.block];
            auto* src=block.data+s.within*rowBytes/4U;
            if(block.wordOnly){
                copyWords(staging,src,s.rows*rowBytes/4U);
                src=staging;
            }
            lcd.pushPixels(reinterpret_cast<uint16_t*>(src),s.rows*width);
            y+=s.rows;
        }
        lcd.endWrite();
        totalLcdUs+=micros()-lcdStart;
    }else{
        // Admission failure only: retain HD and exact timings via P1c strips.
        uint16_t* fb=PlatformVideo_framebuffer();
        if(!fb||PlatformVideo_framebufferSizeBytes()<stripRows*rowBytes)return false;
        for(unsigned y=0;y<height;y+=stripRows){
            if(!readPixels(sourceY+y,stripRows,fb))return false;
            const uint32_t t=micros();
            lcd.startWrite();lcd.setAddrWindow(0,y,width,stripRows);
            lcd.pushPixels(fb,stripRows*width);lcd.endWrite();
            totalLcdUs+=micros()-t;
        }
        top=sourceY;
    }
    const uint32_t elapsed=micros()-start;
    if(elapsed>maxFrameUs)maxFrameUs=elapsed;
    totalFrameUs+=elapsed;++frames;lastFrameMs=millis();
    return true;
}
bool prefetch(){
    if(blockCount<cacheBlocks||clockState.moving||clockState.page+1U==pages)return true;
    const unsigned end=reserveEnd(top,blockCount*cacheRows);
    if(loadedEnd>=end)return true;
    const Span s=span(loadedEnd,end-loadedEnd,blockCount*cacheRows);
    const unsigned next=loadedEnd+s.rows;
    if(!fill(loadedEnd,next))return false;
    prefetchBytes+=s.rows*rowBytes;
    if(loadedEnd==end)
        Serial.printf("[CREDITSSCROLL] PREFETCH page=%u nextRows=%u bytes=%u at=%u\n",
            clockState.page+1U,loadedEnd-(top+height),(unsigned)prefetchBytes,(unsigned)millis());
    return true;
}
void reportPass(const char* reason){
    if(jpegWork){heap_caps_free(jpegWork);jpegWork=nullptr;}
    Serial.printf("[CREDITSJPEG] END mode=%s fileBytes=%u bandsDecoded=%u decodeInclSdUs=%u firstFrameUs=%u workspaceReleased=1\n",
        jpeg?"jpeg-bands":"bmp",(unsigned)jpegFileBytes,(unsigned)jpegDecodes,(unsigned)jpegDecodeUs,(unsigned)firstFrameUs);
    Serial.printf("[CREDITSSCROLL] END reason=%s frames=%u maxFrameUs=%u sd=closed audio=%s frameUs=%u sdUs=%u lcdUs=%u bytes=%u sdReads=%u prefetchBytes=%u heapBefore=%u heapDuring=%u heapAfter=%u execBefore=%u execAfter=%u ownedBlocks=%u\n",
        reason,(unsigned)frames,(unsigned)maxFrameUs,audioStarted?"on":"off",(unsigned)totalFrameUs,
        (unsigned)totalSdUs,(unsigned)totalLcdUs,(unsigned)sdBytes,
        (unsigned)sdReads,(unsigned)prefetchBytes,(unsigned)heapBefore,(unsigned)heapDuring,
        (unsigned)heap8(),(unsigned)execBefore,(unsigned)heapExec(),owned);
    Serial.printf("[CREDITSAB] PASS-END mode=%s reason=%s audioRetained=%u\n",
        jpeg?"jpeg-bands":"bmp",reason,audioActive?1U:0U);
}
void finish(const char* reason){
    // No SD mutex held at join. No cache or file survives the boot owner.
    if(strcmp(reason,"timer")==0||strcmp(reason,"touch")==0)
        EspEntranceMusic_handoffBootCredits();
    else EspEntranceMusic_stopBootCredits();
    audioActive=false;
    releaseCache();EspNativeBootLegalsSd_close();
    reportPass(reason);
    jpeg=false;compareRequested=false;active=false;
}
void resetPass(){
    jpegFileBytes=jpegDecodeUs=jpegDecodes=firstFrameUs=0;
    frames=maxFrameUs=totalFrameUs=totalSdUs=totalLcdUs=sdReads=sdBytes=prefetchBytes=0;
    lastPageFrames=lastPageAt=heapDuring=0;
    heapBefore=heap8();execBefore=heapExec();
}
// Only FAT operations are gated; no allocation, decoder or LCD under mutex.
bool readJpegIndex(uint32_t& size){
    uint8_t header[jpegHeaderBytes];
    EspSdAudioGate::yieldToRefill();
    EspSdAudioGate::Guard guard(80U);
    return guard&&EspNativeBootLegalsSd_openPath("/doomrpg/img/credits.jpb",&size)&&
        EspNativeBootLegalsSd_read(0,header,sizeof(header))&&jpegIndex.parse(header,sizeof(header),size);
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
bool beginJpegPass(TFT_eSPI& lcd){
    // Diagnostic A/B: retain the original music task, file, cursor and DMA.
    EspSdAudioGate::yieldToRefill();
    {
        EspSdAudioGate::Guard guard(80U);
        if(!guard)return false;
        EspNativeBootLegalsSd_close();
    }
    releaseCache();
    reportPass("ab-switch");
    compareRequested=false;
    resetPass();jpeg=true;
    uint32_t size=0;
    if(!readJpegIndex(size))return false;
    jpegFileBytes=size;
    jpegWork=static_cast<EspJpegRgb565::Workspace*>(heap_caps_malloc(sizeof(EspJpegRgb565::Workspace),byteCaps));
    if(!jpegWork)return false;
    Serial.printf("[CREDITSJPEG] SELECT mode=jpeg-bands fileBytes=%u workspace=%u\n",
        (unsigned)jpegFileBytes,(unsigned)sizeof(EspJpegRgb565::Workspace));
    if(!allocateCache())return false;
    Serial.printf("[CREDITSAB] SWITCH bmp->jpeg-bands audioRetained=%u reserveStatus=%u\n",
        audioActive?1U:0U,EspSdAudioGate::reserveStatus());
    Serial.printf("[CREDITSSCROLL] BEGIN audio=%s cache=ring-rgb565 ringRows=%u prefetchRows=%u\n",
        audioActive?"on":"off",blockCount*cacheRows,blockCount*cacheRows-height);
    const uint32_t firstStart=micros();
    if(!draw(lcd,0))return false;
    firstFrameUs=micros()-firstStart;
    clockState.reset(millis());pageLog();return true;
}
}
bool EspNativeBootCredits_active(){return active;}
bool EspNativeBootCredits_begin(TFT_eSPI& lcd){
    if(active||EspAssetPack_isOpen()||EspSdAudioGate::active())return false;
    uint8_t header[66];uint32_t size=0;
    jpeg=false;audioActive=audioStarted=false;
    resetPass();
    // Valid JPB opts into double intro. No JPB means single BMP boot.
    compareRequested=readJpegIndex(size);
    EspNativeBootLegalsSd_close();
    Serial.printf("[CREDITSAB] BEGIN mode=%s order=bmp-first\n",
        compareRequested?"paired":"bmp-only");
    Serial.println("[CREDITSJPEG] SELECT mode=bmp fileBytes=0 workspace=0");
    if(!EspNativeBootLegalsSd_open(&size)||
       !EspNativeBootLegalsSd_read(0,header,sizeof(header))||
       !EspBootCredits::parse(header,sizeof(header),size,pixelOffset)){
        EspNativeBootLegalsSd_close();
        Serial.println("[CREDITSSCROLL] FALLBACK reason=missing-invalid-or-read g.bmp");
        return false;
    }
    Serial.printf("[CREDITSSCROLL] ADMISSION heap8=%u execFree=%u largest8=%u largestExec=%u\n",
        (unsigned)heap8(),(unsigned)heapExec(),
        (unsigned)heap_caps_get_largest_free_block(byteCaps),
        (unsigned)heap_caps_get_largest_free_block(execCaps));
    // Install and prime the bounded Core0 worker while the boot heap is
    // still free. If a full window cannot coexist, graphics win.
    audioActive=EspEntranceMusic_startBootCredits()!=0;
    bool cached=allocateCache();
    if(!cached&&audioActive){
        EspEntranceMusic_stopBootCredits();audioActive=false;
        Serial.println("[CREDITSMUSIC] FALLBACK reason=cache-priority");
        cached=allocateCache();
    }
    audioStarted=audioActive;
    if(!cached)Serial.println("[CREDITSSCROLL] CACHE-DEGRADED mode=hd-strips reason=admission");
    active=true;
    Serial.printf("[CREDITSSCROLL] BEGIN audio=%s cache=%s ringRows=%u prefetchRows=%u\n",
        audioActive?"on":"off",cached?"ring-rgb565":"strips-rgb565",blockCount*cacheRows,
        cached?blockCount*cacheRows-height:0U);
    const uint32_t firstStart=micros();
    if(!draw(lcd,0)){finish("first-read-failed");return false;}
    firstFrameUs=micros()-firstStart;
    clockState.reset(millis());pageLog();return true;
}
int EspNativeBootCredits_service(TFT_eSPI& lcd,bool touchEdge){
    if(!active)return 0;
    if(touchEdge){finish("touch");return 2;}
    if(audioActive&&!EspEntranceMusic_serviceBootCredits()){
        audioActive=false;
        Serial.println("[CREDITSMUSIC] FALLBACK reason=worker-stopped");
    }
    const int y=clockState.target(millis());
    if(y==-2){
        if(compareRequested&&!jpeg){
            if(beginJpegPass(lcd))return 1;
            Serial.println("[CREDITSAB] FAIL reason=jpeg-switch-or-admission");
            finish("ab-switch-failed");return 0;
        }
        Serial.printf("[CREDITSAB] COMPLETE paired=%u audioStillActive=%u\n",
            jpeg?1U:0U,audioActive?1U:0U);
        finish("timer");return 2;
    }
    if(y<0){
        if(!prefetch()){finish("prefetch-failed");return 0;}
        return 1;
    }
    if(!draw(lcd,unsigned(y))){finish("read-failed");return 0;}
    if(clockState.presented(unsigned(y),millis()))pageLog();
    return 1;
}
