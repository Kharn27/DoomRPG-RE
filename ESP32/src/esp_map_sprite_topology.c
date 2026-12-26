#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <esp_heap_caps.h>

#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"

#define ENTITY_DEF_RECORD_BYTES 24U
#define ENTITY_DEF_LOOKUP_LIMIT 817U
#define ENTITY_DEF_MAX_COUNT 1024U
#define ENTITY_SUBTYPE_MASK 0x7fU
#define ENTITY_SUBTYPE_HAS_DEF 0x80U
#define VISUAL_HIDDEN 0x80U

static uint8_t* topologyStorage;
static uint8_t* entityTypes;
static uint8_t* entitySubTypes;
static uint8_t* visualStates;
static uint8_t* linkStatesLE;
static uint8_t* linkOrdersLE;
static EspMapSpriteTopologyView topologyView;
/* Immutable type/subtype prefix, owned by the resident topology build. */
static uint32_t typePrefixHash;
static uint8_t typePrefixValid;

static uint16_t readLe16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static void writeLe16(uint8_t* p, uint16_t value) {
    p[0] = (uint8_t)(value & 0xffU);
    p[1] = (uint8_t)((value >> 8) & 0xffU);
}

static uint32_t hashByte(uint32_t hash, uint8_t value) {
    hash ^= value;
    return hash * 16777619U;
}

/* Same byte-serial FNV, eight steps per loop, with arbitrary tails. */
static uint32_t hashStorageRange(uint32_t hash, uint32_t i, uint32_t bytes) {
    for (; bytes - i >= 8U; i += 8U) {
        hash = hashByte(hash, topologyStorage[i + 0U]);
        hash = hashByte(hash, topologyStorage[i + 1U]);
        hash = hashByte(hash, topologyStorage[i + 2U]);
        hash = hashByte(hash, topologyStorage[i + 3U]);
        hash = hashByte(hash, topologyStorage[i + 4U]);
        hash = hashByte(hash, topologyStorage[i + 5U]);
        hash = hashByte(hash, topologyStorage[i + 6U]);
        hash = hashByte(hash, topologyStorage[i + 7U]);
    }
    for (; i < bytes; ++i) hash = hashByte(hash, topologyStorage[i]);
    return hash;
}

static void seedTypePrefix(void) {
    typePrefixValid = 0U;
    if (topologyStorage == NULL ||
        topologyView.spriteCount > topologyView.storageBytes / 7U) return;
    typePrefixHash = hashStorageRange(2166136261U, 0U,
                                      topologyView.spriteCount * 2U);
    typePrefixValid = 1U;
}

static uint32_t stateHash(void) {
    uint32_t hash = 2166136261U;
    uint32_t i = 0U;
    const uint32_t bytes = topologyView.storageBytes;
    if (topologyStorage == NULL) return 0U;
    /* P4k: entityTypes and entitySubTypes are written only during build.
     * Resume exact FNV at visualStates; mutable visual/link/order bytes
     * and nextLinkOrder are still hashed on every refresh. */
    if (typePrefixValid && topologyView.spriteCount <= bytes / 7U) {
        i = topologyView.spriteCount * 2U;
        hash = typePrefixHash;
    }
    hash = hashStorageRange(hash, i, bytes);
    hash = hashByte(hash, (uint8_t)(topologyView.nextLinkOrder & 0xffU));
    return hashByte(hash,
                    (uint8_t)((topologyView.nextLinkOrder >> 8) & 0xffU));
}

static uint16_t linkStateAt(uint32_t index) {
    return readLe16(linkStatesLE + (index * 2U));
}

static void setLinkState(uint32_t index, uint16_t value) {
    writeLe16(linkStatesLE + (index * 2U), value);
}

static uint16_t linkOrderAt(uint32_t index) {
    return readLe16(linkOrdersLE + (index * 2U));
}

static void setLinkOrder(uint32_t index, uint16_t value) {
    writeLe16(linkOrdersLE + (index * 2U), value);
}

