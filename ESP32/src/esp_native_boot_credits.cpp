#include "esp_native_boot_legals.h"
#include "esp_native_boot_legals_sd.h"
#include "esp_boot_credits_scroll.h"
#include "esp_audio_entrance_music.h"
#include "esp_sd_audio_gate.h"
#include "esp_asset_pack.h"
#include "platform_video.h"
#include <Arduino.h>
#include <TFT_eSPI.h>

namespace {
using namespace EspBootCredits;
Clock clockState;
uint32_t pixelOffset=0, frames=0, maxFrameUs=0, lastFrameMs=0;
bool active=false;
constexpr unsigned rows=8U;
// Borrow only the first 5120 bytes of the idle logical framebuffer.
// No second framebuffer, image-wide allocation or extra image heap.
bool draw(TFT_eSPI& lcd,unsigned sourceY) {
    if(sourceY>sheet-height||EspAssetPack_isOpen()||
       lcd.width()!=int(width)||lcd.height()!=int(height)||
       PlatformVideo_framebufferSizeBytes()<rowBytes*rows)return false;
    uint16_t* scratch=PlatformVideo_framebuffer();
    if(!scratch)return false;
    const uint32_t start=micros();
    for(unsigned y=0;y<height;y+=rows) {
        // Yield at bounded strip boundaries to the existing audio reserve.
        const uint32_t wait=millis();
        while(EspSdAudioGate::needsRefill() && millis()-wait<30U) delay(1);
        {
            EspSdAudioGate::Guard guard(80U);
            if(!guard||!EspNativeBootLegalsSd_read(
                pixelOffset+(sourceY+y)*rowBytes,scratch,rowBytes*rows))return false;
        } // release SD before touching LCD, always
        lcd.startWrite();
        lcd.setAddrWindow(0,y,width,rows);
        lcd.pushPixels(scratch,width*rows);
        lcd.endWrite();
    }
    const uint32_t elapsed=micros()-start;
    if(elapsed>maxFrameUs)maxFrameUs=elapsed;
    ++frames;lastFrameMs=millis();
    return true;
}
void finish(const char* reason) {
    // Join the worker before closing either SD owner; no lock held on join.
    EspEntranceMusic_stopBootCredits();
    EspNativeBootLegalsSd_close();
    Serial.printf("[CREDITSSCROLL] END reason=%s frames=%u maxFrameUs=%u sd=closed\n",
                  reason,(unsigned)frames,(unsigned)maxFrameUs);
    active=false;
}
void pageLog() {
    Serial.printf("[CREDITSSCROLL] PAGE %u/4 y=%u holdMs=3000 at=%u holdStart=%u frames=%u maxFrameUs=%u\n",
        clockState.page+1U,clockState.shown,(unsigned)lastFrameMs,(unsigned)clockState.started,
        (unsigned)frames,(unsigned)maxFrameUs);
}
}
bool EspNativeBootCredits_active(){return active;}
bool EspNativeBootCredits_begin(TFT_eSPI& lcd) {
    if(active||EspAssetPack_isOpen())return false;
    uint8_t header[66];uint32_t size=0;
    frames=maxFrameUs=0;
    if(!EspNativeBootLegalsSd_open(&size)||
       !EspNativeBootLegalsSd_read(0,header,sizeof(header))||
       !EspBootCredits::parse(header,sizeof(header),size,pixelOffset)) {
        EspNativeBootLegalsSd_close();
        Serial.println("[CREDITSSCROLL] FALLBACK reason=missing-invalid-or-read g.bmp");
        return false;
    }
    active=true;
    // Prime the soundtrack as the first page is about to be drawn. Its
    // exact three-second hold starts only after the whole viewport is visible.
    EspEntranceMusic_startBootCredits();
    if(!draw(lcd,0)){finish("first-read-failed");return false;}
    clockState.reset(millis());
    pageLog();
    return true;
}
int EspNativeBootCredits_service(TFT_eSPI& lcd,bool touchEdge) {
    if(!active)return 0;
    if(touchEdge){finish("touch");return 2;}
    EspEntranceMusic_serviceBootCredits();
    const int y=clockState.target(millis());
    if(y==-2){finish("timer");return 2;}
    if(y<0)return 1;
    // draw() gives bounded audio priority between strips, never delays exit.
    if(!draw(lcd,unsigned(y))){finish("read-failed");return 0;}
    if(clockState.presented(unsigned(y),millis()))pageLog();
    return 1;
}
