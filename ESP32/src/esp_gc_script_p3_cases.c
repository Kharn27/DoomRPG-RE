/* Shared original-corpus cursor proof: test only, never dispatch game effects. */
#if defined(DOOMRPG_GC_SCRIPT_TEST) || (defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER)
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#define CURSOR_PREFIX "[CYDTEST] SCRIPT-CURSOR"
#else
#define CURSOR_PREFIX "[GC-SCRIPT-P3-CYD]"
#endif
#include <stdio.h>
#include <string.h>
#include "esp_map_control_flow.h"
#include "esp_map_script_cursor.h"
#include "esp_map_script_state.h"

#define CHECK(x) do { if (!(x)) { \
    printf(CURSOR_PREFIX " CHECK-FAIL line=%d\n", __LINE__); return 0; } } while (0)

static int census(uint8_t map, unsigned go, unsigned trigger, unsigned portal) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    unsigned counts[3] = {0,0,0};
    uint32_t i;
    CHECK(runtime != NULL);
    for (i=0;i<runtime->byteCodeCount;++i) {
        EspMapByteCode b;
        CHECK(EspMapRuntime_getByteCode(i,&b));
        if (b.id==1U) {
            EspMapGotoIntent g;
            CHECK(EspMapControlFlow_buildGoto(b.arg1,0,65536,&g));
            CHECK(g.angle==(map==8U?128U:64U) && g.exitFlags==240U &&
                  g.enterFlags==15U && g.transientX==g.destX-1 &&
                  g.transientY==g.destY &&
                  g.arrivalRunFlags==(map==8U?0x8000040fU:0x1000040fU));
            ++counts[0];
        } else if (b.id==3U) {
            EspMapTriggerIntent t;
            EspMapEventRef target;
            CHECK(EspMapControlFlow_buildTrigger(b.arg1,&t) && t.runFlags==0x100U &&
                  EspMapEvents_findByTile(t.tile,&target));
            CHECK((map==7U && target.index==4U && t.tile==116U) ||
                  (map==8U && target.index==0U && t.tile==41U));
            ++counts[1];
        } else if (b.id==38U) {
            CHECK(map==12U && b.arg1==0U);
            ++counts[2];
        }
    }
    CHECK(counts[0]==go && counts[1]==trigger && counts[2]==portal);
    printf(CURSOR_PREFIX " CORPUS map=%u goto=%u trigger=%u portal=%u cursorBytes=%u\n",
           (unsigned)map,go,trigger,portal,(unsigned)sizeof(EspMapScriptCursor));
    return 1;
}

/* Model ONLY the success/pause outcomes of these effects. The actual cursor
 * uses real descriptors, filter and mutable packed removed bits. No SHOW/HIDE,
 * audio, UI, position or portal effects are dispatched by this test. */
static int nested(uint16_t tile,uint8_t state,uint32_t flags,uint16_t parent,
                  uint8_t first,uint8_t triggerOffset,uint8_t last,
                  uint16_t child,uint8_t childCount,uint8_t pauseCount,
                  unsigned removedCount,int freezeChild) {
    EspMapScriptCursor cursor;
    EspMapScriptCursorStep step;
    EspMapScriptCursorStatus status;
    EspMapScriptStateSnapshot original, after;
    uint8_t parentNext=first, childNext=0, pauses=0, childStarted=0;
    unsigned removed=0, commands=0;
    CHECK(EspMapScriptState_snapshot(&original));
    CHECK(EspMapScriptState_setEventState(parent,state));
    CHECK(EspMapScriptState_setEventState(child,0));
    CHECK(EspMapScriptCursor_begin(&cursor,tile,0,flags,0));
    for (;;) {
        status=EspMapScriptCursor_next(&cursor,&step);
        if (status==ESP_MAP_SCRIPT_CURSOR_DONE) break;
        if (status==ESP_MAP_SCRIPT_CURSOR_PAUSED) {
            ++pauses;
            CHECK(pauses<=pauseCount);
            if (freezeChild && cursor.saved.descriptor.eventIndex==child)
                CHECK(EspMapScriptState_setEventState(child,1U));
            CHECK(EspMapScriptCursor_resume(&cursor,0));
            continue;
        }
        CHECK(status==ESP_MAP_SCRIPT_CURSOR_COMMAND);
        ++commands;
        CHECK(commands<=100U);
        if (step.eventIndex==parent) {
            CHECK(step.offset==parentNext && step.offset<=last);
            /* The first child pause is consumed in the nested invocation;
             * the parent suffix executes before the saved child resumes. */
            if (step.offset>triggerOffset)
                CHECK(childStarted && childNext==(freezeChild?1U:childCount));
            ++parentNext;
        } else {
            CHECK(step.eventIndex==child && step.offset==childNext &&
                  childNext<childCount && parentNext>triggerOffset);
            if (freezeChild && childNext>0U) CHECK(parentNext==(uint8_t)(last+1U));
            childStarted=1U;
            ++childNext;
        }
        if (step.command.arg2&0x200U) ++removed;
        CHECK(EspMapScriptCursor_finish(&cursor,
              (step.command.id==26U || step.command.id==8U || step.command.id==37U)?
              ESP_MAP_SCRIPT_CURSOR_PAUSE_HANDLED:ESP_MAP_SCRIPT_CURSOR_HANDLED,0,0));
    }
    CHECK(parentNext==(uint8_t)(last+1U) && childNext==childCount &&
          pauses==pauseCount && removed==removedCount &&
          commands==(unsigned)(last-first+1U+childCount));
    CHECK(EspMapScriptState_snapshot(&after));
    {
        unsigned n=0;
        uint32_t i;
        for (i=0;i<after.byteCodeCount;++i) {
            uint8_t b;
            CHECK(EspMapScriptState_isCommandRemoved(i,&b));
            n+=b;
        }
        CHECK(n==removedCount);
    }
    CHECK(EspMapScriptState_restore(&original) && EspMapScriptState_snapshot(&after) &&
          memcmp(&original,&after,sizeof(original))==0);
    printf(CURSOR_PREFIX " NESTED PASS parent=%u child=%u commands=%u pauses=%u removed=%u frozen=%s rollback=exact\n",
           (unsigned)parent,(unsigned)child,commands,(unsigned)pauses,removed,freezeChild?"yes":"no");
    return 1;
}

