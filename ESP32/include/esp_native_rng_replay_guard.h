#ifndef DOOMRPG_ESP32_NATIVE_RNG_REPLAY_GUARD_H
#define DOOMRPG_ESP32_NATIVE_RNG_REPLAY_GUARD_H

#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include <stdint.h>

#include "DoomRPG.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Temporarily materialize the next post-refill Random_t table for a bounded
 * probe without consuming the live Random_t. If the live state is already at
 * the byte-table boundary, the hidden legacy generator advances at most once
 * and that exact table is reserved for the same live Random_t pointer until its
 * next real DoomRPG_randNextByte() boundary replay.
 *
 * Returns 1 on success. outPrepared is 1 only when liveRandom was temporarily
 * replaced with the reserved post-refill state and must later be restored by
 * EspNativeRngReplayGuard_endProbeBoundary() or committed by
 * EspNativeRngReplayGuard_commitProbeBoundary().
 */
/* Drop any pending post-refill lease/reservation on a real map or
 * checkpoint session transition. The old world's RNG replay is not portable. */
void EspNativeRngReplayGuard_reset(void);

/*
 * An attack probe can cross the 128-byte boundary AFTER consuming its AI
 * decision and its first hit/damage byte. This scoped transaction holds the
 * crossed post-refill table as a persistent reservation until the real attack
 * resolves (possibly >1s later, after a visual animation). No RNG byte is
 * consumed by begin/end; callers restore Random_t before end.
 */
int EspNativeRngReplayGuard_beginAttackProbe(Random_t* liveRandom);
int EspNativeRngReplayGuard_endAttackProbe(Random_t* liveRandom,
                                           const Random_t* restoredBefore);

/* Close a replay started with beginAttackProbe after its consumer has
 * completed. On rollback or mismatch restore the exact pre-replay state
 * and keep any crossed refill reserved, even after a long visual delay.
 * Only an exact committed replay releases that reservation.
 * Caller owns the paired world transaction; no further draws after close. */
int EspNativeRngReplayGuard_finishAttackReplay(
    Random_t* liveRandom, const Random_t* before,
    const Random_t* expectedAfter, int commit);

int EspNativeRngReplayGuard_beginProbeBoundary(Random_t* liveRandom,
                                               Random_t* outSaved,
                                               uint8_t* outPrepared);

/* Restore the exact pre-probe Random_t. Returns 1 when the temporary post-refill
 * state remained byte-exact throughout the probe. */
int EspNativeRngReplayGuard_endProbeBoundary(Random_t* liveRandom,
                                             const Random_t* saved,
                                             uint8_t prepared);

/*
 * Close a prepared boundary as a real committed consumer after exactly
 * consumedBytes bytes were consumed from the reserved post-refill table.
 * This clears the persistent reservation without regenerating the hidden table.
 */
int EspNativeRngReplayGuard_commitProbeBoundary(Random_t* liveRandom,
                                                const Random_t* saved,
                                                uint8_t prepared,
                                                uint32_t consumedBytes);

#ifdef __cplusplus
}
#endif

#endif
