#pragma once
#include <stdint.h>
#include "platform_video_config.h"

/* Exact RGB565 wire order for classic little-endian ESP32.
 * 160 packed words per physical row, two identical rows per submission.
 * No framebuffer writes; raw 32-bit aligned storage for TFT_eSPI pushPixels. */
static_assert(DOOMRPG_INTEGER_SCALE == 2 &&
              DOOMRPG_LOGICAL_WIDTH == 160 &&
              DOOMRPG_PHYSICAL_WIDTH == 320 &&
              DOOMRPG_PHYSICAL_HEIGHT == 240,
              "P1 applies only to the classic 2x panel");

inline uint32_t EspLcdPair_clockHz(uint32_t apb, uint32_t reg) {
    // ESP32 SPI_CLOCK_REG: sysclk[31], pre[30:18], N[17:12].
    return (reg & 0x80000000u) ? apb :
        apb / ((((reg >> 18) & 0x1fffu) + 1u) *
               (((reg >> 12) & 0x3fu) + 1u));
}

inline void EspLcdPair_prepare(const uint16_t* src, uint32_t* words) {
    for (int x = 0; x < DOOMRPG_LOGICAL_WIDTH; ++x) {
        const uint32_t c = src[x];
        const uint32_t wire = ((c & 0xffu) << 8) | (c >> 8);
        const uint32_t duplicated = wire | (wire << 16);
        words[x] = duplicated;
        words[x + DOOMRPG_LOGICAL_WIDTH] = duplicated;
    }
}

/* Caller owns the only LCD transaction. Driver's synchronous pushPixels
 * consumes the whole aligned buffer before returning. Keep the driver's
 * established swap=true convention outside this full-frame-only path. */
template<class Display, class ClockWitness>
__attribute__((noinline)) bool EspLcdPair_present(
        Display& display, const uint16_t* fb, ClockWitness witness) {
    if (!fb || !display.getSwapBytes()) return false;
    alignas(4) uint32_t rows[DOOMRPG_PHYSICAL_WIDTH]; // 1280B, transient stack
    display.startWrite();
    display.setAddrWindow(0, 0, DOOMRPG_PHYSICAL_WIDTH, DOOMRPG_PHYSICAL_HEIGHT);
    witness();
    display.setSwapBytes(false);
    for (int y = 0; y < DOOMRPG_LOGICAL_HEIGHT; ++y) {
        EspLcdPair_prepare(fb + y * DOOMRPG_LOGICAL_WIDTH, rows);
        display.pushPixels(rows, DOOMRPG_PHYSICAL_WIDTH * 2u);
    }
    display.setSwapBytes(true);
    display.endWrite();
    return true;
}
