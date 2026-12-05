#ifndef DOOMRPG_ESP32_LOADING_ART_H
#define DOOMRPG_ESP32_LOADING_ART_H

#include <stdint.h>

#define ESP_LOADING_ART_W 160
#define ESP_LOADING_ART_H 120
#define ESP_LOADING_ART_X 30
#define ESP_LOADING_ART_Y 86
#define ESP_LOADING_ART_BAR_W 100
#define ESP_LOADING_ART_BAR_H 10
#define ESP_LOADING_ART_BAR_BYTES 2000U
#define ESP_LOADING_ART_FRAME_BYTES 38400U
#define ESP_LOADING_ART_FRAME_CRC 0x0b1741baU
#define ESP_LOADING_ART_BAR_CRC 0x584ba14eU

#ifdef __cplusplus
extern "C" {
#endif

/* Only the initial loading owner may call this, with the original background
 * already painted. 1 = complete art, 0 = untouched, -1 = framebuffer dirty
 * (caller must restore wallpaper BEFORE presenting fallback). On success the
 * caller owns a 2000 B strip; no open File survives the call. */
int EspLoadingArt_begin(uint16_t* fb, uint16_t** strip);
void EspLoadingArt_release(uint16_t* strip);

#ifdef __cplusplus
}
#endif

/* Manifest cut edges. The existing transition clamps percent monotonically;
 * LCD GRAM retains the dark suffix. Repaint only the opaque lit prefix from
 * this owned strip, never from potentially overwritten shared FB pixels. */
static inline unsigned EspLoadingArt_width(unsigned percent) {
    static const uint8_t edges[22] = {
        0,6,11,16,20,25,30,35,39,44,49,53,58,63,68,72,77,81,85,90,94,100
    };
    if (percent > 100U) percent = 100U;
    return edges[percent * 21U / 100U];
}

static inline unsigned EspLoadingArt_paint(uint16_t* fb,
                                           const uint16_t* strip,
                                           unsigned percent) {
    const unsigned w = EspLoadingArt_width(percent);
    unsigned y, x;
    if (!fb || !strip) return 0U;
    for (y = 0; y < ESP_LOADING_ART_BAR_H; ++y)
        for (x = 0; x < w; ++x)
            fb[(ESP_LOADING_ART_Y+y)*ESP_LOADING_ART_W+ESP_LOADING_ART_X+x] =
                strip[y*ESP_LOADING_ART_BAR_W+x];
    return w;
}

#endif
