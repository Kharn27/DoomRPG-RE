#ifndef DOOMRPG_ESP32_MAP_SPRITE_TOPOLOGY_H
#define DOOMRPG_ESP32_MAP_SPRITE_TOPOLOGY_H

#include <stdint.h>

#include "esp_asset_pack.h"
#include "esp_map_events.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_MAP_OPCODE_SHOW 7U
#define ESP_MAP_OPCODE_HIDE 18U
#define ESP_MAP_OPCODE_CHANGE_SPRITE 34U
#define ESP_MAP_SPRITE_TOPOLOGY_COMMAND_FLAG_REMOVE 0x00000200UL

#define ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE 0xffffU
#define ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK 0x03ffU
#define ESP_MAP_SPRITE_TOPOLOGY_LINKED 0x0400U
#define ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT 0x0800U
#define ESP_MAP_SPRITE_TOPOLOGY_ALIVE 0x1000U
#define ESP_MAP_SPRITE_TOPOLOGY_EXISTS 0x2000U
/* Original human corpse replacement tiles 17..19, encoded as 1..3.
 * These formerly unused linkState bits are part of the topology FNV and
 * human-inclusive V11 checkpoint. No extra per-sprite storage. */
#define ESP_MAP_SPRITE_TOPOLOGY_CORPSE_MASK 0xc000U
#define ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT 14U

#define ESP_MAP_SHOW_EFFECT_VISUAL_STATE 0x0001U
#define ESP_MAP_SHOW_EFFECT_REMOVE_BLOCKER 0x0002U
#define ESP_MAP_SHOW_EFFECT_LINK_TARGET 0x0004U
#define ESP_MAP_SHOW_EFFECT_DEFER_BLOCKER_GAMEPLAY 0x0008U

#define ESP_MAP_HIDE_EFFECT_VISUAL_STATE 0x01U
#define ESP_MAP_HIDE_EFFECT_UNLINK 0x02U

#define ESP_MAP_ENTITY_TYPE_ENEMY 1U
#define ESP_MAP_ENTITY_TYPE_HUMAN 2U
#define ESP_MAP_ENTITY_TYPE_DESTRUCTIBLE 12U
#define ESP_MAP_ENTITY_SUBTYPE_CRATE 2U

/*
 * Historical V9/V11 snapshot layout: fixed 100 x 8-byte records + 16-byte
 * header (816 bytes on disk). New V11 writes also include entity type 2
 * (humans): EV_HIDE/SHOW must survive SAVE/LOAD without reviving old NPCs.
 * Older V9/V10/V11 records without humans remain readable but are lossy for
 * this family. Over-capacity maps fail closed; Sector 5 (#380) is separate.
 */
#define ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX 100U

typedef enum EspMapSpriteTopologyStatus_e {
    ESP_MAP_SPRITE_TOPOLOGY_INVALID = 0,
    ESP_MAP_SPRITE_TOPOLOGY_UNSUPPORTED = 1,
    ESP_MAP_SPRITE_TOPOLOGY_NOT_READY = 2,
    ESP_MAP_SPRITE_TOPOLOGY_OUT_OF_RANGE = 3,
    ESP_MAP_SPRITE_TOPOLOGY_TARGET_ALREADY_LINKED = 4,
    ESP_MAP_SPRITE_TOPOLOGY_RANDOM_BLOCKER = 5,
    ESP_MAP_SPRITE_TOPOLOGY_ORDER_EXHAUSTED = 6,
    ESP_MAP_SPRITE_TOPOLOGY_OK = 7
} EspMapSpriteTopologyStatus;

typedef struct EspMapSpriteTopologyView_s {
    const uint8_t* storage;
    const uint8_t* entityTypes;
    const uint8_t* entitySubTypes;
    const uint8_t* visualStates;
    const uint8_t* linkStatesLE;
    const uint8_t* linkOrdersLE;
    uint32_t spriteCount;
    uint32_t storageBytes;
    uint32_t stateFNV1a;
    uint32_t entityDefCount;
    uint32_t entityCount;
    uint32_t linkedCount;
    uint32_t hiddenCount;
    uint32_t enemyCount;
    uint32_t humanCount;
    uint32_t destructibleCount;
    uint16_t nextLinkOrder;
    /* Immutable definition prefix provenance; not part of topology wire/FNV. */
    uint32_t sourceArenaFNV1a;
} EspMapSpriteTopologyView;

