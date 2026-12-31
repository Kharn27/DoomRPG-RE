#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "esp_native_process_rng_owner.h"

#include "doomrpg_log.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_line_state.h"
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_state.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_level_up.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_three_goal_turn.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_monster_projectile204_contract.h"
#include "esp_native_rng_replay_guard.h"
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "esp_native_subtype10_replay.h"
#include "cyd_test_crate_rng.h"
#endif
#include "esp_native_gameplay_player_state.h"
#include "esp_player_view_state.h"
#include "esp_player_fresh_map_state.h"

#define TURN_TRACE_MASK 0x5687U
#define TURN_MAP_WIDTH 32U
#define TURN_TILE_SIZE 64
#define TURN_TILE_CENTER 32
#define TURN_NO_SPRITE 0xffffU
#define TURN_TYPE_ENEMY 1U
#define TURN_TYPE_DESTRUCTIBLE 12U
#define TURN_TYPE_SPECIAL_TRACE 14U
#define TURN_SPECIAL_TRACE_ENTITY_FLAG 0x00020000UL
#define TURN_SPECIAL_TRACE_Y_MASK 0x00180000UL
#define TURN_SPECIAL_TRACE_X_MASK 0x00600000UL
#define TURN_LINE_ENTITY_DEF_BASE 305U
#define TURN_LINE_ENTITY_FALLBACK_FLAGS 0x00000018UL
#define TURN_LINE_GEOMETRY_AXIS_X 0x00000008UL
#define TURN_LINE_GEOMETRY_AXIS_NEG 0x00000010UL
#define TURN_LINE_GEOMETRY_Y_NUDGE 0x00000100UL
#define TURN_LINE_GEOMETRY_X_NUDGE 0x00000200UL
#define TURN_LINE_ENTITY_NUDGE_Y_NEG 0x00000800UL
#define TURN_LINE_ENTITY_NUDGE_X_POS 0x00002000UL
#define TURN_LINE_ENTITY_NUDGE_Y_POS 0x00001000UL
#define TURN_LINE_ENTITY_NUDGE_X_NEG 0x00004000UL
#define TURN_SUBTYPE_SPECIAL_AI 10U
#define TURN_MONSTER_WEAPON_COUNT 19U
#define TURN_HIT_MISS 0U
#define TURN_HIT_NORMAL 1U
#define TURN_HIT_CRIT 2U

#define TURN_PENDING_NONE 0U
#define TURN_PENDING_PASS 1U
#define TURN_PENDING_AUTOMAP_BLOCKED_MOVE 2U
#define TURN_PENDING_SELECT_DOOR 3U

/* Exact CombatEntity.c subtype -> primary/alternate weapon table. */
static const uint8_t monsterAttacks[28] = {
    2U, 3U, 12U, 13U, 4U, 4U, 15U, 12U, 13U, 14U, 13U, 12U, 15U, 13U,
    15U, 14U, 7U, 12U, 7U, 3U, 15U, 15U, 16U, 17U, 7U, 17U, 12U, 13U
};

/* Exact Combat monsterWpInfo NUMSHOTS field, one value per subtype. */
static const uint8_t monsterShots[14] = {
    1U, 1U, 3U, 1U, 3U, 1U, 3U, 1U, 1U, 1U, 1U, 1U, 1U, 3U
};

/* Ordinary projectile presentation consumes the existing native profile.
 * No new attack, damage, shot timing, RNG draw, or per-monster storage. */
uint8_t EspNativeMonsterProjectile204_shots(uint8_t subtype,
                                            uint8_t alternateAttack) {
    if (subtype >= sizeof(monsterShots) || alternateAttack > 1U ||
        subtype == TURN_SUBTYPE_SPECIAL_AI) return 0U;
    const uint8_t weapon = monsterAttacks[(uint32_t)subtype * 2U + alternateAttack];
    const uint8_t shots = monsterShots[subtype];
    return weapon == 15U && shots >= 1U && shots <= 3U ? shots : 0U;
}

typedef struct MonsterWeaponSpec_s {
    uint8_t strMin;
    uint8_t strMax;
    uint8_t rangeMin;
    uint8_t rangeMax;
    uint8_t armorSplit;
    uint8_t valid;
} MonsterWeaponSpec;

/* Only attack IDs reachable from monsterAttacks[] are populated. The values are
 * copied from Combat_init(); target-player weapon multiplier is always neutral
 * 256 because Player CombatEntity.mType is -1 in the legacy engine. */
static const MonsterWeaponSpec monsterWeapons[TURN_MONSTER_WEAPON_COUNT] = {
    {0U, 0U, 0U, 0U, 0U, 0U},
    {0U, 0U, 0U, 0U, 0U, 0U},
    {6U, 7U, 5U, 80U, 102U, 1U}, /* 2 pistol */
    {6U, 10U, 2U, 80U, 128U, 1U}, /* 3 shotgun */
    {3U, 6U, 3U, 90U, 102U, 1U}, /* 4 chaingun */
    {0U, 0U, 0U, 0U, 0U, 0U},
    {0U, 0U, 0U, 0U, 0U, 0U},
    {15U, 36U, 8U, 70U, 128U, 1U}, /* 7 rocket */
    {0U, 0U, 0U, 0U, 0U, 0U},
    {0U, 0U, 0U, 0U, 0U, 0U},
    {0U, 0U, 0U, 0U, 0U, 0U},
    {0U, 0U, 0U, 0U, 0U, 0U},
    {3U, 5U, 0U, 90U, 128U, 1U}, /* 12 melee 1 */
    {4U, 7U, 0U, 80U, 128U, 1U}, /* 13 melee 2 */
    {5U, 15U, 0U, 70U, 128U, 1U}, /* 14 melee 3 */
    {4U, 10U, 3U, 85U, 128U, 1U}, /* 15 missile */
    {10U, 20U, 3U, 75U, 128U, 1U}, /* 16 boss missile */
    {15U, 30U, 2U, 80U, 128U, 1U}, /* 17 rocket missile */
    {0U, 0U, 0U, 0U, 0U, 0U}
};

typedef struct MonsterTurnRoll_s {
    int32_t totalDamage;
    int32_t totalArmorDamage;
    int32_t firstCalcHit;
    int32_t firstCritLimit;
    uint32_t rngCalls;
    uint32_t missProjectileRngCalls;
    uint8_t firstRandHit;
    uint8_t firstRandDamage;
    uint8_t loops;
    uint8_t hitLoops;
    uint8_t gotCrit;
} MonsterTurnRoll;

typedef struct MonsterTurnCandidate_s {
    const EspNativeGameplayMonsterRecord* monster;
    uint32_t worldDistance;
    uint16_t tileIndex;
    uint8_t weaponId;
    uint8_t loops;
    uint8_t barrelTarget;
    uint16_t targetSprite;
    uint16_t targetTile;
} MonsterTurnCandidate;

/* Read-only identity of the first sprite blocker found by the existing
 * direct-player attack trace. Not an attack transaction or a world handle. */
typedef struct MonsterTurnTraceTarget_s {
    uint16_t sprite;
    uint16_t tile;
    uint8_t type;
    uint8_t subtype;
} MonsterTurnTraceTarget;

typedef struct MonsterTurnOwner_s {
    EspNativeGameplayMonsterTurnView view;
    int32_t lastViewX;
    int32_t lastViewY;
    int32_t lastViewAngle;
    uint32_t observedCombatAttacks;
    uint32_t pendingPassSequence;
    uint32_t pendingAttackSequence;
    uint8_t viewBaseline;
    uint8_t combatBaseline;
    uint8_t passPending;
    uint8_t attackPending;
    uint32_t barrelProbe;
    uint16_t barrelSprite;
    uint16_t barrelTile;
    /* One synchronous active-member decision, never persisted. */
    uint32_t movementGateTurn;
    uint32_t fallbackProbe;
    uint16_t movementGateSprite;
    uint16_t movementGateTile;
    uint16_t movementGatePlayerTile;
    uint16_t movementGateTargetSprite;
    uint16_t movementGateTargetTile;
    uint8_t movementGateStatus;
    uint8_t movementGateAngle;
    uint8_t movementGateWeapon;
    uint8_t movementGateAiByte;
    uint8_t movementGateBarrel;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    EspNativeSubtype10ReplayPlan subtype10Replay;
#endif
} MonsterTurnOwner;

static MonsterTurnOwner turnOwner;

static uint8_t p1Health(uint32_t p) { return (uint8_t)(p & 0xffU); }
static uint8_t p1Armor(uint32_t p) { return (uint8_t)((p >> 16) & 0xffU); }
static uint8_t p2Defense(uint32_t p) { return (uint8_t)(p & 0xffU); }
static uint8_t p2Strength(uint32_t p) { return (uint8_t)((p >> 8) & 0xffU); }
static uint8_t p2Agility(uint32_t p) { return (uint8_t)((p >> 16) & 0xffU); }
static uint8_t p2Accuracy(uint32_t p) { return (uint8_t)((p >> 24) & 0xffU); }

static uint32_t fnvByte(uint32_t hash, uint8_t value) {
    hash ^= value;
    return hash * 16777619U;
}

static uint32_t fnv32(uint32_t hash, uint32_t value) {
    hash = fnvByte(hash, (uint8_t)(value & 0xffU));
    hash = fnvByte(hash, (uint8_t)((value >> 8) & 0xffU));
    hash = fnvByte(hash, (uint8_t)((value >> 16) & 0xffU));
    return fnvByte(hash, (uint8_t)((value >> 24) & 0xffU));
}

static uint32_t randomFNV(const Random_t* random) {
    uint32_t hash = 2166136261U;
    uint32_t i;
    if (random == NULL) return 0U;
    for (i = 0U; i < RANDTABLESIZE; ++i) {
        hash = fnvByte(hash, random->randTable[i]);
    }
    return fnv32(hash, (uint32_t)random->nextRand);
}

static const char* reasonName(uint8_t reason) {
    switch ((EspNativeGameplayMonsterTurnReason)reason) {
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE: return "MOVE";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_ROTATE: return "ROTATE";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK: return "PLAYER_ATTACK";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN: return "PASS_TURN";
    case ESP_NATIVE_GAMEPLAY_MONSTER_TURN_SELECT_DOOR: return "SELECT_DOOR";
    default: return "NONE";
    }
}

static int centeredCoordinate(int32_t value) {
    return value >= TURN_TILE_CENTER &&
           value <= (int32_t)(((TURN_MAP_WIDTH - 1U) * TURN_TILE_SIZE) + TURN_TILE_CENTER) &&
           (value & (TURN_TILE_SIZE - 1)) == TURN_TILE_CENTER;
}

static int tileCenter(uint16_t tile, int32_t* outX, int32_t* outY) {
    uint32_t x;
    uint32_t y;
    if (outX == NULL || outY == NULL || tile >= TURN_MAP_WIDTH * TURN_MAP_WIDTH) {
        return 0;
    }
    x = tile % TURN_MAP_WIDTH;
    y = tile / TURN_MAP_WIDTH;
    *outX = (int32_t)(x * TURN_TILE_SIZE + TURN_TILE_CENTER);
    *outY = (int32_t)(y * TURN_TILE_SIZE + TURN_TILE_CENTER);
    return 1;
}

static int tileIndexFor(int32_t x, int32_t y, uint16_t* outTile) {
    uint32_t tx;
    uint32_t ty;
    if (outTile == NULL || !centeredCoordinate(x) || !centeredCoordinate(y)) return 0;
    tx = (uint32_t)x >> 6;
    ty = (uint32_t)y >> 6;
    if (tx >= TURN_MAP_WIDTH || ty >= TURN_MAP_WIDTH) return 0;
    *outTile = (uint16_t)(ty * TURN_MAP_WIDTH + tx);
    return 1;
}

