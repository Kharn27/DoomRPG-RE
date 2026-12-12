#ifndef ESP_NATIVE_SUBTYPE10_INITIAL_SPRITE_H
#define ESP_NATIVE_SUBTYPE10_INITIAL_SPRITE_H

#include <stdint.h>
#include "esp_map_runtime.h"
#include "esp_entity_def_type_catalog.h"

/* Original Game_loadMapEntities sprite contribution only, BEFORE the wall
 * replacement pass and before scripts. No mutable owner or render facade.
 * A source entity can exist without being linked. 0 return means unknown,
 * never an empty tile. Output unchanged on failure. */
typedef struct EspNativeSubtype10InitialSprite_s {
    uint16_t tile;
    uint8_t type;
    uint8_t exists;
} EspNativeSubtype10InitialSprite;

#define ESP_SUBTYPE10_INITIAL_SPRITE_UNLINKED UINT16_MAX

static inline int EspNativeSubtype10InitialSprite_read(
    uint32_t index, EspNativeSubtype10InitialSprite* out) {
    EspMapSprite sprite;
    EspNativeSubtype10InitialSprite row={UINT16_MAX,UINT8_MAX,0U};
    if (!out || !EspEntityDefTypeCatalog_isReady() ||
        !EspMapRuntime_getMapSpriteBase(index,&sprite)) return 0;
    if (!(sprite.info&0x01000000UL)) {
        uint32_t key=(sprite.info&511U)+((sprite.info&0x40000UL)?305U:0U);
        uint8_t type;
        if (key<ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
            EspEntityDefTypeCatalog_getType((uint16_t)key,&type)) {
            row.type=type;
            row.exists=1U;
        } else if (sprite.info&0x20000UL) {
            /* The original compares the adjusted lookup key, not raw tile. */
            row.type=(key==216U)?15U:14U;
            row.exists=1U;
        }
        if (row.exists && row.type>=32U) return 0;
        if (row.exists && !(sprite.info&0x10000UL)) {
            int32_t x=sprite.x,y=sprite.y;
            /* Render_loadMap directional nudge precedes entity placement.
             * The two flag precedence orders are deliberately different. */
            if (sprite.info&0x800000UL) {
                if (sprite.info&0x100000UL) ++y;
                else if (sprite.info&0x80000UL) --y;
                else if (sprite.info&0x200000UL) ++x;
                else if (sprite.info&0x400000UL) --x;
            }
            if (sprite.info&0x200000UL) x-=64;
            else if (sprite.info&0x100000UL) y-=64;
            else if (sprite.info&0x80000UL) y+=32;
            else if (sprite.info&0x400000UL) x+=32;
            if (x<0 || y<0 || x>=2048 || y>=2048) return 0;
            row.tile=(uint16_t)((y>>6)*32+(x>>6));
        }
    }
    *out=row;
    return 1;
}
#endif
