#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_crate_rng.h"
#include "cyd_test_subtype10_diagonal.h"
#endif
#include "esp_perf_game_p1.h"
#if DOOMRPG_PERF_GAME_P1
#include "esp_perf_trace_cache.h"
#include "esp_perf_spatial_sprite.h"
#include "esp_perf_spatial_line.h"
#include "esp_ai14_nav_geometry_probe.h"
#endif
#if DOOMRPG_PERF_GAME_P1
#include <esp_timer.h>
#endif
#include "esp_native_process_rng_owner.h"

#include "doomrpg_log.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_line_state.h"
#include "esp_map_runtime.h"
#include "esp_native_special_plane_geometry.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_state.h"
#include "esp_native_gameplay_dispatch.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_movement.h"
#include "esp_native_gameplay_monster_movement_activation.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_player_view_state.h"

#define ESP_PERF_LINE_FIRST_KIND 0
#define MOVE_MAP_WIDTH 32U
#define MOVE_TILE_SIZE 64
#define MOVE_TILE_CENTER 32
#define MOVE_TRACE_ATTACK_MASK 0x5687U
#define MOVE_TRACE_LEGACY_MASK 0xff87U
#define MOVE_SUBTYPE_SPECIAL_AI 10U
#define MOVE_TYPE_ENEMY 1U
#define MOVE_TYPE_SPECIAL_TRACE 14U
#define MOVE_TYPE_SPECIAL_TRACE_2 15U
#define MOVE_SPECIAL_TRACE_ENTITY_FLAG 0x00020000UL
#define MOVE_SPECIAL_TRACE_Y_MASK 0x00180000UL
#define MOVE_SPECIAL_TRACE_X_MASK 0x00600000UL
#define MOVE_LINE_ENTITY_DEF_BASE 305U
#define MOVE_LINE_ENTITY_FALLBACK_FLAGS 0x00000018UL
#define MOVE_LINE_GEOMETRY_AXIS_X 0x00000008UL
#define MOVE_LINE_GEOMETRY_AXIS_NEG 0x00000010UL
#define MOVE_LINE_GEOMETRY_Y_NUDGE 0x00000100UL
#define MOVE_LINE_GEOMETRY_X_NUDGE 0x00000200UL
#define MOVE_LINE_ENTITY_NUDGE_Y_NEG 0x00000800UL
#define MOVE_LINE_ENTITY_NUDGE_X_POS 0x00002000UL
#define MOVE_LINE_ENTITY_NUDGE_Y_POS 0x00001000UL
#define MOVE_LINE_ENTITY_NUDGE_X_NEG 0x00004000UL
#define MOVE_WEAPON_COUNT 19U
#define MOVE_NO_SPRITE 0xffffU

/* Exact CombatEntity.c subtype -> primary/alternate weapon table. */
static const uint8_t monsterAttacks[28] = {
    2U, 3U, 12U, 13U, 4U, 4U, 15U, 12U, 13U, 14U, 13U, 12U, 15U, 13U,
    15U, 14U, 7U, 12U, 7U, 3U, 15U, 15U, 16U, 17U, 7U, 17U, 12U, 13U
};

typedef struct MovementWeaponSpec_s {
    uint8_t rangeMin;
    uint8_t valid;
} MovementWeaponSpec;

static const MovementWeaponSpec movementWeapons[MOVE_WEAPON_COUNT] = {
    {0U, 0U}, {0U, 0U}, {5U, 1U}, {2U, 1U}, {3U, 1U},
    {0U, 0U}, {0U, 0U}, {8U, 1U}, {0U, 0U}, {0U, 0U},
    {0U, 0U}, {0U, 0U}, {0U, 1U}, {0U, 1U}, {0U, 1U},
    {3U, 1U}, {3U, 1U}, {2U, 1U}, {0U, 0U}
};

typedef struct MovementCandidate_s {
    const EspNativeGameplayMonsterRecord* monster;
    const EspNativeGameplayMonsterPositionRecord* position;
    uint32_t worldDistance;
    uint16_t tileIndex;
    uint8_t weaponId;
} MovementCandidate;

typedef struct ProbeRng_s {
    Random_t state;
    uint32_t calls;
    uint8_t boundary;
    uint8_t reserved[3];
} ProbeRng;

typedef struct MovePlan_s {
    int32_t deltaX;
    int32_t deltaY;
    uint16_t sourceTile;
    uint16_t destTile;
    uint16_t traceMask;
    uint8_t visitCount;
    uint8_t choice;
    uint8_t tieRand;
    uint8_t tieRandUsed;
    int navScore[4]; /* E,W,S,N; -1 = first step blocked. */
    uint8_t navTraceBits[4]; /* clear bits for the two greedy rounds. */
} MovePlan;

typedef struct PathResult_s {
    int distance;
    int status;
    uint8_t navTraceBits;
} PathResult;

static EspNativeGameplayMonsterMovementView movementView;
/* Per-plan origin-plane witness; no retained world state. */
static uint16_t originPlaneClear, originPlaneBlocked;
#if DOOMRPG_PERF_GAME_P1
static uint8_t navSampleCount;
static uint8_t navImpSampleCount; /* independent quota for subtype 3 */
#endif
static uint32_t observedNoAttackTurns;

static int centeredCoordinate(int32_t value) {
    return value >= MOVE_TILE_CENTER &&
           value <= (int32_t)(((MOVE_MAP_WIDTH - 1U) * MOVE_TILE_SIZE) +
                              MOVE_TILE_CENTER) &&
           (value & (MOVE_TILE_SIZE - 1)) == MOVE_TILE_CENTER;
}

static int tileIndexFor(int32_t x, int32_t y, uint16_t* outTile) {
    uint32_t tileX;
    uint32_t tileY;
    if (outTile == NULL || !centeredCoordinate(x) || !centeredCoordinate(y)) {
        return 0;
    }
    tileX = (uint32_t)x >> 6;
    tileY = (uint32_t)y >> 6;
    if (tileX >= MOVE_MAP_WIDTH || tileY >= MOVE_MAP_WIDTH) return 0;
    *outTile = (uint16_t)(tileY * MOVE_MAP_WIDTH + tileX);
    return 1;
}

static int tileCenterForCoord(int tileX, int tileY, int32_t* outX, int32_t* outY) {
    if (outX == NULL || outY == NULL || tileX < 0 || tileY < 0 ||
        tileX >= (int)MOVE_MAP_WIDTH || tileY >= (int)MOVE_MAP_WIDTH) {
        return 0;
    }
    *outX = tileX * MOVE_TILE_SIZE + MOVE_TILE_CENTER;
    *outY = tileY * MOVE_TILE_SIZE + MOVE_TILE_CENTER;
    return 1;
}

static int typeInMask(uint8_t type, uint16_t mask) {
    return type < 16U && (mask & (uint16_t)(1U << type)) != 0U;
}

