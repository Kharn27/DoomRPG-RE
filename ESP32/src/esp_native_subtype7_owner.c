#include "esp_native_subtype7_owner.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include <string.h>

static EspNativeSubtype7Catalog owner;
static uint32_t revision;

static int advance(void) {
    if (revision==UINT32_MAX) return 0;
    ++revision;
    return 1;
}
void EspNativeSubtype7Owner_reset(void) {
    memset(&owner,0,sizeof owner);
    (void)advance(); /* Saturation is fail-closed, never reuse a token. */
}
static int ready(void) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    return runtime && top && runtime->arenaFNV1a==top->sourceArenaFNV1a &&
        runtime->mapSpriteCount==top->spriteCount &&
        runtime->mapSpriteCount==owner.spriteCount &&
        EspNativeSubtype7Catalog_valid(&owner,runtime->arenaFNV1a);
}
int EspNativeSubtype7Owner_admit(void) {
    if (owner.arenaFNV) return ready(); /* Never erase consumed births. */
    EspNativeSubtype7Catalog candidate;
    if (!EspNativeSubtype7Catalog_buildFromRuntime(&candidate) || !advance())
        return 0;
    owner=candidate;
    return 1;
}
int EspNativeSubtype7Owner_snapshot(EspNativeSubtype7Catalog* out) {
    if (!out || !ready()) return 0;
    *out=owner;
    return 1;
}
static int sameIdentity(const EspNativeSubtype7Catalog* image) {
    if (!EspNativeSubtype7Catalog_valid(image,owner.arenaFNV) ||
        image->spriteCount!=owner.spriteCount || image->count!=owner.count)
        return 0;
    for (unsigned i=0;i<owner.count;++i)
        if (image->records[i].parentSprite!=owner.records[i].parentSprite ||
            image->records[i].parentDef!=owner.records[i].parentDef) return 0;
    return 1;
}
int EspNativeSubtype7Owner_restore(const EspNativeSubtype7Catalog* image) {
    if (!ready() || !sameIdentity(image) || !advance()) return 0;
    owner=*image;
    return 1;
}

_Static_assert(sizeof(EspNativeSubtype7OwnerRestoreTransaction)==88U,
               "whole-catalog journal budget");
