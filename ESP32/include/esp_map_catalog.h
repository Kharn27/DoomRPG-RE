#ifndef DOOMRPG_ESP32_MAP_CATALOG_H
#define DOOMRPG_ESP32_MAP_CATALOG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_MAP_CATALOG_FIRST_ID 1U
#define ESP_MAP_CATALOG_LAST_ID 13U
#define ESP_MAP_CATALOG_COUNT 13U

#define ESP_MAP_ID_INTRO 1U
#define ESP_MAP_ID_SECTOR_1 2U /* /level01.bsp, BSP loadMapId=3 */
#define ESP_MAP_ID_SECTOR_2 3U /* /level02.bsp */
#define ESP_MAP_ID_SECTOR_3 4U /* /level03.bsp */
#define ESP_MAP_ID_SECTOR_4 5U /* /level04.bsp */
#define ESP_MAP_ID_SECTOR_5 6U /* /level05.bsp */
#define ESP_MAP_ID_SECTOR_6 7U /* /level06.bsp */
#define ESP_MAP_ID_SECTOR_7 8U /* /level07.bsp */
#define ESP_MAP_ID_JUNCTION 9U
#define ESP_MAP_ID_JUNCTION_DESTROYED 10U
#define ESP_MAP_ID_REACTOR 12U
#define ESP_MAP_ID_END_GAME 13U

/* P63: all seven original numbered sectors admitted for experimental
 * static preview; non-sector catalog maps remain excluded here. */
static inline int EspMapCatalog_isRes60Sector(uint8_t mapId) {
    return mapId>=ESP_MAP_ID_SECTOR_1 && mapId<=ESP_MAP_ID_SECTOR_7;
}

/* P64: additional explicitly admitted static preview maps. Keep the
 * numbered-sector predicate semantic and leave Items/Endgame excluded. */
static inline int EspMapCatalog_isRes60SweepMap(uint8_t mapId) {
    return EspMapCatalog_isRes60Sector(mapId) ||
           mapId==ESP_MAP_ID_JUNCTION_DESTROYED || mapId==ESP_MAP_ID_REACTOR;
}

/*
 * Permanent native map identity catalog.
 *
 * IDs deliberately mirror the recovered Doom RPG map IDs, while resource
 * names are the original BSP names stored inside DoomRPG-ESP32.pak. The table
 * itself is immutable program data; callers receive no heap-owned strings.
 */
int EspMapCatalog_isValidId(uint8_t mapId);
const char* EspMapCatalog_nameForId(uint8_t mapId);
int EspMapCatalog_idForName(const char* resourceName, uint8_t* outMapId);

#ifdef __cplusplus
}
#endif

#endif