static uint16_t movementMaskForSubtype(uint8_t subtype) {
    uint16_t mask = MOVE_TRACE_LEGACY_MASK;
    if (subtype == 4U || subtype == 13U) mask &= (uint16_t)~0x0c00U;
    else if (subtype == 6U || subtype == 7U) mask &= (uint16_t)~0x0800U;
    else if (subtype == 10U) mask &= (uint16_t)~0x0400U;
    return mask;
}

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

    if ((line->flags & MOVE_LINE_GEOMETRY_X_NUDGE) != 0U) {
        if ((line->flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) {
            x1 += 3;
            x2 += 3;
        }
        else if ((line->flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) {
            x1 -= 3;
            x2 -= 3;
        }
    }
    else if ((line->flags & MOVE_LINE_GEOMETRY_Y_NUDGE) != 0U) {
        if ((line->flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) {
            y1 += 3;
            y2 += 3;
        }
        else if ((line->flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) {
            y1 -= 3;
            y2 -= 3;
        }
    }

    x = x1 + ((x2 - x1) / 2);
    y = y1 + ((y2 - y1) / 2);
    if ((line->flags & MOVE_LINE_ENTITY_NUDGE_Y_NEG) != 0U) --y;
    else if ((line->flags & MOVE_LINE_ENTITY_NUDGE_X_POS) != 0U) ++x;
    else if ((line->flags & MOVE_LINE_ENTITY_NUDGE_Y_POS) != 0U) ++y;
    else if ((line->flags & MOVE_LINE_ENTITY_NUDGE_X_NEG) != 0U) --x;

    if (x < 0 || y < 0) return 0;
    tileX = (uint32_t)x >> 6;
    tileY = (uint32_t)y >> 6;
    if (tileX >= MOVE_MAP_WIDTH || tileY >= MOVE_MAP_WIDTH) return 0;
    *outTile = (uint16_t)(tileY * MOVE_MAP_WIDTH + tileX);
    return 1;
}

static int closedLineBlocksTileReference(uint16_t tile, uint16_t mask) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    if (runtime == NULL || !EspEntityDefTypeCatalog_isReady()) return -1;

    i = runtime->lineCount;
    while (i > 0U) {
        EspMapLine line;
        uint32_t lookup;
        uint16_t lineTile;
        uint8_t open;
        uint8_t type;
        uint8_t subtype;
        int hasDefinition;

        --i;
        if (!EspMapLineState_getOpen(i, &open)) return -1;
        if (open != 0U) continue;
        if (!EspMapRuntime_getLine(i, &line)) return -1;
        lookup = MOVE_LINE_ENTITY_DEF_BASE + (uint32_t)line.texture;
        hasDefinition = lookup < ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
                        EspEntityDefTypeCatalog_getTypeAndSubtype(
                            (uint16_t)lookup, &type, &subtype);
        (void)subtype;
        if (!hasDefinition) {
            if ((line.flags & MOVE_LINE_ENTITY_FALLBACK_FLAGS) == 0U) continue;
            /* Game_loadMapEntities uses entities[0].def (type 9). */
            type = 9U;
        }
        if (!typeInMask(type, mask)) continue;
        if (!lineEntityTile(&line, &lineTile)) return -1;
        if (lineTile == tile) return 1;
    }
    return 0;
}
#if DOOMRPG_PERF_GAME_P1
/* P1j independent full reference remains authoritative in shadow mode. */
static int closedLineBlocksTileIndexed(uint16_t tile, uint16_t mask) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    if (runtime == NULL || !EspEntityDefTypeCatalog_isReady()) return -1;

    i = EspPerfSpatialLine_first(&EspPerfGameP1_spatialLineIndex, tile);
    while (i != ESP_PERF_SPATIAL_LINE_NONE) {
        EspMapLine line;
        uint32_t lookup;
        uint16_t lineTile;
        uint8_t open;
        uint8_t type;
        uint8_t subtype;
        int hasDefinition;

        uint32_t lineIndex = i;
        i = EspPerfSpatialLine_next(&EspPerfGameP1_spatialLineIndex, (uint16_t)i, tile);
        if (!EspMapLineState_getOpen(lineIndex, &open)) return -1;
        if (open != 0U) continue;
        if (!EspMapRuntime_getLine(lineIndex, &line)) return -1;
        lookup = MOVE_LINE_ENTITY_DEF_BASE + (uint32_t)line.texture;
        hasDefinition = lookup < ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
                        EspEntityDefTypeCatalog_getTypeAndSubtype(
                            (uint16_t)lookup, &type, &subtype);
        (void)subtype;
        if (!hasDefinition) {
            if ((line.flags & MOVE_LINE_ENTITY_FALLBACK_FLAGS) == 0U) continue;
            /* Game_loadMapEntities uses entities[0].def (type 9). */
            type = 9U;
        }
        if (!typeInMask(type, mask)) continue;
        if (!lineEntityTile(&line, &lineTile)) return -1;
        if (lineTile == tile) return 1;
    }
    return 0;
}
static int closedLineBlocksTile(uint16_t tile, uint16_t mask) {
    if(EspPerfGameP1_spatialLineIndex.active) {
        const int indexed=closedLineBlocksTileIndexed(tile,mask);
#if DOOMRPG_PERF_LINE_FAST
        EspPerfGameP1_lineShadow(ESP_PERF_LINE_FIRST_KIND,0);
        return indexed;
#else
        const int reference=closedLineBlocksTileReference(tile,mask);
        EspPerfGameP1_lineShadow(ESP_PERF_LINE_FIRST_KIND, indexed!=reference);
        return reference;
#endif
    }
    return closedLineBlocksTileReference(tile,mask);
}
#else
#define closedLineBlocksTile closedLineBlocksTileReference
#endif


/*
 * Legacy Entity_checkLineOfSight() has one deliberate exception after
 * Game_trace(): when the trace contains exactly one entity, that entity is a
 * type-0 map line, and the source coordinate lies on either endpoint axis of
 * the line, the step is considered clear. This matters when a regular door
 * closes after a monster has entered its line tile: the door is allowed to
 * close, but the monster is not trapped inside its newly relinked line entity.
 *
 * Return 2 for a sole axis-aligned type-0 line on the queried tile, 1 for a blocking source line,
 * 0 when no blocking line is linked on the source tile, and -1 when the compact
 * native owners cannot reproduce the legacy query safely.
 */
static int closedLineSourceStatusReference(uint16_t tile,
                                  uint16_t mask,
                                  int32_t sourceX,
                                  int32_t sourceY,
                                  uint16_t* outLineIndex) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    uint16_t matchedLine = UINT16_MAX;
    uint8_t matchedType = 0xffU;
    EspMapLine matched;
    uint32_t matches = 0U;

    if (outLineIndex != NULL) *outLineIndex = UINT16_MAX;
    if (runtime == NULL || !EspEntityDefTypeCatalog_isReady()) return -1;
    memset(&matched, 0, sizeof(matched));

    i = runtime->lineCount;
    while (i > 0U) {
        EspMapLine line;
        uint32_t lookup;
        uint16_t lineTile;
        uint8_t open;
        uint8_t type;
        uint8_t subtype;
        int hasDefinition;

        --i;
        if (!EspMapLineState_getOpen(i, &open)) return -1;
        if (open != 0U) continue;
        if (!EspMapRuntime_getLine(i, &line)) return -1;
        lookup = MOVE_LINE_ENTITY_DEF_BASE + (uint32_t)line.texture;
        hasDefinition = lookup < ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
                        EspEntityDefTypeCatalog_getTypeAndSubtype(
                            (uint16_t)lookup, &type, &subtype);
        (void)subtype;
        if (!hasDefinition) {
            if ((line.flags & MOVE_LINE_ENTITY_FALLBACK_FLAGS) == 0U) continue;
            /* Game_loadMapEntities uses entities[0].def (type 9). */
            type = 9U;
        }
        if (!typeInMask(type, mask)) continue;
        if (!lineEntityTile(&line, &lineTile)) return -1;
        if (lineTile != tile) continue;

        ++matches;
        if (matches > 1U) return 1;
        matchedLine = (uint16_t)i;
        matchedType = type;
        matched = line;
    }

    if (matches == 0U) return 0;
    if (outLineIndex != NULL) *outLineIndex = matchedLine;
    /* Render_loadMap applies these offsets before the original LOS reads
     * the endpoints. The tile-link nudge is deliberately not included. */
    int32_t offsetX = 0, offsetY = 0;
    if ((matched.flags & MOVE_LINE_GEOMETRY_X_NUDGE) != 0U) {
        if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) offsetX = 3;
        else if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) offsetX = -3;
    } else if ((matched.flags & MOVE_LINE_GEOMETRY_Y_NUDGE) != 0U) {
        if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) offsetY = 3;
        else if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) offsetY = -3;
    }
    if (matchedType == 0U &&
        (sourceX == (int32_t)matched.x1 + offsetX ||
         sourceX == (int32_t)matched.x2 + offsetX ||
         sourceY == (int32_t)matched.y1 + offsetY ||
         sourceY == (int32_t)matched.y2 + offsetY)) {
        return 2;
    }
    return 1;
}
#if DOOMRPG_PERF_GAME_P1
/* P1j independent full reference remains authoritative in shadow mode. */
static int closedLineSourceStatusIndexed(uint16_t tile,
                                  uint16_t mask,
                                  int32_t sourceX,
                                  int32_t sourceY,
                                  uint16_t* outLineIndex) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    uint16_t matchedLine = UINT16_MAX;
    uint8_t matchedType = 0xffU;
    EspMapLine matched;
    uint32_t matches = 0U;

    if (outLineIndex != NULL) *outLineIndex = UINT16_MAX;
    if (runtime == NULL || !EspEntityDefTypeCatalog_isReady()) return -1;
    memset(&matched, 0, sizeof(matched));

    i = EspPerfSpatialLine_first(&EspPerfGameP1_spatialLineIndex, tile);
    while (i != ESP_PERF_SPATIAL_LINE_NONE) {
        EspMapLine line;
        uint32_t lookup;
        uint16_t lineTile;
        uint8_t open;
        uint8_t type;
        uint8_t subtype;
        int hasDefinition;

        uint32_t lineIndex = i;
        i = EspPerfSpatialLine_next(&EspPerfGameP1_spatialLineIndex, (uint16_t)i, tile);
        if (!EspMapLineState_getOpen(lineIndex, &open)) return -1;
        if (open != 0U) continue;
        if (!EspMapRuntime_getLine(lineIndex, &line)) return -1;
        lookup = MOVE_LINE_ENTITY_DEF_BASE + (uint32_t)line.texture;
        hasDefinition = lookup < ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
                        EspEntityDefTypeCatalog_getTypeAndSubtype(
                            (uint16_t)lookup, &type, &subtype);
        (void)subtype;
        if (!hasDefinition) {
            if ((line.flags & MOVE_LINE_ENTITY_FALLBACK_FLAGS) == 0U) continue;
            /* Game_loadMapEntities uses entities[0].def (type 9). */
            type = 9U;
        }
        if (!typeInMask(type, mask)) continue;
        if (!lineEntityTile(&line, &lineTile)) return -1;
        if (lineTile != tile) continue;

        ++matches;
        if (matches > 1U) return 1;
        matchedLine = (uint16_t)lineIndex;
        matchedType = type;
        matched = line;
    }

    if (matches == 0U) return 0;
    if (outLineIndex != NULL) *outLineIndex = matchedLine;
    /* Render_loadMap applies these offsets before the original LOS reads
     * the endpoints. The tile-link nudge is deliberately not included. */
    int32_t offsetX = 0, offsetY = 0;
    if ((matched.flags & MOVE_LINE_GEOMETRY_X_NUDGE) != 0U) {
        if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) offsetX = 3;
        else if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) offsetX = -3;
    } else if ((matched.flags & MOVE_LINE_GEOMETRY_Y_NUDGE) != 0U) {
        if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_X) != 0U) offsetY = 3;
        else if ((matched.flags & MOVE_LINE_GEOMETRY_AXIS_NEG) != 0U) offsetY = -3;
    }
    if (matchedType == 0U &&
        (sourceX == (int32_t)matched.x1 + offsetX ||
         sourceX == (int32_t)matched.x2 + offsetX ||
         sourceY == (int32_t)matched.y1 + offsetY ||
         sourceY == (int32_t)matched.y2 + offsetY)) {
        return 2;
    }
    return 1;
}
static int closedLineSourceStatus(uint16_t tile, uint16_t mask, int32_t sourceX, int32_t sourceY, uint16_t* outLineIndex) {
    if(EspPerfGameP1_spatialLineIndex.active) {
        const int indexed=closedLineSourceStatusIndexed(tile,mask,sourceX,sourceY,outLineIndex);
#if DOOMRPG_PERF_LINE_FAST
        EspPerfGameP1_lineShadow(1,0);
        return indexed;
#else
        uint16_t referenceLine=UINT16_MAX;
        const int reference=closedLineSourceStatusReference(tile,mask,sourceX,sourceY,&referenceLine);
        EspPerfGameP1_lineShadow(1, indexed!=reference || (reference > 0 && referenceLine != (outLineIndex!=NULL ? *outLineIndex : referenceLine)));
        if(outLineIndex!=NULL) *outLineIndex=referenceLine;
        return reference;
#endif
    }
    return closedLineSourceStatusReference(tile,mask,sourceX,sourceY,outLineIndex);
}
#else
#define closedLineSourceStatus closedLineSourceStatusReference
#endif


