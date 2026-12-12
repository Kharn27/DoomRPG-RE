#include <stddef.h>
#include "esp_native_subtype10_line_census.h"
#include "esp_native_subtype10_occupancy.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_line_state.h"
#include "esp_map_runtime.h"

#define MAP_WIDTH 32U
#define LINE_ENTITY_DEF_BASE 305U
#define LINE_ENTITY_FALLBACK_FLAGS 0x00000018UL
#define LINE_GEOMETRY_AXIS_X 0x00000008UL
#define LINE_GEOMETRY_AXIS_NEG 0x00000010UL
#define LINE_GEOMETRY_Y_NUDGE 0x00000100UL
#define LINE_GEOMETRY_X_NUDGE 0x00000200UL
#define LINE_ENTITY_NUDGE_Y_NEG 0x00000800UL
#define LINE_ENTITY_NUDGE_X_POS 0x00002000UL
#define LINE_ENTITY_NUDGE_Y_POS 0x00001000UL
#define LINE_ENTITY_NUDGE_X_NEG 0x00004000UL

_Static_assert(sizeof(EspNativeSubtype10LineCensus)==16U, "bounded line census");

/* Same geometry as existing navigation query, without its filtered
 * first-hit semantics. Differential host test uses original Render.c
 * and Game.c arithmetic, not a second hand-written formula. */
static int lineEntityTile(const EspMapLine* line, uint16_t* outTile) {
    int32_t x1;
    int32_t y1;
    int32_t x2;
    int32_t y2;
    int32_t x;
    int32_t y;
    uint32_t tileX;
    uint32_t tileY;

    if (line == NULL || outTile == NULL) return 0;
    x1 = (int32_t)line->x1;
    y1 = (int32_t)line->y1;
    x2 = (int32_t)line->x2;
    y2 = (int32_t)line->y2;

    if ((line->flags & LINE_GEOMETRY_X_NUDGE) != 0U) {
        if ((line->flags & LINE_GEOMETRY_AXIS_X) != 0U) {
            x1 += 3;
            x2 += 3;
        }
        else if ((line->flags & LINE_GEOMETRY_AXIS_NEG) != 0U) {
            x1 -= 3;
            x2 -= 3;
        }
    }
    else if ((line->flags & LINE_GEOMETRY_Y_NUDGE) != 0U) {
        if ((line->flags & LINE_GEOMETRY_AXIS_X) != 0U) {
            y1 += 3;
            y2 += 3;
        }
        else if ((line->flags & LINE_GEOMETRY_AXIS_NEG) != 0U) {
            y1 -= 3;
            y2 -= 3;
        }
    }

    x = x1 + ((x2 - x1) / 2);
    y = y1 + ((y2 - y1) / 2);
    if ((line->flags & LINE_ENTITY_NUDGE_Y_NEG) != 0U) --y;
    else if ((line->flags & LINE_ENTITY_NUDGE_X_POS) != 0U) ++x;
    else if ((line->flags & LINE_ENTITY_NUDGE_Y_POS) != 0U) ++y;
    else if ((line->flags & LINE_ENTITY_NUDGE_X_NEG) != 0U) --x;

    if (x < 0 || y < 0) return 0;
    tileX = (uint32_t)x >> 6;
    tileY = (uint32_t)y >> 6;
    if (tileX >= MAP_WIDTH || tileY >= MAP_WIDTH) return 0;
    *outTile = (uint16_t)((tileY * MAP_WIDTH) + tileX);
    return 1;
}


int EspNativeSubtype10LineCensus_read(uint16_t tile,
                                    EspNativeSubtype10LineCensus* out) {
    if (!out || tile>=1024U || !EspMapRuntime_isLoaded() ||
        !EspEntityDefTypeCatalog_isReady()) return 0;
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapLineStateView* state=EspMapLineState_viewBase();
    if (!runtime || !runtime->arena || !state ||
        !state->openBits || runtime->lineCount==0U ||
        runtime->lineCount>UINT16_MAX ||
        state->lineCount!=runtime->lineCount ||
        state->bitsetBytes!=((runtime->lineCount+7U)>>3U)) return 0;
    EspNativeSubtype10LineCensus result={0};
    result.initialHead=ESP_SUBTYPE10_LINE_NONE;
    for (uint32_t i=0;i<runtime->lineCount;++i) {
        EspMapLine line;
        if (!EspMapRuntime_getLineBase(i,&line)) return 0;
        const uint32_t lookup=LINE_ENTITY_DEF_BASE+(uint32_t)line.texture;
        uint8_t type;
        if (lookup>=ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT ||
            !EspEntityDefTypeCatalog_getType((uint16_t)lookup,&type)) {
            if (!(line.flags&LINE_ENTITY_FALLBACK_FLAGS)) continue;
            type=ESP_SUBTYPE10_WALL_TYPE;
        }
        uint16_t linkedTile;
        if (type>=32U || !lineEntityTile(&line,&linkedTile)) return 0;
        if (linkedTile!=tile) continue;
        const uint32_t bit=UINT32_C(1)<<type;
        result.initialTypes|=bit;
        ++result.initialCount;
        result.initialHead=(uint16_t)i;
        if (line.flags&ESP_MAP_LINE_FLAG_OPEN) ++result.sourceOpenCount;
        if (!(state->openBits[i>>3U]&(1U<<(i&7U)))) {
            result.closedSourceTypes|=bit;
            ++result.closedCount;
        }
    }
    *out=result;
    return 1;
}
