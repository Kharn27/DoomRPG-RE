#ifndef ESP_NATIVE_SUBTYPE10_ACTION_OWNERS_INTERNAL_H
#define ESP_NATIVE_SUBTYPE10_ACTION_OWNERS_INTERNAL_H
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_door_animator.h"
#include "esp_native_subtype10_world.h"

typedef struct ActionOwners_s {
    EspNativeGameplayMonsterView emptyMonsters;
    EspNativeGameplayMonsterPositionView emptyPositions;
    const EspNativeGameplayMonsterView* monsters;
    const EspNativeGameplayMonsterPositionView* positions;
    const EspNativeSubtype10DeathOrigins* origins;
} ActionOwners;

/* No ensure, no invented history and no fallback to the historical gate.
 * Reacquire after render: borrowed identities are not commit receipts. */
#ifndef ESP_SUBTYPE10_ACTION_OWNERS_TYPE_ONLY
static int borrowActionOwners(uint32_t arena,ActionOwners* out){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    const EspNativeSubtype10World* world=EspNativeSubtype10World_view(arena);
    if(!arena||!runtime||runtime->arenaFNV1a!=arena||!topology||
       !EspMapRuntime_isLoaded()||!EspMapSpriteTopology_isReady()||
       topology->spriteCount!=runtime->mapSpriteCount||
       !world||!world->lifecycle.orderKnown||
       EspNativeDoorAnimator_hasPendingFrames())return 0;
    out->monsters=EspNativeGameplayMonsterState_view();
    if(!EspNativeGameplayMonsterPosition_borrow(arena,&out->positions))return 0;
    if(!topology->enemyCount){
        if(out->monsters||out->positions)return 0;
        out->emptyMonsters.sourceArenaFNV1a=arena;
        out->emptyPositions.sourceArenaFNV1a=arena;
        out->emptyPositions.active=1U;
        out->monsters=&out->emptyMonsters;
        out->positions=&out->emptyPositions;
    }else if(!out->monsters||!out->positions||
             out->monsters->count!=topology->enemyCount)return 0;
    out->origins=EspNativeSubtype10World_quiescentDeathOrigins(arena);
    return EspNativeSubtype10Reservations_valid(&world->reservations,&world->lifecycle,
        out->monsters,out->positions,out->origins);
}
#endif

#endif