static int specialEntityBlocks(uint32_t spriteIndex,
                               int32_t sourceX,
                               int32_t sourceY,
                               int32_t destX,
                               int32_t destY,
                               int tileOrigin) {
    EspMapSprite sprite;
    int32_t sprX;
    int32_t sprY;
    if (!EspMapRuntime_getMapSprite(spriteIndex, &sprite)) return -1;
    if ((sprite.info & MOVE_SPECIAL_TRACE_ENTITY_FLAG) == 0U) return 0;
    EspNativeSpecialPlane_legacyPosition(&sprite, &sprX, &sprY);
    /* calcPath uses tile origins, not centers, for special-plane crossings. */
    if (tileOrigin) {
        sourceX -= MOVE_TILE_CENTER;
        sourceY -= MOVE_TILE_CENTER;
        destX -= MOVE_TILE_CENTER;
        destY -= MOVE_TILE_CENTER;
    }
    if ((sprite.info & MOVE_SPECIAL_TRACE_Y_MASK) != 0U) {
        return (sourceY <= sprY && destY > sprY) ||
               (sourceY >= sprY && destY < sprY);
    }
    if ((sprite.info & MOVE_SPECIAL_TRACE_X_MASK) != 0U) {
        return (sourceX <= sprX && destX > sprX) ||
               (sourceX >= sprX && destX < sprX);
    }
    return 0;
}

/* Return 1 blocked, 0 clear, -1 not ready; calcPath uses tile origins. */
static int blockingSpriteOnTileReference(uint16_t tile,
                                int32_t sourceX,
                                int32_t sourceY,
                                int32_t destX,
                                int32_t destY,
                                uint16_t attackerSprite,
                                uint16_t mask,
                                int strictSpecial) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint16_t bestOrder = 0U;
    int found = 0;
    uint32_t i;

    if (topology == NULL) return -1;
    for (i = 0U; i < topology->spriteCount; ++i) {
        uint8_t type;
        uint8_t subtype;
        uint16_t linkState;
        uint16_t linkOrder;
        int specialBlocks;

        if (i == attackerSprite) continue;
        if (!EspMapSpriteTopology_getEntity(i, &type, &subtype,
                                            &linkState, &linkOrder)) return -1;
        (void)subtype;
        if ((linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tile ||
            !typeInMask(type, mask)) {
            continue;
        }
        if (type == MOVE_TYPE_SPECIAL_TRACE || type == MOVE_TYPE_SPECIAL_TRACE_2) {
            specialBlocks = specialEntityBlocks(i, sourceX, sourceY, destX, destY,
                                                strictSpecial);
            if (specialBlocks < 0) return -1;
            if (strictSpecial) {
                if (specialBlocks) ++originPlaneBlocked;
                else ++originPlaneClear;
            }
            if (specialBlocks == 0) continue;
        }
        if (!found || linkOrder > bestOrder) {
            found = 1;
            bestOrder = linkOrder;
        }
    }
    return found;
}

#if DOOMRPG_PERF_GAME_P1
/* P1H-SPRITE-INDEX BEGIN: shadow authority stays with the original scan. */
static int blockingSpriteOnTileIndexed(uint16_t tile,
                                int32_t sourceX,
                                int32_t sourceY,
                                int32_t destX,
                                int32_t destY,
                                uint16_t attackerSprite,
                                uint16_t mask,
                                int strictSpecial) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint16_t bestOrder = 0U;
    int found = 0;
    uint32_t i;

    if (topology == NULL) return -1;
    for (i = EspPerfSpatialSprite_first(&EspPerfGameP1_spatialSpriteIndex, tile);
         i != ESP_PERF_SPATIAL_SPRITE_NONE;
         i = EspPerfSpatialSprite_next(&EspPerfGameP1_spatialSpriteIndex, (uint16_t)i, tile)) {
        uint8_t type;
        uint8_t subtype;
        uint16_t linkState;
        uint16_t linkOrder;
        int specialBlocks;

        if (i == attackerSprite) continue;
        if (!EspMapSpriteTopology_getEntity(i, &type, &subtype,
                                            &linkState, &linkOrder)) return -1;
        (void)subtype;
        if ((linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tile ||
            !typeInMask(type, mask)) {
            continue;
        }
        if (type == MOVE_TYPE_SPECIAL_TRACE || type == MOVE_TYPE_SPECIAL_TRACE_2) {
            specialBlocks = specialEntityBlocks(i, sourceX, sourceY, destX, destY,
                                                strictSpecial);
            if (specialBlocks < 0) return -1;
            if (strictSpecial) {
                if (specialBlocks) ++originPlaneBlocked;
                else ++originPlaneClear;
            }
            if (specialBlocks == 0) continue;
        }
        if (!found || linkOrder > bestOrder) {
            found = 1;
            bestOrder = linkOrder;
        }
    }
    return found;
}

static int blockingSpriteOnTile(uint16_t tile,
                                 int32_t sourceX,int32_t sourceY,
                                 int32_t destX,int32_t destY,
                                 uint16_t attackerSprite,uint16_t mask,
                                 int strictSpecial) {
    if(EspPerfGameP1_spatialSpriteIndex.active != 0U) {
        const int indexed = blockingSpriteOnTileIndexed(tile, sourceX, sourceY, destX, destY, attackerSprite, mask, strictSpecial);
#if DOOMRPG_PERF_SPATIAL_FAST
        EspPerfGameP1_spatialShadow(0,0);
        return indexed;
#else
        const int reference = blockingSpriteOnTileReference(tile, sourceX, sourceY, destX, destY, attackerSprite, mask, strictSpecial);
        EspPerfGameP1_spatialShadow(0,indexed!=reference);
        return reference;
#endif
    }
    return blockingSpriteOnTileReference(tile, sourceX, sourceY, destX, destY, attackerSprite, mask, strictSpecial);
}
/* P1H-SPRITE-INDEX END */
#else
#define blockingSpriteOnTile blockingSpriteOnTileReference
#endif

static int cardinalTraceClearBody(int32_t sourceX,
                              int32_t sourceY,
                              int32_t destX,
                              int32_t destY,
                              uint16_t attackerSprite,
                              uint16_t mask,
                              int strictSpecial) {
    int32_t stepX = 0;
    int32_t stepY = 0;
    uint32_t distance;
    uint32_t i;
    uint16_t playerTile = UINT16_MAX;
    int allowedLine = 0;
    const int movementLos = (mask & 0x0100U) != 0U;
    const int32_t traceSourceX = sourceX - (strictSpecial ? 32 : 0);
    const int32_t traceSourceY = sourceY - (strictSpecial ? 32 : 0);

    if (!centeredCoordinate(sourceX) || !centeredCoordinate(sourceY) ||
        !centeredCoordinate(destX) || !centeredCoordinate(destY)) return -1;
    if (sourceX == destX && sourceY != destY) {
        stepY = destY > sourceY ? MOVE_TILE_SIZE : -MOVE_TILE_SIZE;
        distance = (uint32_t)((destY > sourceY ? destY - sourceY : sourceY - destY) /
                              MOVE_TILE_SIZE);
    }
    else if (sourceY == destY && sourceX != destX) {
        stepX = destX > sourceX ? MOVE_TILE_SIZE : -MOVE_TILE_SIZE;
        distance = (uint32_t)((destX > sourceX ? destX - sourceX : sourceX - destX) /
                              MOVE_TILE_SIZE);
    }
    else {
        return 0;
    }
    if (distance == 0U || distance > 31U) return 0;
    if (strictSpecial && distance != 1U) return -2;

    /* Game_trace visits the source as well as the destination. This matters
     * for hypothetical calcPath steps originating on the player tile. */
    if ((mask & 0x0100U) != 0U) {
        const EspPlayerViewState* player = EspPlayerView_view();
        if (player == NULL || player->active != 1U ||
            player->viewX != player->destX || player->viewY != player->destY ||
            !tileIndexFor(player->destX, player->destY, &playerTile)) return -1;
    }

    for (i = 1U; i <= distance; ++i) {
        int32_t prevX = sourceX + stepX * (int32_t)(i - 1U);
        int32_t prevY = sourceY + stepY * (int32_t)(i - 1U);
        int32_t x = sourceX + stepX * (int32_t)i;
        int32_t y = sourceY + stepY * (int32_t)i;
        uint16_t tile;
        uint8_t flags;
        int lineBlock;
        int spriteBlock;

        /*
         * Legacy Game_trace() walks the source cell first, then every crossed
         * destination cell. The previous native planner inspected only the
         * destination cell, which let a movement-only thin blocker (for
         * example shoot-through bars linked on the source side) be skipped.
         * Inspect the original source cell exactly once, then keep the existing
         * per-destination walk. The attacker itself remains excluded by
         * blockingSpriteOnTile().
         */
        if (i == 1U) {
            uint16_t sourceTile;
            uint8_t sourceFlags;
            if (!tileIndexFor(prevX, prevY, &sourceTile) ||
                !EspMapState_getTileFlags(sourceTile, &sourceFlags)) {
                return 0;
            }
            if ((sourceFlags & ESP_MAP_TILE_WALL) != 0U) return 0;
            if (sourceTile == playerTile) return 0;
            {
                uint16_t sourceLine = UINT16_MAX;
                lineBlock = closedLineSourceStatus(sourceTile, mask,
                                                   movementLos ? traceSourceX : prevX,
                                                   movementLos ? traceSourceY : prevY,
                                                   &sourceLine);
                if (lineBlock < 0) return -1;
                if (lineBlock == 1) {
                    DRPG_LOGT("[MONSTERMOVE] TRACE-BLOCK side=source kind=line tile=%u line=%u mask=%04x from=%d,%d to=%d,%d\n",
                           (unsigned int)sourceTile,
                           (unsigned int)sourceLine,
                           (unsigned int)mask,
                           (int)prevX, (int)prevY, (int)x, (int)y);
                    return 0;
                }
                if (lineBlock == 2) {
                    allowedLine = 1;
                    DRPG_LOGT("[MONSTERMOVE] TRACE-PASS side=source kind=line tile=%u line=%u mask=%04x from=%d,%d to=%d,%d reason=legacy-type0-source-axis\n",
                           (unsigned int)sourceTile,
                           (unsigned int)sourceLine,
                           (unsigned int)mask,
                           (int)prevX, (int)prevY, (int)x, (int)y);
                }
            }
            spriteBlock = blockingSpriteOnTile(sourceTile,
                                               prevX, prevY, x, y,
                                               attackerSprite, mask,
                                               strictSpecial);
            if (spriteBlock < 0) return spriteBlock;
            if (spriteBlock > 0) {
                DRPG_LOGT("[MONSTERMOVE] TRACE-BLOCK side=source kind=entity tile=%u mask=%04x from=%d,%d to=%d,%d\n",
                       (unsigned int)sourceTile,
                       (unsigned int)mask,
                       (int)prevX, (int)prevY, (int)x, (int)y);
                return 0;
            }
        }

        if (!tileIndexFor(x, y, &tile) || !EspMapState_getTileFlags(tile, &flags)) {
            return 0;
        }
        if (tile == playerTile) {
            DRPG_LOGT("[MONSTERMOVE] TRACE-BLOCK side=dest kind=player-sentinel tile=%u mask=%04x from=%d,%d to=%d,%d\n",
                       (unsigned int)tile, (unsigned int)mask,
                       (int)prevX, (int)prevY, (int)x, (int)y);
            return 0;
        }
        if ((flags & ESP_MAP_TILE_WALL) != 0U) return 0;
        lineBlock = movementLos
            ? closedLineSourceStatus(tile, mask, traceSourceX, traceSourceY, NULL)
            : closedLineBlocksTile(tile, mask);
        if (lineBlock < 0) return -1;
        if (lineBlock == 1 || (lineBlock == 2 && allowedLine)) return 0;
        if (lineBlock == 2) allowedLine = 1;
        spriteBlock = blockingSpriteOnTile(tile,
                                           prevX, prevY, x, y,
                                           attackerSprite, mask, strictSpecial);
        if (spriteBlock < 0) return spriteBlock;
        if (spriteBlock > 0) return 0;
    }
    return 1;
}

