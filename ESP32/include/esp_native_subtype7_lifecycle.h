#ifndef DOOMRPG_ESP32_NATIVE_SUBTYPE7_LIFECYCLE_H
#define DOOMRPG_ESP32_NATIVE_SUBTYPE7_LIFECYCLE_H
#include "esp_native_subtype7_spawn.h"

/* Immutable authored identity only; never use projected renderer coordinates.
 * Children are existing subtype4 records at parentSprite+1/+2, not allocations. */
typedef struct {
    uint32_t info;
    uint16_t index, x, y;
    uint8_t type, subtype;
} EspNativeSubtype7AuthoredSprite;

#define ESP_NATIVE_SUBTYPE7_CONSUMED UINT8_C(1)
#define ESP_NATIVE_SUBTYPE7_FIRST_BLOCKED UINT8_C(2)
#define ESP_NATIVE_SUBTYPE7_SECOND_BLOCKED UINT8_C(4)

/* Pair-local lifecycle candidate. No child health, live tile, visibility, or
 * activation duplication. Blocked means failed first birth, not ordinary death.
 * A born child's subsequent death/revival cannot change these bits.
 * No runtime owner or checkpoint publication is installed by this header. */
typedef struct {
    uint32_t arenaFNV;
    uint16_t parentSprite;
    uint8_t parentDef, flags;
} EspNativeSubtype7PairState;

typedef struct {
    EspNativeSubtype7PairState next;
    EspNativeSubtype7SpawnPlan placement;
} EspNativeSubtype7FirstDeath;

static inline int EspNativeSubtype7Pair_valid(
    const EspNativeSubtype7PairState* s,uint32_t arenaFNV) {
    return s && arenaFNV && s->arenaFNV==arenaFNV &&
        s->parentSprite<UINT16_C(0xfffd) &&
        s->parentDef>=38U && s->parentDef<=40U &&
        (s->flags==0U || ((s->flags&1U) && s->flags<=7U));
}

/* Validate all three authored descriptors before assigning any state. */
static inline int EspNativeSubtype7Pair_init(
    uint32_t arenaFNV,const EspNativeSubtype7AuthoredSprite* parent,
    const EspNativeSubtype7AuthoredSprite* first,
    const EspNativeSubtype7AuthoredSprite* second,
    EspNativeSubtype7PairState* out) {
    if (!arenaFNV || !parent || !first || !second || !out ||
        parent->index>=UINT16_C(0xfffd) ||
        parent->type!=1U || parent->subtype!=7U ||
        parent->x>=2048U || parent->y>=2048U) return 0;
    const uint32_t key=parent->info&511U;
    if (key<38U || key>40U ||
        (parent->info!=key && parent->info!=(key|UINT32_C(0x10000)))) return 0;
    const EspNativeSubtype7AuthoredSprite* children[2]={first,second};
    for (unsigned i=0;i<2U;++i) {
        const EspNativeSubtype7AuthoredSprite* c=children[i];
        if (c->index!=(uint16_t)(parent->index+1U+i) ||
            c->type!=1U || c->subtype!=4U ||
            c->info!=((key-9U)|UINT32_C(0x10000)) ||
            c->x!=parent->x || c->y!=parent->y) return 0;
    }
    const EspNativeSubtype7PairState state={arenaFNV,parent->index,(uint8_t)key,0U};
    *out=state;
    return 1;
}

/* Prepare only. Root death/drop/unlink and all world/owner publication belong
 * to the enclosing transaction. On a repeat death retain the exact lifecycle
 * state, do not reconsider blocked births, and issue no occupancy query. */
static inline int EspNativeSubtype7Pair_prepareFirstDeath(
    const EspNativeSubtype7PairState* state,uint32_t arenaFNV,
    uint16_t currentParentTile,uint16_t playerTile,
    EspNativeSubtype7Occupancy query,void* context,
    EspNativeSubtype7FirstDeath* out) {
    if (!out || !EspNativeSubtype7Pair_valid(state,arenaFNV)) return 0;
    EspNativeSubtype7FirstDeath result;
    result.next=*state;
    if (!EspNativeSubtype7Spawn_prepare(currentParentTile,playerTile,
        (uint8_t)((state->flags&ESP_NATIVE_SUBTYPE7_CONSUMED)!=0U),
        query,context,&result.placement)) return 0;
    if (result.placement.consumeFirstDeath) {
        result.next.flags=ESP_NATIVE_SUBTYPE7_CONSUMED;
        if (result.placement.firstTile==ESP_NATIVE_SUBTYPE7_NO_TILE)
            result.next.flags|=ESP_NATIVE_SUBTYPE7_FIRST_BLOCKED;
        if (result.placement.secondTile==ESP_NATIVE_SUBTYPE7_NO_TILE)
            result.next.flags|=ESP_NATIVE_SUBTYPE7_SECOND_BLOCKED;
    }
    *out=result;
    return 1;
}
#endif
