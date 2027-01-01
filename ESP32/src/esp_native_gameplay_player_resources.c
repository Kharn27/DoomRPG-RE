#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_root_state.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "Render.h"

#include <esp_heap_caps.h>
#include <esp_timer.h>

#include "doomrpg_log.h"
#include "esp_audio_entrance_music.h"
#include "esp_audio_pickup_cue.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_audio_intent.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_combat_math.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_hazard_touch.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_interaction_inventory.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_pickup_miniature.h"
#include "esp_native_gameplay_pickup_redraw.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_transition_presentation.h"
#include "esp_native_resident_gameplay.h"
#include "esp_player_view_state.h"

#define RESOURCE_TYPE_WORLD_ITEM 3U
#define RESOURCE_TYPE_INVENTORY 4U
#define RESOURCE_TYPE_WEAPON 5U
#define RESOURCE_TYPE_AMMO 6U
#define RESOURCE_TYPE_AMMO_ALT 16U

#define RESOURCE_WORLD_HEALTH 20U
#define RESOURCE_WORLD_ARMOR 21U
#define RESOURCE_WORLD_CREDITS_1 22U
#define RESOURCE_WORLD_CREDITS_5 23U
#define RESOURCE_WORLD_KEY 24U
#define RESOURCE_INVENTORY_BASE 25U

#define RESOURCE_DEF_MASK 511U
#define RESOURCE_DEF_TILE_FLAG 0x00040000UL
#define RESOURCE_DEF_TILE_BASE 305U
#define RESOURCE_MAX_TOUCHES_PER_TILE 16U
#define RESOURCE_PICKUP_MESSAGE_MAX ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_QUEUE_MAX
#define RESOURCE_PICKUP_MESSAGE_BYTES ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_TEXT_BYTES

#define RESOURCE_ACTION_NONE 0U
#define RESOURCE_ACTION_HEALTH 1U
#define RESOURCE_ACTION_ARMOR 2U
#define RESOURCE_ACTION_CREDITS 3U
#define RESOURCE_ACTION_KEY 4U
#define RESOURCE_ACTION_INVENTORY 5U
#define RESOURCE_ACTION_AMMO 6U
#define RESOURCE_ACTION_WEAPON 7U

typedef struct ResourceCandidate_s {
    int32_t parm;
    uint32_t linkOrder;
    uint16_t spriteIndex;
    uint16_t defTile;
    uint8_t type;
    uint8_t subtype;
    uint8_t dynamicDrop;
    uint8_t dropSlot;
} ResourceCandidate;

typedef struct ResourceApplied_s {
    uint32_t beforeValue;
    uint32_t afterValue;
    uint16_t spriteIndex;
    uint16_t defTile;
    uint8_t type;
    uint8_t subtype;
    uint8_t action;
    uint8_t slot;
    uint8_t dynamicDrop;
    uint8_t dropSlot;
    uint8_t reserved[2];
} ResourceApplied;

typedef struct ResourceOwner_s {
    EspNativeGameplayPlayerResourcesView view;
    uint8_t* consumedBits;
    uint32_t consumedCapacity;
    EspPlayerViewState pendingBefore;
    EspPlayerViewState pendingAfter;
    uint8_t corpusLogged;
    EspPickupRedraw redraw;
} ResourceOwner;

static ResourceOwner resources;
static EspNativeGameplayHudState hudOverlay;

int EspMapRuntime_getMapSpriteBase(uint32_t index,
                                      EspMapSprite* outSprite);
/* Public resource facades use raw Base declarations from owner headers. */

/* Historical bring-up owner is now dormant, but reset it defensively so a
 * branch/session transition can never retain stale compatibility state. */
void EspNativeGameplayPickup_reset(void);

static uint16_t tileForView(const EspPlayerViewState* view) {
    uint32_t x;
    uint32_t y;
    if (view == NULL || view->viewX < 0 || view->viewY < 0) return UINT16_MAX;
    x = (uint32_t)view->viewX >> 6;
    y = (uint32_t)view->viewY >> 6;
    if (x >= 32U || y >= 32U) return UINT16_MAX;
    return (uint16_t)(y * 32U + x);
}

static int isResourceType(uint8_t type) {
    return type == RESOURCE_TYPE_WORLD_ITEM ||
           type == RESOURCE_TYPE_INVENTORY ||
           type == RESOURCE_TYPE_WEAPON ||
           type == RESOURCE_TYPE_AMMO ||
           type == RESOURCE_TYPE_AMMO_ALT;
}

static int consumed(uint32_t spriteIndex) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    return resources.view.active == 1U && runtime != NULL &&
           resources.view.sourceArenaFNV1a == runtime->arenaFNV1a &&
           resources.consumedBits != NULL &&
           spriteIndex < resources.view.spriteCount &&
           ((resources.consumedBits[spriteIndex >> 3] >>
             (spriteIndex & 7U)) & 1U) != 0U;
}

static void setConsumed(uint32_t spriteIndex, int value) {
    uint8_t mask;
    int was;
    if (resources.consumedBits == NULL ||
        spriteIndex >= resources.view.spriteCount) return;
    mask = (uint8_t)(1U << (spriteIndex & 7U));
    was = (resources.consumedBits[spriteIndex >> 3] & mask) != 0U;
    if (value) {
        resources.consumedBits[spriteIndex >> 3] |= mask;
        if (!was) ++resources.view.consumedCount;
    }
    else {
        resources.consumedBits[spriteIndex >> 3] &= (uint8_t)~mask;
        if (was && resources.view.consumedCount != 0U) {
            --resources.view.consumedCount;
        }
    }
}

int EspNativeGameplayPlayerResources_isConsumed(uint32_t spriteIndex) {
    return consumed(spriteIndex);
}

static void clearPending(void) {
    resources.view.pendingMove = 0U;
    memset(&resources.pendingBefore, 0, sizeof(resources.pendingBefore));
    memset(&resources.pendingAfter, 0, sizeof(resources.pendingAfter));
}

void EspNativeGameplayPlayerResources_reset(void) {
    if (resources.consumedBits != NULL) heap_caps_free(resources.consumedBits);
    memset(&resources, 0, sizeof(resources));
    memset(&hudOverlay, 0, sizeof(hudOverlay));
}

static int ensureOwner(uint8_t targetMapId) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t bytes;
    uint8_t* next;

    if (runtime == NULL || runtime->arenaFNV1a == 0U ||
        runtime->mapSpriteCount == 0U || runtime->mapSpriteCount > UINT16_MAX ||
        targetMapId == 0U || !EspEntityDefTypeCatalog_isReady() ||
        !EspNativeGameplayPlayerState_ensure()) {
        return 0;
    }
    bytes = (runtime->mapSpriteCount + 7U) >> 3;

    if (resources.view.active == 0U ||
        resources.view.sourceArenaFNV1a != runtime->arenaFNV1a ||
        resources.view.targetMapId != targetMapId ||
        resources.view.spriteCount != runtime->mapSpriteCount) {
        if (resources.consumedCapacity < bytes) {
            next = (uint8_t*)heap_caps_realloc(resources.consumedBits,
                                               bytes,
                                               MALLOC_CAP_8BIT);
            if (next == NULL) return 0;
            resources.consumedBits = next;
            resources.consumedCapacity = bytes;
        }
        memset(resources.consumedBits, 0, bytes);
        resources.view.sourceArenaFNV1a = runtime->arenaFNV1a;
        resources.view.spriteCount = runtime->mapSpriteCount;
        resources.view.consumedBytes = bytes;
        resources.view.consumedCount = 0U;
        resources.view.playerFNV1a =
            EspNativeGameplayPlayerState_fingerprint();
        resources.view.targetMapId = targetMapId;
        resources.view.pendingMove = 0U;
        resources.view.active = 1U;
        resources.view.fatal = 0U;
        resources.corpusLogged = 0U;
        memset(&resources.redraw, 0, sizeof(resources.redraw));
        memset(&resources.pendingBefore, 0, sizeof(resources.pendingBefore));
        memset(&resources.pendingAfter, 0, sizeof(resources.pendingAfter));
        printf("[PLAYERRES] READY map=%u arena=%08x sprites=%u consumedBytes=%u playerBytes=%u playerFNV=%08x entityDefCache=%uB families=3/4/5/6/16\n",
               (unsigned int)targetMapId,
               (unsigned int)runtime->arenaFNV1a,
               (unsigned int)runtime->mapSpriteCount,
               (unsigned int)bytes,
               (unsigned int)sizeof(EspNativeGameplayPlayerState),
               (unsigned int)resources.view.playerFNV1a,
               (unsigned int)(ESP_ENTITY_DEF_TYPE_CATALOG_MAX_DEFINITIONS * 8U));
    }
    return 1;
}

