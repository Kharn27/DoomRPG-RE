#include "esp_native_subtype7_migration.h"
#include "esp_map_runtime.h"
#include <string.h>

int EspNativeSubtype7Migration_prepareHistorical(
    uint16_t version,EspNativeSubtype7History history,
    const EspNativeSubtype7Catalog* canonical,
    const EspNativeGameplayMonsterStateSnapshot* monsters,
    const EspMapSpriteTopologyMonsterSnapshot* topology,
    const EspNativeGameplayMonsterPositionSnapshot* positions,
    const EspNativeGameplayMonsterActivationSnapshot* activation,
    EspNativeSubtype7Catalog* out) {
    EspNativeSubtype7Catalog fresh;
    if (!out || !canonical || version<1U || version>12U ||
        (history!=ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN &&
         history!=ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED) ||
        !EspNativeSubtype7Catalog_buildFromRuntime(&fresh) ||
        memcmp(canonical,&fresh,sizeof fresh)!=0) return 0;
    if (!fresh.count) {
        *out=fresh;
        return 1;
    }
    const EspMapSpriteTopologyView* live=EspMapSpriteTopology_view();
    const uint32_t arena=fresh.arenaFNV;
    if (version<9U || history!=ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED ||
        !live ||
        !EspNativeGameplayMonsterState_snapshotShapeValid(monsters,arena) ||
        !EspMapSpriteTopology_monsterSnapshotShapeValid(topology,arena) ||
        !EspNativeGameplayMonsterPosition_snapshotShapeValid(positions,arena) ||
        !EspNativeGameplayMonsterActivation_snapshotShapeValid(activation,arena) ||
        monsters->count!=positions->count ||
        monsters->count!=live->enemyCount ||
        topology->count<monsters->count) return 0;
    unsigned mi=0,ti=0;
    for (unsigned i=0;i<fresh.count;++i) {
        const EspNativeSubtype7CatalogRecord* pair=&fresh.records[i];
        for (unsigned role=0;role<3U;++role) {
            const uint16_t sprite=(uint16_t)(pair->parentSprite+role);
            const uint16_t def=(uint16_t)(pair->parentDef-(role?9U:0U));
            while (mi<monsters->count && monsters->records[mi].spriteIndex<sprite) ++mi;
            while (ti<topology->count && topology->records[ti].spriteIndex<sprite) ++ti;
            if (mi>=monsters->count || ti>=topology->count ||
                sprite>=ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES) return 0;
            const EspNativeGameplayMonsterRecord* m=&monsters->records[mi];
            const EspNativeGameplayMonsterPositionRecord* p=&positions->records[mi];
            const EspMapSpriteTopologyMonsterRecord* t=&topology->records[ti];
            const uint16_t aliveEntity=ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
                ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT | ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
            if (m->spriteIndex!=sprite || p->spriteIndex!=sprite ||
                t->spriteIndex!=sprite || m->defTile!=def ||
                m->subtype!=(role?4U:7U) || m->alive!=1U ||
                (t->linkState&aliveEntity)!=aliveEntity ||
                (t->linkState&ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)!=0U ||
                ((t->linkState&ESP_MAP_SPRITE_TOPOLOGY_LINKED)!=0U &&
                 (t->linkState&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=p->tileIndex))
                return 0;
            if (role) {
                EspMapSprite authored;
                if (!EspMapRuntime_getMapSpriteBase(sprite,&authored) ||
                    authored.x>=2048U || authored.y>=2048U ||
                    t->linkState!=aliveEntity || t->linkOrder!=0U ||
                    t->visualState!=(uint8_t)((authored.info>>9U)&255U) ||
                    p->tileIndex!=((authored.y>>6U)*32U+(authored.x>>6U)) ||
                    (activation->activeBits[sprite>>3U] &
                     (uint8_t)(1U<<(sprite&7U)))) return 0;
            }
        }
    }
    *out=fresh;
    return 1;
}
