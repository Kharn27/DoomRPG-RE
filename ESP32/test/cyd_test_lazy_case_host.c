/* Compile as C11 AND C++11; exercise the real lazy callback adapter. */
#include "cyd_test_lazy_case.h"
#include <assert.h>
typedef struct { unsigned marker; unsigned ticks; } Fixture;
static void* owner;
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
static void* failAlloc(void){return NULL;}
static void failDestroy(void* p){(void)p;assert(0);}
#ifdef __cplusplus
static unsigned constructed,destroyed;
struct Nontrivial {
    unsigned marker;
    Nontrivial():marker(99){++constructed;}
    ~Nontrivial(){++destroyed;}
};
static void* typedOwner;
static CydTestResult typedSetup(void* p,uint8_t id){assert(p==typedOwner&&static_cast<Nontrivial*>(p)->marker==99&&id==1);return CYD_TEST_PASS;}
static CydTestResult typedStep(void* p,uint8_t id){return typedSetup(p,id);}
static int typedClean(void* p,uint8_t id){return typedSetup(p,id)==CYD_TEST_PASS;}
CYD_TEST_LAZY_CALLBACKS(typed,Nontrivial,typedOwner,typedSetup,typedStep,typedClean)
#endif
int main(void){
    assert(owner==NULL && CydTestLazy_step(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_FAIL);
    assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(lazy),1)==1 && cleanCalls==0);
    for(unsigned n=0;n<3;++n){
        assert(CydTestLazy_setup(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_PASS && owner);
        assert(CydTestLazy_step(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_AGAIN);
        assert(CydTestLazy_step(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_PASS);
        assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(lazy),1)==1 && owner==NULL);
    }
    mode=1;
    assert(CydTestLazy_setup(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_FAIL && owner);
    assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(lazy),1)==1 && owner==NULL);
    mode=2;
    assert(CydTestLazy_setup(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_PASS && owner);
    Fixture* retained=(Fixture*)owner;
    assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(lazy),1)==0 && owner==retained);
    assert(CydTestLazy_setup(CYD_TEST_LAZY_CONTEXT(lazy),1)==CYD_TEST_FAIL && owner==retained);
    /* A real runner parks here; release only for the host fixture. */
    mode=0;
    assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(lazy),1)==1 && owner==NULL);
    assert(setupCalls==5 && stepCalls==6 && cleanCalls==6);
    const CydTestLazyOps failed={&owner,sizeof(Fixture),setup,step,clean,failAlloc,failDestroy};
    assert(CydTestLazy_setup((void*)&failed,1)==CYD_TEST_FAIL&&owner==NULL);
    assert(CydTestLazy_step((void*)&failed,1)==CYD_TEST_FAIL);
    assert(CydTestLazy_teardown((void*)&failed,1)==1&&setupCalls==5&&cleanCalls==6);
    assert(CydTestLazy_setup(NULL,1)==CYD_TEST_FAIL);
    assert(CydTestLazy_step(NULL,1)==CYD_TEST_FAIL);
    assert(CydTestLazy_teardown(NULL,1)==0);
#ifdef __cplusplus
    assert(CydTestLazy_setup(CYD_TEST_LAZY_CONTEXT(typed),1)==CYD_TEST_PASS&&constructed==1&&destroyed==0&&owner==NULL);
    assert(CydTestLazy_step(CYD_TEST_LAZY_CONTEXT(typed),1)==CYD_TEST_PASS);
    assert(CydTestLazy_teardown(CYD_TEST_LAZY_CONTEXT(typed),1)==1&&typedOwner==NULL&&destroyed==1);
#endif
    puts("CYD shared lazy executor: zero-init, typed destruction, AGAIN, allocation/setup failure, cleanup park PASS");
}
