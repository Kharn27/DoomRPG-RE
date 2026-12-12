#ifndef DOOMRPG_ESP32_VIDEO_NEAREST_H
#define DOOMRPG_ESP32_VIDEO_NEAREST_H

#include <stdint.h>

/* Bounded 16-bit destination -> source coordinate, nearest neighbour.
 * Equal to floor(dstCoord * srcExtent / physicalExtent). No allocation.
 * UINT16_MAX denotes an invalid coordinate/extent and must not be indexed. */
static inline uint16_t EspVideoNearest_source(uint16_t dstCoord,
                                              uint16_t srcExtent,
                                              uint16_t physicalExtent) {
    if (srcExtent == 0U || physicalExtent == 0U ||
        dstCoord >= physicalExtent) {
        return UINT16_MAX;
    }
    return (uint16_t)(((uint32_t)dstCoord * (uint32_t)srcExtent) /
                      (uint32_t)physicalExtent);
}

/* Exact floor(x*192/320): every three source pixels produce A A B B C.
 * Caller owns disjoint 192-pixel source and 320-pixel destination rows.
 * Same row-reuse approach as the classic 2x presenter, no table or division. */
static inline void EspVideoNearest_expand192To320(const uint16_t* source,
                                                  uint16_t* destination) {
    for (unsigned group = 0; group < 64U; ++group) {
        const uint16_t a=source[0], b=source[1], c=source[2];
        destination[0]=a;
        destination[1]=a;
        destination[2]=b;
        destination[3]=b;
        destination[4]=c;
        source+=3;
        destination+=5;
    }
}

#endif