static void refreshView(void) {
    uint32_t i;
    uint16_t state;

    uint32_t entityCount = 0U;
    uint32_t linkedCount = 0U;
    uint32_t hiddenCount = 0U;
    uint32_t enemyCount = 0U;
    uint32_t humanCount = 0U;
    uint32_t destructibleCount = 0U;

    for (i = 0U; i < topologyView.spriteCount; ++i) {
        state = linkStateAt(i);
        if ((state & ESP_MAP_SPRITE_TOPOLOGY_EXISTS) != 0U) {
            ++entityCount;
            if ((state & ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U) {
                ++linkedCount;
            }
        }
        if ((visualStates[i] & VISUAL_HIDDEN) != 0U) {
            ++hiddenCount;
        }
        if (entityTypes[i] == ESP_MAP_ENTITY_TYPE_ENEMY) {
            ++enemyCount;
        }
        else if (entityTypes[i] == ESP_MAP_ENTITY_TYPE_HUMAN) {
            ++humanCount;
        }
        else if (entityTypes[i] == ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE) {
            ++destructibleCount;
        }
    }
    /* P3l: publish counters once after the complete resident scan. */
    topologyView.entityCount = entityCount;
    topologyView.linkedCount = linkedCount;
    topologyView.hiddenCount = hiddenCount;
    topologyView.enemyCount = enemyCount;
    topologyView.humanCount = humanCount;
    topologyView.destructibleCount = destructibleCount;
    topologyView.stateFNV1a = stateHash();
}

/* P4j: a tile-only relink cannot change any population counter.
 * Keep the complete byte-serial state fingerprint, including link order.
 * Public prepared records with different flags retain the general path. */
static void refreshRelinkView(uint16_t before, uint16_t after) {
    if (((before ^ after) & ~ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) == 0U)
        topologyView.stateFNV1a = stateHash();
    else
        refreshView();
}

static int sameDescriptor(const EspMapEventDescriptor* a,
                          const EspMapEventDescriptor* b) {
    return a != NULL && b != NULL &&
           a->value == b->value &&
           a->eventIndex == b->eventIndex &&
           a->tileIndex == b->tileIndex &&
           a->firstCommandIndex == b->firstCommandIndex &&
           a->commandEndIndex == b->commandEndIndex &&
           a->commandCount == b->commandCount &&
           a->initialState == b->initialState &&
           a->flags == b->flags;
}

static int descriptorIsCanonical(const EspMapEventDescriptor* descriptor) {
    EspMapEventRef ref;
    EspMapEventDescriptor canonical;
    uint32_t value;

    if (descriptor == NULL ||
        !EspMapRuntime_getEvent(descriptor->eventIndex, &value)) return 0;

    ref.index = descriptor->eventIndex;
    ref.tileIndex = (uint16_t)(value & ESP_MAP_EVENT_TILE_MASK);
    ref.value = value;
    return EspMapEvents_describe(&ref, &canonical) &&
           sameDescriptor(descriptor, &canonical);
}

static int rawSpriteTile(const EspMapSprite* sprite, uint16_t* outTile) {
    uint32_t x;
    uint32_t y;

    if (sprite == NULL || outTile == NULL) return 0;
    x = (uint32_t)sprite->x >> 6;
    y = (uint32_t)sprite->y >> 6;
    if (x >= 32U || y >= 32U) return 0;
    *outTile = (uint16_t)((y * 32U) + x);
    return 1;
}

static int initialEntityTile(const EspMapSprite* sprite, uint16_t* outTile) {
    int32_t x;
    int32_t y;

    if (sprite == NULL || outTile == NULL) return 0;
    x = sprite->x;
    y = sprite->y;
    if ((sprite->info & 0x00200000UL) != 0U) x -= 64;
    else if ((sprite->info & 0x00100000UL) != 0U) y -= 64;
    else if ((sprite->info & 0x00080000UL) != 0U) y += 32;
    else if ((sprite->info & 0x00400000UL) != 0U) x += 32;

    x >>= 6;
    y >>= 6;
    if (x < 0 || x >= 32 || y < 0 || y >= 32) return 0;
    *outTile = (uint16_t)(((uint32_t)y * 32U) + (uint32_t)x);
    return 1;
}

static uint16_t findBlocker(uint16_t tileIndex, uint16_t excluded) {
    uint32_t i;
    uint16_t best = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    uint16_t bestOrder = 0U;
    uint16_t state;
    uint16_t order;
    uint8_t type;

    for (i = 0U; i < topologyView.spriteCount; ++i) {
        if (i == excluded) continue;
        state = linkStateAt(i);
        if ((state & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tileIndex) continue;
        type = entityTypes[i];
        if (type != ESP_MAP_ENTITY_TYPE_ENEMY &&
            type != ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE) continue;
        order = linkOrderAt(i);
        if (best == ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE || order > bestOrder) {
            best = (uint16_t)i;
            bestOrder = order;
        }
    }
    return best;
}

static uint16_t findNextOnTile(uint16_t tileIndex, uint16_t belowOrder) {
    uint32_t i;
    uint16_t best = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    uint16_t bestOrder = 0U;
    uint16_t state;
    uint16_t order;

    for (i = 0U; i < topologyView.spriteCount; ++i) {
        state = linkStateAt(i);
        if ((state & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tileIndex) continue;
        order = linkOrderAt(i);
        if (order >= belowOrder) continue;
        if (best == ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE || order > bestOrder) {
            best = (uint16_t)i;
            bestOrder = order;
        }
    }
    return best;
}

static int blockerIsRandom(uint16_t spriteIndex) {
    uint16_t state;
    uint8_t subtype;

    if (spriteIndex == ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) return 0;
    state = linkStateAt(spriteIndex);
    if ((state & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) == 0U ||
        entityTypes[spriteIndex] != ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE) return 0;
    subtype = entitySubTypes[spriteIndex] & ENTITY_SUBTYPE_MASK;
    return subtype == ESP_MAP_ENTITY_SUBTYPE_CRATE;
}

static int removeBlocker(uint16_t spriteIndex,
                         uint8_t* removed,
                         uint8_t* noOp,
                         uint16_t* effectFlags) {
    uint16_t state;
    uint8_t type;

    if (spriteIndex == ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE ||
        removed == NULL || noOp == NULL || effectFlags == NULL) return 0;

    state = linkStateAt(spriteIndex);
    if ((state & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) == 0U) {
        ++(*noOp);
        return 1;
    }

    type = entityTypes[spriteIndex];
    if (type == ESP_MAP_ENTITY_TYPE_ENEMY) {
        /* Base topology consequence of Entity_died(): the enemy is unlinked
         * and its sprite enters the death frame. XP/sound/drop/AI side effects
         * remain explicitly deferred to later native gameplay owners. */
        visualStates[spriteIndex] =
            (uint8_t)((visualStates[spriteIndex] & 0xf0U) | 0x04U);
    }
    else if (type == ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE) {
        /* Deterministic destructibles reach Game_remove(), which hides and
         * unlinks the map sprite. RNG-dependent crates are rejected in SHOW
         * preflight before any mutation. */
        visualStates[spriteIndex] |= VISUAL_HIDDEN;
    }
    else {
        return 0;
    }

    state &= (uint16_t)~(ESP_MAP_SPRITE_TOPOLOGY_ALIVE |
                         ESP_MAP_SPRITE_TOPOLOGY_LINKED);
    setLinkState(spriteIndex, state);
    setLinkOrder(spriteIndex, 0U);
    ++(*removed);
    *effectFlags |= ESP_MAP_SHOW_EFFECT_REMOVE_BLOCKER |
                    ESP_MAP_SHOW_EFFECT_DEFER_BLOCKER_GAMEPLAY;
    return 1;
}

void EspMapSpriteTopology_reset(void) {
    typePrefixValid = 0U;
    if (topologyStorage != NULL) heap_caps_free(topologyStorage);
    topologyStorage = NULL;
    entityTypes = NULL;
    entitySubTypes = NULL;
    visualStates = NULL;
    linkStatesLE = NULL;
    linkOrdersLE = NULL;
    memset(&topologyView, 0, sizeof(topologyView));
}

int EspMapSpriteTopology_buildFromRuntime(
    const EspAssetPackEntry* entityDefsEntry) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint8_t defTypes[ENTITY_DEF_LOOKUP_LIMIT];
    uint8_t defSubTypes[ENTITY_DEF_LOOKUP_LIMIT];
    uint8_t header[2];
    uint8_t record[ENTITY_DEF_RECORD_BYTES];
    uint32_t defCount;
    uint32_t sourceBytes;
    uint32_t storageBytes;
    uint32_t i;
    uint16_t tileIndex;
    uint8_t* cursor;
    uint32_t lookup;
    EspMapSprite sprite;

    if (runtime == NULL || entityDefsEntry == NULL ||
        (entityDefsEntry->flags & ESP_ASSET_PACK_FLAG_DIRECTORY) != 0U ||
        !EspAssetPack_isOpen() || runtime->mapSpriteCount == 0U ||
        runtime->mapSpriteCount > UINT16_MAX ||
        !EspAssetPack_readRange(entityDefsEntry, 0U, header, sizeof(header))) {
        return 0;
    }

    defCount = readLe16(header);
    if (defCount == 0U || defCount > ENTITY_DEF_MAX_COUNT) return 0;
    sourceBytes = 2U + (defCount * ENTITY_DEF_RECORD_BYTES);
    if (sourceBytes > entityDefsEntry->size) return 0;

    memset(defTypes, 0xff, sizeof(defTypes));
    memset(defSubTypes, 0xff, sizeof(defSubTypes));
    for (i = 0U; i < defCount; ++i) {
        if (!EspAssetPack_readRange(entityDefsEntry,
                                    2U + (i * ENTITY_DEF_RECORD_BYTES),
                                    record, sizeof(record))) return 0;
        tileIndex = readLe16(record);
        if (tileIndex < ENTITY_DEF_LOOKUP_LIMIT &&
            defTypes[tileIndex] == 0xffU) {
            defTypes[tileIndex] = record[2];
            defSubTypes[tileIndex] = record[3] & ENTITY_SUBTYPE_MASK;
        }
    }

    typePrefixValid = 0U;
    storageBytes = runtime->mapSpriteCount * 7U;
    if (topologyStorage == NULL || topologyView.storageBytes != storageBytes) {
        if (topologyStorage != NULL) heap_caps_free(topologyStorage);
        topologyStorage =
            (uint8_t*)heap_caps_malloc(storageBytes, MALLOC_CAP_8BIT);
        if (topologyStorage == NULL) {
            EspMapSpriteTopology_reset();
            return 0;
        }
    }
    memset(topologyStorage, 0, storageBytes);
    memset(&topologyView, 0, sizeof(topologyView));

    cursor = topologyStorage;
    entityTypes = cursor;
    cursor += runtime->mapSpriteCount;
    entitySubTypes = cursor;
    cursor += runtime->mapSpriteCount;
    visualStates = cursor;
    cursor += runtime->mapSpriteCount;
    linkStatesLE = cursor;
    cursor += runtime->mapSpriteCount * 2U;
    linkOrdersLE = cursor;

    topologyView.storage = topologyStorage;
    topologyView.entityTypes = entityTypes;
    topologyView.entitySubTypes = entitySubTypes;
    topologyView.visualStates = visualStates;
    topologyView.linkStatesLE = linkStatesLE;
    topologyView.linkOrdersLE = linkOrdersLE;
    topologyView.spriteCount = runtime->mapSpriteCount;
    topologyView.storageBytes = storageBytes;
    topologyView.entityDefCount = defCount;
    topologyView.sourceArenaFNV1a = runtime->arenaFNV1a;

    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        if (!EspMapRuntime_getMapSprite(i, &sprite)) {
            EspMapSpriteTopology_reset();
            return 0;
        }
        entityTypes[i] = 0xffU;
        entitySubTypes[i] = 0xffU;
        if ((sprite.info & 0x01000000UL) != 0U) continue;

        lookup = sprite.info & 511U;
        if ((sprite.info & 0x00040000UL) != 0U) lookup += 305U;
        if (lookup < ENTITY_DEF_LOOKUP_LIMIT && defTypes[lookup] != 0xffU) {
            entityTypes[i] = defTypes[lookup];
            entitySubTypes[i] =
                (uint8_t)((defSubTypes[lookup] & ENTITY_SUBTYPE_MASK) |
                          ENTITY_SUBTYPE_HAS_DEF);
        }
        else if ((sprite.info & 0x00020000UL) != 0U) {
            entityTypes[i] = (uint8_t)(lookup == 216U ? 15U : 14U);
            entitySubTypes[i] = 0U;
        }
    }

    seedTypePrefix();
    if (!EspMapSpriteTopology_resetMutableFromRuntime()) {
        EspMapSpriteTopology_reset();
        return 0;
    }
    return 1;
}

int EspMapSpriteTopology_resetMutableFromRuntime(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    uint16_t state;
    uint16_t tile;
    uint16_t order = 0U;
    uint8_t type;
    uint8_t subtype;
    int hasDef;
    EspMapSprite sprite;

    if (topologyStorage == NULL || runtime == NULL ||
        topologyView.spriteCount != runtime->mapSpriteCount ||
        topologyView.storageBytes != runtime->mapSpriteCount * 7U) return 0;

    for (i = 0U; i < runtime->mapSpriteCount; ++i) {
        /* A fresh mutable reset must not replay a prior corpse projection. */
        setLinkState(i, (uint16_t)(linkStateAt(i) &
                     ~ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK));
        if (!EspMapRuntime_getMapSprite(i, &sprite)) return 0;
        visualStates[i] = (uint8_t)((sprite.info >> 9) & 0xffU);
        setLinkOrder(i, 0U);
        state = 0U;
        type = entityTypes[i];
        subtype = entitySubTypes[i] & ENTITY_SUBTYPE_MASK;
        hasDef = (entitySubTypes[i] & ENTITY_SUBTYPE_HAS_DEF) != 0U;

        if (type != 0xffU) {
            state |= ESP_MAP_SPRITE_TOPOLOGY_EXISTS;
            if (hasDef) state |= ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT;
            if (type == ESP_MAP_ENTITY_TYPE_ENEMY ||
                (type == ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE && subtype != 4U)) {
                state |= ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
            }
            if ((sprite.info & 0x00010000UL) == 0U) {
                if (!initialEntityTile(&sprite, &tile) || order == 0xffffU) {
                    return 0;
                }
                ++order;
                state |= ESP_MAP_SPRITE_TOPOLOGY_LINKED;
                state |= tile & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
                setLinkOrder(i, order);
            }
        }
        setLinkState(i, state);
    }

    topologyView.nextLinkOrder = order;
    refreshView();
    return 1;
}

int EspMapSpriteTopology_isReady(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    return topologyStorage != NULL && runtime != NULL &&
           topologyView.storage == topologyStorage &&
           topologyView.spriteCount == runtime->mapSpriteCount &&
           topologyView.storageBytes == runtime->mapSpriteCount * 7U;
}

const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) {
    return EspMapSpriteTopology_isReady() ? &topologyView : NULL;
}

