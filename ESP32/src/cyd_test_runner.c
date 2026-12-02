#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include <stddef.h>
#include <string.h>
enum { PH_SETUP=0, PH_STEP=1, PH_TEARDOWN=2 };
static void finish(CydTestRunner* r,CydTestResult result,CydTestReason reason) {
    r->result=result; r->reason=reason; r->phase=PH_TEARDOWN;
}
int CydTestRunner_start(CydTestRunner* r,const CydTestSuite* suites,uint8_t count,
    uint8_t choice,void* ctx,uint32_t (*clockMs)(void),
    void (*report)(void*,const char*,uint8_t,CydTestResult,CydTestReason,uint32_t)) {
    uint8_t i;
    if (!r || r->running || r->unsafe || !suites || !count || count==CYD_TEST_ALL ||
        (choice!=CYD_TEST_ALL && choice>=count) || !clockMs || !report) return 0;
    for(i=0;i<count;++i) {
        const CydTestSuite* s=&suites[i];
        if(!s->name || !s->cases || s->cases==255U || !s->timeoutMs ||
           s->timeoutMs>=0x80000000U || !s->setup || !s->step || !s->teardown) return 0;
    }
    memset(r,0,sizeof(*r));
    r->suites=suites; r->suiteCount=count; r->context=ctx; r->clockMs=clockMs; r->report=report;
    r->suiteIndex=choice==CYD_TEST_ALL?0U:choice;
    r->endSuite=choice==CYD_TEST_ALL?count:(uint8_t)(choice+1U);
    r->caseId=1U; r->running=1U;
    return 1;
}
void CydTestRunner_tick(CydTestRunner* r) {
    if(!r || !r->running) return;
    const CydTestSuite* s=&r->suites[r->suiteIndex];
    if(r->phase==PH_SETUP) {
        r->started=r->clockMs();
        const CydTestResult q=s->setup(r->context,r->caseId);
        if(r->clockMs()-r->started>=s->timeoutMs) finish(r,CYD_TEST_FAIL,CYD_TEST_TIMEOUT);
        else if(q==CYD_TEST_PASS) r->phase=PH_STEP;
        else if(q==CYD_TEST_SKIP) finish(r,q,CYD_TEST_SKIPPED);
        else finish(r,CYD_TEST_FAIL,CYD_TEST_SETUP);
        return;
    }
    if(r->phase==PH_STEP) {
        if(r->clockMs()-r->started>=s->timeoutMs) {
            finish(r,CYD_TEST_FAIL,CYD_TEST_TIMEOUT); return;
        }
        const CydTestResult q=s->step(r->context,r->caseId);
        if(r->clockMs()-r->started>=s->timeoutMs) finish(r,CYD_TEST_FAIL,CYD_TEST_TIMEOUT);
        else if(q==CYD_TEST_PASS) finish(r,q,CYD_TEST_OK);
        else if(q==CYD_TEST_SKIP) finish(r,q,CYD_TEST_SKIPPED);
        else if(q!=CYD_TEST_AGAIN) finish(r,CYD_TEST_FAIL,CYD_TEST_STEP);
        return;
    }
    /* Always attempt teardown even on setup failure, skip or timeout.
     * Never enter another case if a resource cannot be handed back. */
    if(!s->teardown(r->context,r->caseId)) {
        r->result=CYD_TEST_FAIL; r->reason=CYD_TEST_CLEANUP; r->unsafe=1U;
    } else if(r->clockMs()-r->started>=s->timeoutMs && r->result!=CYD_TEST_FAIL) {
        r->result=CYD_TEST_FAIL; r->reason=CYD_TEST_TIMEOUT;
    }
    if(r->result==CYD_TEST_PASS) ++r->passed;
    else if(r->result==CYD_TEST_SKIP) ++r->skipped;
    else ++r->failed;
    r->report(r->context,s->name,r->caseId,r->result,r->reason,r->clockMs()-r->started);
    if(r->unsafe) { r->running=0; return; }
    if(++r->caseId>s->cases) { r->caseId=1U; ++r->suiteIndex; }
    if(r->suiteIndex==r->endSuite) r->running=0U;
    else r->phase=PH_SETUP;
}
#endif
