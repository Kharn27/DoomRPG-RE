#ifndef DOOMRPG_ESP_LZ4_BLOCK_H
#define DOOMRPG_ESP_LZ4_BLOCK_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>
// Bounded raw LZ4 block, independent input/output, no dictionary or allocation.
// Caller supplies the exact decoded size. All lengths and offsets are checked
// before copying; no speculative overreads, unaligned word loads or wild copies.
namespace EspLz4Block {
inline bool length(const uint8_t*& src,const uint8_t* end,size_t& n,size_t limit){
    if(n==15U){
        unsigned x;
        do{
            if(src==end)return false;
            x=*src++;
            if(n>limit||x>limit-n)return false;
            n+=x;
        }while(x==255U);
    }
    return n<=limit;
}
inline bool decode(const uint8_t* src,size_t size,uint8_t* dst,size_t capacity){
    if(!src||!dst||!size||!capacity)return false;
    const uint8_t* end=src+size;
    size_t produced=0;
    while(src<end){
        const unsigned token=*src++;
        size_t lit=token>>4;
        if(!length(src,end,lit,capacity-produced)||lit>size_t(end-src))return false;
        memcpy(dst+produced,src,lit);src+=lit;produced+=lit;
        if(src==end)return produced==capacity;
        if(size_t(end-src)<2U||capacity-produced<4U)return false;
        const size_t offset=size_t(src[0])|(size_t(src[1])<<8);
        src+=2;
        if(!offset||offset>produced)return false;
        size_t match=token&15U;
        if(!length(src,end,match,capacity-produced-4U))return false;
        match+=4U;
        // Copy non-overlapping chunks, doubling the available repeated prefix
        // for overlapping matches. memcpy always receives disjoint ranges.
        uint8_t* out=dst+produced;
        size_t done=0,available=offset;
        while(done<match){
            const size_t n=match-done<available?match-done:available;
            memcpy(out+done,out+done-available,n);
            done+=n;
            available+=n;
        }
        produced+=match;
    }
    return false; // a block must finish with a literal sequence
}
}
#endif