const EspNativeGameplayPlayerResourcesView*
EspNativeGameplayPlayerResources_view(void) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (view == NULL || view->active != 1U || !ensureOwner(view->targetMapId)) {
        return NULL;
    }
    resources.view.playerFNV1a = EspNativeGameplayPlayerState_fingerprint();
    return &resources.view;
}

int EspNativeGameplayPlayerResources_pickupCount(uint8_t mapId, uint32_t* out) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* view = EspPlayerView_view();
    if (out == NULL) return 0;
    *out = 0U;
    if (runtime == NULL || view == NULL || view->targetMapId != mapId ||
        view->active != 1U) return 0;
    if (!resources.view.active) return 1;
    if (resources.view.targetMapId != mapId ||
        resources.view.sourceArenaFNV1a != runtime->arenaFNV1a ||
        resources.view.spriteCount != runtime->mapSpriteCount ||
        resources.view.pendingMove || resources.view.fatal ||
        resources.consumedBits == NULL) return 0;
    *out = resources.view.consumedCount;
    return 1;
}

static uint32_t countConsumedBits(const uint8_t* bits, uint32_t bytes) {
    uint32_t count = 0U;
    uint32_t i;
    uint8_t value;
    if (bits == NULL) return 0U;
    for (i = 0U; i < bytes; ++i) {
        value = bits[i];
        while (value != 0U) {
            count += (uint32_t)(value & 1U);
            value >>= 1U;
        }
    }
    return count;
}

int EspNativeGameplayPlayerResources_moveFrameQuiet(void) {
    return resources.view.pendingMove == 0U && resources.view.fatal == 0U;
}

int EspNativeGameplayPlayerResources_matchesPendingMove(
    const EspPlayerViewState* before,
    const EspPlayerViewState* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint) {
    const EspPlayerViewState* live = EspPlayerView_view();
    const EspMapRuntimeView* runtime = EspMapRuntime_view();

    if (!before || !after || !checkpoint || !live || !runtime ||
        resources.view.active != 1U || resources.view.fatal != 0U ||
        resources.view.pendingMove != 1U || !resources.consumedBits ||
        !resources.view.sourceArenaFNV1a ||
        resources.view.sourceArenaFNV1a != runtime->arenaFNV1a ||
        checkpoint->sourceArenaFNV1a != runtime->arenaFNV1a ||
        checkpoint->targetMapId != resources.view.targetMapId ||
        before->targetMapId != checkpoint->targetMapId ||
        after->targetMapId != checkpoint->targetMapId ||
        checkpoint->spriteCount != runtime->mapSpriteCount ||
        checkpoint->spriteCount != resources.view.spriteCount ||
        !checkpoint->consumedBytes ||
        checkpoint->consumedBytes > sizeof(checkpoint->consumedBits) ||
        checkpoint->consumedBytes != resources.view.consumedBytes ||
        checkpoint->consumedCount != resources.view.consumedCount ||
        memcmp(before, after, sizeof(*before)) == 0 ||
        memcmp(before, &resources.pendingBefore, sizeof(*before)) ||
        memcmp(after, &resources.pendingAfter, sizeof(*after)) ||
        memcmp(after, live, sizeof(*after))) return 0;

    return memcmp(checkpoint->consumedBits, resources.consumedBits,
                  checkpoint->consumedBytes) == 0 &&
           countConsumedBits(resources.consumedBits, checkpoint->consumedBytes) ==
               checkpoint->consumedCount;
}

int EspNativeGameplayPlayerResources_snapshot(
    EspNativeGameplayPlayerResourcesSnapshot* outSnapshot) {
    const EspPlayerViewState* playerView = EspPlayerView_view();
    uint32_t bytes;

    if (outSnapshot == NULL || playerView == NULL ||
        playerView->active != 1U || playerView->spawnApplied != 1U ||
        !ensureOwner(playerView->targetMapId) ||
        resources.view.active != 1U || resources.view.fatal != 0U ||
        resources.view.pendingMove != 0U || resources.consumedBits == NULL ||
        resources.view.sourceArenaFNV1a == 0U ||
        resources.view.spriteCount == 0U) {
        return 0;
    }

    bytes = resources.view.consumedBytes;
    if (bytes == 0U ||
        bytes > ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES ||
        resources.view.spriteCount >
            ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES * 8U) {
        return 0;
    }

    memset(outSnapshot, 0, sizeof(*outSnapshot));
    outSnapshot->sourceArenaFNV1a = resources.view.sourceArenaFNV1a;
    outSnapshot->spriteCount = resources.view.spriteCount;
    outSnapshot->consumedCount = resources.view.consumedCount;
    outSnapshot->consumedBytes = (uint16_t)bytes;
    outSnapshot->targetMapId = resources.view.targetMapId;
    memcpy(outSnapshot->consumedBits, resources.consumedBits, bytes);
    return countConsumedBits(outSnapshot->consumedBits, bytes) ==
           outSnapshot->consumedCount;
}

int EspNativeGameplayPlayerResources_restore(
    const EspNativeGameplayPlayerResourcesSnapshot* snapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* playerView = EspPlayerView_view();
    uint32_t expectedBytes;
    uint32_t validTailBits;
    uint8_t validTailMask;
    uint32_t counted;

    if (snapshot == NULL || runtime == NULL || playerView == NULL ||
        playerView->active != 1U || playerView->spawnApplied != 1U ||
        snapshot->reserved0 != 0U || snapshot->targetMapId == 0U ||
        snapshot->targetMapId != playerView->targetMapId ||
        snapshot->sourceArenaFNV1a == 0U ||
        snapshot->sourceArenaFNV1a != runtime->arenaFNV1a ||
        snapshot->spriteCount == 0U ||
        snapshot->spriteCount != runtime->mapSpriteCount ||
        snapshot->spriteCount >
            ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES * 8U) {
        return 0;
    }

    expectedBytes = (snapshot->spriteCount + 7U) >> 3;
    if (expectedBytes == 0U ||
        expectedBytes > ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES ||
        snapshot->consumedBytes != expectedBytes ||
        snapshot->consumedCount > snapshot->spriteCount) {
        return 0;
    }

    validTailBits = snapshot->spriteCount & 7U;
    if (validTailBits != 0U) {
        validTailMask = (uint8_t)((1U << validTailBits) - 1U);
        if ((snapshot->consumedBits[expectedBytes - 1U] &
             (uint8_t)~validTailMask) != 0U) {
            return 0;
        }
    }
    counted = countConsumedBits(snapshot->consumedBits, expectedBytes);
    if (counted != snapshot->consumedCount) return 0;

    if (!ensureOwner(snapshot->targetMapId) ||
        resources.view.active != 1U || resources.view.pendingMove != 0U ||
        resources.view.sourceArenaFNV1a != snapshot->sourceArenaFNV1a ||
        resources.view.spriteCount != snapshot->spriteCount ||
        resources.view.consumedBytes != expectedBytes ||
        resources.consumedBits == NULL) {
        return 0;
    }

    memset(resources.consumedBits, 0, expectedBytes);
    memcpy(resources.consumedBits, snapshot->consumedBits, expectedBytes);
    resources.view.consumedCount = counted;
    resources.view.playerFNV1a = EspNativeGameplayPlayerState_fingerprint();
    resources.view.fatal = 0U;
    resources.corpusLogged = 0U;
    printf("[PLAYERRES] RESTORE map=%u arena=%08x sprites=%u consumed=%u bytes=%u mutation=consumed-overlay-only allocation=owner-bounded\n",
           (unsigned int)resources.view.targetMapId,
           (unsigned int)resources.view.sourceArenaFNV1a,
           (unsigned int)resources.view.spriteCount,
           (unsigned int)resources.view.consumedCount,
           (unsigned int)resources.view.consumedBytes);
    return 1;
}

static int rawDefTile(uint32_t spriteIndex, uint16_t* outDefTile) {
    EspMapSprite sprite;
    uint32_t lookup;
    if (outDefTile == NULL) return 0;
    if (EspNativeGameplayCrateState_effectiveDefTile(spriteIndex, outDefTile)) {
        return 1;
    }
    if (!EspMapRuntime_getMapSpriteBase(spriteIndex, &sprite)) return 0;
    lookup = sprite.info & RESOURCE_DEF_MASK;
    if ((sprite.info & RESOURCE_DEF_TILE_FLAG) != 0U) {
        lookup += RESOURCE_DEF_TILE_BASE;
    }
    if (lookup >= ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT) return 0;
    *outDefTile = (uint16_t)lookup;
    return 1;
}