static int typeInTraceMask(uint8_t type) {
    return type < 16U && (TURN_TRACE_MASK & (1U << type)) != 0U;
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

    if ((line->flags & TURN_LINE_GEOMETRY_X_NUDGE) != 0U) {
        if ((line->flags & TURN_LINE_GEOMETRY_AXIS_X) != 0U) {
            x1 += 3;
            x2 += 3;
        }
        else if ((line->flags & TURN_LINE_GEOMETRY_AXIS_NEG) != 0U) {
            x1 -= 3;
            x2 -= 3;
        }
    }
    else if ((line->flags & TURN_LINE_GEOMETRY_Y_NUDGE) != 0U) {
        if ((line->flags & TURN_LINE_GEOMETRY_AXIS_X) != 0U) {
            y1 += 3;
            y2 += 3;
        }
        else if ((line->flags & TURN_LINE_GEOMETRY_AXIS_NEG) != 0U) {
            y1 -= 3;
            y2 -= 3;
        }
    }

    x = x1 + ((x2 - x1) / 2);
    y = y1 + ((y2 - y1) / 2);
    if ((line->flags & TURN_LINE_ENTITY_NUDGE_Y_NEG) != 0U) --y;
    else if ((line->flags & TURN_LINE_ENTITY_NUDGE_X_POS) != 0U) ++x;
    else if ((line->flags & TURN_LINE_ENTITY_NUDGE_Y_POS) != 0U) ++y;
    else if ((line->flags & TURN_LINE_ENTITY_NUDGE_X_NEG) != 0U) --x;

    if (x < 0 || y < 0) return 0;
    tileX = (uint32_t)x >> 6;
    tileY = (uint32_t)y >> 6;
    if (tileX >= TURN_MAP_WIDTH || tileY >= TURN_MAP_WIDTH) return 0;
    *outTile = (uint16_t)(tileY * TURN_MAP_WIDTH + tileX);
    return 1;
}

static int closedLineBlocksTile(uint16_t tile) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    uint32_t i;
    if (runtime == NULL) return -1;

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
        lookup = TURN_LINE_ENTITY_DEF_BASE + (uint32_t)line.texture;
        hasDefinition = lookup < ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT &&
                        EspEntityDefTypeCatalog_getTypeAndSubtype(
                            (uint16_t)lookup, &type, &subtype);
        (void)subtype;
        if (!hasDefinition) {
            if ((line.flags & TURN_LINE_ENTITY_FALLBACK_FLAGS) == 0U) continue;
            type = 0U;
        }
        if (!typeInTraceMask(type)) continue;
        if (!lineEntityTile(&line, &lineTile)) return -1;
        if (lineTile == tile) return 1;
    }
    return 0;
}

static int specialEntityBlocks(uint32_t spriteIndex,
                               int32_t sourceX,
                               int32_t sourceY,
                               int32_t destX,
                               int32_t destY) {
    EspMapSprite sprite;
    int32_t sprX;
    int32_t sprY;
    if (!EspMapRuntime_getMapSprite(spriteIndex, &sprite)) return -1;
    if ((sprite.info & TURN_SPECIAL_TRACE_ENTITY_FLAG) == 0U) return 0;
    sprX = (int32_t)sprite.x;
    sprY = (int32_t)sprite.y;
    if ((sprite.info & TURN_SPECIAL_TRACE_Y_MASK) != 0U) {
        return (sourceY <= sprY && destY > sprY) ||
               (sourceY >= sprY && destY < sprY);
    }
    if ((sprite.info & TURN_SPECIAL_TRACE_X_MASK) != 0U) {
        return (sourceX <= sprX && destX > sprX) ||
               (sourceX >= sprX && destX < sprX);
    }
    return 0;
}

static int blockingSpriteOnTile(uint16_t tile,
                                int32_t sourceX,
                                int32_t sourceY,
                                int32_t destX,
                                int32_t destY,
                                uint16_t attackerSprite,
                                MonsterTurnTraceTarget* outTarget) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint16_t bestOrder = 0U;
    uint8_t bestType = 0xffU;
    uint8_t bestSubtype = 0U;
    uint16_t bestSprite = TURN_NO_SPRITE;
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
        if ((linkState & ESP_MAP_SPRITE_TOPOLOGY_LINKED) == 0U ||
            (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != tile ||
            !typeInTraceMask(type)) {
            continue;
        }
        if (type == TURN_TYPE_SPECIAL_TRACE) {
            specialBlocks = specialEntityBlocks(i, sourceX, sourceY, destX, destY);
            if (specialBlocks < 0) return -1;
            if (specialBlocks == 0) continue;
        }
        if (!found || linkOrder > bestOrder) {
            found = 1;
            bestOrder = linkOrder;
            bestType = type;
            bestSubtype = subtype;
            bestSprite = (uint16_t)i;
        }
    }

    if (!found) return 0;
    /* Legacy Entity_aiThink targets a traced destructible instead of the player.
     * This first retaliation family owns only direct player attacks, so any
     * trace-mask blocker (including type12) fails closed here. */
    if (outTarget != NULL) {
        outTarget->sprite = bestSprite;
        outTarget->tile = tile;
        outTarget->type = bestType;
        outTarget->subtype = bestSubtype;
    }
    return 1;
}

static int cardinalLosTarget(int32_t sourceX,
                             int32_t sourceY,
                             int32_t destX,
                             int32_t destY,
                             uint16_t attackerSprite,
                             MonsterTurnTraceTarget* outTarget) {
    int32_t stepX = 0;
    int32_t stepY = 0;
    uint32_t distance;
    uint32_t i;

    if (outTarget != NULL) {
        *outTarget = (MonsterTurnTraceTarget){TURN_NO_SPRITE, UINT16_MAX, 0xffU, 0U};
    }
    if (!centeredCoordinate(sourceX) || !centeredCoordinate(sourceY) ||
        !centeredCoordinate(destX) || !centeredCoordinate(destY)) return 0;
    if (sourceX == destX && sourceY != destY) {
        stepY = destY > sourceY ? TURN_TILE_SIZE : -TURN_TILE_SIZE;
        distance = (uint32_t)((destY > sourceY ? destY - sourceY : sourceY - destY) /
                              TURN_TILE_SIZE);
    }
    else if (sourceY == destY && sourceX != destX) {
        stepX = destX > sourceX ? TURN_TILE_SIZE : -TURN_TILE_SIZE;
        distance = (uint32_t)((destX > sourceX ? destX - sourceX : sourceX - destX) /
                              TURN_TILE_SIZE);
    }
    else {
        return 0;
    }
    if (distance == 0U || distance > 31U) return 0;

    for (i = 1U; i <= distance; ++i) {
        int32_t x = sourceX + stepX * (int32_t)i;
        int32_t y = sourceY + stepY * (int32_t)i;
        uint16_t tile;
        uint8_t flags;
        int lineBlock;
        int spriteBlock;

        if (!tileIndexFor(x, y, &tile) || !EspMapState_getTileFlags(tile, &flags)) {
            return 0;
        }
        if ((flags & ESP_MAP_TILE_WALL) != 0U) return 0;
        lineBlock = closedLineBlocksTile(tile);
        if (lineBlock != 0) return 0;
        spriteBlock = blockingSpriteOnTile(tile,
                                           x - stepX, y - stepY, x, y,
                                           attackerSprite, outTarget);
        if (spriteBlock != 0) return 0;
    }
    return 1;
}

static int cardinalLosClear(int32_t sourceX, int32_t sourceY,
                            int32_t destX, int32_t destY,
                            uint16_t attackerSprite) {
    return cardinalLosTarget(sourceX, sourceY, destX, destY, attackerSprite, NULL);
}

static int projectileMissConsumesRng(uint8_t weaponId) {
    return weaponId == 6U || weaponId == 7U || weaponId == 8U ||
           (weaponId >= 12U && weaponId <= 17U);
}

static int rangeMinToDist(const MonsterWeaponSpec* weapon) {
    int range = (int)weapon->rangeMin * TURN_TILE_SIZE;
    return (range * range) + 4096;
}

static int rollMonsterAttack(DoomRPG_t* doomRpg,
                             const EspNativeGameplayMonsterRecord* monster,
                             const EspNativeGameplayPlayerState* player,
                             uint8_t weaponId,
                             uint8_t loops,
                             MonsterTurnRoll* outRoll) {
    const MonsterWeaponSpec* weapon;
    uint8_t loop;
    int playerDefense;
    int playerAgility;

    if (outRoll != NULL) memset(outRoll, 0, sizeof(*outRoll));
    if (doomRpg == NULL || monster == NULL || player == NULL || outRoll == NULL ||
        weaponId >= TURN_MONSTER_WEAPON_COUNT || loops == 0U) return 0;
    weapon = &monsterWeapons[weaponId];
    if (weapon->valid == 0U) return 0;
    playerDefense = (int)p2Defense(player->param2) << 8;
    playerAgility = (int)p2Agility(player->param2) << 8;
    if (playerDefense <= 0 || playerAgility <= 0) return 0;

    outRoll->loops = loops;
    for (loop = 0U; loop < loops; ++loop) {
        int calcHit;
        int critLimit;
        int randHit;
        int hitType;

        calcHit = (((((int)p2Accuracy(monster->param2) << 16) /
                      playerAgility) * 128) >> 8) +
                  (((int)weapon->rangeMax << 16) / 51200);
        critLimit = (calcHit << 8) / 5120;
        randHit = DoomRPG_randNextByte(EspNativeProcessRng_live());
        ++outRoll->rngCalls;
        if (loop == 0U) {
            outRoll->firstRandHit = (uint8_t)randHit;
            outRoll->firstCalcHit = calcHit;
            outRoll->firstCritLimit = critLimit;
        }
        hitType = randHit < calcHit
                      ? (randHit < critLimit ? TURN_HIT_CRIT : TURN_HIT_NORMAL)
                      : TURN_HIT_MISS;

        if (hitType == TURN_HIT_MISS) {
            if (projectileMissConsumesRng(weaponId)) {
                (void)DoomRPG_randNextByte(EspNativeProcessRng_live());
                ++outRoll->rngCalls;
                ++outRoll->missProjectileRngCalls;
            }
            continue;
        }

        ++outRoll->hitLoops;
        if (loop == 0U && hitType == TURN_HIT_CRIT) outRoll->gotCrit = 1U;
        {
            int randStr = DoomRPG_randNextByte(EspNativeProcessRng_live());
            int strength = (int)p2Strength(monster->param2) << 16;
            int weaponRoll;
            int calDmg;
            int calDmgArm;
            int attackScale = outRoll->gotCrit != 0U ? 512 : 256;

            ++outRoll->rngCalls;
            if (loop == 0U) outRoll->firstRandDamage = (uint8_t)randStr;
            weaponRoll = ((int)weapon->strMin << 8) +
                         ((randStr * (((int)weapon->strMax -
                                      (int)weapon->strMin) << 8)) >> 8);
            calDmg = (((((((weaponRoll * (strength / playerDefense)) >> 8) *
                           attackScale) >> 8) * 256) >> 8));
            /* Combat_monsterSeq passes dist=0 to CombatEntity_calcDamage, so the
             * legacy distance-decay loop cannot execute. Keep the exact clamp and
             * armor split only. */
            if (calDmg < 256) calDmg = 256;
            else if (calDmg > 255744) calDmg = 255744;
            calDmgArm = (calDmg * (int)weapon->armorSplit) >> 8;
            outRoll->totalArmorDamage += (calDmgArm + 128) >> 8;
            outRoll->totalDamage += ((calDmg - calDmgArm) + 128) >> 8;
        }
    }
    return 1;
}

