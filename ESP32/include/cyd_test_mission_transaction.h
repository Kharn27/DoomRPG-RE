#ifndef DOOMRPG_CYD_TEST_MISSION_TRANSACTION_H
#define DOOMRPG_CYD_TEST_MISSION_TRANSACTION_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
struct CydTestLive;
struct CydTestMissionRelease {
    int released;
    bool rngRestored, soundRestored;
};
// Diagnostic only: retain the SOUND lease even if disabling fails. RNG
// ownership starts only after successful begin. Caller still owns unsafe,
// phase, heap plateau, context lifetime and all semantic assertions.
bool CydTestMission_arm(bool& soundOwned,int& soundBefore,bool* rngOwned=nullptr);
CydTestMissionRelease CydTestMission_release(CydTestLive& live,bool& soundOwned,
                                             int soundBefore,bool* rngOwned=nullptr);
void CydTestMission_reportOwner(unsigned map,int ok,const CydTestMissionRelease& result,
                                bool withRng=false);
// Diagnostic leaves shared only by scenarios with identical contracts.
bool CydTestMission_queue(CydTestLive&,int x,int y,uint8_t action,uint32_t& previous);
CydTestResult CydTestMission_pollSettled(CydTestLive&);
CydTestResult CydTestMission_serviceIdle(CydTestLive&);
int CydTestMission_finish(unsigned map,CydTestLive&,bool& soundOwned,int soundBefore,
                          bool* rngOwned,bool unsafe,bool completed,bool& seen,uint32_t heapBefore);
#endif
#endif
