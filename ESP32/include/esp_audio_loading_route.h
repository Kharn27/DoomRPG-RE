#ifndef DOOMRPG_ESP_AUDIO_LOADING_ROUTE_H
#define DOOMRPG_ESP_AUDIO_LOADING_ROUTE_H

#include <stdint.h>
#include "esp_map_catalog.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Allocation-free map soundtrack selection. Loading never opens SD; maps
 * without an explicitly assigned track remain deferred (including map 10).
 * Sector 1 is catalogue 2 /level01.bsp with BSP header loadMapId=3. */
typedef enum EspAudioLoadingTrack_e {
    ESP_AUDIO_LOADING_TRACK_DEFERRED = 0,
    ESP_AUDIO_LOADING_TRACK_M_STALKS = 1,
    ESP_AUDIO_LOADING_TRACK_M_DEAD = 2,
    ESP_AUDIO_LOADING_TRACK_M_E1M3 = 3,
    /* Presentation-only; never returned by the map catalogue. */
    ESP_AUDIO_LOADING_TRACK_M_INTER = 4
#if defined(DOOMRPG_AUDIO_NATIVE_AB) && DOOMRPG_AUDIO_NATIVE_AB
    ,ESP_AUDIO_LOADING_TRACK_M_E2M2_AB = 5
#endif
} EspAudioLoadingTrack;

static inline EspAudioLoadingTrack EspAudioLoadingRoute_forMap(uint8_t mapId) {
    switch (mapId) {
        case ESP_MAP_ID_INTRO: return ESP_AUDIO_LOADING_TRACK_M_STALKS;
        case ESP_MAP_ID_SECTOR_1: return ESP_AUDIO_LOADING_TRACK_M_E1M3;
        case ESP_MAP_ID_JUNCTION: return ESP_AUDIO_LOADING_TRACK_M_DEAD;
#if defined(DOOMRPG_AUDIO_NATIVE_AB) && DOOMRPG_AUDIO_NATIVE_AB
        case 3U: return ESP_AUDIO_LOADING_TRACK_M_E2M2_AB; /* Sector2 /level02.bsp */
#endif
        default: return ESP_AUDIO_LOADING_TRACK_DEFERRED;
    }
}

/* BSP header loadMapId is NOT the native catalogue/map ID. This is the
 * separate, recovered per-BSP gameplay load discriminator. Real Junction
 * /junction.bsp declares loadMapId=2 while catalog map ID is 9.
 * Select only explicitly validated (catalog, BSP header) pairs; never
 * accept an unknown map or silently infer loadMapId from catalog ID. */
static inline EspAudioLoadingTrack EspAudioLoadingRoute_forView(
    uint8_t catalogMapId, uint8_t bspLoadMapId) {
    if (catalogMapId == ESP_MAP_ID_INTRO && bspLoadMapId == 1U)
        return ESP_AUDIO_LOADING_TRACK_M_STALKS;
    if (catalogMapId == ESP_MAP_ID_SECTOR_1 && bspLoadMapId == 3U)
        return ESP_AUDIO_LOADING_TRACK_M_E1M3;
    if (catalogMapId == ESP_MAP_ID_JUNCTION && bspLoadMapId == 2U)
        return ESP_AUDIO_LOADING_TRACK_M_DEAD;
#if defined(DOOMRPG_AUDIO_NATIVE_AB) && DOOMRPG_AUDIO_NATIVE_AB
    if (catalogMapId==3U && bspLoadMapId==4U) return ESP_AUDIO_LOADING_TRACK_M_E2M2_AB;
#endif
    return ESP_AUDIO_LOADING_TRACK_DEFERRED;
}

/* Only an actually presented, unacknowledged stats screen owns INTER. */
static inline EspAudioLoadingTrack EspAudioLoadingRoute_forPresentation(
    EspAudioLoadingTrack mapTrack, uint8_t statsPresented) {
    return statsPresented != 0U ? ESP_AUDIO_LOADING_TRACK_M_INTER : mapTrack;
}

static inline const char* EspAudioLoadingRoute_trackName(
    EspAudioLoadingTrack track) {
    switch (track) {
        case ESP_AUDIO_LOADING_TRACK_M_STALKS: return "M_STALKS.wav";
        case ESP_AUDIO_LOADING_TRACK_M_DEAD: return "M_DEAD.wav";
        case ESP_AUDIO_LOADING_TRACK_M_E1M3: return "M_E1M3.wav";
        case ESP_AUDIO_LOADING_TRACK_M_INTER: return "M_INTER.wav";
#if defined(DOOMRPG_AUDIO_NATIVE_AB) && DOOMRPG_AUDIO_NATIVE_AB
        case ESP_AUDIO_LOADING_TRACK_M_E2M2_AB: return "M_E2M2.wav";
#endif
        default: return "none";
    }
}

#ifdef __cplusplus
}
#endif

#endif /* DOOMRPG_ESP_AUDIO_LOADING_ROUTE_H */
