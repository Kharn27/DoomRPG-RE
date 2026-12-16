#include <stddef.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_rotation.h"
#include "esp_native_subtype10_world.h"

typedef struct RotationOwners_s {
    EspNativeGameplayMonsterView emptyMonsters;
    EspNativeGameplayMonsterPositionView emptyPositions;
    const EspNativeGameplayMonsterView* monsters;
    const EspNativeGameplayMonsterPositionView* positions;
    const EspNativeSubtype10DeathOrigins* origins;
} RotationOwners;

/* No ensure, no invented history and no fallback to the historical gate.
 * Reacquire after render: borrowed identities are not commit receipts. */
static int borrowRotationOwners(uint32_t arena,RotationOwners* out){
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

EspNativeSubtype10RotationResult EspNativeSubtype10Rotation_run(
    uint32_t arena,const EspPlayerViewState* beforeView,
    const EspPlayerViewState* afterView,const EspNativeGameplayTurnState* beforeTurn,
    const EspNativeGameplayTurnState* afterTurn,EspNativeGameplayDispatchResult* result,
    EspNativeSubtype10RotationRender render,void* context){
    RotationOwners owners={0};
    EspNativeMonsterActivationCapture capture={0};
    if(!render||!beforeView||!afterView||!beforeTurn||!afterTurn||!result||
       !borrowRotationOwners(arena,&owners)||
       !EspNativeGameplayMonsterActivation_beginCapture(arena,&capture))
        return ESP_SUBTYPE10_ROTATION_REJECTED;
    uint32_t ticket=capture.ticket;
    if(EspNativeGameplayDispatch_commitTurn(beforeView,afterView,beforeTurn,afterTurn,result)
       !=ESP_NATIVE_GAMEPLAY_DISPATCH_OK){
        return EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket)?
            ESP_SUBTYPE10_ROTATION_REJECTED:ESP_SUBTYPE10_ROTATION_FATAL;
    }
    if(render(context,(uint8_t)afterView->viewAngle,0)&&
       borrowRotationOwners(arena,&owners)&&
       EspNativeGameplayMonsterActivation_commitCapture(&capture,ticket,
           owners.monsters,owners.positions,owners.origins))
        return ESP_SUBTYPE10_ROTATION_COMMITTED;

    /* Drop all speculative observations, including a poisoned scope.
     * If identity was lost, do not render or restore a possibly new session. */
    if(!EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket))
        return ESP_SUBTYPE10_ROTATION_FATAL;
    if(EspNativeGameplayDispatch_rollbackTurn(afterView,beforeView,afterTurn,beforeTurn,result)
       !=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK)
        return ESP_SUBTYPE10_ROTATION_FATAL;
    /* Recovery uses a new discard-only ticket in the same stack buffer.
     * It must never publish an observation to either activation owner. */
    if(!EspNativeGameplayMonsterActivation_beginCapture(arena,&capture))
        return ESP_SUBTYPE10_ROTATION_FATAL;
    ticket=capture.ticket;
    const int recovered=render(context,(uint8_t)beforeView->viewAngle,1);
    const int closed=EspNativeGameplayMonsterActivation_abortCapture(&capture,ticket);
    return recovered&&closed?ESP_SUBTYPE10_ROTATION_ROLLED_BACK:ESP_SUBTYPE10_ROTATION_FATAL;
}
