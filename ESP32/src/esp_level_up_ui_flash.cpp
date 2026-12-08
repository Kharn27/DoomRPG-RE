#include "esp_level_up_ui.h"
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <string.h>
#include "esp_audio_entrance_music.h"
#include "esp_native_font_sd.h"
#include "esp_level_up_rom.generated.h"
#include "esp_lz4_block.h"

namespace {
static_assert(sizeof(kLevelUpLz4Offsets)/sizeof(uint32_t)==ESP_LU_BANDS+1,"LZ4 offsets");
static_assert(sizeof(kLevelUpLz4Rom)+sizeof(kLevelUpLz4Offsets)<ESP_LU_BYTES*ESP_LU_BANDS,"LZ4 flash saving");
static_assert(sizeof(kLevelUpHealthRom)==ESP_LU_HEALTH_W*ESP_LU_HEALTH_H*2U,"health size");
unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}

/* Independent lossless blocks in app flash. Decode directly into the
 * original compositor scratch; no decoder workspace or asset SD handle. */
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
    uint32_t fnv=2166136261U,flashUs=0,crcUs=0,composeUs=0,lcdUs=0,audioUs=0,decodeUs=0;
    unsigned compressedBands=0,rawBands=0;
    if(kLevelUpLz4Offsets[0]!=0||kLevelUpLz4Offsets[ESP_LU_BANDS]!=sizeof(kLevelUpLz4Rom)){
        ok=false;reason="lz4-index";
    }
    for(int top=0;ok && top<ESP_LU_HEIGHT;top+=ESP_LU_ROWS){
        uint32_t at=micros();
        const unsigned index=top/ESP_LU_ROWS;
        const uint32_t a=kLevelUpLz4Offsets[index],b=kLevelUpLz4Offsets[index+1U];
        if(b<=a||b>sizeof(kLevelUpLz4Rom)||b-a>ESP_LU_BYTES){ok=false;reason="lz4-index";break;}
        const uint32_t count=b-a;
        if(count==ESP_LU_BYTES){
            memcpy(band,kLevelUpLz4Rom+a,count);
            flashUs+=micros()-at;++rawBands;
        }else{
            ok=EspLz4Block::decode(kLevelUpLz4Rom+a,count,reinterpret_cast<uint8_t*>(band),ESP_LU_BYTES);
            decodeUs+=micros()-at;
            if(!ok){reason="lz4-decode";break;}
            ++compressedBands;
        }
        at=micros();
        ok=EspLevelUpUi_crc(band,ESP_LU_BYTES)==EspLevelUpUi_baseCrc[top/ESP_LU_ROWS];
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
    Serial.printf("[LEVELUP-LZ4] %s compressedBytes=%u indexBytes=%u overlayBytes=%u rawBaseBytes=%u compressedBands=%u rawBands=%u decodeUs=%lu workspace=0\n",
        ok?"PASS":"FAIL",(unsigned)sizeof(kLevelUpLz4Rom),(unsigned)sizeof(kLevelUpLz4Offsets),
        (unsigned)sizeof(kLevelUpHealthRom),(unsigned)(ESP_LU_BYTES*ESP_LU_BANDS),
        compressedBands,rawBands,(unsigned long)decodeUs);
    return ok?1:0;
}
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
