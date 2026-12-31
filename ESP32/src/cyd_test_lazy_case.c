#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_lazy_case.h"
#include <stdlib.h>
static int valid(const CydTestLazyOps* q){
    return q&&q->owner&&q->bytes&&q->bytes<=2048U&&q->setup&&q->step&&q->teardown&&
        (!!q->create==!!q->destroy);
}
CydTestResult CydTestLazy_setup(void* context,uint8_t id){
    const CydTestLazyOps* q=(const CydTestLazyOps*)context;
    if(!valid(q)||*q->owner)return CYD_TEST_FAIL;
    *q->owner=q->create?q->create():calloc(1,q->bytes);
    if(!*q->owner){
        printf("[CYDTEST] CONTEXT-ALLOC FAIL case=%u bytes=%u\n",(unsigned)id,(unsigned)q->bytes);
        return CYD_TEST_FAIL;
    }
    return q->setup(*q->owner,id);
}
CydTestResult CydTestLazy_step(void* context,uint8_t id){
    const CydTestLazyOps* q=(const CydTestLazyOps*)context;
    return valid(q)&&*q->owner?q->step(*q->owner,id):CYD_TEST_FAIL;
}
int CydTestLazy_teardown(void* context,uint8_t id){
    const CydTestLazyOps* q=(const CydTestLazyOps*)context;
    if(!valid(q))return 0;
    if(!*q->owner)return 1;
    if(!q->teardown(*q->owner,id))return 0;
    if(q->destroy)q->destroy(*q->owner);
    else free(*q->owner);
    *q->owner=NULL;
    return 1;
}
#endif