#if DOOMRPG_PERF_GAME_P1
#define traceCache EspPerfGameP1_sharedTraceCache
#endif
static int cardinalTraceClear(int32_t sourceX, int32_t sourceY,
                              int32_t destX, int32_t destY,
                              uint16_t attackerSprite, uint16_t mask, int strictSpecial) {
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_phaseBegin(8, (uint64_t)esp_timer_get_time());
#endif
#if DOOMRPG_PERF_GAME_P1
    int cached=0;
    int hit=EspPerfTraceCache_lookup(&traceCache,sourceX,sourceY,destX,destY,attackerSprite,mask,strictSpecial,&cached);
#endif
#if DOOMRPG_PERF_GAME_P1 && DOOMRPG_PERF_TRACE_FAST
    int result=hit?cached:cardinalTraceClearBody(sourceX,sourceY,destX,destY,attackerSprite,mask,strictSpecial);
#else
    int result=cardinalTraceClearBody(sourceX,sourceY,destX,destY,attackerSprite,mask,strictSpecial);
#endif
#if DOOMRPG_PERF_GAME_P1
    if(traceCache.active) {
        EspPerfGameP1_traceShadow(0,hit,hit && cached!=result);
        if(!hit) EspPerfTraceCache_store(&traceCache,sourceX,sourceY,destX,destY,attackerSprite,mask,strictSpecial,result);
    }
#endif
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_phaseEnd(8, (uint64_t)esp_timer_get_time());
#endif
    return result;
}

static PathResult calcPath(uint16_t attackerSprite,
                           uint16_t mask,
                           int srcX,
                           int srcY,
                           int destX,
                           int destY) {
    int visitDist[4] = {0, 0, 0, 0};
    int i;
    PathResult result;

    result.distance = 999999;
    result.status = 1;
    result.navTraceBits = 0U;
    if (srcX == destX && srcY == destY) {
        result.distance = 0;
        return result;
    }

    for (i = 0; i < 2; ++i) {
        int dist = 999999;
        int stepX = 0;
        int stepY = 0;
        int j;

        for (j = 0; j < 4; ++j) {
            static const int dirX[4] = {1, -1, 0, 0};
            static const int dirY[4] = {0, 0, 1, -1};
            int32_t worldX;
            int32_t worldY;
            int32_t worldDestX;
            int32_t worldDestY;
            int clear;
            int newDist;

            if (!tileCenterForCoord(srcX, srcY, &worldX, &worldY) ||
                !tileCenterForCoord(srcX + dirX[j], srcY + dirY[j],
                                    &worldDestX, &worldDestY)) {
                continue;
            }
            clear = cardinalTraceClear(worldX, worldY, worldDestX, worldDestY,
                                       attackerSprite, mask, 1);
            if (clear > 0) result.navTraceBits |= (uint8_t)(1U << (4 * i + j));
            if (clear == -2) {
                result.status = -2;
                return result;
            }
            if (clear < 0) {
                result.status = -1;
                return result;
            }
            newDist = (srcX + dirX[j] - destX) * (srcX + dirX[j] - destX) +
                      (srcY + dirY[j] - destY) * (srcY + dirY[j] - destY);
            if (clear > 0 && newDist < dist) {
                dist = newDist;
                stepX = dirX[j];
                stepY = dirY[j];
            }
        }

        srcX += stepX;
        srcY += stepY;
        visitDist[(i * 2) + 0] = srcX;
        visitDist[(i * 2) + 1] = srcY;
        if (srcX == destX && srcY == destY) break;
    }

    if (i == 2) {
        int dX = visitDist[2];
        int dY = visitDist[3];
        result.distance = i + (dX - destX) * (dX - destX) +
                          (dY - destY) * (dY - destY);
    }
    else {
        result.distance = i;
    }
    return result;
}

static int probeNextByte(ProbeRng* rng, uint8_t* outValue) {
    int next;
    if (rng == NULL || outValue == NULL) return 0;
    next = rng->state.nextRand;
    if (next < 0 || next + (int)sizeof(byte) >= RANDTABLESIZE) {
        rng->boundary = 1U;
        return 0;
    }
    *outValue = rng->state.randTable[next];
    rng->state.nextRand = next + (int)sizeof(byte);
    ++rng->calls;
    return 1;
}

