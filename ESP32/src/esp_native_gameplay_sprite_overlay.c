#include <stdint.h>

#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_subtype7_spatial.h"

#define SPRITE_TYPE_ENEMY 1U
#define SPRITE_HIDDEN 0x00010000UL
#define SPRITE_SORT_BIAS 0x01000000UL
#define SPRITE_FIXED_ANIM 0x80000000UL
#define SPRITE_COMBAT_ATTACK_PRIMARY_VISUAL 1U
#define SPRITE_COMBAT_CORPSE_VISUAL 2U
#define SPRITE_COMBAT_DEATH_VISUAL 4U
#define SPRITE_COMBAT_ATTACK_ALTERNATE_VISUAL 5U
#define SPRITE_COMBAT_PAIN_VISUAL 6U

int EspMapRuntime_getMapSprite(uint32_t index,
                                      EspMapSprite* outSprite) {
    const EspNativeGameplayMonsterPositionRecord* monsterPosition;
    uint8_t visual;
    uint8_t type;
    uint8_t subtype;
    uint16_t linkState;
    uint16_t linkOrder;
    uint8_t animation;

    if (!EspMapRuntime_getMapSpriteBase(index, outSprite)) return 0;
    if (outSprite == NULL) return 1;

    /* A transformed crate remains the same immutable BSP sprite spatially, but
     * projects the legacy replacement EntityDef tile for rendering. */
    if (!EspNativeGameplayCrateState_applyMapSprite(index, outSprite)) return 0;

    /* One generic map-local consumed overlay serves every player resource
     * family. The immutable BSP sprite remains untouched; renderer and future
     * callers simply observe the resource as hidden after a committed pickup. */
    if (EspNativeGameplayPlayerResources_isConsumed(index)) {
        outSprite->info |= SPRITE_HIDDEN;
    }

    if (!EspMapSpriteTopology_isReady() ||
        !EspMapSpriteTopology_getVisualState(index, &visual) ||
        !EspMapSpriteTopology_getEntity(index, &type, &subtype,
                                        &linkState, &linkOrder)) {
        return 1;
    }

    (void)subtype;
    (void)linkOrder;

    /* Opcode 34 leaves a visible human corpse but removes its logical link.
     * Its graphic variant is packed into the existing topology word. Compose
     * the mutable visual byte, including SHOW-cleared hidden bit, over the
     * immutable sprite flags; do not promote it to a monster or a pickup. */
    if ((linkState & ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK) != 0U) {
        if (type != ESP_MAP_ENTITY_TYPE_HUMAN ||
            (linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                          ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) != 0U ||
            (visual & 0x8fU) != 2U) return 0;
        outSprite->info = (outSprite->info & 0xfffe0000UL) |
            ((uint32_t)visual << 9U) |
            (16U + (linkState >> ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT)) |
            SPRITE_FIXED_ANIM;
        return 1;
    }

    /*
     * Native MonsterPosition is the mutable logical spatial owner. Only sprites
     * whose first live movement transaction has committed enter this projection;
     * all untouched enemies preserve the exact pre-milestone BSP rendering.
     * Interpolation is deliberately separate, so a published sprite snaps to
     * its committed logical destination for now.
     */
    /* A first-born subtype7 child need not have moved through MonsterMove.
     * Its existing logical position is authoritative even in the outer
     * transaction before catalog consumption, and for a later corpse.
     * The read is restricted to authored children and never admits owners. */
    if (type == SPRITE_TYPE_ENEMY && subtype == 4U &&
        index <= UINT16_MAX && (outSprite->info & SPRITE_HIDDEN) &&
        EspNativeSubtype7Spatial_projectChild((uint16_t)index,
            outSprite->x,outSprite->y,&outSprite->x,&outSprite->y)) {
        /* Coordinates supplied by the existing position owner. */
    }
    else if (type == SPRITE_TYPE_ENEMY &&
        index <= UINT16_MAX &&
        EspNativeGameplayMonsterMovementPublish_isProjected((uint16_t)index)) {
        monsterPosition = EspNativeGameplayMonsterPosition_find((uint16_t)index);
        if (monsterPosition != NULL &&
            monsterPosition->tileIndex ==
                (uint16_t)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)) {
            /*
             * Keep the last committed native position after Entity_died-style
             * unlink. The combat wrapper deliberately clears LINKED/ALIVE but
             * preserves the topology tile bits; requiring LINKED here made a
             * moved corpse fall back to the immutable BSP spawn coordinates.
             */
            outSprite->x = monsterPosition->worldX;
            outSprite->y = monsterPosition->worldY;
        }
    }

    /* Legacy monster rendering uses explicit visual 1 for primary attack,
     * visual 5 for alternate attack, visual 6 for pain, visual 4 for the short
     * death pose and visual 2 for the stable corpse. The native sprite renderer
     * only advances immutable FIXED_ANIM sprites, so promote attack frames only
     * while the dedicated presentation owner has that exact sprite leased;
     * combat pain/death states retain their already-proven fixed-offset contract.
     * Non-gib deaths also receive the legacy corpse sort bias without mutating
     * the immutable BSP. */
    if (type == SPRITE_TYPE_ENEMY) {
        animation = (uint8_t)(visual & 0x0fU);
        if ((((animation == SPRITE_COMBAT_ATTACK_PRIMARY_VISUAL) ||
              (animation == SPRITE_COMBAT_ATTACK_ALTERNATE_VISUAL)) &&
             EspNativeGameplayMonsterAttackVisual_isPoseSprite(index)) ||
            animation == SPRITE_COMBAT_CORPSE_VISUAL ||
            animation == SPRITE_COMBAT_DEATH_VISUAL ||
            animation == SPRITE_COMBAT_PAIN_VISUAL) {
            outSprite->info |= SPRITE_FIXED_ANIM;
        }
        if (animation == SPRITE_COMBAT_CORPSE_VISUAL ||
            animation == SPRITE_COMBAT_DEATH_VISUAL) {
            outSprite->info |= SPRITE_SORT_BIAS;
        }
    }
    return 1;
}
