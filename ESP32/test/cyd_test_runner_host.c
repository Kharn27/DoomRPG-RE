#include "cyd_test_runner.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t now;
static unsigned setupCalls,steps,cleanups,reports,mode;
static CydTestResult last;
static CydTestReason reason;
static uint32_t clockMs(void){return now;}
static CydTestResult setup(void* p,uint8_t id){
    (void)p;(void)id;++setupCalls;
    if(mode==1)return CYD_TEST_FAIL;
    if(mode==2)return CYD_TEST_SKIP;
    if(mode==6)now+=100;
    return CYD_TEST_PASS;
}
static CydTestResult step(void* p,uint8_t id){
    (void)p;(void)id;++steps;
    if(mode==3)return CYD_TEST_AGAIN;
    if(mode==4)return CYD_TEST_FAIL;
    if(mode==7)now+=100;
    return CYD_TEST_PASS;
}
static int clean(void* p,uint8_t id){
    (void)p;(void)id;++cleanups;return mode!=5;
}
static void report(void* p,const char* s,uint8_t id,CydTestResult q,CydTestReason why,uint32_t elapsed){
    (void)p;(void)s;(void)id;(void)elapsed;++reports;last=q;reason=why;
}
static const CydTestSuite suites[]={
    {"first",1,100,setup,step,clean},{"second",1,100,setup,step,clean}
};
static void run(CydTestRunner* r,unsigned m,uint8_t selection){
    mode=m;setupCalls=steps=cleanups=reports=0;
    now=UINT32_MAX-40U;
    assert(CydTestRunner_start(r,suites,2,selection,0,clockMs,report));
    assert(!CydTestRunner_start(r,suites,2,selection,0,clockMs,report));
    for(unsigned n=0;r->running && n<100;++n){CydTestRunner_tick(r);now+=20;}
    assert(!r->running && reports==cleanups && cleanups==setupCalls);
}
int main(void){
    CydTestRunner r={0};
    assert(!CydTestRunner_start(&r,suites,2,2,0,clockMs,report));
    run(&r,0,CYD_TEST_ALL);assert(r.passed==2 && !r.failed && reports==2);
    run(&r,1,0);assert(r.failed==1 && !steps && reason==CYD_TEST_SETUP);
    run(&r,2,1);assert(r.skipped==1 && !r.passed && !steps && reason==CYD_TEST_SKIPPED);
    run(&r,3,0);assert(r.failed==1 && reason==CYD_TEST_TIMEOUT && steps>0);
    run(&r,4,0);assert(r.failed==1 && reason==CYD_TEST_STEP);
    run(&r,6,0);assert(r.failed==1 && !steps && reason==CYD_TEST_TIMEOUT);
    run(&r,7,0);assert(r.failed==1 && reason==CYD_TEST_TIMEOUT);
    run(&r,5,CYD_TEST_ALL);assert(r.unsafe && r.failed==1 && reports==1 && last==CYD_TEST_FAIL && reason==CYD_TEST_CLEANUP);
    assert(!CydTestRunner_start(&r,suites,2,0,0,clockMs,report));
    puts("CYD runner phase, timeout wrap, skip, fail, cleanup park PASS");
}
