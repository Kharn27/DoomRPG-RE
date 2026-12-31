#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "Render.h"

#include "esp_map_sprite_topology.h"
#include "esp_asset_pack.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_hit_feedback.h"
#include "esp_native_gameplay_hub.h"
#include "esp_native_gameplay_controls.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_gib_fx.h"
#include "esp_native_gameplay_gib_sheet.h"
#include "esp_native_indexed_bmp.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_movement_probe.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_sprite_renderer.h"
#include "esp_native_gameplay_dog_blood.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_session.h" /* RC9 coordinator declarations */
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_transition_handoff.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"

/* RC9: explicit native session coordinator. Its service/reset choreography is
 * unchanged from the proven outer wrapper, including fatal/early leaf returns. */
#define GIBFX_MAX_SPRITES 1024U
#define GIBFX_SEEN_BYTES (GIBFX_MAX_SPRITES / 8U)
#define GIBFX_VISUAL_HIDDEN 0x80U
#define GIBFX_WORLD_TOP 20
#define GIBFX_WORLD_BOTTOM 99
#define GIBFX_CENTER_X 80
#define GIBFX_CENTER_Y 52
#define GIBFX_MIN_PARTICLES 14U
#define GIBFX_MAX_PARTICLES 26U
#define GIBFX_CHUNKS 5U
#define GIBFX_DISPLAY_MS 350U
#define GIBFX_NO_SPRITE 0xffffU

#define HITFX_MAX_PARTICLES 64U
#define HITFX_DISPLAY_MS 350U
#define HITFX_RED565 0xb800U
#define HITFX_GREEN565 0x0600U
#define HITFX_BLUE565 0x0017U
#define HITFX_EXTINGUISHER_GRAY565 0xce79U
#define HITFX_EXTINGUISHER_PARTICLES 15U

#define GIBFX_RED_DARK 0x6000U
#define GIBFX_RED 0xb800U
#define GIBFX_RED_BRIGHT 0xf800U

#if DOOMRPG_LOGICAL_WIDTH != 160 || DOOMRPG_LOGICAL_HEIGHT != 120
#error "Native gib FX requires the 160x120 logical framebuffer"
#endif

typedef struct GibFxOwner_s {
    uint8_t seenHidden[GIBFX_SEEN_BYTES];
    uint32_t sourceArenaFNV1a;
    uint32_t bursts;
    uint32_t pixels;
    uint32_t clearAtMs;
    uint32_t activeSeed;
    uint32_t activeRepaints;
    uint16_t activeSpriteIndex;
    uint8_t activeParticles;
    uint8_t active;
    uint8_t activeDistance;
    uint8_t activeFrameTick;
} GibFxOwner;

static GibFxOwner gibFxOwner;
/* One diagnostic witness per source sprite frame; no decoded atlas remains. */
static uint32_t impactLoggedProbe;
static uint8_t impactLoggedFrame;
static uint32_t impactUnavailableProbe;

/* Real original indexed gibs_24.bmp atlas is stored only as <= 550B of
 * validated immutable metadata. Actual pixels are streamed in bounded
 * rows from the native PAK into the existing 160x120 framebuffer. Never
 * keep an unpacked sheet, ZIP entry, or second framebuffer. */
static EspNativeIndexedBmp originalGibs24;
static EspNativeIndexedBmp originalGibs24Berserk;
static uint8_t originalGibs24Ready;
static uint8_t originalGibs24BerserkReady;
static uint8_t originalGibs24Unavailable;
static uint8_t originalGibs24Report;

typedef struct HitFxOwner_s {
    uint32_t sourceArenaFNV1a;
    uint32_t sequence;
    uint32_t seed;
    uint32_t armedAtMs;
    uint32_t clearAtMs;
    uint32_t paints;
    uint32_t pixels;
    uint16_t spriteIndex;
    uint16_t color565;
    uint8_t distance;
    uint8_t particleCount;
    uint8_t active;
    uint8_t reserved;
} HitFxOwner;

static HitFxOwner hitFxOwner;

int EspNativeGameplayGibFx_paintCapture(uint32_t operand, uint32_t ageMs,
    uint32_t durationMs, uint32_t seed) {
    uint16_t* fb = Esp32PlatformVideo_framebuffer();
    uint16_t color;
    uint32_t i, remaining;
    if (fb == NULL || Esp32PlatformVideo_framebufferSizeBytes() != 160U * 120U * 2U ||
        ((operand >> 24U) & 31U) != 3U || durationMs == 0U ||
        durationMs > 10000U || ageMs >= durationMs) return 0;
    color = (uint16_t)(((operand & 255U) >> 3U) << 11U |
            (((operand >> 8U) & 255U) >> 2U) << 5U |
            (((operand >> 16U) & 255U) >> 3U));
    remaining = durationMs - ageMs;
    seed ^= operand ^ 0x91e10da5U;
    /* Legacy capture: 45 particles, +/-44 starting field, sizes 1..4,
     * attraction toward centre rather than a blood spray. Deterministic local
     * visual RNG follows the native FX contract, not legacy ParticleSystem. */
    for (i = 0U; i < 45U; ++i) {
        int x, y, size, dx, dy;
        seed = seed * 1664525U + 1013904223U;
        dx = (int)((seed >> 8U) % 89U) - 44;
        seed = seed * 1664525U + 1013904223U;
        dy = (int)((seed >> 8U) % 89U) - 44;
        size = 1 + (int)((seed >> 24U) & 3U);
        x = 80 + (dx * (int)remaining) / (int)durationMs;
        y = 67 + (dy * (int)remaining) / (int)durationMs;
        for (dy = 0; dy < size; ++dy) for (dx = 0; dx < size; ++dx) {
            int px = x + dx, py = y + dy;
            if (px >= 0 && px < 160 && py >= 20 && py <= 99)
                fb[py * 160 + px] = color;
        }
    }
    return 1;
}

