#include "esp_end_mission.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include "esp_audio_entrance_music.h"
#include <SD.h>
#include "esp_sd_audio_gate.h"
#include "esp_asset_pack.h"
#include "esp_native_font_sd.h"
#include "esp_end_mission_sd.generated.h"

namespace {
constexpr size_t kStripPixels=ESP_EM_WIDTH*ESP_EM_ROWS;
constexpr size_t kStripBytes=kStripPixels*sizeof(uint16_t);
constexpr size_t kMinHeapAfterScratch=32768;
constexpr size_t kMinLargestAfterScratch=16384;
static_assert(sizeof(kEndMissionStripCrc)==120U,"30 physical CRC32 values");
static_assert(kStripBytes==5120U,"bounded physical scratch");
bool displayed=false;
struct SdIo {
    TFT_eSPI* display=nullptr;
    File file;
    bool death=false;
    bool fourActions=false;
    uint32_t lcdUs=0,pumps=0,blocks=0,firstBandUs=0,started=0;
    uint32_t opens=0,bytes=0,sdUs=0,readCalls=0;
};
static unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
static unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
static int openBackground(void* context,const char*,uint32_t* size){
    SdIo& s=*static_cast<SdIo*>(context);
    if(!EspAssetPack_musicSdSafe())return 0;
    EspNativeFontSd_suspend();
    EspSdAudioGate::MainGuard sdTransaction;
    const uint32_t start=micros();
    ++s.opens;
    s.file=SD.open(s.death?(s.fourActions?"/doomrpg/img/player_death_four_actions.rgb565":
        "/doomrpg/img/player_death_background.rgb565"):
        "/doomrpg/img/end_mission_background.rgb565",FILE_READ);
    const bool ok=s.file && !s.file.isDirectory() && s.file.size()<=UINT32_MAX;
    if(ok)*size=static_cast<uint32_t>(s.file.size());
    s.sdUs+=micros()-start;
    return ok;
}
static int readBackground(void* context,uint32_t offset,void* out,size_t count){
    EspSdAudioGate::MainGuard sdTransaction;
    SdIo& s=*static_cast<SdIo*>(context);
    if(!s.file||!out||offset!=s.bytes||count!=kStripBytes)return 0;
    const uint32_t start=micros();
    ++s.readCalls;
    const size_t got=s.file.read(static_cast<uint8_t*>(out),count);
    s.sdUs+=micros()-start;
    s.bytes+=got;
    return got==count;
}
static void closeBackground(void* context){
    EspSdAudioGate::MainGuard sdTransaction;
    SdIo& s=*static_cast<SdIo*>(context);
    const uint32_t start=micros();
    if(s.file)s.file.close();
    s.sdUs+=micros()-start;
}
static int presentBand(void* context,uint16_t y,uint16_t n,const uint16_t* pixels){
    SdIo& s=*static_cast<SdIo*>(context);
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
    SdIo& s=*static_cast<SdIo*>(context);
    ++s.pumps;
    s.blocks+=s.death?EspEntranceMusic_pumpDeathPreview():EspEntranceMusic_pumpIntermissionPreview();
    // no unconditional yield per band: TFT is idle, existing audio pump bounded
}
}
static int drawScreen(TFT_eSPI* display,const EspEndMissionReport* report,
                      const EspPlayerDeathReport* death){
    const char* tag=death?"DEATHUI":"ENDMISSION";
    if(!display)return 0;
    const unsigned before=heap8(),largest=largest8();
    uint16_t* strip=static_cast<uint16_t*>(
        heap_caps_malloc(kStripBytes,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL));
    if(!strip||heap8()<kMinHeapAfterScratch||largest8()<kMinLargestAfterScratch){
        if(strip)heap_caps_free(strip);
        Serial.printf("[%s] FALLBACK stage=draw source=sd-rgb565 reason=heap heap8=%u->%u largest8=%u->%u\n",tag,before,heap8(),largest,largest8());
        return 0;
    }
    SdIo s;
    s.display=display;
    s.death=death!=nullptr;
    s.fourActions=death&&death->mapId!=1U;
    const EspEndMissionIo io={&s,openBackground,readBackground,closeBackground,nullptr,presentBand,service};
    EspEndMissionResult result{};
    const unsigned during=heap8(),largestDuring=largest8();
    s.started=micros();
    const bool ok=death?EspPlayerDeath_renderSd(&io,death,s.fourActions?kPlayerDeathFourStripCrc:kPlayerDeathStripCrc,30,strip,kStripPixels,&result)!=0:
        EspEndMission_renderSd(&io,report,kEndMissionStripCrc,30,strip,kStripPixels,&result)!=0;
    const uint32_t elapsed=micros()-s.started;
    heap_caps_free(strip);
    Serial.printf("[%s] DRAW %s source=sd-rgb565 assets=%u/%u bands=%u/30 mask=%08lx opens=%lu reads=%lu bytes=%lu sdUs=%lu flashBytes=%u lcdUs=%lu firstBandUs=%lu totalUs=%lu scratch=%u audioPumps=%lu audioBlocks=%lu error=%d heap8=%u->%u->%u largest8=%u->%u->%u file=NONE scratch=FREE\n",
        tag,ok?"PASS":"FALLBACK",(unsigned)__builtin_popcount(result.drawnMask),death?31U:29U,
        (unsigned)result.bands,(unsigned long)result.drawnMask,
        (unsigned long)s.opens,(unsigned long)s.readCalls,(unsigned long)s.bytes,
        (unsigned long)s.sdUs,(unsigned)sizeof(kEndMissionStripCrc),(unsigned long)s.lcdUs,
        (unsigned long)s.firstBandUs,(unsigned long)elapsed,(unsigned)kStripBytes,
        (unsigned long)s.pumps,(unsigned long)s.blocks,result.error,
        before,during,heap8(),largest,largestDuring,largest8());
    if(death)Serial.printf("[DEATHUI] FOOTER variant=%s result=%s\n",s.fourActions?"art-four":"art-three",ok?"PASS":"FALLBACK");
    return ok?1:0;
}
int EspEndMission_draw(TFT_eSPI* display,const EspEndMissionReport* report){
    displayed=drawScreen(display,report,nullptr)!=0;
    return displayed?1:0;
}
int EspPlayerDeath_draw(TFT_eSPI* display,const EspPlayerDeathReport* report){
    if(!report)return 0;
    return drawScreen(display,nullptr,report);
}
extern "C" int EspEndMission_isDisplayed(void){return displayed?1:0;}
extern "C" void EspEndMission_clearDisplayed(void){displayed=false;}
