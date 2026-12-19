#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_SPAWN_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_SPAWN_H
#include <stdint.h>
#define ESP_NATIVE_SUBTYPE7_NO_TILE UINT16_C(0xffff)
#define ESP_NATIVE_SUBTYPE7_OCCUPANCY_MASK UINT16_C(0xff87)
/* Pure post-unlink placement; query the staged world after root drop.
 * World query: 0 free, 1 blocked, anything else unavailable.
 * Player sentinel precedes linked-list lookup. No owner writes or RNG.
 * Off-map legacy candidates are not representable: refuse transaction.
 * Pair identity and persistence are the caller's future responsibility. */
typedef int (*EspNativeSubtype7Occupancy)(void*,uint16_t,uint16_t);
typedef struct {
    uint16_t firstTile, secondTile;
    uint8_t consumeFirstDeath;
} EspNativeSubtype7SpawnPlan;
static inline int EspNativeSubtype7Spawn_prepare(
    uint16_t parentTile,uint16_t playerTile,uint8_t alreadySpawned,
    EspNativeSubtype7Occupancy query,void* context,
    EspNativeSubtype7SpawnPlan* out) {
    if (!out || !query || parentTile>=1024U || playerTile>=1024U ||
        alreadySpawned>1U) return 0;
    EspNativeSubtype7SpawnPlan plan={
        ESP_NATIVE_SUBTYPE7_NO_TILE,ESP_NATIVE_SUBTYPE7_NO_TILE,0U};
    if (!alreadySpawned) {
        const int x=parentTile%32,y=parentTile/32;
        const int dx[5]={0,-1,1,0,0},dy[5]={0,0,0,-1,1};
        plan.consumeFirstDeath=1U;
        for (unsigned i=0;i<5U;++i) {
            const int nx=x+dx[i],ny=y+dy[i];
            if (nx<0 || nx>=32 || ny<0 || ny>=32) return 0;
            const uint16_t tile=(uint16_t)(ny*32+nx);
            if (tile==playerTile) continue;
            const int blocked=query(context,tile,ESP_NATIVE_SUBTYPE7_OCCUPANCY_MASK);
            if (blocked!=0 && blocked!=1) return 0;
            if (blocked) continue;
            if (i==0U) plan.firstTile=tile;
            else { plan.secondTile=tile; break; }
        }
    }
    *out=plan;
    return 1;
}
#endif
