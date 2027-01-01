#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_PLAYER_RESOURCES_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_PLAYER_RESOURCES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct DoomRPG_s;
struct EspPlayerViewState_s;
/* Pure lease authentication; NULL after requires canonical empty lease and
 * exact live before, otherwise requires exact pending pair and live after. */
int EspNativeGameplayPlayerResources_moveLeaseMatches(
    uint32_t arena, const struct EspPlayerViewState_s* before,
    const struct EspPlayerViewState_s* after);

#define ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES 128U

typedef struct EspNativeGameplayPlayerResourcesView_s {
    uint32_t sourceArenaFNV1a;
    uint32_t consumedCount;
    uint32_t playerFNV1a;
    uint32_t spriteCount;
    uint32_t consumedBytes;
    uint8_t targetMapId;
    uint8_t pendingMove;
    uint8_t active;
    uint8_t fatal;
} EspNativeGameplayPlayerResourcesView;

/*
 * Pointer-free checkpoint payload for the map-local consumed resource overlay.
 * The fixed 128-byte payload bounds this save section to maps with at most
 * 1024 immutable BSP sprites. Runtime/map identity and the exact used byte
 * count are carried explicitly; callers must never persist ResourceOwner or
 * its heap pointer.
 */
typedef struct EspNativeGameplayPlayerResourcesSnapshot_s {
    uint32_t sourceArenaFNV1a;
    uint32_t spriteCount;
    uint32_t consumedCount;
    uint16_t consumedBytes;
    uint8_t targetMapId;
    uint8_t reserved0;
    uint8_t consumedBits[ESP_NATIVE_GAMEPLAY_PLAYER_RESOURCES_SNAPSHOT_MAX_BYTES];
} EspNativeGameplayPlayerResourcesSnapshot;

void EspNativeGameplayPlayerResources_reset(void);
int EspNativeGameplayPlayerResources_isConsumed(uint32_t spriteIndex);
/* Read-only BSP-origin pickup count (including converted crates). */
int EspNativeGameplayPlayerResources_pickupCount(uint8_t mapId, uint32_t* out);
int EspNativeGameplayPlayerResources_probeMissionStats(void);
const EspNativeGameplayPlayerResourcesView*
EspNativeGameplayPlayerResources_view(void);
/* Pure consumed-bit residency; does not initialize or refresh PlayerState. */
int EspNativeGameplayPlayerResources_isResidentForCurrentMap(void);

/*
 * Export/import only the persistent semantic consumed overlay. Snapshot may
 * initialize the normal small ResourceOwner through ensureOwner() when it has
 * not been materialized yet; the allocation is bounded by mapSpriteCount/8 and
 * never becomes part of the persisted record. Restore validates current
 * immutable runtime identity and initializes the same normal ResourceOwner
 * before copying the bounded bytes. No PlayerState, topology, renderer or
 * legacy object is mutated by these APIs.
 */
int EspNativeGameplayPlayerResources_snapshot(
    EspNativeGameplayPlayerResourcesSnapshot* outSnapshot);
int EspNativeGameplayPlayerResources_restore(
    const EspNativeGameplayPlayerResourcesSnapshot* snapshot);

/* Read-only frame admission, not checkpoint export or lease consumption.
 * A pending MOVE is drawable only by a caller holding its exact before/after
 * views and unchanged consumed overlay. No allocation or owner mutation. */
int EspNativeGameplayPlayerResources_moveFrameQuiet(void);
int EspNativeGameplayPlayerResources_matchesPendingMove(
    const struct EspPlayerViewState_s* before,
    const struct EspPlayerViewState_s* after,
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint);

/* Borrowed immutable proof for synchronous HD projection; never stored. */
typedef struct EspNativeGameplayResourceMoveLease_s {
    const struct EspPlayerViewState_s* before;
    const struct EspPlayerViewState_s* after;
    const EspNativeGameplayPlayerResourcesSnapshot* checkpoint;
} EspNativeGameplayResourceMoveLease;

/*
 * Native resource/action/session leaves. The explicit session coordinator
 * calls these exactly once; no GNU __wrap macro aliases remain.
 */
/* Cosmetic single-slot redraw, never part of checkpoint or gameplay state. */
void EspNativeGameplayPlayerResources_noteWorldPresented(void);
int EspNativeGameplayPlayerResources_redrawDue(uint32_t nowMs);
int EspNativeGameplayPlayerResources_flushIdle(struct DoomRPG_s* doomRpg,
                                               uint32_t nowMs);

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
int EspNativeGameplayPlayerResources_borrowHDMove(
    EspNativeGameplayResourceMoveLease* lease,
    EspNativeGameplayPlayerResourcesSnapshot* checkpoint);
#endif
void EspNativeGameplayPlayerResources_sessionReset(void);
void EspNativeGameplayPlayerResources_sessionService(struct DoomRPG_s* doomRpg);

#ifdef __cplusplus
}
#endif

#endif
