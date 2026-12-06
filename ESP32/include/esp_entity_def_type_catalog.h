#ifndef DOOMRPG_ESP32_ENTITY_DEF_TYPE_CATALOG_H
#define DOOMRPG_ESP32_ENTITY_DEF_TYPE_CATALOG_H

#include <stdint.h>

#include "esp_asset_pack.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Highest native lookup tile currently addressable by Doom RPG entity defs.
 * This remains an API validation bound; the implementation no longer burns
 * one byte for every sparse tile index. */
#define ESP_ENTITY_DEF_TYPE_CATALOG_LIMIT 817U
#define ESP_ENTITY_DEF_TYPE_CATALOG_MAX_DEFINITIONS 128U

/*
 * Global immutable compact metadata view of /entities.db.
 *
 * Doom RPG line entities resolve their definition with tileIndex
 * 305 + line.texture before being linked into Game.entityDb. Native gameplay
 * needs eType/eSubType and the data-driven parm used by pickups, keys and other
 * bounded gameplay families while shapeData remains NULL. The implementation
 * retains only sorted {tileIndex,type,subtype,parm} records and performs
 * allocation-free binary lookup; no names or legacy EntityDef_t pointers
 * survive startup.
 */
int EspEntityDefTypeCatalog_buildFromPackEntry(
    const EspAssetPackEntry* entityDefsEntry);
int EspEntityDefTypeCatalog_isReady(void);
int EspEntityDefTypeCatalog_getType(uint16_t tileIndex, uint8_t* outType);
int EspEntityDefTypeCatalog_getSubtype(uint16_t tileIndex, uint8_t* outSubtype);
int EspEntityDefTypeCatalog_getParm(uint16_t tileIndex, int32_t* outParm);
int EspEntityDefTypeCatalog_getTypeAndSubtype(uint16_t tileIndex,
                                              uint8_t* outType,
                                              uint8_t* outSubtype);
int EspEntityDefTypeCatalog_getMetadata(uint16_t tileIndex,
                                        uint8_t* outType,
                                        uint8_t* outSubtype,
                                        int32_t* outParm);
/* Match legacy EntityDef_find(type, subtype): return the tile index belonging to
 * the first source-order /entities.db record with that exact pair. The compact
 * resident catalog remains sorted by tile index, so the implementation uses its
 * retained one-byte source-record indices to preserve legacy first-wins order. */
int EspEntityDefTypeCatalog_findTileIndex(uint8_t type,
                                          uint8_t subtype,
                                          uint16_t* outTileIndex);
/* Read the historical 16-byte EntityDef name on demand. The normal variant owns
 * a short PAK open/close transaction. The FromOpenPack variant is for bounded UI
 * composition that already owns the PAK; it requires the PAK open and leaves it
 * open. Neither variant retains names per definition in RAM. */
int EspEntityDefTypeCatalog_readName(uint16_t tileIndex,
                                     char* outName,
                                     uint32_t capacity);
int EspEntityDefTypeCatalog_readNameFromOpenPack(uint16_t tileIndex,
                                                 char* outName,
                                                 uint32_t capacity);
uint32_t EspEntityDefTypeCatalog_definitionCount(void);
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
void EspEntityDefTypeCatalog_cydTestRelease(void);
#endif

#ifdef __cplusplus
}
#endif

#endif
