#include "esp_native_subtype7_catalog.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"

_Static_assert(sizeof(EspNativeSubtype7CatalogRecord)==4U,"pair record size");
_Static_assert(sizeof(EspNativeSubtype7Catalog)==40U,"bounded map catalog size");

static EspNativeSubtype7PairState pairAt(const EspNativeSubtype7Catalog* c,
                                         unsigned i) {
    const EspNativeSubtype7CatalogRecord* r=&c->records[i];
    const EspNativeSubtype7PairState p={c->arenaFNV,r->parentSprite,r->parentDef,r->flags};
    return p;
}

int EspNativeSubtype7Catalog_valid(const EspNativeSubtype7Catalog* c,
                                  uint32_t arenaFNV) {
    if (!c || !arenaFNV || c->arenaFNV!=arenaFNV ||
        c->count>ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY) return 0;
    for (unsigned i=0;i<c->count;++i) {
        const EspNativeSubtype7PairState p=pairAt(c,i);
        if (!EspNativeSubtype7Pair_valid(&p,arenaFNV) ||
            (uint32_t)p.parentSprite+2U>=c->spriteCount ||
            (i && (uint32_t)c->records[i-1U].parentSprite+2U>=p.parentSprite))
            return 0;
    }
    for (unsigned i=c->count;i<ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY;++i)
        if (c->records[i].parentSprite || c->records[i].parentDef ||
            c->records[i].flags) return 0;
    return 1;
}

static int authored(uint16_t i,EspNativeSubtype7AuthoredSprite* out) {
    EspMapSprite s;
    uint8_t type,sub;
    uint16_t state,order;
    if (!EspMapRuntime_getMapSpriteBase(i,&s) ||
        !EspMapSpriteTopology_getEntityBase(i,&type,&sub,&state,&order))
        return 0;
    /* Only type/subtype are used: the mutable link/order values cannot
     * identify birth history or authored identity. */
    const EspNativeSubtype7AuthoredSprite a={s.info,i,s.x,s.y,type,sub};
    *out=a;
    return 1;
}

int EspNativeSubtype7Catalog_buildFromRuntime(EspNativeSubtype7Catalog* out) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    if (!out || !runtime || !top || !runtime->arenaFNV1a ||
        runtime->arenaFNV1a!=top->sourceArenaFNV1a ||
        runtime->mapSpriteCount!=top->spriteCount ||
        runtime->mapSpriteCount>UINT16_MAX) return 0;
    EspNativeSubtype7Catalog candidate={0};
    candidate.arenaFNV=runtime->arenaFNV1a;
    candidate.spriteCount=(uint16_t)runtime->mapSpriteCount;
    for (uint32_t i=0;i<runtime->mapSpriteCount;++i) {
        EspNativeSubtype7AuthoredSprite p,a,b;
        EspNativeSubtype7PairState pair;
        if (!authored((uint16_t)i,&p)) return 0;
        if (p.type!=1U || p.subtype!=7U) {
            /* Unambiguous authored parent keys must agree with the
             * topology definition prefix. Decorative sprites are excluded. */
            if (!(p.info&UINT32_C(0x01000000)) &&
                (p.info&511U)>=38U && (p.info&511U)<=40U &&
                !(p.info&UINT32_C(0x00040000))) return 0;
            continue;
        }
        if (candidate.count>=ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY ||
            i+2U>=runtime->mapSpriteCount ||
            !authored((uint16_t)(i+1U),&a) ||
            !authored((uint16_t)(i+2U),&b) ||
            !EspNativeSubtype7Pair_init(candidate.arenaFNV,&p,&a,&b,&pair))
            return 0;
        EspNativeSubtype7CatalogRecord* r=&candidate.records[candidate.count++];
        r->parentSprite=pair.parentSprite;
        r->parentDef=pair.parentDef;
        r->flags=pair.flags;
        i+=2U;
    }
    if (!EspNativeSubtype7Catalog_valid(&candidate,candidate.arenaFNV)) return 0;
    *out=candidate;
    return 1;
}

EspNativeSubtype7Role EspNativeSubtype7Catalog_find(
    const EspNativeSubtype7Catalog* c,uint32_t arenaFNV,uint16_t spriteIndex,
    EspNativeSubtype7PairState* out) {
    if (!out || !EspNativeSubtype7Catalog_valid(c,arenaFNV) ||
        spriteIndex>=c->spriteCount) return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
    for (unsigned i=0;i<c->count;++i) {
        const EspNativeSubtype7PairState p=pairAt(c,i);
        if (spriteIndex<p.parentSprite) break;
        const unsigned delta=(unsigned)(spriteIndex-p.parentSprite);
        if (delta<=2U) {
            *out=p;
            return (EspNativeSubtype7Role)(delta+1U);
        }
    }
    return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
}
