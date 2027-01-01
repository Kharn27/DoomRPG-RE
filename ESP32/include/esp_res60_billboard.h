#ifndef ESP_RES60_BILLBOARD_H
#define ESP_RES60_BILLBOARD_H
#include "platform_video_config.h"
#if DOOMRPG_RES60_P43_BILLBOARDS
#include <stdint.h>
#include <stddef.h>
#include "esp_res60_world_preview.h"
#include "esp_map_runtime.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct EspRes60BillboardStats_s {
    uint32_t candidates, deferred, draws, pixels, occludedColumns, frameLoads, packReads;
    uint32_t resourceHidden,resourceIndexPlusOne,resourceType,resourcePixels;
#if DOOMRPG_RES60_P44_SHARED_SPRITES
    uint8_t sharedPak;
    uint32_t edgeCandidates,edgeDraws,edgePixels;
#endif
} EspRes60BillboardStats;
/* Preview-only mode; the P49 oracle temporarily disables CROSS. */
void EspRes60Billboard_setCrossEnabled(int enabled);
void EspRes60Billboard_setAddEnabled(int enabled);
void EspRes60Billboard_setOrientEnabled(int enabled);
#if DOOMRPG_RES60_P40_FULL_WALLS && DOOMRPG_RES60_P44_SHARED_SPRITES
/* Separate diagnostic activation; preserves every pre-TILE golden. */
void EspRes60Billboard_setTileEnabled(int enabled);
uint32_t EspRes60Billboard_tilePixels(void);
/* P68 diagnostic-only one-parent subtraction; UINT16_MAX clears target.
 * Last successful frame's target pixels; resets on each render attempt. */
void EspRes60Billboard_setTileTarget(uint16_t index,int suppress);
uint32_t EspRes60Billboard_targetPixels(void);
#endif
/* Synchronous, closed PAK on entry and exit (P43); P44 may borrow an
 * already-open PAK and must return it open. Disjoint >=6144B scratch.
 * Preview only: original immutable base billboards, not a gameplay renderer. */
int EspRes60Billboard_render(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    EspRes60BillboardStats* out);
#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
struct EspNativeGameplayResourceMoveLease_s;
/* Same bounded queue/decoder, explicit native consumed-resource read. */
int EspRes60Billboard_renderResident(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    EspRes60BillboardStats* out);
int EspRes60Billboard_renderResidentMove(uint16_t* fb,size_t bytes,void* scratch,size_t scratchBytes,
    const EspMapRuntimeView* map,const EspRes60PreviewCamera* camera,
    const struct EspNativeGameplayResourceMoveLease_s* lease,EspRes60BillboardStats* out);
#endif
#ifdef __cplusplus
}
#endif
#endif
#endif