static uint32_t monsterSnapshotFNV(
    const EspMapSpriteTopologyMonsterSnapshot* snapshot) {
    uint32_t hash = 2166136261U;
    uint32_t i;
    if (snapshot == NULL) return 0U;
    for (i = 0U; i < snapshot->count; ++i) {
        const EspMapSpriteTopologyMonsterRecord* record =
            &snapshot->records[i];
        hash = hashByte(hash, (uint8_t)(record->spriteIndex & 0xffU));
        hash = hashByte(hash,
                        (uint8_t)((record->spriteIndex >> 8) & 0xffU));
        hash = hashByte(hash, (uint8_t)(record->linkState & 0xffU));
        hash = hashByte(hash,
                        (uint8_t)((record->linkState >> 8) & 0xffU));
        hash = hashByte(hash, (uint8_t)(record->linkOrder & 0xffU));
        hash = hashByte(hash,
                        (uint8_t)((record->linkOrder >> 8) & 0xffU));
        hash = hashByte(hash, record->visualState);
    }
    hash = hashByte(hash, (uint8_t)(snapshot->nextLinkOrder & 0xffU));
    return hashByte(
        hash, (uint8_t)((snapshot->nextLinkOrder >> 8) & 0xffU));
}

int EspMapSpriteTopology_monsterSnapshotShapeValid(
    const EspMapSpriteTopologyMonsterSnapshot* snapshot,
    uint32_t expectedArenaFNV1a) {
    uint32_t i;
    const uint16_t allowed =
        ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK |
        ESP_MAP_SPRITE_TOPOLOGY_LINKED |
        ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT |
        ESP_MAP_SPRITE_TOPOLOGY_ALIVE |
        ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
        ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK;

    if (snapshot == NULL || expectedArenaFNV1a == 0U ||
        snapshot->sourceArenaFNV1a != expectedArenaFNV1a ||
        snapshot->stateFNV1a == 0U || snapshot->reserved0 != 0U ||
        snapshot->count > ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX ||
        snapshot->recordBytes != sizeof(EspMapSpriteTopologyMonsterRecord) ||
        monsterSnapshotFNV(snapshot) != snapshot->stateFNV1a) {
        return 0;
    }

    for (i = 0U; i < snapshot->count; ++i) {
        const EspMapSpriteTopologyMonsterRecord* record =
            &snapshot->records[i];
        if (record->reserved0 != 0U ||
            (i != 0U &&
             record->spriteIndex <= snapshot->records[i - 1U].spriteIndex) ||
            (record->linkState & (uint16_t)~allowed) != 0U ||
            (record->linkState & ESP_MAP_SPRITE_TOPOLOGY_EXISTS) == 0U) {
            return 0;
        }
        if ((record->linkState & ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK) != 0U &&
            ((record->linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                                   ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) != 0U ||
             (record->linkState & ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT) == 0U ||
             (record->visualState & 0x8fU) != 2U)) return 0;
        if ((record->linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U) {
            if (record->linkOrder == 0U ||
                record->linkOrder > snapshot->nextLinkOrder) {
                return 0;
            }
        }
        else if (record->linkOrder != 0U) {
            return 0;
        }
    }

    for (i = snapshot->count;
         i < ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX; ++i) {
        const uint8_t* bytes = (const uint8_t*)&snapshot->records[i];
        uint32_t j;
        for (j = 0U; j < sizeof(snapshot->records[i]); ++j) {
            if (bytes[j] != 0U) return 0;
        }
    }
    return 1;
}

int EspMapSpriteTopology_snapshotMonsters(
    EspMapSpriteTopologyMonsterSnapshot* outSnapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    uint16_t count = 0U;

    if (outSnapshot == NULL || runtime == NULL ||
        !EspMapSpriteTopology_isReady()) {
        return 0;
    }

    memset(outSnapshot, 0, sizeof(*outSnapshot));
    outSnapshot->sourceArenaFNV1a = runtime->arenaFNV1a;
    outSnapshot->recordBytes =
        (uint16_t)sizeof(EspMapSpriteTopologyMonsterRecord);
    outSnapshot->nextLinkOrder = topologyView.nextLinkOrder;

    for (i = 0U; i < topologyView.spriteCount; ++i) {
        EspMapSpriteTopologyMonsterRecord* record;
        const uint8_t type = entityTypes[i];
        if (type != ESP_MAP_ENTITY_TYPE_ENEMY &&
            type != ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE &&
            type != ESP_MAP_ENTITY_TYPE_HUMAN) {
            continue;
        }
        if (count >= ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX ||
            i > UINT16_MAX) {
            printf("[MAPCHECKPOINTTOPO] SNAPSHOT-FAILED reason=capacity tracked=%u cap=%u enemies=%u destructibles=%u humans=%u failClosed=yes\n",
                   (unsigned int)(count + 1U),
                   (unsigned int)ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX,
                   (unsigned int)topologyView.enemyCount,
                   (unsigned int)topologyView.destructibleCount,
                   (unsigned int)topologyView.humanCount);
            return 0;
        }
        record = &outSnapshot->records[count++];
        record->spriteIndex = (uint16_t)i;
        record->linkState = linkStateAt(i);
        record->linkOrder = linkOrderAt(i);
        record->visualState = visualStates[i];
    }
    outSnapshot->count = count;
    outSnapshot->stateFNV1a = monsterSnapshotFNV(outSnapshot);
    return EspMapSpriteTopology_monsterSnapshotShapeValid(
        outSnapshot, runtime->arenaFNV1a);
}

/* The marker is legal only on an original human and only for a matching
 * original opcode 34 at that sprite's immutable entity tile. Reject forged
 * checkpoints before the first topology write. */
static int corpseRecordMatchesSource(
    const EspMapSpriteTopologyMonsterRecord* record) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const uint32_t variant = record->linkState >>
                            ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT;
    EspMapSprite sprite;
    EspMapByteCode command;
    uint16_t tile;
    uint32_t i, operand;
    if (!variant) return 1;
    if (runtime == NULL ||
        entityTypes[record->spriteIndex] != ESP_MAP_ENTITY_TYPE_HUMAN ||
        (entitySubTypes[record->spriteIndex] & ENTITY_SUBTYPE_MASK) != 0U ||
        !EspMapRuntime_getMapSprite(record->spriteIndex, &sprite) ||
        !initialEntityTile(&sprite, &tile) ||
        tile != (record->linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK))
        return 0;
    operand = (uint32_t)tile | (2U << 10U) | ((16U + variant) << 13U);
    for (i = 0U; i < runtime->byteCodeCount; ++i) {
        if (!EspMapRuntime_getByteCode(i, &command)) return 0;
        if (command.id == ESP_MAP_OPCODE_CHANGE_SPRITE &&
            command.arg1 == operand) return 1;
    }
    return 0;
}