static uint32_t xorshift32(uint32_t* state) {
    uint32_t x = *state;
    if (x == 0U) x = 0x6d2b79f5U;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static const EspNativeGameplayMonsterView* syncOwner(void) {
    const EspNativeGameplayMonsterView* view =
        EspNativeGameplayMonsterState_view();

    if (view == NULL || view->records == NULL || view->count == 0U ||
        view->count > ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||
        view->sourceArenaFNV1a == 0U) {
        return NULL;
    }

    if (gibFxOwner.sourceArenaFNV1a != view->sourceArenaFNV1a) {
        memset(&gibFxOwner, 0, sizeof(gibFxOwner));
        gibFxOwner.sourceArenaFNV1a = view->sourceArenaFNV1a;
        gibFxOwner.activeSpriteIndex = GIBFX_NO_SPRITE;
        printf("[GIBFX] READY arena=%08x ownerBytes=%u maxSprites=%u mode=present-overlay expiryMs=%u gameplayRng=decoupled\n",
               (unsigned int)view->sourceArenaFNV1a,
               (unsigned int)sizeof(gibFxOwner),
               (unsigned int)GIBFX_MAX_SPRITES,
               (unsigned int)GIBFX_DISPLAY_MS);
    }
    return view;
}

static int seen(uint16_t spriteIndex) {
    return spriteIndex < GIBFX_MAX_SPRITES &&
           ((gibFxOwner.seenHidden[spriteIndex >> 3] >>
             (spriteIndex & 7U)) & 1U) != 0U;
}

static void setSeen(uint16_t spriteIndex, int value) {
    uint8_t mask;
    if (spriteIndex >= GIBFX_MAX_SPRITES) return;
    mask = (uint8_t)(1U << (spriteIndex & 7U));
    if (value) gibFxOwner.seenHidden[spriteIndex >> 3] |= mask;
    else gibFxOwner.seenHidden[spriteIndex >> 3] &= (uint8_t)~mask;
}

static void putPixel(uint16_t* framebuffer,
                     int x,
                     int y,
                     uint16_t color,
                     uint32_t* ioPixels) {
    if (framebuffer == NULL || ioPixels == NULL ||
        x < 0 || x >= DOOMRPG_LOGICAL_WIDTH ||
        y < GIBFX_WORLD_TOP || y > GIBFX_WORLD_BOTTOM) {
        return;
    }
    framebuffer[(unsigned int)y * DOOMRPG_LOGICAL_WIDTH + (unsigned int)x] = color;
    ++(*ioPixels);
}

static void drawDisc(uint16_t* framebuffer,
                     int cx,
                     int cy,
                     int radius,
                     uint16_t color,
                     uint32_t* ioPixels) {
    int y;
    int x;
    for (y = -radius; y <= radius; ++y) {
        for (x = -radius; x <= radius; ++x) {
            if (x * x + y * y <= radius * radius) {
                putPixel(framebuffer, cx + x, cy + y, color, ioPixels);
            }
        }
    }
}

static uint32_t particleCount(const EspNativeGameplayMonsterRecord* monster) {
    uint32_t maxHealth;
    uint32_t count;
    if (monster == NULL) return GIBFX_MIN_PARTICLES;
    maxHealth = (monster->param1 >> 8) & 0xffU;
    count = GIBFX_MIN_PARTICLES + (maxHealth >> 1);
    if (count > GIBFX_MAX_PARTICLES) count = GIBFX_MAX_PARTICLES;
    return count;
}

static uint32_t hitDistanceScale(uint8_t distance) {
    uint32_t scale = 256U;
    uint8_t i;

    if (distance <= 1U) return scale;
    /*
     * Legacy ParticleSystem_calculateScales() uses the recovered 174/256
     * vertical factor for the effective particle-count scale at tile distance
     * 2..4. Preserve that integer decay without importing ParticleSystem.
     */
    scale = 174U;
    for (i = 1U; i < distance; ++i) {
        scale = (scale * 174U) >> 8;
    }
    return scale;
}

static uint32_t hitParticleCount(
    const EspNativeGameplayMonsterRecord* monster,
    int32_t healthBefore,
    int32_t armorBefore,
    int32_t totalDamage,
    int32_t totalArmorDamage,
    uint8_t distance) {
    uint32_t maxHealth;
    uint32_t maxArmor;
    uint32_t denominator;
    uint32_t damageTotal;
    uint32_t intensity;
    uint32_t count;
    uint32_t scale;
    int32_t remaining;

    if (monster == NULL || totalDamage < 0 || totalArmorDamage < 0) return 0U;
    damageTotal = (uint32_t)(totalDamage + totalArmorDamage);
    if (damageTotal == 0U) return 0U;

    maxHealth = (monster->param1 >> 8) & 0xffU;
    maxArmor = (monster->param1 >> 24) & 0xffU;
    denominator = maxHealth;
    if (armorBefore > 0) denominator += maxArmor;
    if (denominator == 0U) denominator = 1U;

    /* Exact integer shape of legacy Combat_calcParticleIntensity(). */
    intensity = ((((damageTotal << 16) / (denominator << 8)) *
                  12288U) >> 8);
    remaining = healthBefore + armorBefore -
                totalDamage - totalArmorDamage;
    if (remaining <= 0) intensity = (intensity * 512U) >> 8;
    intensity += 128U;
    if (intensity < 256U) intensity = 256U;
    intensity >>= 8;

    scale = hitDistanceScale(distance);
    count = ((intensity * scale) + 128U) >> 8;
    if (count == 0U) count = 1U;
    if (count > HITFX_MAX_PARTICLES) count = HITFX_MAX_PARTICLES;
    return count;
}

static uint16_t hitBloodColor(const EspNativeGameplayMonsterRecord* monster) {
    int32_t parm = 0;
    if (monster == NULL) return HITFX_RED565;
    (void)EspEntityDefTypeCatalog_getParm(monster->defTile, &parm);
    if (parm == 467 && monster->subtype == 6U) return HITFX_BLUE565;
    if (parm == 467 && monster->subtype == 11U) return HITFX_GREEN565;
    return HITFX_RED565;
}

int EspNativeGameplayHitFeedback_arm(uint32_t sequence,
                                     uint16_t spriteIndex,
                                     uint8_t weaponIndex,
                                     uint8_t distance,
                                     int32_t healthBefore,
                                     int32_t armorBefore,
                                     int32_t totalDamage,
                                     int32_t totalArmorDamage) {
    const EspNativeGameplayMonsterView* view = syncOwner();
    const EspNativeGameplayMonsterRecord* monster;
    uint32_t count;

    if (view == NULL || distance == 0U || distance > 4U ||
        totalDamage < 0 || totalArmorDamage < 0 ||
        totalDamage + totalArmorDamage <= 0) {
        return 0;
    }
    monster = EspNativeGameplayMonsterState_find(spriteIndex);
    if (monster == NULL) return 0;

    /*
     * Legacy Combat_spawnBloodParticles(): Fire Ext (weapon 1) never emits
     * normal blood on monsters. Phantom family (subtype 4) gets the dedicated
     * gray Combat_spawnParticlesFire cue with exactly 15 particles; other
     * monster subtypes keep gameplay damage but have no impact particles.
     */
    if (weaponIndex == 1U) {
        if (monster->subtype != 4U) return 0;
        count = HITFX_EXTINGUISHER_PARTICLES;
    }
    else {
        count = hitParticleCount(monster, healthBefore, armorBefore,
                                 totalDamage, totalArmorDamage, distance);
        if (count == 0U) return 0;
    }

    memset(&hitFxOwner, 0, sizeof(hitFxOwner));
    hitFxOwner.sourceArenaFNV1a = view->sourceArenaFNV1a;
    hitFxOwner.sequence = sequence;
    hitFxOwner.spriteIndex = spriteIndex;
    hitFxOwner.distance = distance;
    hitFxOwner.particleCount = (uint8_t)count;
    hitFxOwner.color565 = weaponIndex == 1U
                              ? HITFX_EXTINGUISHER_GRAY565
                              : hitBloodColor(monster);
    hitFxOwner.seed = view->sourceArenaFNV1a ^ view->stateFNV1a ^
                      sequence ^ ((uint32_t)spriteIndex * 0x9e3779b9U) ^
                      0x51ed270bU;
    if (hitFxOwner.seed == 0U) hitFxOwner.seed = 0x6d2b79f5U;
    hitFxOwner.armedAtMs = DoomRPG_GetUpTimeMS();
    hitFxOwner.active = 1U;

    printf("[HITFX] ARM seq=%u sprite=%u subtype=%u weapon=%u mode=%s distance=%u damage=%d+%d total=%d color565=%04x particles=%u ownerBytes=%u visualRng=local gameplayRng=untouched\n",
           (unsigned int)sequence,
           (unsigned int)spriteIndex,
           (unsigned int)monster->subtype,
           (unsigned int)weaponIndex,
           weaponIndex == 1U ? "extinguisher-gray" : "blood",
           (unsigned int)distance,
           (int)totalDamage,
           (int)totalArmorDamage,
           (int)(totalDamage + totalArmorDamage),
           (unsigned int)hitFxOwner.color565,
           (unsigned int)hitFxOwner.particleCount,
           (unsigned int)sizeof(hitFxOwner));
    return 1;
}

int EspNativeGameplayHitFeedback_cancel(uint32_t sequence) {
    if (hitFxOwner.active == 0U || hitFxOwner.sequence != sequence) {
        return 0;
    }
    printf("[HITFX] CANCEL seq=%u sprite=%u painted=%u rollback=yes gameplayRng=untouched\n",
           (unsigned int)hitFxOwner.sequence,
           (unsigned int)hitFxOwner.spriteIndex,
           (unsigned int)hitFxOwner.paints);
    memset(&hitFxOwner, 0, sizeof(hitFxOwner));
    hitFxOwner.spriteIndex = GIBFX_NO_SPRITE;
    return 1;
}

static uint16_t hitDarkColor(uint16_t color) {
    return (uint16_t)((color >> 1) & 0x7befU);
}

static int signInt(int value) {
    return value > 0 ? 1 : (value < 0 ? -1 : 0);
}

/* C5c4: shared HIT raster is pure with respect to the presentation owner.
 * The caller supplies the framebuffer and one clock sample. */
static uint32_t drawHitPixels(uint16_t* framebuffer, const HitFxOwner* hit,
                              uint32_t now) {
    uint32_t seed;
    uint32_t scale;
    uint32_t pixels = 0U;
    uint32_t ageMs;
    uint32_t i;
    int gravity;

    /*
     * Recompute a deterministic legacy-shaped particle field for every present
     * instead of storing 64 ParticleNode objects. The recovered ParticleSystem
     * ranges are:
     *   startX -6..6, startY -9..11
     *   velX   -150..100, velY -160..-60, gravity 10, size 1..4
     *
     * Legacy fixed-point integration reduces to approximately:
     *   dx = velX * ageMs / 1000
     *   dy = velY * ageMs / 1000 + gravity * ageMs^2 / 25600
     *
     * Because armedAtMs is captured before the attack-frame render, the first
     * physical present already has meaningful particle travel. This avoids the
     * dense red stamp produced by rendering all particles at their spawn point.
     */
    ageMs = now - hit->armedAtMs;
    if (ageMs > HITFX_DISPLAY_MS) ageMs = HITFX_DISPLAY_MS;
    scale = hitDistanceScale(hit->distance);
    gravity = (10 * (int)scale + 128) >> 8;
    if (gravity < 1) gravity = 1;
    seed = hit->seed;

    for (i = 0U; i < hit->particleCount; ++i) {
        uint32_t r0 = xorshift32(&seed);
        uint32_t r1 = xorshift32(&seed);
        uint32_t r2 = xorshift32(&seed);
        int startX = (int)(r0 % 13U) - 6;
        int startY = (int)((r0 >> 8) % 21U) - 9;
        int velX = -150 + (int)(r1 % 251U);
        int velY = -160 + (int)((r1 >> 8) % 101U);
        int size = 1 + (int)(r2 & 3U);
        int x;
        int y;
        int tailX;
        int tailY;
        uint16_t color = hit->color565;

        startX = (startX * (int)scale) >> 8;
        startY = (startY * (int)scale) >> 8;
        velX = (velX * (int)scale) >> 8;
        velY = (velY * (int)scale) >> 8;
        size = (size * (int)scale + 128) >> 8;
        if (size < 1) size = 1;

        x = GIBFX_CENTER_X + startX +
            (int)(((int64_t)velX * (int64_t)ageMs) / 1000);
        y = GIBFX_CENTER_Y + startY +
            (int)(((int64_t)velY * (int64_t)ageMs) / 1000) +
            (int)(((int64_t)gravity * (int64_t)ageMs *
                   (int64_t)ageMs) / 25600);

        /*
         * One logical pixel is already 2x2 physical pixels on the CYD. Keep
         * most droplets one pixel and turn only the larger legacy sizes into a
         * one-pixel tail. This reads as a spray rather than an opaque blob.
         */
        putPixel(framebuffer, x, y, color, &pixels);
        if (size >= 3) {
            tailX = x - signInt(velX);
            tailY = y - signInt(velY);
            putPixel(framebuffer, tailX, tailY,
                     hitDarkColor(color), &pixels);
        }
    }

    return pixels;
}

static void drawHitBurst(uint16_t* framebuffer) {
    const EspNativeGameplayMonsterView* view = syncOwner();
    uint32_t pixels;
    uint32_t now;
    uint32_t ageMs;

    if (framebuffer == NULL || view == NULL || hitFxOwner.active == 0U ||
        hitFxOwner.sourceArenaFNV1a != view->sourceArenaFNV1a) {
        return;
    }

    now = DoomRPG_GetUpTimeMS();
    if (hitFxOwner.clearAtMs != 0U &&
        (int32_t)(now - hitFxOwner.clearAtMs) >= 0) {
        return;
    }
    if (hitFxOwner.clearAtMs == 0U) {
        hitFxOwner.clearAtMs = now + HITFX_DISPLAY_MS;
    }

    pixels = drawHitPixels(framebuffer, &hitFxOwner, now);
    ageMs = now - hitFxOwner.armedAtMs;
    if (ageMs > HITFX_DISPLAY_MS) ageMs = HITFX_DISPLAY_MS;

    ++hitFxOwner.paints;
    hitFxOwner.pixels += pixels;
    if (hitFxOwner.paints == 1U) {
        printf("[HITFX] PAINT seq=%u sprite=%u particles=%u pixels=%u center=%d,%d ageMs=%u leaseMs=%u color565=%04x motion=legacy-kinematic-spray presentOverlay=yes gameplayRng=untouched\n",
               (unsigned int)hitFxOwner.sequence,
               (unsigned int)hitFxOwner.spriteIndex,
               (unsigned int)hitFxOwner.particleCount,
               (unsigned int)pixels,
               GIBFX_CENTER_X,
               GIBFX_CENTER_Y,
               (unsigned int)ageMs,
               (unsigned int)HITFX_DISPLAY_MS,
               (unsigned int)hitFxOwner.color565);
    }
}

/* C5c4 HIT candidate: no syncOwner, no lease/counter write, no extra pixels
 * stored. This is one layer, not a complete GIB/HIT or WORLD transaction. */
#if defined(ESP_PLATFORM)
_Static_assert(sizeof(EspNativeGameplayHitPaintCandidate) <= 40U,
               "HIT candidate budget");
#endif
static uint32_t hitPaintHash(const void* ptr, size_t count) {
    const uint8_t* bytes = (const uint8_t*)ptr;
    uint32_t hash = 2166136261U;
    size_t i;
    for (i = 0U; i < count; ++i) hash = (hash ^ bytes[i]) * 16777619U;
    return hash;
}

/* stateFNV1a is an admission/restore witness, not a live digest:
 * findMutable() does not update it. Hash the bounded resident image instead. */
static uint32_t hitPaintRecordFNV(const EspNativeGameplayMonsterView* view) {
    return hitPaintHash(view->records, view->ownerBytes);
}

static const EspNativeGameplayMonsterView* hitPaintView(void) {
    const EspNativeGameplayMonsterView* view = EspNativeGameplayMonsterState_view();
    if (!view || !view->records || !view->count ||
        view->count > ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||
        view->ownerBytes != (size_t)view->count * sizeof(*view->records) ||
        !view->sourceArenaFNV1a || !Esp32PlatformVideo_framebuffer() ||
        Esp32PlatformVideo_framebufferSizeBytes() !=
            (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t))
        return NULL;
    if (hitFxOwner.active != 0U &&
        (hitFxOwner.active != 1U ||
         hitFxOwner.sourceArenaFNV1a != view->sourceArenaFNV1a ||
         hitFxOwner.distance == 0U || hitFxOwner.distance > 4U ||
         hitFxOwner.particleCount == 0U ||
         hitFxOwner.particleCount > HITFX_MAX_PARTICLES))
        return NULL;
    return view;
}

void EspNativeGameplayHitFeedback_abortPaintCandidate(
    EspNativeGameplayHitPaintCandidate* candidate) {
    if (candidate) memset(candidate, 0, sizeof(*candidate));
}

int EspNativeGameplayHitFeedback_paintCandidate(
    uint32_t nowMs, EspNativeGameplayHitPaintCandidate* candidate) {
    const EspNativeGameplayMonsterView* view;
    if (!candidate) return 0;
    EspNativeGameplayHitFeedback_abortPaintCandidate(candidate);
    view = hitPaintView();
    if (!view) return 0;
    candidate->framebuffer = Esp32PlatformVideo_framebuffer();
    candidate->arena = view->sourceArenaFNV1a;
    candidate->monsterFNV = hitPaintRecordFNV(view);
    candidate->ownerFNV = hitPaintHash(&hitFxOwner, sizeof(hitFxOwner));
    candidate->paintAtMs = nowMs;
    candidate->mode = 1U; /* quiet or expired: do not acknowledge expiry */
    if (hitFxOwner.active &&
        (!hitFxOwner.clearAtMs || (int32_t)(nowMs - hitFxOwner.clearAtMs) < 0)) {
        candidate->clearAtMs = hitFxOwner.clearAtMs
            ? hitFxOwner.clearAtMs : nowMs + HITFX_DISPLAY_MS;
        /* Zero is the historical unstarted sentinel. Do not silently
         * publish that ambiguous deadline at the clock wrap boundary. */
        if (!candidate->clearAtMs) {
            EspNativeGameplayHitFeedback_abortPaintCandidate(candidate);
            return 0;
        }
        candidate->pixels = drawHitPixels(
            (uint16_t*)Esp32PlatformVideo_framebuffer(), &hitFxOwner, nowMs);
        candidate->mode = 2U;
    }
    candidate->seal = hitPaintHash(candidate,
        offsetof(EspNativeGameplayHitPaintCandidate, seal));
    return 1;
}

int EspNativeGameplayHitFeedback_canCommitPaintCandidate(
    const EspNativeGameplayHitPaintCandidate* candidate) {
    const EspNativeGameplayMonsterView* view = hitPaintView();
    return candidate && view && (candidate->mode == 1U || candidate->mode == 2U) &&
        candidate->framebuffer == Esp32PlatformVideo_framebuffer() &&
        candidate->arena == view->sourceArenaFNV1a &&
        candidate->monsterFNV == hitPaintRecordFNV(view) &&
        candidate->ownerFNV == hitPaintHash(&hitFxOwner, sizeof(hitFxOwner)) &&
        candidate->seal == hitPaintHash(candidate,
            offsetof(EspNativeGameplayHitPaintCandidate, seal));
}

int EspNativeGameplayHitFeedback_commitPaintCandidate(
    EspNativeGameplayHitPaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt) {
    if (receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED ||
        !EspNativeGameplayHitFeedback_canCommitPaintCandidate(candidate))
        return 0;
    if (candidate->mode == 2U) {
        hitFxOwner.clearAtMs = candidate->clearAtMs;
        ++hitFxOwner.paints;
        hitFxOwner.pixels += candidate->pixels;
    }
    EspNativeGameplayHitFeedback_abortPaintCandidate(candidate);
    return 1;
}

static int gibUsesBerserk(void) {
    const EspNativeGameplayPlayerState* player =
        EspNativeGameplayPlayerState_view();
    return player != NULL && player->active == 1U &&
           player->berserkerTics != 0U;
}

/* Source ParticleSystem_startup selects gibs_24.bmp for our 160px
 * displayRect. The six variant rows and four animation columns are
 * source-derived; trajectories remain presentation-only approximations.
 * If that resource is absent, preserve the previous dark-circle fallback. */
static uint32_t drawOriginalGibChunks(uint16_t* framebuffer,
                                      uint32_t chunkSeed,
                                      uint32_t nowMs,
                                      uint32_t ageMs,
                                      uint8_t distance,
                                      uint8_t* outFallback, int warmOnly) {
    EspNativeIndexedBmpStats stats;
    uint32_t pixels = 0U;
    uint32_t i;
    const EspNativeIndexedBmp* sheet = &originalGibs24;
    if (outFallback == NULL || framebuffer == NULL) return 0U;
    *outFallback = 1U;
    if (distance == 0U || distance > 4U ||
        ageMs >= GIBFX_DISPLAY_MS) return 0U;
    if (originalGibs24Unavailable != 0U ||
        !EspNativeResidentGameplay_ownsWorldPresent() ||
        EspNativeGameplayControls_isActive() ||
        EspNativeResidentGameplay_isAutomapActive() ||
        EspAssetPack_isOpen() ||
        !EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) return 0U;
    if (warmOnly && (!originalGibs24Ready ||
                     (gibUsesBerserk() && !originalGibs24BerserkReady))) {
        EspAssetPack_close();
        return 0U;
    }
    memset(&stats, 0, sizeof(stats));
    if (originalGibs24Ready == 0U) {
        const EspNativeIndexedBmpStatus result =
            EspNativeIndexedBmp_open("gibs_24.bmp",
                                      &originalGibs24, &stats);
        if (result != ESP_NATIVE_INDEXED_BMP_OK ||
            originalGibs24.width < ESP_NATIVE_GIB_SHEET_WIDTH ||
            originalGibs24.height < ESP_NATIVE_GIB_SHEET_HEIGHT) {
            if (result == ESP_NATIVE_INDEXED_BMP_NOT_FOUND ||
                result == ESP_NATIVE_INDEXED_BMP_UNSUPPORTED ||
                (result == ESP_NATIVE_INDEXED_BMP_OK &&
                 (originalGibs24.width < ESP_NATIVE_GIB_SHEET_WIDTH ||
                  originalGibs24.height < ESP_NATIVE_GIB_SHEET_HEIGHT))) {
                originalGibs24Unavailable = 1U;
            }
            if (originalGibs24Report == 0U) {
                printf("[GIBSHEET] FALLBACK name=gibs_24.bmp status=%u width=%u height=%u source=legacy-atlas unavailable=%u\n",
                       (unsigned int)result,
                       (unsigned int)originalGibs24.width,
                       (unsigned int)originalGibs24.height,
                       (unsigned int)originalGibs24Unavailable);
                originalGibs24Report = 1U;
            }
            EspAssetPack_close();
            return 0U;
        }
        originalGibs24Ready = 1U;
        printf("[GIBSHEET] READY source=gibs_24.bmp width=%u height=%u frame=24x24 grid=4x6 indexed=%u metadataBytes=%u fullSheetBuffer=no\n",
               (unsigned int)originalGibs24.width,
               (unsigned int)originalGibs24.height,
               (unsigned int)originalGibs24.bitsPerPixel,
               (unsigned int)sizeof(originalGibs24));
    }

    {
        if (gibUsesBerserk()) {
            if (originalGibs24BerserkReady == 0U) {
                uint32_t p;
                originalGibs24Berserk = originalGibs24;
                for (p = 0U; p < originalGibs24Berserk.paletteCount; ++p) {
                    const uint16_t original =
                        originalGibs24.paletteRgb565[p];
                    /* Desktop SDL has a color-key by indexed pixel ID.
                     * The native indexed blitter keys by RGB565 instead:
                     * do not recolor magenta or it becomes opaque pink. */
                    if (original != 0xf81fU) {
                        originalGibs24Berserk.paletteRgb565[p] =
                            EspNativeGibSheet_berserk565(original);
                    }
                }
                originalGibs24BerserkReady = 1U;
                printf("[GIBSHEET] BERSERK palette=red+8-greenblue-half key=magenta preserved=1 metadata=bounded gameplayRng=untouched\n");
            }
            sheet = &originalGibs24Berserk;
        }
    }

    /* Source Combat_spawnBloodParticles() parameters for z=true:
     * start[-6..6,-9..11], velocity[-150..100,-175..-75], gravity=10.
     * ParticleSystem_calculateScales(tileDist) uses 174/256 decay.
     * We replay its 1+4*N visual RNG draws from chunkSeed and integrate
     * real fixed-point update equations in deterministic 25ms steps.
     * Frame column is still source wall-clock time / 175ms. */
    for (i=0U;i<GIBFX_CHUNKS;++i) {
        EspNativeGibKineticPoint particle;
        EspNativeGibSheetRect rect;
        if (!EspNativeGibSheet_sampleParticle(
                chunkSeed,(uint8_t)i,distance,ageMs,&particle)) {
            EspAssetPack_close();
            return pixels;
        }
        if (EspNativeGibSheet_plan(
                nowMs, particle.variant, particle.centerX,
                particle.centerY, particle.velocityX,
                sheet->width, sheet->height, &rect)) {
            EspNativeIndexedBmpStats drawStats;
            memset(&drawStats,0,sizeof drawStats);
            if (EspNativeIndexedBmp_blit(
                    sheet,framebuffer,DOOMRPG_LOGICAL_WIDTH,
                    DOOMRPG_LOGICAL_HEIGHT,rect.sourceX,rect.sourceY,
                    rect.width,rect.height,rect.destinationX,
                    rect.destinationY,1U,&drawStats) !=
                ESP_NATIVE_INDEXED_BMP_OK) {
                if (!warmOnly && originalGibs24Report == 0U) {
                    printf("[GIBSHEET] READ-FAILED frame=%u row=%u recovery=old-fragments\n",
                           (unsigned int)rect.frame,
                           (unsigned int)rect.variant);
                    originalGibs24Report=1U;
                }
                EspAssetPack_close();
                return pixels;
            }
            pixels+=drawStats.pixelsWritten;
        }
    }
    EspAssetPack_close();
    *outFallback = 0U;
    return pixels;
}

static uint32_t drawGibPixels(uint16_t* framebuffer,
                              uint32_t seed,
                              uint32_t particles,
                              uint32_t nowMs,
                              uint32_t ageMs,
                              uint8_t distance, int* complete) {
    uint32_t pixels = 0U;
    uint32_t i;

    if (complete != NULL) *complete = 0;
    if (framebuffer == NULL || particles == 0U) return 0U;

    /*
     * Deterministic presentation-only burst. The seed is captured when a new
     * hidden/gibbed monster is first observed, so later full world redraws can
     * repaint the exact same still-active lease without consulting mutable
     * monster-state fingerprints or extending the lease.
     */
    for (i = 0U; i < particles; ++i) {
        uint32_t r = xorshift32(&seed);
        int x = GIBFX_CENTER_X + (int)(r % 45U) - 22;
        int y = GIBFX_CENTER_Y + (int)((r >> 8) % 31U) - 13;
        int radius = ((r >> 16) & 3U) == 0U ? 1 : 0;
        uint16_t color = ((r >> 20) & 3U) == 0U
                             ? GIBFX_RED_BRIGHT
                             : GIBFX_RED;
        drawDisc(framebuffer, x, y, radius, color, &pixels);
    }

    /* Source 4x6 gibs_24.bmp atlas, 5 negative-sized chunks. The bitmap
     * range reader owns only the existing 1 KiB shared BMP scratch, and
     * does not retain a heap texture. Missing assets keep the old bounded
     * fallback explicitly instead of producing a spurious dead-monster
     * event or trying the original ZIP at runtime. */
    {
        uint8_t fallback = 1U;
        const uint32_t painted =
            drawOriginalGibChunks(framebuffer,seed,nowMs,
                                  ageMs,distance,&fallback,complete != NULL);
        pixels += painted;
        if (complete != NULL) {
            *complete = fallback == 0U;
            return pixels;
        }
        if (fallback != 0U) {
            for (i = 0U; i < GIBFX_CHUNKS; ++i) {
                uint32_t r = xorshift32(&seed);
                int x = GIBFX_CENTER_X + (int)(r % 35U) - 17;
                int y = GIBFX_CENTER_Y + (int)((r >> 8) % 23U) - 13;
                drawDisc(framebuffer, x, y, 2, GIBFX_RED_DARK, &pixels);
            }
        }
    }

    return pixels;
}

/* Matches Combat_worldDistToTileDist() of Entity_calcWorldDistance()
 * for the current monster position and settled player camera. No map-wide
 * renderer pointers, square roots, or new mutable ownership. */
static uint8_t sourceMonsterTileDistance(uint16_t spriteIndex) {
    const EspNativeGameplayMonsterPositionRecord* monster =
        EspNativeGameplayMonsterPosition_find(spriteIndex);
    const EspPlayerViewState* player = EspPlayerView_view();
    int64_t dx,dy;
    uint64_t squared;
    if (monster == NULL || player == NULL || player->active != 1U) {
        /* The old effect is centered and distance-independent; preserve
         * that witness when a position owner has not been materialized. */
        return 1U;
    }
    dx=(int64_t)monster->worldX-player->viewX;
    dy=(int64_t)monster->worldY-player->viewY;
    squared=(uint64_t)(dx*dx+dy*dy);
    return squared>65536U ? 0U
        : EspNativeGibSheet_tileDistance((uint32_t)squared);
}

static void drawBurst(uint16_t* framebuffer,
                      const EspNativeGameplayMonsterRecord* monster,
                      const EspNativeGameplayMonsterView* view) {
    uint32_t seed;
    uint32_t particles;
    uint32_t pixels;
    uint8_t distance;
    uint32_t nowMs;

    if (framebuffer == NULL || monster == NULL || view == NULL) return;
    distance=sourceMonsterTileDistance(monster->spriteIndex);
    if (distance == 0U) {
        /* Combat_explodeOnMonster() explicitly suppresses its blood
         * particles when worldDist exceeds 65536 (tileDist==-1).
         * A distant native corpse must not fabricate a gore burst. */
        printf("[GIBFX] SKIP sprite=%u source=Combat_worldDistToTileDist distance=out-of-range-4 gore=no gameplayRng=untouched\n",
               (unsigned int)monster->spriteIndex);
        return;
    }
    nowMs=DoomRPG_GetUpTimeMS();
    seed = view->sourceArenaFNV1a ^ view->stateFNV1a ^
           ((uint32_t)monster->spriteIndex * 0x9e3779b9U) ^ 0xa511e9b3U;
    particles = particleCount(monster);

    /* Legacy Combat_spawnBloodParticles() is a screen-space effect around the
     * crosshair. Native SELECT combat is currently a cardinal forward trace, so
     * its victim is centered in the viewport. Keep this owner bounded and
     * presentation-only; later projection ownership can replace the center
     * constants without changing monster/gameplay state. */
    pixels = drawGibPixels(framebuffer,seed,particles,nowMs,
                           0U,distance,NULL);

    ++gibFxOwner.bursts;
    gibFxOwner.pixels += pixels;
    gibFxOwner.activeSeed = seed;
    gibFxOwner.activeRepaints = 0U;
    gibFxOwner.activeSpriteIndex = monster->spriteIndex;
    gibFxOwner.activeParticles = (uint8_t)particles;
    gibFxOwner.activeDistance = distance;
    gibFxOwner.activeFrameTick = 0U;
    gibFxOwner.clearAtMs = nowMs + GIBFX_DISPLAY_MS;
    gibFxOwner.active = 1U;
    printf("[GIBFX] PAINT sprite=%u subtype=%u particles=%u chunks=%u pixels=%u center=%d,%d ownerBytes=%u leaseMs=%u visualRng=local gameplayRng=untouched legacyParticleSystem=no\n",
           (unsigned int)monster->spriteIndex,
           (unsigned int)monster->subtype,
           (unsigned int)particles,
           (unsigned int)GIBFX_CHUNKS,
           (unsigned int)pixels,
           GIBFX_CENTER_X,
           GIBFX_CENTER_Y,
           (unsigned int)sizeof(gibFxOwner),
           (unsigned int)GIBFX_DISPLAY_MS);
}

static void decorateActiveGib(void) {
    const EspNativeGameplayMonsterView* view = syncOwner();
    uint16_t* framebuffer;
    size_t expectedBytes;
    uint32_t now;
    uint32_t pixels;

    /*
     * syncOwner() runs first so a map/runtime identity change invalidates a
     * short-lived burst before it can be composed onto the new world.
     */
    if (view == NULL ||
        gibFxOwner.active == 0U ||
        gibFxOwner.activeSpriteIndex == GIBFX_NO_SPRITE ||
        gibFxOwner.activeParticles == 0U ||
        gibFxOwner.clearAtMs == 0U) {
        return;
    }

    now = DoomRPG_GetUpTimeMS();
    if ((int32_t)(now - gibFxOwner.clearAtMs) >= 0) return;

    expectedBytes = (size_t)DOOMRPG_LOGICAL_WIDTH *
                    (size_t)DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
    if (Esp32PlatformVideo_framebufferSizeBytes() != expectedBytes) return;
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (framebuffer == NULL) return;

    pixels = drawGibPixels(framebuffer,
                           gibFxOwner.activeSeed,
                           gibFxOwner.activeParticles,now,
                           now-(gibFxOwner.clearAtMs-GIBFX_DISPLAY_MS),
                           gibFxOwner.activeDistance,NULL);
    ++gibFxOwner.activeRepaints;
    gibFxOwner.pixels += pixels;
    if (gibFxOwner.activeRepaints == 1U) {
        printf("[GIBFX] REPAINT sprite=%u particles=%u pixels=%u lease=preserved composition=present gameplayRng=untouched\n",
               (unsigned int)gibFxOwner.activeSpriteIndex,
               (unsigned int)gibFxOwner.activeParticles,
               (unsigned int)pixels);
    }
}

#if defined(ESP_PLATFORM)
_Static_assert(sizeof(EspNativeGameplayGibRepaintCandidate) <= 24U,
               "GIB repaint candidate budget");
#endif

static int gibRepaintAdmitted(void) {
    const EspNativeGameplayMonsterView* view = EspNativeGameplayMonsterState_view();
    return view != NULL && view->sourceArenaFNV1a != 0U &&
        view->sourceArenaFNV1a == gibFxOwner.sourceArenaFNV1a &&
        gibFxOwner.active == 1U && gibFxOwner.clearAtMs != 0U &&
        gibFxOwner.activeSpriteIndex < GIBFX_MAX_SPRITES &&
        gibFxOwner.activeParticles > 0U &&
        gibFxOwner.activeParticles <= GIBFX_MAX_PARTICLES &&
        gibFxOwner.activeDistance > 0U && gibFxOwner.activeDistance <= 4U &&
        originalGibs24Ready == 1U && originalGibs24Unavailable == 0U &&
        (!gibUsesBerserk() || originalGibs24BerserkReady == 1U) &&
        EspNativeResidentGameplay_ownsWorldPresent() &&
        !EspNativeGameplayHub_isActive() &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        !EspNativeGameplayControls_isActive() && !EspAssetPack_isOpen() &&
        Esp32PlatformVideo_framebuffer() != NULL &&
        Esp32PlatformVideo_framebufferSizeBytes() ==
            (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
}

static uint32_t gibRepaintSeal(const EspNativeGameplayGibRepaintCandidate* candidate) {
    return hitPaintHash(candidate, offsetof(EspNativeGameplayGibRepaintCandidate, seal));
}

static int gibRepaintMatches(const EspNativeGameplayGibRepaintCandidate* candidate) {
    return candidate->framebuffer == Esp32PlatformVideo_framebuffer() &&
        candidate->ownerFNV == hitPaintHash(&gibFxOwner, sizeof(gibFxOwner)) &&
        candidate->berserk == (uint32_t)gibUsesBerserk();
}

int EspNativeGameplayGibFx_paintRepaintCandidate(
    uint32_t nowMs, EspNativeGameplayGibRepaintCandidate* candidate) {
    uint32_t ageMs;
    int complete;
    if (candidate == NULL) return 0;
    memset(candidate, 0, sizeof(*candidate));
    if (!gibRepaintAdmitted()) return 0;
    ageMs = nowMs - (gibFxOwner.clearAtMs - GIBFX_DISPLAY_MS);
    if (ageMs >= GIBFX_DISPLAY_MS) return 0;

    candidate->framebuffer = Esp32PlatformVideo_framebuffer();
    candidate->ownerFNV = hitPaintHash(&gibFxOwner, sizeof(gibFxOwner));
    candidate->berserk = (uint32_t)gibUsesBerserk();
    candidate->pixels = drawGibPixels(candidate->framebuffer, gibFxOwner.activeSeed,
        gibFxOwner.activeParticles, nowMs, ageMs, gibFxOwner.activeDistance, &complete);
    if (!complete || !gibRepaintAdmitted() || !gibRepaintMatches(candidate)) {
        memset(candidate, 0, sizeof(*candidate));
        return 0;
    }
    candidate->seal = gibRepaintSeal(candidate);
    return 1;
}

int EspNativeGameplayGibFx_canCommitRepaintCandidate(
    const EspNativeGameplayGibRepaintCandidate* candidate) {
    return candidate != NULL && candidate->framebuffer != NULL &&
        candidate->seal == gibRepaintSeal(candidate) &&
        gibRepaintAdmitted() && gibRepaintMatches(candidate);
}

int EspNativeGameplayGibFx_commitRepaintCandidate(
    EspNativeGameplayGibRepaintCandidate* candidate,
    Esp32PlatformVideoWorldReceipt receipt) {
    if (receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED ||
        !EspNativeGameplayGibFx_canCommitRepaintCandidate(candidate)) return 0;
    ++gibFxOwner.activeRepaints;
    gibFxOwner.pixels += candidate->pixels;
    memset(candidate, 0, sizeof(*candidate));
    return 1;
}

static void decorateActiveHit(void) {
    uint16_t* framebuffer;
    size_t expectedBytes;

    if (hitFxOwner.active == 0U) return;
    expectedBytes = (size_t)DOOMRPG_LOGICAL_WIDTH *
                    (size_t)DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
    if (Esp32PlatformVideo_framebufferSizeBytes() != expectedBytes) return;
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (framebuffer == NULL) return;
    drawHitBurst(framebuffer);
}

static void decorateNewGibs(void) {
    const EspNativeGameplayMonsterView* view = syncOwner();
    uint16_t* framebuffer;
    size_t expectedBytes;
    uint32_t i;

    if (view == NULL) return;

    expectedBytes = (size_t)DOOMRPG_LOGICAL_WIDTH *
                    (size_t)DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t);
    if (Esp32PlatformVideo_framebufferSizeBytes() != expectedBytes) return;
    framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    if (framebuffer == NULL) return;

    for (i = 0U; i < view->count; ++i) {
        const EspNativeGameplayMonsterRecord* monster = &view->records[i];
        uint8_t visual = 0U;

        if (monster->spriteIndex >= GIBFX_MAX_SPRITES) continue;
        if (monster->alive != 0U) {
            setSeen(monster->spriteIndex, 0);
            continue;
        }
        if (!EspMapSpriteTopology_getVisualState(monster->spriteIndex, &visual)) {
            continue;
        }
        if ((visual & GIBFX_VISUAL_HIDDEN) == 0U || seen(monster->spriteIndex)) {
            continue;
        }

        setSeen(monster->spriteIndex, 1);
        drawBurst(framebuffer, monster, view);
    }
}

int EspNativeGameplayGibFx_adoptCheckpointState(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    const EspNativeGameplayMonsterView* view = NULL;
    uint32_t deadSeen = 0U;
    uint32_t aliveEligible = 0U;
    uint32_t i;

    if (runtime == NULL || topology == NULL || !EspMapRuntime_isLoaded() ||
        !EspMapSpriteTopology_isReady() ||
        runtime->arenaFNV1a == 0U ||
        runtime->mapSpriteCount != topology->spriteCount) {
        return 0;
    }

    /*
     * A restored dead monster is historical world state, not a new death
     * transition. Prime the present-only seen mask before the first checkpoint
     * resume present so decorateNewGibs() cannot replay blood for it.
     *
     * A zero-enemy map owns no MonsterState allocation by design. Reset the
     * present-only owner and accept that empty world directly.
     *
     * Alive monsters are explicitly left eligible: normal presentation keeps
     * clearing their seen bit, so a future live->dead transition still produces
     * the proven bounded burst.
     */
    gibFxOwner.active = 0U;
    gibFxOwner.activeSpriteIndex = GIBFX_NO_SPRITE;
    gibFxOwner.activeParticles = 0U;
    gibFxOwner.activeSeed = 0U;
    gibFxOwner.activeRepaints = 0U;
    gibFxOwner.clearAtMs = 0U;
    memset(gibFxOwner.seenHidden, 0, sizeof(gibFxOwner.seenHidden));

    if (topology->enemyCount == 0U) {
        printf("[GIBFX] CHECKPOINT-ADOPT arena=%08x monsters=0 deadSeen=0 aliveEligible=0 replay=no mutation=presentation-owner-only rng=untouched empty=yes\n",
               (unsigned int)runtime->arenaFNV1a);
        return 1;
    }

    view = syncOwner();
    if (view == NULL || view->records == NULL ||
        view->count != topology->enemyCount) {
        return 0;
    }

    for (i = 0U; i < view->count; ++i) {
        const EspNativeGameplayMonsterRecord* monster = &view->records[i];
        if (monster->spriteIndex >= GIBFX_MAX_SPRITES) return 0;
        if (monster->alive == 0U) {
            setSeen(monster->spriteIndex, 1);
            ++deadSeen;
        }
        else {
            setSeen(monster->spriteIndex, 0);
            ++aliveEligible;
        }
    }

    printf("[GIBFX] CHECKPOINT-ADOPT arena=%08x monsters=%u deadSeen=%u aliveEligible=%u replay=no mutation=presentation-owner-only rng=untouched\n",
           (unsigned int)view->sourceArenaFNV1a,
           (unsigned int)view->count,
           (unsigned int)deadSeen,
           (unsigned int)aliveEligible);
    return 1;
}

static void resetFx(void) {
    memset(&gibFxOwner, 0, sizeof(gibFxOwner));
    gibFxOwner.activeSpriteIndex = GIBFX_NO_SPRITE;
    memset(&originalGibs24, 0, sizeof(originalGibs24));
    memset(&originalGibs24Berserk, 0, sizeof(originalGibs24Berserk));
    originalGibs24Ready = 0U;
    originalGibs24BerserkReady = 0U;
    originalGibs24Unavailable = 0U;
    originalGibs24Report = 0U;
    memset(&hitFxOwner, 0, sizeof(hitFxOwner));
    hitFxOwner.spriteIndex = GIBFX_NO_SPRITE;
}

/* Modal HUB/weapon grid owns the 160x120 framebuffer. All time-driven
 * world redraws must leave its pixels untouched, including pain-face expiry.
 * Keep expired leases pending until the HUB closes; do not acknowledge them
 * while a world redraw cannot safely be presented. */
static void serviceHitExpiry(struct DoomRPG_s* doomRpg) {
    DoomRPG_t* runtime = (DoomRPG_t*)doomRpg;
    const EspPlayerViewState* playerView;
    EspNativeGameplayFrameStats frame;
    uint32_t now;
    uint16_t spriteIndex;

    if (hitFxOwner.active == 0U || hitFxOwner.clearAtMs == 0U) return;
    now = DoomRPG_GetUpTimeMS();
    if ((int32_t)(now - hitFxOwner.clearAtMs) < 0) return;

    /* Keep exact short framebuffer owners and dialog PAK leases authoritative.
     * Action feedback is serviced earlier in the same session chain, so a fresh
     * redraw here can repaint an unexpired top-bar lease without truncating it. */
    if (EspNativeGameplayHub_isActive() ||
        EspNativeGameplayControls_isActive() || EspAssetPack_isOpen() ||
        EspNativeGameplayEventChain_isWaiting()) return;

    playerView = EspPlayerView_view();
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL || playerView == NULL ||
        playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle) {
        return;
    }

    spriteIndex = hitFxOwner.spriteIndex;
    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,
                                           (uint8_t)playerView->viewAngle,
                                           &frame)) {
        printf("[HITFX] EXPIRE-REDRAW-FAILED sprite=%u recovery=next-service gameplayRng=untouched\n",
               (unsigned int)spriteIndex);
        return;
    }

    hitFxOwner.active = 0U;
    hitFxOwner.clearAtMs = 0U;
    hitFxOwner.spriteIndex = GIBFX_NO_SPRITE;
    printf("[HITFX] EXPIRE sprite=%u leaseMs=%u paints=%u pixels=%u frame=%08x presented=%u restored=world-redraw gameplayRng=untouched\n",
           (unsigned int)spriteIndex,
           (unsigned int)HITFX_DISPLAY_MS,
           (unsigned int)hitFxOwner.paints,
           (unsigned int)hitFxOwner.pixels,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

static void servicePlayerPainShake(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* runtime = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* view;
    EspNativeGameplayFrameStats frame;
    const uint32_t nowMs = DoomRPG_GetUpTimeMS();
    if (!EspNativePlayerPainVisual_shakeRefreshDue(nowMs) ||
        EspNativeGameplayHub_isActive() ||
        !EspNativeResidentGameplay_ownsWorldPresent() ||
        EspNativeGameplayControls_isActive() || EspAssetPack_isOpen() ||
        EspNativeGameplayEventChain_isWaiting() ||
        EspNativeResidentGameplay_isAutomapActive()) return;
    view = EspPlayerView_view();
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL ||
        view == NULL || view->active != 1U ||
        view->viewX != view->destX || view->viewY != view->destY ||
        view->viewAngle != view->destAngle) return;
    /* A maximum of one full world redraw per 75ms bucket. Reusing the
     * existing world composition avoids a shake framebuffer/copy and
     * ensures a skipped frame never blocks input or burns gameplay RNG. */
    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(
            EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, &frame)) {
        printf("[PLAYERPAINSHAKE] RETRY cause=redraw-failed\n");
    }
}