static int aiGoalPlan(uint16_t attackerSprite,
                      uint8_t subtype,
                      int32_t srcX,
                      int32_t srcY,
                      int32_t destX,
                      int32_t destY,
                      ProbeRng* rng,
                      MovePlan* outPlan) {
    int sX;
    int sY;
    int dX;
    int dY;
    int closestPathDist = 9999;
    uint16_t mask = movementMaskForSubtype(subtype);
    uint8_t visitOrder[4];
    uint8_t visitCount = 0U;
    int clear;
    PathResult path;

    if (rng == NULL || outPlan == NULL || !centeredCoordinate(srcX) ||
        !centeredCoordinate(srcY)) return -1;
    memset(outPlan, 0, sizeof(*outPlan));
    sX = srcX >> 6;
    sY = srcY >> 6;
    dX = destX >> 6;
    dY = destY >> 6;
    outPlan->traceMask = mask;
    for (unsigned d = 0; d < 4; ++d) outPlan->navScore[d] = -1;
    if (!tileIndexFor(srcX, srcY, &outPlan->sourceTile)) return -1;

    clear = cardinalTraceClear(srcX, srcY, srcX + MOVE_TILE_SIZE, srcY,
                               attackerSprite, mask, 0);
    if (clear < 0) return clear;
    if (clear > 0) {
        path = calcPath(attackerSprite, mask, sX + 1, sY, dX, dY);
        if (path.status < 0) return path.status;
        outPlan->navScore[0] = path.distance;
        outPlan->navTraceBits[0] = path.navTraceBits;
        if (path.distance < 9999) {
            closestPathDist = path.distance;
            visitCount = 1U;
            visitOrder[0] = 2U;
        }
        else if (path.distance == 9999) {
            visitOrder[visitCount++] = 2U;
        }
    }

    clear = cardinalTraceClear(srcX, srcY, srcX - MOVE_TILE_SIZE, srcY,
                               attackerSprite, mask, 0);
    if (clear < 0) return clear;
    if (clear > 0) {
        path = calcPath(attackerSprite, mask, sX - 1, sY, dX, dY);
        if (path.status < 0) return path.status;
        outPlan->navScore[1] = path.distance;
        outPlan->navTraceBits[1] = path.navTraceBits;
        if (path.distance < closestPathDist) {
            closestPathDist = path.distance;
            visitCount = 1U;
            visitOrder[0] = 3U;
        }
        else if (path.distance == closestPathDist) {
            visitOrder[visitCount++] = 3U;
        }
    }

    clear = cardinalTraceClear(srcX, srcY, srcX, srcY + MOVE_TILE_SIZE,
                               attackerSprite, mask, 0);
    if (clear < 0) return clear;
    if (clear > 0) {
        path = calcPath(attackerSprite, mask, sX, sY + 1, dX, dY);
        if (path.status < 0) return path.status;
        outPlan->navScore[2] = path.distance;
        outPlan->navTraceBits[2] = path.navTraceBits;
        if (path.distance < closestPathDist) {
            closestPathDist = path.distance;
            visitCount = 1U;
            visitOrder[0] = 1U;
        }
        else if (path.distance == closestPathDist) {
            visitOrder[visitCount++] = 1U;
        }
    }

    clear = cardinalTraceClear(srcX, srcY, srcX, srcY - MOVE_TILE_SIZE,
                               attackerSprite, mask, 0);
    if (clear < 0) return clear;
    if (clear > 0) {
        path = calcPath(attackerSprite, mask, sX, sY - 1, dX, dY);
        if (path.status < 0) return path.status;
        outPlan->navScore[3] = path.distance;
        outPlan->navTraceBits[3] = path.navTraceBits;
        if (path.distance < closestPathDist) {
            visitCount = 1U;
            visitOrder[0] = 0U;
        }
        else if (path.distance == closestPathDist) {
            visitOrder[visitCount++] = 0U;
        }
    }

    outPlan->visitCount = visitCount;
    if (visitCount == 0U) return 0;
    if (!probeNextByte(rng, &outPlan->tieRand)) return -3;
    outPlan->tieRandUsed = 1U;
    outPlan->choice = visitOrder[(outPlan->tieRand & 3U) % visitCount];
    switch (outPlan->choice) {
    case 0U: outPlan->deltaY = -MOVE_TILE_SIZE; break;
    case 1U: outPlan->deltaY = MOVE_TILE_SIZE; break;
    case 2U: outPlan->deltaX = MOVE_TILE_SIZE; break;
    case 3U: outPlan->deltaX = -MOVE_TILE_SIZE; break;
    default: return -1;
    }
    if (!tileIndexFor(srcX + outPlan->deltaX,
                      srcY + outPlan->deltaY, &outPlan->destTile)) return -1;
    return 1;
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
/* P2c read-only differential on original Sector2 geometry. Use the actual
 * native planner, not the player collision mask or a synthetic destination.
 * Local tie byte only: no live RNG, publication or activation selection. */
int EspNativeGameplayMonsterMovement_cydTestSubtype10Path(unsigned closeByte) {
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(129U);
    const EspPlayerViewState* player=EspPlayerView_view();
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(129U);
    ProbeRng rng={0};
    MovePlan plan={0};
    int32_t dx=0,dy=0;
    const int diagonal=closeByte==0U;
    const CydTestSubtype10Diagonal* witness=diagonal&&player?CydTestSubtype10Diagonal_find(player->destX,player->destY,player->destAngle):NULL;
    if((diagonal?!witness:(closeByte!=37U&&closeByte!=38U))||!pos||pos->tileIndex!=871U||
       pos->worldX!=480U||pos->worldY!=1760U||!m||!m->alive||m->subtype!=10U||
       !player||player->targetMapId!=3U||
       (!diagonal&&(player->destX!=480||player->destY!=1696||player->destAngle!=192))||
       !EspPlayerView_cardinalBasis((uint8_t)player->destAngle,NULL,NULL,&dx,&dy,NULL))return 0;
    const int32_t tx=player->destX+(!diagonal&&closeByte<38U?2:1)*dx;
    const int32_t ty=player->destY+(!diagonal&&closeByte<38U?2:1)*dy;
    if(witness&&(tx!=witness->goalX||ty!=witness->goalY))return 0;
    const uint16_t oldClear=originPlaneClear,oldBlocked=originPlaneBlocked;
    rng.state.randTable[0]=2U;
    const int result=aiGoalPlan(129U,10U,pos->worldX,pos->worldY,tx,ty,&rng,&plan);
    originPlaneClear=oldClear;originPlaneBlocked=oldBlocked;
    const int ok=result==1&&plan.sourceTile==871U&&plan.destTile==(witness?witness->dest:903U)&&
        plan.traceMask==0xfb87U&&plan.visitCount==(witness?witness->visits:1U)&&plan.choice==(witness?witness->choice:1U)&&
        plan.tieRandUsed==1U&&plan.tieRand==2U&&rng.calls==1U&&
        rng.state.nextRand==1&&!rng.boundary;
    printf("[CYDTEST] SUBTYPE10-PATH %s sprite=129 close=%u targetX=%d targetY=%d source=%u dest=%u mask=%04x visits=%u choice=%u tie=%u localRng=%u status=%d publication=no\n",
           ok?"PASS":"FAIL",closeByte,(int)tx,(int)ty,(unsigned)plan.sourceTile,
           (unsigned)plan.destTile,(unsigned)plan.traceMask,(unsigned)plan.visitCount,
           (unsigned)plan.choice,(unsigned)plan.tieRand,(unsigned)rng.calls,result);
    return ok;
}
#endif

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
/* P2l-a: controlled occupancy on real native topology, strictly synchronous.
 * No position owner edits, renderer, live RNG, scheduler or publication.
 * Two distant inactive enemies act only as temporary linked blockers. */
int EspNativeGameplayMonsterMovement_cydTestSubtype10BlockedPath(void) {
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    const EspPlayerViewState* player=EspPlayerView_view();
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(129U);
    uint16_t blockers[2]={MOVE_NO_SPRITE,MOVE_NO_SPRITE};
    const uint16_t exits[2]={839U,903U};
    const uint16_t expected[4]={839U,903U,839U,871U};
    unsigned found=0U;
    if(!topology||!player||player->targetMapId!=3U||player->destX!=352||
       player->destY!=1632||player->destAngle!=0||!pos||pos->tileIndex!=871U||
       pos->worldX!=480U||pos->worldY!=1760U||
       EspNativeGameplayMonsterActivation_count()!=1U||
       !EspNativeGameplayMonsterActivation_isActive(129U))return 0;
    const uint32_t before=topology->stateFNV1a;
    const uint16_t nextOrder=topology->nextLinkOrder;
    const uint16_t oldClear=originPlaneClear,oldBlocked=originPlaneBlocked;
    for(uint32_t i=0U;i<topology->spriteCount&&found<2U;++i){
        uint8_t type,sub,baseType,baseSub;
        uint16_t link,order,baseLink,baseOrder;
        if(!EspMapSpriteTopology_getEntity(i,&type,&sub,&link,&order))return 0;
        if(i==129U||type!=MOVE_TYPE_ENEMY||
           (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
             (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
           !order||EspNativeGameplayMonsterActivation_isActive((uint16_t)i)||
           EspNativeGameplayMonsterMovementPublish_isProjected((uint16_t)i))continue;
        const uint16_t tile=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        const int dx=(int)(tile%32U)-7,dy=(int)(tile/32U)-27;
        if(dx*dx+dy*dy<64)continue;
        if(!EspMapSpriteTopology_getEntityBase(i,&baseType,&baseSub,&baseLink,&baseOrder)||
           baseType!=type||baseSub!=sub||baseLink!=link||baseOrder!=order)continue;
        blockers[found++]=(uint16_t)i;
    }
    if(found!=2U)return 0;
    for(unsigned occupancy=0U;occupancy<4U;++occupancy){
        EspMapSpriteTopologyRelink tx[2]={{0}};
        unsigned applied=0U;
        int ok=1;
        for(unsigned j=0U;j<2U;++j){
            if(!(occupancy&(1U<<j)))continue;
            if(!EspMapSpriteTopology_prepareRelink(blockers[j],exits[j],&tx[j])||
               !EspMapSpriteTopology_commitPreparedRelink(&tx[j])){ok=0;break;}
            applied|=1U<<j;
            uint8_t type,sub;
            uint16_t link,order;
            if(!EspMapSpriteTopology_getEntity(blockers[j],&type,&sub,&link,&order)||
               type!=MOVE_TYPE_ENEMY||link!=tx[j].linkStateAfter||
               order!=tx[j].linkOrderAfter){ok=0;break;}
        }
        ProbeRng rng={0};
        MovePlan plan={0};
        rng.state.randTable[0]=84U;
        rng.state.randTable[1]=2U;
        uint8_t special=0U;
        int result=-1;
        if(ok&&probeNextByte(&rng,&special)&&special==84U)
            result=aiGoalPlan(129U,10U,480,1760,416,1632,&rng,&plan);
        const int blocked=occupancy==3U;
        ok=ok&&result==(blocked?0:1)&&plan.sourceTile==871U&&
           plan.traceMask==0xfb87U&&rng.calls==(blocked?1U:2U)&&
           rng.state.nextRand==(blocked?1:2)&&!rng.boundary&&
           (blocked?(!plan.visitCount&&!plan.tieRandUsed&&!plan.deltaX&&!plan.deltaY):
            (plan.destTile==expected[occupancy]&&plan.visitCount&&
             plan.tieRandUsed==1U&&plan.tieRand==2U));
        for(unsigned j=2U;j>0U;--j){
            if((applied&(1U<<(j-1U)))&&
               !EspMapSpriteTopology_rollbackPreparedRelink(&tx[j-1U]))ok=0;
        }
        originPlaneClear=oldClear;originPlaneBlocked=oldBlocked;
        const int restored=topology->stateFNV1a==before&&topology->nextLinkOrder==nextOrder;
        printf("[CYDTEST] SUBTYPE10-BLOCKED-NATIVE %s occupancy=%u north=%u south=%u source=871 dest=%u status=%d visits=%u localRng=%u tieUsed=%u restored=%u publication=no\n",
               ok&&restored?"PASS":"FAIL",occupancy,(unsigned)blockers[0],(unsigned)blockers[1],
               (unsigned)(blocked&&result==0?871U:plan.destTile),result,
               (unsigned)plan.visitCount,(unsigned)rng.calls,(unsigned)plan.tieRandUsed,(unsigned)restored);
        if(!ok||!restored)return 0;
    }
    printf("[CYDTEST] SUBTYPE10-BLOCKED-NATIVE-CENSUS PASS open=3 blocked=1 topology=exact localPrefix=84 liveRng=0 turns=0 publication=no\n");
    return 1;
}

/* P2l-b: only the real planner window owns these links. Restore before
 * publishing the no-move suffix, yielding, or touching the renderer. */
typedef struct CydSubtype10BlockedLinks_s {
    EspMapSpriteTopologyRelink tx[2];
    uint32_t fnv;
    uint16_t nextOrder;
    unsigned applied;
} CydSubtype10BlockedLinks;

static int cydSubtype10BlockedRestore(CydSubtype10BlockedLinks* lease) {
    int ok=1;
    for(unsigned j=lease->applied;j>0U;--j)
        if(!EspMapSpriteTopology_rollbackPreparedRelink(&lease->tx[j-1U]))ok=0;
    lease->applied=0U;
    const EspMapSpriteTopologyView* t=EspMapSpriteTopology_view();
    return ok&&t&&t->stateFNV1a==lease->fnv&&t->nextLinkOrder==lease->nextOrder;
}

static int cydSubtype10BlockedBegin(CydSubtype10BlockedLinks* lease) {
    const EspMapSpriteTopologyView* t=EspMapSpriteTopology_view();
    const EspPlayerViewState* v=EspPlayerView_view();
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(129U);
    /* Both IDs were independently selected in both P2l-a physical runs.
     * Reject if the original topology/ownership has since changed. */
    const uint16_t blockers[2]={25U,44U}, exits[2]={839U,903U};
    if(!t||!v||v->targetMapId!=3U||v->destX!=352||v->destY!=1632||
       v->destAngle!=0||!pos||pos->tileIndex!=871U||pos->worldX!=480U||
       pos->worldY!=1760U||EspNativeGameplayMonsterActivation_count()!=1U||
       !EspNativeGameplayMonsterActivation_isActive(129U))return 0;
    lease->fnv=t->stateFNV1a;lease->nextOrder=t->nextLinkOrder;
    for(unsigned j=0U;j<2U;++j){
        uint8_t type,sub,baseType,baseSub;
        uint16_t link,order,baseLink,baseOrder;
        const uint16_t sprite=blockers[j];
        const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(sprite);
        const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(sprite);
        if(!m||!m->alive||!p||!EspMapSpriteTopology_getEntity(sprite,&type,&sub,&link,&order)||
           type!=MOVE_TYPE_ENEMY||!order||
           (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
             (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
           p->tileIndex!=(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)||
           EspNativeGameplayMonsterActivation_isActive(sprite)||
           EspNativeGameplayMonsterMovementPublish_isProjected(sprite)||
           !EspMapSpriteTopology_getEntityBase(sprite,&baseType,&baseSub,&baseLink,&baseOrder)||
           type!=baseType||sub!=baseSub||link!=baseLink||order!=baseOrder)goto reject;
        const int dx=(int)(p->tileIndex%32U)-7,dy=(int)(p->tileIndex/32U)-27;
        if(dx*dx+dy*dy<64||
           !EspMapSpriteTopology_prepareRelink(sprite,exits[j],&lease->tx[j])||
           !EspMapSpriteTopology_commitPreparedRelink(&lease->tx[j]))goto reject;
        ++lease->applied;
        if(!EspMapSpriteTopology_getEntity(sprite,&type,&sub,&link,&order)||
           type!=MOVE_TYPE_ENEMY||link!=lease->tx[j].linkStateAfter||
           order!=lease->tx[j].linkOrderAfter)goto reject;
    }
    return 1;
reject:
    if(!cydSubtype10BlockedRestore(lease))
        printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE-PLAN FAIL rollback=0\n");
    return 0;
}
#endif

static int findCandidate(const EspPlayerViewState* playerView,
                         MovementCandidate* outCandidate,
                         uint32_t* outCandidates) {
    const EspNativeGameplayMonsterView* monsters = EspNativeGameplayMonsterState_view();
    uint32_t candidates = 0U;
    uint32_t i;

    if (outCandidate != NULL) memset(outCandidate, 0, sizeof(*outCandidate));
    if (outCandidates != NULL) *outCandidates = 0U;
    if (playerView == NULL || outCandidate == NULL || outCandidates == NULL ||
        monsters == NULL || monsters->records == NULL ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        !centeredCoordinate(playerView->destX) ||
        !centeredCoordinate(playerView->destY)) {
        printf("[MONSTERMOVE] CANDIDATE-STATE cause=preflight player=%p out=%p countOut=%p monsters=%p records=%p view=%d,%d dest=%d,%d centered=%u/%u\n",
               (const void*)playerView,
               (void*)outCandidate,
               (void*)outCandidates,
               (const void*)monsters,
               monsters != NULL ? (const void*)monsters->records : NULL,
               playerView != NULL ? (int)playerView->viewX : -1,
               playerView != NULL ? (int)playerView->viewY : -1,
               playerView != NULL ? (int)playerView->destX : -1,
               playerView != NULL ? (int)playerView->destY : -1,
               playerView != NULL ?
                   (unsigned int)centeredCoordinate(playerView->destX) : 0U,
               playerView != NULL ?
                   (unsigned int)centeredCoordinate(playerView->destY) : 0U);
        return 0;
    }

    for (i = 0U; i < monsters->count; ++i) {
        const EspNativeGameplayMonsterRecord* monster = &monsters->records[i];
        const EspNativeGameplayMonsterPositionRecord* position;
        uint8_t type;
        uint8_t subtype;
        uint16_t linkState;
        uint16_t linkOrder;
        uint8_t weaponId;
        int64_t dx;
        int64_t dy;

        if (monster->alive == 0U || monster->subtype >= 14U ||
            (monster->subtype == MOVE_SUBTYPE_SPECIAL_AI
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
             && !CydTestCrateRng_subtype10MoveArmed(monster->spriteIndex)
#endif
            ) ||
            !EspNativeGameplayMonsterActivation_isActive(monster->spriteIndex)) {
            continue;
        }
        if (!EspMapSpriteTopology_getEntity(monster->spriteIndex,
                                            &type, &subtype,
                                            &linkState, &linkOrder)) {
            printf("[MONSTERMOVE] CANDIDATE-STATE sprite=%u subtype=%u cause=topology-read-failed positionFNV=%08x\n",
                   (unsigned int)monster->spriteIndex,
                   (unsigned int)monster->subtype,
                   (unsigned int)EspNativeGameplayMonsterPosition_fingerprint());
            return 0;
        }
        (void)linkOrder;
        if (type != MOVE_TYPE_ENEMY || subtype != monster->subtype ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_ALIVE) == 0U) {
            continue;
        }
        position = EspNativeGameplayMonsterPosition_find(monster->spriteIndex);
        if (position == NULL ||
            position->tileIndex !=
                (uint16_t)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)) {
            const uint16_t topologyTile =
                (uint16_t)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
            printf("[MONSTERMOVE] CANDIDATE-STATE sprite=%u subtype=%u cause=%s posTile=%u topoTile=%u pos=%u,%u link=%04x order=%u positionFNV=%08x projected=%u\n",
                   (unsigned int)monster->spriteIndex,
                   (unsigned int)monster->subtype,
                   position == NULL ? "position-missing" : "position-topology-mismatch",
                   position != NULL ? (unsigned int)position->tileIndex : 0xffffU,
                   (unsigned int)topologyTile,
                   position != NULL ? (unsigned int)position->worldX : 0xffffU,
                   position != NULL ? (unsigned int)position->worldY : 0xffffU,
                   (unsigned int)linkState,
                   (unsigned int)linkOrder,
                   (unsigned int)EspNativeGameplayMonsterPosition_fingerprint(),
                   (unsigned int)EspNativeGameplayMonsterMovementPublish_isProjected(
                       monster->spriteIndex));
            return 0;
        }

        weaponId = monsterAttacks[(uint32_t)monster->subtype * 2U +
                                  (monster->alternateAttack != 0U ? 1U : 0U)];
        if (weaponId >= MOVE_WEAPON_COUNT || movementWeapons[weaponId].valid == 0U) {
            continue;
        }
        dx = (int64_t)position->worldX - playerView->destX;
        dy = (int64_t)position->worldY - playerView->destY;
        if (dx == 0 && dy == 0) continue;

        ++candidates;
        if (candidates == 1U) {
            outCandidate->monster = monster;
            outCandidate->position = position;
            outCandidate->worldDistance = (uint32_t)(dx * dx + dy * dy);
            outCandidate->tileIndex = position->tileIndex;
            outCandidate->weaponId = weaponId;
        }
    }

    *outCandidates = candidates;
    return 1;
}

static int attackReady(const MovementCandidate* candidate,
                       const EspPlayerViewState* playerView,
                       int* outReady, uint8_t* aiByte) {
    if (candidate==NULL || candidate->monster==NULL ||
        candidate->position==NULL || playerView==NULL) return 0;
    return EspNativeGameplayMonsterTurn_movementGate(
        candidate->monster->spriteIndex,candidate->position->tileIndex,
        outReady,aiByte);
}

static int syncOwner(void) {
    const EspNativeGameplayMonsterTurnView* turn = EspNativeGameplayMonsterActivation_turnView();
    const EspNativeGameplayMonsterPositionView* positions;

    if (turn == NULL || turn->active != 1U || turn->sourceArenaFNV1a == 0U ||
        !EspNativeGameplayMonsterPosition_ensure()) {
        return 0;
    }
    positions = EspNativeGameplayMonsterPosition_view();
    if (positions == NULL || positions->active != 1U ||
        positions->sourceArenaFNV1a != turn->sourceArenaFNV1a) {
        return 0;
    }

    if (movementView.active == 0U ||
        movementView.sourceArenaFNV1a != turn->sourceArenaFNV1a) {
        memset(&movementView, 0, sizeof(movementView));
#if DOOMRPG_PERF_GAME_P1
        navSampleCount = 0U;
        navImpSampleCount = 0U;
#endif
        movementView.sourceArenaFNV1a = turn->sourceArenaFNV1a;
        movementView.observedMovementDeferredTurns = turn->movementDeferredTurns;
        observedNoAttackTurns = turn->noAttackTurns;
        movementView.lastSpriteIndex = MOVE_NO_SPRITE;
        movementView.lastSourceTile = MOVE_NO_SPRITE;
        movementView.lastDestTile = MOVE_NO_SPRITE;
        movementView.lastPositionFNV1a = positions->stateFNV1a;
        movementView.active = 1U;
        printf("[MONSTERMOVE] READY arena=%08x ownerBytes=%u positionRecordBytes=%u mode=planner-probe+position-rollback trigger=no-immediate-attack|ranged-ai>=217 activation=shared-map-session-single-active aiGoal=legacy-cardinal calcPath=2-step+special-plane traceMask=%04x subtypeMask=legacy rng=local-copy-boundary-fail-closed rendererPublish=deferred topologyRelink=deferred liveMove=no\n",
               (unsigned int)movementView.sourceArenaFNV1a,
               (unsigned int)positions->ownerBytes,
               (unsigned int)sizeof(EspNativeGameplayMonsterPositionRecord),
               (unsigned int)MOVE_TRACE_LEGACY_MASK);
    }
    return 1;
}

void EspNativeGameplayMonsterMovement_reset(void) {
    memset(&movementView, 0, sizeof(movementView));
#if DOOMRPG_PERF_GAME_P1
    navSampleCount = 0U;
    navImpSampleCount = 0U;
#endif
    observedNoAttackTurns = 0U;
    movementView.lastSpriteIndex = MOVE_NO_SPRITE;
    movementView.lastSourceTile = MOVE_NO_SPRITE;
    movementView.lastDestTile = MOVE_NO_SPRITE;
}

const EspNativeGameplayMonsterMovementView* EspNativeGameplayMonsterMovement_view(void) {
    return syncOwner() ? &movementView : NULL;
}

void EspNativeGameplayMonsterMovement_service(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspNativeGameplayMonsterTurnView* turn;
    const EspPlayerViewState* playerView;
    const EspNativeGameplayTurnState* dispatch;
    MovementCandidate candidate;
    uint32_t candidates;
    uint32_t deferredCount;
    uint32_t noAttackCount;
    uint32_t triggerCount;
    const char* trigger;
    ProbeRng probeRng;
    uint8_t aiDecision = 0U;
    uint8_t expectedAiByte = 0U;
    uint8_t aiDecisionUsed = 0U;
    uint8_t closeDecision = 0U;
    uint8_t closeDecisionUsed = 0U;
    int rangedTrigger = 0;
    int immediateAttack;
    int i7;
    int i8;
    int32_t targetX;
    int32_t targetY;
    MovePlan plan;
    int planStatus;
    EspNativeGameplayMonsterPositionRecord positionBefore;
    EspNativeGameplayMonsterPositionRecord positionAfter;
    const EspNativeGameplayMonsterPositionRecord* positionFinal;
    uint32_t positionFNVBefore;
    uint32_t positionFNVCommitted;
    uint32_t positionFNVAfter;
    Random_t liveRandomBefore;
    int positionExact;
    int randomExact;

    if (doomRpg == NULL || !syncOwner()) return;
    turn = EspNativeGameplayMonsterActivation_turnView();
    if (turn == NULL) return;
    deferredCount = turn->movementDeferredTurns;
    noAttackCount = turn->noAttackTurns;
    if (deferredCount == movementView.observedMovementDeferredTurns &&
        noAttackCount == observedNoAttackTurns) {
        return;
    }

    if (deferredCount != movementView.observedMovementDeferredTurns &&
        noAttackCount != observedNoAttackTurns) {
        printf("[MONSTERMOVE] DEFER moveObserved=%u moveCurrent=%u noAttackObserved=%u noAttackCurrent=%u cause=dual-trigger-or-sequence-gap mutation=no rngConsumed=0\n",
               (unsigned int)movementView.observedMovementDeferredTurns,
               (unsigned int)deferredCount,
               (unsigned int)observedNoAttackTurns,
               (unsigned int)noAttackCount);
        movementView.observedMovementDeferredTurns = deferredCount;
        observedNoAttackTurns = noAttackCount;
        ++movementView.ambiguousGeometry;
        return;
    }

    if (deferredCount != movementView.observedMovementDeferredTurns) {
        if (deferredCount != movementView.observedMovementDeferredTurns + 1U) {
            printf("[MONSTERMOVE] DEFER observed=%u current=%u cause=movement-turn-gap mutation=no rngConsumed=0\n",
                   (unsigned int)movementView.observedMovementDeferredTurns,
                   (unsigned int)deferredCount);
            movementView.observedMovementDeferredTurns = deferredCount;
            ++movementView.ambiguousGeometry;
            return;
        }
        movementView.observedMovementDeferredTurns = deferredCount;
        rangedTrigger = 1;
        trigger = "RANGED-AI";
        triggerCount = deferredCount;
    }
    else {
        if (noAttackCount != observedNoAttackTurns + 1U) {
            printf("[MONSTERMOVE] DEFER observed=%u current=%u cause=no-attack-turn-gap mutation=no rngConsumed=0\n",
                   (unsigned int)observedNoAttackTurns,
                   (unsigned int)noAttackCount);
            observedNoAttackTurns = noAttackCount;
            ++movementView.ambiguousGeometry;
            return;
        }
        observedNoAttackTurns = noAttackCount;
        trigger = "NO-IMMEDIATE-ATTACK";
        triggerCount = noAttackCount;
    }

    movementView.lastReason = turn->lastReason;
    ++movementView.probes;

    playerView = EspPlayerView_view();
    dispatch = EspNativeGameplayDispatch_view();
    if (playerView == NULL || dispatch == NULL || dispatch->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle ||
        !((dispatch->viewStepX == MOVE_TILE_SIZE && dispatch->viewStepY == 0) ||
          (dispatch->viewStepX == -MOVE_TILE_SIZE && dispatch->viewStepY == 0) ||
          (dispatch->viewStepX == 0 && dispatch->viewStepY == MOVE_TILE_SIZE) ||
          (dispatch->viewStepX == 0 && dispatch->viewStepY == -MOVE_TILE_SIZE))) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u cause=player-orientation-not-ready mutation=no rngConsumed=0\n",
               trigger, (unsigned int)triggerCount);
        return;
    }

    memset(&candidate, 0, sizeof(candidate));
    if (!findCandidate(playerView, &candidate, &candidates)) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u cause=candidate-state-not-ready mutation=no rngConsumed=0\n",
               trigger, (unsigned int)triggerCount);
        return;
    }
    if (candidates != 1U || candidate.monster == NULL || candidate.position == NULL) {
        uint32_t activeCount = EspNativeGameplayMonsterActivation_count();
        ++movementView.ambiguousGeometry;
        if (candidates == 0U && activeCount == 0U) {
            DRPG_LOGT("[MONSTERMOVE] DEFER trigger=%s n=%u candidates=%u activeCount=%u cause=active-order-not-owned mutation=no rngConsumed=0\n",
                      trigger, (unsigned int)triggerCount,
                      (unsigned int)candidates,
                      (unsigned int)activeCount);
        }
        else {
            DRPG_LOGI("[MONSTERMOVE] DEFER trigger=%s n=%u candidates=%u activeCount=%u cause=active-order-not-owned mutation=no rngConsumed=0\n",
                      trigger, (unsigned int)triggerCount,
                      (unsigned int)candidates,
                      (unsigned int)activeCount);
        }
        return;
    }

    if (!attackReady(&candidate, playerView, &immediateAttack, &expectedAiByte)) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u sprite=%u cause=attack-readiness-not-ready mutation=no rngConsumed=0\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex);
        return;
    }
    if ((rangedTrigger != 0 && !immediateAttack) ||
        (rangedTrigger == 0 && immediateAttack)) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] REPLAY-MISMATCH trigger=%s n=%u sprite=%u immediateAttack=%s producerPath=%s mutation=no rngConsumed=0\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex,
               immediateAttack ? "yes" : "no",
               rangedTrigger != 0 ? "ranged-ai" : "no-attack");
        return;
    }

    liveRandomBefore = (*EspNativeProcessRng_live());
    memset(&probeRng, 0, sizeof(probeRng));
    probeRng.state = liveRandomBefore;
    i7 = (1 + (int)movementWeapons[candidate.weaponId].rangeMin) / 2;

    if (immediateAttack) {
        if (i7 == 0) {
            ++movementView.collisionDeferred;
            printf("[MONSTERMOVE] REPLAY-MISMATCH trigger=%s n=%u sprite=%u immediateAttack=yes rangeGate=0 expected=attack mutation=no rngConsumed=0\n",
                   trigger, (unsigned int)triggerCount,
                   (unsigned int)candidate.monster->spriteIndex);
            return;
        }
        if (!probeNextByte(&probeRng, &aiDecision)) {
            ++movementView.rngBoundaryDeferred;
            printf("[MONSTERMOVE] RNG-BOUNDARY-DEFER trigger=%s n=%u sprite=%u nextRand=%d stage=ai-decision hiddenGenerator=untouched-by-movement-probe mutation=no\n",
                   trigger, (unsigned int)triggerCount,
                   (unsigned int)candidate.monster->spriteIndex,
                   liveRandomBefore.nextRand);
            return;
        }
        aiDecisionUsed = 1U;
        if (aiDecision < 217U || aiDecision != expectedAiByte) {
            ++movementView.collisionDeferred;
            printf("[MONSTERMOVE] REPLAY-MISMATCH trigger=%s n=%u sprite=%u aiRand=%u expected=>=217 randomLive=untouched mutation=no\n",
                   trigger, (unsigned int)triggerCount,
                   (unsigned int)candidate.monster->spriteIndex,
                   (unsigned int)aiDecision);
            return;
        }
    }

    i8 = (i7 * MOVE_TILE_SIZE) * (i7 * MOVE_TILE_SIZE);
    targetX = playerView->destX + dispatch->viewStepX;
    targetY = playerView->destY + dispatch->viewStepY;
    if (candidate.worldDistance <= (uint32_t)i8 &&
        (candidate.position->worldX == (uint16_t)playerView->destX ||
         candidate.position->worldY == (uint16_t)playerView->destY)) {
        if (!probeNextByte(&probeRng, &closeDecision)) {
            ++movementView.rngBoundaryDeferred;
            printf("[MONSTERMOVE] RNG-BOUNDARY-DEFER trigger=%s n=%u sprite=%u nextRand=%d stage=close-bias rngCalls=%u hiddenGenerator=untouched-by-movement-probe mutation=no\n",
                   trigger, (unsigned int)triggerCount,
                   (unsigned int)candidate.monster->spriteIndex,
                   probeRng.state.nextRand,
                   (unsigned int)probeRng.calls);
            return;
        }
        closeDecisionUsed = 1U;
        if (closeDecision < 38U) {
            if ((int32_t)candidate.position->worldX < playerView->destX) targetX -= MOVE_TILE_SIZE;
            else if ((int32_t)candidate.position->worldX > playerView->destX) targetX += MOVE_TILE_SIZE;
            if ((int32_t)candidate.position->worldY < playerView->destY) targetY -= MOVE_TILE_SIZE;
            else if ((int32_t)candidate.position->worldY > playerView->destY) targetY += MOVE_TILE_SIZE;
        }
    }

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    CydSubtype10BlockedLinks blockedLease={0};
    const int blockedFixture=CydTestCrateRng_subtype10BlockedArmed(candidate.monster->spriteIndex);
    if(blockedFixture&&(rangedTrigger||immediateAttack||targetX!=416||targetY!=1632||
        probeRng.calls||!CydTestCrateRng_exact(1)||!cydSubtype10BlockedBegin(&blockedLease)))return;
