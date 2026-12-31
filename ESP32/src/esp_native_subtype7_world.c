#include "esp_native_subtype7_world.h"
#include "esp_map_line_topology_query.h"
#include "esp_map_runtime.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_projection_overlay.h"
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_common_life.h"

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

/* Resolve existing owners without triggering lazy admission. */
static int preparedViews(const EspNativeGameplayMonsterView** monsters,
    const EspNativeGameplayMonsterPositionView** positions) {
    const EspNativeGameplayMonsterView* m=EspNativeGameplayMonsterState_view();
    if (!m || !ready(m->sourceArenaFNV1a) ||
        !EspNativeGameplayMonsterPosition_borrow(m->sourceArenaFNV1a,positions)) return 0;
    *monsters=m;
    return 1;
}

EspNativeSubtype7JointResult EspNativeSubtype7World_stagePrepared(
    uint16_t parentSprite,uint16_t playerTile,
    EspNativeSubtype10Subtype7Journal* history,EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins,EspNativeSubtype7SpatialJournal* out) {
    const EspNativeGameplayMonsterView* monsters=NULL;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    if (!out || !origins || !preparedViews(&monsters,&positions) ||
        !EspNativeSubtype10World_canCompleteSubtype7Placement(history,parentSprite,
            monsters,positions,origins) ||
        EspNativeSubtype7BirthBatch_pending(births,parentSprite)!=1)
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    EspNativeSubtype7SpatialJournal staged;
    const EspNativeSubtype7JointResult result=EspNativeSubtype7World_publish(
        parentSprite,playerTile,&staged);
    if (result!=ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED) return result;
    const EspNativeSubtype10World* candidate=NULL;
    if (EspNativeSubtype10World_completeSubtype7Placement(history,parentSprite,
            staged.topology.firstTile==ESP_NATIVE_SUBTYPE7_NO_TILE,
            staged.topology.secondTile==ESP_NATIVE_SUBTYPE7_NO_TILE,
            monsters,positions,origins) &&
        EspNativeSubtype10World_borrowSubtype7Candidate(history,monsters,positions,
            origins,&candidate)) {
        EspNativeSubtype7CommonLife life={&candidate->lifecycle,
            &candidate->reservations,monsters,positions,origins};
        if (EspNativeSubtype7BirthBatch_record(births,&staged,
                EspNativeSubtype7CommonLife_read,&life)) {
            *out=staged;
            return ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED;
        }
    }
    if (EspNativeSubtype7Spatial_undo(&staged)!=ESP_NATIVE_SUBTYPE7_JOINT_RESTORED) {
        *out=staged;
        return ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
    }
    return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
}

/* One-to-one correspondence: every staged catalog change has a sealed
 * death receipt, and every new death of a catalog parent has a staged
 * catalog change. A generic batch may contain unrelated deaths. */
static int preparedCoverage(const EspNativeSubtype10Subtype7Journal* history,
    const EspNativeSubtype7BirthBatch* births,const EspNativeGameplayMonsterView* monsters) {
    if (!births || !EspNativeSubtype7Catalog_valid(&births->owner.before,history->arena) ||
        !EspNativeSubtype7Catalog_valid(&births->owner.after,history->arena) ||
        births->owner.before.count!=births->owner.after.count) return 0;
    for (unsigned i=0U;i<births->owner.before.count;++i) {
        const EspNativeSubtype7CatalogRecord* a=&births->owner.before.records[i];
        const EspNativeSubtype7CatalogRecord* b=&births->owner.after.records[i];
        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,a->parentSprite);
        if (ordinal<0 || a->parentSprite!=b->parentSprite || a->parentDef!=b->parentDef)
            return 0;
        const int staged=EspNativeSubtype10DeathOrigin_read(&history->stagedOrigins,
            (uint16_t)ordinal)==ESP_SUBTYPE10_DEATH_SPECIAL;
        if (staged!=(a->flags!=b->flags)) return 0;
    }
    for (uint16_t i=0U;i<monsters->count;++i) {
        if (EspNativeSubtype10DeathOrigin_read(&history->stagedOrigins,i)!=
                ESP_SUBTYPE10_DEATH_SPECIAL) continue;
        EspNativeSubtype7PairState state;
        if (EspNativeSubtype7Owner_find(history->arena,monsters->records[i].spriteIndex,&state)
                !=ESP_NATIVE_SUBTYPE7_ROLE_PARENT) {
            if (monsters->records[i].subtype==7U) return 0;
            continue;
        }
        if (EspNativeSubtype7Catalog_find(&births->owner.after,history->arena,
                monsters->records[i].spriteIndex,&state)!=ESP_NATIVE_SUBTYPE7_ROLE_PARENT ||
            !(state.flags&ESP_NATIVE_SUBTYPE7_CONSUMED)) return 0;
    }
    return 1;
}

int EspNativeSubtype7World_canCommitPrepared(
    EspNativeSubtype10Subtype7Journal* history,const EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins) {
    const EspNativeGameplayMonsterView* monsters=NULL;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const EspNativeSubtype10World* candidate=NULL;
    if (!origins || !preparedViews(&monsters,&positions) ||
        !EspNativeSubtype10World_borrowSubtype7Candidate(history,monsters,
            positions,origins,&candidate) || !preparedCoverage(history,births,monsters)) return 0;
    EspNativeSubtype7CommonLife life={&candidate->lifecycle,
        &candidate->reservations,monsters,positions,origins};
    return EspNativeSubtype7BirthBatch_canCommit(births,EspNativeSubtype7CommonLife_read,&life);
}

