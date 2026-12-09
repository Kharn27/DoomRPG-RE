#ifndef DOOMRPG_ESP_UI_ASSET_BLOCK_H
#define DOOMRPG_ESP_UI_ASSET_BLOCK_H
#include "esp_lz4_block.h"

// Independent immutable flash block; callers own the bounded scratch and
// verify expanded RGB565 CRC before composition/presentation. No allocation.
namespace EspUiAssetBlock {
enum { MaxPixels=2560, MaxBytes=MaxPixels*2, PaletteWords=256 };
inline bool decode(const uint8_t* pack,size_t packSize,size_t begin,size_t end,
                   uint8_t* dst,size_t decoded,size_t capacity){
    if(!pack||!dst||!decoded||decoded>MaxBytes||decoded>capacity||
       begin>=end||end>packSize||end-begin>decoded)return false;
    const size_t stored=end-begin;
    if(stored==decoded){memcpy(dst,pack+begin,decoded);return true;}
    return EspLz4Block::decode(pack+begin,stored,dst,decoded);
}
inline bool decodeIndices(const uint8_t* pack,size_t packSize,size_t begin,size_t end,
                          uint16_t* band,size_t pixels,size_t capacityPixels){
    if(!band||!pixels||pixels>MaxPixels||pixels>capacityPixels)return false;
    return decode(pack,packSize,begin,end,reinterpret_cast<uint8_t*>(band),pixels,pixels);
}
inline bool expand(uint16_t* band,size_t pixels,size_t capacityPixels,
                   const uint16_t* palette,size_t paletteWords){
    if(!band||!palette||paletteWords!=PaletteWords||!pixels||
       pixels>MaxPixels||pixels>capacityPixels)return false;
    const uint8_t* indices=reinterpret_cast<const uint8_t*>(band);
    // Read byte i before overwriting words at i; no unread index j<i touched.
    for(size_t i=pixels;i!=0;){--i;const uint8_t index=indices[i];band[i]=palette[index];}
    return true;
}
}
#endif