int EspMapSpriteTopology_restoreMonsterSnapshot(
    const EspMapSpriteTopologyMonsterSnapshot* snapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    uint32_t trackedCount;
    uint8_t fullScope;
    uint8_t legacyMonsterScope;
    uint8_t legacyEnemyOnly;

    if (runtime == NULL || !EspMapSpriteTopology_isReady() ||
        !EspMapSpriteTopology_monsterSnapshotShapeValid(
            snapshot, runtime->arenaFNV1a)) {
        return 0;
    }

    trackedCount = topologyView.enemyCount + topologyView.destructibleCount;
    fullScope = (uint8_t)(snapshot->count ==
                          trackedCount + topologyView.humanCount);
    legacyMonsterScope = (uint8_t)(fullScope == 0U &&
                                    snapshot->count == trackedCount);
    legacyEnemyOnly =
        (uint8_t)(fullScope == 0U && legacyMonsterScope == 0U &&
                  snapshot->count == topologyView.enemyCount);
    if (fullScope == 0U && legacyMonsterScope == 0U &&
        legacyEnemyOnly == 0U) return 0;

    /* Count alone does not establish that the record set is complete:
     * require each current map entity of the selected scope, in canonical
     * sprite order. Reject omissions/substitutions before the first write.
     * This works for old enemy-only/V9-V11 and new human-inclusive V11. */
    {
        uint32_t cursor = 0U;
        const uint16_t identityMask =
            ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
            ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT;

        for (i = 0U; i < topologyView.spriteCount; ++i) {
            const uint8_t type = entityTypes[i];
            const EspMapSpriteTopologyMonsterRecord* record;
            if (type != ESP_MAP_ENTITY_TYPE_ENEMY &&
                (legacyEnemyOnly != 0U ||
                 (type != ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE &&
                  (fullScope == 0U ||
                   type != ESP_MAP_ENTITY_TYPE_HUMAN)))) {
                continue;
            }
            if (cursor >= snapshot->count ||
                snapshot->records[cursor].spriteIndex != i) return 0;
            record = &snapshot->records[cursor++];
            if ((linkStateAt(i) & identityMask) !=
                (record->linkState & identityMask) ||
                !corpseRecordMatchesSource(record)) return 0;
        }
        if (cursor != snapshot->count) return 0;
    }

    for (i = 0U; i < snapshot->count; ++i) {
        const EspMapSpriteTopologyMonsterRecord* record =
            &snapshot->records[i];
        visualStates[record->spriteIndex] = record->visualState;
        setLinkState(record->spriteIndex, record->linkState);
        setLinkOrder(record->spriteIndex, record->linkOrder);
    }
    topologyView.nextLinkOrder = snapshot->nextLinkOrder;
    refreshView();

    for (i = 0U; i < snapshot->count; ++i) {
        const EspMapSpriteTopologyMonsterRecord* record =
            &snapshot->records[i];
        if (visualStates[record->spriteIndex] != record->visualState ||
            linkStateAt(record->spriteIndex) != record->linkState ||
            linkOrderAt(record->spriteIndex) != record->linkOrder) {
            return 0;
        }
    }
    if (topologyView.nextLinkOrder != snapshot->nextLinkOrder) return 0;

    if (fullScope != 0U) {
        EspMapSpriteTopologyMonsterSnapshot verify;
        if (!EspMapSpriteTopology_snapshotMonsters(&verify) ||
            verify.stateFNV1a != snapshot->stateFNV1a ||
            verify.count != snapshot->count) {
            return 0;
        }
    }

    if (fullScope == 0U && topologyView.humanCount != 0U) {
        printf("[MAPCHECKPOINTTOPO] LEGACY-HUMAN-GAP humans=%u oldScope=%s humanShowHide=not-restored-from-save warning=historical-human-state-missing\n",
               (unsigned int)topologyView.humanCount,
               legacyEnemyOnly != 0U ? "enemy-only" : "enemy+destructible");
    }
    printf("[MAPCHECKPOINTTOPO] RESTORE arena=%08x tracked=%u enemies=%u destructibles=%u humans=%u scope=%s nextOrder=%u stateFNV=%08x mutation=%s allocation=no\n",
           (unsigned int)snapshot->sourceArenaFNV1a,
           (unsigned int)snapshot->count,
           (unsigned int)topologyView.enemyCount,
           (unsigned int)topologyView.destructibleCount,
           (unsigned int)topologyView.humanCount,
           fullScope != 0U ? "enemy+destructible+human-v11" :
               (legacyMonsterScope != 0U ? "enemy+destructible-legacy-v11" :
                                            "enemy-only-legacy-v9"),
           (unsigned int)snapshot->nextLinkOrder,
           (unsigned int)snapshot->stateFNV1a,
           fullScope != 0U ? "tracked-topology-exact" :
               (legacyMonsterScope != 0U ? "enemy+destructible-exact+human-fresh" :
                                           "enemy-topology-exact+nonenemy-replay"));
    return 1;
}

int EspMapSpriteTopology_getVisualStateBase(uint32_t spriteIndex,
                                        uint8_t* outVisualState) {
    if (!EspMapSpriteTopology_isReady() || outVisualState == NULL ||
        spriteIndex >= topologyView.spriteCount) return 0;
    *outVisualState = visualStates[spriteIndex];
    return 1;
}

int EspMapSpriteTopology_getEntityBase(uint32_t spriteIndex,
                                   uint8_t* outType,
                                   uint8_t* outSubType,
                                   uint16_t* outLinkState,
                                   uint16_t* outLinkOrder) {
    if (!EspMapSpriteTopology_isReady() || spriteIndex >= topologyView.spriteCount ||
        outType == NULL || outSubType == NULL || outLinkState == NULL ||
        outLinkOrder == NULL) return 0;
    *outType = entityTypes[spriteIndex];
    *outSubType = entitySubTypes[spriteIndex] & ENTITY_SUBTYPE_MASK;
    *outLinkState = linkStateAt(spriteIndex);
    *outLinkOrder = linkOrderAt(spriteIndex);
    return 1;
}

