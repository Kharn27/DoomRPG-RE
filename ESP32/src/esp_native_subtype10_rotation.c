#include <stddef.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_door_animator.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_subtype10_rotation.h"
#include "esp_native_subtype10_world.h"

#include "esp_native_subtype10_action_owners.h"
#include "esp_native_subtype10_frame_collection_internal.h"

EspNativeSubtype10RotationResult EspNativeSubtype10Rotation_run(
    uint32_t arena,const EspPlayerViewState* beforeView,
    const EspPlayerViewState* afterView,const EspNativeGameplayTurnState* beforeTurn,
    const EspNativeGameplayTurnState* afterTurn,EspNativeGameplayDispatchResult* result,
    EspNativeSubtype10RotationRender render,void* context){
    ActionOwners owners={0};
    EspNativeSubtype10FrameCollection collection={0};
    if(!render||!beforeView||!afterView||!beforeTurn||!afterTurn||!result||
       !borrowActionOwners(arena,&owners)||
       !EspNativeSubtype10FrameCollection_begin(arena,&collection))
        return ESP_SUBTYPE10_ROTATION_REJECTED;
    if(EspNativeGameplayDispatch_commitTurn(beforeView,afterView,beforeTurn,afterTurn,result)
       !=ESP_NATIVE_GAMEPLAY_DISPATCH_OK){
        return EspNativeSubtype10FrameCollection_abort(&collection)?
            ESP_SUBTYPE10_ROTATION_REJECTED:ESP_SUBTYPE10_ROTATION_FATAL;
    }
    if(render(context,(uint8_t)afterView->viewAngle,0,&collection)&&
       borrowActionOwners(arena,&owners)&&
       EspNativeSubtype10FrameCollection_commit(&collection,&owners))
        return ESP_SUBTYPE10_ROTATION_COMMITTED;

    /* Drop all speculative observations, including a poisoned scope.
     * If identity was lost, do not render or restore a possibly new session. */
    if(!EspNativeSubtype10FrameCollection_abort(&collection))
        return ESP_SUBTYPE10_ROTATION_FATAL;
    if(EspNativeGameplayDispatch_rollbackTurn(afterView,beforeView,afterTurn,beforeTurn,result)
       !=ESP_NATIVE_GAMEPLAY_DISPATCH_ROLLED_BACK)
        return ESP_SUBTYPE10_ROTATION_FATAL;
    /* Recovery uses a new discard-only ticket in the same stack buffer.
     * It must never publish an observation to either activation owner. */
    if(!EspNativeSubtype10FrameCollection_begin(arena,&collection))
        return ESP_SUBTYPE10_ROTATION_FATAL;
    const int recovered=render(context,(uint8_t)beforeView->viewAngle,1,&collection)&&
        EspNativeSubtype10FrameCollection_ready(&collection);
    const int closed=EspNativeSubtype10FrameCollection_abort(&collection);
    return recovered&&closed?ESP_SUBTYPE10_ROTATION_ROLLED_BACK:ESP_SUBTYPE10_ROTATION_FATAL;
}
