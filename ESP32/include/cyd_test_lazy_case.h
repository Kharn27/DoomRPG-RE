#ifndef DOOMRPG_CYD_TEST_LAZY_CASE_H
#define DOOMRPG_CYD_TEST_LAZY_CASE_H
#include "cyd_test_runner.h"
#include <stddef.h>
#include <stdio.h>
#ifdef __cplusplus
#include <new>
#define CYD_LAZY_ALLOC(T) (new(std::nothrow) T{})
#define CYD_LAZY_FREE(P) delete (P)
#define CYD_LAZY_ASSERT(T) static_assert(sizeof(T)<=2048U,"bounded diagnostic context")
#else
#include <stdlib.h>
#define CYD_LAZY_ALLOC(T) ((T*)calloc(1,sizeof(T)))
#define CYD_LAZY_FREE(P) free(P)
#define CYD_LAZY_ASSERT(T) _Static_assert(sizeof(T)<=2048U,"bounded diagnostic context")
#endif
/* The runner serializes case lifetimes. Allocate before setup, retain across
 * cooperative AGAIN ticks, and free only after the actual teardown proves
 * that every owner is idle. No production code, guard or case oracle changes.
 * A failed allocation never invokes the underlying callbacks; the runner
 * still executes the common afterCase guard and reports SETUP FAIL.
 * A failed teardown retains the context for safety and the runner parks. */
#define CYD_TEST_LAZY_CALLBACKS(PREFIX,T,OWNER,SETUP,STEP,TEARDOWN) \
    CYD_LAZY_ASSERT(T); \
    static CydTestResult PREFIX##_setup(void* unused,uint8_t id) { \
        (void)unused; \
        if(OWNER)return CYD_TEST_FAIL; \
        OWNER=CYD_LAZY_ALLOC(T); \
        if(!OWNER){printf("[CYDTEST] CONTEXT-ALLOC FAIL case=%u bytes=%u\n",(unsigned)id,(unsigned)sizeof(T));return CYD_TEST_FAIL;} \
        return SETUP(OWNER,id); \
    } \
    static CydTestResult PREFIX##_step(void* unused,uint8_t id) { \
        (void)unused; \
        return OWNER?STEP(OWNER,id):CYD_TEST_FAIL; \
    } \
    static int PREFIX##_teardown(void* unused,uint8_t id) { \
        (void)unused; \
        if(!OWNER)return 1; \
        if(!TEARDOWN(OWNER,id))return 0; \
        CYD_LAZY_FREE(OWNER); OWNER=NULL; \
        return 1; \
    }
#endif
