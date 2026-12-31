#ifndef DOOMRPG_CYD_TEST_LAZY_CASE_H
#define DOOMRPG_CYD_TEST_LAZY_CASE_H
#include "cyd_test_runner.h"
#include <stddef.h>
#include <stdio.h>
#ifdef __cplusplus
#include <new>
extern "C" {
#endif
/* Immutable operation table; the only mutable field is the separately
 * owned void* slot. The runner serializes lifetimes, not owners. */
typedef struct CydTestLazyOps {
    void** owner;
    size_t bytes;
    CydTestResult (*setup)(void*,uint8_t);
    CydTestResult (*step)(void*,uint8_t);
    int (*teardown)(void*,uint8_t);
    void* (*create)(void);
    void (*destroy)(void*);
} CydTestLazyOps;
CydTestResult CydTestLazy_setup(void*,uint8_t);
CydTestResult CydTestLazy_step(void*,uint8_t);
int CydTestLazy_teardown(void*,uint8_t);
#ifdef __cplusplus
}
template<class T> static void* CydTestLazy_new(){return new(std::nothrow) T{};}
template<class T> static void CydTestLazy_delete(void* p){delete static_cast<T*>(p);}
#define CYD_LAZY_ALLOCATOR(T) CydTestLazy_new<T>, CydTestLazy_delete<T>
#define CYD_LAZY_ASSERT(T) static_assert(sizeof(T)<=2048U,"bounded diagnostic context")
#else
#define CYD_LAZY_ALLOCATOR(T) NULL, NULL
#define CYD_LAZY_ASSERT(T) _Static_assert(sizeof(T)<=2048U,"bounded diagnostic context")
#endif
/* A failed setup retains any allocated owner for mandatory teardown.
 * A failed teardown retains the owner and the runner parks UNSAFE.
 * C uses calloc/free; C++ retains exact value-init and typed destruction.
 * A suite's context is this read-only descriptor, never the app context. */
#define CYD_TEST_LAZY_CALLBACKS(PREFIX,T,OWNER,SETUP,STEP,TEARDOWN) \
    CYD_LAZY_ASSERT(T); \
    static const CydTestLazyOps PREFIX##_ops={&(OWNER),sizeof(T),SETUP,STEP,TEARDOWN,CYD_LAZY_ALLOCATOR(T)};
#define CYD_TEST_LAZY_CONTEXT(PREFIX) ((void*)&PREFIX##_ops)
#endif