static void prospectivePlayerPain(const EspNativeGameplayPlayerState* player,
                                  int32_t damage,
                                  int32_t armorDamage,
                                  uint8_t* outHealth,
                                  uint8_t* outArmor) {
    int32_t health;
    int32_t armor;
    int32_t healthDamage;
    if (outHealth == NULL || outArmor == NULL || player == NULL) return;
    health = p1Health(player->param1);
    armor = p1Armor(player->param1);
    healthDamage = damage;
    if (armor < armorDamage) {
        healthDamage += armorDamage - armor;
        armor = 0;
    }
    else {
        armor -= armorDamage;
    }
    health -= healthDamage;
    if (health < 0) health = 0;
    *outHealth = (uint8_t)health;
    *outArmor = (uint8_t)armor;
}

/* Public preview remains bounded and non-refilling. The diagnostic live
 * producer can additionally own an exact post-suffix state and reservation.
 * The special prefix itself may not cross the refill boundary in P1d. */
static int previewSubtype10Ordinary(
    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,
    EspNativeSubtype10Preview* out, Random_t* expectedAfter) {
    const EspNativeGameplayMonsterRecord* m=
        EspNativeGameplayMonsterState_find(spriteIndex);
    const EspNativeGameplayPlayerState* player=
        EspNativeGameplayPlayerState_view();
    const EspPlayerViewState* v=EspPlayerView_view();
    Random_t* rng=EspNativeProcessRng_live();
    Random_t before;
    EspNativeGameplayMonsterRecord alternate;
    MonsterTurnRoll roll;
    uint8_t type,sub;
    uint16_t link,order;
    int32_t x,y;
    int64_t dx,dy;
    int ok=0;
    if(out==NULL)return 0;
    memset(out,0,sizeof(*out));
    if(doomRpg==NULL||m==NULL||!m->alive||m->subtype!=TURN_SUBTYPE_SPECIAL_AI||
       m->alternateAttack>1U||player==NULL||!p1Health(player->param1)||
       v==NULL||v->active!=1U||v->viewX!=v->destX||v->viewY!=v->destY||
       v->viewAngle!=v->destAngle||rng==NULL||rng->nextRand<0||
       rng->nextRand>(expectedAfter!=NULL?RANDTABLESIZE-2:RANDTABLESIZE-5)||
       !EspNativeGameplayMonsterActivation_isActive(spriteIndex)||
       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order)||
       type!=TURN_TYPE_ENEMY||sub!=m->subtype||!order||
       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
         (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
       !tileCenter((uint16_t)(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),&x,&y))
        return 0;
    /* P2f: non-cardinal player geometry has no immediate attack.
     * Cardinal blocked/out-of-range targets remain fail-closed. */
    dx=(int64_t)x-v->destX;
    dy=(int64_t)y-v->destY;
    const int diagonal=dx!=0&&dy!=0;
    if((dx==0&&dy==0)||(!diagonal&&(dx*dx+dy*dy>65536||
       !cardinalLosClear(x,y,v->destX,v->destY,spriteIndex))))return 0;
    before=*rng;
    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;
    alternate=*m;
    out->alternateBefore=out->alternateAfter=m->alternateAttack;
    out->specialByte=DoomRPG_randNextByte(rng);
    out->draws=1U;
    if(out->specialByte<84U){
        out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_DEFER_CORPSE;
        ok=1;
    }else{
        alternate.alternateAttack^=1U;
        out->alternateAfter=alternate.alternateAttack;
        out->weapon=monsterAttacks[(uint32_t)alternate.subtype*2U+
                                  alternate.alternateAttack];
        out->loops=monsterShots[alternate.subtype];
        if(out->weapon==15U&&out->loops==1U&&diagonal){
            out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_NO_IMMEDIATE_MOVE;
            ok=1;
        }else if(out->weapon==15U&&out->loops==1U){
            out->aiByte=DoomRPG_randNextByte(rng);
            ++out->draws;
            if(out->aiByte>=217U){
                out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE;
                ok=1;
            }else if(rollMonsterAttack(doomRpg,&alternate,player,out->weapon,
                                       out->loops,&roll)){
                out->decision=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK;
                out->draws=(uint8_t)(out->draws+roll.rngCalls);
                out->calcHit=roll.firstCalcHit;
                out->damage=roll.totalDamage;
                out->armorDamage=roll.totalArmorDamage;
                out->hitLoops=roll.hitLoops;
                out->missProjectileRng=(uint8_t)roll.missProjectileRngCalls;
                ok=1;
            }
        }
    }
    {
        const int end=before.nextRand+(int)out->draws;
        const int crossed=end>=RANDTABLESIZE;
        ok=ok&&out->draws>0U&&out->draws<=4U&&
            rng->nextRand==(crossed?end-(RANDTABLESIZE-1):end)&&
            (crossed?expectedAfter!=NULL:
             memcmp(rng->randTable,before.randTable,RANDTABLESIZE)==0);
        if(ok&&expectedAfter!=NULL)*expectedAfter=*rng;
    }
    *rng=before;
    if(!EspNativeRngReplayGuard_endAttackProbe(rng,&before)||!ok){
        memset(out,0,sizeof(*out));
        return 0;
    }
    return 1;
}

int EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(
    struct DoomRPG_s* doomRpg, uint16_t spriteIndex,
    EspNativeSubtype10Preview* out) {
    return previewSubtype10Ordinary(doomRpg,spriteIndex,out,NULL);
}

static int syncOwner(void) {
    const EspNativeGameplayMonsterView* monsters =
        EspNativeGameplayMonsterState_view();
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint32_t arena;

    if (runtime == NULL || topology == NULL || runtime->arenaFNV1a == 0U ||
        !EspMapSpriteTopology_isReady() ||
        runtime->mapSpriteCount != topology->spriteCount ||
        !EspMapState_isReady() || !EspMapLineState_isReady() ||
        !EspNativeGameplayPlayerState_ensure()) {
        return 0;
    }

    /*
     * Hub/transition maps with zero enemies are fully valid turn worlds.
     * MonsterState intentionally owns no zero-length allocation there, so a
     * missing MonsterState view means "empty enemy set", not "turn owner busy".
     * Maps that do contain enemies still require the exact arena-bound state.
     */
    if (topology->enemyCount != 0U &&
        (monsters == NULL || monsters->records == NULL ||
         monsters->count != topology->enemyCount ||
         runtime->arenaFNV1a != monsters->sourceArenaFNV1a)) {
        return 0;
    }

    arena = runtime->arenaFNV1a;
    if (turnOwner.view.active == 0U || turnOwner.view.sourceArenaFNV1a != arena) {
        memset(&turnOwner, 0, sizeof(turnOwner));
        turnOwner.view.sourceArenaFNV1a = arena;
        turnOwner.view.lastAttackerSpriteIndex = TURN_NO_SPRITE;
        turnOwner.view.lastMovementSpriteIndex = TURN_NO_SPRITE;
        turnOwner.view.active = 1U;
        printf("[MONSTERTURN] READY arena=%08x ownerBytes=%u enemies=%u mode=probe+rollback schedule=MOVE+PLAYER_ATTACK+PASS_TURN rotation=legacy-no-turn attackFamily=stationary-cardinal-generic traceMask=%04x playerDamage=prospective movementPositions=deferred activationOrder=fail-closed subtype10AI=deferred mutation=no\n",
               (unsigned int)arena,
               (unsigned int)sizeof(turnOwner),
               (unsigned int)topology->enemyCount,
               (unsigned int)TURN_TRACE_MASK);
    }
    return 1;
}

/* The same non-player target transaction supports weapons whose native
 * visual path is already owned. Legacy 2/3/4 have no missile, 12/13/14
 * use an invisible missile, and owned weapon15 emits sprite204.
 * Do not silently substitute a missing projectile for unsupported weapons. */
static int barrelWeaponOwned(uint8_t subtype,uint8_t alternate,uint8_t weapon) {
    switch (weapon) {
        case 2U: case 3U: case 4U:
        case 12U: case 13U: case 14U:
            return 1;
        case 15U:
            return EspNativeMonsterProjectile204_attackOwned(subtype,alternate);
        default:
            return 0;
    }
}

static int findCandidateForSprite(
    const EspPlayerViewState* playerView,
    uint16_t spriteIndex,
    MonsterTurnCandidate* outCandidate) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    const EspNativeGameplayMonsterRecord* monster;
    const MonsterWeaponSpec* weapon;
    uint8_t type;
    uint8_t subtype;
    uint16_t linkState;
    uint16_t linkOrder;
    uint16_t tile;
    uint8_t weaponId;
    int32_t monsterX;
    int32_t monsterY;
    int64_t dx;
    int64_t dy;
    uint32_t worldDistance;
    int attackRange;

    if (outCandidate != NULL) memset(outCandidate, 0, sizeof(*outCandidate));
    if (playerView == NULL || outCandidate == NULL || topology == NULL ||
        playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle ||
        !centeredCoordinate(playerView->destX) ||
        !centeredCoordinate(playerView->destY)) {
        return 0;
    }

    monster = EspNativeGameplayMonsterState_find(spriteIndex);
    if (monster == NULL || monster->alive == 0U || monster->subtype >= 14U) {
        return 0;
    }
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if (monster->subtype == TURN_SUBTYPE_SPECIAL_AI) {
        return 1;
    }
#endif
    if (!EspMapSpriteTopology_getEntity(monster->spriteIndex,
                                        &type, &subtype,
                                        &linkState, &linkOrder)) {
        return 0;
    }
    (void)linkOrder;
    if (type != TURN_TYPE_ENEMY || subtype != monster->subtype ||
        (linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                      ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) !=
            (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
             ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) {
        return 0;
    }

    weaponId = monsterAttacks[(uint32_t)monster->subtype * 2U +
                              (monster->alternateAttack != 0U ? 1U : 0U)];
    if (weaponId >= TURN_MONSTER_WEAPON_COUNT ||
        monsterWeapons[weaponId].valid == 0U) {
        return 1;
    }
    weapon = &monsterWeapons[weaponId];
    tile = (uint16_t)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
    if (!tileCenter(tile, &monsterX, &monsterY)) return 0;
    outCandidate->tileIndex = tile;
    outCandidate->weaponId = weaponId;

    dx = (int64_t)monsterX - playerView->destX;
    dy = (int64_t)monsterY - playerView->destY;
    if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0)) {
        if (monster->subtype == 3U) {
            DRPG_LOGT("[IMPAI] TARGET sprite=%u tile=%u target=%d,%d weapon=%u decision=move reason=not-cardinal-alignment mutation=no rngConsumed=0\n",
                   (unsigned int)monster->spriteIndex,
                   (unsigned int)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),
                   (int)playerView->destX, (int)playerView->destY,
                   (unsigned int)weaponId);
        }
        return 1;
    }

    worldDistance = (uint32_t)(dx * dx + dy * dy);
    attackRange = (1 + (int)weapon->rangeMin) * TURN_TILE_SIZE;
    if (worldDistance > (uint32_t)(attackRange * attackRange)) {
        if (monster->subtype == 3U) {
            DRPG_LOGT("[IMPAI] TARGET sprite=%u tile=%u distance2=%u range2=%u weapon=%u decision=move reason=out-of-range mutation=no rngConsumed=0\n",
                   (unsigned int)monster->spriteIndex,
                   (unsigned int)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),
                   (unsigned int)worldDistance,
                   (unsigned int)(attackRange * attackRange),
                   (unsigned int)weaponId);
        }
        return 1;
    }
    MonsterTurnTraceTarget target;
    if (!cardinalLosTarget(monsterX, monsterY,
                           playerView->destX, playerView->destY,
                           monster->spriteIndex, &target)) {
        if (barrelWeaponOwned(monster->subtype,monster->alternateAttack,weaponId) &&
            target.type == TURN_TYPE_DESTRUCTIBLE && target.subtype == 1U &&
            EspNativeGameplayActionEngine_enemyBarrelReady(target.sprite)) {
            outCandidate->monster=monster;
            outCandidate->worldDistance=worldDistance;
            outCandidate->tileIndex=tile;
            outCandidate->weaponId=weaponId;
            outCandidate->loops=monsterShots[monster->subtype];
            outCandidate->barrelTarget=1U;
            outCandidate->targetSprite=target.sprite;
            outCandidate->targetTile=target.tile;
            return 1;
        }
        if (monster->subtype == 3U) {
            DRPG_LOGT("[IMPAI] TARGET sprite=%u tile=%u distance2=%u weapon=%u decision=move reason=trace-blocked mutation=no rngConsumed=0\n",
                   (unsigned int)monster->spriteIndex,
                   (unsigned int)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),
                   (unsigned int)worldDistance,
                   (unsigned int)weaponId);
        }
        return 1;
    }
    if (monster->subtype == 3U) {
        DRPG_LOGT("[IMPAI] TARGET sprite=%u tile=%u distance2=%u weapon=%u decision=attack-candidate reason=cardinal-range-los-clear mutation=no rngConsumed=0\n",
               (unsigned int)monster->spriteIndex,
               (unsigned int)(linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK),
               (unsigned int)worldDistance,
               (unsigned int)weaponId);
    }

    outCandidate->monster = monster;
    outCandidate->worldDistance = worldDistance;
    outCandidate->tileIndex = tile;
    outCandidate->weaponId = weaponId;
    outCandidate->loops = monsterShots[monster->subtype];
    return 1;
}

