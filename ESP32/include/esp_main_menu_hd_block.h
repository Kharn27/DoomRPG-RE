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
/* ROM240 whole-button blink: only enabled selected plates go black.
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
inline void blackenButtonRow(uint16_t* rail){
    for(int x=ButtonInset;x<ButtonInset+ButtonWidth;++x)rail[x]=0U;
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