static void servicePlayerPainExpiry(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* runtime = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* playerView;
    EspNativeGameplayFrameStats frame;
    const uint32_t nowMs = DoomRPG_GetUpTimeMS();

    if (!EspNativePlayerPainVisual_expiryDue(nowMs)) return;
    if (EspNativeGameplayHub_isActive() ||
        EspNativeGameplayControls_isActive() || EspAssetPack_isOpen() ||
        EspNativeGameplayEventChain_isWaiting() ||
        EspNativeResidentGameplay_isAutomapActive()) return;
    playerView = EspPlayerView_view();
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL || playerView == NULL ||
        playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle) return;
    /* Exactly one ordinary world redraw removes the original l.bmp pain face
     * and the weapon palette tint. No second framebuffer or input cooldown. */
    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(
            EspNativeRootOwners_live()->render, (uint8_t)playerView->viewAngle, &frame)) {
        printf("[PLAYERPAINFX] EXPIRE-REDRAW-FAILED recovery=next-service\n");
        return;
    }
    (void)EspNativePlayerPainVisual_ackExpiry(nowMs);
    printf("[PLAYERPAINFX] EXPIRE face=health-tier weapon=normal frame=%08x gameplayRng=untouched\n",
           (unsigned int)frame.frameAfterFNV);
}

