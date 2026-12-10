#ifndef DOOMRPG_ESP32_RES60_WORLD_PROBE_H
#define DOOMRPG_ESP32_RES60_WORLD_PROBE_H

#include <stddef.h>
#include <stdint.h>
#include "esp_res60_world_preview.h"
#if DOOMRPG_RES60_P37_WALL_COVERAGE
#include "esp_res60_wall_material.h"
#endif
#if DOOMRPG_RES60_P8_TEXEL
#include "esp_res60_texture_probe.h"
#endif
#if DOOMRPG_RES60_P43_BILLBOARDS
#include "esp_res60_billboard.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* P3 is a one-shot, read-only MAP_INTRO geometry preview. The native PAK
 * inventory/compact runtime are transient; no gameplay, legacy Render_t,
 * textures, entity state or map mutation is ever started. */
typedef struct EspRes60WorldProbeReport_s {
    uint32_t mapBytes;
    uint32_t mapCrc32;
    uint32_t arenaBytes;
    uint32_t arenaFNV;
    uint32_t nodeCount;
    uint32_t lineCount;
    uint32_t spawnIndex;
    uint32_t spawnX;
    uint32_t spawnY;
    uint32_t spawnAngle;
    uint32_t cameraX;
    uint32_t cameraY;
    EspRes60PreviewStats raster;
#if DOOMRPG_RES60_P37_WALL_COVERAGE
    EspRes60WallCoverage wallDemand;
#endif
#if DOOMRPG_RES60_P11_PROFILE
    uint32_t inventoryUs, loadUs, p3Us, textureUs, releaseUs;
    /* P92g: disjoint coarse phases, current frame only (p3Us includes planes). */
    uint32_t planesUs, spritePlanUs, spriteDrawUs, worldHashUs;
#endif
#if DOOMRPG_RES60_P12_INVENTORY_CACHE
    uint8_t inventoryCacheHit;
#endif
#if DOOMRPG_RES60_P13_MAP_LEASE
    uint8_t mapLeaseHit; /* 1: full compact arena retained on this turn */
#endif
#if DOOMRPG_RES60_P8_TEXEL
    EspRes60TextureProbeReport texture;
#endif
#if DOOMRPG_RES60_P43_BILLBOARDS
    EspRes60BillboardStats billboards;
#endif
} EspRes60WorldProbeReport;

int EspRes60WorldProbe_renderIntro(uint16_t* framebuffer,
                                   size_t framebufferBytes,
                                   EspRes60WorldProbeReport* outReport);
#if DOOMRPG_RES60_P7_NAV
/* Same immutable map + spawn, turned in 90-degree increments; a failed
 * render never commits the caller's orientation. P3 wrapper stays exact. */
int EspRes60WorldProbe_renderIntroQuarterTurns(
    uint16_t* framebuffer, size_t framebufferBytes, uint8_t quarterTurns,
    EspRes60WorldProbeReport* outReport);
int EspRes60WorldProbe_renderIntroPosition(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint8_t position,EspRes60WorldProbeReport* outReport);
#if DOOMRPG_RES60_P43_BILLBOARDS
/* P58: same static native renderer, second BSP, spawn-only camera. */
int EspRes60WorldProbe_renderJunctionQuarterTurns(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,EspRes60WorldProbeReport* outReport);
/* P59: explicit clear-cell Junction witness, same camera contract. */
int EspRes60WorldProbe_renderJunctionTile(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport);
/* P60: Sector 1 uses the same bounded map owner and camera contract.
 * ESP_MAP_BLOCK_CELL_COUNT selects spawn; other values must be clear tiles. */
int EspRes60WorldProbe_renderSector1(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport);
/* P61: explicit admitted sector, no implicit map transition. */
int EspRes60WorldProbe_renderSector(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,uint8_t mapId,EspRes60WorldProbeReport* outReport);
/* Inventory-only catalog audit at a clean map boundary; no arena allocation.
 * A capacity excess is reported, not mistaken for an invalid BSP. */
int EspRes60WorldProbe_auditCatalog(void);
int EspRes60WorldProbe_renderIntroTile(uint16_t* framebuffer,size_t framebufferBytes,
    uint8_t quarterTurns,uint16_t tile,EspRes60WorldProbeReport* outReport);
#endif
#endif

#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include "esp_bsp_reader.h"
/* Synchronous borrower of a real resident Entrance arena and canonical player
 * pose. No world load, owner transfer, event dispatch or physical present. */
int EspRes60WorldProbe_renderResidentPlayer(uint16_t*,size_t,const EspBspInventory*,EspRes60WorldProbeReport*);
/* P80: explicit projected native renderer; base reference above stays independent. */
int EspRes60WorldProbe_renderResidentPlayerProjected(uint16_t*,size_t,const EspBspInventory*,EspRes60WorldProbeReport*);
struct EspNativeGameplayResourceMoveLease_s;
int EspRes60WorldProbe_renderResidentPlayerMove(uint16_t*,size_t,const EspBspInventory*,
    const struct EspNativeGameplayResourceMoveLease_s*,EspRes60WorldProbeReport*);
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
struct EspPlayerViewState_s;
int EspRes60WorldProbe_renderResidentVisualMove(uint16_t*,size_t,const EspBspInventory*,
    const struct EspPlayerViewState_s*,const struct EspNativeGameplayResourceMoveLease_s*,
    EspRes60WorldProbeReport*);
int EspRes60WorldProbe_renderResidentVisualPose(uint16_t*,size_t,const EspBspInventory*,
    const struct EspPlayerViewState_s*,EspRes60WorldProbeReport*);
#endif
void EspRes60WorldProbe_releaseResidentRaster(void);
#endif
#ifdef __cplusplus
}
#endif
#endif