/* The producer's z and target identity remain authoritative during the
 * synchronous movement attempt. In particular a type12 target is not the
 * same as an obstructed direct-player LOS. No second trace or graphics IO. */
static int retainMovementGate(uint16_t spriteIndex,
                              const EspPlayerViewState* view,
                              const MonsterTurnCandidate* candidate,
                              uint8_t status, uint8_t aiByte) {
    uint16_t tile;
    if (!tileIndexFor(view->destX,view->destY,&tile)) return 0;
    turnOwner.movementGateTurn=turnOwner.view.probes;
    turnOwner.movementGateSprite=spriteIndex;
    turnOwner.movementGateTile=candidate->tileIndex;
    turnOwner.movementGatePlayerTile=tile;
    turnOwner.movementGateTargetSprite=candidate->targetSprite;
    turnOwner.movementGateTargetTile=candidate->targetTile;
    turnOwner.movementGateAngle=(uint8_t)view->destAngle;
    turnOwner.movementGateWeapon=candidate->weaponId;
    turnOwner.movementGateAiByte=aiByte;
    turnOwner.movementGateBarrel=candidate->barrelTarget;
    turnOwner.movementGateStatus=status;
    return 1;
}

int EspNativeGameplayMonsterTurn_movementGate(uint16_t spriteIndex,
                                              uint16_t sourceTile,
                                              int* ready, uint8_t* aiByte) {
    const EspPlayerViewState* view=EspPlayerView_view();
    uint16_t playerTile;
    if (ready==NULL || aiByte==NULL || view==NULL || view->active!=1U ||
        view->viewX!=view->destX || view->viewY!=view->destY ||
        view->viewAngle!=view->destAngle ||
        !tileIndexFor(view->destX,view->destY,&playerTile) ||
        turnOwner.view.active!=1U ||
        (turnOwner.movementGateStatus!=ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE &&
         turnOwner.movementGateStatus!=ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK) ||
        turnOwner.movementGateTurn!=turnOwner.view.probes ||
        turnOwner.movementGateSprite!=spriteIndex ||
        turnOwner.movementGateTile!=sourceTile ||
        turnOwner.movementGatePlayerTile!=playerTile ||
        turnOwner.movementGateAngle!=(uint8_t)view->destAngle) return 0;
    *ready=turnOwner.movementGateStatus==ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE;
    *aiByte=turnOwner.movementGateAiByte;
    return 1;
}

static EspNativeGameplayMonsterMemberProbeStatus probeMember(
    struct DoomRPG_s* doomRpgBase,
    uint16_t spriteIndex, int fallback) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspNativeGameplayMonsterTurnView* delivered;
    const EspPlayerViewState* playerView = EspPlayerView_view();
    const EspNativeGameplayPlayerState* player =
        EspNativeGameplayPlayerState_view();
    MonsterTurnCandidate candidate;
    MonsterTurnRoll roll;
    EspNativeGameplayPlayerState playerBefore;
    Random_t randomBefore;
    uint32_t randomFNVBefore;
    uint32_t randomFNVAfter;
    uint32_t playerFNVBefore;
    uint32_t playerFNVAfter;
    uint32_t aiRngCalls = 0U;
    uint8_t aiDecision = 0U;
    uint8_t healthAfter;
    uint8_t armorAfter;
    uint8_t reason;
    int rngExact;
    int playerExact;

    if (!syncOwner() || doomRpg == NULL || playerView == NULL ||
        player == NULL) {
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }

    if (!fallback) turnOwner.movementGateStatus=0U;
    reason = turnOwner.view.lastReason;
    delivered = EspNativeGameplayMonsterActivation_turnView();
    if (delivered == NULL || delivered->active != 1U ||
        delivered->sourceArenaFNV1a != turnOwner.view.sourceArenaFNV1a ||
        delivered->attackProbes != turnOwner.view.attackProbes) {
        printf("[MONSTERTURN] MEMBER-DEFER reason=%s sprite=%u producerProbe=%u deliveredProbe=%u cause=previous-attack-probe-pending mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)turnOwner.view.attackProbes,
               delivered != NULL ? (unsigned int)delivered->attackProbes : 0U);
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }

    memset(&candidate, 0, sizeof(candidate));
    if (!findCandidateForSprite(playerView, spriteIndex, &candidate) ||
        !EspNativeGameplayPlayerState_snapshot(&playerBefore)) {
        printf("[MONSTERTURN] MEMBER-DEFER reason=%s sprite=%u cause=state-not-ready mutation=no rngConsumed=0\n",
               reasonName(reason), (unsigned int)spriteIndex);
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }
    if (fallback) {
        int ready=0;
        uint8_t aiByte=0U;
        if (candidate.monster==NULL ||
            !EspNativeGameplayMonsterTurn_movementGate(spriteIndex,
                candidate.tileIndex,&ready,&aiByte) || !ready || aiByte<217U ||
            candidate.weaponId!=turnOwner.movementGateWeapon ||
            candidate.barrelTarget!=turnOwner.movementGateBarrel ||
            candidate.targetSprite!=turnOwner.movementGateTargetSprite ||
            candidate.targetTile!=turnOwner.movementGateTargetTile) {
            turnOwner.movementGateStatus=0U;
            return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
        }
        turnOwner.movementGateStatus=0U;
    } else if (candidate.monster == NULL) {
        if (!retainMovementGate(spriteIndex,playerView,&candidate,
                ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK,0U))
            return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK;
    }

    randomBefore = (*EspNativeProcessRng_live());
    randomFNVBefore = randomFNV(&randomBefore);
    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();
    if (!EspNativeRngReplayGuard_beginAttackProbe(EspNativeProcessRng_live())) {
        printf("[MONSTERTURN] MEMBER-DEFER reason=%s sprite=%u cause=rng-probe-lease-busy mutation=no\n",
               reasonName(reason), (unsigned int)spriteIndex);
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }

    if (!fallback && ((1U + (uint32_t)monsterWeapons[candidate.weaponId].rangeMin) / 2U) != 0U) {
        aiDecision = DoomRPG_randNextByte(EspNativeProcessRng_live());
        ++aiRngCalls;
        if (aiDecision >= 217U) {
            (*EspNativeProcessRng_live()) = randomBefore;
            if (!EspNativeRngReplayGuard_endAttackProbe(
                    EspNativeProcessRng_live(), &randomBefore)) {
                printf("[MONSTERTURN] MEMBER-DEFER sprite=%u cause=rng-probe-reservation-failed path=ranged-ai mutation=no\n",
                       (unsigned int)spriteIndex);
                return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
            }
            randomFNVAfter = randomFNV(EspNativeProcessRng_live());
            DRPG_LOGT("[MONSTERTURN] MEMBER-MOVE reason=%s sprite=%u subtype=%u tile=%u weapon=%u aiRand=%u threshold=217 branch=ranged-ai ordered=yes rngCalls=1 rng=%08x->%08x rollback=yes mutation=no\n",
                   reasonName(reason),
                   (unsigned int)candidate.monster->spriteIndex,
                   (unsigned int)candidate.monster->subtype,
                   (unsigned int)candidate.tileIndex,
                   (unsigned int)candidate.weaponId,
                   (unsigned int)aiDecision,
                   (unsigned int)randomFNVBefore,
                   (unsigned int)randomFNVAfter);
            if (!retainMovementGate(spriteIndex,playerView,&candidate,
                    ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE,aiDecision))
                return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
            return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE;
        }
    }

    memset(&roll, 0, sizeof(roll));
    if (candidate.barrelTarget != 0U) {
        /* Legacy Combat_monsterSeq non-player target: guaranteed hit,
         * damage=1, no combat RNG. Do not apply this damage to the player. */
        roll.loops=candidate.loops;
    } else if (!rollMonsterAttack(doomRpg, candidate.monster, player,
                           candidate.weaponId, candidate.loops, &roll)) {
        (*EspNativeProcessRng_live()) = randomBefore;
        (void)EspNativeRngReplayGuard_endAttackProbe(
            EspNativeProcessRng_live(), &randomBefore);
        printf("[MONSTERTURN] MEMBER-DEFER reason=%s sprite=%u cause=attack-roll-failed rngRollback=yes mutation=no\n",
               reasonName(reason),
               (unsigned int)candidate.monster->spriteIndex);
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }

    prospectivePlayerPain(player, roll.totalDamage, roll.totalArmorDamage,
                          &healthAfter, &armorAfter);
    (*EspNativeProcessRng_live()) = randomBefore;
    rngExact = EspNativeRngReplayGuard_endAttackProbe(
                   EspNativeProcessRng_live(), &randomBefore);
    randomFNVAfter = randomFNV(EspNativeProcessRng_live());
    playerFNVAfter = EspNativeGameplayPlayerState_fingerprint();
    rngExact = rngExact &&
               memcmp(EspNativeProcessRng_live(), &randomBefore,
                      sizeof(randomBefore)) == 0;
    playerExact = memcmp(EspNativeGameplayPlayerState_view(),
                         &playerBefore, sizeof(playerBefore)) == 0;
    if (!rngExact || !playerExact) {
        (void)EspNativeGameplayPlayerState_restore(&playerBefore);
        (*EspNativeProcessRng_live()) = randomBefore;
        printf("[MONSTERTURN] MEMBER-DEFER reason=%s sprite=%u cause=probe-rollback-not-exact rngExact=%s playerExact=%s mutation=no\n",
               reasonName(reason),
               (unsigned int)candidate.monster->spriteIndex,
               rngExact ? "yes" : "NO",
               playerExact ? "yes" : "NO");
        return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_INVALID;
    }

    ++turnOwner.view.attackProbes;
    turnOwner.view.lastAttackerSpriteIndex = candidate.monster->spriteIndex;
    if (fallback) {
        turnOwner.fallbackProbe=turnOwner.view.attackProbes;
        printf("[AI14FALLBACK] ARM probe=%u sprite=%u tile=%u target=%s gateRng=already-committed combatRng=%u\n",
               (unsigned)turnOwner.fallbackProbe,(unsigned)spriteIndex,
               (unsigned)candidate.tileIndex,candidate.barrelTarget?"barrel":"player",
               (unsigned)roll.rngCalls);
    }
    if (candidate.barrelTarget != 0U) {
        turnOwner.barrelProbe=turnOwner.view.attackProbes;
        turnOwner.barrelSprite=candidate.targetSprite;
        turnOwner.barrelTile=candidate.targetTile;
        printf("[AI14TARGET] ARM probe=%u attacker=%u targetSprite=%u targetTile=%u weapon=%u loops=%u aiRand=%u combatRng=0 mutation=no\n",
               (unsigned)turnOwner.barrelProbe,(unsigned)candidate.monster->spriteIndex,
               (unsigned)candidate.targetSprite,(unsigned)candidate.targetTile,
               (unsigned)candidate.weaponId,(unsigned)candidate.loops,
               (unsigned)aiDecision);
    }
    printf("[MONSTERTURN] MEMBER-ATTACK-PROBE reason=%s sprite=%u subtype=%u mType=%u tile=%u weapon=%u alt=%u loops=%u hitLoops=%u firstRandHit=%u firstCalcHit=%d firstCritLimit=%d firstRandDamage=%u totalDamage=%d armorDamage=%d crit=%u aiRand=%s%u rngCalls=%u combatRngCalls=%u missProjectileRng=%u playerHP=%u->%u armor=%u->%u lethal=%s playerFNV=%08x->%08x rng=%08x->%08x rngRollback=yes playerExact=yes ordered=yes producerProbe=%u gameplayMutation=no\n",
           reasonName(reason),
           (unsigned int)candidate.monster->spriteIndex,
           (unsigned int)candidate.monster->subtype,
           (unsigned int)candidate.monster->mType,
           (unsigned int)candidate.tileIndex,
           (unsigned int)candidate.weaponId,
           (unsigned int)candidate.monster->alternateAttack,
           (unsigned int)roll.loops,
           (unsigned int)roll.hitLoops,
           (unsigned int)roll.firstRandHit,
           (int)roll.firstCalcHit,
           (int)roll.firstCritLimit,
           (unsigned int)roll.firstRandDamage,
           (int)roll.totalDamage,
           (int)roll.totalArmorDamage,
           (unsigned int)roll.gotCrit,
           aiRngCalls != 0U ? "value/" : "unused/",
           (unsigned int)aiDecision,
           (unsigned int)(aiRngCalls + roll.rngCalls),
           (unsigned int)roll.rngCalls,
           (unsigned int)roll.missProjectileRngCalls,
           (unsigned int)p1Health(player->param1),
           (unsigned int)healthAfter,
           (unsigned int)p1Armor(player->param1),
           (unsigned int)armorAfter,
           healthAfter == 0U ? "deferred-player-death" : "no",
           (unsigned int)playerFNVBefore,
           (unsigned int)playerFNVAfter,
           (unsigned int)randomFNVBefore,
           (unsigned int)randomFNVAfter,
           (unsigned int)turnOwner.view.attackProbes);
    return ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED;
}

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
/* P2a: publish only the already-qualified special prefix, then transfer
 * the ordinary ranged decision to the existing movement transaction.
 * The fixture has no corpse branch and no refill. Do not admit fallback
 * or an unsupported geometry as a successful move. */
int EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Move(
    struct DoomRPG_s* doomRpg,uint16_t spriteIndex) {
    EspNativeSubtype10Preview planned;
    MonsterTurnCandidate candidate={0};
    EspNativeGameplayMonsterRecord* m;
    const EspPlayerViewState* v=EspPlayerView_view();
    const EspNativeGameplayMonsterTurnView* delivered;
    Random_t* rng=EspNativeProcessRng_live();
    Random_t before,expected;
    uint16_t link,order,playerTile;uint8_t type,sub;
    const int diagonal=CydTestCrateRng_subtype10DiagonalArmed(spriteIndex);
    if(!syncOwner()||!v||!rng||!tileIndexFor(v->destX,v->destY,&playerTile)||
       !CydTestCrateRng_subtype10MoveArmed(spriteIndex)||
       !previewSubtype10Ordinary(doomRpg,spriteIndex,&planned,NULL)||
       planned.specialByte<84U||
       (diagonal?(planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_NO_IMMEDIATE_MOVE||planned.draws!=1U):
        (planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE||planned.aiByte<217U||planned.draws!=2U))||
       planned.weapon!=15U||planned.loops!=1U||
       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order))
        return 0;
    delivered=EspNativeGameplayMonsterActivation_turnView();
    if(!delivered||delivered->active!=1U||
       delivered->sourceArenaFNV1a!=turnOwner.view.sourceArenaFNV1a||
       delivered->attackProbes!=turnOwner.view.attackProbes)return 0;
    m=EspNativeGameplayMonsterState_findMutable(spriteIndex);
    if(!m||m->alternateAttack!=planned.alternateBefore)return 0;
    candidate.monster=m;
    candidate.tileIndex=(uint16_t)(link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
    candidate.weaponId=15U;
    before=*rng;expected=before;++expected.nextRand;
    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;
    if(DoomRPG_randNextByte(rng)!=planned.specialByte){
        (void)EspNativeRngReplayGuard_finishAttackReplay(rng,&before,NULL,0);return 0;
    }
    if(!EspNativeRngReplayGuard_finishAttackReplay(rng,&before,&expected,1))return 0;
    if(!retainMovementGate(spriteIndex,v,&candidate,
         diagonal?ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_NO_IMMEDIATE_ATTACK:
                  ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_RANGED_MOVE,planned.aiByte))return 0;
    m->alternateAttack=planned.alternateAfter;
    printf("[SUBTYPE10] MOVE-ARM sprite=%u tile=%u special=%u ai=%u alt=%u->%u prefixBytes=1 suffix=shared-movement\n",
           (unsigned)spriteIndex,(unsigned)candidate.tileIndex,(unsigned)planned.specialByte,
           (unsigned)planned.aiByte,(unsigned)planned.alternateBefore,(unsigned)planned.alternateAfter);
    return 1;
}

/* P2b: only a committed native NO-MOVE prefix can admit this fallback.
 * No repeat special/alternate/AI/close draw; combat only, under P1d guard. */
static int cydTestPublishSubtype10Fallback(struct DoomRPG_s* doomRpg,
    uint16_t spriteIndex,uint16_t sourceTile,uint8_t aiByte){
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(spriteIndex);
    const EspNativeGameplayPlayerState* player=EspNativeGameplayPlayerState_view();
    const EspPlayerViewState* v=EspPlayerView_view();
    const EspNativeGameplayMonsterTurnView* delivered=EspNativeGameplayMonsterActivation_turnView();
    Random_t* rng=EspNativeProcessRng_live();
    Random_t before,after;
    MonsterTurnRoll roll;
    EspNativeSubtype10Preview planned={0};
    uint16_t link,order;uint8_t type,sub;
    int32_t x,y;
    if(!doomRpg||!m||m->subtype!=TURN_SUBTYPE_SPECIAL_AI||!m->alive||
       !player||!p1Health(player->param1)||!v||!rng||!delivered||
       delivered->attackProbes!=turnOwner.view.attackProbes||
       turnOwner.movementGateWeapon!=15U||turnOwner.movementGateBarrel||
       aiByte!=217U||!CydTestCrateRng_subtype10FallbackReady(spriteIndex)||
       !EspMapSpriteTopology_getEntity(spriteIndex,&type,&sub,&link,&order)||
       type!=TURN_TYPE_ENEMY||sub!=TURN_SUBTYPE_SPECIAL_AI||!order||
       (link&(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE))!=
        (ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE)||
       (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)!=sourceTile||
       !tileCenter(sourceTile,&x,&y)||
       !cardinalLosClear(x,y,v->destX,v->destY,spriteIndex))return 0;
    before=*rng;
    if(!EspNativeRngReplayGuard_beginAttackProbe(rng))return 0;
    const int ok=rollMonsterAttack(doomRpg,m,player,15U,1U,&roll);
    after=*rng;*rng=before;
    if(!EspNativeRngReplayGuard_endAttackProbe(rng,&before)||!ok||
       roll.rngCalls!=2U||after.nextRand!=before.nextRand+2||
       memcmp(after.randTable,before.randTable,RANDTABLESIZE))return 0;
    planned.decision=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK;
    planned.draws=2U;planned.weapon=15U;planned.loops=1U;
    planned.alternateBefore=m->alternateAttack^1U;
    planned.alternateAfter=m->alternateAttack;planned.specialByte=84U;
    planned.aiByte=aiByte;planned.calcHit=roll.firstCalcHit;
    planned.damage=roll.totalDamage;planned.armorDamage=roll.totalArmorDamage;
    planned.hitLoops=roll.hitLoops;planned.missProjectileRng=(uint8_t)roll.missProjectileRngCalls;
    turnOwner.movementGateStatus=0U;
    ++turnOwner.view.attackProbes;
    turnOwner.fallbackProbe=turnOwner.view.attackProbes;
    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;
    turnOwner.subtype10Replay.before=before;
    turnOwner.subtype10Replay.after=after;
    turnOwner.subtype10Replay.preview=planned;
    turnOwner.subtype10Replay.probe=turnOwner.view.attackProbes;
    turnOwner.subtype10Replay.sprite=spriteIndex;
    turnOwner.subtype10Replay.playerFNV=EspNativeGameplayPlayerState_fingerprint();
    printf("[SUBTYPE10] FALLBACK-ARM probe=%u sprite=%u tile=%u prefixBytes=3 remainingBytes=2 aiReroll=no tieRng=0\n",
           (unsigned)turnOwner.fallbackProbe,(unsigned)spriteIndex,(unsigned)sourceTile);
    return 1;
}

/* P1d keeps the P1b diagnostic-only producer. The special byte commits
 * separately; the ordinary suffix has its own persistent replay plan.
 * Movement, corpse selection and production admission remain closed. */
int EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Attack(
    struct DoomRPG_s* doomRpg, uint16_t spriteIndex) {
    EspNativeSubtype10Preview planned;
    EspNativeGameplayMonsterRecord* m;
    const EspNativeGameplayMonsterTurnView* delivered;
    Random_t* rng=EspNativeProcessRng_live();
    Random_t before, expected, afterSuffix;
    if(!syncOwner() || rng==NULL) return 0;
    delivered=EspNativeGameplayMonsterActivation_turnView();
    if(delivered==NULL || delivered->active!=1U ||
       delivered->sourceArenaFNV1a!=turnOwner.view.sourceArenaFNV1a ||
       delivered->attackProbes!=turnOwner.view.attackProbes ||
       !previewSubtype10Ordinary(doomRpg,spriteIndex,&planned,&afterSuffix) ||
       planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK ||
       planned.draws!=4U || planned.weapon!=15U || planned.loops!=1U)
        return 0;
    m=EspNativeGameplayMonsterState_findMutable(spriteIndex);
    if(m==NULL || m->alternateAttack!=planned.alternateBefore) return 0;
    /* The original special prefix and alternate toggle precede the ordinary
     * attack. The existing retaliation owner replays ONLY the remaining
     * ordinary AI and combat draws after presenting the attack pose. */
    before=*rng;
    expected=before;
    ++expected.nextRand;
    if(!EspNativeRngReplayGuard_beginAttackProbe(rng)) return 0;
    if(DoomRPG_randNextByte(rng)!=planned.specialByte) {
        (void)EspNativeRngReplayGuard_finishAttackReplay(rng,&before,NULL,0);
        return 0;
    }
    if(!EspNativeRngReplayGuard_finishAttackReplay(rng,&before,&expected,1))
        return 0;
    m->alternateAttack=planned.alternateAfter;
    turnOwner.movementGateStatus=0U;
    ++turnOwner.view.attackProbes;
    turnOwner.view.lastAttackerSpriteIndex=spriteIndex;
    turnOwner.subtype10Replay.before=*rng;
    turnOwner.subtype10Replay.after=afterSuffix;
    turnOwner.subtype10Replay.preview=planned;
    turnOwner.subtype10Replay.probe=turnOwner.view.attackProbes;
    turnOwner.subtype10Replay.sprite=spriteIndex;
    turnOwner.subtype10Replay.playerFNV=EspNativeGameplayPlayerState_fingerprint();
    printf("[SUBTYPE10] ATTACK-ARM probe=%u sprite=%u weapon=15 alt=%u->%u special=%u ai=%u hit=%u damage=%d armorDamage=%d prefixBytes=1 remainingBytes=3 impact9=existing-pain-owner\n",
           (unsigned)turnOwner.view.attackProbes,(unsigned)spriteIndex,
           (unsigned)planned.alternateBefore,(unsigned)planned.alternateAfter,
           (unsigned)planned.specialByte,(unsigned)planned.aiByte,
           (unsigned)planned.hitLoops,(int)planned.damage,(int)planned.armorDamage);
    return 1;
}

