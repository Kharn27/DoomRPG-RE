#ifndef DOOMRPG_ESP32_RES60_INVENTORY_CACHE_H
#define DOOMRPG_ESP32_RES60_INVENTORY_CACHE_H

#include "platform_video_config.h"
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
#include <stdint.h>
#include "esp_bsp_reader.h"
#include "esp_map_catalog.h"
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* P65: compact map identity, shared by inventory and lease. All thirteen
 * original catalog names admitted; unknown names remain unsupported. */
static inline uint8_t EspRes60InventoryCache_mapKey(const char* name) {
    if(name==NULL)return 0U;
    if(strcmp(name,"/intro.bsp")==0)return ESP_MAP_ID_INTRO;
    if(strcmp(name,"/junction.bsp")==0)return ESP_MAP_ID_JUNCTION;
    if(strcmp(name,"/junction_destroyed.bsp")==0)return ESP_MAP_ID_JUNCTION_DESTROYED;
    if(strcmp(name,"/reactor.bsp")==0)return ESP_MAP_ID_REACTOR;
    if(strcmp(name,"/items.bsp")==0)return ESP_MAP_ID_ITEMS;
    if(strcmp(name,"/endgame.bsp")==0)return ESP_MAP_ID_END_GAME;
    if(strcmp(name,"/level01.bsp")==0)return ESP_MAP_ID_SECTOR_1;
    if(strcmp(name,"/level02.bsp")==0)return ESP_MAP_ID_SECTOR_2;
    if(strcmp(name,"/level03.bsp")==0)return ESP_MAP_ID_SECTOR_3;
    if(strcmp(name,"/level04.bsp")==0)return ESP_MAP_ID_SECTOR_4;
    if(strcmp(name,"/level05.bsp")==0)return ESP_MAP_ID_SECTOR_5;
    if(strcmp(name,"/level06.bsp")==0)return ESP_MAP_ID_SECTOR_6;
    if(strcmp(name,"/level07.bsp")==0)return ESP_MAP_ID_SECTOR_7;
    return 0U;
}

/* RES60-P12/P58. Snapshot of one verified preview inventory, NOT an
 * ownership lease on the PAK or the compact map. Cold reads use the original
 * reader; on a hit the caller still loads/validates the compact arena from
 * the real native PAK for this turn. No data pointers are stored here. */
int EspRes60InventoryCache_read(const char* mapName,
                                EspBspInventory* inventory,
                                uint8_t* cacheHit);

/* Verify the reconstructed compact arena FNV before rendering a warm hit.
 * Must be called after EspMapRuntime_loadPackEntry() (which independently
 * checks the real PAK entry CRC and size on EVERY rotation). */
int EspRes60InventoryCache_verify(const char* mapName,
                                  const EspBspInventory* inventory,
                                  uint32_t arenaFNV);

/* Publish ONLY after successful render + release + closed PAK. */
int EspRes60InventoryCache_commit(const char* mapName,
                                  const EspBspInventory* inventory,
                                  uint32_t arenaFNV);

/* Explicit ownership reset at new START, successful MENU and any failure. */
void EspRes60InventoryCache_reset(void);

#ifdef __cplusplus
}
#endif
#endif /* P12 */
#endif
