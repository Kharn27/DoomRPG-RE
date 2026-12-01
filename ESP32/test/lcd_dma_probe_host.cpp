#include "esp_lcd_dma_probe_core.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace EspLcdDmaCore;

struct Mock {
    const uint32_t* ptr = nullptr;
    unsigned len = 0, calls = 0, drains = 0, failQueue = 0, lateDrain = 0;
    std::vector<uint32_t> snapshot;
    std::vector<uint8_t> wire;
    bool queue(const uint32_t* p, unsigned bytes) {
        assert(!ptr && (reinterpret_cast<uintptr_t>(p)&3u)==0);
        assert(bytes == 1280 || bytes == 2560);
        ++calls;
        if (calls == failQueue) return false;
        ptr = p; len = bytes/4;
        snapshot.assign(p, p+len);
        return true;
    }
    bool drain() {
        assert(ptr && std::equal(snapshot.begin(), snapshot.end(), ptr));
        for (auto v : snapshot)
            for (unsigned b=0;b<4;++b) wire.push_back(static_cast<uint8_t>(v>>(8*b)));
        ptr=nullptr;
        return ++drains != lateDrain;
    }
};

int main() {
    uint16_t row[160];
    uint32_t guarded[322];
    guarded[0]=0x12345678; guarded[321]=0xabcdef01;
    for (unsigned base=0;base<65536;base+=160) {
        for (unsigned x=0;x<160;++x) row[x]=static_cast<uint16_t>(base+x);
        preparePair(row, guarded+1);
        for (unsigned x=0;x<160;++x) {
            const uint32_t c=row[x], v=guarded[x+1];
            assert((v&255)==(c>>8) && ((v>>8)&255)==(c&255));
            assert((v>>16)==(v&65535) && guarded[x+161]==v);
        }
        assert(guarded[0]==0x12345678 && guarded[321]==0xabcdef01);
    }
    std::vector<uint16_t> fb(19200);
    for (unsigned i=0;i<fb.size();++i) fb[i]=static_cast<uint16_t>(i*7919+(i/160)*17);
    const auto original=fb;
    uint32_t buffer[642];
    buffer[0]=0x11223344; buffer[641]=0xaabbccdd;
    for (Mode mode : {Mode::Batch2, Mode::Pipeline1}) {
        unsigned tick=0;
        auto clock=[&](){return ++tick;};
        Mock bus; Stats s;
        const unsigned expected=mode==Mode::Batch2?60:120;
        assert(run(bus,clock,fb.data(),buffer+1,mode,s));
        assert(!bus.ptr && bus.calls==expected && bus.drains==expected);
        assert(s.submitted==expected && s.completed==expected && s.bytes==153600);
        assert(s.overlapPrepareUs==(mode==Mode::Batch2?0:119));
        assert(s.prepareUs==expected && s.queueUs==expected && s.waitUs==expected);
        assert(bus.wire.size()==153600 && original==fb);
        unsigned i=0;
        for (unsigned y=0;y<240;++y) for (unsigned x=0;x<320;++x) {
            const uint16_t c=fb[(y/2)*160+x/2];
            assert(bus.wire[i++]==(c>>8)); assert(bus.wire[i++]==(c&255));
        }
        // Every possible accepted-descriptor failure boundary, not just first.
        for (unsigned fail=1;fail<=expected;++fail) {
            Mock q; q.failQueue=fail;
            assert(!run(q,clock,fb.data(),buffer+1,mode,s));
            assert(!q.ptr && s.submitted==fail-1 && s.completed==fail-1);
            Mock d; d.lateDrain=fail;
            assert(!run(d,clock,fb.data(),buffer+1,mode,s));
            assert(!d.ptr && s.submitted==fail && s.completed==fail);
        }
        // Real callback boundary: only the last accepted descriptor; no
        // skipped drain even when the caller's useful work reports failure.
        for (unsigned fail=0;fail<=expected;++fail) {
            Mock q; q.failQueue=fail; unsigned work=0;
            const bool ok=runWithWork(q,clock,fb.data(),buffer+1,mode,s,[&](){
                assert(q.ptr && q.calls==expected && q.drains==expected-1);
                ++work;
            });
            assert(ok==(fail==0) && work==(fail==0?1u:0u) && !q.ptr);
        }
        Mock late; late.lateDrain=expected; unsigned work=0;
        assert(!runWithWork(late,clock,fb.data(),buffer+1,mode,s,[&](){
            assert(late.ptr && late.calls==expected);
            ++work;
        }));
        assert(work==1 && !late.ptr && s.completed==expected);
        Mock invalid;
        assert(!run(invalid,clock,nullptr,buffer+1,mode,s));
        assert(!run(invalid,clock,fb.data(),nullptr,mode,s));
        assert(invalid.calls==0);
        assert(buffer[0]==0x11223344 && buffer[641]==0xaabbccdd);
    }
    assert(clockHz(80000000,0x1001)==40000000);
    assert(clockHz(80000000,0x80000000)==80000000);
    std::puts("LCD DMA P2 host PASS: all RGB565, both exact wire streams, immutable outstanding slot, all queue/drain failure boundaries and final-descriptor useful-work ownership");
}
