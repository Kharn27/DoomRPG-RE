/* Controlled owner/service fixture; production bodies are generated verbatim. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_player_view_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_projection_overlay.h"
#include "mutable_sprite_defines.inc"

#define COUNT 5U
#define MEMBER (ESP_MAP_SPRITE_TOPOLOGY_EXISTS | ESP_MAP_SPRITE_TOPOLOGY_LINKED | ESP_MAP_SPRITE_TOPOLOGY_ALIVE)
#define DRPG_LOGI(...) do { if (0) printf(__VA_ARGS__); } while (0)
#define DRPG_LOGD(...) DRPG_LOGI(__VA_ARGS__)
#define DRPG_LOGE(...) DRPG_LOGI(__VA_ARGS__)

static EspMapRuntimeView runtime;
static EspPlayerViewState playerView;
static EspMapSpriteTopologyView topologyView;
static uint8_t entityTypes[COUNT], entitySubTypes[COUNT];
static uint16_t links[COUNT], orders[COUNT];
static struct {
    uint8_t ready;
    uint32_t spriteCount;
    uint8_t removedBits[1];
} actionState;
static struct {
    EspNativeGameplayPlayerResourcesView view;
    uint8_t* consumedBits;
} resources;
static uint8_t consumedBits[1];

typedef struct {
    uint16_t spriteIndex, effectiveDefTile;
} CrateTransformRecord;
typedef struct {
    EspNativeGameplayCrateStateView view;
    CrateTransformRecord records[ESP_NATIVE_GAMEPLAY_CRATE_MAX_TRANSFORMS];
    uint8_t probeDone;
} CrateStateOwner;
static CrateStateOwner* crateState;

static EspNativeGameplayMonsterRecord records[3];
static EspNativeGameplayMonsterView monsterView;
static EspNativeGameplayPlayerState player;
static struct {
    EspNativeGameplayMonsterCombatView view;
    struct { uint8_t active; } pending;
    uint16_t deathSpriteIndex;
    uint8_t gib[COUNT], corpse[COUNT];
} combatOwner;
static uint8_t combatRollbackOwner[1]; /* log-only placeholder */
static int allocationFails, playerReady, monsterReady, catalogReady, runtimeReady;
static int probeOK, metadataFails;
static unsigned allocCalls, freeCalls, playerEnsures, painCalls, deathCalls, probeCalls;

static void* countedCalloc(size_t n, size_t size) {
    ++allocCalls;
    return allocationFails ? NULL : calloc(n, size);
}
static void countedFree(void* p) {
    ++freeCalls;
    free(p);
}
const EspMapRuntimeView* EspMapRuntime_view(void) {
    return runtimeReady ? &runtime : NULL;
}
const EspPlayerViewState* EspPlayerView_view(void) { return &playerView; }
int EspMapSpriteTopology_isReady(void) { return 1; }
static uint16_t linkStateAt(uint32_t i) { return links[i]; }
static uint16_t linkOrderAt(uint32_t i) { return orders[i]; }
int EspMapRuntime_getMapSpriteBase(uint32_t i, EspMapSprite* s) {
    if (i >= COUNT || s == NULL) return 0;
    memset(s, 0, sizeof(*s));
    s->info = 100U;
    return 1;
}
int EspEntityDefTypeCatalog_isReady(void) { return catalogReady; }
static const struct { uint8_t type, sub; } metadata[] = {
    {3U,23U}, {3U,22U}, {4U,25U}, {3U,21U},
    {6U,0U}, {6U,1U}, {6U,2U}, {6U,3U}, {6U,4U}
};
int EspEntityDefTypeCatalog_getMetadata(uint16_t tile, uint8_t* type,
                                       uint8_t* sub, int32_t* parm) {
    if (tile == 100U) {
        *type = 12U; *sub = 2U;
    } else if (tile >= 200U && tile < 209U && !metadataFails) {
        *type = metadata[tile - 200U].type; *sub = metadata[tile - 200U].sub;
    } else return 0;
    *parm = 0;
    return 1;
}
int EspEntityDefTypeCatalog_findTileIndex(uint8_t type, uint8_t sub,
                                         uint16_t* tile) {
    unsigned i;
    for (i = 0U; i < sizeof(metadata)/sizeof(metadata[0]); ++i) {
        if (type == metadata[i].type && sub == metadata[i].sub) {
            *tile = (uint16_t)(200U + i); return 1;
        }
    }
    return 0;
}
static int outcomeProbe(void) { ++probeCalls; return probeOK; }
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {
    return monsterReady && runtimeReady &&
           monsterView.sourceArenaFNV1a == runtime.arenaFNV1a ? &monsterView : NULL;
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t i) {
    unsigned j;
    for (j = 0U; j < monsterView.count; ++j)
        if (records[j].spriteIndex == i) return &records[j];
    return NULL;
}
int EspNativeGameplayPlayerState_ensure(void) { ++playerEnsures; return playerReady; }
const EspNativeGameplayPlayerState* EspNativeGameplayPlayerState_view(void) {
    return playerReady ? &player : NULL;
}
uint32_t EspNativeGameplayPlayerState_fingerprint(void) { return 0x1234U; }
static uint32_t currentMonsterFNV(void) { return 0x5678U; }
static void setGibbed(uint16_t i, int value) { assert(i < COUNT); combatOwner.gib[i] = (uint8_t)value; }
static void setCorpseReady(uint16_t i, int value) { assert(i < COUNT); combatOwner.corpse[i] = (uint8_t)value; }
/* Clock/presentation leaves are controlled, but the real sync decides when
 * to invoke them. Mutation is deliberate: this is not a pure-read oracle. */
