#ifndef ESP_NATIVE_SUBTYPE10_INACTIVE_ORDER_H
#define ESP_NATIVE_SUBTYPE10_INACTIVE_ORDER_H
#include <stdint.h>

/* P3b-a: bounded caller-owned inactive sequence. Initial BSP insertion
 * is append; Game_activate removes; Game_deactivate appends at tail.
 * Strict transitions: caller checks prior membership. No global owner,
 * allocation, save ABI, activation or death hook in this leaf. */
#define ESP_SUBTYPE10_INACTIVE_MAX 100U
typedef struct EspNativeSubtype10InactiveOrder_s {
    uint16_t count;
    uint16_t sprites[ESP_SUBTYPE10_INACTIVE_MAX];
} EspNativeSubtype10InactiveOrder;

static inline int EspNativeSubtype10Inactive_index(
    const EspNativeSubtype10InactiveOrder* order, uint16_t sprite) {
    if (!order || order->count > ESP_SUBTYPE10_INACTIVE_MAX) return -1;
    for (uint16_t i=0; i<order->count; ++i)
        if (order->sprites[i]==sprite) return (int)i;
    return -1;
}
static inline int EspNativeSubtype10Inactive_append(
    EspNativeSubtype10InactiveOrder* order, uint16_t sprite) {
    if (!order || order->count >= ESP_SUBTYPE10_INACTIVE_MAX ||
        sprite >= 1024U || EspNativeSubtype10Inactive_index(order,sprite)>=0)
        return 0;
    order->sprites[order->count++]=sprite;
    return 1;
}
static inline int EspNativeSubtype10Inactive_remove(
    EspNativeSubtype10InactiveOrder* order, uint16_t sprite) {
    const int index=EspNativeSubtype10Inactive_index(order,sprite);
    if (index<0) return 0;
    for (uint16_t i=(uint16_t)index; i+1U<order->count; ++i)
        order->sprites[i]=order->sprites[i+1U];
    order->sprites[--order->count]=0U;
    return 1;
}
#endif
