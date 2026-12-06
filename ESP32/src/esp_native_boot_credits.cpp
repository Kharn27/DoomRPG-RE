#include "esp_native_boot_legals.h"
#include "esp_native_boot_legals_sd.h"
#include "esp_boot_credits_scroll.h"
#include "esp_sd_audio_gate.h"
#include "esp_asset_pack.h"
#include "platform_video.h"
#include <Arduino.h>
#include <TFT_eSPI.h>

namespace {
using namespace EspBootCredits;
Clock clockState;
uint32_t pixelOffset=0, frames=0, maxFrameUs=0, lastFrameMs=0;
uint32_t totalFrameUs=0, totalSdUs=0, totalLcdUs=0, sdReads=0;
uint32_t lastPageFrames=0, lastPageAt=0;
bool active=false;
constexpr unsigned rows=stripRows;
// Borrow the entire existing idle 38400B logical framebuffer, four
// sequential 60-row strips per physical frame. No extra image heap.
bool draw(TFT_eSPI& lcd,unsigned sourceY) {
    if(sourceY>sheet-height||EspAssetPack_isOpen()||
       lcd.width()!=int(width)||lcd.height()!=int(height)||
       PlatformVideo_framebufferSizeBytes()<rowBytes*rows)return false;
    uint16_t* scratch=PlatformVideo_framebuffer();
    if(!scratch)return false;
    const uint32_t start=micros();
    for(unsigned y=0;y<height;y+=rows) {
        const uint32_t sdStart=micros();
        {
            EspSdAudioGate::Guard guard(80U);
            if(!guard||!EspNativeBootLegalsSd_read(
                pixelOffset+(sourceY+y)*rowBytes,scratch,rowBytes*rows))return false;
        } // release SD before touching LCD, always
        totalSdUs+=micros()-sdStart;
        ++sdReads;
        const uint32_t lcdStart=micros();
        lcd.startWrite();
        lcd.setAddrWindow(0,y,width,rows);
        lcd.pushPixels(scratch,width*rows);
        lcd.endWrite();
        totalLcdUs+=micros()-lcdStart;
    }
    const uint32_t elapsed=micros()-start;
    if(elapsed>maxFrameUs)maxFrameUs=elapsed;
    totalFrameUs+=elapsed;
    ++frames;lastFrameMs=millis();
    return true;
}
void finish(const char* reason) {
    EspNativeBootLegalsSd_close();
    Serial.printf("[CREDITSSCROLL] END reason=%s frames=%u maxFrameUs=%u sd=closed audio=off frameUs=%u sdUs=%u lcdUs=%u bytes=%u sdReads=%u stripRows=%u\n",
                  reason,(unsigned)frames,(unsigned)maxFrameUs,(unsigned)totalFrameUs,
                  (unsigned)totalSdUs,(unsigned)totalLcdUs,(unsigned)(frames*height*rowBytes),
                  (unsigned)sdReads,rows);
    active=false;
}
void pageLog() {
    Serial.printf("[CREDITSSCROLL] PAGE %u/4 y=%u holdMs=3000 at=%u holdStart=%u frames=%u maxFrameUs=%u\n",
        clockState.page+1U,clockState.shown,(unsigned)lastFrameMs,(unsigned)clockState.started,
        (unsigned)frames,(unsigned)maxFrameUs);
    if(lastPageFrames)
        Serial.printf("[CREDITSSCROLL] MOVE page=%u frames=%u elapsedMs=%u\n",
                      clockState.page+1U,(unsigned)(frames-lastPageFrames),
                      (unsigned)(lastFrameMs-lastPageAt));
    lastPageFrames=frames;lastPageAt=lastFrameMs;
}
}
bool EspNativeBootCredits_active(){return active;}
bool EspNativeBootCredits_begin(TFT_eSPI& lcd) {
    if(active||EspAssetPack_isOpen())return false;
    uint8_t header[66];uint32_t size=0;
    frames=maxFrameUs=totalFrameUs=totalSdUs=totalLcdUs=sdReads=0;
    lastPageFrames=lastPageAt=0;
    if(EspSdAudioGate::active())return false;
    if(!EspNativeBootLegalsSd_open(&size)||
       !EspNativeBootLegalsSd_read(0,header,sizeof(header))||
       !EspBootCredits::parse(header,sizeof(header),size,pixelOffset)) {
        EspNativeBootLegalsSd_close();
        Serial.println("[CREDITSSCROLL] FALLBACK reason=missing-invalid-or-read g.bmp");
        return false;
    }
    active=true;
    // P1b: isolate the physical renderer. No credits soundtrack or worker.
    Serial.printf("[CREDITSSCROLL] BEGIN audio=off stripRows=%u scratch=%u source=sd-rgb565\n",rows,rows*rowBytes);
    if(!draw(lcd,0)){finish("first-read-failed");return false;}
    clockState.reset(millis());
    pageLog();
    return true;
}
int EspNativeBootCredits_service(TFT_eSPI& lcd,bool touchEdge) {
    if(!active)return 0;
    if(touchEdge){finish("touch");return 2;}
    const int y=clockState.target(millis());
    if(y==-2){finish("timer");return 2;}
    if(y<0)return 1;
    if(!draw(lcd,unsigned(y))){finish("read-failed");return 0;}
    if(clockState.presented(unsigned(y),millis()))pageLog();
    return 1;
}
