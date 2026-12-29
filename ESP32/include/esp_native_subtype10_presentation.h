#ifndef ESP_NATIVE_SUBTYPE10_PRESENTATION_H
#define ESP_NATIVE_SUBTYPE10_PRESENTATION_H

#include "esp_native_subtype10_close.h"

/* Candidate map-scoped sight winner; empty is all zero. A sprite may be
 * offered again after resurrection, independently of first-visible history.
 * No resident slot installed yet. Selection only, no sound playback or RNG. */
typedef struct EspNativeSubtype10SightCandidate_s {
    uint32_t arena;
    uint16_t sprite;
    uint8_t subtype, mType;
} EspNativeSubtype10SightCandidate;

/* Serialized boundary owned by MonsterCombat, with actual death provenance
 * and presentation leases. Caller supplies settled lifecycle, claims and
 * producer/consumer views, stable clock/projection and a free intent slot.
 * No observer/yield until caller hands off HUD/facing and resumes turns.
 * Sight is offered within the same private closure; offerSight is cleared
 * from the outgoing effect to prevent duplicate offers. No actual sight
 * consumer or installed owner yet. */
EspNativeSubtype10CloseResult EspNativeGameplayMonsterCombat_closeSubtype10(
    EspNativeSubtype10Pending* pending,const EspNativeGameplayMonsterTurnView* turn,
    EspNativeGameplayMonsterRetaliationView* ret,EspNativeMonsterLifecycle* life,
    EspNativeSubtype10Reservations* claims,const EspNativeGameplayMonsterPositionView* positions,
    int16_t playerX,int16_t playerY,EspNativeSubtype10TileTypes readTypes,void* context,
    EspNativeSubtype10SightCandidate* sight,EspNativeSubtype10CloseIntent* effect);
#endif