const EspNativeSubtype10ReplayPlan* EspNativeGameplayMonsterTurn_cydTestReplayPlan(
    uint32_t probe, uint16_t sprite) {
    return turnOwner.view.active!=0U&&probe!=0U&&
           probe==turnOwner.view.attackProbes&&probe==turnOwner.subtype10Replay.probe&&
           sprite==turnOwner.subtype10Replay.sprite?
           &turnOwner.subtype10Replay:NULL;
}
#endif

EspNativeGameplayMonsterMemberProbeStatus
EspNativeGameplayMonsterTurn_probeActiveMember(
    struct DoomRPG_s* doomRpgBase, uint16_t spriteIndex) {
    return probeMember(doomRpgBase,spriteIndex,0);
}

int EspNativeGameplayMonsterTurn_fallbackNoMove(struct DoomRPG_s* doomRpg,
                                                uint16_t spriteIndex,
                                                uint16_t sourceTile) {
    int ready=0;
    uint8_t aiByte=0U;
    if (!EspNativeGameplayMonsterTurn_movementGate(spriteIndex,sourceTile,
                                                  &ready,&aiByte) ||
        !ready || aiByte<217U) return 0;
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
    if(CydTestCrateRng_subtype10MoveArmed(spriteIndex))
        return cydTestPublishSubtype10Fallback(doomRpg,spriteIndex,sourceTile,aiByte);
#endif
    return probeMember(doomRpg,spriteIndex,1)==
        ESP_NATIVE_GAMEPLAY_MONSTER_MEMBER_ATTACK_PUBLISHED;
}

int EspNativeGameplayMonsterTurn_isFallbackProbe(uint32_t probe) {
    return probe!=0U && probe==turnOwner.fallbackProbe &&
           probe==turnOwner.view.attackProbes;
}

static void runProbe(DoomRPG_t* doomRpg, uint8_t reason) {
    uint32_t activeCount;

    (void)doomRpg;
    ++turnOwner.view.probes;
    turnOwner.view.lastReason = reason;
    turnOwner.view.lastAttackerSpriteIndex = TURN_NO_SPRITE;
    turnOwner.view.lastMovementSpriteIndex = TURN_NO_SPRITE;

    /*
     * Permanent ordered-turn boundary. Legacy Game_monsterAI() iterates the
     * active list and each Entity_aiThink() may move or attack before the next
     * member is processed. A global "first attacker wins" scan starved earlier
     * movers whenever any monster was already in range. Publish exactly one
     * active-list turn token instead; ActiveSequence owns member order and
     * pauses only while one attack probe is in flight.
     */
    ++turnOwner.view.noAttackTurns;
    activeCount = EspNativeGameplayMonsterActivation_count();
    DRPG_LOGI("[MONSTERTURN] ORDERED-DISPATCH reason=%s turnToken=%u activeCount=%u producer=active-sequence perMember=immediate-attack-or-move simultaneousProbe=no\n",
              reasonName(reason),
              (unsigned int)turnOwner.view.noAttackTurns,
              (unsigned int)activeCount);
}

int EspNativeGameplayMonsterTurn_publishThreeGoalAttack(
    struct DoomRPG_s* doomRpgBase,
    uint16_t spriteIndex,
    uint16_t sourceTile,
    uint16_t destTile,
    uint8_t goalStep) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspNativeGameplayMonsterTurnView* delivered;
    const EspNativeGameplayMonsterRecord* monster;
    const EspPlayerViewState* playerView;
    const EspNativeGameplayPlayerState* player;
    EspNativeGameplayPlayerState playerBefore;
    MonsterTurnRoll roll;
    Random_t randomBefore;
    uint32_t randomFNVBefore;
    uint32_t randomFNVAfter;
    uint32_t playerFNVBefore;
    uint32_t playerFNVAfter;
    uint8_t type;
    uint8_t subtype;
    uint16_t linkState;
    uint16_t linkOrder;
    uint8_t weaponId;
    uint8_t loops;
    uint8_t healthAfter;
    uint8_t armorAfter;
    uint8_t reason;
    int32_t monsterX;
    int32_t monsterY;
    int64_t dx;
    int64_t dy;
    uint32_t worldDistance;
    int rngExact;
    int playerExact;

    if (!syncOwner()) {
        printf("[MONSTER3ATTACK] DEFER sprite=%u tile=%u->%u goal=%u/3 cause=turn-owner-not-ready mutation=no rngConsumed=0\n",
               (unsigned int)spriteIndex,
               (unsigned int)sourceTile,
               (unsigned int)destTile,
               (unsigned int)goalStep);
        return 0;
    }

    reason = turnOwner.view.lastReason;
    delivered = EspNativeGameplayMonsterActivation_turnView();
    if (delivered == NULL || delivered->active != 1U ||
        delivered->sourceArenaFNV1a != turnOwner.view.sourceArenaFNV1a) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u goal=%u/3 cause=activation-filter-not-ready mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)goalStep);
        return 0;
    }
    if (delivered->attackProbes != turnOwner.view.attackProbes) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u goal=%u/3 producerProbe=%u deliveredProbe=%u cause=previous-attack-probe-pending simultaneousAttack=fail-closed mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)goalStep,
               (unsigned int)turnOwner.view.attackProbes,
               (unsigned int)delivered->attackProbes);
        return 0;
    }

    playerView = EspPlayerView_view();
    player = EspNativeGameplayPlayerState_view();
    monster = EspNativeGameplayMonsterState_find(spriteIndex);
    if (doomRpg == NULL || playerView == NULL || player == NULL ||
        monster == NULL || monster->alive == 0U ||
        (monster->subtype != 4U && monster->subtype != 13U) ||
        goalStep == 0U || goalStep > 3U || sourceTile == destTile ||
        !EspNativeGameplayPlayerState_snapshot(&playerBefore)) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u tile=%u->%u goal=%u/3 cause=state-not-ready mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)sourceTile,
               (unsigned int)destTile,
               (unsigned int)goalStep);
        return 0;
    }

    if (playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle ||
        !EspMapSpriteTopology_getEntity(spriteIndex, &type, &subtype,
                                        &linkState, &linkOrder) ||
        type != TURN_TYPE_ENEMY || subtype != monster->subtype ||
        (linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                      ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) !=
            (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
             ESP_MAP_SPRITE_TOPOLOGY_ALIVE) ||
        (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != destTile ||
        linkOrder == 0U || !tileCenter(destTile, &monsterX, &monsterY)) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u subtype=%u tile=%u->%u goal=%u/3 cause=committed-destination-not-exact mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)(monster != NULL ? monster->subtype : 0U),
               (unsigned int)sourceTile,
               (unsigned int)destTile,
               (unsigned int)goalStep);
        return 0;
    }

    dx = (int64_t)monsterX - playerView->destX;
    dy = (int64_t)monsterY - playerView->destY;
    worldDistance = (uint32_t)(dx * dx + dy * dy);
    if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0) ||
        worldDistance > (uint32_t)(TURN_TILE_SIZE * TURN_TILE_SIZE) ||
        !cardinalLosClear(monsterX, monsterY,
                          playerView->destX, playerView->destY,
                          monster->spriteIndex)) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u subtype=%u tile=%u goal=%u/3 distance2=%u cause=attack-gate-not-exact mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)destTile,
               (unsigned int)goalStep,
               (unsigned int)worldDistance);
        return 0;
    }

    weaponId = monsterAttacks[(uint32_t)monster->subtype * 2U +
                              (monster->alternateAttack != 0U ? 1U : 0U)];
    loops = monsterShots[monster->subtype];
    if (weaponId >= TURN_MONSTER_WEAPON_COUNT ||
        monsterWeapons[weaponId].valid == 0U ||
        monsterWeapons[weaponId].rangeMin != 0U || loops != 3U) {
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u subtype=%u weapon=%u loops=%u cause=three-goal-attack-contract-mismatch mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)weaponId,
               (unsigned int)loops);
        return 0;
    }

    randomBefore = (*EspNativeProcessRng_live());
    randomFNVBefore = randomFNV(&randomBefore);
    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();
    memset(&roll, 0, sizeof(roll));
    if (!rollMonsterAttack(doomRpg, monster, player, weaponId, loops, &roll)) {
        (*EspNativeProcessRng_live()) = randomBefore;
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u subtype=%u goal=%u/3 cause=attack-roll-failed rngRollback=yes mutation=no\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)goalStep);
        return 0;
    }

    prospectivePlayerPain(player, roll.totalDamage, roll.totalArmorDamage,
                          &healthAfter, &armorAfter);
    (*EspNativeProcessRng_live()) = randomBefore;
    randomFNVAfter = randomFNV(EspNativeProcessRng_live());
    playerFNVAfter = EspNativeGameplayPlayerState_fingerprint();
    rngExact = memcmp(EspNativeProcessRng_live(), &randomBefore, sizeof(randomBefore)) == 0;
    playerExact = memcmp(EspNativeGameplayPlayerState_view(),
                         &playerBefore, sizeof(playerBefore)) == 0;
    if (!rngExact || !playerExact) {
        (void)EspNativeGameplayPlayerState_restore(&playerBefore);
        (*EspNativeProcessRng_live()) = randomBefore;
        printf("[MONSTER3ATTACK] DEFER reason=%s sprite=%u subtype=%u goal=%u/3 cause=probe-rollback-not-exact rngExact=%s playerExact=%s mutation=no\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)goalStep,
               rngExact ? "yes" : "NO",
               playerExact ? "yes" : "NO");
        return 0;
    }

    ++turnOwner.view.attackProbes;
    turnOwner.view.lastAttackerSpriteIndex = monster->spriteIndex;
    printf("[MONSTER3ATTACK] ATTACK-PROBE reason=%s sprite=%u subtype=%u mType=%u tile=%u->%u weapon=%u alt=%u loops=%u goalStep=%u/3 distance2=%u adjacentCardinal=yes trace=clear hitLoops=%u firstRandHit=%u firstCalcHit=%d firstCritLimit=%d firstRandDamage=%u totalDamage=%d armorDamage=%d crit=%u rngCalls=%u missProjectileRng=%u playerHP=%u->%u armor=%u->%u lethal=%s playerFNV=%08x->%08x rng=%08x->%08x rngRollback=yes playerExact=yes sameTurn=yes movementAlreadyCommitted=yes producerProbe=%u gameplayMutation=no\n",
           reasonName(reason),
           (unsigned int)monster->spriteIndex,
           (unsigned int)monster->subtype,
           (unsigned int)monster->mType,
           (unsigned int)sourceTile,
           (unsigned int)destTile,
           (unsigned int)weaponId,
           (unsigned int)monster->alternateAttack,
           (unsigned int)roll.loops,
           (unsigned int)goalStep,
           (unsigned int)worldDistance,
           (unsigned int)roll.hitLoops,
           (unsigned int)roll.firstRandHit,
           (int)roll.firstCalcHit,
           (int)roll.firstCritLimit,
           (unsigned int)roll.firstRandDamage,
           (int)roll.totalDamage,
           (int)roll.totalArmorDamage,
           (unsigned int)roll.gotCrit,
           (unsigned int)roll.rngCalls,
           (unsigned int)roll.missProjectileRngCalls,
           (unsigned int)p1Health(player->param1),
           (unsigned int)healthAfter,
           (unsigned int)p1Armor(player->param1),
           (unsigned int)armorAfter,
           healthAfter == 0U ? "deferred-player-death" : "no",
           (unsigned int)playerFNVBefore,
           (unsigned int)playerFNVAfter,
           (unsigned int)randomFNVBefore,
           (unsigned int)randomFNVAfter,
           (unsigned int)turnOwner.view.attackProbes);
    return 1;
}