static void expirePain(void) {
    ++painCalls; combatOwner.view.painSpriteIndex = MONSTER_NO_SPRITE;
}
static int promoteDeathIfDue(void) {
    ++deathCalls; combatOwner.deathSpriteIndex = MONSTER_NO_SPRITE; return 1;
}

#define calloc countedCalloc
#define free countedFree
#include "mutable_sprite_bodies.inc"
#undef calloc
#undef free

static void expect(uint32_t i, uint8_t type, uint8_t sub, uint16_t link, uint16_t order) {
    uint8_t t = 0xffU, s = 0xffU;
    uint16_t l = 0xffffU, o = 0xffffU;
    assert(EspMapSpriteTopology_getEntity(i, &t, &s, &l, &o));
    assert(t == type && s == sub && l == link && o == order);
}
static uint16_t absent(uint32_t i) {
    return (uint16_t)(links[i] & ~(ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                                   ESP_MAP_SPRITE_TOPOLOGY_ALIVE));
}
static void seed(void) {
    unsigned i;
    EspNativeGameplayCrateState_reset();
    memset(&runtime, 0, sizeof(runtime));
    memset(&playerView, 0, sizeof(playerView));
    memset(&topologyView, 0, sizeof(topologyView));
    memset(&resources, 0, sizeof(resources));
    memset(&actionState, 0, sizeof(actionState));
    memset(&combatOwner, 0, sizeof(combatOwner));
    memset(records, 0, sizeof(records));
    memset(&monsterView, 0, sizeof(monsterView));
    memset(&player, 0, sizeof(player));
    consumedBits[0] = 0U;
    runtime.arenaFNV1a = 0x1111U;
    runtime.mapSpriteCount = COUNT;
    playerView.active = 1U; playerView.targetMapId = 1U;
    topologyView.spriteCount = COUNT;
    actionState.ready = 1U; actionState.spriteCount = COUNT;
    resources.view.active = 1U; resources.view.spriteCount = COUNT;
    resources.view.sourceArenaFNV1a = runtime.arenaFNV1a;
    resources.consumedBits = consumedBits;
    entityTypes[0] = 12U; entitySubTypes[0] = 2U;
    entityTypes[1] = 1U; entitySubTypes[1] = 10U;
    entityTypes[2] = 1U; entitySubTypes[2] = 10U;
    entityTypes[3] = 1U; entitySubTypes[3] = 8U;
    entityTypes[4] = 6U; entitySubTypes[4] = 3U;
    for (i = 0U; i < COUNT; ++i) {
        entitySubTypes[i] |= 0x80U;
        links[i] = (uint16_t)(MEMBER | (26U + i)); orders[i] = (uint16_t)(i + 1U);
    }
    for (i = 0U; i < 3U; ++i) {
        records[i].spriteIndex = (uint16_t)(i + 1U);
        records[i].subtype = (uint8_t)(i == 2U ? 8U : 10U);
        records[i].alive = (uint8_t)(i == 0U);
    }
    monsterView.records = records; monsterView.count = 3U;
    monsterView.sourceArenaFNV1a = runtime.arenaFNV1a;
    playerReady = monsterReady = catalogReady = runtimeReady = probeOK = 1;
    allocationFails = metadataFails = 0;
    allocCalls = freeCalls = playerEnsures = painCalls = deathCalls = probeCalls = 0U;
}

