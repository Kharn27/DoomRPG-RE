#include "esp_native_subtype7_compatibility.h"
#include "esp_map_runtime.h"

EspNativeSubtype7Member EspNativeSubtype7Compatibility_classify(
    const EspNativeSubtype7PairState* pair,uint32_t arena,uint16_t sprite) {
    if (!EspNativeSubtype7Pair_valid(pair,arena) || sprite<pair->parentSprite ||
        (unsigned)(sprite-pair->parentSprite)>2U)
        return ESP_NATIVE_SUBTYPE7_MEMBER_INVALID;
    const unsigned role=sprite-pair->parentSprite;
    if (!role) return ESP_NATIVE_SUBTYPE7_MEMBER_PARENT;
    if (!(pair->flags&ESP_NATIVE_SUBTYPE7_CONSUMED))
        return ESP_NATIVE_SUBTYPE7_MEMBER_DORMANT;
    return (pair->flags&(1U<<role))?ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED:
        ESP_NATIVE_SUBTYPE7_MEMBER_BORN;
}

static int factsValid(const EspNativeSubtype7LifeFacts* f,uint8_t alive) {
    return f->fate>=ESP_NATIVE_SUBTYPE7_FATE_LIVE &&
        f->fate<=ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH &&
        f->entityGib<=1U && f->active<=1U && f->inactive<=1U &&
        f->reserved<=1U && f->dropAvailable<=1U &&
        f->active+f->inactive==1U &&
        (alive!=0U)==(f->fate==ESP_NATIVE_SUBTYPE7_FATE_LIVE) &&
        (!f->active || alive) &&
        (f->fate!=ESP_NATIVE_SUBTYPE7_FATE_CORPSE || !f->entityGib) &&
        (f->fate!=ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH || f->entityGib);
}

int EspNativeSubtype7Compatibility_validate(
    const EspNativeSubtype7Catalog* image,
    const EspNativeGameplayMonsterStateSnapshot* monsters,
    const EspMapSpriteTopologyMonsterSnapshot* topology,
    const EspNativeGameplayMonsterPositionSnapshot* positions,
    const EspNativeGameplayMonsterActivationSnapshot* activation,
    EspNativeSubtype7LifeRead read,void* context) {
    EspNativeSubtype7Catalog fresh;
    if (!image || !EspNativeSubtype7Catalog_buildFromRuntime(&fresh) ||
        !EspNativeSubtype7Catalog_valid(image,fresh.arenaFNV) ||
        image->spriteCount!=fresh.spriteCount || image->count!=fresh.count)
        return 0;
    for (unsigned i=0;i<fresh.count;++i)
        if (image->records[i].parentSprite!=fresh.records[i].parentSprite ||
            image->records[i].parentDef!=fresh.records[i].parentDef) return 0;
    if (!fresh.count) return 1;
    const uint32_t arena=fresh.arenaFNV;
    const EspMapSpriteTopologyView* live=EspMapSpriteTopology_view();
    if (!read || !live ||
        !EspNativeGameplayMonsterState_snapshotShapeValid(monsters,arena) ||
        !EspMapSpriteTopology_monsterSnapshotShapeValid(topology,arena) ||
        !EspNativeGameplayMonsterPosition_snapshotShapeValid(positions,arena) ||
        !EspNativeGameplayMonsterActivation_snapshotShapeValid(activation,arena) ||
        monsters->count!=positions->count || monsters->count!=live->enemyCount ||
        topology->count<monsters->count) return 0;
    unsigned mi=0,ti=0;
    const uint16_t entity=ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
        ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT;
    const uint16_t aliveEntity=entity|ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    for (unsigned i=0;i<image->count;++i) {
        const EspNativeSubtype7CatalogRecord* r=&image->records[i];
        const EspNativeSubtype7PairState pair={arena,r->parentSprite,r->parentDef,r->flags};
        for (unsigned role=0;role<3U;++role) {
            const uint16_t sprite=(uint16_t)(r->parentSprite+role);
            const EspNativeSubtype7Member kind=
                EspNativeSubtype7Compatibility_classify(&pair,arena,sprite);
            while (mi<monsters->count && monsters->records[mi].spriteIndex<sprite) ++mi;
            while (ti<topology->count && topology->records[ti].spriteIndex<sprite) ++ti;
            if (mi>=monsters->count || ti>=topology->count ||
                sprite>=ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES ||
                kind==ESP_NATIVE_SUBTYPE7_MEMBER_INVALID) return 0;
            const EspNativeGameplayMonsterRecord* m=&monsters->records[mi];
            const EspNativeGameplayMonsterPositionRecord* p=&positions->records[mi];
            const EspMapSpriteTopologyMonsterRecord* t=&topology->records[ti];
            const uint16_t link=t->linkState;
            const unsigned linked=(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)!=0U;
            EspNativeSubtype7LifeFacts f={0};
            if (m->spriteIndex!=sprite || p->spriteIndex!=sprite ||
                t->spriteIndex!=sprite || m->defTile!=(uint16_t)(r->parentDef-(role?9U:0U)) ||
                m->subtype!=(role?4U:7U) || (link&entity)!=entity ||
                (link&ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)!=0U ||
                ((link&ESP_MAP_SPRITE_TOPOLOGY_ALIVE)!=0U)!=(m->alive!=0U) ||
                (linked && (!m->alive || p->tileIndex!=(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK))) ||
                read(context,arena,sprite,&f)!=1 || !factsValid(&f,m->alive)) return 0;
            if (kind==ESP_NATIVE_SUBTYPE7_MEMBER_PARENT &&
                !(r->flags&ESP_NATIVE_SUBTYPE7_CONSUMED) &&
                (!m->alive || f.entityGib || f.reserved || !f.dropAvailable)) return 0;
            if (kind==ESP_NATIVE_SUBTYPE7_MEMBER_DORMANT ||
                kind==ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED) {
                EspMapSprite authored;
                if (!EspMapRuntime_getMapSpriteBase(sprite,&authored) ||
                    authored.x>=2048U || authored.y>=2048U ||
                    !m->alive || f.active || !f.inactive || f.reserved || !f.dropAvailable ||
                    f.entityGib!=(kind==ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED) ||
                    link!=aliveEntity || t->linkOrder ||
                    t->visualState!=(uint8_t)((authored.info>>9U)&255U) ||
                    p->tileIndex!=((authored.y>>6U)*32U+(authored.x>>6U)) ||
                    (activation->activeBits[sprite>>3U] &
                     (uint8_t)(1U<<(sprite&7U)))) return 0;
            }
        }
    }
    return 1;
}
