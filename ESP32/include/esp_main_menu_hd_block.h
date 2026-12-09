#ifndef ESP_MAIN_MENU_HD_BLOCK_H
#define ESP_MAIN_MENU_HD_BLOCK_H
#include "esp_ui_asset_block.h"

namespace EspMainMenuHd {
enum { Width=118, Height=240, Rows=4, Pixels=Width*Rows, NoPalette=65535,
       TextX=6, TextWidth=98, TextY=9, TextHeight=27,
       ButtonInset=4, ButtonWidth=110, ButtonHeight=40 };
/* Static metal and all unselected labels are always bright. Only a
 * previously dark label needs restoration; only a newly dark label
 * needs dimming. Same-label identical phases need no LCD transaction. */
inline unsigned dirtyLabels(int previous,int selected,bool wasDark,bool dark){
    if(previous<0||previous>3||selected<0||selected>3)return 0U;
    if(previous==selected)return wasDark!=dark?(1U<<selected):0U;
    return (wasDark?(1U<<previous):0U)|(dark?(1U<<selected):0U);
}
/* ROM240 layer blink: only enabled selected plates go dark.
 * Enabled-state transitions must also restore the themed text. */
inline unsigned blackMask(int selected,bool dark,unsigned enabled){
    return selected>=0&&selected<4&&dark?(1U<<selected)&enabled:0U;
}
inline unsigned dirtyButtons(int previous,int selected,bool wasDark,bool dark,
                             unsigned oldEnabled,unsigned enabled){
    if(previous<0||previous>3||selected<0||selected>3)return 0U;
    return (blackMask(previous,wasDark,oldEnabled)^blackMask(selected,dark,enabled))|
           ((oldEnabled^enabled)&15U);
}
/* The armed socket keeps the same matte in both pulse phases.
 * A focus change is distinct from a dim transition: restore old socket
 * and paint new socket including zero-alpha pixels exactly once. */
inline unsigned socketChanges(int previous,int selected,bool wasArmed,bool armed,
                              unsigned oldEnabled,unsigned enabled){
    return blackMask(previous,wasArmed,oldEnabled)^blackMask(selected,armed,enabled);
}
/* Actual SD V4 plate, dim RGB only; preserve alpha. Sparse frame
 * overlay restores original matte -> plate -> frame compositing order. */
struct FramePixel { uint8_t x,b,g,r,a; };
static_assert(sizeof(FramePixel)==5U,"sparse frame overlay ABI");
inline uint16_t blendV4(uint16_t dst,unsigned b,unsigned g,unsigned r,unsigned a){
    if(!a)return dst;
    if(a!=255U){
        const unsigned inv=255U-a;
        r=(r*a+((dst>>11U)&31U)*255U/31U*inv+127U)/255U;
        g=(g*a+((dst>>5U)&63U)*255U/63U*inv+127U)/255U;
        b=(b*a+(dst&31U)*255U/31U*inv+127U)/255U;
    }
    return (uint16_t)(((r&248U)<<8U)|((g&252U)<<3U)|(b>>3U));
}
inline void composePlateRow(uint16_t* rail,const uint8_t* bgra,bool dark,
                            const FramePixel* first,const FramePixel* last,
                            uint16_t matte=0x1925U){
    for(int x=0;x<ButtonWidth;++x){
        const uint8_t* p=bgra+4*x;
        unsigned b=p[0],g=p[1],r=p[2];
        if(dark){b=b*2U/5U;g=g*2U/5U;r=r*2U/5U;}
        rail[ButtonInset+x]=blendV4(matte,b,g,r,p[3]);
    }
    for(;first!=last;++first){
        const FramePixel& p=*first;
        rail[p.x]=blendV4(rail[p.x],p.b,p.g,p.r,p.a);
    }
}
/* Enumerate the actual nonzero-alpha runs of the V4 source row.
 * Transparent holes (including the top and bottom centre) are never sent
 * to the LCD by a pulse. No rectangular mask or extra bitmap. */
inline bool nextPlateSpan(const uint8_t* bgra,int& cursor,int& first,int& count){
    while(cursor<ButtonWidth && !bgra[4*cursor+3])++cursor;
    first=cursor;
    while(cursor<ButtonWidth && bgra[4*cursor+3])++cursor;
    count=cursor-first;
    return count!=0;
}
inline uint16_t blendText80(uint16_t bg,uint16_t fg){
    const unsigned r=(4U*(fg>>11U)+(bg>>11U)+2U)/5U;
    const unsigned g=(4U*((fg>>5U)&63U)+((bg>>5U)&63U)+2U)/5U;
    const unsigned b=(4U*(fg&31U)+(bg&31U)+2U)/5U;
    return (uint16_t)((r<<11U)|(g<<5U)|b);
}
static_assert(ButtonInset*2+ButtonWidth==Width,"black plate within rail");
inline int textFirst(int buttonTop,int bandTop){
    const int first=buttonTop+TextY-bandTop;
    return first>0?first:0;
}
inline int textEnd(int buttonTop,int bandTop,int bandRows){
    const int end=buttonTop+TextY+TextHeight-bandTop;
    return end<bandRows?end:bandRows;
}
struct Band {
    uint32_t offset, crc;
    uint16_t bytes, palette;
    uint8_t top, rows;
    int8_t button;
};
static_assert(sizeof(Band)==16U,"MAIN HD descriptor ABI");
inline bool decode(const Band& q,const uint8_t* pack,size_t packSize,
                   const uint16_t (*palettes)[256],size_t paletteCount,
                   uint16_t* out,size_t capacity) {
    if(!q.rows||q.rows>Rows||q.top>=Height||q.rows>Height-q.top||
       q.button < -1 || q.button>3||q.offset>packSize||
       q.bytes>packSize-q.offset||capacity<size_t(Width)*q.rows||!out)return false;
    const size_t n=Width*q.rows,end=size_t(q.offset)+q.bytes;
    if(q.palette==NoPalette)
        return EspUiAssetBlock::decode(pack,packSize,q.offset,end,
                 reinterpret_cast<uint8_t*>(out),n*2U,n*2U);
    return palettes&&q.palette<paletteCount&&
           EspUiAssetBlock::decodeIndices(pack,packSize,q.offset,end,out,n,capacity)&&
           EspUiAssetBlock::expand(out,n,capacity,palettes[q.palette],256);
}
}
#endif
