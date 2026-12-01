#include "esp_end_mission.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include "esp_audio_entrance_music.h"
#include "esp_end_mission_background.generated.h"

namespace {
constexpr size_t kStripPixels=ESP_EM_WIDTH*ESP_EM_ROWS;
constexpr size_t kStripBytes=kStripPixels*sizeof(uint16_t);
constexpr size_t kMinHeapAfterScratch=32768;
constexpr size_t kMinLargestAfterScratch=16384;
static_assert(sizeof(kEndMissionBackground)==153600U,"physical RGB565 flash background");
static_assert(kStripBytes==5120U,"bounded physical scratch");
bool displayed=false;
struct FlashIo {
    TFT_eSPI* display=nullptr;
    uint32_t lcdUs=0,pumps=0,blocks=0,firstBandUs=0,started=0;
};
static unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
static unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
static int presentBand(void* context,uint16_t y,uint16_t n,const uint16_t* pixels){
    FlashIo& s=*static_cast<FlashIo*>(context);
    if(!s.display||!pixels||!n||y+n>ESP_EM_HEIGHT)return 0;
    const uint32_t start=micros();
    s.display->startWrite();
    s.display->setAddrWindow(0,y,ESP_EM_WIDTH,n);
    s.display->pushPixels(const_cast<uint16_t*>(pixels),ESP_EM_WIDTH*n);
    s.display->endWrite();
    s.lcdUs+=micros()-start;
    if(y==0)s.firstBandUs=micros()-s.started;
    return 1;
}
static void service(void* context){
    FlashIo& s=*static_cast<FlashIo*>(context);
    ++s.pumps;
    s.blocks+=EspEntranceMusic_pumpIntermissionPreview();
    // no unconditional yield per band: TFT is idle, existing audio pump bounded
}
}
int EspEndMission_draw(TFT_eSPI* display,const EspEndMissionReport* report){
    displayed=false;
    if(!display)return 0;
    const unsigned before=heap8(),largest=largest8();
    uint16_t* strip=static_cast<uint16_t*>(
        heap_caps_malloc(kStripBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL));
    if(!strip||heap8()<kMinHeapAfterScratch||largest8()<kMinLargestAfterScratch){
        if(strip)heap_caps_free(strip);
        Serial.printf("[ENDMISSION] FALLBACK stage=draw source=app-flash reason=heap heap8=%u->%u largest8=%u->%u\n",before,heap8(),largest,largest8());
        return 0;
    }
    FlashIo s;
    s.display=display;
    const EspEndMissionIo io={&s,nullptr,nullptr,nullptr,nullptr,presentBand,service};
    EspEndMissionResult result{};
    const unsigned during=heap8(),largestDuring=largest8();
    s.started=micros();
    displayed=EspEndMission_renderFlash(&io,report,kEndMissionBackground,
        sizeof(kEndMissionBackground)/sizeof(kEndMissionBackground[0]),
        strip,kStripPixels,&result)!=0;
    const uint32_t elapsed=micros()-s.started;
    heap_caps_free(strip);
    Serial.printf("[ENDMISSION] DRAW %s source=app-flash assets=%u/29 bands=%u/30 mask=%08lx opens=0 bytes=0 sdUs=0 flashBytes=%u lcdUs=%lu firstBandUs=%lu totalUs=%lu scratch=%u audioPumps=%lu audioBlocks=%lu error=%d heap8=%u->%u->%u largest8=%u->%u->%u file=NONE scratch=FREE\n",
        displayed?"PASS":"FALLBACK",(unsigned)__builtin_popcount(result.drawnMask),
        (unsigned)result.bands,(unsigned long)result.drawnMask,
        (unsigned)sizeof(kEndMissionBackground),(unsigned long)s.lcdUs,
        (unsigned long)s.firstBandUs,(unsigned long)elapsed,(unsigned)kStripBytes,
        (unsigned long)s.pumps,(unsigned long)s.blocks,result.error,
        before,during,heap8(),largest,largestDuring,largest8());
    return displayed?1:0;
}
extern "C" int EspEndMission_isDisplayed(void){return displayed?1:0;}
extern "C" void EspEndMission_clearDisplayed(void){displayed=false;}
