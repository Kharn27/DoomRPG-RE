#ifndef ESP_AUDIO_ENTRANCE_MUSIC_H
#define ESP_AUDIO_ENTRANCE_MUSIC_H
#include <stdbool.h>
#include <stdint.h>
/* AUDIO-R2d: native SD music (Entrance/Junction), 22.05kHz IMA-ADPCM
 * -> DAC2/GPIO26.
 * One synchronous SD owner in Arduino gameplay task; IRAM ISR is DRAM-only.
 * The cooperative pump is ONLY for completed renderer-frame boundaries after
 * native PAK has closed. It never owns gameplay, input, video or the bus. */
#ifdef __cplusplus
extern "C" {
#endif
/* Hold DAC2/GPIO26 at digital silence (128) already in the main menu when
 * SOUND is ON. No timer, SD, music ring, ISR, allocations or music playback.
 * SOUND OFF gates and disables the idle DAC. Safe only on Arduino main task. */
void EspEntranceMusic_syncIdleOutput(void);
// Exclusive boot owner; no gameplay pin, cues or title-session latch.
int EspEntranceMusic_startBootCredits(void);
int EspEntranceMusic_serviceBootCredits(void);
void EspEntranceMusic_stopBootCredits(void);
void EspEntranceMusic_handoffBootCredits(void);
void EspEntranceMusic_releaseBootOutput(void);
/* Final ST_INTRO Continue: close M_IN_CIT WAV/SD/ring BEFORE BSP/map load. */
void EspEntranceMusic_stopIntroAtHandoff(void);
/* I3: called only from confirmed new-game ST_INTRO after story assets
 * prepared and BEFORE first ST_INTRO frame. Starts the existing single
 * IMA-ADPCM reader, with its verified clock preflight, on this Arduino task.
 * Returns 1 if music is already playing; 0 is a silent nonfatal fallback.
 * Never allocate a second ring, hold native PAK open or touch renderer. */
int EspEntranceMusic_prestartIntroBeforeFirstFrame(void);
/* LOAD-L1: stop any prior level music BEFORE the next loading screen/PACK
 * reconfiguration. Main Arduino task only; no second SD owner or ISR. */
void EspEntranceMusic_stopBeforeLoading(void);
/* Join only the resident Core0 producer before releasing its pinned backing. */
void EspEntranceMusic_stopResidentWorker(void);
/* WAIT_STATS owner: bounded prestart before physical stats frame. Only a
 * pre-open heap rejection permits one retry after successful presentation;
 * a failed display explicitly tears down prepared audio and cancels retry. */
int EspEntranceMusic_prestartIntermissionBeforeFirstFrame(void);
/* Same INTER producer, only between completed asset/LCD operations. */
uint32_t EspEntranceMusic_pumpIntermissionPreview(void);
uint32_t EspEntranceMusic_pumpDeathPreview(void);
void EspEntranceMusic_abortIntermissionPresent(void);
/* Stats ACK: release the intermission reader/ring before BSP probes. */
void EspEntranceMusic_stopIntermissionAtAck(void);
/* MENU-M1: close title SD/ring/timer only for real game handoff. */
void EspEntranceMusic_stopMenuBeforeAction(void);
/* Confirmed START: close title reader/worker, retain only silent PDM output. */
void EspEntranceMusic_stopMenuBeforeStart(void);
/* MENU-M1: synchronous bounded prestart before FIRST physical title present. */
int EspEntranceMusic_prestartMenuBeforeFirstFrame(void);
/* LOAD-L1: one-time bounded configured-map music prestart after map/cache/HUD
 * work, while the physical 100% READY loading frame is still visible.
 * Invoked immediately before first gameplay present. No fallback track for
 * unknown map IDs; 0 means silent/deferred safe fallback. */
int EspEntranceMusic_prestartGameplayBeforeFirstFrame(uint8_t targetMapId);
void EspEntranceMusic_service(bool gameplayActive,bool sdReady);
void EspEntranceMusic_pumpGameplay(void);
// Core1 only, one exclusive gameplay HUB lease (not per child selector).
// Return 1 only when no music File can contend with the UI SD transaction.
// An unsupported/cooperative route or bounded timeout keeps ROM available.
typedef struct EspPdmModalWitness {
    uint32_t source,play,head,queued,reads,loops,pcmFNV,silentBlocks,zeroBlocks;
} EspPdmModalWitness;
int EspEntranceMusic_modalPause(void);
int EspEntranceMusic_modalSdReady(void);
int EspEntranceMusic_modalWitness(EspPdmModalWitness*);
int EspEntranceMusic_modalResume(void);
int EspEntranceMusic_modalOwned(void);
void EspEntranceMusic_modalDiscard(void);
/* AUDIO-PICKUP #419: after a successful world/player pickup commit and its
 * 5060 intent publish, but BEFORE first-weapon standalone dialog opens the
 * PAK lease. Same Arduino audio owner; bounded PCM/ring reads. Returns 1
 * only after the complete cue was mixed into the existing music ring.
 * Returns 0 without consuming the pickup FIFO record when unavailable;
 * normal consumer then handles it after the modal is closed. */
int EspEntranceMusic_handoffPickupBeforeModal(uint32_t pickupSequence);
/* Only the currently playing MENU soundtrack, on the main Arduino task.
 * May be called between completed SD/TFT menu strips or SHA chunks.
 * No bus lock, ISR I/O, SFX, gameplay owner or new audio buffer.
 * Returns count of bounded ADPCM blocks published (0 when not playing). */
uint32_t EspEntranceMusic_pumpMenuPreview(void);
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
int EspEntranceMusic_cydNativeIdle(void);
int EspEntranceMusic_cydNativeRelease(void);
typedef struct EspPdmRouteCydResult {
    uint32_t submitted,txEvents,overflow,dmaErrors,shortWrites,sdWaitMiss;
    uint32_t maxGapUs,stackHwm,rawPeak,musicPeak,mixed,rejected,effectiveVolume;
} EspPdmRouteCydResult;
int EspEntranceMusic_cydPdmRouteArm(uint8_t map);
int EspEntranceMusic_cydPdmRoutePlaying(const char* expectedPath,uint32_t expectedFrames);
int EspEntranceMusic_cydPdmRoutePoll(void);
int EspEntranceMusic_cydPdmRouteFinish(EspPdmRouteCydResult*);
#endif
#ifdef __cplusplus
}
#endif
#endif
