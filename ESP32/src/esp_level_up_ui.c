#include "esp_level_up_ui.h"
#include <stdio.h>
#include <string.h>

/* CRC32 of the exact user-pushed little-endian RGB565 blobs. */
const uint32_t EspLevelUpUi_baseCrc[ESP_LU_BANDS]={
0xa67af64fU,0x22fc9b79U,0x4da34190U,0x56b6b95aU,0xb3ebfb3fU,0x09dbd2c4U,
0x651d5651U,0x021137c8U,0xb634f555U,0x218e663dU,0x3152641aU,0x4f6a5fa7U,
0x4489dc65U,0x106c1fbdU,0xa119f797U,0x2ca113a2U,0xfa106f5eU,0xcaa0f4d0U,
0x0a1a75ffU,0x05ce324fU,0xa518ebc7U,0x457bd948U,0x3a9ca8a2U,0xa7b2f247U,
0xafe97b07U,0x58a6cffdU,0x1b0de320U,0x2535e651U,0x2df32092U,0xefad5fc2U};
const uint32_t EspLevelUpUi_healthCrc[ESP_LU_HEALTH_H]={
0x3afeeb72U,0x96dba93fU,0xa50c948aU,0x3bd90265U,0x4684f635U,0x9f857edcU,
0xaf640821U,0x63516a06U,0xfba69eb8U,0x48b214dcU,0x5a70e65aU};
uint32_t EspLevelUpUi_crc(const void* bytes,size_t size){
    const uint8_t* p=(const uint8_t*)bytes;
    uint32_t crc=0xffffffffU;
    /* Same 16-entry IEEE CRC table as LOAD/SAVE; read-only, no RAM table. */
    static const uint32_t table[16]={
        0x00000000U,0x1db71064U,0x3b6e20c8U,0x26d930acU,
        0x76dc4190U,0x6b6b51f4U,0x4db26158U,0x5005713cU,
        0xedb88320U,0xf00f9344U,0xd6d6a3e8U,0xcb61b38cU,
        0x9b64c2b0U,0x86d3d2d4U,0xa00ae278U,0xbdbdf21cU};
    while(size--){
        crc^=*p++;
        crc=(crc>>4)^table[crc&15U];
        crc=(crc>>4)^table[crc&15U];
    }
    return ~crc;
}
typedef struct { int x,y,w,h; } Rect;
static const Rect values[6]={{36,122,41,9},{126,122,43,9},{218,122,46,9},
                             {36,157,41,9},{126,157,43,9},{218,157,46,9}};
static const Rect deltas[6]={{88,122,16,8},{180,122,15,8},{272,122,15,8},
                             {88,157,16,8},{180,157,15,8},{272,157,15,8}};
static const Rect header={145,40,107,17};
static const char glyphs[]="0123456789+-> LEV";
static const uint8_t ink[][7]={
{14,27,27,27,27,27,14},{4,12,4,4,4,4,14},{14,27,3,6,12,24,31},
{30,3,3,14,3,3,30},{3,7,15,27,31,3,3},{31,24,24,30,3,27,14},
{14,24,24,30,27,27,14},{31,3,6,6,12,12,12},{14,27,27,14,27,27,14},
{14,27,27,15,3,3,14},{0,4,4,31,4,4,0},{0,0,0,31,0,0,0},
{4,6,3,31,3,6,4},{0,0,0,0,0,0,0},{24,24,24,24,24,24,31},
{31,24,24,30,24,24,31},{27,27,27,27,27,14,4}};
#define GREEN ((uint16_t)0x8feaU)
#define CREAM ((uint16_t)0xef18U)
static void stats(const EspNativeGameplayLevelUpView* v,uint8_t current[6],uint8_t gain[6]){
    current[0]=v->maxHealthCurrent; current[1]=v->maxArmorCurrent;
    current[2]=v->defenseCurrent; current[3]=v->strengthCurrent;
    current[4]=v->agilityCurrent; current[5]=v->accuracyCurrent;
    gain[0]=v->maxHealthGain; gain[1]=v->maxArmorGain;
    gain[2]=v->defenseGain; gain[3]=v->strengthGain;
    gain[4]=v->agilityGain; gain[5]=v->accuracyGain;
}
int EspLevelUpUi_validate(const EspNativeGameplayLevelUpView* v){
    uint8_t current[6],gain[6];
    unsigned i;
    if(!v || !v->levelBefore || v->levelAfter<=v->levelBefore ||
       v->levelUps!=(unsigned)(v->levelAfter-v->levelBefore))return 0;
    stats(v,current,gain);
    for(i=0;i<6;i++)if(current[i]>99U || gain[i]>current[i] ||
       gain[i]>(i<2?5U:2U) || (!gain[i] && current[i]!=99U))return 0;
    return 1;
}
static void text(uint16_t* pixels,int top,Rect r,const char* s,int sx,int sy,
                 unsigned creamChars){
    const unsigned n=(unsigned)strlen(s);
    unsigned k;
    int x,y,j,i,dx,dy,w;
    if(!n || top>=r.y+r.h || top+ESP_LU_ROWS<=r.y)return;
    w=((int)n*6-1)*sx;
    if(w>r.w && sx>1){sx=1;w=(int)n*6-1;}
    if(w>r.w || sy*7>r.h)return;
    x=r.x+(r.w-w)/2; y=r.y+(r.h-7*sy)/2;
    for(k=0;k<n;k++,x+=6*sx){
        const char* g=strchr(glyphs,s[k]);
        if(!g)continue;
        for(j=0;j<7;j++)for(i=0;i<5;i++)if(ink[g-glyphs][j]&(16U>>i))
            for(dy=0;dy<sy;dy++)for(dx=0;dx<sx;dx++){
                const int yy=y+j*sy+dy,xx=x+i*sx+dx;
                if(yy>=top && yy<top+ESP_LU_ROWS)
                    pixels[(yy-top)*ESP_LU_WIDTH+xx]=k<creamChars?CREAM:GREEN;
            }
    }
}
int EspLevelUpUi_composeBand(uint16_t* pixels,size_t count,int top,
                            const EspNativeGameplayLevelUpView* v){
    char label[24],s[12];
    uint8_t current[6],gain[6];
    unsigned i;
    if(!pixels || count!=ESP_LU_PIXELS || top<0 || top>=ESP_LU_HEIGHT ||
       top%ESP_LU_ROWS || !EspLevelUpUi_validate(v))return 0;
    if(top<header.y+header.h && top+ESP_LU_ROWS>header.y){
        snprintf(label,sizeof(label),"LEVEL %u>%u",(unsigned)v->levelAfter-1U,
                 (unsigned)v->levelAfter);
        text(pixels,top,header,label,2,2,0);
    }
    stats(v,current,gain);
    for(i=0;i<6;i++){
        unsigned old=(unsigned)current[i]-gain[i];
        if(top>=values[i].y+values[i].h || top+ESP_LU_ROWS<=values[i].y)continue;
        snprintf(s,sizeof(s),"%u>%u",old,(unsigned)current[i]);
        text(pixels,top,values[i],s,1,1,old>=10?3U:2U);
        snprintf(s,sizeof(s),"+%u",(unsigned)gain[i]);
        text(pixels,top,deltas[i],s,1,1,0);
    }
    return 1;
}
