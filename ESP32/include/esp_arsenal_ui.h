#ifndef ESP_ARSENAL_UI_H
#define ESP_ARSENAL_UI_H
#include <stdint.h>
#include "esp_native_gameplay_player_state.h"
/* The artwork grid is not in legacy weapon ID order. Physical rectangles
 * are half-open; input is the existing logical 160x120 touch coordinate. */
enum { ESP_ARSENAL_CONFIRM=12, ESP_ARSENAL_BACK=13, ESP_ARSENAL_MISS=255 };
static inline uint8_t EspArsenalUi_weaponForSlot(unsigned slot) {
    static const uint8_t ids[12]={2,3,5,4,7,6,8,0,1,9,10,11};
    return slot<12U?ids[slot]:ESP_ARSENAL_MISS;
}
static inline uint8_t EspArsenalUi_slotForWeapon(unsigned id) {
    for(unsigned i=0;i<12U;++i)if(EspArsenalUi_weaponForSlot(i)==id)return i;
    return ESP_ARSENAL_MISS;
}
static inline void EspArsenalUi_bounds(unsigned slot,int* x,int* y,int* h) {
    static const int xs[3]={13,73,134},ys[4]={40,80,119,158};
    *x=xs[slot%3U];*y=ys[slot/3U];*h=slot/3U==1U?36:37;
}
static inline uint8_t EspArsenalUi_hit(int lx,int ly) {
    if(lx<0||lx>=160||ly<0||ly>=120)return ESP_ARSENAL_MISS;
    const int x=lx*2,y=ly*2;
    for(unsigned s=0;s<12U;++s){int l,t,h;EspArsenalUi_bounds(s,&l,&t,&h);
        if(x>=l&&x<l+59&&y>=t&&y<t+h)return EspArsenalUi_weaponForSlot(s);}
    if(y>=208&&y<234){if(x>=46&&x<179)return ESP_ARSENAL_CONFIRM;
        if(x>=183&&x<275)return ESP_ARSENAL_BACK;}
    return ESP_ARSENAL_MISS;
}
/* Existing runner's logical HUB cases retain their exact historical route.
 * The new suite exercises the same physical compositor without LCD writes. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && (!defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER)
#define ESP_ARSENAL_NATIVE 1
#else
#define ESP_ARSENAL_NATIVE 0
#endif
#ifdef __cplusplus
extern "C" {
#endif
#if ESP_ARSENAL_NATIVE
int EspArsenalUi_active(void);
#else
static inline int EspArsenalUi_active(void){return 0;}
#endif
int EspArsenalUi_present(const EspNativeGameplayPlayerState*,uint8_t focus,uint8_t prior);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspArsenalUi_draw(TFT_eSPI*,const EspNativeGameplayPlayerState*,uint8_t,uint8_t,bool dry=false);
#endif
#endif