static int collectCandidates(uint16_t tile,
                             ResourceCandidate out[RESOURCE_MAX_TOUCHES_PER_TILE],
                             uint8_t* outCount) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint32_t i;
    uint8_t count = 0U;

    if (outCount != NULL) *outCount = 0U;
    if (topology == NULL || out == NULL || outCount == NULL) return 0;

    for (i = 0U; i < topology->spriteCount; ++i) {
        uint8_t type;
        uint8_t subtype;
        uint8_t metaType;
        uint8_t metaSubtype;
        uint16_t linkState;
        uint16_t linkOrder;
        uint16_t defTile;
        int32_t parm;
        uint8_t pos;

        if (consumed(i) ||
            !EspMapSpriteTopology_getEntity(i, &type, &subtype,
                                            &linkState, &linkOrder) ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_EXISTS) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tile ||
            !isResourceType(type)) {
            continue;
        }
        if (count >= RESOURCE_MAX_TOUCHES_PER_TILE) {
            printf("[PLAYERRES] DEFER tile=%u reason=touch-overflow max=%u mutation=no\n",
                   (unsigned int)tile,
                   (unsigned int)RESOURCE_MAX_TOUCHES_PER_TILE);
            return 0;
        }
        if (!rawDefTile(i, &defTile) ||
            !EspEntityDefTypeCatalog_getMetadata(defTile,
                                                 &metaType,
                                                 &metaSubtype,
                                                 &parm) ||
            metaType != type || metaSubtype != subtype) {
            printf("[PLAYERRES] DEFER tile=%u sprite=%u type=%u subtype=%u reason=entitydef-metadata mutation=no\n",
                   (unsigned int)tile,
                   (unsigned int)i,
                   (unsigned int)type,
                   (unsigned int)subtype);
            return 0;
        }

        pos = count;
        while (pos > 0U && linkOrder > out[pos - 1U].linkOrder) {
            out[pos] = out[pos - 1U];
            --pos;
        }
        out[pos].parm = parm;
        out[pos].spriteIndex = (uint16_t)i;
        out[pos].defTile = defTile;
        out[pos].linkOrder = (uint32_t)linkOrder;
        out[pos].type = type;
        out[pos].subtype = subtype;
        out[pos].dynamicDrop = 0U;
        out[pos].dropSlot = ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NO_SLOT;
        ++count;
    }

    {
        const EspNativeGameplayMonsterDropView* dropView =
            EspNativeGameplayMonsterDrop_view();
        if (dropView != NULL && dropView->active != 0U) {
            for (i = 0U; i < ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS; ++i) {
                const EspNativeGameplayMonsterDropRecord* drop =
                    &dropView->records[i];
                uint8_t metaType;
                uint8_t metaSubtype;
                int32_t parm;
                uint8_t pos;
                uint32_t order;
                if (drop->active == 0U || drop->taken != 0U ||
                    drop->tileIndex != tile || !isResourceType(drop->type)) {
                    continue;
                }
                if (count >= RESOURCE_MAX_TOUCHES_PER_TILE) {
                    printf("[PLAYERRES] DEFER tile=%u reason=touch-overflow-with-drops max=%u mutation=no\n",
                           (unsigned int)tile,
                           (unsigned int)RESOURCE_MAX_TOUCHES_PER_TILE);
                    return 0;
                }
                if (!EspEntityDefTypeCatalog_getMetadata(drop->defTile,
                                                         &metaType,
                                                         &metaSubtype,
                                                         &parm) ||
                    metaType != drop->type || metaSubtype != drop->subtype) {
                    printf("[PLAYERRES] DEFER tile=%u dropSlot=%u type=%u subtype=%u reason=drop-entitydef-metadata mutation=no\n",
                           (unsigned int)tile,
                           (unsigned int)i,
                           (unsigned int)drop->type,
                           (unsigned int)drop->subtype);
                    return 0;
                }

                /* Legacy Game_linkEntity() adds drops after map entities, so a
                 * dynamic drop wins same-tile pickup ordering. */
                order = 0x80000000UL | (drop->spawnOrder & 0x7fffffffUL);
                pos = count;
                while (pos > 0U && order > out[pos - 1U].linkOrder) {
                    out[pos] = out[pos - 1U];
                    --pos;
                }
                out[pos].parm = parm;
                out[pos].linkOrder = order;
                out[pos].spriteIndex = UINT16_MAX;
                out[pos].defTile = drop->defTile;
                out[pos].type = drop->type;
                out[pos].subtype = drop->subtype;
                out[pos].dynamicDrop = 1U;
                out[pos].dropSlot = (uint8_t)i;
                ++count;
            }
        }
    }

    *outCount = count;
    return 1;
}

static int byteParm(int32_t parm, uint8_t* outValue) {
    if (outValue == NULL || parm < 0 || parm > 255) return 0;
    *outValue = (uint8_t)parm;
    return 1;
}

static int applyCandidate(const ResourceCandidate* candidate,
                          ResourceApplied* applied) {
    const EspNativeGameplayPlayerState* player;
    const EspNativeGameplayWeaponSpec* weapon;
    uint32_t before;
    uint32_t after;
    uint32_t mask;
    uint16_t weaponsBefore;
    uint8_t value;
    uint8_t added = 0U;
    uint8_t slot;
    int take = 0;

    if (candidate == NULL || applied == NULL ||
        !EspNativeGameplayPlayerState_ensure()) return -1;
    memset(applied, 0, sizeof(*applied));
    applied->spriteIndex = candidate->spriteIndex;
    applied->defTile = candidate->defTile;
    applied->type = candidate->type;
    applied->subtype = candidate->subtype;
    applied->slot = 0xffU;
    applied->dynamicDrop = candidate->dynamicDrop;
    applied->dropSlot = candidate->dropSlot;
    player = EspNativeGameplayPlayerState_view();
    if (player == NULL) return -1;

    switch (candidate->type) {
    case RESOURCE_TYPE_WORLD_ITEM:
        switch (candidate->subtype) {
        case RESOURCE_WORLD_HEALTH:
            if (!byteParm(candidate->parm, &value)) return -1;
            applied->action = RESOURCE_ACTION_HEALTH;
            before = player->param1 & 0xffU;
            if (!EspNativeGameplayPlayerState_addHealth(value, &added)) break;
            after = EspNativeGameplayPlayerState_health();
            applied->beforeValue = before;
            applied->afterValue = after;
            take = 1;
            break;
        case RESOURCE_WORLD_ARMOR:
            if (!byteParm(candidate->parm, &value)) return -1;
            applied->action = RESOURCE_ACTION_ARMOR;
            before = (player->param1 >> 16) & 0xffU;
            if (!EspNativeGameplayPlayerState_addArmor(value, &added)) break;
            after = EspNativeGameplayPlayerState_armor();
            applied->beforeValue = before;
            applied->afterValue = after;
            take = 1;
            break;
        case RESOURCE_WORLD_CREDITS_1:
        case RESOURCE_WORLD_CREDITS_5:
            if (candidate->parm < 0) return -1;
            applied->action = RESOURCE_ACTION_CREDITS;
            before = player->credits;
            if (!EspNativeGameplayPlayerState_addCredits(
                    (uint32_t)candidate->parm)) return -1;
            player = EspNativeGameplayPlayerState_view();
            if (player == NULL) return -1;
            applied->beforeValue = before;
            applied->afterValue = player->credits;
            take = 1;
            break;
        case RESOURCE_WORLD_KEY:
            if (candidate->parm < 0 || candidate->parm >= 32) return -1;
            applied->action = RESOURCE_ACTION_KEY;
            mask = 1UL << (uint32_t)candidate->parm;
            before = player->keys;
            if (!EspNativeGameplayPlayerState_addKeys(mask)) return -1;
            player = EspNativeGameplayPlayerState_view();
            if (player == NULL) return -1;
            applied->beforeValue = before;
            applied->afterValue = player->keys;
            take = 1;
            break;
        default:
            /* Entity_touched() has no default mutation for type 3, but still
             * plays the pickup feedback and removes the entity. Preserve that
             * data-driven remove behavior rather than inventing a subtype gate. */
            applied->action = RESOURCE_ACTION_NONE;
            take = 1;
            break;
        }
        break;

    case RESOURCE_TYPE_INVENTORY:
        if (candidate->subtype < RESOURCE_INVENTORY_BASE ||
            candidate->subtype >= RESOURCE_INVENTORY_BASE +
                                  ESP_NATIVE_GAMEPLAY_PLAYER_INVENTORY_SLOTS) {
            return -1;
        }
        slot = (uint8_t)(candidate->subtype - RESOURCE_INVENTORY_BASE);
        applied->action = RESOURCE_ACTION_INVENTORY;
        applied->slot = slot;
        before = player->inventory[slot];
        if (!EspNativeGameplayPlayerState_addInventory(slot, 1U, &added)) break;
        player = EspNativeGameplayPlayerState_view();
        if (player == NULL) return -1;
        applied->beforeValue = before;
        applied->afterValue = player->inventory[slot];
        take = 1;
        break;

    case RESOURCE_TYPE_AMMO:
    case RESOURCE_TYPE_AMMO_ALT:
        if (candidate->subtype >= ESP_NATIVE_GAMEPLAY_PLAYER_AMMO_TYPES ||
            !byteParm(candidate->parm, &value)) return -1;
        applied->action = RESOURCE_ACTION_AMMO;
        applied->slot = candidate->subtype;
        before = player->ammo[candidate->subtype];
        if (!EspNativeGameplayPlayerState_addAmmo(candidate->subtype,
                                                  value, &added)) break;
        player = EspNativeGameplayPlayerState_view();
        if (player == NULL) return -1;
        applied->beforeValue = before;
        applied->afterValue = player->ammo[candidate->subtype];
        take = 1;
        break;

    case RESOURCE_TYPE_WEAPON:
        if (candidate->subtype >= ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT ||
            !byteParm(candidate->parm, &value)) return -1;
        applied->action = RESOURCE_ACTION_WEAPON;
        applied->slot = candidate->subtype;
        weaponsBefore = player->weapons;
        applied->beforeValue =
            ((uint32_t)player->weapon << 16) | weaponsBefore;
        if ((weaponsBefore & (uint16_t)(1U << candidate->subtype)) == 0U) {
            if (!EspNativeGameplayPlayerState_adoptWeapon(candidate->subtype)) {
                return -1;
            }
        }
        weapon = EspNativeGameplayCombatMath_weapon(candidate->subtype);
        if (weapon != NULL && weapon->ammoUsage != 0U) {
            (void)EspNativeGameplayPlayerState_addAmmo(weapon->ammoType,
                                                       value, &added);
        }
        player = EspNativeGameplayPlayerState_view();
        if (player == NULL) return -1;
        applied->afterValue =
            ((uint32_t)player->weapon << 16) | player->weapons;
        /* Weapon entities are always removed by legacy Entity_touched(), even
         * when duplicate-weapon bonus ammo is already at maximum. */
        take = 1;
        break;

    default:
        return -1;
    }

    return take;
}