#endif
    memset(&plan, 0, sizeof(plan));
#if DOOMRPG_PERF_GAME_P1
    EspPerfTraceCache_begin(&traceCache);
    EspPerfGameP1_phaseBegin(6, (uint64_t)esp_timer_get_time());
    (void)EspPerfSpatialSprite_begin(&EspPerfGameP1_spatialSpriteIndex);
    EspPerfGameP1_lineBuild(EspPerfSpatialLine_begin(&EspPerfGameP1_spatialLineIndex, lineEntityTile));
#endif
    originPlaneClear = originPlaneBlocked = 0U;
    planStatus = aiGoalPlan(candidate.monster->spriteIndex,
                            candidate.monster->subtype,
                            (int32_t)candidate.position->worldX,
                            (int32_t)candidate.position->worldY,
                            targetX, targetY, &probeRng, &plan);
#if DOOMRPG_PERF_GAME_P1
    EspPerfGameP1_phaseEnd(6, (uint64_t)esp_timer_get_time());
    EspPerfSpatialLine_end(&EspPerfGameP1_spatialLineIndex);
    EspPerfSpatialSprite_end(&EspPerfGameP1_spatialSpriteIndex);
    EspPerfTraceCache_end(&traceCache);
    /* Independent bounded Imp quota; existing Phantom witness unchanged.
     * Imp sample IDs 49..80 avoid collisions with the first-plan quota.
     * Capture only successful plans here; existing NO-MOVE remains explicit. */
    if (planStatus == 1 &&
        (((candidate.monster->subtype == 4U || candidate.monster->subtype == 13U) && navSampleCount < 48U) ||
         (candidate.monster->subtype == 3U && navImpSampleCount < 32U))) {
        const int isImp = candidate.monster->subtype == 3U;
        const unsigned sample = isImp ? 48U + (++navImpSampleCount) : ++navSampleCount;
        /* Capture late Imp pursuit (samples 61..64), not the initial approach. */
        if ((!isImp && sample <= 4U) || (isImp && navImpSampleCount >= 13U && navImpSampleCount <= 16U))
            EspAi14NavGeometry_capture("first", sample, candidate.monster->spriteIndex,
            candidate.position->worldX, candidate.position->worldY, lineEntityTile);
        printf("[AI14NAV] phase=first sprite=%u sub=%u src=%d,%d target=%d,%d dst=%u mask=%04x score=%d,%d,%d,%d bits=%02x,%02x,%02x,%02x ties=%u byte=%u choice=%u goal=%u player=%d,%d angle=%d rngBefore=%d rngAfter=%d calls=%u sample=%u\n",
               (unsigned)candidate.monster->spriteIndex, (unsigned)candidate.monster->subtype, (int)candidate.position->worldX, (int)candidate.position->worldY,
               (int)targetX, (int)targetY, (unsigned)plan.destTile, (unsigned)plan.traceMask,
               plan.navScore[0], plan.navScore[1], plan.navScore[2], plan.navScore[3],
               (unsigned)plan.navTraceBits[0], (unsigned)plan.navTraceBits[1],
               (unsigned)plan.navTraceBits[2], (unsigned)plan.navTraceBits[3],
               (unsigned)plan.visitCount, (unsigned)plan.tieRand, (unsigned)plan.choice,
               (unsigned)1U, (int)playerView->destX, (int)playerView->destY, (int)playerView->destAngle,
               (int)liveRandomBefore.nextRand, (int)probeRng.state.nextRand, (unsigned)probeRng.calls, sample);
    }
