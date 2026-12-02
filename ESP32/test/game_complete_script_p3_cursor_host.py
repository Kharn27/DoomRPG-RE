#!/usr/bin/env python3
"""Real original PAK numeric event fixtures; compile real native cursor/overlay."""
import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ESP32/tools'))
from game_complete_script_p3_inventory import report, parse_pack, parse_bsp, name_hash, MAPS, PROOF


def main():
    p=argparse.ArgumentParser()
    p.add_argument('--pak',type=Path,required=True)
    args=p.parse_args()
    raw=args.pak.read_bytes()
    report(raw)
    pack=parse_pack(raw)
    fixture=''
    for mid in (7,8,12):
        events,_,_=parse_bsp(pack[name_hash(MAPS[mid-1]+'.bsp')][2])
        ev=[]; codes={}
        for e in events:
            ev.append(e['tile'] | e['first']<<10 | len(e['commands'])<<19 |
                      e['state']<<25 | e['flags']<<29)
            for c in e['commands']:
                codes[c['global_index']]=(c['opcode'],c['arg1'],c['arg2'])
        fixture+=f'static const uint32_t events{mid}[]={{'+','.join(f'{v}U' for v in ev)+'};\n'
        fixture+=f'static const EspMapByteCode codes{mid}[]={{'+','.join(
            '{%dU,0x%08xU,0x%08xU}'%codes[i] for i in range(len(codes)))+'};\n'
    fixture+=r'''
#include <stdlib.h>
#include "esp_heap_caps.h"
void* heap_caps_malloc(size_t size, unsigned caps) { (void)caps; return malloc(size); }
void heap_caps_free(void* memory) { free(memory); }
static EspMapRuntimeView view;
static const uint32_t* events;
static const EspMapByteCode* codes;
const EspMapRuntimeView* EspMapRuntime_view(void) { return &view; }
int EspMapRuntime_getEvent(uint32_t i,uint32_t* out) {
    if (i>=view.eventCount || !out) return 0;
    *out=events[i]; return 1;
}
int EspMapRuntime_getByteCode(uint32_t i,EspMapByteCode* out) {
    if (i>=view.byteCodeCount || !out) return 0;
    *out=codes[i]; return 1;
}
static void load(const uint32_t* e,unsigned ne,const EspMapByteCode* c,unsigned nc,uint32_t crc) {
    EspMapScriptState_reset();
    events=e; codes=c;
    memset(&view,0,sizeof(view));
    view.eventCount=ne; view.byteCodeCount=nc;
    view.eventBytes=ne*4; view.byteCodeBytes=nc*9;
    view.events=(const uint8_t*)e; view.byteCodes=(const uint8_t*)c;
    view.arenaFNV1a=crc; view.sourceCrc32=crc;
    assert(EspMapScriptState_buildFromRuntime());
}
#define LOAD(m,crc) load(events##m,sizeof(events##m)/sizeof(events##m[0]),codes##m,sizeof(codes##m)/sizeof(codes##m[0]),crc)
extern int EspGcScriptP3_cases(uint8_t map);
extern int EspGcScriptP3_pose(uint8_t map,uint16_t tile,uint8_t angle,uint8_t loadMap);
static void faults(void) {
    /* event 0 -> 1 -> 0: exact cycle rejection before second dispatch.
     * Second source command marked REMOVE: outer bit must be delayed. */
    const uint32_t ev[]={1U|(2U<<19),2U|(2U<<10)|(1U<<19),3U|(3U<<10)|(1U<<19)};
    const EspMapByteCode bc[]={{3,2,0x300},{19,1,0x100},{3,1,0x100},{3,31,0x300}};
    EspMapScriptCursor c;
    EspMapScriptCursorStep s;
    uint8_t removed;
    load(ev,3,bc,4,0x1234);
    assert(EspMapScriptCursor_begin(&c,1,0,0x100,0));
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_COMMAND && s.eventIndex==0);
    assert(EspMapScriptCursor_finish(&c,ESP_MAP_SCRIPT_CURSOR_HANDLED,0,0));
    assert(EspMapScriptState_isCommandRemoved(0,&removed) && !removed);
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_COMMAND && s.eventIndex==1);
    assert(!EspMapScriptCursor_finish(&c,ESP_MAP_SCRIPT_CURSOR_HANDLED,0,0));
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_ERROR);
    assert(EspMapScriptState_isCommandRemoved(0,&removed) && !removed);
    assert(EspMapScriptCursor_begin(&c,1,0,0x100,0));
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_COMMAND);
    assert(EspMapScriptCursor_finish(&c,ESP_MAP_SCRIPT_CURSOR_HANDLED,0,1));
    assert(EspMapScriptState_isCommandRemoved(0,&removed) && removed);
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_COMMAND && s.offset==1);
    assert(EspMapScriptCursor_finish(&c,ESP_MAP_SCRIPT_CURSOR_UNHANDLED,0,0));
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_DONE);
    assert(EspMapScriptCursor_begin(&c,3,0,0x100,0));
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_COMMAND);
    assert(EspMapScriptCursor_finish(&c,ESP_MAP_SCRIPT_CURSOR_HANDLED,0,0));
    assert(EspMapScriptState_isCommandRemoved(3,&removed) && removed);
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_DONE);
    assert(EspMapScriptCursor_begin(&c,1,0,0x100,0));
    view.arenaFNV1a++;
    assert(EspMapScriptCursor_next(&c,&s)==ESP_MAP_SCRIPT_CURSOR_ERROR);
    EspMapScriptState_reset();
    puts("[GC-P3-CURSOR] PASS cycle, deferred remove, blocked/missing target, stale arena");
}
int main(void) {
    LOAD(7,0x867c5466); assert(EspGcScriptP3_cases(7));
    LOAD(8,0x2ab2d682); assert(EspGcScriptP3_cases(8)); assert(EspGcScriptP3_pose(8,0,128,9));
    LOAD(12,0x982c391d); assert(EspGcScriptP3_cases(12)); assert(EspGcScriptP3_pose(12,229,192,11));
    faults();
    puts("[GC-P3-CURSOR] PASS original corpus, packed script restore and fault cases");
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as work:
        source=Path(work)/'fixture.c'
        source.write_text('#include <assert.h>\n#include <stdio.h>\n#include <string.h>\n'
                          '#include "esp_map_script_cursor.h"\n#include "esp_map_script_state.h"\n'+fixture)
        binary=Path(work)/'cursor'
        src=ROOT/'ESP32/src'
        subprocess.run([os.environ.get('CC','cc'),'-std=c11','-O2','-Wall','-Wextra','-Werror',
                        '-DDOOMRPG_GC_SCRIPT_TEST=1','-ffunction-sections','-fdata-sections',
                        '-I'+str(ROOT/'ESP32/include'),'-I'+str(ROOT/'ESP32/test/host_include'),
                        str(source),*[str(src/f) for f in ('esp_map_script_cursor.c','esp_map_events.c',
                        'esp_map_event_filter.c','esp_map_script_state.c','esp_map_control_flow.c',
                        'esp_player_view_state.c','esp_gc_script_p3_cases.c','esp_gc_script_p3_pose.c',
                        'esp_native_gameplay_dispatch.c','esp_map_catalog.c')],
                        '-Wl,--gc-sections','-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)

if __name__=='__main__':
    main()
