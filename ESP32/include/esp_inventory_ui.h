#ifndef ESP_INVENTORY_UI_H
#define ESP_INVENTORY_UI_H
#include <stdint.h>
#include "esp_native_gameplay_player_state.h"
/* Physical 320x240 half-open geometry, derived from approved compose.py.
 * Tabs and footer form the shared in-game HD shell contract.
 * Touch is sampled through the existing 160x120 logical input owner. */
enum {
    ESP_INVENTORY_NOTEBOOK=5, ESP_INVENTORY_TAB_INV=6,
    ESP_INVENTORY_TAB_STATUS=7, ESP_INVENTORY_TAB_SYSTEM=8,
    ESP_INVENTORY_BACK=9, ESP_INVENTORY_USE=10,
    ESP_INVENTORY_MISS=255
};
typedef struct { int16_t l,t,r,b; } EspInventoryRect;
static inline EspInventoryRect EspInventoryUi_rect(unsigned id) {
    static const EspInventoryRect rects[]={
        {12,47,86,113},{88,47,162,113},{164,47,238,113},
        {12,114,86,179},{88,114,162,179},{164,114,238,179},
        {5,3,105,37},{110,3,210,37},{215,3,315,37},
        {5,194,157,237},{163,194,315,237},
        {63,51,81,61},{139,51,156,61},{215,51,232,61},
        {63,118,81,127},{139,118,156,127},
        {258,65,304,87},{258,94,304,117},
        {258,124,304,146},{258,154,304,176}
    };
    const EspInventoryRect empty={0,0,0,0};
    return id<20U?rects[id]:empty;
}
static inline uint8_t EspInventoryUi_hit(int lx,int ly) {
    if(lx<0||lx>=160||ly<0||ly>=120)return ESP_INVENTORY_MISS;
    for(unsigned i=0;i<=ESP_INVENTORY_USE;++i){
        const EspInventoryRect q=EspInventoryUi_rect(i);
        if(lx*2>=q.l&&lx*2<q.r&&ly*2>=q.t&&ly*2<q.b)return (uint8_t)i;
    }
    return ESP_INVENTORY_MISS;
}
static inline uint8_t EspInventoryUi_quantity(const EspNativeGameplayPlayerState* p,unsigned slot){
    if(!p||slot>=5U)return 0;
    return p->inventory[slot]<=99U?p->inventory[slot]:99U;
}
static inline int EspInventoryUi_canUse(const EspNativeGameplayPlayerState* p,unsigned slot){
    return p&&p->active==1U&&(slot==ESP_INVENTORY_NOTEBOOK||
            (slot<3U&&p->inventory[slot]>0U));
}
/* Existing logical projection: Notebook, owned items, then keys.
 * Never map an empty fixed slot to another owned consumable. */
static inline uint8_t EspInventoryUi_legacyRow(const EspNativeGameplayPlayerState* p,unsigned slot){
    if(!p||p->active!=1U)return ESP_INVENTORY_MISS;
    if(slot==ESP_INVENTORY_NOTEBOOK)return 0;
    if(slot>=5U||!p->inventory[slot])return ESP_INVENTORY_MISS;
    uint8_t row=1;
    for(unsigned i=0;i<slot;++i)if(p->inventory[i])++row;
    return row;
}
#if defined(ARDUINO) && defined(DOOMRPG_ESP32) && (!defined(DOOMRPG_CYD_TEST_RUNNER) || !DOOMRPG_CYD_TEST_RUNNER)
#define ESP_INVENTORY_NATIVE 1
#else
#define ESP_INVENTORY_NATIVE 0
#endif
#ifdef __cplusplus
extern "C" {
#endif
#if ESP_INVENTORY_NATIVE
int EspInventoryUi_active(void);
void EspInventoryUi_service(uint32_t now);
#else
static inline int EspInventoryUi_active(void){return 0;}
static inline void EspInventoryUi_service(uint32_t now){(void)now;}
#endif
int EspInventoryUi_present(const EspNativeGameplayPlayerState*,uint8_t focus,uint8_t prior,uint8_t bright);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspInventoryUi_draw(TFT_eSPI*,const EspNativeGameplayPlayerState*,uint8_t,uint8_t,bool,bool dry=false);
#endif
#endif
