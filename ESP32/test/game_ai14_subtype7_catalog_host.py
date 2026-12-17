#!/usr/bin/env python3
"""Exercise real catalog, raw BSP decoder and topology builder on both PAKs."""
from pathlib import Path
import hashlib
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ESP32/tools'))
from game_complete_script_p3_inventory import PACK_SHA, MAPS, parse_pack, parse_bsp, name_hash
from game_ai14_subtype7_corpus import EXPECTED

def array(name,raw):
    return 'static const uint8_t '+name+'[]={'+','.join(str(v) for v in raw)+'};\n'

def run(raw,label):
    pack=parse_pack(raw)
    fixtures=array('defs',pack[name_hash('entities.db')][2])
    cases=[]
    parent_show=child_show=0
    for mid,name in enumerate(MAPS,1):
        crc,_,payload=pack[name_hash(name+'.bsp')]
        events,sprites,_=parse_bsp(payload)
        fixtures+=array(f'sprites{mid}',b''.join(sprites))
        expected=EXPECTED.get(name,())
        pairs={p for p,_,_,_ in expected}
        children={p+d for p in pairs for d in (1,2)}
        for e in events:
            for cmd in e['commands']:
                if cmd['opcode']==7:
                    target=cmd['arg1']&65535
                    parent_show+=target in pairs
                    child_show+=target in children
        recs=','.join('{'+f'{p},{k},0'+'}' for p,k,_,_ in expected) or '{0,0,0}'
        cases.append(f'    exercise(sprites{mid},sizeof(sprites{mid}),0x{crc:08x}U,{len(expected)}U,(const EspNativeSubtype7CatalogRecord[]){{{recs}}});')
    code=r'''
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_checkpoint.h"
#include "esp_heap_caps.h"
'''+fixtures+r'''
static EspMapRuntimeView view;
static unsigned projected,allocations,reads,parents,children;
const EspMapRuntimeView* EspMapRuntime_view(void) {return &view;}
int EspMapRuntime_getMapSprite(uint32_t i,EspMapSprite* out) {
    ++projected;
    return EspMapRuntime_getMapSpriteBase(i,out);
}
void* heap_caps_malloc(size_t n,unsigned caps) {(void)caps;++allocations;return malloc(n);}
void heap_caps_free(void* p) {free(p);}
int EspAssetPack_isOpen(void) {return 1;}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t off,void* out,size_t n) {
    ++reads;
    if (!e || e->size!=sizeof(defs) || off>sizeof(defs) || n>sizeof(defs)-off) return 0;
    memcpy(out,defs+off,n);return 1;
}
static unsigned checkpointCases;
static void exerciseCheckpoint(const EspNativeSubtype7Catalog* canonical) {
    static const uint8_t flags[]={0,1,3,5,7};
    EspNativeSubtype7Catalog image=*canonical,decoded,before;
    uint8_t data[ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES],bad[sizeof data];
    unsigned combinations=1;
    for (unsigned i=0;i<canonical->count;++i) combinations*=5U;
    for (unsigned n=0;n<combinations;++n) {
        unsigned k=n;
        for (unsigned i=0;i<image.count;++i) {
            image.records[i].flags=flags[k%5U];k/=5U;
        }
        assert(EspNativeSubtype7Checkpoint_encode(&image,data,sizeof data));
        assert(data[0]==(uint8_t)image.arenaFNV &&
               data[3]==(uint8_t)(image.arenaFNV>>24) &&
               data[4]==(uint8_t)image.spriteCount &&
               data[5]==(uint8_t)(image.spriteCount>>8) &&
               data[6]==image.count && !data[7]);
        for (unsigned i=0;i<image.count;++i) {
            const unsigned off=8U+i*4U;
            assert(data[off]==(uint8_t)image.records[i].parentSprite &&
                   data[off+1U]==(uint8_t)(image.records[i].parentSprite>>8) &&
                   data[off+2U]==image.records[i].parentDef &&
                   data[off+3U]==image.records[i].flags);
        }
        assert(EspNativeSubtype7Checkpoint_decode(data,sizeof data,canonical,&decoded));
        assert(!memcmp(&image,&decoded,sizeof image));
        ++checkpointCases;
    }
    before=decoded;
    for (unsigned n=0;n<sizeof data;++n)
        assert(!EspNativeSubtype7Checkpoint_decode(data,n,canonical,&decoded));
    assert(!EspNativeSubtype7Checkpoint_decode(data,sizeof data+1U,canonical,&decoded));
    for (unsigned i=0;i<sizeof data;++i) {
        /* High-bit corruption cannot be a legal flag or canonical identity. */
        memcpy(bad,data,sizeof data);bad[i]^=0x80U;
        assert(!EspNativeSubtype7Checkpoint_decode(bad,sizeof bad,canonical,&decoded));
        assert(!memcmp(&decoded,&before,sizeof decoded));
    }
    memset(bad,0xa5,sizeof bad);
    uint8_t saved[sizeof bad];memcpy(saved,bad,sizeof bad);
    assert(!EspNativeSubtype7Checkpoint_encode(&image,bad,sizeof bad-1U));
    assert(!memcmp(saved,bad,sizeof bad));
    if (image.count) {
        image.records[0].flags=2;
        assert(!EspNativeSubtype7Checkpoint_encode(&image,bad,sizeof bad));
        assert(!memcmp(saved,bad,sizeof bad));
    }
}
static unsigned queries,ownerCases;
static int occupied(void* ctx,uint16_t tile,uint16_t mask) {
    assert(mask==ESP_NATIVE_SUBTYPE7_OCCUPANCY_MASK && tile<1024U);
    ++queries;
    return *(const int*)ctx;
}
static void exerciseOwner(const EspNativeSubtype7Catalog* fresh) {
    EspNativeSubtype7Catalog old,after,check,bad;
    EspNativeSubtype7OwnerTransaction tx,wrong,repeat;
    const int freeWorld=0,blockedWorld=1;
    EspNativeSubtype7Owner_reset();
    assert(!EspNativeSubtype7Owner_snapshot(&old));
    assert(EspNativeSubtype7Owner_admit());
    assert(EspNativeSubtype7Owner_snapshot(&old));
    assert(!memcmp(&old,fresh,sizeof old));
    for (unsigned i=0;i<fresh->count;++i) {
        uint16_t parent=fresh->records[i].parentSprite;
        assert(!EspNativeSubtype7Owner_prepare(parent+1U,330,0,occupied,(void*)&freeWorld,&tx));
        assert(EspNativeSubtype7Owner_prepare(parent,330,0,occupied,(void*)&blockedWorld,&tx));
        assert(EspNativeSubtype7Owner_snapshot(&after) && !memcmp(&after,&old,sizeof old));
        wrong=tx;wrong.after.flags=1U;
        assert(!EspNativeSubtype7Owner_commit(&wrong));
        assert(!EspNativeSubtype7Owner_rollback(&tx));
        assert(EspNativeSubtype7Owner_commit(&tx));
        assert(!EspNativeSubtype7Owner_commit(&tx));
        assert(EspNativeSubtype7Owner_admit());
        assert(EspNativeSubtype7Owner_snapshot(&after));
        check=old;check.records[i].flags=7U;
        assert(!memcmp(&check,&after,sizeof after));
        assert(EspNativeSubtype7Owner_rollback(&tx));
        assert(!EspNativeSubtype7Owner_rollback(&tx));
        assert(EspNativeSubtype7Owner_snapshot(&check) && !memcmp(&check,&old,sizeof old));
        assert(!EspNativeSubtype7Owner_commit(&tx));
        assert(EspNativeSubtype7Owner_restore(&after));
        bad=after;bad.records[i].parentDef=bad.records[i].parentDef==38U?39U:38U;
        assert(!EspNativeSubtype7Owner_restore(&bad));
        bad=after;bad.records[i].flags=2;
        assert(!EspNativeSubtype7Owner_restore(&bad));
        queries=0;
        assert(EspNativeSubtype7Owner_prepare(parent,500,0,occupied,(void*)&freeWorld,&repeat));
        assert(!queries && !repeat.placement.consumeFirstDeath && repeat.after.flags==7U);
        assert(EspNativeSubtype7Owner_commit(&repeat));
        assert(EspNativeSubtype7Owner_snapshot(&check) && !memcmp(&check,&after,sizeof after));
        assert(EspNativeSubtype7Owner_restore(&old));
        assert(EspNativeSubtype7Owner_prepare(parent,330,0,occupied,(void*)&freeWorld,&tx));
        assert(tx.after.flags==1U);
        EspNativeSubtype7Owner_reset();
        assert(EspNativeSubtype7Owner_admit());
        assert(!EspNativeSubtype7Owner_commit(&tx)); /* same arena, new session */
        assert(EspNativeSubtype7Owner_snapshot(&check) && !memcmp(&check,&old,sizeof old));
        ++ownerCases;
    }
    view.arenaFNV1a^=1U;
    assert(!EspNativeSubtype7Owner_snapshot(&check) && !EspNativeSubtype7Owner_admit());
    view.arenaFNV1a^=1U;
    EspNativeSubtype7Owner_reset();
}
static void exercise(const uint8_t* sp,size_t sb,uint32_t crc,unsigned count,
                     const EspNativeSubtype7CatalogRecord* expected) {
    EspAssetPackEntry entry={0};
    EspMapSpriteTopology_reset();
    memset(&view,0,sizeof view);
    view.mapSprites=sp;view.mapSpriteBytes=sb;view.mapSpriteCount=sb/5U;
    view.arenaFNV1a=crc;view.sourceCrc32=crc;
    entry.size=sizeof defs;
    assert(EspMapSpriteTopology_buildFromRuntime(&entry));
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    const uint32_t fnv=top->stateFNV1a;
    const unsigned p=projected,a=allocations,r=reads;
    EspNativeSubtype7Catalog c,old,bad;
    memset(&c,0xa5,sizeof c);
    assert(EspNativeSubtype7Catalog_buildFromRuntime(&c));
    assert(c.arenaFNV==crc && c.spriteCount==sb/5U && c.count==count);
    assert(EspNativeSubtype7Catalog_valid(&c,crc));
    assert(!memcmp(c.records,expected,count*sizeof(*expected)));
    for (unsigned i=0;i<view.mapSpriteCount;++i) {
        EspNativeSubtype7PairState pair={99,100,38,7},before=pair;
        EspNativeSubtype7Role role=ESP_NATIVE_SUBTYPE7_ROLE_NONE;
        unsigned n=0;
        for (;n<count;++n) {
            unsigned parent=expected[n].parentSprite;
            if (i>=parent && i<=parent+2U) {
                role=(EspNativeSubtype7Role)(i-parent+1U);break;
            }
        }
        assert(EspNativeSubtype7Catalog_find(&c,crc,(uint16_t)i,&pair)==role);
        if (role==ESP_NATIVE_SUBTYPE7_ROLE_NONE) assert(!memcmp(&pair,&before,sizeof pair));
        else {
            assert(pair.parentSprite==expected[n].parentSprite && pair.parentDef==expected[n].parentDef &&
                   pair.arenaFNV==crc && !pair.flags);
            if (role==ESP_NATIVE_SUBTYPE7_ROLE_PARENT) ++parents; else ++children;
        }
    }
    old=c;
    view.arenaFNV1a^=1U; /* same sprite count, stale definition prefix */
    assert(!EspNativeSubtype7Catalog_buildFromRuntime(&c));
    assert(!memcmp(&old,&c,sizeof c));
    view.arenaFNV1a=crc;
    bad=c;bad.count=9;
    assert(!EspNativeSubtype7Catalog_valid(&bad,crc));
    bad=c;bad.records[c.count].flags=1;
    assert(!EspNativeSubtype7Catalog_valid(&bad,crc));
    if (count) {
        uint8_t* copy=malloc(sb);assert(copy);memcpy(copy,sp,sb);
        copy[(expected[0].parentSprite+1U)*5U+3U]^=1U;
        view.mapSprites=copy;
        assert(!EspNativeSubtype7Catalog_buildFromRuntime(&c));
        assert(!memcmp(&old,&c,sizeof c));
        view.mapSprites=sp;free(copy);
        bad=c;bad.records[0].flags=2;
        assert(!EspNativeSubtype7Catalog_valid(&bad,crc));
        if (count>1U) {
            bad=c;bad.records[1].parentSprite=bad.records[0].parentSprite+1U;
            assert(!EspNativeSubtype7Catalog_valid(&bad,crc));
        }
    }
    exerciseCheckpoint(&c);
    exerciseOwner(&c);
    assert(top->stateFNV1a==fnv && projected==p && allocations==a && reads==r);
}
int main(void) {
'''+ '\n'.join(cases)+r'''
    assert(parents==19U && children==38U && ownerCases==19U);
    printf("[SUBTYPE7-CHECKPOINT] PASS combinations=%u exact LE roundtrip; length, identity, flag and tail refusals\n",checkpointCases);
    puts("[SUBTYPE7-OWNER] PASS all 19 pairs; prepare/commit/undo, restore, repeat death, stale session, no world writes");
    EspMapSpriteTopology_reset();
    EspNativeSubtype7Catalog c={0};
    assert(!EspNativeSubtype7Catalog_buildFromRuntime(&c));
    puts("[SUBTYPE7-CATALOG] PASS maps=13 parents=19 children=38 real topology/raw decoder; stale arena, corrupt child, bounds, no projection/heap/SD");
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as work:
        source=Path(work)/'fixture.c'
        binary=Path(work)/'catalog'
        source.write_text(code)
        src=ROOT/'ESP32/src'
        subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror',
                        '-ffunction-sections','-fdata-sections',
                        '-I'+str(ROOT/'ESP32/include'),'-I'+str(ROOT/'ESP32/test/host_include'),
                        str(source),*[str(src/f) for f in ('esp_map_access.c','esp_map_events.c','esp_map_sprite_topology.c','esp_native_subtype7_catalog.c','esp_native_subtype7_owner.c','esp_native_subtype7_checkpoint.c')],
                        '-Wl,--gc-sections','-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)
    print(f'[SUBTYPE7-CATALOG] {label} direct EV_SHOW parent={parent_show} child={child_show}',flush=True)

if __name__=='__main__':
    original=Path(sys.argv[1]).read_bytes()
    assert hashlib.sha256(original).hexdigest()==PACK_SHA
    run(original,'original')
    run(Path(sys.argv[2]).read_bytes(),'shipped')
