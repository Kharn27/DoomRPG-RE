#include "esp_native_subtype7_world.h"
#include "esp_map_line_topology_query.h"
#include "esp_map_runtime.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_projection_overlay.h"
#include "esp_native_subtype7_owner.h"

static int inMask(uint8_t type,uint16_t mask) {
    return type<16U && (mask&(uint16_t)(1U<<type));
}

static int ready(uint32_t arena) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterDropView* drops=EspNativeGameplayMonsterDrop_view();
    return arena && runtime && top && monsters && drops &&
        EspMapRuntime_isLoaded() && EspMapSpriteTopology_isReady() &&
        runtime->arenaFNV1a==arena && top->sourceArenaFNV1a==arena &&
        top->spriteCount==runtime->mapSpriteCount && top->spriteCount<=UINT16_MAX &&
        monsters->sourceArenaFNV1a==arena && monsters->records &&
        monsters->count==top->enemyCount &&
        monsters->count<=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT &&
        drops->sourceArenaFNV1a==arena && drops->active==1U && drops->records &&
        EspNativeGameplayCrateState_isResident();
}

int EspNativeSubtype7World_occupied(uint32_t arena,uint16_t tile,uint16_t mask) {
    if (mask!=ESP_NATIVE_SUBTYPE7_OCCUPANCY_MASK || tile>=1024U || !ready(arena))
        return -1;
    const int line=EspMapLineTopologyQuery_maskedOccupancy(tile,mask);
    if (line!=0) return line;
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    for (uint32_t i=0U;i<top->spriteCount;++i) {
        uint8_t type,subtype;
        uint16_t state,order;
        /* Projection of action removal, crate conversion, consumed pickups.
         * Do NOT call the public combat getter: its syncOwner is not pure. */
        if (!EspNativeGameplayProjectionOverlay_getEntity(i,&type,&subtype,&state,&order))
            return -1;
        if (!(state&ESP_MAP_SPRITE_TOPOLOGY_LINKED) ||
            (state&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=tile || !inMask(type,mask))
            continue;
        if (type==ESP_MAP_ENTITY_TYPE_ENEMY) {
            const EspNativeGameplayMonsterRecord* m=
                EspNativeGameplayMonsterState_find((uint16_t)i);
            if (!m || m->subtype!=subtype || m->alive>1U) return -1;
            if (!m->alive) continue; /* logical post-death unlink */
        }
        return 1;
    }
    const EspNativeGameplayMonsterDropView* drops=EspNativeGameplayMonsterDrop_view();
    for (unsigned i=0U;i<ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS;++i) {
        const EspNativeGameplayMonsterDropRecord* d=&drops->records[i];
        if (d->active>1U || d->taken>1U) return -1;
        if (d->active && !d->taken && d->tileIndex==tile && inMask(d->type,mask))
            return 1;
    }
    return 0;
}

static int occupied(void* context,uint16_t tile,uint16_t mask) {
    return EspNativeSubtype7World_occupied(*(const uint32_t*)context,tile,mask);
}

EspNativeSubtype7JointResult EspNativeSubtype7World_publish(
    uint16_t parentSprite,uint16_t playerTile,EspNativeSubtype7SpatialJournal* out) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    EspNativeSubtype7Catalog catalog;
    EspNativeSubtype7PairState pair;
    if (!out || !runtime || !ready(runtime->arenaFNV1a) ||
        !EspNativeSubtype7Owner_snapshot(&catalog) ||
        EspNativeSubtype7Catalog_find(&catalog,runtime->arenaFNV1a,parentSprite,&pair)
            !=ESP_NATIVE_SUBTYPE7_ROLE_PARENT || pair.flags)
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    const EspNativeGameplayMonsterRecord* root=EspNativeGameplayMonsterState_find(parentSprite);
    if (!root || root->subtype!=7U || root->alive!=0U)
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    for (unsigned i=1U;i<=2U;++i) {
        const EspNativeGameplayMonsterRecord* child=
            EspNativeGameplayMonsterState_find((uint16_t)(parentSprite+i));
        if (!child || child->subtype!=4U || child->alive!=1U)
            return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    }
    uint32_t arena=runtime->arenaFNV1a;
    return EspNativeSubtype7Spatial_publish(parentSprite,playerTile,occupied,&arena,out);
}