static uint32_t restoreHash(uint32_t hash,const void* bytes,size_t size) {
    const uint8_t* p=bytes;
    while (size--) hash=(hash^*p++)*UINT32_C(16777619);
    return hash;
}
static uint32_t restoreSeal(const EspNativeSubtype7OwnerRestoreTransaction* tx) {
    uint32_t h=restoreHash(UINT32_C(2166136261),&tx->revision,sizeof tx->revision);
    h=restoreHash(h,&tx->before,sizeof tx->before);
    return restoreHash(h,&tx->after,sizeof tx->after);
}
int EspNativeSubtype7Owner_prepareRestore(const EspNativeSubtype7Catalog* image,
    EspNativeSubtype7OwnerRestoreTransaction* out) {
    if (!out || !ready() || revision>UINT32_MAX-2U || !sameIdentity(image)) return 0;
    EspNativeSubtype7OwnerRestoreTransaction tx={0};
    tx.revision=revision;tx.before=owner;tx.after=*image;
    tx.seal=restoreSeal(&tx);
    *out=tx;
    return 1;
}
static int checkRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx,int undo) {
    if (!tx || !ready() || tx->revision>UINT32_MAX-2U ||
        revision!=tx->revision+(undo?1U:0U) || tx->seal!=restoreSeal(tx) ||
        !sameIdentity(&tx->before) || !sameIdentity(&tx->after)) return 0;
    return memcmp(&owner,undo?&tx->after:&tx->before,sizeof owner)==0;
}
int EspNativeSubtype7Owner_canCommitRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx) {
    return checkRestore(tx,0);
}
int EspNativeSubtype7Owner_commitRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx) {
    if (!checkRestore(tx,0) || !advance()) return 0;
    owner=tx->after;
    return 1;
}
int EspNativeSubtype7Owner_canRollbackRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx) {
    return checkRestore(tx,1);
}
int EspNativeSubtype7Owner_rollbackRestore(const EspNativeSubtype7OwnerRestoreTransaction* tx) {
    if (!checkRestore(tx,1) || !advance()) return 0;
    owner=tx->before;
    return 1;
}
static int recordIndex(uint16_t parentSprite) {
    for (unsigned i=0;i<owner.count;++i)
        if (owner.records[i].parentSprite==parentSprite) return (int)i;
    return -1;
}
static int samePair(const EspNativeSubtype7PairState* a,
                    const EspNativeSubtype7PairState* b) {
    return a->arenaFNV==b->arenaFNV && a->parentSprite==b->parentSprite &&
        a->parentDef==b->parentDef && a->flags==b->flags;
}
int EspNativeSubtype7Owner_prepare(uint16_t parentSprite,uint16_t parentTile,
    uint16_t playerTile,EspNativeSubtype7Occupancy query,void* context,
    EspNativeSubtype7OwnerTransaction* out) {
    if (!out || !ready() || revision>UINT32_MAX-2U) return 0;
    EspNativeSubtype7OwnerTransaction tx={0};
    EspNativeSubtype7FirstDeath plan;
    tx.revision=revision;
    if (EspNativeSubtype7Catalog_find(&owner,owner.arenaFNV,parentSprite,
        &tx.before)!=ESP_NATIVE_SUBTYPE7_ROLE_PARENT ||
        !EspNativeSubtype7Pair_prepareFirstDeath(&tx.before,owner.arenaFNV,
            parentTile,playerTile,query,context,&plan)) return 0;
    /* Occupancy callback is a read of staged world, not an owner writer. */
    if (!ready() || revision!=tx.revision) return 0;
    tx.after=plan.next;
    tx.placement=plan.placement;
    *out=tx;
    return 1;
}
static int validTransition(const EspNativeSubtype7OwnerTransaction* tx) {
    if (!tx || !EspNativeSubtype7Pair_valid(&tx->before,owner.arenaFNV) ||
        !EspNativeSubtype7Pair_valid(&tx->after,owner.arenaFNV) ||
        tx->before.parentSprite!=tx->after.parentSprite ||
        tx->before.parentDef!=tx->after.parentDef) return 0;
    const uint16_t a=tx->placement.firstTile,b=tx->placement.secondTile;
    const uint16_t none=ESP_NATIVE_SUBTYPE7_NO_TILE;
    if ((a!=none && a>=1024U) || (b!=none && b>=1024U) ||
        (a!=none && a==b)) return 0;
    if (tx->before.flags)
        return !tx->placement.consumeFirstDeath && a==none && b==none &&
            samePair(&tx->before,&tx->after);
    return tx->placement.consumeFirstDeath==1U &&
        tx->after.flags==(uint8_t)(1U|(a==none?2U:0U)|(b==none?4U:0U));
}
static int apply(const EspNativeSubtype7OwnerTransaction* tx,int undo) {
    if (!ready() || !validTransition(tx) ||
        tx->revision>UINT32_MAX-2U ||
        revision!=tx->revision+(undo?1U:0U)) return 0;
    const EspNativeSubtype7PairState* expected=undo?&tx->after:&tx->before;
    const EspNativeSubtype7PairState* next=undo?&tx->before:&tx->after;
    EspNativeSubtype7PairState actual;
    if (EspNativeSubtype7Catalog_find(&owner,owner.arenaFNV,
        expected->parentSprite,&actual)!=ESP_NATIVE_SUBTYPE7_ROLE_PARENT ||
        !samePair(&actual,expected)) return 0;
    const int i=recordIndex(expected->parentSprite);
    if (i<0 || !advance()) return 0;
    owner.records[i].flags=next->flags;
    return 1;
}
int EspNativeSubtype7Owner_commit(const EspNativeSubtype7OwnerTransaction* tx) {
    return apply(tx,0);
}
int EspNativeSubtype7Owner_rollback(const EspNativeSubtype7OwnerTransaction* tx) {
    return apply(tx,1);
}