EspNativeSubtype7JointResult EspNativeSubtype7World_commitPrepared(
    EspNativeSubtype10Subtype7Journal* history,const EspNativeSubtype7BirthBatch* births,
    const EspNativeSubtype10DeathOrigins* origins) {
    const EspNativeGameplayMonsterView* monsters=NULL;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const EspNativeSubtype10World* candidate=NULL;
    if (!origins || !preparedViews(&monsters,&positions) ||
        !EspNativeSubtype10World_borrowSubtype7Candidate(history,monsters,
            positions,origins,&candidate) || !preparedCoverage(history,births,monsters))
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    EspNativeSubtype7CommonLife life={&candidate->lifecycle,
        &candidate->reservations,monsters,positions,origins};
    /* The catalog has its own exact revisioned inverse. Commit it while the
     * sealed common candidate is borrowed, then publish the common owner
     * before any observer can run. */
    if (!EspNativeSubtype7BirthBatch_commit(births,EspNativeSubtype7CommonLife_read,&life))
        return ESP_NATIVE_SUBTYPE7_JOINT_REFUSED;
    if (!EspNativeSubtype10World_commitSubtype7(history,monsters,positions,origins))
        return EspNativeSubtype7BirthBatch_rollback(births)?
            ESP_NATIVE_SUBTYPE7_JOINT_REFUSED:ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
    if (!EspNativeSubtype10World_finishSubtype7(history,monsters,positions,origins)) {
        /* External restore is the caller's responsibility; common inverse
         * refuses until that complete before-image is available. */
        (void)EspNativeSubtype7BirthBatch_rollback(births);
        return ESP_NATIVE_SUBTYPE7_JOINT_RECOVERY_REQUIRED;
    }
    return ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED;
}

/* V13 stores the SPECIAL origin and the persistent entity bits alongside
 * the complete roster. A living child with the historical gib bit was
 * blocked at first birth. A subsequently killed child must not be confused
 * with that case. No inference from HP, visibility, or current coordinates. */
int EspNativeSubtype7World_adoptCheckpoint(void) {
    EspNativeSubtype7Catalog image;
    if (!EspNativeSubtype7Owner_snapshot(&image)) return 0;
    if (!image.count) return 1;
    const EspNativeSubtype10World* history=EspNativeSubtype10World_view(image.arenaFNV);
    if (!history) return 0;
    if (!history->lifecycle.orderKnown) return 1;
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    const EspNativeSubtype10DeathOrigins* origins=
        EspNativeSubtype10World_quiescentDeathOrigins(image.arenaFNV);
    if (!monsters || !origins ||
        !EspNativeGameplayMonsterPosition_borrow(image.arenaFNV,&positions) ||
        !EspNativeSubtype10Reservations_valid(&history->reservations,&history->lifecycle,
            monsters,positions,origins)) return 0;
    for (unsigned i=0U;i<image.count;++i) {
        EspNativeSubtype7CatalogRecord* pair=&image.records[i];
        const int parent=EspNativeMonsterLifecycle_ordinal(monsters,pair->parentSprite);
        if (parent<0 || monsters->records[parent].subtype!=7U ||
            monsters->records[parent].defTile!=pair->parentDef) return 0;
        const int consumed=EspNativeSubtype10DeathOrigin_read(origins,(uint16_t)parent)
            ==ESP_SUBTYPE10_DEATH_SPECIAL;
        /* A consumed birth is witnessed by SPECIAL provenance, independent
         * of whether the already-selected drop roll awarded anything. */
        const EspNativeMonsterDropOnceState parentDrop=
            EspNativeMonsterDropOnce_raw(&history->lifecycle.drops,(uint16_t)parent);
        if (consumed && (monsters->records[parent].alive ||
            (parentDrop!=ESP_NATIVE_DROP_ONCE_SPENT &&
             parentDrop!=ESP_NATIVE_DROP_ONCE_AVAILABLE))) return 0;
        pair->flags=consumed?ESP_NATIVE_SUBTYPE7_CONSUMED:0U;
        for (unsigned k=1U;k<=2U;++k) {
            const int child=EspNativeMonsterLifecycle_ordinal(monsters,(uint16_t)(pair->parentSprite+k));
            if (child<0 || monsters->records[child].subtype!=4U) return 0;
            if (monsters->records[child].alive &&
                EspNativeMonsterLifecycle_gibHistory(&history->lifecycle,(uint16_t)child)) {
                if (!consumed || EspNativeMonsterLifecycle_activeIndex(&history->lifecycle,(uint16_t)child)>=0 ||
                    EspNativeMonsterDropOnce_raw(&history->lifecycle.drops,(uint16_t)child)
                        !=ESP_NATIVE_DROP_ONCE_AVAILABLE) return 0;
                pair->flags|=k==1U?ESP_NATIVE_SUBTYPE7_FIRST_BLOCKED:ESP_NATIVE_SUBTYPE7_SECOND_BLOCKED;
            }
        }
    }
    return EspNativeSubtype7Owner_restore(&image);
}
