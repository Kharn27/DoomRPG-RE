#ifndef ESP_NATIVE_REVIVAL_FX_H
#define ESP_NATIVE_REVIVAL_FX_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Serialized presentation lease, not a gameplay/save owner. */
void EspNativeRevivalFx_begin(uint16_t sprite, uint8_t phase);
uint32_t EspNativeRevivalFx_end(void);
#ifdef __cplusplus
}
#endif

/* Original small procedural flame, drawn in the corpse's billboard order.
 * Coordinates are normalized to 0..63 horizontally and bottom-to-top.
 * Zero means transparent. No textures, allocations or random state. */
static inline uint16_t EspNativeRevivalFx_color(int u, int v, unsigned phase) {
    if ((unsigned)u >= 64U || (unsigned)v >= 64U || phase >= 3U) return 0;
    const int height = phase == 1U ? 62 : phase == 0U ? 44 : 39;
    int center = 32 + ((v / 8 + (int)phase) % 3 - 1) * 3;
    int width = 25 * (height - v) / height;
    int d = u - center;
    if (d < 0) d = -d;
    if (v >= height || d >= width) return 0;
    if (d * 3 < width && v < height * 2 / 3) return 0xffb5U;
    if (d * 2 < width || (u + v + (int)phase * 7) % 11 < 3) return 0xfd20U;
    return 0xe9a0U;
}

/* Screen-space bounds are derived by the actual billboard projection. The
 * column test is the same as the sprite span raster; nearer sprites drawn
 * subsequently can cover the flame. All writes stay inside the viewport. */
static inline uint32_t EspNativeRevivalFx_paint(
    uint16_t* pixels, int pitch, int width, int height, const int* columns,
    int x0, int x1, int floorY, int flameHeight, int scale, unsigned phase) {
    if (!pixels || !columns || width <= 0 || height <= 0 || pitch < width ||
        x1 <= x0 || flameHeight <= 0 || phase >= 3U) return 0U;
    uint32_t n = 0;
    int left = x0 < 0 ? 0 : x0, right = x1 > width ? width : x1;
    int top = floorY - flameHeight;
    if (top < 0) top = 0;
    int bottom = floorY > height ? height : floorY;
    for (int x = left; x < right; ++x) {
        if (columns[x] < scale) continue;
        int u = (x - x0) * 64 / (x1 - x0);
        for (int y = top; y < bottom; ++y) {
            int v = (floorY - 1 - y) * 64 / flameHeight;
            uint16_t c = EspNativeRevivalFx_color(u, v, phase);
            if (c) { pixels[y * pitch + x] = c; ++n; }
        }
    }
    return n;
}
#endif
