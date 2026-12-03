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
/* WAIT_STATS owner: bounded prestart before physical stats frame; no late
 * retry on failure. A failed display explicitly tears down prepared audio. */
int EspEntranceMusic_prestartIntermissionBeforeFirstFrame(void);
/* Same INTER producer, only between completed asset/LCD operations. */
uint32_t EspEntranceMusic_pumpIntermissionPreview(void);
uint32_t EspEntranceMusic_pumpDeathPreview(void);
void EspEntranceMusic_abortIntermissionPresent(void);
/* Stats ACK: release the intermission reader/ring before BSP probes. */
void EspEntranceMusic_stopIntermissionAtAck(void);
/* MENU-M1: close title SD/ring/timer only for real game handoff. */
void EspEntranceMusic_stopMenuBeforeAction(void);
/* MENU-M1: synchronous bounded prestart before FIRST physical title present. */
int EspEntranceMusic_prestartMenuBeforeFirstFrame(void);
/* LOAD-L1: one-time bounded configured-map music prestart after map/cache/HUD
 * work, while the physical 100% READY loading frame is still visible.
 * Invoked immediately before first gameplay present. No fallback track for
 * unknown map IDs; 0 means silent/deferred safe fallback. */
int EspEntranceMusic_prestartGameplayBeforeFirstFrame(uint8_t targetMapId);
void EspEntranceMusic_service(bool gameplayActive,bool sdReady);
void EspEntranceMusic_pumpGameplay(void);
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
/* Test-only observations of the existing producer and physical ISR.
 * guard: 1=pre reject, 2=post reject, 3=admitted; counters valid in PLAY. */
typedef struct EspEntranceMusicCydView {
    uint32_t preHeap,preLargest,postHeap,postLargest;
    uint32_t mixed,rejected,reader,writer,nonMid,underruns,recoveries;
    uint32_t musicReads,musicNonMid,fileHeap,decodeHeap;
    uint8_t guard,ringAllocated,transportPhase,sfxOnly,voices,track,musicFileOpen,wavValid,requestedTrack;
} EspEntranceMusicCydView;
void EspEntranceMusic_cydTestView(EspEntranceMusicCydView* out);
int EspEntranceMusic_cydTestArmMemory(uint8_t map);
int EspEntranceMusic_cydTestIdle(void);
int EspEntranceMusic_cydTestRelease(void);
#endif
#ifdef __cplusplus
}
#endif
#endif
