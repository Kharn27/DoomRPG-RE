#ifndef ESP_UAC_MENU_PREVIEW_H
#define ESP_UAC_MENU_PREVIEW_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* MENU_MAIN only: generic-120 is the default, classic=0 is fail-closed
 * fallback when SD assets, SD/PAK font or physical scanout are unusable.
 * Optional logo comparison cycles 1,4,3,2; never enters classic. */
int EspUacMenuPreview_mode(void);
/* Read-only: do not consume pending menu entry or root reveal. */
int EspUacMenuPreview_canPresentWorld(void);
/* Explicit boot/game-exit permission, consumed once by the presenter.
 * Cancel after synchronous composition, including pre-present failures. */
/* 0 cancels, 1 fresh MAIN, 2 initial full-screen HELP/LOAD. */
void EspUacMenuPreview_requestRootReveal(int enabled);
/* Synchronous MAIN/OPTIONS-only handoff of the physical logo, no cache. */
void EspUacMenuPreview_logoHandoff(int enabled);
int EspUacMenuPreview_needsRootReveal(void);
/* Allocation-free menu-only clock guard; asks loop to present one selected
 * 110x40 patch at the next dark/light phase, never during gameplay. */
int EspUacMenuPreview_needsBlink(void);
/* No-allocation marker set during MENU_MAIN touch activation.
 * The first subsequent video present (after root heap/FNV checks) consumes it. */
void EspUacMenuPreview_armDefault(void);
int EspUacMenuPreview_enterDefault(void);
int EspUacMenuPreview_cycle(void);
void EspUacMenuPreview_reset(void);
int EspUacMenuPreview_selectedIndex(void);
/* Existing MAIN two-tap gate, -1 when no item is armed. */
int EspUacMenuPreview_armedItem(void);
/* Physical-only UAC submenu: no change to original 160x120 render/model. */
enum {
    ESP_UAC_OPTIONS_NONE=0, ESP_UAC_OPTIONS_ROOT=1,
    ESP_UAC_OPTIONS_VIDEO=2, ESP_UAC_OPTIONS_BRIGHTNESS=3,
    ESP_UAC_OPTIONS_ORIENTATION=4, ESP_UAC_OPTIONS_THEME=5,
    ESP_UAC_OPTIONS_SOUND_ON=6, ESP_UAC_OPTIONS_SOUND_OFF=7,
    ESP_UAC_OPTIONS_VOLUME=8
};
void EspUacMenuPreview_armOptions(void);
int EspUacMenuPreview_enterOptions(void);
int EspUacMenuPreview_optionsActive(void);
int EspUacMenuPreview_optionsHit(int16_t physicalX,int16_t physicalY);
void EspUacMenuPreview_optionsPage(int page,int selected,int armed,
                                    uint8_t enabledMask);
#ifdef __cplusplus
}
class TFT_eSPI;
bool EspUacMenuPreview_draw(TFT_eSPI* lcd,const uint16_t* fb,uint16_t stride);
#endif
#endif
