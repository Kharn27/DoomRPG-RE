#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_crate_rng.h"
#include "esp_native_process_rng_owner.h"
#include <string.h>

static Random_t before;
static Random_t* owned;

int CydTestCrateRng_begin(void){
    Random_t* rng=EspNativeProcessRng_live();
    if(owned||!rng)return 0;
    before=*rng;
    owned=rng;
    memset(rng->randTable,2,sizeof rng->randTable);
    rng->nextRand=0;
    return 1;
}
int CydTestCrateRng_next(void){
    return owned&&owned==EspNativeProcessRng_live()?owned->nextRand:-1;
}
int CydTestCrateRng_exact(int next){
    unsigned i;
    if(next<0||next>=RANDTABLESIZE-1||CydTestCrateRng_next()!=next)return 0;
    for(i=0;i<RANDTABLESIZE;++i)if(owned->randTable[i]!=2U)return 0;
    return 1;
}
int CydTestCrateRng_restore(void){
    int exact;
    if(!owned||!CydTestCrateRng_exact(CydTestCrateRng_next()))return 0;
    *owned=before;
    exact=memcmp(owned,&before,sizeof before)==0;
    if(exact){owned=0;memset(&before,0,sizeof before);}
    return exact;
}
#endif
