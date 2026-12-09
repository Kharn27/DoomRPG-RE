#ifndef ESP_MAIN_MENU_HD_BLOCK_H
#define ESP_MAIN_MENU_HD_BLOCK_H
#include "esp_ui_asset_block.h"

namespace EspMainMenuHd {
enum { Width=118, Height=240, Rows=4, Pixels=Width*Rows, NoPalette=65535 };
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
