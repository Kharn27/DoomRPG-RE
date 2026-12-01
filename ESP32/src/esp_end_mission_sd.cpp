#include "esp_end_mission.h"
#include <Arduino.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <mbedtls/sha256.h>
#include <stdio.h>
#include "esp_asset_pack.h"
#include "esp_audio_entrance_music.h"

namespace {
constexpr size_t kPreflightBytes=5120;
constexpr size_t kMinHeapAfterScratch=32768;
constexpr size_t kMinLargestAfterScratch=16384;
bool preflightReady=false,displayed=false;
struct SdIo {
    File file;
    TFT_eSPI* display=nullptr;
    uint32_t size=0,sdUs=0,lcdUs=0,bytes=0,opens=0,pumps=0,blocks=0;
    bool pumping=false;
};
static unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
static unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
static void closeFile(void* context){
    SdIo& s=*static_cast<SdIo*>(context);
    if(s.file){const uint32_t start=micros();s.file.close();s.sdUs+=micros()-start;}
    s.size=0;
}
static int openFile(void* context,const char* id,uint32_t* bytes){
    SdIo& s=*static_cast<SdIo*>(context);
    char path[80];
    closeFile(context);
    const int len=snprintf(path,sizeof(path),"/doomrpg/img/end_mission_%s.bmp",id);
    if(len<0||len>=(int)sizeof(path)||!bytes)return 0;
    const uint32_t start=micros();
    s.file=SD.open(path,FILE_READ);
    ++s.opens;
    const bool ok=s.file&&!s.file.isDirectory()&&s.file.size()<=UINT32_MAX;
    if(ok)s.size=(uint32_t)s.file.size();
    s.sdUs+=micros()-start;
    *bytes=s.size;
    return ok?1:0;
}
static int readAt(void* context,uint32_t offset,void* dst,size_t n){
    SdIo& s=*static_cast<SdIo*>(context);
    if(!s.file||!dst||offset>s.size||n>s.size-offset)return 0;
    const uint32_t start=micros();
    const bool ok=(s.file.position()==offset||s.file.seek(offset))&&
        s.file.read(static_cast<uint8_t*>(dst),n)==n;
    s.sdUs+=micros()-start;
    if(ok)s.bytes+=(uint32_t)n;
    return ok?1:0;
}
static int hex(char c){
    return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;
}
static int verify(void* context,const char* expected,uint8_t* scratch,size_t cap){
    SdIo& s=*static_cast<SdIo*>(context);
    mbedtls_sha256_context sha;
    uint8_t digest[32];
    mbedtls_sha256_init(&sha);
    int status=mbedtls_sha256_starts_ret(&sha,0);
    uint32_t pos=0;
    while(status==0&&pos<s.size){
        const size_t n=s.size-pos<cap?s.size-pos:cap;
        if(!readAt(context,pos,scratch,n))status=-1;
        else status=mbedtls_sha256_update_ret(&sha,scratch,n);
        pos+=(uint32_t)n;
        yield(); /* prior music quiesced; no SD producer while file is open */
    }
    if(status==0)status=mbedtls_sha256_finish_ret(&sha,digest);
    mbedtls_sha256_free(&sha);
    if(status!=0)return 0;
    for(unsigned i=0;i<32U;++i){
        const int hi=hex(expected[2*i]),lo=hex(expected[2*i+1]);
        if(hi<0||lo<0||digest[i]!=(uint8_t)((hi<<4)|lo))return 0;
    }
    return 1;
}
static int presentBand(void* context,uint16_t y,uint16_t n,const uint16_t* pixels){
    SdIo& s=*static_cast<SdIo*>(context);
    if(!s.display||s.file||!pixels||!n||y+n>ESP_EM_HEIGHT)return 0;
    const uint32_t start=micros();
    s.display->startWrite();
    s.display->setAddrWindow(0,y,ESP_EM_WIDTH,n);
    s.display->pushPixels(const_cast<uint16_t*>(pixels),ESP_EM_WIDTH*n);
    s.display->endWrite();
    s.lcdUs+=micros()-start;
    return 1;
}
static void service(void* context){
    SdIo& s=*static_cast<SdIo*>(context);
    if(s.pumping&&!s.file){
        ++s.pumps;
        s.blocks+=EspEntranceMusic_pumpIntermissionPreview();
    }
    yield();
}
static EspEndMissionIo ioFor(SdIo& s){
    EspEndMissionIo io={&s,openFile,readAt,closeFile,verify,presentBand,service};
    return io;
}
static const char* reason(const EspEndMissionResult& r){
    switch(r.error){
    case ESP_EM_OK:return "none";case ESP_EM_OPEN:return "open";
    case ESP_EM_HEADER:return "header";case ESP_EM_HASH:return "sha256";
    case ESP_EM_READ:return "short-read";case ESP_EM_PRESENT:return "present";
    case ESP_EM_TEXT:return "text";default:return "invalid";
    }
}
static const char* assetName(const EspEndMissionResult& r){
    const EspEndMissionAsset* a=r.failedAsset<0?nullptr:
        EspEndMission_asset((unsigned)r.failedAsset);
    return a?a->id:"none";
}
}
extern "C" void EspEndMission_prepare(void){
    displayed=false;preflightReady=false;
    const unsigned before=heap8(),largest=largest8();
    if(EspAssetPack_isOpen()||!EspAssetPack_musicSdSafe()){
        Serial.println("[ENDMISSION] FALLBACK stage=preflight reason=sd-owner");return;
    }
    uint8_t* scratch=static_cast<uint8_t*>(heap_caps_malloc(kPreflightBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL));
    if(!scratch){
        Serial.println("[ENDMISSION] FALLBACK stage=preflight reason=alloc");return;
    }
    SdIo s;
    EspEndMissionIo io=ioFor(s);
    EspEndMissionResult result{};
    const uint32_t start=micros();
    preflightReady=EspEndMission_preflight(&io,scratch,kPreflightBytes,&result)!=0;
    closeFile(&s);
    heap_caps_free(scratch);
    Serial.printf("[ENDMISSION] PREFLIGHT %s assets=%u/29 opens=%lu bytes=%lu sdUs=%lu totalUs=%lu scratch=%u reason=%s asset=%s heap8=%u->%u largest8=%u->%u file=CLOSED scratch=FREE\n",
        preflightReady?"PASS":"FALLBACK",(unsigned)result.validated,(unsigned long)s.opens,
        (unsigned long)s.bytes,(unsigned long)s.sdUs,(unsigned long)(micros()-start),
        (unsigned)kPreflightBytes,reason(result),assetName(result),before,heap8(),largest,largest8());
}
int EspEndMission_draw(TFT_eSPI* display,const EspEndMissionReport* report){
    displayed=false;
    const bool ready=preflightReady;
    preflightReady=false; /* one shot even after failure */
    if(!ready||!display||EspAssetPack_isOpen()||!EspAssetPack_musicSdSafe())return 0;
    const unsigned before=heap8(),largest=largest8();
    EspEndMissionScratch* scratch=static_cast<EspEndMissionScratch*>(
        heap_caps_malloc(sizeof(EspEndMissionScratch),MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL));
    if(!scratch||heap8()<kMinHeapAfterScratch||largest8()<kMinLargestAfterScratch){
        if(scratch)heap_caps_free(scratch);
        Serial.printf("[ENDMISSION] FALLBACK stage=draw reason=heap heap8=%u->%u largest8=%u->%u\n",before,heap8(),largest,largest8());
        return 0;
    }
    SdIo s;
    s.display=display;s.pumping=true;
    EspEndMissionIo io=ioFor(s);
    EspEndMissionResult result{};
    const unsigned during=heap8(),largestDuring=largest8();
    const uint32_t start=micros();
    service(&s);
    displayed=EspEndMission_render(&io,report,scratch,&result)!=0;
    closeFile(&s);
    service(&s);
    heap_caps_free(scratch);
    const uint32_t elapsed=micros()-start;
    Serial.printf("[ENDMISSION] DRAW %s assets=%u/29 bands=%u/30 mask=%08lx opens=%lu bytes=%lu sdUs=%lu lcdUs=%lu totalUs=%lu scratch=%u audioPumps=%lu audioBlocks=%lu reason=%s asset=%s heap8=%u->%u->%u largest8=%u->%u->%u file=CLOSED scratch=FREE\n",
        displayed?"PASS":"FALLBACK",(unsigned)__builtin_popcount(result.drawnMask),
        (unsigned)result.bands,(unsigned long)result.drawnMask,(unsigned long)s.opens,(unsigned long)s.bytes,
        (unsigned long)s.sdUs,(unsigned long)s.lcdUs,(unsigned long)elapsed,
        (unsigned)sizeof(EspEndMissionScratch),(unsigned long)s.pumps,(unsigned long)s.blocks,
        reason(result),assetName(result),before,during,heap8(),largest,largestDuring,largest8());
    return displayed?1:0;
}
extern "C" int EspEndMission_isDisplayed(void){return displayed?1:0;}
extern "C" void EspEndMission_clearDisplayed(void){displayed=false;preflightReady=false;}