static int markCandidateTaken(const ResourceCandidate* candidate) {
    if (candidate == NULL) return 0;
    if (candidate->dynamicDrop != 0U) {
        return candidate->dropSlot < ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS &&
               EspNativeGameplayMonsterDrop_setTaken(candidate->dropSlot, 1);
    }
    if (candidate->spriteIndex == UINT16_MAX) return 0;
    setConsumed(candidate->spriteIndex, 1);
    return 1;
}

static int rollbackAppliedWorld(ResourceApplied* applied, uint8_t count) {
    int ok = 1;
    while (count > 0U) {
        --count;
        if (applied[count].dynamicDrop != 0U) {
            if (!EspNativeGameplayMonsterDrop_setTaken(
                    applied[count].dropSlot, 0)) {
                ok = 0;
            }
        }
        else {
            setConsumed(applied[count].spriteIndex, 0);
        }
    }
    return ok;
}


#if !defined(ARDUINO) || (defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER)
/* Real applyCandidate/markCandidateTaken/rollbackAppliedWorld fixture.
 * Called only by the diagnostic runner or host, on the gameplay core. The synthetic bitset
 * is two stack bytes; no allocation, IO, gameplay RNG or presentation. */
int EspNativeGameplayPlayerResources_probeMissionStats(void) {
    static const struct {
        uint8_t type, subtype, parm, take;
    } cases[] = {
        {3,20,10,1}, {3,20,10,0}, /* HP fills, then refuses */
        {3,21,10,1}, {3,21,10,0}, /* armor fills, then refuses */
        {6,0,10,1},  {6,0,10,0},  /* ammo saturates, then refuses */
        {16,1,7,1},               /* alternate ammo family */
        {4,25,1,1},  {4,25,1,0},  /* inventory fills, then refuses */
        {5,0,0,1},                /* duplicate axe, no resource delta */
        {3,24,3,1},               /* already-owned key */
        {3,23,5,1},               /* 5 credits is ONE pickup */
    };
    ResourceOwner savedOwner;
    EspNativeGameplayPlayerState savedPlayer, fixture, batchBefore, check;
    ResourceApplied applied[2];
    ResourceCandidate candidate;
    uint8_t bits[2] = {0,0};
    unsigned i, accepted = 0U;
    int ok = 0, restored;
    if (!EspNativeGameplayPlayerState_snapshot(&savedPlayer)) {
        printf("[MISSIONSTATS] FINAL FAIL scope=resource-pickup reason=player\n");
        return 0;
    }
    memcpy(&savedOwner, &resources, sizeof savedOwner);
    fixture = savedPlayer;
    fixture.param1 = 0x0f05140aU; /* armor 5/15, HP 10/20 */
    fixture.ammo[0] = 95U; fixture.ammo[1] = 0U;
    fixture.inventory[0] = 98U;
    fixture.credits = 10U; fixture.keys = 1U << 3U;
    fixture.weapon = 0U; fixture.weapons = 1U;
    fixture.disabledWeapons = 0U;
    memset(&resources, 0, sizeof resources);
    resources.consumedBits = bits;
    resources.view.spriteCount = 16U;
    if (!EspNativeGameplayPlayerState_restore(&fixture)) goto done;
    printf("[MISSIONSTATS] BEGIN scope=resource-pickup isolated=1\n");
    for (i = 0U; i < sizeof cases / sizeof cases[0]; ++i) {
        int take;
        if (i == 10U && !EspNativeGameplayPlayerState_snapshot(&batchBefore))
            goto done;
        memset(&candidate, 0, sizeof candidate);
        candidate.spriteIndex = (uint16_t)i;
        candidate.type = cases[i].type;
        candidate.subtype = cases[i].subtype;
        candidate.parm = cases[i].parm;
        take = applyCandidate(&candidate, &applied[i == 11U ? 1U : 0U]);
        if (take != cases[i].take) goto done;
        if (take) {
            if (!markCandidateTaken(&candidate)) goto done;
            ++accepted;
        }
    }
    if (!EspNativeGameplayPlayerState_snapshot(&check) ||
        accepted != 8U || resources.view.consumedCount != 8U ||
        bits[0] != 0xd5U || bits[1] != 0x0eU ||
        check.param1 != 0x0f0f1414U || check.ammo[0] != 99U ||
        check.ammo[1] != 7U || check.inventory[0] != 99U ||
        check.credits != 15U || check.keys != (1U << 3U) ||
        check.weapons != 1U || check.weapon != 0U) goto done;
    printf("[MISSIONSTATS] TEST PASS scope=resource-pickup accepted=8 refused=4 duplicateWeapon=1 duplicateKey=1 creditUnits=5 creditObjects=1\n");
    if (!rollbackAppliedWorld(applied, 2U) ||
        !EspNativeGameplayPlayerState_restore(&batchBefore) ||
        !EspNativeGameplayPlayerState_snapshot(&check) ||
        memcmp(&check, &batchBefore, sizeof check) != 0 ||
        resources.view.consumedCount != 6U ||
        bits[0] != 0xd5U || bits[1] != 0x02U) goto done;
    printf("[MISSIONSTATS] TEST PASS scope=resource-pickup multi=2 rollback=exact count=6\n");
    ok = 1;
done:
    memcpy(&resources, &savedOwner, sizeof resources);
    restored = EspNativeGameplayPlayerState_restore(&savedPlayer) &&
        EspNativeGameplayPlayerState_snapshot(&check) &&
        memcmp(&check, &savedPlayer, sizeof check) == 0 &&
        memcmp(&resources, &savedOwner, sizeof resources) == 0;
    printf("[MISSIONSTATS] FINAL %s scope=resource-pickup fixtureRestored=%u saveIO=0 rng=untouched\n",
           ok && restored ? "PASS" : "FAIL", (unsigned)restored);
    return ok && restored;
}
#endif

static const char* firstWeaponDialogText(uint8_t subtype) {
    /* Exact legacy Entity_touched() first-acquisition help family. */
    switch (subtype) {
    case 0U:
        return "You got the Axe!|Zombies beware...";
    case 1U:
        return "You got the Fire|Extinguisher! It|uses halon can-|isters to put out|fires.";
    case 3U:
        return "You got the|Shotgun!";
    case 4U:
        return "You got the|Chaingun! Precise|and deadly, but|it's an ammo hog.";
    case 5U:
        return "You got the Super|Shotgun! Fierce!";
    case 6U:
        return "You got the|Plasma Gun!";
    case 7U:
        return "You got the|Rocket Launcher!|w00t!";
    case 8U:
        return "You got the BFG!|We could tell you|what BFG stands|for, but this is|a family game.";
    default:
        return NULL;
    }
}

static const char* actionName(uint8_t action) {
    switch (action) {
    case RESOURCE_ACTION_HEALTH: return "health";
    case RESOURCE_ACTION_ARMOR: return "armor";
    case RESOURCE_ACTION_CREDITS: return "credits";
    case RESOURCE_ACTION_KEY: return "key";
    case RESOURCE_ACTION_INVENTORY: return "inventory";
    case RESOURCE_ACTION_AMMO: return "ammo";
    case RESOURCE_ACTION_WEAPON: return "weapon";
    default: return "world-item";
    }
}

