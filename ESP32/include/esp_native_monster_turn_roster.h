#ifndef ESP_NATIVE_MONSTER_TURN_ROSTER_H
#define ESP_NATIVE_MONSTER_TURN_ROSTER_H

#include <stdint.h>
#include <string.h>

/* Turn-local receipt, owned by the sequencer across yields and attack
 * pauses. Capacity deliberately matches the currently admitted visibility
 * gate; this is neither a second map history nor a checkpoint image. */
#define ESP_NATIVE_MONSTER_TURN_ROSTER_MAX 64U
typedef enum EspNativeMonsterTurnRosterSource_e {
    ESP_NATIVE_MONSTER_TURN_ROSTER_NONE=0,
    ESP_NATIVE_MONSTER_TURN_ROSTER_GATE=1,
    ESP_NATIVE_MONSTER_TURN_ROSTER_WORLD=2
} EspNativeMonsterTurnRosterSource;

typedef struct EspNativeMonsterTurnRoster_s {
    uint32_t arena;
    uint16_t sprites[ESP_NATIVE_MONSTER_TURN_ROSTER_MAX];
    uint8_t eligible[(ESP_NATIVE_MONSTER_TURN_ROSTER_MAX+7U)/8U];
    uint8_t count, liveCount, source, reserved;
} EspNativeMonsterTurnRoster;

/* The compatibility receipt keeps the exact historical gate ordinals.
 * A WORLD receipt additionally certifies which slots were alive and active
 * at the start; dead historical slots remain holes, not reordered members.
 * A later death must still be checked in MonsterState before execution. */
static inline int EspNativeMonsterTurnRoster_get(
    const EspNativeMonsterTurnRoster* roster,uint32_t arena,uint32_t ordinal,
    uint16_t* sprite,int* eligible){
    if(!roster||!arena||roster->arena!=arena||!sprite||!eligible||
       roster->reserved||roster->count>ESP_NATIVE_MONSTER_TURN_ROSTER_MAX||
       roster->liveCount>roster->count||ordinal>=roster->count||
       (roster->source!=ESP_NATIVE_MONSTER_TURN_ROSTER_GATE&&
        roster->source!=ESP_NATIVE_MONSTER_TURN_ROSTER_WORLD)||
       roster->sprites[ordinal]>=1024U)return 0;
    *sprite=roster->sprites[ordinal];
    *eligible=(roster->eligible[ordinal>>3U]>>(ordinal&7U))&1U;
    return 1;
}

/* Gate fallback is an explicit, independently validated receipt, not a
 * synthetic reconstruction of missing world history. No partial output. */
static inline int EspNativeMonsterTurnRoster_fromGate(
    EspNativeMonsterTurnRoster* out,uint32_t arena,const uint16_t* sprites,uint32_t count){
    if(!out||!arena||count>ESP_NATIVE_MONSTER_TURN_ROSTER_MAX||
       (count&&!sprites))return 0;
    EspNativeMonsterTurnRoster next={0};
    next.arena=arena;next.count=next.liveCount=(uint8_t)count;
    next.source=ESP_NATIVE_MONSTER_TURN_ROSTER_GATE;
    for(uint32_t i=0U;i<count;++i){
        if(sprites[i]>=1024U)return 0;
        for(uint32_t j=0U;j<i;++j)if(sprites[j]==sprites[i])return 0;
        next.sprites[i]=sprites[i];
        next.eligible[i>>3U]|=(uint8_t)(1U<<(i&7U));
    }
    *out=next;
    return 1;
}

#endif
