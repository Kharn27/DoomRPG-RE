#include "esp_level_up_ui.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <string.h>
#include "esp_audio_entrance_music.h"
#include "esp_native_font_sd.h"
#include "esp_level_up_rom.generated.h"
#include "esp_level_up_index_lz4.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace {
static_assert((unsigned)EspLevelUpIndexLz4::Pixels==(unsigned)ESP_LU_PIXELS,"INDEX8 band geometry");
static_assert(sizeof(kLevelUpIndexLz4Rom)==57912,"P3 CI payload witness");
static_assert(sizeof(kLevelUpIndexOffsets)/sizeof(uint32_t)==ESP_LU_BANDS+1,"INDEX8 offset count");
static_assert(sizeof(kLevelUpIndexPalette)==512,"palette size");
static_assert(sizeof(kLevelUpIndexCrc)/sizeof(uint32_t)==ESP_LU_BANDS,"INDEX8 CRC size");
static_assert(sizeof(kLevelUpHealthRom)==ESP_LU_HEALTH_W*ESP_LU_HEALTH_H*2U,"health size");
unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}

/* P3 INDEX8 artwork compressed in independent flash bands. Decode into
 * the first half of existing RGB565 scratch, expand backwards in place. */
int render(TFT_eSPI* display,const EspNativeGameplayLevelUpView* view,bool dry){
    if(!EspLevelUpUi_validate(view) ||
       (!dry && (!display || display->width()!=ESP_LU_WIDTH ||
        display->height()!=ESP_LU_HEIGHT || !display->getSwapBytes())))return 0;
    const unsigned before=heap8(), largestBefore=largest8();
    if(!dry)EspNativeFontSd_suspend();
    uint16_t* band=(uint16_t*)heap_caps_malloc(ESP_LU_BYTES,MALLOC_CAP_8BIT|MALLOC_CAP_INTERNAL);
    if(!band || heap8()<32768U || largest8()<16384U){
        if(band)heap_caps_free(band);
        Serial.printf("[LEVELUP-UI] FALLBACK reason=heap heap8=%u largest8=%u\n",before,largestBefore);
        return 0;
    }
    const unsigned during=heap8();
    const uint32_t start=micros();
    const char* reason="none";
    bool ok=true;
    unsigned bands=0,rows=0,pumps=0;
    uint32_t fnv=2166136261U,flashUs=0,crcUs=0,composeUs=0,lcdUs=0,audioUs=0,expandUs=0,decodeUs=0;
    unsigned rawBands=0;
    // Same P3 palette fits in 512B on stack; no additional decode workspace.
    uint16_t palette[256];
    uint32_t paletteAt=micros();
    memcpy(palette,kLevelUpIndexPalette,sizeof palette);
    flashUs+=micros()-paletteAt;
    for(int top=0;ok && top<ESP_LU_HEIGHT;top+=ESP_LU_ROWS){
        uint32_t at=micros();
        const unsigned block=top/ESP_LU_ROWS;
        const size_t begin=kLevelUpIndexOffsets[block],end=kLevelUpIndexOffsets[block+1];
        ok=kLevelUpIndexOffsets[0]==0 &&
           kLevelUpIndexOffsets[ESP_LU_BANDS]==sizeof(kLevelUpIndexLz4Rom) &&
           EspLevelUpIndexLz4::decodeIndices(kLevelUpIndexLz4Rom,sizeof(kLevelUpIndexLz4Rom),
                                            begin,end,band,ESP_LU_PIXELS);
        decodeUs+=micros()-at;
        if(!ok){reason="index-lz4";break;}
        if(end-begin==ESP_LU_PIXELS)++rawBands;
        at=micros();
        ok=EspLevelUpIndexLz4::expand(band,ESP_LU_PIXELS,palette);
        expandUs+=micros()-at;
        if(!ok){reason="index-expand";break;}
        at=micros();
        ok=EspLevelUpUi_crc(band,ESP_LU_BYTES)==kLevelUpIndexCrc[top/ESP_LU_ROWS];
        crcUs+=micros()-at;
        if(!ok){reason="base-crc";break;}
        for(int y=top;ok && y<top+ESP_LU_ROWS;y++){
            if(y<ESP_LU_HEALTH_Y || y>=ESP_LU_HEALTH_Y+ESP_LU_HEALTH_H)continue;
            const unsigned index=y-ESP_LU_HEALTH_Y;
            const size_t bytes=ESP_LU_HEALTH_W*2U;
            uint16_t* dst=band+(y-top)*ESP_LU_WIDTH+ESP_LU_HEALTH_X;
            at=micros();
            memcpy(dst,kLevelUpHealthRom+index*bytes,bytes);
            flashUs+=micros()-at;
            at=micros();
            ok=EspLevelUpUi_crc(dst,bytes)==EspLevelUpUi_healthCrc[index];
            crcUs+=micros()-at;
            if(ok)++rows;
            else reason="health-crc";
        }
        if(!ok)break;
        at=micros();
        if(!EspLevelUpUi_composeBand(band,ESP_LU_PIXELS,top,view)){ok=false;reason="compose";break;}
        const uint8_t* bytes=reinterpret_cast<const uint8_t*>(band);
        for(unsigned i=0;i<ESP_LU_BYTES;i++){fnv^=bytes[i];fnv*=16777619U;}
        composeUs+=micros()-at;
        if(!dry){
            at=micros();
            display->startWrite();
            display->setAddrWindow(0,top,ESP_LU_WIDTH,ESP_LU_ROWS);
            display->pushPixels(band,ESP_LU_PIXELS);
            display->endWrite();
            lcdUs+=micros()-at;
            at=micros();
            EspEntranceMusic_pumpGameplay();
            audioUs+=micros()-at;
            ++pumps;
        }
        ++bands;
    }
    heap_caps_free(band);
    ok=ok && bands==ESP_LU_BANDS && rows==ESP_LU_HEALTH_H;
    Serial.printf("[LEVELUP-UI] %s %s source=app-flash reason=%s bands=%u/30 healthRows=%u/%u physicalFNV=%08lx scratch=5120 rowScratch=0 totalUs=%lu heap8=%u->%u->%u largest8=%u->%u file=NONE scratch=FREE\n",
                  dry?"VERIFY":"DRAW",ok?"PASS":"FALLBACK",reason,bands,rows,(unsigned)ESP_LU_HEALTH_H,
                  (unsigned long)fnv,(unsigned long)(micros()-start),
                  before,during,heap8(),largestBefore,largest8());
    Serial.printf("[LEVELUP-ROM] %s assetSdOpens=0 assetSdReads=0 residentRam=0 flashUs=%lu crcUs=%lu composeUs=%lu lcdUs=%lu audioUs=%lu audioPumps=%u\n",
                  ok?"PASS":"FAIL",(unsigned long)flashUs,(unsigned long)crcUs,
                  (unsigned long)composeUs,(unsigned long)lcdUs,(unsigned long)audioUs,pumps);
    Serial.printf("[LEVELUP-INDEX8-LZ4] %s payloadBytes=%u indicesBytes=%u paletteBytes=%u offsetsBytes=%u crcBytes=%u overlayBytes=%u assetsBytes=%u rawBands=%u decodeUs=%lu expandUs=%lu paletteStack=512 workspace=0 stackHwm=%u\n",
        ok?"PASS":"FAIL",(unsigned)sizeof(kLevelUpIndexLz4Rom),(unsigned)(ESP_LU_PIXELS*ESP_LU_BANDS),
        (unsigned)sizeof(kLevelUpIndexPalette),(unsigned)sizeof(kLevelUpIndexOffsets),
        (unsigned)sizeof(kLevelUpIndexCrc),(unsigned)sizeof(kLevelUpHealthRom),
        (unsigned)(sizeof(kLevelUpIndexLz4Rom)+sizeof(kLevelUpIndexPalette)+sizeof(kLevelUpIndexOffsets)+sizeof(kLevelUpIndexCrc)+sizeof(kLevelUpHealthRom)),
        rawBands,(unsigned long)decodeUs,(unsigned long)expandUs,(unsigned)uxTaskGetStackHighWaterMark(nullptr));
    return ok?1:0;
}
}
extern "C" int EspLevelUpUi_decodeArtworkBand(uint16_t* pixels,size_t count,unsigned block){
    if(!pixels||count!=ESP_LU_PIXELS||block>=ESP_LU_BANDS)return 0;
    return EspLevelUpIndexLz4::decodeIndices(kLevelUpIndexLz4Rom,sizeof(kLevelUpIndexLz4Rom),
           kLevelUpIndexOffsets[block],kLevelUpIndexOffsets[block+1],pixels,count)&&
           EspLevelUpIndexLz4::expand(pixels,count,kLevelUpIndexPalette)&&
           EspLevelUpUi_crc(pixels,ESP_LU_BYTES)==kLevelUpIndexCrc[block];
}
int EspLevelUpUi_draw(TFT_eSPI* display,const EspNativeGameplayLevelUpView* view){
    return render(display,view,false);
}
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include "cyd_test_fixture.h"
#include "../test/level_up_ui_fixture.h"
namespace {
CydTestResult setupLu(void*,uint8_t id){
    return id>=1U && id<=3U && CydTestFixture_idle()?CYD_TEST_PASS:CYD_TEST_FAIL;
}
CydTestResult stepLu(void*,uint8_t id){
    if(!LevelUpUiFixture::check(id))return CYD_TEST_FAIL;
    if(id==3U){const auto v=LevelUpUiFixture::sample(1U);if(!render(nullptr,&v,true))return CYD_TEST_FAIL;}
    Serial.printf("[CYDTEST] LEVEL-UP-UI PASS case=%u\n",(unsigned)id);
    return CYD_TEST_PASS;
}
int teardownLu(void*,uint8_t){return CydTestFixture_idle();}
}
extern const CydTestSuite cydTestLevelUpUiSuite={
    "level_up_ui",3U,5000U,setupLu,stepLu,teardownLu,"LEVEL UP UI",CYD_TEST_RUNTIME_ONLY,nullptr
};
#endif