int EspNativeGameplayMonsterTurn_postMoveGoal(struct DoomRPG_s* doomRpgBase,
                                              uint16_t spriteIndex,
                                              uint16_t sourceTile,
                                              uint16_t destTile) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspNativeGameplayMonsterRecord* monster;
    const EspPlayerViewState* playerView;
    const EspNativeGameplayPlayerState* player;
    EspNativeGameplayPlayerState playerBefore;
    MonsterTurnRoll roll;
    Random_t randomBefore;
    uint32_t randomFNVBefore;
    uint32_t randomFNVAfter;
    uint32_t playerFNVBefore;
    uint32_t playerFNVAfter;
    uint8_t type;
    uint8_t subtype;
    uint16_t linkState;
    uint16_t linkOrder;
    uint8_t weaponId;
    uint8_t loops;
    uint8_t healthAfter;
    uint8_t armorAfter;
    uint8_t reason;
    int32_t monsterX;
    int32_t monsterY;
    int64_t dx;
    int64_t dy;
    uint32_t worldDistance;
    int rngExact;
    int playerExact;

    /*
     * Explicit composition boundary replacing the historical linker wrap.
     * The legacy i=3 families (subtypes 4/13) own their bounded continuation
     * transaction in ThreeGoalTurn; all other families stay on the ordinary
     * one-step post-move path below.
     *
     * Perform this dispatch before syncOwner()/probe accounting to preserve
     * the exact previous wrapper ordering for subtype 4/13.
     */
    monster = EspNativeGameplayMonsterState_find(spriteIndex);
    if (monster != NULL && (monster->subtype == 4U || monster->subtype == 13U)) {
        return EspNativeGameplayMonsterThreeGoalTurn_postMoveGoal(
            doomRpgBase, spriteIndex, sourceTile, destTile);
    }

    if (!syncOwner()) {
        printf("[MONSTERPOSTMOVE] DEFER sprite=%u tile=%u->%u cause=turn-owner-not-ready mutation=no rngConsumed=0\n",
               (unsigned int)spriteIndex,
               (unsigned int)sourceTile,
               (unsigned int)destTile);
        return 0;
    }

    reason = turnOwner.view.lastReason;
    ++turnOwner.view.probes;
    playerView = EspPlayerView_view();
    player = EspNativeGameplayPlayerState_view();
    monster = EspNativeGameplayMonsterState_find(spriteIndex);

    if (doomRpg == NULL || playerView == NULL || player == NULL ||
        monster == NULL || monster->alive == 0U || monster->subtype >= 14U ||
        sourceTile == destTile ||
        !EspNativeGameplayPlayerState_snapshot(&playerBefore)) {
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u tile=%u->%u cause=state-not-ready mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)sourceTile,
               (unsigned int)destTile);
        return 0;
    }

    /* Legacy Entity_aiMoveToGoal() has two goal counts. Subtypes 1 and 5 use
     * i=1 and may attack when the just-committed first move lands adjacent.
     * Subtypes 4 and 13 are also attack-capable, but i=3: legacy attempts up to
     * three same-turn movement goals before the attack gate. Native movement
     * currently publishes one step only, so those families must remain closed. */
    if (monster->subtype == 4U || monster->subtype == 13U) {
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u tile=%u->%u cause=legacy-goal-steps-3 ownedSteps=1 multiStepMovement=deferred mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)sourceTile,
               (unsigned int)destTile);
        return 1;
    }
    if (monster->subtype != 1U && monster->subtype != 5U) {
        DRPG_LOGT("[MONSTERPOSTMOVE] COMPLETE reason=%s sprite=%u subtype=%u tile=%u->%u legacyAttackCapable=no attack=no mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)sourceTile,
               (unsigned int)destTile);
        return 1;
    }

    if (playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle ||
        !EspMapSpriteTopology_getEntity(spriteIndex, &type, &subtype,
                                        &linkState, &linkOrder) ||
        type != TURN_TYPE_ENEMY || subtype != monster->subtype ||
        (linkState & (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
                      ESP_MAP_SPRITE_TOPOLOGY_ALIVE)) !=
            (ESP_MAP_SPRITE_TOPOLOGY_LINKED |
             ESP_MAP_SPRITE_TOPOLOGY_ALIVE) ||
        (linkState & ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK) != destTile ||
        linkOrder == 0U || !tileCenter(destTile, &monsterX, &monsterY)) {
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u tile=%u->%u cause=committed-destination-not-exact mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)sourceTile,
               (unsigned int)destTile);
        return 0;
    }

    dx = (int64_t)monsterX - playerView->destX;
    dy = (int64_t)monsterY - playerView->destY;
    worldDistance = (uint32_t)(dx * dx + dy * dy);
    if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0) ||
        worldDistance > (uint32_t)(TURN_TILE_SIZE * TURN_TILE_SIZE)) {
        DRPG_LOGT("[MONSTERPOSTMOVE] COMPLETE reason=%s sprite=%u subtype=%u tile=%u->%u distance2=%u adjacentCardinal=no attack=no mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)sourceTile,
               (unsigned int)destTile,
               (unsigned int)worldDistance);
        return 1;
    }

    if (!cardinalLosClear(monsterX, monsterY,
                          playerView->destX, playerView->destY,
                          monster->spriteIndex)) {
        DRPG_LOGT("[MONSTERPOSTMOVE] COMPLETE reason=%s sprite=%u subtype=%u tile=%u->%u distance2=%u adjacentCardinal=yes trace=blocked attack=no mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)sourceTile,
               (unsigned int)destTile,
               (unsigned int)worldDistance);
        return 1;
    }

    weaponId = monsterAttacks[(uint32_t)monster->subtype * 2U +
                              (monster->alternateAttack != 0U ? 1U : 0U)];
    loops = monsterShots[monster->subtype];
    if (weaponId >= TURN_MONSTER_WEAPON_COUNT ||
        monsterWeapons[weaponId].valid == 0U ||
        monsterWeapons[weaponId].rangeMin != 0U || loops != 1U) {
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u weapon=%u loops=%u cause=one-step-melee-contract-mismatch mutation=no rngConsumed=0\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               (unsigned int)weaponId,
               (unsigned int)loops);
        return 0;
    }

    {
        const EspNativeGameplayMonsterTurnView* delivered =
            EspNativeGameplayMonsterActivation_turnView();
        if (delivered == NULL || delivered->active != 1U ||
            delivered->sourceArenaFNV1a != turnOwner.view.sourceArenaFNV1a) {
            printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u cause=activation-filter-not-ready mutation=no rngConsumed=0\n",
                   reasonName(reason),
                   (unsigned int)spriteIndex,
                   (unsigned int)monster->subtype);
            return 0;
        }
        if (delivered->attackProbes != turnOwner.view.attackProbes) {
            printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u producerProbe=%u deliveredProbe=%u cause=previous-attack-probe-pending simultaneousAttack=fail-closed mutation=no rngConsumed=0\n",
                   reasonName(reason),
                   (unsigned int)spriteIndex,
                   (unsigned int)monster->subtype,
                   (unsigned int)turnOwner.view.attackProbes,
                   (unsigned int)delivered->attackProbes);
            return 0;
        }
    }

    randomBefore = (*EspNativeProcessRng_live());
    randomFNVBefore = randomFNV(&randomBefore);
    playerFNVBefore = EspNativeGameplayPlayerState_fingerprint();
    memset(&roll, 0, sizeof(roll));
    if (!rollMonsterAttack(doomRpg, monster, player, weaponId, loops, &roll)) {
        (*EspNativeProcessRng_live()) = randomBefore;
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u cause=attack-roll-failed rngRollback=yes mutation=no\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype);
        return 0;
    }

    prospectivePlayerPain(player, roll.totalDamage, roll.totalArmorDamage,
                          &healthAfter, &armorAfter);
    (*EspNativeProcessRng_live()) = randomBefore;
    randomFNVAfter = randomFNV(EspNativeProcessRng_live());
    playerFNVAfter = EspNativeGameplayPlayerState_fingerprint();
    rngExact = memcmp(EspNativeProcessRng_live(), &randomBefore, sizeof(randomBefore)) == 0;
    playerExact = memcmp(EspNativeGameplayPlayerState_view(),
                         &playerBefore, sizeof(playerBefore)) == 0;
    if (!rngExact || !playerExact) {
        (void)EspNativeGameplayPlayerState_restore(&playerBefore);
        (*EspNativeProcessRng_live()) = randomBefore;
        printf("[MONSTERPOSTMOVE] DEFER reason=%s sprite=%u subtype=%u cause=probe-rollback-not-exact rngExact=%s playerExact=%s mutation=no\n",
               reasonName(reason),
               (unsigned int)spriteIndex,
               (unsigned int)monster->subtype,
               rngExact ? "yes" : "NO",
               playerExact ? "yes" : "NO");
        return 0;
    }

    ++turnOwner.view.attackProbes;
    turnOwner.view.lastAttackerSpriteIndex = monster->spriteIndex;
    printf("[MONSTERPOSTMOVE] ATTACK-PROBE reason=%s sprite=%u subtype=%u mType=%u tile=%u->%u weapon=%u alt=%u loops=%u goalStep=1/1 distance2=%u adjacentCardinal=yes trace=clear hitLoops=%u firstRandHit=%u firstCalcHit=%d firstCritLimit=%d firstRandDamage=%u totalDamage=%d armorDamage=%d crit=%u rngCalls=%u missProjectileRng=%u playerHP=%u->%u armor=%u->%u lethal=%s playerFNV=%08x->%08x rng=%08x->%08x rngRollback=yes playerExact=yes sameTurn=yes movementAlreadyCommitted=yes gameplayMutation=no\n",
           reasonName(reason),
           (unsigned int)monster->spriteIndex,
           (unsigned int)monster->subtype,
           (unsigned int)monster->mType,
           (unsigned int)sourceTile,
           (unsigned int)destTile,
           (unsigned int)weaponId,
           (unsigned int)monster->alternateAttack,
           (unsigned int)roll.loops,
           (unsigned int)worldDistance,
           (unsigned int)roll.hitLoops,
           (unsigned int)roll.firstRandHit,
           (int)roll.firstCalcHit,
           (int)roll.firstCritLimit,
           (unsigned int)roll.firstRandDamage,
           (int)roll.totalDamage,
           (int)roll.totalArmorDamage,
           (unsigned int)roll.gotCrit,
           (unsigned int)roll.rngCalls,
           (unsigned int)roll.missProjectileRngCalls,
           (unsigned int)p1Health(player->param1),
           (unsigned int)healthAfter,
           (unsigned int)p1Armor(player->param1),
           (unsigned int)armorAfter,
           healthAfter == 0U ? "deferred-player-death" : "no",
           (unsigned int)playerFNVBefore,
           (unsigned int)playerFNVAfter,
           (unsigned int)randomFNVBefore,
           (unsigned int)randomFNVAfter);
    return 1;
}

