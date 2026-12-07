/* Compile as C11 AND C++11; exercise the real lazy callback adapter. */
#include "cyd_test_lazy_case.h"
#include <assert.h>
typedef struct { unsigned marker; unsigned ticks; } Fixture;
static Fixture* owner;
static unsigned setupCalls,stepCalls,cleanCalls,mode;
static CydTestResult setup(void* p,uint8_t id){
    Fixture* f=(Fixture*)p;
    assert(f==owner && f->marker==0 && f->ticks==0 && id==1);
    ++setupCalls; f->marker=42;
    return mode==1?CYD_TEST_FAIL:CYD_TEST_PASS;
}
static CydTestResult step(void* p,uint8_t id){
    Fixture* f=(Fixture*)p;
    assert(f==owner && f->marker==42 && id==1);
    ++stepCalls;
    return ++f->ticks==2?CYD_TEST_PASS:CYD_TEST_AGAIN;
}
static int clean(void* p,uint8_t id){
    Fixture* f=(Fixture*)p;
    assert(f==owner && f->marker==42 && id==1);
    ++cleanCalls;
    return mode!=2;
}
CYD_TEST_LAZY_CALLBACKS(lazy,Fixture,owner,setup,step,clean)
int main(void){
    assert(owner==NULL && lazy_step(NULL,1)==CYD_TEST_FAIL);
    assert(lazy_teardown(NULL,1)==1 && cleanCalls==0);
    for(unsigned n=0;n<3;++n){
        assert(lazy_setup(NULL,1)==CYD_TEST_PASS && owner);
        assert(lazy_step(NULL,1)==CYD_TEST_AGAIN);
        assert(lazy_step(NULL,1)==CYD_TEST_PASS);
        assert(lazy_teardown(NULL,1)==1 && owner==NULL);
    }
    mode=1;
    assert(lazy_setup(NULL,1)==CYD_TEST_FAIL && owner);
    assert(lazy_teardown(NULL,1)==1 && owner==NULL);
    mode=2;
    assert(lazy_setup(NULL,1)==CYD_TEST_PASS && owner);
    Fixture* retained=owner;
    assert(lazy_teardown(NULL,1)==0 && owner==retained);
    assert(lazy_setup(NULL,1)==CYD_TEST_FAIL && owner==retained);
    /* A real runner parks here; release only for the host fixture. */
    mode=0;
    assert(lazy_teardown(NULL,1)==1 && owner==NULL);
    assert(setupCalls==5 && stepCalls==6 && cleanCalls==6);
    puts("CYD lazy context zero-init, AGAIN, setup failure, cleanup park PASS");
}