static int rerender(DoomRPG_t* doomRpg,
                    const EspPlayerViewState* view,
                    const char* reason) {
    EspNativeGameplayFrameStats frame;
    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL || view == NULL ||
        view->viewAngle < 0 || view->viewAngle > 255) return 0;

    if (EspNativeResidentGameplay_isAutomapActive()) {
        if (!EspNativeResidentGameplay_redrawAutomap(
                EspNativeRootOwners_live()->render, reason)) {
            printf("[PLAYERRES] AUTOMAP-RENDER-FAILED reason=%s angle=%d\n",
                   reason != NULL ? reason : "pickup",
                   (int)view->viewAngle);
            return 0;
        }
        printf("[PLAYERRES] AUTOMAP-FRAME reason=%s angle=%d presented=1 ownership=retained\n",
               reason != NULL ? reason : "pickup",
               (int)view->viewAngle);
        return 1;
    }

    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,
                                           (uint8_t)view->viewAngle,
                                           &frame)) {
        printf("[PLAYERRES] RENDER-FAILED reason=%s angle=%d\n",
               reason != NULL ? reason : "pickup",
               (int)view->viewAngle);
        return 0;
    }
    printf("[PLAYERRES] FRAME reason=%s frame=%08x totalUs=%u presented=%u\n",
           reason != NULL ? reason : "pickup",
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.totalMicros,
           (unsigned int)frame.finalPresented);
    return frame.active == 1U && frame.finalPresented == 1U;
}

