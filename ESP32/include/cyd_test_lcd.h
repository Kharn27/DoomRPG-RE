#ifndef DOOMRPG_CYD_TEST_LCD_H
#define DOOMRPG_CYD_TEST_LCD_H
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <stdint.h>
#include "cyd_test_runner.h"
// Diagnostic read-only snapshot of the real presenter, no duplicate counters.
struct CydTestLcdSnapshot {
    uint32_t batch,frames,partial,bytes,windows,forced,invalid,valid,used;
};
void CydTestLcd_reset();
bool CydTestLcd_snapshot(CydTestLcdSnapshot&);
extern const CydTestSuite cydTestLcdSuite;
extern const CydTestSuite cydTestLcdOwnersSuite;
#endif
#endif