#endif
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(blockedFixture){
        const int restored=cydSubtype10BlockedRestore(&blockedLease);
        const int exact=restored&&planStatus==0&&plan.sourceTile==871U&&
            plan.traceMask==0xfb87U&&!plan.visitCount&&!plan.tieRandUsed&&
            !plan.deltaX&&!plan.deltaY&&!probeRng.calls&&!probeRng.boundary&&
            !memcmp(&probeRng.state,&liveRandomBefore,sizeof liveRandomBefore)&&
            CydTestCrateRng_exact(1);
        printf("[CYDTEST] SUBTYPE10-BLOCKED-LIVE-PLAN %s sprite=129 north=25 south=44 source=871 dest=871 status=%d visits=%u suffixRng=%u tieUsed=%u restored=%u\n",
            exact?"PASS":"FAIL",planStatus,(unsigned)plan.visitCount,
            (unsigned)probeRng.calls,(unsigned)plan.tieRandUsed,(unsigned)restored);
        if(!exact)return;
    }
#endif
    if (originPlaneClear != 0U || originPlaneBlocked != 0U) {
        printf("[AI14PLANE] planner=first sprite=%u goal=%u originClear=%u originBlocked=%u planStatus=%d\n",
               (unsigned int)candidate.monster->spriteIndex, (unsigned int)1U,
               (unsigned int)originPlaneClear, (unsigned int)originPlaneBlocked, planStatus);
    }
    if (planStatus == -3 || probeRng.boundary != 0U) {
        ++movementView.rngBoundaryDeferred;
        printf("[MONSTERMOVE] RNG-BOUNDARY-DEFER trigger=%s n=%u sprite=%u stage=visit-choice rngCalls=%u hiddenGenerator=untouched-by-movement-probe mutation=no\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex,
               (unsigned int)probeRng.calls);
        return;
    }
    if (planStatus == -2) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u sprite=%u cause=calcPath-special-plane-corpus-needed mask=%04x rngCalls=%u mutation=no\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex,
               (unsigned int)movementMaskForSubtype(candidate.monster->subtype),
               (unsigned int)probeRng.calls);
        return;
    }
    if (planStatus < 0) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u sprite=%u cause=planner-not-ready rngCalls=%u mutation=no\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex,
               (unsigned int)probeRng.calls);
        return;
    }
    if (planStatus == 0) {
        /* No legal direction is a real legacy outcome, not a failed render
         * or ambiguous trace. Capture only the AI prefix (no tie draw). */
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
        if(candidate.monster->subtype==MOVE_SUBTYPE_SPECIAL_AI &&
           !CydTestCrateRng_subtype10NoMovePlan(candidate.monster->spriteIndex,
              targetX,targetY,movementMaskForSubtype(candidate.monster->subtype),
              candidate.position->tileIndex,probeRng.calls))return;
#endif
        EspNativeGameplayMonsterMovementPublish_captureNoMove(
            candidate.position,(uint8_t)probeRng.calls);
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] NO-MOVE trigger=%s n=%u sprite=%u sourceTile=%u target=%d,%d mask=%04x visitCount=0 rngCalls=%u legacyFallbackAttack=publication-pending randomLive=untouched mutation=no\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex,
               (unsigned int)candidate.position->tileIndex,
               (int)targetX, (int)targetY,
               (unsigned int)movementMaskForSubtype(candidate.monster->subtype),
               (unsigned int)probeRng.calls);
        return;
    }

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(candidate.monster->subtype==MOVE_SUBTYPE_SPECIAL_AI &&
       !CydTestCrateRng_subtype10MovePlan(candidate.monster->spriteIndex,targetX,targetY,
            plan.traceMask,plan.sourceTile,plan.destTile,probeRng.calls))return;