static int processCommittedMove(struct DoomRPG_s* doomRpgBase,
                                const EspPlayerViewState* beforeView,
                                const EspPlayerViewState* afterView) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    ResourceCandidate candidates[RESOURCE_MAX_TOUCHES_PER_TILE];
    ResourceApplied applied[RESOURCE_MAX_TOUCHES_PER_TILE];
    EspNativeGameplayPlayerState playerBefore;
    uint16_t beforeTile;
    uint16_t afterTile;
    uint8_t candidateCount = 0U;
    uint8_t appliedCount = 0U;
    uint8_t i;
    uint32_t playerFNVBefore;
    uint32_t playerFNVAfter;
    char pickupName[17];
    char pickupMessages[RESOURCE_PICKUP_MESSAGE_MAX]
                       [RESOURCE_PICKUP_MESSAGE_BYTES];
    const char* pickupMessagePtrs[RESOURCE_PICKUP_MESSAGE_MAX];
    uint8_t pickupMessageCount = 0U;
    uint8_t pickupMessageStart = 0U;
    uint8_t legacyMessagesShifted = 0U;
    const char* firstWeaponDialog = NULL;
    uint8_t firstWeaponDialogSubtype = 0xffU;
    uint16_t pickupSoundId = 5060U;
    int feedbackQueued = 0;
    int dialogOpened = 0;
    int syncRedraw = 0;

    if (beforeView == NULL || afterView == NULL ||
        beforeView->active != 1U || afterView->active != 1U ||
        beforeView->targetMapId != afterView->targetMapId) return 1;
    beforeTile = tileForView(beforeView);
    afterTile = tileForView(afterView);
    if (beforeTile == UINT16_MAX || afterTile == UINT16_MAX ||
        beforeTile == afterTile) return 1;
    if (!ensureOwner(afterView->targetMapId)) {
        printf("[PLAYERRES] DEFER tile=%u reason=owner-not-ready mutation=no\n",
               (unsigned int)afterTile);
        return 1;
    }
    {
        EspNativeGameplayHazardTouchStatus hazardStatus =
            EspNativeGameplayHazardTouch_processMove(doomRpg, beforeView, afterView);
        if (hazardStatus == ESP_NATIVE_GAMEPLAY_HAZARD_TOUCH_FATAL) {
            resources.view.fatal = 1U;
            return 0;
        }
        if (hazardStatus == ESP_NATIVE_GAMEPLAY_HAZARD_TOUCH_COMMITTED ||
            hazardStatus == ESP_NATIVE_GAMEPLAY_HAZARD_TOUCH_DEFERRED) {
            return 1;
        }
    }
    memset(candidates, 0, sizeof(candidates));
    memset(applied, 0, sizeof(applied));
    if (!collectCandidates(afterTile, candidates, &candidateCount)) return 1;
    if (candidateCount == 0U) return 1;
    if (!EspNativeGameplayPlayerState_snapshot(&playerBefore)) return 0;
    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();

    for (i = 0U; i < candidateCount; ++i) {
        int take = applyCandidate(&candidates[i], &applied[appliedCount]);
        if (take < 0) {
            (void)EspNativeGameplayPlayerState_restore(&playerBefore);
            if (!rollbackAppliedWorld(applied, appliedCount)) {
                resources.view.fatal = 1U;
                return 0;
            }
            printf("[PLAYERRES] DEFER tile=%u sprite=%u type=%u subtype=%u parm=%ld reason=unsupported-contract playerRollback=yes mutation=no\n",
                   (unsigned int)afterTile,
                   (unsigned int)candidates[i].spriteIndex,
                   (unsigned int)candidates[i].type,
                   (unsigned int)candidates[i].subtype,
                   (long)candidates[i].parm);
            return 1;
        }
        if (take == 0) {
            printf("[PLAYERRES] KEEP tile=%u sprite=%u type=%u subtype=%u parm=%ld reason=resource-at-maximum mutation=no\n",
                   (unsigned int)afterTile,
                   (unsigned int)candidates[i].spriteIndex,
                   (unsigned int)candidates[i].type,
                   (unsigned int)candidates[i].subtype,
                   (long)candidates[i].parm);
            continue;
        }
        if (!markCandidateTaken(&candidates[i])) {
            (void)EspNativeGameplayPlayerState_restore(&playerBefore);
            if (!rollbackAppliedWorld(applied, appliedCount)) {
                resources.view.fatal = 1U;
                return 0;
            }
            printf("[PLAYERRES] DEFER tile=%u sprite=%u dropSlot=%u reason=world-take-owner playerRollback=yes mutation=no\n",
                   (unsigned int)afterTile,
                   (unsigned int)candidates[i].spriteIndex,
                   (unsigned int)candidates[i].dropSlot);
            return 1;
        }
        DRPG_LOGD("[PLAYERRES] PREPARE tile=%u sprite=%u defTile=%u type=%u subtype=%u parm=%ld action=%s value=%u->%u slot=%s%u worldRemove=%s rollback=armed\n",
               (unsigned int)afterTile,
               (unsigned int)candidates[i].spriteIndex,
               (unsigned int)candidates[i].defTile,
               (unsigned int)candidates[i].type,
               (unsigned int)candidates[i].subtype,
               (long)candidates[i].parm,
               actionName(applied[appliedCount].action),
               (unsigned int)applied[appliedCount].beforeValue,
               (unsigned int)applied[appliedCount].afterValue,
               applied[appliedCount].slot == 0xffU ? "none/" : "index/",
               (unsigned int)(applied[appliedCount].slot == 0xffU
                                  ? 0U
                                  : applied[appliedCount].slot),
               candidates[i].dynamicDrop != 0U
                   ? "dynamic-drop-slot" : "hidden-overlay");
        ++appliedCount;
    }

    if (appliedCount == 0U) return 1;

    /* Original Entity_touched(eType=5) plays 5057 for every regular
     * firearm pickup, including duplicates. Axe and extinguisher use 5060.
     * Resolve across all committed resources BEFORE the first-help loop
     * can stop at the first unknown-weapon dialog. */
    for (i = 0U; i < appliedCount; ++i) {
        if (applied[i].type == RESOURCE_TYPE_WEAPON &&
            EspAudioPickupCue_weapon(applied[i].subtype) == 5057U)
            pickupSoundId = 5057U;
    }

    /* Legacy Entity_touched() opens help only for a weapon that was not
     * already owned or temporarily disabled before touching this tile. */
    for (i = 0U; i < appliedCount; ++i) {
        const uint16_t weaponBit =
            applied[i].subtype < ESP_NATIVE_GAMEPLAY_PLAYER_WEAPON_LIMIT
                ? (uint16_t)(1U << applied[i].subtype)
                : 0U;
        if (applied[i].type == RESOURCE_TYPE_WEAPON &&
            weaponBit != 0U &&
            ((playerBefore.weapons | playerBefore.disabledWeapons) &
             weaponBit) == 0U) {
            firstWeaponDialog = firstWeaponDialogText(applied[i].subtype);
            if (firstWeaponDialog != NULL) {
                firstWeaponDialogSubtype = applied[i].subtype;
                break;
            }
        }
    }

    memset(pickupName, 0, sizeof(pickupName));
    memset(pickupMessages, 0, sizeof(pickupMessages));
    memset(pickupMessagePtrs, 0, sizeof(pickupMessagePtrs));
    if (appliedCount > RESOURCE_PICKUP_MESSAGE_MAX) {
        pickupMessageStart =
            (uint8_t)(appliedCount - RESOURCE_PICKUP_MESSAGE_MAX);
        legacyMessagesShifted = pickupMessageStart;
    }
    pickupMessageCount = (uint8_t)(appliedCount - pickupMessageStart);
    for (i = 0U; i < pickupMessageCount; ++i) {
        const uint8_t appliedIndex = (uint8_t)(pickupMessageStart + i);
        memset(pickupName, 0, sizeof(pickupName));
        if (!EspEntityDefTypeCatalog_readName(applied[appliedIndex].defTile,
                                              pickupName,
                                              sizeof(pickupName)) ||
            snprintf(pickupMessages[i], sizeof(pickupMessages[i]),
                     "Got %s", pickupName) <= 0) {
            pickupMessageCount = 0U;
            break;
        }
        pickupMessagePtrs[i] = pickupMessages[i];
    }
    if (pickupMessageCount == 0U) {
        (void)EspNativeGameplayPlayerState_restore(&playerBefore);
        if (!rollbackAppliedWorld(applied, appliedCount)) {
            resources.view.fatal = 1U;
            return 0;
        }
        resources.view.playerFNV1a = EspNativeGameplayPlayerState_fingerprint();
        printf("[PLAYERRES] DEFER tile=%u reason=pickup-name-invalid playerRollback=yes worldRemove=yes mutation=no\n",
     (unsigned int)afterTile);
        return 1;
    }
    /* A pending older top-bar message must not stall another pickup. */
    feedbackQueued = EspNativeGameplayActionEngine_queuePickupFeedbackBatch(
        pickupMessagePtrs, pickupMessageCount, 0U);
    if (!feedbackQueued) {
        printf("[PLAYERRES] FEEDBACK-SKIP tile=%u reason=topbar-busy gameplay=committed mini=independent\n",
               (unsigned int)afterTile);
    }

    playerFNVAfter = EspNativeGameplayPlayerState_fingerprint();
    resources.view.playerFNV1a = playerFNVAfter;

    /*
     * A normal MOVE has already published its canonical destination frame.
     * Re-rendering here adds a whole second BSP + LCD present for every item.
     * Keep immediate automap and first-weapon-help transactions (the latter
     * opens a full-screen modal), but publish ordinary world resources
     * immediately and coalesce their cosmetic redraw at idle.
     * A later settled world frame satisfies this lease automatically.
     */
    syncRedraw = EspNativeResidentGameplay_isAutomapActive() ||
                 firstWeaponDialog != NULL;
    if (!syncRedraw ||
        rerender(doomRpg, afterView, "RESOURCE-PICKUP")) {
        if (!syncRedraw) {
            const uint32_t nowMs =
                (uint32_t)(esp_timer_get_time() / 1000LL);
            const unsigned int alreadyPending =
                (unsigned int)resources.redraw.pending;
            EspPickupRedraw_schedule(&resources.redraw, nowMs);
            DRPG_LOGD("[PLAYERRES] REDRAW-QUEUE tile=%u pendingBefore=%u quietMs=%u commit=immediate worldPaint=deferred input=unblocked\n",
                   (unsigned int)afterTile,
                   alreadyPending,
                   (unsigned int)ESP_PICKUP_REDRAW_QUIET_MS);
            printf("[PLAYERRES] REDRAW-QUEUE tile=%u pending=%u\n",
                   (unsigned int)afterTile, alreadyPending);
        }
        /* Only the success branch records dynamic pickup history. */
        {
            uint32_t dynamicCount = 0U, historical = 0U;
            int known;
            for (i = 0U; i < appliedCount; ++i)
                if (applied[i].dynamicDrop) ++dynamicCount;
            EspNativeGameplayMonsterDrop_recordCommittedPickups(dynamicCount);
            known = EspNativeGameplayMonsterDrop_pickupCount(
                resources.view.sourceArenaFNV1a, &historical);
            printf("[MISSIONSTATS] PICKUP map=%u batch=%u bspBatch=%u dynamicBatch=%u bspTotal=%lu dynamicTotal=%lu dynamicKnown=%u rollback=closed\n",
                   (unsigned)resources.view.targetMapId, (unsigned)appliedCount,
                   (unsigned)(appliedCount - dynamicCount), (unsigned)dynamicCount,
                   (unsigned long)resources.view.consumedCount,
                   (unsigned long)historical, (unsigned)known);
        }
        /* Cosmetic FIFO is committed AFTER the semantic world transaction.
         * Raw BSP sprite info is only correct for unchanged world items:
         * a smashed crate retains its immutable crate art, while the
         * crate-state overlay changes the visual to its effective loot tile.
         * Resolve the same overlay the world renderer uses; dynamic drops
         * already carry their spawned loot tile. No visual failure rolls
         * back a successful pickup. */
        for (i = 0U; i < appliedCount; ++i) {
            uint16_t sourceLogical = applied[i].defTile;
            uint16_t effectiveDefTile = 0U;
            uint16_t logical = 0U;
            int transformed = 0;
            if (applied[i].dynamicDrop == 0U) {
                EspMapSprite source;
                if (applied[i].spriteIndex == UINT16_MAX ||
                    !EspMapRuntime_getMapSpriteBase(
                        applied[i].spriteIndex, &source)) {
                    printf("[PICKUPMINI] SKIP sprite=%u reason=source-unavailable cosmetic=yes\n",
                           (unsigned int)applied[i].spriteIndex);
                    continue;
                }
                sourceLogical = (uint16_t)(source.info & RESOURCE_DEF_MASK);
                transformed = EspNativeGameplayCrateState_effectiveDefTile(
                    applied[i].spriteIndex, &effectiveDefTile);
                if (transformed && effectiveDefTile != applied[i].defTile) {
                    printf("[PICKUPMINI] SKIP sprite=%u reason=crate-overlay-mismatch cosmetic=yes\n",
                           (unsigned int)applied[i].spriteIndex);
                    continue;
                }
            }
            if (!EspPickupMini_resolveVisualLogical(
                    sourceLogical, applied[i].defTile, transformed, &logical)) {
                printf("[PICKUPMINI] SKIP sprite=%u defTile=%u reason=unsupported-art cosmetic=yes\n",
                       (unsigned int)applied[i].spriteIndex,
                       (unsigned int)applied[i].defTile);
                continue;
            }
            DRPG_LOGD("[PICKUPMINI] SOURCE sprite=%u defTile=%u original=%u logical=%u origin=%s\n",
                   (unsigned int)applied[i].spriteIndex,
                   (unsigned int)applied[i].defTile,
                   (unsigned int)sourceLogical,
                   (unsigned int)logical,
                   transformed ? "crate-loot" :
                       (applied[i].dynamicDrop ? "dynamic-drop" : "map-item"));
            EspPickupMini_enqueue(logical);
        }
        DRPG_LOGD("[PLAYERRES] COMMIT tile=%u candidates=%u consumed=%u totalConsumed=%u playerFNV=%08x->%08x hp=%u/%u armor=%u/%u weapon=%u weapons=%04x ammo0=%u ammo1=%u ammo2=%u ammo3=%u ammo4=%u keys=%08x credits=%u sound=deferred message=%s visual=pak-mini-500ms nonblocking=yes gotFace=deferred rollback=closed\n",
               (unsigned int)afterTile,
               (unsigned int)candidateCount,
               (unsigned int)appliedCount,
               (unsigned int)resources.view.consumedCount,
               (unsigned int)playerFNVBefore,
               (unsigned int)playerFNVAfter,
               (unsigned int)EspNativeGameplayPlayerState_health(),
               (unsigned int)EspNativeGameplayPlayerState_maxHealth(),
               (unsigned int)EspNativeGameplayPlayerState_armor(),
               (unsigned int)EspNativeGameplayPlayerState_maxArmor(),
               (unsigned int)EspNativeGameplayPlayerState_view()->weapon,
               (unsigned int)EspNativeGameplayPlayerState_weapons(),
               (unsigned int)EspNativeGameplayPlayerState_ammo(0U),
               (unsigned int)EspNativeGameplayPlayerState_ammo(1U),
               (unsigned int)EspNativeGameplayPlayerState_ammo(2U),
               (unsigned int)EspNativeGameplayPlayerState_ammo(3U),
               (unsigned int)EspNativeGameplayPlayerState_ammo(4U),
               (unsigned int)EspNativeGameplayPlayerState_view()->keys,
               (unsigned int)EspNativeGameplayPlayerState_view()->credits,
               feedbackQueued ? "pickup-live" : "skipped-busy");
        /* Keep normal CYD Serial output short: on a 115200-baud monitor,
         * a few KB per pickup can materially delay successive moves. The
         * full legacy diagnostic contract remains in DEBUG/TRACE builds. */
#if DOOMRPG_LOG_LEVEL < DOOMRPG_LOG_DEBUG
        printf("[PLAYERRES] COMMIT tile=%u count=%u action=%s player=%08x hp=%u/%u armor=%u/%u credits=%u rollback=closed\n",
               (unsigned int)afterTile,
               (unsigned int)appliedCount,
               actionName(applied[0].action),
               (unsigned int)playerFNVAfter,
               (unsigned int)EspNativeGameplayPlayerState_health(),
               (unsigned int)EspNativeGameplayPlayerState_maxHealth(),
               (unsigned int)EspNativeGameplayPlayerState_armor(),
               (unsigned int)EspNativeGameplayPlayerState_maxArmor(),
               (unsigned int)EspNativeGameplayPlayerState_view()->credits);
#endif
        /* SFX-P1: only after irreversible resource/player/world commit.
         * Original desktop generic pickup cue 5060; no PAK access here. */
        const int pickupCuePublished=EspNativeAudioIntent_publish(pickupSoundId,0U,3U);
        /* Resource/world mutation is now irreversible: the synchronous
         * redraw succeeded, and NO rollback path remains below this point.
         * Give the audio owner one bounded chance to mix the cue while the
         * original music ring and PAK source are still free. For normal
         * pickups the ordinary cooperative audio service is unchanged. */
        if (firstWeaponDialog != NULL && pickupCuePublished)
            (void)EspEntranceMusic_handoffPickupBeforeModal(
                EspNativeAudioIntent_count());
        /* The standalone UI takes and retains the PAK lease only AFTER
         * the pickup intent was published and the audio handoff attempted. */
        if (firstWeaponDialog != NULL) {
            EspNativeGameplayDialogBeginStatus dialogStatus =
                ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY;
            if (EspNativeResidentGameplay_exitAutomapForModal(
                    doomRpg != NULL ? EspNativeRootOwners_live()->render : NULL,
                    "WEAPON-PICKUP-DIALOG")) {
                dialogStatus =
                    EspNativeGameplayDialog_beginStandalone(firstWeaponDialog);
            }
            if (dialogStatus == ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_OK) {
                dialogOpened = 1;
                printf("[PLAYERRES] WEAPON-HELP tile=%u subtype=%u status=OPEN firstAcquire=yes continuation=none turnAdvance=no\n",
                       (unsigned int)afterTile,
                       (unsigned int)firstWeaponDialogSubtype);
            }
            else {
                printf("[PLAYERRES] WEAPON-HELP tile=%u status=DEFER begin=%s firstAcquire=yes pickupCommitted=yes\n",
                       (unsigned int)afterTile,
                       EspNativeGameplayDialog_beginStatusName(dialogStatus));
            }
        }
        DRPG_LOGD("[PLAYERRES] FEEDBACK tile=%u message=\"%s\" sourceDefTile=%u flash=none miniature=PAK-24x24/500ms position=13,72 gotFace=deferred weaponHelp=%s messages=%u additionalMessages=%u-queued legacyCap=%u shifted=%u\n",
               (unsigned int)afterTile,
               pickupMessages[0],
               (unsigned int)applied[pickupMessageStart].defTile,
               dialogOpened ? "open" : (firstWeaponDialog != NULL ? "deferred" : "none"),
               (unsigned int)pickupMessageCount,
               (unsigned int)(pickupMessageCount > 0U
                                  ? pickupMessageCount - 1U : 0U),
               (unsigned int)RESOURCE_PICKUP_MESSAGE_MAX,
               (unsigned int)legacyMessagesShifted);
#if DOOMRPG_LOG_LEVEL < DOOMRPG_LOG_DEBUG
        printf("[PLAYERRES] FEEDBACK tile=%u message=\"%s\"\n",
               (unsigned int)afterTile, pickupMessages[0]);
        (void)dialogOpened;
        (void)pickupMessageStart;
        (void)legacyMessagesShifted;
#endif
        return 1;
    }

    if (feedbackQueued) {
        (void)EspNativeGameplayActionEngine_cancelQueuedFeedback(
            ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PICKUP);
    }
    (void)EspNativeGameplayPlayerState_restore(&playerBefore);
    if (!rollbackAppliedWorld(applied, appliedCount)) {
        resources.view.fatal = 1U;
        return 0;
    }
    resources.view.playerFNV1a = EspNativeGameplayPlayerState_fingerprint();
    printf("[PLAYERRES] ROLLBACK tile=%u player=yes worldRemove=yes playerFNV=%08x exact=%s\n",
           (unsigned int)afterTile,
           (unsigned int)resources.view.playerFNV1a,
           resources.view.playerFNV1a == playerFNVBefore ? "yes" : "no");
    if (!rerender(doomRpg, afterView, "RESOURCE-PICKUP-ROLLBACK")) {
        printf("[PLAYERRES] FAILED tile=%u reason=rollback-render fatal=1\n",
               (unsigned int)afterTile);
        resources.view.fatal = 1U;
        return 0;
    }
    return 1;
}

