#ifndef ESP_RES60_HUD_RETENTION_H
#define ESP_RES60_HUD_RETENTION_H
#include <string.h>
#include "esp_native_gameplay_hud.h"
#include "esp_res60_layout.h"
/* Witness only, not a second pixel owner. Valid only on the same verified
 * immutable flash backing lease, with identical canonical HUD model and
 * the actual retained bottom-band pixels matching the last clean paint. */
typedef struct EspRes60HudRetention_s {
    const uint16_t* framebuffer;
    EspNativeGameplayHudModel model;
    uint32_t epoch;
    uint32_t bottomFNV;
} EspRes60HudRetention;
static inline uint32_t EspRes60Hud_bottomFNV(const uint16_t* fb) {
    uint32_t hash=UINT32_C(2166136261);
    for(size_t i=ESP_RES60_HUD_BOTTOM_Y*ESP_RES60_WIDTH;
        i<ESP_RES60_WIDTH*ESP_RES60_HEIGHT;++i){
        const uint16_t pixel=fb[i];
        hash=(hash^(uint8_t)pixel)*UINT32_C(16777619);
        hash=(hash^(uint8_t)(pixel>>8U))*UINT32_C(16777619);
    }
    return hash;
}
static inline int EspRes60Hud_canRetainBottom(const EspRes60HudRetention* c,
    const uint16_t* fb,uint32_t epoch,const EspNativeGameplayHudModel* model){
    return c&&fb&&model&&epoch&&c->epoch==epoch&&c->framebuffer==fb&&
        memcmp(&c->model,model,sizeof(*model))==0&&
        EspRes60Hud_bottomFNV(fb)==c->bottomFNV;
}
static inline void EspRes60Hud_rememberBottom(EspRes60HudRetention* c,
    const uint16_t* fb,uint32_t epoch,const EspNativeGameplayHudModel* model){
    c->epoch=0;
    if(!fb||!epoch||!model)return;
    c->framebuffer=fb;c->model=*model;c->bottomFNV=EspRes60Hud_bottomFNV(fb);
    c->epoch=epoch;
}
#endif
