#!/usr/bin/env python3
"""P3g: original 17 EV_CHANGESPRITE commands against actual C topology owner."""
import argparse
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ESP32/tools'))
from game_complete_script_p3_inventory import report, parse_pack, parse_bsp, name_hash, MAPS

EXPECTED={3:[(214,87)],7:[(34,17),(300,13)],
          8:list(zip(range(222,234),[307,318,346,319,331,308,320,321,333,343,330,281])),
          10:[(30,53),(54,137)]}
SHOW={34:117,300:323}

def bytes_c(name, raw):
    return 'static const uint8_t '+name+'[]={'+','.join(str(v) for v in raw)+'};\n'

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--pak',type=Path,required=True)
    raw=parser.parse_args().pak.read_bytes()
    report(raw)
    pack=parse_pack(raw)
    defs=pack[name_hash('entities.db')][2]
    fixtures=bytes_c('defs',defs)
    cases=[]
    for mid, expected in EXPECTED.items():
        crc,_,payload=pack[name_hash(MAPS[mid-1]+'.bsp')]
        events,sprites,_=parse_bsp(payload)
        eventraw=b''.join(struct.pack('<I',e['tile']|e['first']<<10|
                           len(e['commands'])<<19|e['state']<<25|e['flags']<<29)
                          for e in events)
        ordered=sorted(((c['global_index'],e,c) for e in events for c in e['commands']))
        coderaw=b''.join(struct.pack('<BII',c['opcode'],c['arg1'],c['arg2'])
                         for _,_,c in ordered)
        fixtures+=bytes_c(f'events{mid}',eventraw)+bytes_c(f'sprites{mid}',b''.join(sprites))+bytes_c(f'codes{mid}',coderaw)
        actual=[(g,e,c) for g,e,c in ordered if c['opcode']==34]
        assert [g for g,_,_ in actual]==[g for g,_ in expected]
        for (g,e,c),(_,idx) in zip(actual,expected):
            sprite=sprites[idx]
            info=sprite[2]|sprite[3]<<16|sprite[4]<<24
            assert (sprite[0]>>3)+(sprite[1]>>3)*32==c['arg1']&1023
            assert (c['arg1']>>13) in (17,18,19) and (c['arg1']>>10)&7==2
            show=SHOW.get(g) if mid==7 else None
            if show is not None:
                _,se,sc=ordered[show]
                assert sc['opcode']==7 and sc['arg1']&65535==idx and info&0x10000
                show_args=f'{se["tile"]}U,{sc["offset"]}U'
            else:
                assert not info&0x10000
                show_args='65535U,0U'
            cases.append(f'    LOAD({mid},0x{crc:08x}U); caseOne({e["tile"]}U,{c["offset"]}U,{idx}U,{c["arg1"]>>13}U,{show_args});')
    code=r'''
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_heap_caps.h"
'''
    code+=fixtures+r'''
static EspMapRuntimeView view;
const EspMapRuntimeView* EspMapRuntime_view(void) {return &view;}
int EspMapRuntime_getMapSprite(uint32_t i,EspMapSprite* out) {
    return EspMapRuntime_getMapSpriteBase(i,out); /* RC21 tests real projection */
}
void* heap_caps_malloc(size_t n,unsigned caps) {(void)caps;return malloc(n);}
void heap_caps_free(void* p) {free(p);}
int EspAssetPack_isOpen(void) {return 1;}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t off,void* out,size_t n) {
    if (!e || e->size!=sizeof(defs) || off>sizeof(defs) || n>sizeof(defs)-off) return 0;
    memcpy(out,defs+off,n);return 1;
}
static void load(const uint8_t* ev,size_t eb,const uint8_t* sp,size_t sb,
                 const uint8_t* bc,size_t cb,uint32_t crc) {
    EspAssetPackEntry entry={0};
    EspMapSpriteTopology_reset();
    memset(&view,0,sizeof(view));
    view.events=ev;view.eventBytes=eb;view.eventCount=eb/4U;
    view.mapSprites=sp;view.mapSpriteBytes=sb;view.mapSpriteCount=sb/5U;
    view.byteCodes=bc;view.byteCodeBytes=cb;view.byteCodeCount=cb/9U;
    view.arenaFNV1a=crc;view.sourceCrc32=crc;
    entry.size=sizeof(defs);
    assert(EspMapSpriteTopology_buildFromRuntime(&entry));
}
#define LOAD(m,crc) load(events##m,sizeof(events##m),sprites##m,sizeof(sprites##m),codes##m,sizeof(codes##m),crc)
static EspMapEventDescriptor eventAt(uint16_t tile) {
    EspMapEventRef ref;EspMapEventDescriptor desc;
    assert(EspMapEvents_findByTile(tile,&ref));
    assert(EspMapEvents_describe(&ref,&desc));return desc;
}
static void caseOne(uint16_t tile,uint8_t offset,uint16_t target,uint16_t graphic,
                    uint16_t showTile,uint8_t showOffset) {
    EspMapEventDescriptor desc=eventAt(tile);
    EspMapChangeSpriteTransaction tx,wrong,noop;
    EspMapSpriteTopologyMonsterSnapshot before,after,verify;
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    uint32_t fnv;
    uint16_t state,order;
    uint8_t type,sub,visual;
    if (showTile!=65535U) {
        EspMapShowResult show;
        EspMapEventDescriptor sd=eventAt(showTile);
        assert(EspMapSpriteTopology_prepareChangeSprite(&desc,offset,&noop));
        assert(noop.spriteIndex==ESP_MAP_SPRITE_TOPOLOGY_NO_SPRITE);
        assert(EspMapSpriteTopology_commitChangeSprite(&desc,offset,&noop));
        assert(EspMapSpriteTopology_rollbackChangeSprite(&noop));
        assert(EspMapSpriteTopology_applyShow(&sd,showOffset,&show)==ESP_MAP_SPRITE_TOPOLOGY_OK);
        assert(show.spriteIndex==target);
    }
    fnv=top->stateFNV1a;
    assert(EspMapSpriteTopology_snapshotMonsters(&before));
    assert(EspMapSpriteTopology_prepareChangeSprite(&desc,offset,&tx));
    assert(top->stateFNV1a==fnv && tx.spriteIndex==target);
    wrong=tx;wrong.linkAfter^=1U;
    assert(!EspMapSpriteTopology_commitChangeSprite(&desc,offset,&wrong));
    assert(top->stateFNV1a==fnv);
    assert(EspMapSpriteTopology_commitChangeSprite(&desc,offset,&tx));
    assert(!EspMapSpriteTopology_commitChangeSprite(&desc,offset,&tx));
    assert(EspMapSpriteTopology_getEntityBase(target,&type,&sub,&state,&order));
    assert(EspMapSpriteTopology_getVisualStateBase(target,&visual));
    assert(type==2U && sub==0U && visual==2U && !order &&
           !(state&ESP_MAP_SPRITE_TOPOLOGY_LINKED) &&
           (state>>ESP_MAP_SPRITE_TOPOLOGY_CORPSE_SHIFT)==graphic-16U);
    assert(EspMapSpriteTopology_snapshotMonsters(&after));
    assert(EspMapSpriteTopology_rollbackChangeSprite(&tx));
    assert(top->stateFNV1a==fnv);
    assert(EspMapSpriteTopology_snapshotMonsters(&verify));
    assert(!memcmp(&verify,&before,sizeof(before)));
    assert(EspMapSpriteTopology_restoreMonsterSnapshot(&after));
    assert(EspMapSpriteTopology_snapshotMonsters(&verify));
    assert(!memcmp(&verify,&after,sizeof(after)));
    assert(EspMapSpriteTopology_restoreMonsterSnapshot(&before));
    assert(top->stateFNV1a==fnv);
    printf("[GC-P3G-HOST] PASS event=%u offset=%u sprite=%u graphic=%u rollback+checkpoint=exact\n",desc.eventIndex,offset,target,graphic);
}
int main(void) {
'''+ '\n'.join(cases)+r'''
    EspMapSpriteTopology_reset();
    puts("[GC-P3G-HOST] PASS 17 original commands on four maps");
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as work:
        source=Path(work)/'fixture.c'
        binary=Path(work)/'p3g'
        source.write_text(code)
        src=ROOT/'ESP32/src'
        subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror',
                        '-ffunction-sections','-fdata-sections',
                        '-I'+str(ROOT/'ESP32/include'),'-I'+str(ROOT/'ESP32/test/host_include'),
                        str(source),*[str(src/f) for f in ('esp_map_access.c','esp_map_events.c','esp_map_sprite_topology.c')],
                        '-Wl,--gc-sections','-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)

if __name__=='__main__':
    main()
