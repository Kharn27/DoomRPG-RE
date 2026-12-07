#include "esp_level_up_ui.h"
#include <stdio.h>
#include <string.h>

/* CRC32 of the deterministic P4 layout derived from the immutable P1 RGB565 source. */
const uint32_t EspLevelUpUi_baseCrc[ESP_LU_BANDS]={
0xa67af64fU,0x22fc9b79U,0x4da34190U,0x56b6b95aU,0xb3ebfb3fU,0x09dbd2c4U,
0x651d5651U,0xca8542faU,0xa8bfce67U,0x181629edU,0xd0254b24U,0xff10d26aU,
0xb270f319U,0xee8019faU,0xf8d12b8dU,0x64d4a897U,0x10a92dbfU,0x0f8a3429U,
0xd4a0727dU,0xfd7aea29U,0x2a264788U,0xde7215caU,0x3a9ca8a2U,0xa7b2f247U,
0xafe97b07U,0x58a6cffdU,0x1b0de320U,0x2535e651U,0x2df32092U,0xefad5fc2U};
const uint32_t EspLevelUpUi_healthCrc[ESP_LU_HEALTH_H]={
0xa60cf59aU,0xa60cf59aU,0xe03411b2U,0x6d92eae7U,0x6d92eae7U,0x4ce8dbebU,
0xbd480f40U,0x280c7170U,0x280c7170U,0x3c78b6ebU,0xdd382e04U,0x2fedc5bcU,
0x2fedc5bcU,0x97dfcae1U,0x26adf6d6U};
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
/* P4b: compact 12px stat glyphs in the enlarged P4 three-by-two cards. */
static const Rect values[6]={{29,103,52,16},{119,103,52,16},{211,103,52,16},
                             {29,149,52,16},{119,149,52,16},{211,149,52,16}};
static const Rect deltas[6]={{86,103,18,16},{178,103,18,16},{270,103,18,16},
                             {86,149,18,16},{178,149,18,16},{270,149,18,16}};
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
/* P4b: 4x7 source glyphs sampled to 7x12 physical pixels, with two
 * blank columns. The widest legal old>new value occupies 43 px;
 * +5 occupies 16 px. Keep glyphs centered within the unchanged P4 cards. */
static void statText(uint16_t* pixels,int top,Rect r,const char* s,unsigned creamChars){
    static const char chars[]="0123456789+>";
    static const uint8_t rows[][7]={
        {6,9,9,9,9,9,6},{2,6,2,2,2,2,7},{6,9,1,2,4,8,15},
        {14,1,1,6,1,1,14},{2,6,10,10,15,2,2},{15,8,8,14,1,9,6},
        {6,8,8,14,9,9,6},{15,1,2,2,4,4,4},{6,9,9,6,9,9,6},
        {6,9,9,7,1,1,6},{0,2,2,7,2,2,0},{8,4,2,1,2,4,8}};
    enum { GLYPH_W=7, GLYPH_H=12, ADVANCE=9 };
    const unsigned n=(unsigned)strlen(s);
    const int w=(int)n*ADVANCE-(ADVANCE-GLYPH_W);
    if(!n || w>r.w || r.h<GLYPH_H || r.x<0 || r.x+r.w>ESP_LU_WIDTH ||
       r.y<0 || r.y+r.h>ESP_LU_HEIGHT ||
       top>=r.y+r.h || top+ESP_LU_ROWS<=r.y)return;
    const int y=r.y+(r.h-GLYPH_H)/2;
    int x=r.x+(r.w-w)/2;
    for(unsigned k=0;k<n;k++,x+=ADVANCE){
        const char* g=strchr(chars,s[k]);
        if(!g)continue;
        for(int dy=0;dy<GLYPH_H;dy++){
            const int yy=y+dy;
            if(yy<top || yy>=top+ESP_LU_ROWS)continue;
            const uint8_t bits=rows[g-chars][dy*7/GLYPH_H];
            for(int dx=0;dx<GLYPH_W;dx++)
                if(bits&(8U>>(dx*4/GLYPH_W)))
                    pixels[(yy-top)*ESP_LU_WIDTH+x+dx]=k<creamChars?CREAM:GREEN;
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
        statText(pixels,top,values[i],s,old>=10?3U:2U);
        snprintf(s,sizeof(s),"+%u",(unsigned)gain[i]);
        statText(pixels,top,deltas[i],s,0);
    }
    return 1;
}