static void logCorpus(void) {
    const EspPlayerViewState* view = EspPlayerView_view();
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint32_t counts[17];
    uint32_t i;
    uint32_t total = 0U;

    if (resources.corpusLogged || view == NULL || view->active != 1U ||
        topology == NULL || !ensureOwner(view->targetMapId)) return;
    memset(counts, 0, sizeof(counts));
    for (i = 0U; i < topology->spriteCount; ++i) {
        uint8_t type;
        uint8_t subtype;
        uint16_t state;
        uint16_t order;
        if (!EspMapSpriteTopology_getEntity(i, &type, &subtype,
                                            &state, &order)) continue;
        (void)subtype;
        (void)order;
        if ((state & ESP_MAP_SPRITE_TOPOLOGY_EXISTS) == 0U) continue;
        if (type < 17U) ++counts[type];
        if (isResourceType(type)) ++total;
    }
    printf("[PLAYERRES] CORPUS map=%u arena=%08x pickups=%u type3=%u type4=%u type5=%u type6=%u type16=%u routes=all-generic playerOwner=shared\n",
           (unsigned int)view->targetMapId,
           (unsigned int)resources.view.sourceArenaFNV1a,
           (unsigned int)total,
           (unsigned int)counts[RESOURCE_TYPE_WORLD_ITEM],
           (unsigned int)counts[RESOURCE_TYPE_INVENTORY],
           (unsigned int)counts[RESOURCE_TYPE_WEAPON],
           (unsigned int)counts[RESOURCE_TYPE_AMMO],
           (unsigned int)counts[RESOURCE_TYPE_AMMO_ALT]);
    resources.corpusLogged = 1U;
}

static void servicePendingMove(struct DoomRPG_s* doomRpg) {
    const EspPlayerViewState* live;
    EspPlayerViewState before;
    EspPlayerViewState after;

    if (resources.view.pendingMove != 1U) return;
    if (!EspNativeResidentGameplay_isActive()) {
        clearPending();
        return;
    }
    if (EspNativeGameplayDialog_isActive()) return;

    live = EspPlayerView_view();
    if (live == NULL ||
        memcmp(live, &resources.pendingAfter, sizeof(*live)) != 0) {
        printf("[PLAYERRES] DROP-PENDING reason=stale-view\n");
        clearPending();
        return;
    }
    before = resources.pendingBefore;
    after = resources.pendingAfter;
    clearPending();
    (void)processCommittedMove(doomRpg, &before, &after);
}

EspPlayerViewMoveStatus EspPlayerView_commitPreparedMove(
    const EspPlayerViewState* expectedBefore,
    const EspPlayerViewState* preparedAfter) {
    EspPlayerViewMoveStatus status =
        EspPlayerView_commitPreparedMoveBase(expectedBefore, preparedAfter);

    if (status != ESP_PLAYER_VIEW_MOVE_OK || expectedBefore == NULL ||
        preparedAfter == NULL) return status;

    if (resources.view.pendingMove == 1U &&
        memcmp(expectedBefore, &resources.pendingAfter,
               sizeof(*expectedBefore)) == 0 &&
        memcmp(preparedAfter, &resources.pendingBefore,
               sizeof(*preparedAfter)) == 0) {
        clearPending();
        return status;
    }

    resources.pendingBefore = *expectedBefore;
    resources.pendingAfter = *preparedAfter;
    resources.view.pendingMove = 1U;
    return status;
}