int EspMapSpriteTopology_prepareRelink(uint16_t spriteIndex,
                                      uint16_t destTile,
                                      EspMapSpriteTopologyRelink* outRelink) {
    uint16_t state;
    uint16_t order;

    if (outRelink != NULL) memset(outRelink, 0, sizeof(*outRelink));
    if (!EspMapSpriteTopology_isReady() || outRelink == NULL ||
        spriteIndex >= topologyView.spriteCount ||
        destTile > ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK ||
        topologyView.nextLinkOrder == 0xffffU) {
        return 0;
    }

    state = linkStateAt(spriteIndex);
    order = linkOrderAt(spriteIndex);
    if ((state & (ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
                  ESP_MAP_SPRITE_TOPOLOGY_LINKED)) !=
            (ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
             ESP_MAP_SPRITE_TOPOLOGY_LINKED) ||
        order == 0U ||
        (state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) == destTile) {
        return 0;
    }

    outRelink->spriteIndex = spriteIndex;
    outRelink->sourceTile =
        (uint16_t)(state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
    outRelink->destTile = destTile;
    outRelink->linkStateBefore = state;
    outRelink->linkStateAfter =
        (uint16_t)((state & (uint16_t)~ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) |
                   destTile | ESP_MAP_SPRITE_TOPOLOGY_LINKED);
    outRelink->linkOrderBefore = order;
    outRelink->linkOrderAfter = (uint16_t)(topologyView.nextLinkOrder + 1U);
    outRelink->nextLinkOrderBefore = topologyView.nextLinkOrder;
    outRelink->nextLinkOrderAfter = outRelink->linkOrderAfter;
    return 1;
}

int EspMapSpriteTopology_commitPreparedRelink(
    const EspMapSpriteTopologyRelink* relink) {
    if (!EspMapSpriteTopology_isReady() || relink == NULL ||
        relink->spriteIndex >= topologyView.spriteCount ||
        relink->sourceTile == relink->destTile ||
        relink->destTile > ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK ||
        relink->nextLinkOrderAfter != relink->linkOrderAfter ||
        relink->nextLinkOrderAfter !=
            (uint16_t)(relink->nextLinkOrderBefore + 1U) ||
        topologyView.nextLinkOrder != relink->nextLinkOrderBefore ||
        linkStateAt(relink->spriteIndex) != relink->linkStateBefore ||
        linkOrderAt(relink->spriteIndex) != relink->linkOrderBefore) {
        return 0;
    }

    setLinkState(relink->spriteIndex, relink->linkStateAfter);
    setLinkOrder(relink->spriteIndex, relink->linkOrderAfter);
    topologyView.nextLinkOrder = relink->nextLinkOrderAfter;
    refreshRelinkView(relink->linkStateBefore, relink->linkStateAfter);
    return 1;
}

int EspMapSpriteTopology_rollbackPreparedRelink(
    const EspMapSpriteTopologyRelink* relink) {
    if (!EspMapSpriteTopology_isReady() || relink == NULL ||
        relink->spriteIndex >= topologyView.spriteCount ||
        topologyView.nextLinkOrder != relink->nextLinkOrderAfter ||
        linkStateAt(relink->spriteIndex) != relink->linkStateAfter ||
        linkOrderAt(relink->spriteIndex) != relink->linkOrderAfter) {
        return 0;
    }

    setLinkState(relink->spriteIndex, relink->linkStateBefore);
    setLinkOrder(relink->spriteIndex, relink->linkOrderBefore);
    topologyView.nextLinkOrder = relink->nextLinkOrderBefore;
    refreshRelinkView(relink->linkStateBefore, relink->linkStateAfter);
    return 1;
}

/* Hash the exact existing storage layout with a substituted order and
 * serial. Both preparation and rollback can authenticate their proposed
 * full image BEFORE writing a byte. Not a new persistent fingerprint. */
static uint32_t reinsertHash(uint16_t sprite,uint16_t order,uint16_t serial,uint8_t visual) {
    const uint32_t offset=(uint32_t)(linkOrdersLE-topologyStorage)+2U*sprite;
    const uint32_t vo=(uint32_t)(visualStates-topologyStorage)+sprite;
    uint32_t hash=hashStorageRange(2166136261U,0U,vo);
    hash=hashByte(hash,visual);
    hash=hashStorageRange(hash,vo+1U,offset);
    hash=hashByte(hash,(uint8_t)order);
    hash=hashByte(hash,(uint8_t)(order>>8U));
    hash=hashStorageRange(hash,offset+2U,topologyView.storageBytes);
    hash=hashByte(hash,(uint8_t)serial);
    return hashByte(hash,(uint8_t)(serial>>8U));
}
static int reinsertBase(uint16_t sprite,uint16_t tile) {
    const uint16_t required=ESP_MAP_SPRITE_TOPOLOGY_EXISTS|
        ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT|ESP_MAP_SPRITE_TOPOLOGY_LINKED|
        ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    if(!EspMapSpriteTopology_isReady()||sprite>=topologyView.spriteCount||
       tile>ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK||
       entityTypes[sprite]!=ESP_MAP_ENTITY_TYPE_ENEMY)return 0;
    uint16_t state=linkStateAt(sprite);
    return (state&required)==required&&!(state&ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)&&
           (state&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile&&
           linkOrderAt(sprite)!=0U&&linkOrderAt(sprite)<=topologyView.nextLinkOrder;
}
static uint8_t reinsertVisual(uint8_t before,uint8_t mode) {
    return mode==0U?before:(uint8_t)((before&0xf0U)|(mode==2U?VISUAL_HIDDEN:0U));
}
static int prepareReinsert(uint16_t spriteIndex,uint16_t tileIndex,uint8_t mode,
    EspMapSpriteTopologyMonsterReinsert* out) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!out||mode>2U||!runtime||!runtime->arenaFNV1a||
       !reinsertBase(spriteIndex,tileIndex)||topologyView.nextLinkOrder==UINT16_MAX)return 0;
    EspMapSpriteTopologyMonsterReinsert next={0};
    next.arenaFNV=runtime->arenaFNV1a;
    next.beforeFNV=topologyView.stateFNV1a;
    next.spriteIndex=spriteIndex;next.tileIndex=tileIndex;
    next.linkState=linkStateAt(spriteIndex);next.orderBefore=linkOrderAt(spriteIndex);
    next.serialBefore=topologyView.nextLinkOrder;
    next.serialAfter=(uint16_t)(next.serialBefore+1U);
    next.visualMode=mode;next.visualBefore=visualStates[spriteIndex];
    next.visualAfter=reinsertVisual(next.visualBefore,mode);
    next.afterFNV=reinsertHash(spriteIndex,next.serialAfter,next.serialAfter,next.visualAfter);
    *out=next;return 1;
}
int EspMapSpriteTopology_prepareMonsterReinsert(uint16_t spriteIndex,
    uint16_t tileIndex,EspMapSpriteTopologyMonsterReinsert* out) {
    return prepareReinsert(spriteIndex,tileIndex,0U,out);
}
int EspMapSpriteTopology_prepareMonsterRaiseReinsert(uint16_t spriteIndex,
    uint16_t tileIndex,uint8_t retainTrimHidden,EspMapSpriteTopologyMonsterReinsert* out) {
    if(retainTrimHidden>1U)return 0;
    return prepareReinsert(spriteIndex,tileIndex,(uint8_t)(1U+retainTrimHidden),out);
}
int EspMapSpriteTopology_commitMonsterReinsert(
    const EspMapSpriteTopologyMonsterReinsert* tx) {
    EspMapSpriteTopologyMonsterReinsert expected;
    if(!tx||tx->reserved||!prepareReinsert(tx->spriteIndex,tx->tileIndex,tx->visualMode,&expected)||
       tx->arenaFNV!=expected.arenaFNV||tx->beforeFNV!=expected.beforeFNV||
       tx->afterFNV!=expected.afterFNV||tx->linkState!=expected.linkState||
       tx->orderBefore!=expected.orderBefore||tx->serialBefore!=expected.serialBefore||
       tx->serialAfter!=expected.serialAfter||tx->visualBefore!=expected.visualBefore||
       tx->visualAfter!=expected.visualAfter)return 0;
    setLinkOrder(tx->spriteIndex,tx->serialAfter);
    topologyView.nextLinkOrder=tx->serialAfter;
    visualStates[tx->spriteIndex]=tx->visualAfter;
    refreshView();
    return 1;
}
int EspMapSpriteTopology_rollbackMonsterReinsert(
    const EspMapSpriteTopologyMonsterReinsert* tx) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!tx||!runtime||!tx->arenaFNV||runtime->arenaFNV1a!=tx->arenaFNV||
       !reinsertBase(tx->spriteIndex,tx->tileIndex)||
       tx->serialBefore==UINT16_MAX||!tx->orderBefore||tx->orderBefore>tx->serialBefore||
       tx->serialAfter!=(uint16_t)(tx->serialBefore+1U)||
       topologyView.nextLinkOrder!=tx->serialAfter||
       topologyView.stateFNV1a!=tx->afterFNV||
       linkStateAt(tx->spriteIndex)!=tx->linkState||linkOrderAt(tx->spriteIndex)!=tx->serialAfter||
       tx->reserved||tx->visualMode>2U||
       tx->visualAfter!=reinsertVisual(tx->visualBefore,tx->visualMode)||
       visualStates[tx->spriteIndex]!=tx->visualAfter||
       reinsertHash(tx->spriteIndex,tx->orderBefore,tx->serialBefore,tx->visualBefore)!=tx->beforeFNV)return 0;
    setLinkOrder(tx->spriteIndex,tx->orderBefore);
    topologyView.nextLinkOrder=tx->serialBefore;
    visualStates[tx->spriteIndex]=tx->visualBefore;
    refreshView();
    return 1;
}

