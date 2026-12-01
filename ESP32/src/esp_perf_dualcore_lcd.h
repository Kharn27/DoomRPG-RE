#pragma once
#include <stdint.h>

/* P7b: purely diagnostic, owner-only, no framebuffer data or task API. */
enum class P7LcdStage : unsigned { Setup, Expand, Push, Close, Count };
constexpr unsigned p7LcdStages=static_cast<unsigned>(P7LcdStage::Count);
struct P7LcdSample {
    uint32_t last, elapsed[p7LcdStages], idle0, ipc0;
    unsigned group;
};
struct P7LcdStats {
    uint64_t sum[p7LcdStages], idle0, ipc0;
    uint32_t count, maxTotal;
};
static inline void p7LcdMark(P7LcdSample& s,P7LcdStage stage,uint32_t now) {
    s.elapsed[static_cast<unsigned>(stage)]+=now-s.last; // micros() wrap safe
    s.last=now;
}
static inline void p7LcdAdd(P7LcdStats& a,const P7LcdSample& s,uint32_t idle0,uint32_t ipc0) {
    uint32_t total=0;
    for (unsigned i=0;i<p7LcdStages;++i) {
        a.sum[i]+=s.elapsed[i];
        total+=s.elapsed[i];
    }
    ++a.count;
    if (total>a.maxTotal) a.maxTotal=total;
    a.idle0+=uint32_t(idle0-s.idle0);
    a.ipc0+=uint32_t(ipc0-s.ipc0);
}
