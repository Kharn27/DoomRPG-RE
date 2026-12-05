#include "platform_video_config.h"
#if DOOMRPG_RES60_P7_NAV
#include "esp_res60_nav.h"
#include "esp_res60_layout.h"
#include "esp_main_menu_skin.h"
#include <stdint.h>

/* Compose proven 160x120 industrial skin in a translated bounded VIEW:
 * for top band x16,y0; bottom x16,y24. True framebuffer stride stays 192.
 * No extra buffer, no PAK read, no map mutation or physical LCD drawing. */
#define NAV_VIEW_X 16
#define NAV_W 160
#define NAV_H 120
#define NAV_BUTTON_Y 96
#define NAV_BUTTON_H 22
static const char* const directions[4]={"EAST","NORTH","WEST","SOUTH"};
static const char* const labels[3]={"LEFT","MENU","RIGHT"};
static const int buttonX[3]={4,56,108};
static const int buttonW=48;
EspRes60NavTap EspRes60Nav_hitPhysical(int16_t x, int16_t y) {
    int lx, ly, i;
    if (x < 0 || y < 0 || x >= 320 || y >= 240) return ESP_RES60_NAV_NONE;
    lx = (int)((uint32_t)x * ESP_RES60_WIDTH / 320U) - NAV_VIEW_X;
    ly = (int)((uint32_t)y * ESP_RES60_HEIGHT / 240U) -
         (int)ESP_RES60_WORLD_Y;
    for (i=0;i<3;++i) {
        if (lx >= buttonX[i] && lx < buttonX[i]+buttonW &&
            ly >= NAV_BUTTON_Y && ly < NAV_BUTTON_Y+NAV_BUTTON_H)
            return (EspRes60NavTap)(i+1);
    }
    return ESP_RES60_NAV_NONE;
}
int EspRes60Nav_applyTurn(uint8_t current, EspRes60NavTap tap,
                         uint8_t* next) {
    if (!next || current > 3U ||
        (tap != ESP_RES60_NAV_LEFT &&
         tap != ESP_RES60_NAV_RIGHT &&
         tap != ESP_RES60_NAV_MENU)) return 0;
    *next=(uint8_t)(tap==ESP_RES60_NAV_LEFT ? ((current+1U)&3U) :
                     tap==ESP_RES60_NAV_RIGHT ? ((current+3U)&3U) :
                     current);
    return 1;
}
int EspRes60Nav_resolveAngle(uint8_t spawnAngle, uint8_t turns,
                            uint8_t* angle) {
    if (!angle || (spawnAngle&63U)!=0U || turns>3U) return 0;
    *angle=(uint8_t)(spawnAngle+64U*turns);
    return 1;
}
int EspRes60Nav_positionTap(int16_t x,int16_t y) {
    if(x<0||y<0||x>=320||y>=240)return 0;
    const unsigned lx=(unsigned)x*ESP_RES60_WIDTH/320U;
    const unsigned ly=(unsigned)y*ESP_RES60_HEIGHT/240U;
    return lx>=NAV_VIEW_X+4U&&lx<=NAV_VIEW_X+155U&&ly>=1U&&ly<=22U;
}
/* One deliberate tap in the middle of the preview, separate from HUD. */
int EspRes60Nav_sweepTap(int16_t x,int16_t y) {
    return x>=80&&x<240&&y>=65&&y<175;
}
int EspRes60Nav_sweepView(unsigned step,uint8_t* position,uint8_t* turns) {
    if(!position||!turns||step>=2U*ESP_RES60_NAV_SWEEP_VIEWS)return 0;
    const unsigned i=step<ESP_RES60_NAV_SWEEP_VIEWS?step:
        2U*ESP_RES60_NAV_SWEEP_VIEWS-1U-step;
    *position=(uint8_t)(i/4U);
    *turns=(uint8_t)(i%4U);
    return 1;
}
int EspRes60Nav_nextPosition(uint8_t current,uint8_t* next) {
    if(!next||current>=ESP_RES60_NAV_POSITION_COUNT)return 0;
    *next=(uint8_t)((current+1U)%ESP_RES60_NAV_POSITION_COUNT);
    return 1;
}
int EspRes60Nav_positionOffset(uint8_t position,int32_t* dx,int32_t* dy) {
    if(!dx||!dy||position>=ESP_RES60_NAV_POSITION_COUNT)return 0;
    /* 32 tile center +/-12 and legacy eye bias +/-16 leaves >=4 units
     * from the tile boundary. Diagnostic viewpoint, NOT collision/movement. */
    *dx=(position==1U||position==5U||position==7U)?12:
        (position==2U||position==6U||position==8U)?-12:0;
    *dy=(position==3U||position==5U||position==6U)?12:
        (position==4U||position==7U||position==8U)?-12:0;
    return 1;
}
int EspRes60Nav_paintPosition(uint16_t* fb,size_t bytes,uint8_t spawnAngle,
                              uint8_t turns,uint8_t position) {
    static const char* const labelsByPosition[8][4]={
        {"EAST P1","NORTH P1","WEST P1","SOUTH P1"},
        {"EAST P2","NORTH P2","WEST P2","SOUTH P2"},
        {"EAST P3","NORTH P3","WEST P3","SOUTH P3"},
        {"EAST P4","NORTH P4","WEST P4","SOUTH P4"},
        {"EAST P5","NORTH P5","WEST P5","SOUTH P5"},
        {"EAST P6","NORTH P6","WEST P6","SOUTH P6"},
        {"EAST P7","NORTH P7","WEST P7","SOUTH P7"},
        {"EAST P8","NORTH P8","WEST P8","SOUTH P8"}
    };
    int i,y,x;uint8_t angle;
    uint16_t* top;uint16_t* bottom;
    if (!fb || bytes!=ESP_RES60_FRAMEBUFFER_BYTES ||
        position>=ESP_RES60_NAV_POSITION_COUNT ||
        !EspRes60Nav_resolveAngle(spawnAngle,turns,&angle)) return 0;
    /* P3 diagnostic red/orange strips are replaced by a small native
     * chassis; all 192x96 MAP_INTRO wall pixels stay byte-identical. */
    for (y=0;y<(int)ESP_RES60_HUD_TOP_ROWS;++y)
        for (x=0;x<(int)ESP_RES60_WIDTH;++x)
            fb[(size_t)y*ESP_RES60_WIDTH+x]=0x0800U;
    for (y=(int)ESP_RES60_HUD_BOTTOM_Y;y<(int)ESP_RES60_HEIGHT;++y)
        for (x=0;x<(int)ESP_RES60_WIDTH;++x)
            fb[(size_t)y*ESP_RES60_WIDTH+x]=0x0800U;
    top=fb+NAV_VIEW_X;
    bottom=fb+(size_t)ESP_RES60_WORLD_Y*ESP_RES60_WIDTH+NAV_VIEW_X;
    if (!EspMainMenuSkin_paintPlate(top,ESP_RES60_WIDTH,NAV_W,NAV_H,
                                    4,1,155,22,ESP_MAIN_MENU_SKIN_IDLE) ||
        !EspMainMenuSkin_paintText(top,ESP_RES60_WIDTH,NAV_W,NAV_H,
                                   4,1,155,22,position?labelsByPosition[position-1U][angle/64U]:directions[angle/64U],0,1))
        return 0;
    for (i=0;i<3;++i) {
        int l=buttonX[i], r=l+buttonW-1;
        if (!EspMainMenuSkin_paintPlate(bottom,ESP_RES60_WIDTH,NAV_W,NAV_H,
             l,NAV_BUTTON_Y,r,NAV_BUTTON_Y+NAV_BUTTON_H-1,
             ESP_MAIN_MENU_SKIN_IDLE) ||
            !EspMainMenuSkin_paintText(bottom,ESP_RES60_WIDTH,NAV_W,NAV_H,
             l,NAV_BUTTON_Y,r,NAV_BUTTON_Y+NAV_BUTTON_H-1,
             labels[i],0,1)) return 0;
    }
    return 1;
}
int EspRes60Nav_paint(uint16_t* fb,size_t bytes,uint8_t spawnAngle,uint8_t turns) {
    return EspRes60Nav_paintPosition(fb,bytes,spawnAngle,turns,0U);
}
#endif
