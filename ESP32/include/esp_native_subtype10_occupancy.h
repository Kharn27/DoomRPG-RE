#ifndef ESP_NATIVE_SUBTYPE10_OCCUPANCY_H
#define ESP_NATIVE_SUBTYPE10_OCCUPANCY_H

#include <stdint.h>
#include "esp_native_subtype10_corpse.h"

/* A boolean query needs only the complete type set of the REACHABLE
 * legacy entityDb chain, not entity identity or traversal order. The
 * provider must account for wall-head replacement, later link/unlink,
 * all line and sprite entities, and dynamic overlays. Raw topology or
 * a navigation-mask filtered first hit is not a valid provider. */
typedef int (*EspNativeSubtype10TileTypes)(void*, uint16_t, uint32_t*);

typedef enum EspNativeSubtype10OccupancyResult_e {
    ESP_SUBTYPE10_OCCUPANCY_INVALID = -1,
    ESP_SUBTYPE10_OCCUPANCY_FREE = 0,
    ESP_SUBTYPE10_OCCUPANCY_BLOCKED = 1
} EspNativeSubtype10OccupancyResult;

#define ESP_SUBTYPE10_WALL_TYPE 9U
#define ESP_SUBTYPE10_PLAYER_TYPE 8U

/* Game_loadMapEntities final wall pass only. This is intentionally NOT
 * recomputed from wall bits on every query: later links can prepend to
 * the sentinel or change the reachable chain. Output untouched on error.
 * beforeTypes describes the entire already-built initial tile chain;
 * headIsLine describes only its actual head, not any line in the chain. */
static inline int EspNativeSubtype10Occupancy_initialTypes(
    uint32_t beforeTypes, uint8_t headIsLine, uint8_t wall,
    uint32_t* outTypes) {
    if (!outTypes || headIsLine > 1U || wall > 1U ||
        (headIsLine && !beforeTypes)) return 0;
    *outTypes = wall && !headIsLine
        ? (UINT32_C(1) << ESP_SUBTYPE10_WALL_TYPE) : beforeTypes;
    return 1;
}

static inline uint16_t EspNativeSubtype10Occupancy_tile(int16_t x, int16_t y) {
    return (uint16_t)(((uint16_t)y >> 6U) * 32U + ((uint16_t)x >> 6U));
}

/* Contract for resurrection's 0x3f87 mask ONLY.
 * Original player destination sentinel wins before entityDb lookup.
 * No segment trace, plane traversal, visual pose or current view position.
 * Native valid coordinate domain 0..2047; invalid inputs fail closed.
 * Provider: 1=complete type set (zero is known empty), otherwise unknown.
 * It must be read-only and never initialize an owner on demand. */
static inline EspNativeSubtype10OccupancyResult EspNativeSubtype10Occupancy_query(
    int16_t x, int16_t y, int16_t playerDestX, int16_t playerDestY,
    uint16_t mask, EspNativeSubtype10TileTypes readTypes, void* context) {
    if (mask != ESP_SUBTYPE10_CORPSE_MASK || !readTypes ||
        !EspNativeSubtype10Corpse_validXY(x,y) ||
        !EspNativeSubtype10Corpse_validXY(playerDestX,playerDestY))
        return ESP_SUBTYPE10_OCCUPANCY_INVALID;
    const uint16_t tile=EspNativeSubtype10Occupancy_tile(x,y);
    if (tile==EspNativeSubtype10Occupancy_tile(playerDestX,playerDestY))
        return ESP_SUBTYPE10_OCCUPANCY_BLOCKED;
    uint32_t types=0;
    if (readTypes(context,tile,&types)!=1)
        return ESP_SUBTYPE10_OCCUPANCY_INVALID;
    return (types & mask) != 0U
        ? ESP_SUBTYPE10_OCCUPANCY_BLOCKED : ESP_SUBTYPE10_OCCUPANCY_FREE;
}

#endif