static void observeAndProbe(DoomRPG_t* doomRpg) {
    const EspPlayerViewState* playerView;
    const EspNativeGameplayMonsterCombatView* combat;
    uint8_t reason = ESP_NATIVE_GAMEPLAY_MONSTER_TURN_NONE;

    if (!syncOwner()) return;
    playerView = EspPlayerView_view();
    combat = EspNativeGameplayMonsterCombat_view();

    if (playerView != NULL && playerView->active == 1U &&
        playerView->viewX == playerView->destX &&
        playerView->viewY == playerView->destY &&
        playerView->viewAngle == playerView->destAngle) {
        if (turnOwner.viewBaseline == 0U) {
            turnOwner.lastViewX = playerView->viewX;
            turnOwner.lastViewY = playerView->viewY;
            turnOwner.lastViewAngle = playerView->viewAngle;
            turnOwner.viewBaseline = 1U;
        }
        else {
            const int32_t previousAngle = turnOwner.lastViewAngle;
            if (playerView->viewX != turnOwner.lastViewX ||
                playerView->viewY != turnOwner.lastViewY) {
                reason = ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE;
            }
            else if (playerView->viewAngle != previousAngle) {
                /*
                 * Legacy DoomCanvas_finishRotation() updates facing/tile
                 * semantics but deliberately does not call Game_advanceTurn().
                 * Rotation must therefore refresh this observer baseline
                 * without scheduling monster AI, consuming gameplay RNG or
                 * mutating the monster/player owners.
                 */
                DRPG_LOGT("[MONSTERTURN] ROTATE-NO-TURN angle=%d->%d scheduled=%u mutation=no rngConsumed=0 legacyAdvance=no\n",
                       (int)previousAngle,
                       (int)playerView->viewAngle,
                       (unsigned int)turnOwner.view.scheduledTurns);
            }
            turnOwner.lastViewX = playerView->viewX;
            turnOwner.lastViewY = playerView->viewY;
            turnOwner.lastViewAngle = playerView->viewAngle;
        }
    }

    if (combat != NULL && combat->active == 1U) {
        if (turnOwner.combatBaseline == 0U) {
            turnOwner.observedCombatAttacks = combat->attacks;
            turnOwner.combatBaseline = 1U;
        }
        else if (combat->attacks != turnOwner.observedCombatAttacks) {
            turnOwner.observedCombatAttacks = combat->attacks;
            turnOwner.view.observedPlayerAttacks = combat->attacks;
            reason = ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK;
        }
    }

    if (turnOwner.attackPending != 0U) {
        if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_NONE) {
            reason = ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK;
        }
        else if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK) {
            /* A future producer may also expose the same attack through the
             * combat counter. Collapse the duplicate semantic turn exactly. */
            turnOwner.attackPending = 0U;
            turnOwner.pendingAttackSequence = 0U;
        }
        else {
            printf("[MONSTERTURN] ATTACK-DEFER seq=%u conflict=%s pending=retained mutation=no\n",
                   (unsigned int)turnOwner.pendingAttackSequence,
                   reasonName(reason));
        }
    }

    if (turnOwner.passPending != TURN_PENDING_NONE) {
        const uint8_t pendingKind = turnOwner.passPending;
        if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_NONE) {
            reason = pendingKind == TURN_PENDING_AUTOMAP_BLOCKED_MOVE
                         ? ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE
                         : (pendingKind == TURN_PENDING_SELECT_DOOR
                                ? ESP_NATIVE_GAMEPLAY_MONSTER_TURN_SELECT_DOOR
                                : ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN);
        }
        else {
            printf("[MONSTERTURN] %s-DEFER seq=%u conflict=%s pending=cleared mutation=no\n",
                   pendingKind == TURN_PENDING_AUTOMAP_BLOCKED_MOVE
                       ? "AUTOMAP-BLOCKED"
                       : (pendingKind == TURN_PENDING_SELECT_DOOR
                              ? "SELECT-DOOR"
                              : "PASS"),
                   (unsigned int)turnOwner.pendingPassSequence,
                   reasonName(reason));
            turnOwner.passPending = TURN_PENDING_NONE;
            turnOwner.pendingPassSequence = 0U;
        }
    }

    if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_NONE) return;
    if (EspNativeGameplayDialog_isActive() ||
        EspNativeGameplayLevelUp_isActive()) {
        const int levelUpActive = EspNativeGameplayLevelUp_isActive();
        printf("[MONSTERTURN] SKIP reason=%s %s=active legacySkipTurn=yes mutation=no\n",
               reasonName(reason),
               levelUpActive ? "levelup" : "dialog");
        if ((reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN &&
             turnOwner.passPending == TURN_PENDING_PASS) ||
            (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE &&
             turnOwner.passPending ==
                 TURN_PENDING_AUTOMAP_BLOCKED_MOVE) ||
            (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_SELECT_DOOR &&
             turnOwner.passPending == TURN_PENDING_SELECT_DOOR)) {
            turnOwner.passPending = TURN_PENDING_NONE;
            turnOwner.pendingPassSequence = 0U;
        }
        if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK &&
            turnOwner.attackPending != 0U) {
            printf("[MONSTERTURN] ATTACK-CANCEL seq=%u cause=modal-active legacySkipTurn=yes\n",
                   (unsigned int)turnOwner.pendingAttackSequence);
            turnOwner.attackPending = 0U;
            turnOwner.pendingAttackSequence = 0U;
        }
        return;
    }

    {
        uint32_t passSequence =
            reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PASS_TURN &&
                    turnOwner.passPending == TURN_PENDING_PASS
                ? turnOwner.pendingPassSequence
                : 0U;
        uint32_t attackSequence =
            reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK &&
                    turnOwner.attackPending != 0U
                ? turnOwner.pendingAttackSequence
                : 0U;
        uint32_t blockedMoveSequence =
            reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_MOVE &&
                    turnOwner.passPending ==
                        TURN_PENDING_AUTOMAP_BLOCKED_MOVE
                ? turnOwner.pendingPassSequence
                : 0U;
        uint32_t doorSequence =
            reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_SELECT_DOOR &&
                    turnOwner.passPending == TURN_PENDING_SELECT_DOOR
                ? turnOwner.pendingPassSequence
                : 0U;
        if (passSequence != 0U || blockedMoveSequence != 0U ||
            doorSequence != 0U) {
            turnOwner.passPending = TURN_PENDING_NONE;
            turnOwner.pendingPassSequence = 0U;
        }
        if (reason == ESP_NATIVE_GAMEPLAY_MONSTER_TURN_PLAYER_ATTACK &&
            turnOwner.attackPending != 0U) {
            turnOwner.attackPending = 0U;
            turnOwner.pendingAttackSequence = 0U;
        }
        ++turnOwner.view.scheduledTurns;
        /* Legacy Game_advanceTurn -> Player_updateBerserkerTics counts one
         * "move" per player turn, independently of enemy count/AI probes. */
        EspPlayerFreshMap_recordMove();
        DRPG_LOGT("[MONSTERTURN] SCHEDULE n=%u reason=%s passSeq=%u attackSeq=%u blockedAutomapSeq=%u doorSeq=%u player=%d,%d angle=%d playerFNV=%08x monsterFNV=%08x mode=probe rollback=required\n",
               (unsigned int)turnOwner.view.scheduledTurns,
               reasonName(reason),
               (unsigned int)passSequence,
               (unsigned int)attackSequence,
               (unsigned int)blockedMoveSequence,
               (unsigned int)doorSequence,
               playerView != NULL ? (int)playerView->viewX : -1,
               playerView != NULL ? (int)playerView->viewY : -1,
               playerView != NULL ? (int)playerView->viewAngle : -1,
               (unsigned int)EspNativeGameplayPlayerState_fingerprint(),
               combat != NULL ? (unsigned int)combat->currentMonsterFNV1a : 0U);
    }
    runProbe(doomRpg, reason);
}

int EspNativeGameplayMonsterTurn_requestPlayerAttack(uint32_t inputSequence) {
    if (!syncOwner() || turnOwner.attackPending != 0U) return 0;
    turnOwner.pendingAttackSequence = inputSequence;
    turnOwner.attackPending = 1U;
    printf("[MONSTERTURN] ATTACK-REQUEST seq=%u source=explicit-native-player-attack rollback=available-until-cancel\n",
           (unsigned int)inputSequence);
    return 1;
}

int EspNativeGameplayMonsterTurn_cancelPlayerAttack(uint32_t inputSequence) {
    if (turnOwner.attackPending == 0U ||
        turnOwner.pendingAttackSequence != inputSequence) {
        return 0;
    }
    turnOwner.attackPending = 0U;
    turnOwner.pendingAttackSequence = 0U;
    printf("[MONSTERTURN] ATTACK-CANCEL seq=%u cause=action-rollback scheduled=no\n",
           (unsigned int)inputSequence);
    return 1;
}

int EspNativeGameplayMonsterTurn_canRequestPassTurn(void) {
    return syncOwner() && turnOwner.passPending == TURN_PENDING_NONE &&
           turnOwner.attackPending == 0U;
}

int EspNativeGameplayMonsterTurn_requestPassTurn(uint32_t inputSequence) {
    if (!syncOwner() || turnOwner.passPending != TURN_PENDING_NONE) return 0;
    turnOwner.pendingPassSequence = inputSequence;
    turnOwner.passPending = TURN_PENDING_PASS;
    return 1;
}

int EspNativeGameplayMonsterTurn_requestSelectDoor(uint32_t inputSequence) {
    if (!syncOwner() || inputSequence == 0U ||
        turnOwner.passPending != TURN_PENDING_NONE) {
        return 0;
    }
    turnOwner.pendingPassSequence = inputSequence;
    turnOwner.passPending = TURN_PENDING_SELECT_DOOR;
    printf("[MONSTERTURN] DOOR-REQUEST seq=%u source=select-door legacyAdvance=yes activation=post-door-render rollback=closed\n",
           (unsigned int)inputSequence);
    return 1;
}

int EspNativeGameplayMonsterTurn_requestBlockedAutomapMove(
    uint32_t inputSequence) {
    if (!syncOwner() || inputSequence == 0U ||
        turnOwner.passPending != TURN_PENDING_NONE) {
        return 0;
    }
    turnOwner.pendingPassSequence = inputSequence;
    turnOwner.passPending = TURN_PENDING_AUTOMAP_BLOCKED_MOVE;
    printf("[MONSTERTURN] AUTOMAP-BLOCKED-REQUEST seq=%u legacyAdvance=yes viewMutation=no ownerBytes=unchanged\n",
           (unsigned int)inputSequence);
    return 1;
}

int EspNativeGameplayMonsterTurn_barrelTarget(uint32_t probe,
                                                uint16_t* sprite, uint16_t* tile) {
    if (probe==0U || probe!=turnOwner.barrelProbe ||
        probe!=turnOwner.view.attackProbes || sprite==NULL || tile==NULL)
        return 0;
    *sprite=turnOwner.barrelSprite;
    *tile=turnOwner.barrelTile;
    return 1;
}

void EspNativeGameplayMonsterTurn_reset(void) {
    memset(&turnOwner, 0, sizeof(turnOwner));
    turnOwner.view.lastAttackerSpriteIndex = TURN_NO_SPRITE;
    turnOwner.view.lastMovementSpriteIndex = TURN_NO_SPRITE;
}

const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void) {
    return syncOwner() ? &turnOwner.view : NULL;
}

/* RC8: explicit post-resource leaf, even on resource/action fatal return.
 * Match the former wrapper's observation and fail-closed activation order. */
void EspNativeGameplayMonsterTurn_afterPlayerResourcesService(struct DoomRPG_s* doomRpg) {
    observeAndProbe((DoomRPG_t*)doomRpg);
    (void)EspNativeGameplayMonsterActivation_serviceTurn();
}

/* Subtype10 transaction reads must never initialize or reset MonsterTurn.
 * This is a settled-owner borrow, not the ordinary synchronization API. */
#include "esp_native_subtype10_turn_consumer.h"
const EspNativeGameplayMonsterTurnView* EspNativeSubtype10TurnConsumer_raw(void) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!runtime||!runtime->arenaFNV1a||turnOwner.view.active!=1U||
       turnOwner.view.sourceArenaFNV1a!=runtime->arenaFNV1a)return NULL;
    return &turnOwner.view;
}
