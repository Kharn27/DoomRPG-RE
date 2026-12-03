#pragma once
#include <stdint.h>
namespace LcdRegionAudit {
enum Cause { Display, Region, Lamp, Uac, EndMission, Modal, Debug, CauseCount };
enum { Width=160, Height=120, RowBytes=1280, FrameBytes=153600, Cap=1024 };
struct Sample {
    uint16_t dirty[3], unknown[3], runs, bandRuns, busy;
    uint32_t scanUs, lcdUs, totalUs;
};
// Observation only, never a proof of pixel identity.
struct Observer {
    uint32_t hash[Height], valid[4];
    uint32_t frames, paired, busyFrames, dirty[3], unknown[3], bandChanged[3],
             bandUnknown[3], runs, bandRuns, rowSaved, bandSaved, busySaved,
             scanUs, scanMax, lcdUs, totalUs, invalidations[CauseCount],
             regionBytes, lampBytes, regionWindows, lampWindows;
    void invalidate(Cause cause, unsigned top=0, unsigned height=Height, unsigned bytes=0) {
        if (frames>=Cap) return;
        ++invalidations[cause];
        if (cause==Region) { regionBytes+=bytes; ++regionWindows; }
        if (cause==Lamp) { lampBytes+=bytes; ++lampWindows; }
        if (top>=Height || height>Height-top) { top=0; height=Height; }
        for (unsigned y=top; y<top+height; ++y)
            valid[y/32]&=~(uint32_t(1)<<(y%32));
    }
    // Called only immediately before an unconditional full synchronous transfer.
    Sample observe(const uint16_t* fb, bool busy) {
        Sample s={}; s.busy=busy;
        bool prev=false;
        for (unsigned y=0;y<Height;++y) {
            uint32_t h=2166136261u;
            for (unsigned x=0;x<Width;++x) h=(h^fb[y*Width+x])*16777619u;
            const uint32_t bit=uint32_t(1)<<(y%32);
            const bool known=(valid[y/32]&bit)!=0;
            const bool changed=!known || hash[y]!=h;
            const unsigned b=y<20?0:y<100?1:2;
            if (!known) ++s.unknown[b];
            if (changed) {
                ++s.dirty[b];
                if (!prev) ++s.runs;
            }
            prev=changed; hash[y]=h; valid[y/32]|=bit;
        }
        prev=false;
        for(unsigned b=0;b<3;++b) {
            if(s.dirty[b] && !prev) ++s.bandRuns;
            prev=s.dirty[b]!=0;
        }
        return s;
    }
    void finish(const Sample& s) {
        if (frames>=Cap) return;
        ++frames;
        unsigned n=0,u=0,bandRows=0;
        for(unsigned b=0;b<3;++b) {
            dirty[b]+=s.dirty[b]; unknown[b]+=s.unknown[b];
            n+=s.dirty[b]; u+=s.unknown[b];
            if(s.dirty[b]) { ++bandChanged[b]; bandRows+=b==1?80:20; }
            if(s.unknown[b]) ++bandUnknown[b];
        }
        if(u==0) ++paired;
        const unsigned saved=(Height-n)*RowBytes;
        rowSaved+=saved; bandSaved+=(Height-bandRows)*RowBytes;
        if(s.busy) { ++busyFrames; busySaved+=saved; }
        runs+=s.runs; bandRuns+=s.bandRuns;
        scanUs+=s.scanUs; if(s.scanUs>scanMax) scanMax=s.scanUs;
        lcdUs+=s.lcdUs; totalUs+=s.totalUs;
    }
};
static_assert(sizeof(Observer)<=752,"bounded LCD observation RAM");
}
