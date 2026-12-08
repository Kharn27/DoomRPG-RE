#ifndef DOOMRPG_BOOT_CREDITS_JPEG_H
#define DOOMRPG_BOOT_CREDITS_JPEG_H
#include "esp_boot_credits_scroll.h"
#include <string.h>
namespace EspBootCredits {
constexpr unsigned jpegBands=sheet/cacheRows;
constexpr unsigned jpegHeaderBytes=8U+4U*(jpegBands+1U);
constexpr unsigned jpegBandMax=32768U;
static_assert(sheet%cacheRows==0 && jpegBands==64,"credits JPEG band contract");
struct JpegIndex {
    uint32_t offsets[jpegBands+1U];
    bool parse(const uint8_t* h,size_t n,uint32_t fileBytes){
        if(!h||n!=jpegHeaderBytes||memcmp(h,"DRJPG001",8)||
           le32(h+8)!=jpegHeaderBytes||le32(h+8+4*jpegBands)!=fileBytes)return false;
        for(unsigned i=0;i<jpegBands;++i){
            const uint32_t a=le32(h+8+4*i),b=le32(h+12+4*i);
            if(b<=a||b-a>jpegBandMax||b>fileBytes)return false;
        }
        for(unsigned i=0;i<=jpegBands;++i)offsets[i]=le32(h+8+4*i);
        return true;
    }
};
// Extend a fill to a complete JPEG band only when no visible row can be
// overwritten. A 240-row ring may require a partial band during movement.
inline unsigned jpegFillEnd(unsigned top,unsigned end,unsigned capacity){
    const unsigned rounded=(end+cacheRows-1U)/cacheRows*cacheRows;
    const unsigned safe=(top/cacheRows)*cacheRows+capacity;
    return rounded<=safe&&rounded<=sheet?rounded:end;
}
}
#endif
