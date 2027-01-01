#ifndef DOOMRPG_RES60_SPRITE_PROBE_H
#define DOOMRPG_RES60_SPRITE_PROBE_H
#include "platform_video_config.h"
#if DOOMRPG_RES60_P42_SPRITE_DEPTH
#include "esp_map_runtime.h"
#include "esp_res60_world_preview.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct EspRes60SpriteProbeStats_s {
    uint32_t total,hidden,skipped,deferred,near,offscreen,centerFront,centerBehind;
    uint16_t depthColumns;
    uint32_t depthFNV,spriteFNV;
} EspRes60SpriteProbeStats;
/* Center-only geometric witness, NEVER a final visibility decision.
 * Oriented/CROSS/tile shapes deferred; no entity admission, sprite texture
 * reads, PAK owner, framebuffer writes, allocation or mutation. */
int EspRes60SpriteProbe_measure(const EspMapRuntimeView* runtime,
    const EspRes60PreviewCamera* camera,uint32_t expectedDepthColumns,
    EspRes60SpriteProbeStats* out);
#ifdef __cplusplus
}
#endif
#endif
#endif
