#ifndef DOOMRPG_ESP32_NATIVE_TRANSITION_PRESENTATION_H
#define DOOMRPG_ESP32_NATIVE_TRANSITION_PRESENTATION_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct EspNativeGameplayTransitionState_s;

/*
 * Full-frame transition UI owned outside the legacy Menu/DoomCanvas state
 * machine. Stats presentation is source-map only and shares the HUB crisp font.
 * Physical UAC assets are optional; the original no-I/O logical report is the
 * fallback. Map-visit time/turns/XP come from the fresh-map owner.
 * Loading renders the original
 * c.bmp starfield once and keeps that first frame fixed while a bounded progress
 * bar is updated. No asset read occurs after the initial loading frame.
 */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
/* Freeze the elapsed-time sample before graphics/audio preflight. */
void EspNativeTransitionPresentation_captureStatsTime(void);
#endif
int EspNativeTransitionPresentation_showStats(
    const struct EspNativeGameplayTransitionState_s* transition);
int EspNativeTransitionPresentation_beginLoading(uint8_t targetMapId);
void EspNativeTransitionPresentation_progress(uint8_t phase,
                                              uint32_t completed,
                                              uint32_t total);

/* Generic checkpoint-load progress over the same presentation owner. These
 * calls never read assets; beginLoading() must already have succeeded. */
void EspNativeTransitionPresentation_checkpointProgress(uint8_t percent,
                                                        const char* stage);
/* Start/LOAD reserve 20..85%% for late residentBegin flash staging;
 * CHANGEMAP and death recovery keep immediate 0..100%% staging. */
void EspNativeTransitionPresentation_deferFlashUntilCache(void);
int EspNativeTransitionPresentation_isFlashDeferred(void);
/* Report actual flash completion without re-scaling an early checkpoint. */
void EspNativeTransitionPresentation_flashReady(void);
int EspNativeTransitionPresentation_isLoadingActive(void);
void EspNativeTransitionPresentation_abortLoading(const char* reason);

/* Release a checkpoint loading owner without repainting. The next gameplay
 * present must be a complete world/HUD frame and becomes the visible handoff. */
void EspNativeTransitionPresentation_releaseLoading(const char* reason);
void EspNativeTransitionPresentation_endLoading(void);
void EspNativeTransitionPresentation_reset(void);

#ifdef __cplusplus
}
#endif

#endif
