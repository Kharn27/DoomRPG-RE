#ifndef DOOMRPG_ESP_ARSENAL_ASSET_BLOCK_H
#define DOOMRPG_ESP_ARSENAL_ASSET_BLOCK_H
#include "esp_ui_asset_block.h"

namespace EspArsenalAsset {
enum { NoPalette=0xffffU };
struct Block { uint32_t offset,crc; uint16_t pixels,bytes,palette; };
// The generated pack is immutable. RGB565 and INDEX8 share the P5 decoder;
// indexed blocks use a RGB565 palette in flash, not extra RAM. CRC checks
// refer to the reconstructed pixels; quantization is host-only.
inline bool decode(const Block& q,const uint8_t* pack,size_t packSize,
                   const uint16_t (*palettes)[256],size_t paletteCount,
                   uint16_t* out,size_t pixels,size_t capacityPixels){
    if(!out||!pixels||pixels>EspUiAssetBlock::MaxPixels||pixels>capacityPixels||
       q.pixels!=pixels||q.offset>packSize||q.bytes>packSize-q.offset)return false;
    const size_t end=size_t(q.offset)+q.bytes;
    if(q.palette==NoPalette)
        return EspUiAssetBlock::decode(pack,packSize,q.offset,end,
                 reinterpret_cast<uint8_t*>(out),pixels*2U,capacityPixels*2U);
    if(!palettes||q.palette>=paletteCount)return false;
    return EspUiAssetBlock::decodeIndices(pack,packSize,q.offset,end,out,pixels,capacityPixels) &&
           EspUiAssetBlock::expand(out,pixels,capacityPixels,palettes[q.palette],256);
}
}
#endif
