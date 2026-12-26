#ifndef ESP_NATIVE_SUBTYPE10_CORPSE_H
#define ESP_NATIVE_SUBTYPE10_CORPSE_H
#include <stdint.h>

/* P3a: pure selection leaf. The caller must supply the actual inactive-list
 * order (head then successors), not sprite order or first-activation order.
 * No owner, allocation, RNG, reservation or gameplay publication here.
 * Sprite corpse and entity reservation are separate original predicates. */
#define ESP_SUBTYPE10_CORPSE_MASK UINT16_C(16263)
#define ESP_SUBTYPE10_CORPSE_MAX 1024U
typedef struct EspNativeSubtype10CorpseCandidate_s {
    uint16_t sprite;
    int16_t x, y;
    uint8_t corpse, reserved;
} EspNativeSubtype10CorpseCandidate;
typedef enum EspNativeSubtype10CorpseResult_e {
    ESP_SUBTYPE10_CORPSE_INVALID = -1,
    ESP_SUBTYPE10_CORPSE_NONE = 0,
    ESP_SUBTYPE10_CORPSE_FOUND = 1
} EspNativeSubtype10CorpseResult;
/* read: 1 = valid row, anything else = unavailable.
 * occupied: 0 = free, 1 = blocked, anything else = unavailable.
 * The latter must include the player destination sentinel and all typed
 * tile-chain occupants of the supplied original mask. */
typedef int (*EspNativeSubtype10CorpseRead)(void*, uint16_t,
    EspNativeSubtype10CorpseCandidate*);
typedef int (*EspNativeSubtype10CorpseOccupied)(void*, int16_t, int16_t, uint16_t);

static inline int EspNativeSubtype10Corpse_validXY(int16_t x, int16_t y) {
    return x >= 0 && x < 2048 && y >= 0 && y < 2048;
}
static inline EspNativeSubtype10CorpseResult EspNativeSubtype10Corpse_select(
    int16_t casterX, int16_t casterY, uint16_t count,
    EspNativeSubtype10CorpseRead read, EspNativeSubtype10CorpseOccupied occupied,
    void* context, uint16_t* selected) {
    if (!selected || !read || !occupied || count > ESP_SUBTYPE10_CORPSE_MAX ||
        !EspNativeSubtype10Corpse_validXY(casterX, casterY))
        return ESP_SUBTYPE10_CORPSE_INVALID;
    for (uint16_t i = 0; i < count; ++i) {
        EspNativeSubtype10CorpseCandidate row = {0};
        if (read(context, i, &row) != 1 ||
            row.sprite >= ESP_SUBTYPE10_CORPSE_MAX ||
            !EspNativeSubtype10Corpse_validXY(row.x, row.y) ||
            row.corpse > 1 || row.reserved > 1)
            return ESP_SUBTYPE10_CORPSE_INVALID;
        const int32_t dx = (int32_t)row.x - casterX;
        const int32_t dy = (int32_t)row.y - casterY;
        const int32_t distance = dx*dx + dy*dy;
        if (!distance || distance > INT32_C(0x4000) || !row.corpse || row.reserved)
            continue;
        const int blocked = occupied(context, row.x, row.y, ESP_SUBTYPE10_CORPSE_MASK);
        if (blocked != 0 && blocked != 1) return ESP_SUBTYPE10_CORPSE_INVALID;
        if (blocked) continue;
        *selected = row.sprite;
        return ESP_SUBTYPE10_CORPSE_FOUND;
    }
    return ESP_SUBTYPE10_CORPSE_NONE;
}
#endif
