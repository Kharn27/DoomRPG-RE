#pragma once
#include <stdint.h>
#include <stddef.h>
static inline uint32_t p7WorkerHash(const void* data,size_t n) {
    const uint8_t* p=(const uint8_t*)data;
    uint32_t h=2166136261U;
    while(n>=8U) {
        h=(h^p[0])*16777619U; h=(h^p[1])*16777619U;
        h=(h^p[2])*16777619U; h=(h^p[3])*16777619U;
        h=(h^p[4])*16777619U; h=(h^p[5])*16777619U;
        h=(h^p[6])*16777619U; h=(h^p[7])*16777619U;
        p+=8U; n-=8U;
    }
    while(n) { h=(h^*p++)*16777619U; --n; }
    return h;
}
static inline uint32_t p7WorkerReference(const void* data,size_t n) {
    const uint8_t* p=(const uint8_t*)data;
    uint32_t h=2166136261U;
    for(size_t i=0;i<n;++i) h=(h^p[i])*16777619U;
    return h;
}