_Static_assert(sizeof(EspMapSpriteTopologyBirthJournal)==44U,
               "subtype7 topology birth journal budget");

static int birthIdentity(uint32_t arena, uint16_t parent) {
    return EspMapSpriteTopology_isReady() && arena!=0U &&
        topologyView.sourceArenaFNV1a==arena &&
        EspMapRuntime_view()->arenaFNV1a==arena &&
        (uint32_t)parent+2U<topologyView.spriteCount &&
        entityTypes[parent]==ESP_MAP_ENTITY_TYPE_ENEMY &&
        (entitySubTypes[parent]&ENTITY_SUBTYPE_MASK)==7U &&
        entityTypes[parent+1U]==ESP_MAP_ENTITY_TYPE_ENEMY &&
        entityTypes[parent+2U]==ESP_MAP_ENTITY_TYPE_ENEMY &&
        (entitySubTypes[parent+1U]&ENTITY_SUBTYPE_MASK)==4U &&
        (entitySubTypes[parent+2U]&ENTITY_SUBTYPE_MASK)==4U;
}

static int birthTilesValid(uint16_t parent, uint16_t first, uint16_t second) {
    const uint16_t blocked=ESP_MAP_SPRITE_TOPOLOGY_BIRTH_BLOCKED;
    if (parent>1023U || (first!=blocked && first!=parent)) return 0;
    if (second==blocked) return 1;
    if (second>1023U) return 0;
    const int dx=(int)(second%32U)-(int)(parent%32U);
    const int dy=(int)(second/32U)-(int)(parent/32U);
    return ((dx==-1 || dx==1) && dy==0) ||
           ((dy==-1 || dy==1) && dx==0);
}

static EspMapSpriteTopologyMonsterRecord birthRow(uint16_t sprite) {
    const EspMapSpriteTopologyMonsterRecord row={
        sprite,linkStateAt(sprite),linkOrderAt(sprite),visualStates[sprite],0U};
    return row;
}

static int birthPristine(const EspMapSpriteTopologyMonsterRecord* row,
                         uint16_t sprite) {
    const uint16_t live=ESP_MAP_SPRITE_TOPOLOGY_EXISTS |
        ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT | ESP_MAP_SPRITE_TOPOLOGY_ALIVE;
    return row->spriteIndex==sprite && row->linkState==live &&
        row->linkOrder==0U && row->visualState==VISUAL_HIDDEN &&
        row->reserved0==0U;
}

static int birthRowsAfter(const EspMapSpriteTopologyBirthJournal* journal,
    EspMapSpriteTopologyMonsterRecord after[2],uint16_t* nextOrder) {
    const uint16_t blocked=ESP_MAP_SPRITE_TOPOLOGY_BIRTH_BLOCKED;
    const uint16_t tiles[2]={journal->firstTile,journal->secondTile};
    uint16_t order=journal->nextLinkOrderBefore;
    if (journal->reserved ||
        !birthTilesValid(journal->parentTile,tiles[0],tiles[1])) return 0;
    for (unsigned i=0U;i<2U;++i) {
        if (!birthPristine(&journal->before[i],
                (uint16_t)(journal->parentSprite+1U+i))) return 0;
        after[i]=journal->before[i];
        if (tiles[i]==blocked) continue;
        if (order==UINT16_MAX) return 0;
        after[i].linkState|=(uint16_t)(ESP_MAP_SPRITE_TOPOLOGY_LINKED|tiles[i]);
        after[i].linkOrder=++order;
        after[i].visualState&=(uint8_t)~VISUAL_HIDDEN;
    }
    *nextOrder=order;
    return 1;
}

static uint32_t birthSeal(const EspMapSpriteTopologyBirthJournal* journal) {
    const uint8_t* bytes=(const uint8_t*)journal;
    uint32_t hash=2166136261U;
    for (size_t i=0;i<offsetof(EspMapSpriteTopologyBirthJournal,seal);++i)
        hash=hashByte(hash,bytes[i]);
    return hash;
}

static void birthWrite(const EspMapSpriteTopologyMonsterRecord rows[2],
                       uint16_t order) {
    for (unsigned i=0U;i<2U;++i) {
        const uint16_t sprite=rows[i].spriteIndex;
        setLinkState(sprite,rows[i].linkState);
        setLinkOrder(sprite,rows[i].linkOrder);
        visualStates[sprite]=rows[i].visualState;
    }
    topologyView.nextLinkOrder=order;
    refreshView();
}

int EspMapSpriteTopology_publishSubtype7Children(
    uint16_t parentSprite,uint16_t currentParentTile,
    uint16_t firstTile,uint16_t secondTile,
    EspMapSpriteTopologyBirthJournal* out) {
    if (!out || !birthIdentity(topologyView.sourceArenaFNV1a,parentSprite))
        return 0;
    EspMapSpriteTopologyBirthJournal journal;
    EspMapSpriteTopologyMonsterRecord after[2];
    uint16_t order;
    memset(&journal,0,sizeof journal);
    journal.arenaFNV=topologyView.sourceArenaFNV1a;
    journal.beforeFNV=topologyView.stateFNV1a;
    journal.parentSprite=parentSprite;
    journal.parentTile=currentParentTile;
    journal.firstTile=firstTile;
    journal.secondTile=secondTile;
    journal.nextLinkOrderBefore=topologyView.nextLinkOrder;
    for (unsigned i=0U;i<2U;++i)
        journal.before[i]=birthRow((uint16_t)(parentSprite+1U+i));
    if (!birthRowsAfter(&journal,after,&order)) return 0;
    /* All refusals precede the first write. The blocked row is unchanged.
     * Like Game_linkEntity, the first admitted child gets the earlier order.
     * No activation here: the original renderer admits visibility later. */
    if (order!=journal.nextLinkOrderBefore) birthWrite(after,order);
    journal.afterFNV=topologyView.stateFNV1a;
    journal.seal=birthSeal(&journal);
    *out=journal;
    return 1;
}

int EspMapSpriteTopology_undoSubtype7Children(
    const EspMapSpriteTopologyBirthJournal* journal) {
    EspMapSpriteTopologyMonsterRecord after[2];
    uint16_t order;
    if (!journal || !birthIdentity(journal->arenaFNV,journal->parentSprite) ||
        journal->seal!=birthSeal(journal) ||
        topologyView.stateFNV1a!=journal->afterFNV ||
        !birthRowsAfter(journal,after,&order) ||
        topologyView.nextLinkOrder!=order) return 0;
    for (unsigned i=0U;i<2U;++i) {
        const EspMapSpriteTopologyMonsterRecord live=birthRow(after[i].spriteIndex);
        if (memcmp(&live,&after[i],sizeof live)!=0) return 0;
    }
    if (order!=journal->nextLinkOrderBefore)
        birthWrite(journal->before,journal->nextLinkOrderBefore);
    /* A false result after inverse means the enclosing transaction must
     * request recovery; do not continue gameplay on an unproven inverse. */
    return topologyView.stateFNV1a==journal->beforeFNV;
}

