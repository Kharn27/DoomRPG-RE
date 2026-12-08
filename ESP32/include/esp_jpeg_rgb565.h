#ifndef DOOMRPG_ESP_JPEG_RGB565_H
#define DOOMRPG_ESP_JPEG_RGB565_H
#include <stddef.h>
#include <stdint.h>
namespace EspJpegRgb565 {
// Caller-owned, byte-addressable memory; no internal allocation, LCD or SD ownership.
struct Workspace {
    alignas(4) uint8_t pool[4096];
    uint8_t input[2048];
};
using Read=bool (*)(void*,uint32_t,void*,size_t);
// Decode baseline JPEG at full scale, selecting a contiguous row range.
// Read offsets are relative to the compressed image; dst has width*rows pixels.
// Return zero on success, ROM error or negative validation error otherwise.
int decode(Workspace& work,Read read,void* context,uint32_t bytes,
           unsigned width,unsigned height,unsigned first,unsigned rows,uint16_t* dst);
inline uint16_t rgb565(uint8_t r,uint8_t g,uint8_t b){
    return uint16_t((uint16_t(r&0xf8U)<<8)|(uint16_t(g&0xfcU)<<3)|(b>>3));
}
}
#endif
