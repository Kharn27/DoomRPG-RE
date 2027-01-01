# RES60-P49 — nine diagnostic camera positions and repeatability sweep

CYD P48 e0dcb0129a892498c3638e98ff94d85b4dce033a log 261130-232728: 86 successful views, 70 turns, 10 position changes, 6 START/MENU/RELEASE, 14/20 combinations (P0/P1/P2 all angles, P3/P4 angle64 only). Same camera and full FNV per repeated pair; P0 matches P47, wrap and menu reset observed. All 86 frames heap8 103700/min85780 after first warm/largest57332, p33Mask e 6/f 80, edge added=0 all, no fail closed, no flash erase/write. CI 46489421502 failed Root-J2 historical P7 state inverse (P48 scalar), prior classic wall sprite count passed. P48 partial coverage, not complete material or CI PASS.

Add four diagonal offsets (+12,+12),(-12,+12),(+12,-12),(-12,-12) inside spawn tile, preserving P0..P4 offsets and original eye bias. 36 views, two opposite traversal orders, 144-byte transient hash array, no new heap/framebuffer/world mutation. A deliberate tap in central physical world rectangle x80..239 y65..174 starts synchronous bounded sweep (yield 20ms per view). Full framebuffer FNV captured on successful presentation; repeat mismatch fails closed and aborts sweep, restores caller position/turn without changing caller state, reports exact restoration. Ordinary manual turn and top plate remain unchanged except 9-position wrap. Root-J2 exact historical inverse recognizes P48 position scalar. Host navigation fixture checks all offsets, bounds, schedule, touch separation, HUD canaries and P0 parity. CI and CYD pending; no local build.

Test esp32-cyd-res60-inverted: START, tap center of screen once, allow automatic two-pass sweep; expect [RES60P49] SWEEP-PASS completed=72 matched=36 restored=1 exact=1. Then MENU and START, tap center again optionally. Inspect P46 added witnesses and 36 distinct camera/angle pairs; edge admission may remain zero. On mismatch or reject send log; no main merge.

## Material evidence

CYD P49 450c0c02f12a00512ccdb844253ddc95f022dd4e log 261130-235330: SWEEP-PASS completed=72 matched=36 restored=1 exact=1; 74 committed views total, 36 distinct camera/angle FNVs, 73 warm p33Mask=f / 1 cold e. Heap8 103700, min85780, largest57332; one START/MENU/RELEASE, zero flash erase/write. Edge added=1 at P5 angle0 and P7 angle64, twice each; P5 total draws=0, P7 total draws=5, per-edge painted pixels not yet witnessed. CI 46528194801 success. P48 coverage completed by P49.

Full-frame FNV table (columns turns 0/1/2/3 = native angles 64/128/192/0):

```c
    static const uint32_t p49Golden[9][4]={
        {0xf152bb4cU,0x61e5f810U,0x98bc0a05U,0xf36ff356U},
        {0xae9c3e79U,0x56ed9025U,0xba538f50U,0x6a13a3e0U},
        {0x2b8fc751U,0xe365f8e8U,0x697f61a1U,0xd1d28146U},
        {0x6f5d2d4aU,0xe273c2abU,0x4af3963bU,0xcdc717fcU},
        {0x1bca586cU,0x2349c355U,0xebb8c374U,0x6304bb5bU},
        {0x03acd3dfU,0x268eaa6eU,0xd802a08cU,0xa4a4b3d7U},
        {0x0bb90b49U,0x7f38dad6U,0xbfbd6b81U,0xfe81950dU},
        {0x0344908aU,0xf519450dU,0xdb875eeeU,0xe162d3dbU},
        {0xb49ceb4aU,0x6cc64481U,0xd674b4d0U,0xadd87122U},
    };
```