/* Two source atlas poses over a short 350ms corpse-gib lease:
 * initial painted pose, then one present >=175ms later. Never an eager
 * game-FPS loop or catch-up burst. A busy PAK/dialog/touch lease skips
 * that visual tick rather than delaying player input. */
static void serviceGibAnimation(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* runtime=(DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* view;
    EspNativeGameplayFrameStats frame;
    const uint32_t nowMs=DoomRPG_GetUpTimeMS();
    uint32_t ageMs;
    if (gibFxOwner.active==0U ||
        gibFxOwner.activeFrameTick!=0U ||
        gibFxOwner.clearAtMs==0U ||
        EspNativeGameplayHub_isActive() ||
        !EspNativeResidentGameplay_ownsWorldPresent() ||
        EspNativeResidentGameplay_isAutomapActive() ||
        EspNativeGameplayControls_isActive() ||
        EspNativeGameplayEventChain_isWaiting() ||
        EspAssetPack_isOpen()) return;
    ageMs=nowMs-(gibFxOwner.clearAtMs-GIBFX_DISPLAY_MS);
    if (ageMs < ESP_NATIVE_GIB_FRAME_MS || ageMs >= GIBFX_DISPLAY_MS)
        return;
    view=EspPlayerView_view();
    if (runtime==NULL || EspNativeRootOwners_live()->render==NULL || view==NULL ||
        view->active!=1U || view->viewX!=view->destX ||
        view->viewY!=view->destY ||
        view->viewAngle!=view->destAngle) return;
    memset(&frame,0,sizeof frame);
    if (!EspNativeGameplayFrame_renderTurn(
            EspNativeRootOwners_live()->render,(uint8_t)view->viewAngle,&frame)) {
        printf("[GIBFX] ANIM-RETRY sprite=%u frame=first->second cause=redraw-failed\n",
               (unsigned int)gibFxOwner.activeSpriteIndex);
        return;
    }
    gibFxOwner.activeFrameTick=1U;
    printf("[GIBFX] ANIM-TICK sprite=%u ageMs=%u frame=%08x presented=%u atlas=source-175ms step=1/1 gameplayRng=untouched\n",
           (unsigned int)gibFxOwner.activeSpriteIndex,
           (unsigned int)ageMs,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

static void serviceExpiry(struct DoomRPG_s* doomRpg) {
    DoomRPG_t* runtime = (DoomRPG_t*)doomRpg;
    const EspPlayerViewState* playerView;
    EspNativeGameplayFrameStats frame;
    uint32_t now;
    uint16_t spriteIndex;

    if (syncOwner() == NULL || gibFxOwner.active == 0U) return;
    now = DoomRPG_GetUpTimeMS();
    if ((int32_t)(now - gibFxOwner.clearAtMs) < 0) return;

    /* Touch feedback owns an exact framebuffer snapshot for its short lease.
     * Clearing underneath it would be restored by the touch layer afterwards,
     * resurrecting the gib pixels. Retry on the next gameplay service instead. */
    if (EspNativeGameplayHub_isActive() ||
        EspNativeGameplayControls_isActive() ||
        EspNativeGameplayEventChain_isWaiting()) return;

    playerView = EspPlayerView_view();
    if (runtime == NULL || EspNativeRootOwners_live()->render == NULL || playerView == NULL ||
        playerView->active != 1U ||
        playerView->viewX != playerView->destX ||
        playerView->viewY != playerView->destY ||
        playerView->viewAngle != playerView->destAngle) {
        return;
    }

    spriteIndex = gibFxOwner.activeSpriteIndex;
    memset(&frame, 0, sizeof(frame));
    if (!EspNativeGameplayFrame_renderTurn(EspNativeRootOwners_live()->render,
                                           (uint8_t)playerView->viewAngle,
                                           &frame)) {
        printf("[GIBFX] EXPIRE-REDRAW-FAILED sprite=%u recovery=next-service gameplayRng=untouched\n",
               (unsigned int)spriteIndex);
        return;
    }

    gibFxOwner.active = 0U;
    gibFxOwner.activeSpriteIndex = GIBFX_NO_SPRITE;
    gibFxOwner.clearAtMs = 0U;
    printf("[GIBFX] EXPIRE sprite=%u leaseMs=%u repaints=%u frame=%08x presented=%u restored=world-redraw gameplayRng=untouched\n",
           (unsigned int)spriteIndex,
           (unsigned int)GIBFX_DISPLAY_MS,
           (unsigned int)gibFxOwner.activeRepaints,
           (unsigned int)frame.frameAfterFNV,
           (unsigned int)frame.finalPresented);
}

/* esp_native_gameplay_present_gate.c calls this public leaf. The historical
 * action-feedback presenter is now presentBase(), allowing this generic effect
 * layer to decorate only the shared framebuffer before the already-proven
 * feedback + physical-present chain. */
/* Presentation-only component of the EXISTING damage compositor.
 * Called once at the FIRST red-flash paint via the owner callback, then
 * naturally on 75ms shake redraws. Never creates its own timer/present. */
static void decoratePlayerImpact(void) {
    uint32_t impactProbe = 0U;
    uint16_t impactLogical = 0U;
    uint8_t impactFrame = 0U;
    /* Original Combat_updateProjectile() -> Game_gsprite_allocAnim()
     * paints source logical 180..190 impact at the player's camera.
     * Unlike the existing native HUD pain face, this is the missing
     * CENTER-VIEW hit animation, not an invented procedural claw.
     * A single bounded PAK bitshape decode feeds the existing 160x120
     * framebuffer; every 150ms pose naturally follows the existing 75ms
     * shake redraw requests, with no new global FPS loop. Failed source
     * preflight fails only the optional visual, never the combat commit. */
    if (EspNativeResidentGameplay_ownsWorldPresent() &&
        !EspNativeGameplayHub_isActive() &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        !EspNativeGameplayControls_isActive() &&
        !EspAssetPack_isOpen() &&
        Esp32PlatformVideo_framebufferSizeBytes() ==
            DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                sizeof(uint16_t) &&
        EspNativePlayerPainVisual_impactInfo(
            DoomRPG_GetUpTimeMS(),&impactProbe,
            &impactLogical,&impactFrame) &&
        impactProbe != impactUnavailableProbe) {
        const int pixels=EspNativeSpriteRenderer_paintPlayerImpact(
            (uint16_t*)Esp32PlatformVideo_framebuffer(),
            DOOMRPG_LOGICAL_WIDTH,DOOMRPG_LOGICAL_HEIGHT,
            impactLogical,impactFrame);
        if (impactLoggedProbe != impactProbe ||
            impactLoggedFrame != impactFrame) {
            impactLoggedProbe=impactProbe;
            impactLoggedFrame=impactFrame;
            printf("[PLAYERIMPACT] %s probe=%u sprite=%u frame=%u/2 pixels=%d renderMode=%u source=original-PAK-Game_gsprite_allocAnim cadence=150ms lifetime=shared-pain-500ms gameplayRng=untouched\n",
                   pixels>=0?"PAINT":"SKIP",
                   (unsigned int)impactProbe,
                   (unsigned int)impactLogical,
                   (unsigned int)impactFrame,
                   pixels,
                   (unsigned int)EspNativePlayerPainVisual_impactRenderMode(
                       impactLogical));
        }
        if (pixels < 0) impactUnavailableProbe=impactProbe;
    }
}

/* The HUB (including the weapon grid) presents the already-owned modal
 * framebuffer. It must never go through world hit/gib/player-impact/dog
 * decorators OR through the action feedback base presenter. Otherwise an
 * active impact lease paints onto the freshly drawn grid *during* present.
 * Keep all visual leases untouched; the world presenter resumes at HUB close.
 * This uses the existing physical present, no additional pixels or heap. */
extern int Esp32PlatformVideo_presentBase(void);

int EspNativeGameplayActionEngine_present(void) {
    uint32_t seed = 0U;
    uint32_t age = 0U;
    if (EspNativeGameplayHub_isActive()) {
        return Esp32PlatformVideo_presentBase();
    }
    decorateActiveHit();
    decorateActiveGib();
    decorateNewGibs();
    decoratePlayerImpact();
    /* This layer belongs ONLY to true familiar absorption. A plain dog
     * enemy hit cannot select it. Fail closed if the shared framebuffer is
     * missing or a modal/transition compositor owns the physical present.
     * The lease must have been staged by a transaction that can roll back. */
    if (EspNativeResidentGameplay_ownsWorldPresent() &&
        !EspNativeGameplayHub_isActive() &&
        !EspNativeResidentGameplay_isAutomapActive() &&
        !EspNativeGameplayControls_isActive() &&
        !EspAssetPack_isOpen() &&
        EspNativePlayerPainVisual_dogInfo(
            DoomRPG_GetUpTimeMS(), &seed, &age) &&
        Esp32PlatformVideo_framebufferSizeBytes() ==
            DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                sizeof(uint16_t)) {
        const EspNativeGameplayPlayerState* player =
            EspNativeGameplayPlayerState_view();
        const uint8_t berserker = player != NULL && player->active == 1U &&
                                  player->berserkerTics != 0U;
        (void)EspNativeDogBlood_paint(
            (uint16_t*)Esp32PlatformVideo_framebuffer(),
            DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT, seed, age,
            berserker);
    }
    return EspNativeGameplayActionEngine_presentBase();
}

/* Public gameplay-session wrapper and explicit permanent composition point.
 * Run player resources/action/monster combat/turn first, then arm the bounded
 * primary monster attack pose before the existing retaliation consumes the same
 * proven turn probe. Movement probing and presentation-only gib expiry remain
 * downstream. The movement adapter borrows an exact reserved post-refill RNG
 * table when a movement turn lands on nextRand==127, then restores the live
 * Random_t byte-for-byte; the already-proven byte RNG guard owns the future
 * exact live replay. */
void EspNativeGameplaySessionCoordinator_service(struct DoomRPG_s* doomRpg) {
    /* Permanent player impact layer shares the ONE existing DAMAGE red
     * border/arrow physical-present owner. No independent animation loop. */
    EspNativeGameplayActionEngine_setImpactPainter(decoratePlayerImpact);
    EspNativeGameplayPlayerResources_sessionService(doomRpg);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    /* The prime-only regression does not run the real turn coordinator. */
    if (!EspNativeGameplaySession_isActive()) return;
#endif
    EspNativeGameplayMonsterTurn_afterPlayerResourcesService(doomRpg);
    EspNativeGameplayMonsterAttackVisual_service(doomRpg);
    /* The first 85ms damage-cue pulse must not begin before synchronous
     * ordered member processing (784ms on the sprite-157 CYD witness).
     * Queue damage intent at COMMIT, release display after the world tail. */
    EspNativeGameplayActionEngine_beginMonsterVisualWork();
    EspNativeGameplayMonsterRetaliation_service(doomRpg);
    EspNativeGameplayMonsterMovementProbe_service(doomRpg);
    serviceHitExpiry(doomRpg);
    servicePlayerPainShake(doomRpg);
    servicePlayerPainExpiry(doomRpg);
    serviceGibAnimation(doomRpg);
    serviceExpiry(doomRpg);
    /* A showStats=0 CHANGEMAP is staged by resident gameplay and consumed only
     * after that source-map service has returned from its SELECT transaction. */
    EspNativeGameplayTransitionHandoff_service();
    EspNativeGameplayActionEngine_endMonsterVisualWork();
}

void EspNativeGameplaySessionCoordinator_reset(void) {
    EspNativeGameplayActionEngine_setImpactPainter(NULL);
    EspNativeGameplayMonsterTurn_reset();
    EspNativeGameplayPlayerResources_sessionReset();
    EspNativeGameplayMonsterAttackVisual_reset();
    EspNativeGameplayMonsterRetaliation_reset();
    EspNativePlayerPainVisual_reset();
    EspNativeGameplayMonsterMovementProbe_reset();
    resetFx();
    impactLoggedProbe=0U;
    impactLoggedFrame=0xffU;
    impactUnavailableProbe=0U;
}

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
int EspNativeGameplayGibFx_moveFrameQuiet(void) {
    return !gibFxOwner.active && !hitFxOwner.active;
}
#endif

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_native_gameplay_present_gate.h"
#include "esp_native_gameplay_action_paint_candidate.h"
#include "esp_native_gameplay_pickup_miniature.h"

/* Do not query projected visibility here: it can settle combat state.
 * An unseen dead record (or a resurrected seen record) belongs to the
 * ordinary discovery path, which will update the seen mask. */
static int existingFxOnly(uint32_t nowMs, int* hit, int* gib) {
    const EspNativeGameplayMonsterView* view = EspNativeGameplayMonsterState_view();
    if (!view || !view->records || !view->count ||
        view->count > ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT ||
        !view->sourceArenaFNV1a ||
        gibFxOwner.sourceArenaFNV1a != view->sourceArenaFNV1a) return 0;
    for (uint32_t i = 0; i < view->count; ++i) {
        const EspNativeGameplayMonsterRecord* record = &view->records[i];
        if (record->spriteIndex >= GIBFX_MAX_SPRITES ||
            (seen(record->spriteIndex) != (record->alive == 0U))) return 0;
    }
    *hit = hitFxOwner.active != 0U;
    *gib = gibFxOwner.active != 0U &&
        (int32_t)(nowMs - gibFxOwner.clearAtMs) < 0;
    return (!*hit || hitPaintView() != NULL) &&
           (!*gib || gibRepaintAdmitted());
}

int EspNativeGameplayGibFx_presentFreshWorldCandidate(uint32_t nowMs) {
    EspNativeGameplayActionPaintCandidate action;
    EspNativeGameplayHitPaintCandidate hit;
    EspNativeGameplayGibRepaintCandidate gib;
    EspPickupMiniFreshCandidate pickup;
    Esp32PlatformVideoWorldReceipt receipt;
    int useHit, useGib;
    if (!EspNativeGameplayPresentGate_canPresentUnsuppressed() ||
        !Esp32PlatformVideo_canPresentWorldCandidateBase() ||
        !EspNativeResidentGameplay_pickupWorldPresent() ||
        EspNativeGameplayHub_isActive() ||
        EspNativeResidentGameplay_isAutomapActive() ||
        EspNativeGameplayControls_isActive() ||
        EspNativeGameplayEventChain_isWaiting() ||
        EspNativePlayerPainVisual_isActive(nowMs) ||
        !EspPickupMini_moveFrameQuiet() ||
        !existingFxOnly(nowMs, &useHit, &useGib) ||
        !EspNativeGameplayActionEngine_preparePaintCandidate(&action))
        return 0;

    /* Serialized: no live effect/count/timer publication before the
     * complete transfer. Fresh raster recovery is the caller's responsibility. */
    if ((useHit && !EspNativeGameplayHitFeedback_paintCandidate(nowMs, &hit)) ||
        (useGib && !EspNativeGameplayGibFx_paintRepaintCandidate(nowMs, &gib)) ||
        !EspNativeGameplayActionEngine_paintCandidate(&action) ||
        !EspPickupMini_prepareFreshCandidate(nowMs, NULL, NULL, &pickup) ||
        (useHit && !EspNativeGameplayHitFeedback_canCommitPaintCandidate(&hit)) ||
        (useGib && !EspNativeGameplayGibFx_canCommitRepaintCandidate(&gib)) ||
        !EspNativeGameplayActionEngine_canCommitPaintCandidate(&action) ||
        !EspPickupMini_canCommitFreshCandidate(&pickup)) goto failed;

    receipt = Esp32PlatformVideo_presentWorldCandidateBase();
    if (receipt != ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED) goto failed;
    const uint32_t presentedAtMs = DoomRPG_GetUpTimeMS();
    /* Revalidate all owners together before the first local publication. */
    if ((useHit && !EspNativeGameplayHitFeedback_canCommitPaintCandidate(&hit)) ||
        (useGib && !EspNativeGameplayGibFx_canCommitRepaintCandidate(&gib)) ||
        !EspNativeGameplayActionEngine_canCommitPaintCandidate(&action) ||
        !EspPickupMini_canCommitFreshCandidate(&pickup)) goto failed;
    if ((useHit && !EspNativeGameplayHitFeedback_commitPaintCandidate(&hit, receipt)) ||
        (useGib && !EspNativeGameplayGibFx_commitRepaintCandidate(&gib, receipt)) ||
        !EspNativeGameplayActionEngine_commitPaintCandidate(&action, receipt, presentedAtMs) ||
        !EspPickupMini_commitFreshCandidate(&pickup, receipt, presentedAtMs)) goto failed;
    printf("[WORLDPRESENT] COMMIT hit=%d gib=%d receipt=full-transfer\n", useHit, useGib);
    return 1;

failed:
    printf("[WORLDPRESENT] FAILED recovery=fresh-raster\n");
    return -1;
}
#endif