typedef struct EspMapSpriteTopologyMonsterRecord_s {
    uint16_t spriteIndex;
    uint16_t linkState;
    uint16_t linkOrder;
    uint8_t visualState;
    uint8_t reserved0;
} EspMapSpriteTopologyMonsterRecord;

/*
 * Historical type name retained to keep the V9 record layout/API stable.
 * New V11 scope covers enemy + destructible + human (type 2), while the
 * exact 816-byte record and original V9/V11 old-scope decoding remain intact.
 */
typedef struct EspMapSpriteTopologyMonsterSnapshot_s {
    uint32_t sourceArenaFNV1a;
    uint32_t stateFNV1a;
    uint16_t count;
    uint16_t recordBytes;
    uint16_t nextLinkOrder;
    uint16_t reserved0;
    EspMapSpriteTopologyMonsterRecord
        records[ESP_MAP_SPRITE_TOPOLOGY_MONSTER_SNAPSHOT_MAX];
} EspMapSpriteTopologyMonsterSnapshot;

typedef struct EspMapSpriteTopologyRelink_s {
    uint16_t spriteIndex;
    uint16_t sourceTile;
    uint16_t destTile;
    uint16_t linkStateBefore;
    uint16_t linkStateAfter;
    uint16_t linkOrderBefore;
    uint16_t linkOrderAfter;
    uint16_t nextLinkOrderBefore;
    uint16_t nextLinkOrderAfter;
} EspMapSpriteTopologyRelink;

typedef struct EspMapShowResult_s {
    uint16_t sourceEventIndex;
    uint16_t globalCommandIndex;
    uint16_t spriteIndex;
    uint16_t tileIndex;
    uint16_t blocker0SpriteIndex;
    uint16_t blocker1SpriteIndex;
    uint16_t effectFlags;
    uint16_t targetLinkStateBefore;
    uint16_t targetLinkOrderBefore;
    uint16_t nextLinkOrderBefore;
    uint16_t blocker0LinkStateBefore;
    uint16_t blocker0LinkOrderBefore;
    uint16_t blocker1LinkStateBefore;
    uint16_t blocker1LinkOrderBefore;
    uint8_t sourceCommandOffset;
    uint8_t showFlags;
    uint8_t visualBefore;
    uint8_t visualAfter;
    uint8_t blocker0VisualBefore;
    uint8_t blocker1VisualBefore;
    uint8_t blockersFound;
    uint8_t blockersRemoved;
    uint8_t blockerNoops;
    uint8_t targetHasEntity;
    uint8_t targetLinkedBefore;
    uint8_t targetLinkedAfter;
    uint8_t legacyReturnValue;
    uint8_t removeCommandIfHandled;
} EspMapShowResult;

/* Caller-owned compare-and-swap undo, one original linked NPC per command.
 * The legacy successful empty-tile case uses spriteIndex=NO_SPRITE. */
typedef struct EspMapChangeSpriteTransaction_s {
    uint32_t arenaFNV;
    uint32_t beforeFNV;
    uint32_t afterFNV;
    uint16_t spriteIndex;
    uint16_t linkBefore;
    uint16_t orderBefore;
    uint16_t linkAfter;
    uint8_t visualBefore;
    uint8_t visualAfter;
    uint8_t committed;
    uint8_t reserved;
} EspMapChangeSpriteTransaction;

typedef struct EspMapHideResult_s {
    uint16_t sourceEventIndex;
    uint16_t globalCommandIndex;
    uint16_t tileIndex;
    uint16_t firstHiddenSpriteIndex;
    uint16_t lastHiddenSpriteIndex;
    uint16_t hiddenEntityCount;
    uint8_t sourceCommandOffset;
    uint8_t tileX;
    uint8_t tileY;
    uint8_t legacyReturnValue;
    uint8_t removeCommandIfHandled;
    uint8_t effectFlags;
} EspMapHideResult;

