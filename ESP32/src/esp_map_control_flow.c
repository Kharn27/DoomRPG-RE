#include <stddef.h>
#include <string.h>

#include "esp_map_control_flow.h"
#include "esp_player_view_state.h"

int EspMapControlFlow_buildGoto(uint32_t arg1, int32_t oldSin,
                               int32_t oldCos, EspMapGotoIntent* out) {
    uint32_t x = arg1 & 255U, y = (arg1 >> 8U) & 255U;
    uint8_t angle = (uint8_t)(arg1 >> 16U);
    uint32_t facing;
    if (out == NULL) return 0;
    memset(out, 0, sizeof(*out));
    if (x >= 32U || y >= 32U ||
        !((oldSin == 0 && (oldCos == 65536 || oldCos == -65536)) ||
          (oldCos == 0 && (oldSin == 65536 || oldSin == -65536))) ||
        !EspPlayerView_cardinalBasis(angle, NULL, NULL, NULL, NULL, &facing))
        return 0;
    out->destX = (int32_t)(x * 64U + 32U);
    out->destY = (int32_t)(y * 64U + 32U);
    /* Cardinal 16.16 values divide exactly, including negative values. */
    out->transientX = out->destX - oldCos / 65536;
    out->transientY = out->destY + oldSin / 65536;
    out->angle = angle;
    out->exitFlags = 240U;
    out->enterFlags = 15U;
    out->arrivalRunFlags = facing | 0x400U | out->enterFlags;
    return 1;
}

int EspMapControlFlow_buildTrigger(uint32_t arg1, EspMapTriggerIntent* out) {
    uint32_t x = arg1 & 255U, y = (arg1 >> 8U) & 255U;
    if (out == NULL) return 0;
    memset(out, 0, sizeof(*out));
    if (x >= 32U || y >= 32U) return 0;
    out->x = (uint8_t)x;
    out->y = (uint8_t)y;
    out->tile = (uint16_t)(y * 32U + x);
    out->runFlags = 0x100U;
    return 1;
}

uint8_t EspMapControlFlow_portalInitialDelay(uint32_t randomWord) {
    return (uint8_t)((randomWord & 255U) % 3U);
}
