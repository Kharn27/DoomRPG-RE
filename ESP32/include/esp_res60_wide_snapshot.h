#ifndef DOOMRPG_ESP32_RES60_WIDE_SNAPSHOT_H
#define DOOMRPG_ESP32_RES60_WIDE_SNAPSHOT_H
#include "esp_res60_world_preview.h"

/* Four exact 12-bit coordinates (including 2048), one 8-bit texture,
 * ten source-index bits and the two ray-visible flag bits. Byte access
 * only: no unaligned halfword loads, no quantization or endian reliance. */
typedef struct { uint8_t b[9]; } EspRes60WideLine;
typedef char EspRes60Wide_exact9[(sizeof(EspRes60WideLine)==9U)?1:-1];
typedef char EspRes60Wide_fits[(682U*sizeof(EspRes60WideLine)<=6144U &&
                               683U*sizeof(EspRes60WideLine)>6144U)?1:-1];
static inline int EspRes60Wide_encode(EspRes60WideLine* dst,uint32_t index,
                                      const EspRes60PreviewLine* line) {
    if(!dst||!line||index>=682U||line->texture>255U||
       line->x1>2048U||line->y1>2048U||line->x2>2048U||line->y2>2048U)return 0;
    uint8_t* b=dst->b;
    b[0]=(uint8_t)line->x1;b[1]=(uint8_t)line->y1;
    b[2]=(uint8_t)((line->x1>>8U)|((line->y1>>8U)<<4U));
    b[3]=(uint8_t)line->x2;b[4]=(uint8_t)line->y2;
    b[5]=(uint8_t)((line->x2>>8U)|((line->y2>>8U)<<4U));
    b[6]=(uint8_t)line->texture;
    const uint16_t meta=(uint16_t)(index|
        ((line->flags&ESP_RES60_PREVIEW_SPRITE_SPAN)?0x400U:0U)|
        ((line->flags&ESP_RES60_PREVIEW_OCCLUDER_ONLY)?0x800U:0U));
    b[7]=(uint8_t)meta;b[8]=(uint8_t)(meta>>8U);
    return 1;
}
static inline void EspRes60Wide_decode(const EspRes60WideLine* src,
                                       uint32_t* index,EspRes60PreviewLine* line){
    const uint8_t* b=src->b;
    line->x1=(uint16_t)(b[0]|((uint16_t)(b[2]&15U)<<8U));
    line->y1=(uint16_t)(b[1]|((uint16_t)(b[2]>>4U)<<8U));
    line->x2=(uint16_t)(b[3]|((uint16_t)(b[5]&15U)<<8U));
    line->y2=(uint16_t)(b[4]|((uint16_t)(b[5]>>4U)<<8U));
    line->texture=b[6];
    const uint16_t meta=(uint16_t)(b[7]|((uint16_t)b[8]<<8U));
    *index=meta&0x3ffU;
    line->flags=((meta&0x400U)?ESP_RES60_PREVIEW_SPRITE_SPAN:0U)|
                ((meta&0x800U)?ESP_RES60_PREVIEW_OCCLUDER_ONLY:0U);
}
#endif