#endif
    positionFNVBefore = EspNativeGameplayMonsterPosition_fingerprint();
    if (!EspNativeGameplayMonsterMovementActivation_prepareCardinalMove(
            candidate.monster->spriteIndex, plan.deltaX, plan.deltaY,
            &positionBefore, &positionAfter) ||
        positionBefore.tileIndex != plan.sourceTile ||
        positionAfter.tileIndex != plan.destTile ||
        !EspNativeGameplayMonsterPosition_commitPrepared(&positionBefore,
                                                         &positionAfter)) {
        ++movementView.collisionDeferred;
        printf("[MONSTERMOVE] DEFER trigger=%s n=%u sprite=%u cause=position-transaction-prepare-or-commit mutation=no-published rngLive=untouched\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex);
        return;
    }
    positionFNVCommitted = EspNativeGameplayMonsterPosition_fingerprint();
    if (!EspNativeGameplayMonsterPosition_rollbackPrepared(&positionAfter,
                                                           &positionBefore)) {
        printf("[MONSTERMOVE] FATAL-PROBE trigger=%s n=%u sprite=%u cause=position-rollback-failed liveMove=NO rendererPublish=deferred\n",
               trigger, (unsigned int)triggerCount,
               (unsigned int)candidate.monster->spriteIndex);
        return;
    }
    positionFNVAfter = EspNativeGameplayMonsterPosition_fingerprint();
    positionFinal = EspNativeGameplayMonsterPosition_find(candidate.monster->spriteIndex);
    positionExact = positionFinal != NULL &&
                    memcmp(positionFinal, &positionBefore,
                           sizeof(positionBefore)) == 0 &&
                    positionFNVAfter == positionFNVBefore;
    randomExact = memcmp(EspNativeProcessRng_live(), &liveRandomBefore,
                         sizeof(liveRandomBefore)) == 0;

    ++movementView.plannedMoves;
    ++movementView.rollbackMoves;
    movementView.lastSpriteIndex = candidate.monster->spriteIndex;
    movementView.lastSourceTile = plan.sourceTile;
    movementView.lastDestTile = plan.destTile;
    movementView.lastPositionFNV1a = positionFNVAfter;

    /* Keep the full rollback witness on failure even in normal firmware.
     * Successful per-member evidence belongs to bringup, not the UART budget. */
#if DOOMRPG_LOG_LEVEL < DOOMRPG_LOG_TRACE
    if (!positionExact || !randomExact)
#endif
    printf("[MONSTERMOVE] PROBE trigger=%s n=%u reason=%u sprite=%u subtype=%u weapon=%u sourceTile=%u source=%u,%u target=%d,%d destTile=%u delta=%d,%d immediateAttack=%s aiRand=%s%u closeRand=%s%u visitCount=%u tieRand=%u choice=%u mask=%04x rngCalls=%u rngBoundary=no randomLiveUntouched=%s positionFNV=%08x->%08x->%08x positionRollback=%s rendererPublish=deferred topologyRelink=deferred liveMove=no mutation=no\n",
           trigger,
           (unsigned int)triggerCount,
           (unsigned int)turn->lastReason,
           (unsigned int)candidate.monster->spriteIndex,
           (unsigned int)candidate.monster->subtype,
           (unsigned int)candidate.weaponId,
           (unsigned int)plan.sourceTile,
           (unsigned int)positionBefore.worldX,
           (unsigned int)positionBefore.worldY,
           (int)targetX, (int)targetY,
           (unsigned int)plan.destTile,
           (int)plan.deltaX, (int)plan.deltaY,
           immediateAttack ? "yes" : "no",
           aiDecisionUsed != 0U ? "value/" : "unused/",
           (unsigned int)aiDecision,
           closeDecisionUsed != 0U ? "value/" : "unused/",
           (unsigned int)closeDecision,
           (unsigned int)plan.visitCount,
           (unsigned int)plan.tieRand,
           (unsigned int)plan.choice,
           (unsigned int)plan.traceMask,
           (unsigned int)probeRng.calls,
           randomExact ? "yes" : "NO",
           (unsigned int)positionFNVBefore,
           (unsigned int)positionFNVCommitted,
           (unsigned int)positionFNVAfter,
           positionExact ? "yes" : "NO");
}