/*
 * Build a compact native map-sprite/entity-topology owner from the resident
 * immutable map plus /entities.db. The caller owns PAK open/close. The owner
 * deliberately contains no Entity_t pointers, monster/AI state, Render objects
 * or 1024-entry pointer database.
 */
void EspMapSpriteTopology_reset(void);
int EspMapSpriteTopology_buildFromRuntime(const EspAssetPackEntry* entityDefsEntry);
int EspMapSpriteTopology_resetMutableFromRuntime(void);
int EspMapSpriteTopology_isReady(void);
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void);

/*
 * Exact pointer-free topology checkpoint for enemies, destructibles and
 * humans (type 2) on new V11 SAVEs. Accept historical records that omit the
 * human family, but report their irreversible coverage gap on LOAD. Other
 * non-monster entity families are not represented here. No layout/ABI growth.
 */
int EspMapSpriteTopology_snapshotMonsters(
    EspMapSpriteTopologyMonsterSnapshot* outSnapshot);
int EspMapSpriteTopology_monsterSnapshotShapeValid(
    const EspMapSpriteTopologyMonsterSnapshot* snapshot,
    uint32_t expectedArenaFNV1a);
int EspMapSpriteTopology_restoreMonsterSnapshot(
    const EspMapSpriteTopologyMonsterSnapshot* snapshot);

/* Canonical map-local topology getters. Read only the compact owner, without
 * action, resource, crate or monster projection; no allocation or mutation.
 * These Base leaves are deliberately used only by the ActionEngine layer. */
int EspMapSpriteTopology_getVisualStateBase(uint32_t spriteIndex,
                                            uint8_t* outVisualState);
int EspMapSpriteTopology_getEntityBase(uint32_t spriteIndex,
                                       uint8_t* outType,
                                       uint8_t* outSubType,
                                       uint16_t* outLinkState,
                                       uint16_t* outLinkOrder);
/* Public read is the existing composed ActionEngine -> resource/crate ->
 * monster-liveness and pain/death projection, now called directly (RC20).
 * The immutable BSP and mutable topology owner are never rewritten. */
int EspMapSpriteTopology_getVisualState(uint32_t spriteIndex,
                                        uint8_t* outVisualState);
int EspMapSpriteTopology_getEntity(uint32_t spriteIndex,
                                   uint8_t* outType,
                                   uint8_t* outSubType,
                                   uint16_t* outLinkState,
                                   uint16_t* outLinkOrder);

/*
 * Transactional equivalent of legacy Game_unlinkEntity()+Game_linkEntity().
 * Prepare is side-effect free. Commit moves one already-linked entity to the
 * destination tile and allocates the next compact link order; rollback restores
 * both the exact entity link state/order and the global nextLinkOrder counter.
 */
int EspMapSpriteTopology_prepareRelink(uint16_t spriteIndex,
                                      uint16_t destTile,
                                      EspMapSpriteTopologyRelink* outRelink);
int EspMapSpriteTopology_commitPreparedRelink(
    const EspMapSpriteTopologyRelink* relink);
int EspMapSpriteTopology_rollbackPreparedRelink(
    const EspMapSpriteTopologyRelink* relink);

/* Same-tile monster reinsert for the resurrection coordinator. Death
 * currently masks LINKED|ALIVE in the composed read, leaving the raw
 * linked record intact. Allocate a new link order without moving it.
 * The caller authenticates death/reservation/occupancy and holds the
 * serialized world journal. No public projection, allocation or SAVE
 * layout change. Prepare leaves output untouched on rejection. */
typedef struct EspMapSpriteTopologyMonsterReinsert_s {
    uint32_t arenaFNV, beforeFNV, afterFNV;
    uint16_t spriteIndex, tileIndex, linkState, orderBefore;
    uint16_t serialBefore, serialAfter;
    uint8_t visualBefore, visualAfter, visualMode, reserved;
} EspMapSpriteTopologyMonsterReinsert;