int main(void) {
    uint16_t savedLinks[COUNT], savedOrders[COUNT];
    uint8_t savedTypes[COUNT], savedSubs[COUNT];
    EspNativeGameplayMonsterRecord savedMonsters[3];
    seed();
    memcpy(savedLinks, links, sizeof(links)); memcpy(savedOrders, orders, sizeof(orders));
    memcpy(savedTypes, entityTypes, sizeof(entityTypes)); memcpy(savedSubs, entitySubTypes, sizeof(entitySubTypes));
    memcpy(savedMonsters, records, sizeof(records));

    /* First read of an unrelated pickup allocates the real crate owner.
     * Second composition of that same crate owner does not allocate again. */
    assert(crateState == NULL);
    expect(4U, 6U, 3U, links[4], orders[4]);
    assert(crateState && allocCalls == 1U && probeCalls == 1U);
    assert(crateState->view.crateCount == 1U && playerEnsures == 0U);
    expect(4U, 6U, 3U, links[4], orders[4]);
    assert(allocCalls == 1U && probeCalls == 1U);

    /* Controlled transform record: actual applyEntity preserves membership
     * and order, changes definition and clears only ALIVE. */
    crateState->records[0].spriteIndex = 0U;
    crateState->records[0].effectiveDefTile = 200U;
    crateState->view.transformedCount = 1U;
    expect(0U, 3U, 23U, (uint16_t)(links[0] & ~ESP_MAP_SPRITE_TOPOLOGY_ALIVE), orders[0]);
    metadataFails = 1;
    {
        uint8_t t = 0xffU, s = 0xffU;
        uint16_t l = 0xffffU, o = 0xffffU;
        assert(!EspMapSpriteTopology_getEntity(0U, &t, &s, &l, &o));
        /* Public read is not failure-atomic: Base has already written outputs. */
        assert(t == 12U && s == 2U && l == links[0] && o == orders[0]);
    }
    metadataFails = 0;

    /* REMOVE and consumed are distinct overlay contracts. */
    actionState.removedBits[0] = 1U << 4;
    expect(4U, 6U, 3U, absent(4U), orders[4]);
    consumedBits[0] = 1U << 4;
    expect(4U, 6U, 3U, absent(4U), 0U);
    actionState.removedBits[0] = 0U;
    expect(4U, 6U, 3U, absent(4U), 0U);

    /* Stale arena: consumed is ignored, but an ActionEngine removed bit
     * has no local arena check. This fixture intentionally omits owner reset. */
    runtime.arenaFNV1a = 0x2222U;
    actionState.removedBits[0] = 1U << 4;
    expect(4U, 6U, 3U, absent(4U), orders[4]);
    assert(allocCalls == 2U && freeCalls == 1U && crateState->view.transformedCount == 0U);
    actionState.removedBits[0] = 0U;
    expect(4U, 6U, 3U, links[4], orders[4]);
    expect(0U, 12U, 2U, links[0], orders[0]);
    assert(!EspNativeGameplayPlayerResources_isConsumed(4U));

    /* Real syncOwner refuses a stale/absent owner or player, yet the public
     * getter succeeds with raw membership. The native resurrection provider
     * must not accept such a success as a certified occupied tile. */
    expect(2U, 1U, 10U, links[2], orders[2]);
    assert(combatOwner.view.active == 0U);
    monsterView.sourceArenaFNV1a = runtime.arenaFNV1a;
    playerReady = 0;
    expect(2U, 1U, 10U, links[2], orders[2]);
    assert(combatOwner.view.active == 0U && playerEnsures == 1U);

    playerReady = 1;
    expect(1U, 1U, 10U, links[1], orders[1]);
    assert(combatOwner.view.active == 1U && combatOwner.view.sourceArenaFNV1a == runtime.arenaFNV1a);
    assert(combatOwner.corpse[2] == 1U && combatOwner.gib[2] == 0U);
    assert(combatOwner.corpse[3] == 0U && combatOwner.gib[3] == 1U);
    assert(painCalls == 1U && deathCalls == 1U);
    expect(2U, 1U, 10U, absent(2U), 0U);
    expect(3U, 1U, 8U, absent(3U), 0U);
    assert(painCalls == 3U && deathCalls == 3U);
    combatOwner.view.painSpriteIndex = 1U;
    combatOwner.pending.active = 1U;
    expect(1U, 1U, 10U, links[1], orders[1]);
    assert(combatOwner.view.painSpriteIndex == MONSTER_NO_SPRITE);
    assert(painCalls == 4U && deathCalls == 3U);

    /* Composition never changed raw data or logical monster records here. */
    assert(!memcmp(savedLinks, links, sizeof(links)) && !memcmp(savedOrders, orders, sizeof(orders)));
    assert(!memcmp(savedTypes, entityTypes, sizeof(entityTypes)) && !memcmp(savedSubs, entitySubTypes, sizeof(entitySubTypes)));
    assert(!memcmp(savedMonsters, records, sizeof(records)));
    EspNativeGameplayCrateState_reset();

    /* Allocation failure is silently represented as no crate transform.
     * Both projection layers retry ensure; no owner is created. */
    seed(); allocationFails = 1;
    expect(0U, 12U, 2U, links[0], orders[0]);
    assert(crateState == NULL && allocCalls == 2U && freeCalls == 0U);

    /* Fatal initialized crate owner also yields a successful raw read. */
    seed(); probeOK = 0;
    expect(0U, 12U, 2U, links[0], orders[0]);
    assert(crateState && crateState->view.fatal && allocCalls == 1U && probeCalls == 1U);
    expect(0U, 12U, 2U, links[0], orders[0]);
    assert(allocCalls == 1U && probeCalls == 1U);
    EspNativeGameplayCrateState_reset();
    assert(crateState == NULL && freeCalls == 1U);
    puts("[SUBTYPE10-P3B-B4F-B1-OWNERS] PASS lazyCrate=observed staleConsumed=rejected staleRemoved=controlled syncMutation=observed rawOnOwnerFailure=observed rawBytes=unchanged");
    return 0;
}
