#ifndef DOOMRPG_ESP32_NATIVE_GAMEPLAY_SESSION_H
#define DOOMRPG_ESP32_NATIVE_GAMEPLAY_SESSION_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct DoomRPG_s;

/*
 * Map-independent initial player/HUD values supplied by the caller. Map id,
 * gameplay load id, load type and direction are never configured here: they
 * come from the current permanent EspPlayerView owner.
 */
typedef struct EspNativeGameplaySessionConfig_s {
    uint8_t health;
    uint8_t maxHealth;
    uint8_t armor;
    uint8_t maxArmor;
    uint8_t ammo;
    uint8_t weapon;
    uint8_t ammoType;
    uint8_t weaponsPresent;
} EspNativeGameplaySessionConfig;

/* The raw session leaf remains owned by esp_native_gameplay_session.c.
 * All runtime callers must use the composed native coordinator below: it
 * preserves player resources, monster turns, presentation and exact teardown
 * order before/after the original leaf. */
void EspNativeGameplaySessionCoordinator_reset(void);
void EspNativeGameplaySessionCoordinator_service(struct DoomRPG_s* doomRpg);
void EspNativeGameplaySession_reset(void);
int EspNativeGameplaySession_configure(
    const EspNativeGameplaySessionConfig* config);
/*
 * Resume a rebuilt checkpoint world. Mutable world overlays have already been
 * restored by the caller, so this skips only the historical fresh-map
 * first-frame witness; catalog/HUD/cache/gameplay ownership is reprised.
 */
int EspNativeGameplaySession_configureResume(
    const EspNativeGameplaySessionConfig* config);
/* True only when the session is configured and its authoritative PlayerView is
 * settled. This keeps the composed gameplay wrapper chain out of menus/intro. */
int EspNativeGameplaySession_canService(void);
void EspNativeGameplaySession_service(struct DoomRPG_s* doomRpg);
int EspNativeGameplaySession_isActive(void);
int EspNativeGameplaySession_hasFailed(void);
/* RES60-P85: compose-only stage of the real session coordinator. The
 * dedicated HD profile stops before Classic world/controls activation.
 * Both predicates are false in every Classic and rootless profile. */
int EspNativeGameplaySession_isHDPriming(void);
int EspNativeGameplaySession_isHDPrimed(void);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
struct EspBspInventory_s;
int EspNativeGameplaySession_beginHDGameplay(void);
const struct EspBspInventory_s* EspNativeGameplaySession_hdGameplayInventory(void);
#endif

/* The existing MonsterState action leaf calls this after its existing ensure
 * (or validated empty topology), before the raw action engine. Session
 * provenance is explicit; subsequent calls only authenticate the lifetime.
 * Failure closes session admission, never lazily replaces history. */
int EspNativeGameplaySession_admitMonsterHistory(void);
void EspNativeGameplaySession_failMonsterHistory(void);

#ifdef __cplusplus
}
#endif

#endif
