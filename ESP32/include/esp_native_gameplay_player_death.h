#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_PLAYER_DEATH_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_PLAYER_DEATH_H

#include <stdint.h>
#include "esp_recovery_checkpoint.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoomRPG_s;

typedef enum EspNativeGameplayPlayerDeathPhase_e {
    ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_IDLE = 0,
    ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_FALL = 1,
    ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_FADE = 2,
    ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY = 3
} EspNativeGameplayPlayerDeathPhase;

void EspNativeGameplayPlayerDeath_reset(void);
void EspNativeGameplayPlayerDeath_resetCampaign(void);
uint32_t EspNativeGameplayPlayerDeath_count(void);
int EspNativeGameplayPlayerDeath_snapshotRecovery(uint8_t mapId, EspRecoveryCheckpoint* out);
int EspNativeGameplayPlayerDeath_restoreRecovery(uint8_t mapId, const EspRecoveryCheckpoint* in);
/* Record the session identity when WORLD becomes active. Only fresh entry is
 * provenance for a fresh-world recovery; a resumed manual save is not. */
int EspNativeGameplayPlayerDeath_captureEntry(int resumed);
/* Restore tappable death menu only after failed non-destructive route preflight. */
void EspNativeGameplayPlayerDeath_cancelQueuedRoute(void);
int EspNativeGameplayPlayerDeath_isActive(void);
int EspNativeGameplayPlayerDeath_isMenuReady(void);

/* Logical death-menu card hitboxes; only queues existing action semantics. */
int EspNativeGameplayPlayerDeath_handleTap(int logicalX, int logicalY);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
int EspNativeGameplayPlayerDeath_handlePhysicalTap(int x,int y);
#endif

int EspNativeGameplayPlayerDeath_arm(struct DoomRPG_s* doomRpg,
                                     uint32_t sequence,
                                     uint16_t tileIndex);
/* A barrel may need to consume the legacy death RNG byte between its
 * explosion word and the adjacent monster's consequence rolls, while keeping
 * death activation transactional until all blast-side effects commit. The
 * caller owns/rolls back the preconsumed byte; this variant never draws RNG. */
int EspNativeGameplayPlayerDeath_armWithReservedRand(
    struct DoomRPG_s* doomRpg, uint32_t sequence,
    uint16_t tileIndex, uint8_t reservedDeathRand);
int EspNativeGameplayPlayerDeath_service(struct DoomRPG_s* doomRpg);

#ifdef __cplusplus
}
#endif

#endif