int EspMapSpriteTopology_prepareMonsterReinsert(uint16_t spriteIndex,
    uint16_t tileIndex, EspMapSpriteTopologyMonsterReinsert* out);
/* Weapon18: clear the pose, preserve raw hide, and transfer a prior
 * trim hide into the canonical visual owner. Entity gib history remains
 * independent of this sprite flag. Caller authenticates stage2. */
int EspMapSpriteTopology_prepareMonsterRaiseReinsert(uint16_t spriteIndex,
    uint16_t tileIndex, uint8_t retainTrimHidden, EspMapSpriteTopologyMonsterReinsert* out);
int EspMapSpriteTopology_commitMonsterReinsert(
    const EspMapSpriteTopologyMonsterReinsert* tx);
int EspMapSpriteTopology_rollbackMonsterReinsert(
    const EspMapSpriteTopologyMonsterReinsert* tx);

/* Subtype7 first-birth spatial leaf. Caller has validated the authored pair,
 * current parent position, post-unlink/post-DROP occupancy, and enclosing
 * lifecycle/position transaction. This is NOT a generic SHOW or activation.
 * A blocked child (0xffff) retains its exact hidden/unlinked ALIVE row.
 * Journal is caller-owned; distinct journals unwind in reverse order.
 * Hold the serialized map-session window: no topology epoch/ABA protection.
 * No owner admission, renderer call, allocation, SD or RNG. */
#define ESP_MAP_SPRITE_TOPOLOGY_BIRTH_BLOCKED 0xffffU
typedef struct EspMapSpriteTopologyBirthJournal_s {
    uint32_t arenaFNV, beforeFNV, afterFNV;
    uint16_t parentSprite, parentTile, firstTile, secondTile;
    uint16_t nextLinkOrderBefore, reserved;
    EspMapSpriteTopologyMonsterRecord before[2];
    uint32_t seal;
} EspMapSpriteTopologyBirthJournal;

int EspMapSpriteTopology_publishSubtype7Children(
    uint16_t parentSprite, uint16_t currentParentTile,
    uint16_t firstTile, uint16_t secondTile,
    EspMapSpriteTopologyBirthJournal* out);
int EspMapSpriteTopology_undoSubtype7Children(
    const EspMapSpriteTopologyBirthJournal* journal);

/* Opcode 34: original human->corpse family (tile17..19, anim2).
 * Preparation does not mutate, commit revalidates canonical command and
 * exact topology, rollback rejects stale arena/state. Other families and
 * multiple nonenemy targets fail closed. Script REMOVE belongs to caller. */
int EspMapSpriteTopology_prepareChangeSprite(
    const EspMapEventDescriptor* descriptor, uint32_t offset,
    EspMapChangeSpriteTransaction* out);
int EspMapSpriteTopology_commitChangeSprite(
    const EspMapEventDescriptor* descriptor, uint32_t offset,
    EspMapChangeSpriteTransaction* tx);
int EspMapSpriteTopology_rollbackChangeSprite(EspMapChangeSpriteTransaction* tx);

/* Execute the existing sprite/entity-topology families. */
EspMapSpriteTopologyStatus EspMapSpriteTopology_applyShow(
    const EspMapEventDescriptor* descriptor,
    uint32_t commandOffset,
    EspMapShowResult* outResult);

/* Same admission checks as applyShow, without any topology/visual/RNG writes.
 * Conservative against the current topology, not a speculative future world. */
EspMapSpriteTopologyStatus EspMapSpriteTopology_previewShow(
    const EspMapEventDescriptor* descriptor, uint32_t commandOffset,
    EspMapShowResult* outResult);

/* Exact inverse of one successful applyShow(), used by the MOVE/render
 * transaction when the destination frame cannot commit. */
int EspMapSpriteTopology_rollbackShow(const EspMapShowResult* result);

EspMapSpriteTopologyStatus EspMapSpriteTopology_applyHide(
    const EspMapEventDescriptor* descriptor,
    uint32_t commandOffset,
    EspMapHideResult* outResult);

#ifdef __cplusplus
}
#endif

#endif