static EspMapSpriteTopologyStatus showCommand(
    const EspMapEventDescriptor* descriptor,
    uint32_t commandOffset,
    EspMapShowResult* outResult, int commit) {
    EspMapByteCode command;
    EspMapSprite sprite;
    uint32_t globalCommandIndex;
    uint32_t spriteIndex;
    uint16_t tileIndex;
    uint16_t blocker0;
    uint16_t blocker1 = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    uint16_t targetState;
    uint16_t blockerState;
    uint16_t effectFlags = 0U;
    uint8_t showFlags;
    uint8_t removed = 0U;
    uint8_t noOp = 0U;
    uint8_t hasEntity;

    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (!EspMapSpriteTopology_isReady()) return ESP_MAP_SPRITE_TOPOLOGY_NOT_READY;
    if (descriptor == NULL || outResult == NULL ||
        !descriptorIsCanonical(descriptor) ||
        commandOffset >= descriptor->commandCount || commandOffset > 0xffU ||
        !EspMapEvents_getCommand(descriptor, commandOffset, &command)) {
        return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
    }
    if (command.id != ESP_MAP_OPCODE_SHOW) {
        return ESP_MAP_SPRITE_TOPOLOGY_UNSUPPORTED;
    }

    globalCommandIndex =
        (uint32_t)descriptor->firstCommandIndex + commandOffset;
    spriteIndex = command.arg1 & 0xffffU;
    if (globalCommandIndex > 0xffffU ||
        spriteIndex >= topologyView.spriteCount ||
        !EspMapRuntime_getMapSprite(spriteIndex, &sprite) ||
        !rawSpriteTile(&sprite, &tileIndex)) {
        return ESP_MAP_SPRITE_TOPOLOGY_OUT_OF_RANGE;
    }

    targetState = linkStateAt(spriteIndex);
    /* Relinking a transformed corpse is not present in the original corpus.
     * Do not silently reinterpret its packed checkpoint marker as a live NPC. */
    if (targetState & ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)
        return ESP_MAP_SPRITE_TOPOLOGY_UNSUPPORTED;
    hasEntity = (uint8_t)((targetState &
                           ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT) != 0U);
    if (hasEntity != 0U &&
        (targetState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U) {
        return ESP_MAP_SPRITE_TOPOLOGY_TARGET_ALREADY_LINKED;
    }
    if (hasEntity != 0U && topologyView.nextLinkOrder == 0xffffU) {
        return ESP_MAP_SPRITE_TOPOLOGY_ORDER_EXHAUSTED;
    }

    blocker0 = findBlocker(tileIndex, ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE);
    if (blocker0 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        if (blockerIsRandom(blocker0)) {
            return ESP_MAP_SPRITE_TOPOLOGY_RANDOM_BLOCKER;
        }
        blockerState = linkStateAt(blocker0);
        if ((blockerState & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) != 0U) {
            blocker1 = findBlocker(tileIndex, blocker0);
        }
        else {
            /* Entity_died() no-ops, so the second lookup returns the same
             * still-linked blocker. */
            blocker1 = blocker0;
        }
        if (blocker1 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE &&
            blockerIsRandom(blocker1)) {
            return ESP_MAP_SPRITE_TOPOLOGY_RANDOM_BLOCKER;
        }
    }

    showFlags = (uint8_t)((command.arg1 >> 16) & 0xffU);
    outResult->sourceEventIndex = descriptor->eventIndex;
    outResult->globalCommandIndex = (uint16_t)globalCommandIndex;
    outResult->spriteIndex = (uint16_t)spriteIndex;
    outResult->tileIndex = tileIndex;
    outResult->blocker0SpriteIndex = blocker0;
    outResult->blocker1SpriteIndex = blocker1;
    outResult->sourceCommandOffset = (uint8_t)commandOffset;
    outResult->showFlags = showFlags;
    outResult->visualBefore = visualStates[spriteIndex];
    outResult->targetLinkStateBefore = targetState;
    outResult->targetLinkOrderBefore = linkOrderAt(spriteIndex);
    outResult->nextLinkOrderBefore = topologyView.nextLinkOrder;
    outResult->targetHasEntity = hasEntity;
    outResult->targetLinkedBefore =
        (uint8_t)((targetState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U);
    if (blocker0 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        outResult->blocker0VisualBefore = visualStates[blocker0];
        outResult->blocker0LinkStateBefore = linkStateAt(blocker0);
        outResult->blocker0LinkOrderBefore = linkOrderAt(blocker0);
    }
    if (blocker1 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        outResult->blocker1VisualBefore = visualStates[blocker1];
        outResult->blocker1LinkStateBefore = linkStateAt(blocker1);
        outResult->blocker1LinkOrderBefore = linkOrderAt(blocker1);
    }

    if (!commit) return ESP_MAP_SPRITE_TOPOLOGY_OK;

    visualStates[spriteIndex] =
        (uint8_t)((visualStates[spriteIndex] & 0x70U) | showFlags);
    outResult->visualAfter = visualStates[spriteIndex];
    effectFlags |= ESP_MAP_SHOW_EFFECT_VISUAL_STATE;

    if (blocker0 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        ++outResult->blockersFound;
        if (!removeBlocker(blocker0, &removed, &noOp, &effectFlags)) {
            return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
        }
    }
    if (blocker1 != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        ++outResult->blockersFound;
        if (!removeBlocker(blocker1, &removed, &noOp, &effectFlags)) {
            return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
        }
    }

    if (hasEntity != 0U) {
        ++topologyView.nextLinkOrder;
        targetState &= (uint16_t)~ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        targetState |= tileIndex;
        targetState |= ESP_MAP_SPRITE_TOPOLOGY_LINKED;
        setLinkState(spriteIndex, targetState);
        setLinkOrder(spriteIndex, topologyView.nextLinkOrder);
        effectFlags |= ESP_MAP_SHOW_EFFECT_LINK_TARGET;
    }

    outResult->blockersRemoved = removed;
    outResult->blockerNoops = noOp;
    outResult->targetLinkedAfter =
        (uint8_t)((linkStateAt(spriteIndex) &
                   ESP_MAP_SPRITE_TOPOLOGY_LINKED) != 0U);
    outResult->legacyReturnValue = 1U;
    outResult->removeCommandIfHandled =
        (uint8_t)((command.arg2 &
                   ESP_MAP_SPRITE_TOPOLOGY_COMMAND_FLAG_REMOVE) != 0U);
    outResult->effectFlags = effectFlags;
    refreshView();
    return ESP_MAP_SPRITE_TOPOLOGY_OK;
}

EspMapSpriteTopologyStatus EspMapSpriteTopology_applyShow(
    const EspMapEventDescriptor* descriptor, uint32_t offset, EspMapShowResult* result) {
    return showCommand(descriptor, offset, result, 1);
}

EspMapSpriteTopologyStatus EspMapSpriteTopology_previewShow(
    const EspMapEventDescriptor* descriptor, uint32_t offset, EspMapShowResult* result) {
    return showCommand(descriptor, offset, result, 0);
}

int EspMapSpriteTopology_rollbackShow(const EspMapShowResult* result) {
    if (!EspMapSpriteTopology_isReady() || result == NULL ||
        result->spriteIndex >= topologyView.spriteCount) {
        return 0;
    }

    visualStates[result->spriteIndex] = result->visualBefore;
    setLinkState(result->spriteIndex, result->targetLinkStateBefore);
    setLinkOrder(result->spriteIndex, result->targetLinkOrderBefore);

    if (result->blocker0SpriteIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        if (result->blocker0SpriteIndex >= topologyView.spriteCount) return 0;
        visualStates[result->blocker0SpriteIndex] =
            result->blocker0VisualBefore;
        setLinkState(result->blocker0SpriteIndex,
                     result->blocker0LinkStateBefore);
        setLinkOrder(result->blocker0SpriteIndex,
                     result->blocker0LinkOrderBefore);
    }
    if (result->blocker1SpriteIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        if (result->blocker1SpriteIndex >= topologyView.spriteCount) return 0;
        visualStates[result->blocker1SpriteIndex] =
            result->blocker1VisualBefore;
        setLinkState(result->blocker1SpriteIndex,
                     result->blocker1LinkStateBefore);
        setLinkOrder(result->blocker1SpriteIndex,
                     result->blocker1LinkOrderBefore);
    }

    topologyView.nextLinkOrder = result->nextLinkOrderBefore;
    refreshView();
    return visualStates[result->spriteIndex] == result->visualBefore &&
           linkStateAt(result->spriteIndex) ==
               result->targetLinkStateBefore &&
           linkOrderAt(result->spriteIndex) ==
               result->targetLinkOrderBefore &&
           topologyView.nextLinkOrder == result->nextLinkOrderBefore;
}

EspMapSpriteTopologyStatus EspMapSpriteTopology_applyHide(
    const EspMapEventDescriptor* descriptor,
    uint32_t commandOffset,
    EspMapHideResult* outResult) {
    EspMapByteCode command;
    uint32_t globalCommandIndex;
    uint32_t x;
    uint32_t y;
    uint16_t tileIndex = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    uint16_t current;
    uint16_t order;
    uint16_t state;
    uint16_t belowOrder = 0xffffU;
    uint8_t type;

    if (outResult != NULL) memset(outResult, 0, sizeof(*outResult));
    if (!EspMapSpriteTopology_isReady()) return ESP_MAP_SPRITE_TOPOLOGY_NOT_READY;
    if (descriptor == NULL || outResult == NULL ||
        !descriptorIsCanonical(descriptor) ||
        commandOffset >= descriptor->commandCount || commandOffset > 0xffU ||
        !EspMapEvents_getCommand(descriptor, commandOffset, &command)) {
        return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
    }
    if (command.id != ESP_MAP_OPCODE_HIDE) {
        return ESP_MAP_SPRITE_TOPOLOGY_UNSUPPORTED;
    }

    globalCommandIndex =
        (uint32_t)descriptor->firstCommandIndex + commandOffset;
    if (globalCommandIndex > 0xffffU) return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
    x = command.arg1 & 0xffU;
    y = (command.arg1 >> 8) & 0xffU;
    if (x < 32U && y < 32U) tileIndex = (uint16_t)((y * 32U) + x);

    outResult->sourceEventIndex = descriptor->eventIndex;
    outResult->globalCommandIndex = (uint16_t)globalCommandIndex;
    outResult->tileIndex = tileIndex;
    outResult->firstHiddenSpriteIndex = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    outResult->lastHiddenSpriteIndex = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    outResult->sourceCommandOffset = (uint8_t)commandOffset;
    outResult->tileX = (uint8_t)x;
    outResult->tileY = (uint8_t)y;
    outResult->legacyReturnValue = 1U;
    outResult->removeCommandIfHandled =
        (uint8_t)((command.arg2 &
                   ESP_MAP_SPRITE_TOPOLOGY_COMMAND_FLAG_REMOVE) != 0U);

    if (tileIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        for (;;) {
            current = findNextOnTile(tileIndex, belowOrder);
            if (current == ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) break;
            order = linkOrderAt(current);
            if (order == 0U) return ESP_MAP_SPRITE_TOPOLOGY_INVALID;
            belowOrder = order;
            type = entityTypes[current];
            if (type == ESP_MAP_ENTITY_TYPE_ENEMY) continue;

            state = linkStateAt(current);
            visualStates[current] |= VISUAL_HIDDEN;
            state &= (uint16_t)~ESP_MAP_SPRITE_TOPOLOGY_LINKED;
            setLinkState(current, state);
            setLinkOrder(current, 0U);
            if (outResult->hiddenEntityCount == 0U) {
                outResult->firstHiddenSpriteIndex = current;
            }
            outResult->lastHiddenSpriteIndex = current;
            ++outResult->hiddenEntityCount;
        }
    }

    if (outResult->hiddenEntityCount != 0U) {
        outResult->effectFlags = ESP_MAP_HIDE_EFFECT_VISUAL_STATE |
                                 ESP_MAP_HIDE_EFFECT_UNLINK;
    }
    refreshView();
    return ESP_MAP_SPRITE_TOPOLOGY_OK;
}


/* EV_CHANGESPRITE original corpus: all seventeen operands are a human
 * corpse variant 17/18/19, animation 2. Never change immutable definitions,
 * remove an enemy, or silently skip a non-human sprite entity. */
int EspMapSpriteTopology_prepareChangeSprite(
    const EspMapEventDescriptor* descriptor, uint32_t offset,
    EspMapChangeSpriteTransaction* out) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    EspMapByteCode command;
    uint32_t i, replacement, tile;
    uint16_t state, order;
    if (out != NULL) memset(out, 0, sizeof(*out));
    if (out == NULL || runtime == NULL || !EspMapSpriteTopology_isReady() ||
        !descriptorIsCanonical(descriptor) ||
        !EspMapEvents_getCommand(descriptor, offset, &command) ||
        command.id != ESP_MAP_OPCODE_CHANGE_SPRITE) return 0;
    replacement = command.arg1 >> 13U;
    if (replacement < 17U || replacement > 19U ||
        ((command.arg1 >> 10U) & 7U) != 2U) return 0;
    tile = command.arg1 & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
    out->arenaFNV = runtime->arenaFNV1a;
    out->beforeFNV = topologyView.stateFNV1a;
    out->spriteIndex = ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE;
    for (i = 0U; i < topologyView.spriteCount; ++i) {
        state = linkStateAt(i);
        if (!(state & ESP_MAP_SPRITE_TOPOLOGY_LINKED) ||
            (state & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tile ||
            entityTypes[i] == ESP_MAP_ENTITY_TYPE_ENEMY) continue;
        order = linkOrderAt(i);
        if (out->spriteIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE ||
            entityTypes[i] != ESP_MAP_ENTITY_TYPE_HUMAN ||
            (entitySubTypes[i] & ENTITY_SUBTYPE_MASK) != 0U ||
            !(state & ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT) ||
            !(state & ESP_MAP_SPRITE_TOPOLOGY_EXISTS) ||
            (state & (ESP_MAP_SPRITE_TOPOLOGY_ALIVE |
                      ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK)) ||
            (visualStates[i] & VISUAL_HIDDEN) || !order ||
            order > topologyView.nextLinkOrder) {
            memset(out, 0, sizeof(*out));
            return 0;
        }
        out->spriteIndex = (uint16_t)i;
        out->linkBefore = state;
        out->orderBefore = order;
        out->visualBefore = visualStates[i];
        out->visualAfter = (uint8_t)((visualStates[i] & 0x70U) | 2U);
        out->linkAfter = (uint16_t)((state & ~ESP_MAP_SPRITE_TOPOLOGY_LINKED) |
            ((replacement - 16U) << ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT));
    }
    return 1;
}

int EspMapSpriteTopology_commitChangeSprite(
    const EspMapEventDescriptor* descriptor, uint32_t offset,
    EspMapChangeSpriteTransaction* tx) {
    EspMapChangeSpriteTransaction current;
    if (tx == NULL || tx->committed ||
        !EspMapSpriteTopology_prepareChangeSprite(descriptor, offset, &current) ||
        memcmp(tx, &current, sizeof(current)) != 0) return 0;
    if (tx->spriteIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        visualStates[tx->spriteIndex] = tx->visualAfter;
        setLinkState(tx->spriteIndex, tx->linkAfter);
        setLinkOrder(tx->spriteIndex, 0U);
        refreshView();
    }
    tx->afterFNV = topologyView.stateFNV1a;
    tx->committed = 1U;
    return 1;
}

int EspMapSpriteTopology_rollbackChangeSprite(EspMapChangeSpriteTransaction* tx) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    if (tx == NULL || !tx->committed || !EspMapSpriteTopology_isReady() ||
        runtime == NULL || runtime->arenaFNV1a != tx->arenaFNV ||
        topologyView.stateFNV1a != tx->afterFNV) return 0;
    if (tx->spriteIndex != ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE) {
        if (tx->spriteIndex >= topologyView.spriteCount ||
            linkStateAt(tx->spriteIndex) != tx->linkAfter ||
            linkOrderAt(tx->spriteIndex) != 0U ||
            visualStates[tx->spriteIndex] != tx->visualAfter) return 0;
        visualStates[tx->spriteIndex] = tx->visualBefore;
        setLinkState(tx->spriteIndex, tx->linkBefore);
        setLinkOrder(tx->spriteIndex, tx->orderBefore);
        refreshView();
    }
    if (topologyView.stateFNV1a != tx->beforeFNV) return 0;
    tx->afterFNV = 0U;
    tx->committed = 0U;
    return 1;
}
