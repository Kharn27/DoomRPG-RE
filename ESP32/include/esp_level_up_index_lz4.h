#ifndef DOOMRPG_ESP_LEVEL_UP_INDEX_LZ4_H
#define DOOMRPG_ESP_LEVEL_UP_INDEX_LZ4_H
#include "esp_lz4_block.h"

// Fixed LEVEL UP 320x8 band. The input lives in immutable flash; output
// occupies the first half of the caller's existing uint16_t[2560] scratch.
namespace EspLevelUpIndexLz4 {
enum { Pixels=2560 };
inline bool decodeIndices(const uint8_t* pack,size_t packSize,size_t begin,size_t end,
                          uint16_t* band,size_t pixels){
    if(!pack||!band||pixels!=Pixels||begin>=end||end>packSize||
       end-begin>Pixels)return false;
    uint8_t* indices=reinterpret_cast<uint8_t*>(band);
    const size_t size=end-begin;
    if(size==Pixels){
        memcpy(indices,pack+begin,Pixels);
        return true;
    }
    return EspLz4Block::decode(pack+begin,size,indices,Pixels);
}
inline bool expand(uint16_t* band,size_t pixels,const uint16_t* palette){
    if(!band||!palette||pixels!=Pixels)return false;
    const uint8_t* indices=reinterpret_cast<const uint8_t*>(band);
    // At i, read byte i before writing bytes 2*i and 2*i+1.
    // Those writes cannot touch any still-unread byte j<i.
    for(size_t i=pixels;i!=0;){
        --i;
        const uint8_t index=indices[i];
        band[i]=palette[index];
    }
    return true;
}
}
#endif
