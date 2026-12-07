#include "esp_level_up_ui.h"
#include <Arduino.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <esp_heap_caps.h>
#include <string.h>
#include "esp_asset_pack.h"
#include "esp_audio_entrance_music.h"
#include "esp_native_font_sd.h"
#include "esp_sd_audio_gate.h"
namespace {
unsigned heap8(){return (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT);}
unsigned largest8(){return (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);}
bool openExact(File& f,const char* path,size_t size){
    f=SD.open(path,FILE_READ);
    return f && !f.isDirectory() && f.size()==size;
}
/* Draw-local handles. No SD mutex is held during composition or LCD push. */
int render(TFT_eSPI* display,const EspNativeGameplayLevelUpView* view,bool dry){
    if(!EspLevelUpUi_validate(view) || !EspAssetPack_musicSdSafe() ||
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
    File base,health;
    bool ok;
    const char* reason="base-open-or-size";
    unsigned bands=0,rows=0;
    uint32_t fnv=2166136261U;
    {
        EspSdAudioGate::MainGuard guard;
        ok=openExact(base,ESP_LU_BASE_PATH,ESP_LU_BYTES*ESP_LU_BANDS);
        if(ok){
            reason="health-open-or-size";
            ok=openExact(health,ESP_LU_HEALTH_PATH,ESP_LU_HEALTH_W*ESP_LU_HEALTH_H*2U);
        }
    }
    uint16_t row[ESP_LU_HEALTH_W];
    for(int top=0;ok && top<ESP_LU_HEIGHT;top+=ESP_LU_ROWS){
        {
            EspSdAudioGate::MainGuard guard;
            reason="base-read";
            ok=base.read(reinterpret_cast<uint8_t*>(band),ESP_LU_BYTES)==ESP_LU_BYTES;
            if(ok){
                reason="base-crc";
                ok=EspLevelUpUi_crc(band,ESP_LU_BYTES)==EspLevelUpUi_baseCrc[top/ESP_LU_ROWS];
            }
            for(int y=top;ok && y<top+ESP_LU_ROWS;y++){
                if(y<ESP_LU_HEALTH_Y || y>=ESP_LU_HEALTH_Y+ESP_LU_HEALTH_H)continue;
                reason="health-read";
                ok=health.read(reinterpret_cast<uint8_t*>(row),sizeof(row))==sizeof(row);
                if(ok){
                    reason="health-crc";
                    ok=EspLevelUpUi_crc(row,sizeof(row))==EspLevelUpUi_healthCrc[y-ESP_LU_HEALTH_Y];
                }
                if(ok){memcpy(band+(y-top)*ESP_LU_WIDTH+ESP_LU_HEALTH_X,row,sizeof(row));++rows;}
            }
        }
        if(!ok)break;
        reason="compose";
        if(!EspLevelUpUi_composeBand(band,ESP_LU_PIXELS,top,view)){ok=false;break;}
        const uint8_t* bytes=reinterpret_cast<const uint8_t*>(band);
        for(unsigned i=0;i<ESP_LU_BYTES;i++){fnv^=bytes[i];fnv*=16777619U;}
        if(!dry){
            display->startWrite();
            display->setAddrWindow(0,top,ESP_LU_WIDTH,ESP_LU_ROWS);
            display->pushPixels(band,ESP_LU_PIXELS);
            display->endWrite();
            EspEntranceMusic_pumpGameplay();
        }
        ++bands;
    }
    {
        EspSdAudioGate::MainGuard guard;
        if(base)base.close();
        if(health)health.close();
    }
    heap_caps_free(band);
    ok=ok && bands==ESP_LU_BANDS && rows==ESP_LU_HEALTH_H;
    Serial.printf("[LEVELUP-UI] %s %s source=sd-rgb565 reason=%s bands=%u/30 healthRows=%u/11 physicalFNV=%08lx scratch=5120 rowScratch=254 totalUs=%lu heap8=%u->%u->%u largest8=%u->%u file=NONE scratch=FREE\n",
                  dry?"VERIFY":"DRAW",ok?"PASS":"FALLBACK",ok?"none":reason,bands,rows,
                  (unsigned long)fnv,(unsigned long)(micros()-start),
                  before,during,heap8(),largestBefore,largest8());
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
