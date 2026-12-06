#ifndef ESP_MONSTER_REVEAL_CLOCK_H
#define ESP_MONSTER_REVEAL_CLOCK_H
/* #503: monotone timestamps only at existing event log boundaries.
 * Host oracles have no device clock; no host link dependency. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include <esp_timer.h>
static inline unsigned long long EspMonsterReveal_logUs(void) { return (unsigned long long)esp_timer_get_time(); }
#else
static inline unsigned long long EspMonsterReveal_logUs(void) { return 0ULL; }
#endif
#endif