const EspNativeGameplayHudState* EspNativeGameplayHud_view(void) {
    const EspNativeGameplayHudState* base = EspNativeGameplayHud_viewBase();
    const EspNativeGameplayPlayerState* player;
    const EspNativeGameplayWeaponSpec* weapon;

    if (base == NULL || base->active != 1U || base->painted != 1U ||
        !EspNativeGameplayPlayerState_ensure()) return base;
    player = EspNativeGameplayPlayerState_view();
    if (player == NULL) return base;

    hudOverlay = *base;
    hudOverlay.model.health = (uint8_t)(player->param1 & 0xffU);
    hudOverlay.model.maxHealth = (uint8_t)((player->param1 >> 8) & 0xffU);
    hudOverlay.model.armor = (uint8_t)((player->param1 >> 16) & 0xffU);
    hudOverlay.model.maxArmor = (uint8_t)((player->param1 >> 24) & 0xffU);
    hudOverlay.model.weapon = player->weapon;
    hudOverlay.model.weaponsPresent = player->weapons != 0U ? 1U : 0U;

    weapon = EspNativeGameplayCombatMath_weapon(player->weapon);
    if (weapon != NULL && weapon->ammoType < ESP_NATIVE_GAMEPLAY_PLAYER_AMMO_TYPES) {
        hudOverlay.model.ammoType = weapon->ammoType;
        hudOverlay.model.ammo = player->ammo[weapon->ammoType];
    }
    return &hudOverlay;
}

/*
 * A successful full settled WORLD frame is authoritative. Any pending
 * pickup redraw was already represented by its latest player/consumed state.
 * Previews are intentionally excluded by the caller (frame compositor).
 */
void EspNativeGameplayPlayerResources_noteWorldPresented(void) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (resources.view.active != 1U || resources.view.fatal != 0U ||
        view == NULL || view->active != 1U ||
        view->targetMapId != resources.view.targetMapId ||
        !EspPickupRedraw_satisfy(&resources.redraw)) {
        return;
    }
    printf("[PLAYERRES] REDRAW-SATISFIED reason=settled-world-frame extraFrame=no input=unblocked\n");
}

int EspNativeGameplayPlayerResources_redrawDue(uint32_t nowMs) {
    return resources.view.active == 1U && resources.view.fatal == 0U &&
           EspPickupRedraw_due(&resources.redraw, nowMs);
}

/* Only resident WORLD idle may call this. Never block an admitted command,
 * create another game turn or borrow the automap/modal/PAK screen lease.
 * Failed presentation stays cosmetic and retries after another quiet window:
 * a committed resource must not be rolled back after subsequent moves.
 */
int EspNativeGameplayPlayerResources_flushIdle(struct DoomRPG_s* doomRpg,
                                                uint32_t nowMs) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (!EspNativeGameplayPlayerResources_redrawDue(nowMs)) return 1;
    if (doomRpg == NULL || view == NULL || view->active != 1U ||
        view->targetMapId != resources.view.targetMapId ||
        view->viewX != view->destX || view->viewY != view->destY ||
        view->viewAngle != view->destAngle ||
        (view->viewAngle & 63) != 0 ||
        EspNativeResidentGameplay_isAutomapActive() ||
        !EspNativeGameplaySession_canService()) {
        return 1;
    }

    if (rerender((DoomRPG_t*)doomRpg, view, "RESOURCE-PICKUP-IDLE")) {
        /* renderTurn's settled-frame publication already clears the lease. */
        (void)EspPickupRedraw_satisfy(&resources.redraw);
        printf("[PLAYERRES] REDRAW-IDLE result=presented turn=no playerMutation=no\n");
        return 1;
    }
    EspPickupRedraw_schedule(&resources.redraw, nowMs);
    printf("[PLAYERRES] REDRAW-IDLE result=retry-after-quiet gameplay=committed input=unblocked\n");
    return 0;
}

void EspNativeGameplayPlayerResources_sessionReset(void) {
    EspNativeGameplayMonsterCombat_actionReset();
    EspNativeGameplayPlayerResources_reset();
    EspNativeGameplayPickup_reset();
    EspNativeGameplaySession_reset();
}

void EspNativeGameplayPlayerResources_sessionService(struct DoomRPG_s* doomRpg) {
    if (resources.view.fatal != 0U) return;
    EspNativeGameplaySession_service(doomRpg);
    /* Session service may synchronously replace the world via HUB LOAD.
     * Recheck the new session, not the pre-dispatch state. No action leaf
     * may consume a checkpoint whose loading owner still holds the screen. */
    if (EspNativeTransitionPresentation_isLoadingActive() &&
        !EspNativeGameplaySession_isActive()) {
        printf("[ACTIONENGINE] LOAD-BARRIER owner=session admission=deferred mutation=no\n");
        return;
    }
    /* HUB LOAD can replace the session during resident input. Let the next
     * session service adopt the checkpoint before any outer action runs. */
    if (!EspNativeGameplaySession_isActive()) return;
    logCorpus();
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_DEBUG
    EspNativeGameplayInteractionInventory_log();
#endif
    servicePendingMove(doomRpg);
    /* A committed MOVE may initiate another map/session or fail its resource
     * owner. Never dispatch combat on the now-retired map after that call. */
    if (resources.view.fatal != 0U || !EspNativeGameplaySession_isActive()) return;
    if (!EspNativeGameplayMonsterCombat_actionService(doomRpg)) {
        printf("[ACTIONENGINE] FAILED reason=service fatal=1\n");
        resources.view.fatal = 1U;
    }
}

/* Authenticate the actual pickup lease without ensure or fingerprint writes. */
int EspNativeGameplayPlayerResources_moveLeaseMatches(
    uint32_t arena, const EspPlayerViewState* before,
    const EspPlayerViewState* after) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* live = EspPlayerView_view();
    const EspPlayerViewState zero = {0};
    if (!arena || !before || !runtime || runtime->arenaFNV1a != arena ||
        !live || resources.view.active != 1U || resources.view.fatal ||
        resources.view.sourceArenaFNV1a != arena ||
        resources.view.spriteCount != runtime->mapSpriteCount ||
        resources.view.targetMapId != before->targetMapId ||
        resources.view.targetMapId != live->targetMapId ||
        !resources.consumedBits ||
        resources.view.consumedBytes != ((runtime->mapSpriteCount + 7U) >> 3U) ||
        resources.consumedCapacity < resources.view.consumedBytes) return 0;
    if (!after)
        return resources.view.pendingMove == 0U &&
            !memcmp(live, before, sizeof(*live)) &&
            !memcmp(&resources.pendingBefore, &zero, sizeof(zero)) &&
            !memcmp(&resources.pendingAfter, &zero, sizeof(zero));
    return resources.view.pendingMove == 1U &&
        !memcmp(live, after, sizeof(*live)) &&
        !memcmp(&resources.pendingBefore, before, sizeof(*before)) &&
        !memcmp(&resources.pendingAfter, after, sizeof(*after));
}

/* C5c2b2: authenticate consumed-bit projection without ensureOwner.
 * Pending MOVE is allowed; its enclosing lease owns stability. */
int EspNativeGameplayPlayerResources_isResidentForCurrentMap(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspPlayerViewState* view = EspPlayerView_view();
    return runtime != NULL && runtime->arenaFNV1a != 0U &&
        runtime->mapSpriteCount != 0U && runtime->mapSpriteCount <= UINT16_MAX &&
        view != NULL && view->active == 1U && view->targetMapId != 0U &&
        resources.view.active == 1U && resources.view.fatal == 0U &&
        resources.view.sourceArenaFNV1a == runtime->arenaFNV1a &&
        resources.view.spriteCount == runtime->mapSpriteCount &&
        resources.view.targetMapId == view->targetMapId &&
        resources.consumedBits != NULL &&
        resources.view.consumedBytes == ((runtime->mapSpriteCount + 7U) >> 3U) &&
        resources.consumedCapacity >= resources.view.consumedBytes;
}

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
/* Borrow the current pending native MOVE, without clearing it or fabricating
 * a second movement record. The caller must keep the original owner armed
 * until its normal resource service consumes the move. */
int EspNativeGameplayPlayerResources_borrowHDMove(
    EspNativeGameplayResourceMoveLease* lease,
    EspNativeGameplayPlayerResourcesSnapshot* checkpoint) {
    if (!lease || !checkpoint || resources.view.pendingMove!=1U ||
        resources.view.fatal || !resources.consumedBits ||
        !resources.view.consumedBytes ||
        resources.view.consumedBytes>sizeof(checkpoint->consumedBits)) return 0;
    memset(checkpoint,0,sizeof(*checkpoint));
    checkpoint->sourceArenaFNV1a=resources.view.sourceArenaFNV1a;
    checkpoint->spriteCount=resources.view.spriteCount;
    checkpoint->consumedCount=resources.view.consumedCount;
    checkpoint->consumedBytes=(uint16_t)resources.view.consumedBytes;
    checkpoint->targetMapId=resources.view.targetMapId;
    memcpy(checkpoint->consumedBits,resources.consumedBits,checkpoint->consumedBytes);
    lease->before=&resources.pendingBefore;
    lease->after=&resources.pendingAfter;
    lease->checkpoint=checkpoint;
    return EspNativeGameplayPlayerResources_matchesPendingMove(
        lease->before,lease->after,checkpoint);
}
#endif
