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
struct DoomRPG_s;
int EspNativeGameplayMonsterTurn_cydTestPublishSubtype10Move(struct DoomRPG_s*,uint16_t sprite);
int CydTestCrateRng_armSubtype10Move(uint16_t sprite,unsigned mode,
    int32_t* damage,int32_t* calcHit);
int CydTestCrateRng_subtype10NoMovePlan(uint16_t sprite,int32_t x,int32_t y,
    uint16_t mask,uint16_t source,unsigned calls);
int CydTestCrateRng_subtype10FallbackReady(uint16_t sprite);
int CydTestCrateRng_subtype10FallbackResolved(uint16_t sprite);
int CydTestCrateRng_armSubtype10Path(unsigned close);
int CydTestCrateRng_armSubtype10BlockedPath(void);
int CydTestCrateRng_subtype10BlockedArmed(uint16_t sprite);
int CydTestCrateRng_subtype10BlockedPublished(uint16_t sprite,unsigned suffixCalls);
int CydTestCrateRng_subtype10BlockedDelivered(uint16_t sprite);
int CydTestCrateRng_subtype10DiagonalArmed(uint16_t sprite);
int CydTestCrateRng_subtype10PathPrepare(uint16_t sprite,unsigned ordinal,unsigned delivered,unsigned count);
int CydTestCrateRng_subtype10PathCohort(uint16_t sprite,unsigned ordinal,int status,int committed,int noAttack);
int CydTestCrateRng_subtype10PathPrefix(void);
int CydTestCrateRng_subtype10MoveArmed(uint16_t sprite);
int CydTestCrateRng_subtype10MovePlan(uint16_t sprite,int32_t x,int32_t y,
    uint16_t mask,uint16_t source,uint16_t dest,unsigned calls);
int CydTestCrateRng_subtype10MoveCommitted(uint16_t sprite,int committed);
int CydTestCrateRng_subtype10MoveResult(uint16_t sprite,uint16_t tile);
void EspNativeProcessRng_cydTestReadHidden(uint32_t state[2]);
void EspNativeProcessRng_cydTestWriteHidden(const uint32_t state[2]);
#ifdef __cplusplus
}
#endif
#endif
#endif
