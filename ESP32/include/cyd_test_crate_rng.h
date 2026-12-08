#ifndef DOOMRPG_CYD_TEST_CRATE_RNG_H
#define DOOMRPG_CYD_TEST_CRATE_RNG_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Exclusive diagnostic RNG lease. Keep legacy Random_t and DoomRPG.h in C.
 * No refill or hidden generator access; exact table restoration required. */
int CydTestCrateRng_begin(void);
int CydTestCrateRng_exact(int next);
int CydTestCrateRng_next(void);
int CydTestCrateRng_restore(void);
/* Same lease; bounded subtype10 preview and exact fixture restoration. */
int CydTestCrateRng_previewSubtype10(uint16_t sprite,uint8_t alternate,
                                   unsigned* outMisses);
int CydTestCrateRng_armSubtype10Attack(uint16_t sprite,int32_t* damage,int32_t* calcHit);
int CydTestCrateRng_subtype10AttackArmed(uint16_t sprite);
/* Diagnostic only: modes 1 hit, 2 miss, 3 injected rollback. */
int CydTestCrateRng_armSubtype10Refill(uint16_t sprite,unsigned mode,
                                      int32_t* damage,int32_t* calcHit);
int CydTestCrateRng_subtype10Resume(uint16_t sprite);
int CydTestCrateRng_subtype10InjectFailure(uint16_t sprite);
int CydTestCrateRng_subtype10CheckReplay(unsigned mode);
void EspNativeProcessRng_cydTestReadHidden(uint32_t state[2]);
void EspNativeProcessRng_cydTestWriteHidden(const uint32_t state[2]);
#ifdef __cplusplus
}
#endif
#endif
#endif