static int cinematic(uint16_t tile,uint8_t state,uint32_t flags,uint8_t first,
                     uint8_t last,unsigned expectedGoto,unsigned expectedWait,
                     unsigned expectedPortal) {
    EspMapScriptCursor cursor;
    EspMapScriptCursorStep step;
    EspMapScriptCursorStatus status;
    EspMapScriptStateSnapshot original, after;
    unsigned gotos=0,waits=0,portals=0,pauses=0,commands=0, adjacent=0;
    uint8_t next=first, pending=0;
    EspMapGotoIntent g;
    CHECK(EspMapScriptState_snapshot(&original));
    {
        EspMapEventRef ref;
        CHECK(EspMapEvents_findByTile(tile,&ref) &&
              EspMapScriptState_setEventState(ref.index,state));
    }
    CHECK(EspMapScriptCursor_begin(&cursor,tile,first,flags,0));
    for (;;) {
        status=EspMapScriptCursor_next(&cursor,&step);
        if (status==ESP_MAP_SCRIPT_CURSOR_DONE) break;
        if (status==ESP_MAP_SCRIPT_CURSOR_PAUSED) {
            ++pauses;
            pending=0;
            CHECK(pauses<64U && EspMapScriptCursor_resume(&cursor,0));
            continue;
        }
        CHECK(status==ESP_MAP_SCRIPT_CURSOR_COMMAND && step.offset==next++ && step.offset<=last);
        CHECK(++commands<=63U);
        if (step.command.id==1U) {
            CHECK(EspMapControlFlow_buildGoto(step.command.arg1,0,65536,&g));
            if (pending) ++adjacent;
            pending=1;
            ++gotos;
        } else if (step.command.id==37U) ++waits;
        else if (step.command.id==38U) {
            unsigned i;
            for (i=0;i<256U;++i)
                CHECK(EspMapControlFlow_portalInitialDelay(0x12340000U|i)==i%3U);
            ++portals;
        }
        CHECK(EspMapScriptCursor_finish(&cursor,
              (step.command.id==26U || step.command.id==8U || step.command.id==37U)?
              ESP_MAP_SCRIPT_CURSOR_PAUSE_HANDLED:ESP_MAP_SCRIPT_CURSOR_HANDLED,0,0));
    }
    CHECK(next==(uint8_t)(last+1U) && gotos==expectedGoto && waits==expectedWait &&
          portals==expectedPortal);
    if (tile==53U) CHECK(adjacent==1U && g.destX==480 && g.destY==1824);
    CHECK(EspMapScriptState_restore(&original) && EspMapScriptState_snapshot(&after) &&
          memcmp(&original,&after,sizeof(original))==0);
    printf(CURSOR_PREFIX " FLOW PASS tile=%u cmds=%u goto=%u wait=%u portal=%u pauses=%u replaced=%u rollback=exact\n",
           (unsigned)tile,commands,gotos,waits,portals,pauses,adjacent);
    return 1;
}
int EspGcScriptP3_cases(uint8_t map) {
    if (map==7U) return census(map,0,2,0) &&
        nested(292U,1U,0x2000040fU,36U,23U,24U,25U,4U,20U,7U,0U,1) &&
        nested(293U,1U,0x100U,37U,0U,0U,1U,4U,20U,7U,0U,1);
    if (map==8U) return census(map,15,1,0) &&
        nested(207U,0U,0x100U,15U,0U,19U,20U,0U,60U,1U,67U,0) &&
        cinematic(53U,0U,15U,0U,28U,14U,13U,0U) &&
        cinematic(882U,1U,15U,0U,11U,1U,4U,0U);
    if (map==12U) return census(map,45,0,1) &&
        cinematic(143U,0U,15U,0U,54U,22U,25U,0U) &&
        cinematic(688U,0U,0x100U,0U,9U,1U,1U,0U) &&
        cinematic(958U,0U,15U,0U,45U,22U,22U,0U) &&
        cinematic(622U,0U,0x100U,0U,20U,0U,5U,1U);
    return 0;
}
#endif
