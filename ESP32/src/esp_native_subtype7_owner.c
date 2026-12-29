#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_birth_batch.h"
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
EspNativeSubtype7Role EspNativeSubtype7Owner_find(uint32_t arena,uint16_t sprite,
    EspNativeSubtype7PairState* out) {
    if (!out || !ready() || arena!=owner.arenaFNV) return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
    return EspNativeSubtype7Catalog_find(&owner,arena,sprite,out);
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

_Static_assert(sizeof(EspNativeSubtype7BirthBatch)==88U,"birth batch receipt budget");

static int batchShape(const EspNativeSubtype7BirthBatch* batch) {
    if (!batch || !sameIdentity(&batch->owner.before) ||
        !sameIdentity(&batch->owner.after)) return 0;
    for (unsigned i=0U;i<batch->owner.before.count;++i) {
        const uint8_t before=batch->owner.before.records[i].flags;
        const uint8_t after=batch->owner.after.records[i].flags;
        if (before!=after && (before || !(after&ESP_NATIVE_SUBTYPE7_CONSUMED)))
            return 0;
    }
    return 1;
}

int EspNativeSubtype7BirthBatch_begin(EspNativeSubtype7BirthBatch* batch) {
    return batch && EspNativeSubtype7Owner_prepareRestore(&owner,&batch->owner);
}

int EspNativeSubtype7BirthBatch_pending(const EspNativeSubtype7BirthBatch* batch,
    uint16_t parentSprite) {
    if (!batch || !checkRestore(&batch->owner,0) || !batchShape(batch)) return -1;
    const int i=recordIndex(parentSprite);
    return i<0?-1:batch->owner.after.records[i].flags?0:1;
}

static int birthFacts(uint32_t arena,const EspNativeSubtype7CatalogRecord* pair,
    unsigned role,EspNativeSubtype7LifeRead read,void* context,
    EspNativeSubtype7LifeFacts* out) {
    const uint16_t sprite=(uint16_t)(pair->parentSprite+role);
    const EspNativeGameplayMonsterView* view=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprite);
    EspNativeSubtype7LifeFacts f={0};
    if (!read || !view || view->sourceArenaFNV1a!=arena || !m ||
        m->defTile!=(uint16_t)(pair->parentDef-(role?9U:0U)) ||
        m->subtype!=(role?4U:7U) || m->alive>1U ||
        read(context,arena,sprite,&f)!=1 ||
        f.fate<ESP_NATIVE_SUBTYPE7_FATE_LIVE || f.fate>ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH ||
        f.entityGib>1U || f.active>1U || f.inactive>1U ||
        f.reserved>1U || f.dropAvailable>1U || f.active+f.inactive!=1U ||
        (m->alive!=0U)!=(f.fate==ESP_NATIVE_SUBTYPE7_FATE_LIVE) ||
        (f.active && !m->alive) ||
        (f.fate==ESP_NATIVE_SUBTYPE7_FATE_CORPSE && f.entityGib) ||
        (f.fate==ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH && !f.entityGib))
        return 0;
    *out=f;
    return 1;
}

static int batchPair(uint32_t arena,const EspNativeSubtype7CatalogRecord* pair,
    int immediate,EspNativeSubtype7LifeRead read,void* context) {
    for (unsigned role=0U;role<3U;++role) {
        EspNativeSubtype7LifeFacts f;
        if (!birthFacts(arena,pair,role,read,context,&f)) return 0;
        if (!role) {
            /* The first death has actually occurred. DROP-ONCE may remain
             * AVAILABLE on a low roll, so never infer its spent state. */
            if (f.fate==ESP_NATIVE_SUBTYPE7_FATE_LIVE || !f.inactive || f.reserved)
                return 0;
            continue;
        }
        const int blocked=(pair->flags&(1U<<role))!=0U;
        if (blocked || immediate) {
            if (f.fate!=ESP_NATIVE_SUBTYPE7_FATE_LIVE || f.active || !f.inactive ||
                f.reserved || !f.dropAvailable || f.entityGib!=(unsigned)blocked)
                return 0;
        }
        if (blocked && !EspNativeSubtype7Spatial_pristineChild(arena,
                    (uint16_t)(pair->parentSprite+role))) return 0;
        /* A successful child may have died in a later radial hit. Its
         * birth history is monotone, not reconstructed from final HP/pose. */
    }
    return 1;
}

int EspNativeSubtype7BirthBatch_record(EspNativeSubtype7BirthBatch* batch,
    const EspNativeSubtype7SpatialJournal* spatial,EspNativeSubtype7LifeRead read,void* context) {
    if (!spatial || !read ||
        EspNativeSubtype7BirthBatch_pending(batch,spatial->topology.parentSprite)!=1 ||
        spatial->topology.arenaFNV!=batch->owner.before.arenaFNV ||
        !EspNativeSubtype7Spatial_isPublished(spatial)) return 0;
    const int i=recordIndex(spatial->topology.parentSprite);
    EspNativeSubtype7CatalogRecord candidate=batch->owner.after.records[i];
    candidate.flags=(uint8_t)(ESP_NATIVE_SUBTYPE7_CONSUMED |
        (spatial->topology.firstTile==ESP_NATIVE_SUBTYPE7_NO_TILE?ESP_NATIVE_SUBTYPE7_FIRST_BLOCKED:0U) |
        (spatial->topology.secondTile==ESP_NATIVE_SUBTYPE7_NO_TILE?ESP_NATIVE_SUBTYPE7_SECOND_BLOCKED:0U));
    if (!batchPair(batch->owner.before.arenaFNV,&candidate,1,read,context) ||
        !checkRestore(&batch->owner,0) || !EspNativeSubtype7Spatial_isPublished(spatial))
        return 0;
    batch->owner.after.records[i]=candidate;
    batch->owner.seal=restoreSeal(&batch->owner);
    return 1;
}

int EspNativeSubtype7BirthBatch_canCommit(const EspNativeSubtype7BirthBatch* batch,
    EspNativeSubtype7LifeRead read,void* context) {
    unsigned changed=0U;
    if (!batch || !read || !checkRestore(&batch->owner,0) || !batchShape(batch))
        return 0;
    for (unsigned i=0U;i<batch->owner.after.count;++i) {
        if (batch->owner.after.records[i].flags==batch->owner.before.records[i].flags)
            continue;
        if (!batchPair(batch->owner.before.arenaFNV,&batch->owner.after.records[i],
                0,read,context)) return 0;
        ++changed;
    }
    return changed!=0U && EspNativeSubtype7Owner_canCommitRestore(&batch->owner);
}

int EspNativeSubtype7BirthBatch_commit(const EspNativeSubtype7BirthBatch* batch,
    EspNativeSubtype7LifeRead read,void* context) {
    return EspNativeSubtype7BirthBatch_canCommit(batch,read,context) &&
        EspNativeSubtype7Owner_commitRestore(&batch->owner);
}

int EspNativeSubtype7BirthBatch_rollback(const EspNativeSubtype7BirthBatch* batch) {
    return batch && batchShape(batch) && EspNativeSubtype7Owner_rollbackRestore(&batch->owner);
}
