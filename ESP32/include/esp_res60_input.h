#ifndef DOOMRPG_ESP32_RES60_INPUT_H
#define DOOMRPG_ESP32_RES60_INPUT_H
#include "platform_video_config.h"
#include "esp_res60_layout.h"
#include "esp_video_nearest.h"

/* Calibrated, orientation-corrected physical tap, not raw XPT2046.
 * Match LCD sample then canonical HUD expansion; physical/2 has different
 * fractional boundaries. Existing 160x120 semantic classifier stays intact.
 * No owner mutation, queue, allocation or orientation shadow. */
static inline int EspRes60Input_mapPanel(int x,int y,int* logicalX,int* logicalY){
    if(!logicalX||!logicalY||logicalX==logicalY||x<0||y<0||
       x>=DOOMRPG_PHYSICAL_WIDTH||y>=DOOMRPG_PHYSICAL_HEIGHT)return 0;
    const uint16_t sx=EspVideoNearest_source((uint16_t)x,ESP_RES60_WIDTH,DOOMRPG_PHYSICAL_WIDTH);
    const uint16_t sy=EspVideoNearest_source((uint16_t)y,ESP_RES60_HEIGHT,DOOMRPG_PHYSICAL_HEIGHT);
    *logicalX=(int)EspVideoNearest_source(sx,DOOMRPG_LOGICAL_WIDTH,ESP_RES60_WIDTH);
    *logicalY=(int)EspVideoNearest_source(sy,DOOMRPG_LOGICAL_HEIGHT,ESP_RES60_HEIGHT);
    return 1;
}
#endif
