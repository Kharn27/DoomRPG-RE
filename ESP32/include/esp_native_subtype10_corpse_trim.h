#ifndef ESP_NATIVE_SUBTYPE10_CORPSE_TRIM_H
#define ESP_NATIVE_SUBTYPE10_CORPSE_TRIM_H
#include "esp_native_subtype10_corpse.h"
#include "esp_native_subtype10_inactive_order.h"

/* Original Entity_trimCorpsePile, called BEFORE Game_deactivate on a
 * non-gib death. It scans from tail to (but never including) the head,
 * keeps the first matching corpse, and hides every older match.
 * The caller owns the real ordered ring and corpse flags. The result is
 * ordinal-based, not sprite order; reserved corpses are NOT exempt.
 * No writes to the world, no RNG, allocation or save dependencies. */
#define ESP_SUBTYPE10_TRIM_BYTES ((ESP_SUBTYPE10_INACTIVE_MAX+7U)/8U)
typedef struct EspNativeSubtype10TrimPlan_s {
    uint8_t bits[ESP_SUBTYPE10_TRIM_BYTES];
    uint8_t count;
} EspNativeSubtype10TrimPlan;

static inline int EspNativeSubtype10Trim_plan(
    int16_t x, int16_t y, const EspNativeSubtype10InactiveOrder* order,
    EspNativeSubtype10CorpseRead read, void* context,
    EspNativeSubtype10TrimPlan* out) {
    EspNativeSubtype10TrimPlan plan={{0},0};
    unsigned matched=0;
    if(!order||!read||!out||order->count>ESP_SUBTYPE10_INACTIVE_MAX||
       !EspNativeSubtype10Corpse_validXY(x,y))return 0;
    /* Validate every row including the excluded head. The caller must
     * guarantee a complete, stable snapshot until the plan is consumed. */
    for(uint16_t j=order->count;j>0U;--j){
        const uint16_t ordinal=(uint16_t)(j-1U);
        EspNativeSubtype10CorpseCandidate row={0};
        if(read(context,ordinal,&row)!=1||
           row.sprite>=ESP_SUBTYPE10_CORPSE_MAX||
           row.sprite!=order->sprites[ordinal]||
           EspNativeSubtype10Inactive_index(order,row.sprite)!=(int)ordinal||
           !EspNativeSubtype10Corpse_validXY(row.x,row.y)||
           row.corpse>1U||row.reserved>1U)return 0;
        if(!ordinal||!row.corpse||row.x!=x||row.y!=y)continue;
        if(++matched>1U){
            plan.bits[ordinal>>3]|=(uint8_t)(1U<<(ordinal&7U));
            ++plan.count;
        }
    }
    *out=plan;
    return 1;
}
#endif
