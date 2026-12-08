#ifndef DOOMRPG_ESP_LEVEL_UP_INDEX_LZ4_H
#define DOOMRPG_ESP_LEVEL_UP_INDEX_LZ4_H
#include "esp_ui_asset_block.h"

// Keep the exact P4 fixed-geometry contract for the first consumer.
namespace EspLevelUpIndexLz4 {
enum { Pixels=2560 };
inline bool decodeIndices(const uint8_t* pack,size_t packSize,size_t begin,size_t end,
                          uint16_t* band,size_t pixels){
    return pixels==Pixels && EspUiAssetBlock::decodeIndices(pack,packSize,begin,end,band,pixels,Pixels);
}
inline bool expand(uint16_t* band,size_t pixels,const uint16_t* palette){
    return pixels==Pixels && EspUiAssetBlock::expand(band,pixels,Pixels,palette,256);
}
}
#endif
