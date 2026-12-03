#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_runner.h"
#include <stddef.h>
#include <string.h>
enum { PH_SETUP=0, PH_STEP=1, PH_TEARDOWN=2 };
static void finish(CydTestRunner* r,CydTestResult result,CydTestReason reason) {
    r->result=result; r->reason=reason; r->phase=PH_TEARDOWN;
}
const char* CydTestRunner_modeName(CydTestMode mode) {
    return mode==CYD_TEST_RUNTIME_ONLY?"runtime-only":
        mode==CYD_TEST_LIVE_GAMEPLAY?"live-gameplay":NULL;
}
static int validName(const char* s) {
    if(!s||!*s)return 0;
    for(unsigned n=0;*s;++s,++n) {
        if(n>=31U || !((*s>='a'&&*s<='z')||(*s>='0'&&*s<='9')||*s=='_'))return 0;
    }
    return 1;
}
static int validLabel(const char* s) {
    if(!s||!*s)return 0;
    for(unsigned n=0;*s;++s,++n)if(n>=17U||*s<32||*s>126)return 0;
    return 1;
}
uint16_t CydTestRunner_expected(const CydTestSuite* suites,uint8_t count,uint8_t choice) {
    uint16_t total=0;
    if(!suites||!count||count==CYD_TEST_ALL||(choice!=CYD_TEST_ALL&&choice>=count))return 0;
    for(unsigned i=0;i<count;++i) {
        const CydTestSuite* s=&suites[i];
        if(!validName(s->name)||!validLabel(s->label)||!CydTestRunner_modeName(s->mode)||
           !s->cases||s->cases==255U||!s->timeoutMs||s->timeoutMs>=0x80000000U||
           !s->setup||!s->step||!s->teardown)return 0;
        for(unsigned j=0;j<i;++j)if(!strcmp(suites[j].name,s->name))return 0;
        if(choice==CYD_TEST_ALL||choice==i)total+=s->cases;
    }
    return total;
}
int CydTestRunner_start(CydTestRunner* r,const CydTestSuite* suites,uint8_t count,
    uint8_t choice,void* ctx,uint32_t (*clockMs)(void),
    void (*report)(void*,const char*,uint8_t,CydTestResult,CydTestReason,uint32_t),
    const CydTestHooks* hooks) {
    if(!r||r->running||r->unsafe||!clockMs||!report||
       !CydTestRunner_expected(suites,count,choice)||
       (hooks&&(!hooks->beforeCase||!hooks->afterCase)))return 0;
    memset(r,0,sizeof(*r));
    r->suites=suites; r->suiteCount=count; r->context=ctx; r->hooks=hooks;
    r->clockMs=clockMs; r->report=report;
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
        if(r->hooks)r->hooks->beforeCase(r->context,s,r->caseId);
        const CydTestResult q=s->setup(s->context,r->caseId);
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
        const CydTestResult q=s->step(s->context,r->caseId);
        if(r->clockMs()-r->started>=s->timeoutMs) finish(r,CYD_TEST_FAIL,CYD_TEST_TIMEOUT);
        else if(q==CYD_TEST_PASS) finish(r,q,CYD_TEST_OK);
        else if(q==CYD_TEST_SKIP) finish(r,q,CYD_TEST_SKIPPED);
        else if(q!=CYD_TEST_AGAIN) finish(r,CYD_TEST_FAIL,CYD_TEST_STEP);
        return;
    }
    /* Always attempt teardown even on setup failure, skip or timeout.
     * Never enter another case if a resource cannot be handed back. */
    const int cleaned=s->teardown(s->context,r->caseId);
    const int guarded=!r->hooks||r->hooks->afterCase(r->context,s,r->caseId);
    if(!cleaned||!guarded) {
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
