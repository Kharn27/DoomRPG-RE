#ifndef ESP_NATIVE_MONSTER_DROP_ONCE_H
#define ESP_NATIVE_MONSTER_DROP_ONCE_H

#include <stdint.h>
#include <string.h>
#include "esp_native_gameplay_monster_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Candidate permanent contract; not yet admitted into combat or SAVE.
 * Stable roster ordinal, never pool slot, tile, HP or visual state.
 * UNKNOWN is mandatory when an older checkpoint lacks historical evidence.
 * No RNG/PAK/heap access; caller draws one word before prepare, then owns
 * the complete combat/RNG/pool/history rollback and irreversible closure. */
typedef enum EspNativeMonsterDropOnceState_e {
    ESP_NATIVE_DROP_ONCE_UNKNOWN = 0,
    ESP_NATIVE_DROP_ONCE_AVAILABLE = 1,
    ESP_NATIVE_DROP_ONCE_SPENT = 2,
    ESP_NATIVE_DROP_ONCE_INVALID = 3
} EspNativeMonsterDropOnceState;

#define ESP_NATIVE_DROP_ONCE_BYTES ((ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT + 3U) / 4U)
typedef struct EspNativeMonsterDropOnce_s {
    uint32_t arena;
    uint32_t roster;
    uint16_t count;
    uint8_t bits[ESP_NATIVE_DROP_ONCE_BYTES];
    uint8_t reserved;
} EspNativeMonsterDropOnce;

typedef struct EspNativeMonsterDropOncePlan_s {
    uint32_t arena;
    uint32_t roster;
    uint32_t roll;
    uint16_t count;
    uint16_t ordinal;
    uint8_t subtype;
    uint8_t before;
    uint8_t after;
    uint8_t classify;
} EspNativeMonsterDropOncePlan;

static inline unsigned EspNativeMonsterDropOnce_raw(
    const EspNativeMonsterDropOnce* owner, uint16_t ordinal) {
    return (owner->bits[ordinal >> 2U] >> ((ordinal & 3U)*2U)) & 3U;
}

static inline void EspNativeMonsterDropOnce_write(
    EspNativeMonsterDropOnce* owner, uint16_t ordinal, unsigned state) {
    unsigned shift=(ordinal & 3U)*2U;
    uint8_t* p=&owner->bits[ordinal >> 2U];
    *p=(uint8_t)((*p & ~(3U << shift)) | (state << shift));
}

static inline int EspNativeMonsterDropOnce_matches(
    const EspNativeMonsterDropOnce* owner,uint32_t arena,uint32_t roster,uint16_t count) {
    return owner && arena && roster && count<=ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT &&
           owner->arena==arena && owner->roster==roster && owner->count==count &&
           !owner->reserved;
}

static inline int EspNativeMonsterDropOnce_shapeValid(
    const EspNativeMonsterDropOnce* owner,uint32_t arena,uint32_t roster,uint16_t count) {
    if(!EspNativeMonsterDropOnce_matches(owner,arena,roster,count))return 0;
    for(uint16_t i=0U;i<ESP_NATIVE_DROP_ONCE_BYTES*4U;++i){
        unsigned state=EspNativeMonsterDropOnce_raw(owner,i);
        if(i<count ? state==ESP_NATIVE_DROP_ONCE_INVALID : state!=0U)return 0;
    }
    return 1;
}

static inline int EspNativeMonsterDropOnce_init(
    EspNativeMonsterDropOnce* owner,uint32_t arena,uint32_t roster,uint16_t count,
    unsigned provenFresh) {
    if(!owner||!arena||!roster||count>ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT||provenFresh>1U)return 0;
    memset(owner,0,sizeof *owner);
    owner->arena=arena;owner->roster=roster;owner->count=count;
    if(provenFresh)for(uint16_t i=0U;i<count;++i)
        EspNativeMonsterDropOnce_write(owner,i,ESP_NATIVE_DROP_ONCE_AVAILABLE);
    return 1;
}

static inline EspNativeMonsterDropOnceState EspNativeMonsterDropOnce_read(
    const EspNativeMonsterDropOnce* owner,uint32_t arena,uint32_t roster,
    uint16_t count,uint16_t ordinal) {
    if(!EspNativeMonsterDropOnce_matches(owner,arena,roster,count)||ordinal>=count)
        return ESP_NATIVE_DROP_ONCE_INVALID;
    return (EspNativeMonsterDropOnceState)EspNativeMonsterDropOnce_raw(owner,ordinal);
}

/* Exact original gate. A qualifying roll spends the entitlement BEFORE
 * classification, even if the classifier returns NONE. Low rolls and the
 * three excluded families never spend it. Unknown high eligible rolls cannot
 * be safely decided and must fail closed in a resurrection transaction. */
static inline int EspNativeMonsterDropOnce_prepare(
    const EspNativeMonsterDropOnce* owner,uint32_t arena,uint32_t roster,
    uint16_t count,uint16_t ordinal,uint8_t subtype,uint32_t roll,
    EspNativeMonsterDropOncePlan* out) {
    EspNativeMonsterDropOnceState before=EspNativeMonsterDropOnce_read(owner,arena,roster,count,ordinal);
    if(!out||subtype>=14U||before==ESP_NATIVE_DROP_ONCE_INVALID)return 0;
    EspNativeMonsterDropOncePlan p={0};
    p.arena=arena;p.roster=roster;p.count=count;p.ordinal=ordinal;
    p.subtype=subtype;p.roll=roll;p.before=(uint8_t)before;p.after=p.before;
    if(subtype!=1U&&subtype!=12U&&subtype!=13U&&(roll&255U)>=51U){
        if(before==ESP_NATIVE_DROP_ONCE_UNKNOWN)return 0;
        if(before==ESP_NATIVE_DROP_ONCE_AVAILABLE){
            p.classify=1U;p.after=ESP_NATIVE_DROP_ONCE_SPENT;
        }
    }
    *out=p;
    return 1;
}

/* Re-derive the decision from current identity/state. The enclosing combat
 * transaction must commit any physical spawn at most once and restore both
 * snapshots on failure. No-op plans are intentionally idempotent. */
static inline int EspNativeMonsterDropOnce_commit(
    EspNativeMonsterDropOnce* owner,const EspNativeMonsterDropOncePlan* p,
    uint32_t arena,uint32_t roster,uint16_t count) {
    EspNativeMonsterDropOncePlan expected;
    if(!p||!EspNativeMonsterDropOnce_prepare(owner,arena,roster,count,p->ordinal,
                                             p->subtype,p->roll,&expected))return 0;
    if(p->arena!=expected.arena||p->roster!=expected.roster||p->count!=expected.count||
       p->before!=expected.before||p->after!=expected.after||p->classify!=expected.classify)return 0;
    EspNativeMonsterDropOnce_write(owner,p->ordinal,p->after);
    return 1;
}

static inline int EspNativeMonsterDropOnce_restore(
    EspNativeMonsterDropOnce* owner,const EspNativeMonsterDropOnce* snapshot,
    uint32_t arena,uint32_t roster,uint16_t count) {
    if(!owner||!EspNativeMonsterDropOnce_shapeValid(snapshot,arena,roster,count))return 0;
    *owner=*snapshot;
    return 1;
}

#ifdef __cplusplus
}
#endif
#endif
