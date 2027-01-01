#ifndef ESP_INVENTORY_UI_H
#define ESP_INVENTORY_UI_H
#include <stdint.h>
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_hub.h"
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
    if(!p||p->active!=1U)return 0;
    if(slot==ESP_INVENTORY_NOTEBOOK)return 1;
    if(slot>=3U||!p->inventory[slot])return 0;
    const unsigned hp=p->param1&255U, maxHp=(p->param1>>8)&255U;
    const unsigned armor=(p->param1>>16)&255U, maxArmor=p->param1>>24;
    return hp<maxHp||(slot==2U&&armor<maxArmor);
}
/* Touch events are already discrete release/repress edges. The initial
 * highlighted Notebook is not armed; each selection requires a separate tap.
 * USE/READ remains an explicit confirmation for the current focus. */
enum { ESP_INVENTORY_TAP_IGNORE, ESP_INVENTORY_TAP_FOCUS, ESP_INVENTORY_TAP_ACTIVATE };
static inline uint8_t EspInventoryUi_tap(const EspNativeGameplayPlayerState* p,
                                        uint8_t hit,uint8_t* focus,uint8_t* armed){
    if(!p||p->active!=1U||!focus||!armed)return ESP_INVENTORY_TAP_IGNORE;
    if(hit<=ESP_INVENTORY_NOTEBOOK){
        if(*armed&&hit==*focus&&EspInventoryUi_canUse(p,hit)){
            *armed=0U;return ESP_INVENTORY_TAP_ACTIVATE;
        }
        *focus=hit;*armed=(uint8_t)EspInventoryUi_canUse(p,hit);
        return ESP_INVENTORY_TAP_FOCUS;
    }
    if(hit==ESP_INVENTORY_USE&&EspInventoryUi_canUse(p,*focus)){
        *armed=0U;return ESP_INVENTORY_TAP_ACTIVATE;
    }
    return ESP_INVENTORY_TAP_IGNORE;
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
/* Same physical tab/footer geometry for every HD HUB page. System rows
 * deliberately stop before BACK; no hidden logical SELECT zone. */
enum { ESP_HUB_HD_SYS_FIRST=20 };
static inline EspInventoryRect EspHubHd_systemRect(unsigned row){
    const EspInventoryRect empty={0,0,0,0};
    if(row>=3U)return empty;
    const int16_t y=(int16_t)(48+48*row);
    const EspInventoryRect q={20,y,300,(int16_t)(y+40)};
    return q;
}
static inline uint8_t EspHubHd_hit(uint8_t page,int lx,int ly){
    const uint8_t hit=EspInventoryUi_hit(lx,ly);
    if(page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_INVENTORY)return hit;
    if(page!=ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS&&page!=ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM)
        return ESP_INVENTORY_MISS;
    if(hit>=ESP_INVENTORY_TAB_INV&&hit<=ESP_INVENTORY_BACK)return hit;
    if(page==ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM&&lx>=0&&lx<160&&ly>=0&&ly<120){
        for(unsigned i=0;i<3U;++i){
            const EspInventoryRect q=EspHubHd_systemRect(i);
            if(lx*2>=q.l&&lx*2<q.r&&ly*2>=q.t&&ly*2<q.b)return (uint8_t)(ESP_HUB_HD_SYS_FIRST+i);
        }
    }
    return ESP_INVENTORY_MISS;
}
/* Notebook uses the same shell and half-open physical geometry. */
enum { ESP_NOTEBOOK_PREV=30, ESP_NOTEBOOK_NEXT=31 };
static inline EspInventoryRect EspNotebookUi_rect(unsigned id){
    if(id==ESP_NOTEBOOK_PREV){const EspInventoryRect q={163,194,239,237};return q;}
    if(id==ESP_NOTEBOOK_NEXT){const EspInventoryRect q={241,194,315,237};return q;}
    return EspInventoryUi_rect(id);
}
static inline uint8_t EspNotebookUi_hit(int lx,int ly){
    if(lx<0||lx>=160||ly<0||ly>=120)return ESP_INVENTORY_MISS;
    const uint8_t hit=EspInventoryUi_hit(lx,ly);
    if(hit>=ESP_INVENTORY_TAB_INV&&hit<=ESP_INVENTORY_BACK)return hit;
    for(unsigned i=ESP_NOTEBOOK_PREV;i<=ESP_NOTEBOOK_NEXT;++i){
        const EspInventoryRect q=EspNotebookUi_rect(i);
        if(lx*2>=q.l&&lx*2<q.r&&ly*2>=q.t&&ly*2<q.b)return (uint8_t)i;
    }
    return ESP_INVENTORY_MISS;
}
typedef struct {
    const char* labels[3];
    uint16_t colors[3];
    uint8_t selected,confirmExit;
} EspHubHdSystemView;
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
int EspHubHd_active(void);
void EspHubHd_systemActive(int active);
void EspInventoryUi_service(uint32_t now);
#else
static inline int EspInventoryUi_active(void){return 0;}
static inline int EspHubHd_active(void){return 0;}
static inline void EspInventoryUi_service(uint32_t now){(void)now;}
#endif
int EspInventoryUi_present(const EspNativeGameplayPlayerState*,uint8_t focus,uint8_t prior,uint8_t bright);
int EspHubHd_present(const EspNativeGameplayPlayerState*,uint8_t page,const EspHubHdSystemView*);
#if ESP_INVENTORY_NATIVE
void EspHubHd_backFeedback(void);
int EspNotebookUi_present(const uint16_t* logical,uint8_t page,uint8_t pages,uint8_t hasNotes);
#endif
#ifdef __cplusplus
}
class TFT_eSPI;
int EspInventoryUi_draw(TFT_eSPI*,const EspNativeGameplayPlayerState*,uint8_t,uint8_t,bool,bool dry=false);
int EspHubHd_drawBack(TFT_eSPI*,bool dry=false);
#if ESP_INVENTORY_NATIVE || defined(DOOMRPG_NOTEBOOK_HOST_TEST)
int EspNotebookUi_draw(TFT_eSPI*,const uint16_t*,uint8_t page,uint8_t pages,bool hasNotes);
#endif
int EspHubHd_draw(TFT_eSPI*,const EspNativeGameplayPlayerState*,uint8_t page,const EspHubHdSystemView*,bool dry=false);
#endif
#endif
