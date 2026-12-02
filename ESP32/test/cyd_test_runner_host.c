#include "cyd_test_runner.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t now;
static unsigned setupCalls,steps,cleanups,reports,mode,beforeCalls,afterCalls,guardFail;
static int ctxA,ctxB,observer;
static CydTestResult last;
static CydTestReason reason;
static uint32_t clockMs(void){return now;}
static CydTestResult setup(void* p,uint8_t id){
    assert(p==&ctxA||p==&ctxB);(void)id;++setupCalls;
    if(mode==1)return CYD_TEST_FAIL;
    if(mode==2)return CYD_TEST_SKIP;
    if(mode==6)now+=100;
    return CYD_TEST_PASS;
}
static CydTestResult step(void* p,uint8_t id){
    assert(p==&ctxA||p==&ctxB);(void)id;++steps;
    if(mode==3)return CYD_TEST_AGAIN;
    if(mode==4)return CYD_TEST_FAIL;
    if(mode==7)now+=100;
    return CYD_TEST_PASS;
}
static int clean(void* p,uint8_t id){
    assert(p==&ctxA||p==&ctxB);(void)id;++cleanups;return mode!=5;
}
static void report(void* p,const char* s,uint8_t id,CydTestResult q,CydTestReason why,uint32_t elapsed){
    assert(p==&observer);(void)s;(void)id;(void)elapsed;++reports;last=q;reason=why;
}
static void before(void* p,const CydTestSuite* s,uint8_t id){assert(p==&observer&&s->context!=p&&id==1);++beforeCalls;}
static int after(void* p,const CydTestSuite* s,uint8_t id){assert(p==&observer&&s->context!=p&&id==1);++afterCalls;return !guardFail;}
static const CydTestHooks hooks={before,after};
static const CydTestSuite suites[]={
    {"first",1,100,setup,step,clean,"FIRST",CYD_TEST_RUNTIME_ONLY,&ctxA},
    {"second",1,100,setup,step,clean,"SECOND",CYD_TEST_LIVE_GAMEPLAY,&ctxB}
};
static void run(CydTestRunner* r,unsigned m,uint8_t selection){
    mode=m;setupCalls=steps=cleanups=reports=beforeCalls=afterCalls=0;
    now=UINT32_MAX-40U;
    assert(CydTestRunner_start(r,suites,2,selection,&observer,clockMs,report,&hooks));
    assert(!CydTestRunner_start(r,suites,2,selection,&observer,clockMs,report,&hooks));
    for(unsigned n=0;r->running && n<100;++n){CydTestRunner_tick(r);now+=20;}
    assert(!r->running && reports==cleanups && cleanups==setupCalls && beforeCalls==reports && afterCalls==reports);
}
int main(void){
    CydTestRunner r={0};
    assert(CydTestRunner_expected(suites,2,CYD_TEST_ALL)==2);
    assert(CydTestRunner_expected(suites,2,1)==1);
    CydTestSuite duplicate[]={suites[0],suites[0]};
    assert(!CydTestRunner_expected(duplicate,2,CYD_TEST_ALL));
    duplicate[1]=suites[1];duplicate[1].mode=(CydTestMode)9;
    assert(!CydTestRunner_expected(duplicate,2,0));
    duplicate[1]=suites[1];duplicate[1].label="This label is definitely too long";
    assert(!CydTestRunner_expected(duplicate,2,0));
    guardFail=1;run(&r,0,CYD_TEST_ALL);assert(r.unsafe&&r.failed==1&&reports==1);
    r=(CydTestRunner){0};guardFail=0;
    assert(!CydTestRunner_start(&r,suites,2,2,&observer,clockMs,report,&hooks));
    run(&r,0,CYD_TEST_ALL);assert(r.passed==2 && !r.failed && reports==2);
    run(&r,1,0);assert(r.failed==1 && !steps && reason==CYD_TEST_SETUP);
    run(&r,2,1);assert(r.skipped==1 && !r.passed && !steps && reason==CYD_TEST_SKIPPED);
    run(&r,3,0);assert(r.failed==1 && reason==CYD_TEST_TIMEOUT && steps>0);
    run(&r,4,0);assert(r.failed==1 && reason==CYD_TEST_STEP);
    run(&r,6,0);assert(r.failed==1 && !steps && reason==CYD_TEST_TIMEOUT);
    run(&r,7,0);assert(r.failed==1 && reason==CYD_TEST_TIMEOUT);
    run(&r,5,CYD_TEST_ALL);assert(r.unsafe && r.failed==1 && reports==1 && last==CYD_TEST_FAIL && reason==CYD_TEST_CLEANUP);
    assert(!CydTestRunner_start(&r,suites,2,0,&observer,clockMs,report,&hooks));
    puts("CYD runner phase, timeout wrap, skip, fail, cleanup park PASS");
}
