#!/usr/bin/env python3
"""Exercise real catalog, raw BSP decoder and topology builder on both PAKs."""
from pathlib import Path
import hashlib
import re
import struct
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ESP32/tools'))
from game_complete_script_p3_inventory import PACK_SHA, MAPS, parse_pack, parse_bsp, name_hash, entity_defs
from game_ai14_subtype7_corpus import EXPECTED

def array(name,raw):
    return 'static const uint8_t '+name+'[]={'+','.join(str(v) for v in raw)+'};\n'


def migration_validator_sources(work):
    # Compile actual private checksum and shape leaves separately.
    specs=(
        ("esp_native_gameplay_monster_state", "#define ENTITY_SUBTYPE_COUNT 14U\n",
         ("p1Health","p1MaxHealth","p1Armor","p1MaxArmor","fnvByte","fnv16","fnv32",
          "snapshotRecordsFNV","EspNativeGameplayMonsterState_snapshotShapeValid")),
        ("esp_native_gameplay_monster_activation_gate",
         "#define MONSTER_ACTIVATION_MAX_SPRITES ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES\n"
         "#define MONSTER_ACTIVATION_BYTES ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_BYTES\n"
         "#define MONSTER_ACTIVATION_MAX_ORDER ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER\n",
         ("activationSnapshotFNV","EspNativeGameplayMonsterActivation_snapshotShapeValid")),
    )
    files=[]
    for stem,defines,names in specs:
        source=(ROOT/'ESP32/src'/(stem+'.c')).read_text()
        header=stem.removesuffix('_gate')+'.h'
        blocks=[]
        for name in names:
            match=re.search(r"^(?:(?:static|inline) )?(?:int|uint8_t|uint16_t|uint32_t) "+re.escape(name)+r"\([^;{}]*\)\s*\{",source,re.M)
            assert match,name
            end=match.end();depth=1
            while depth:
                depth+=(source[end]=='{')-(source[end]=='}');end+=1
            blocks.append(source[match.start():end])
        path=Path(work)/(stem+'_shape.c')
        path.write_text('#include <stddef.h>\n#include <string.h>\n#include "'+header+'"\n'+defines+'\n'.join(blocks))
        files.append(str(path))
    return files

def raw_occupancy(sprites,lines,block,defs):
    # Independent raw corpus oracle: build the load-time line presence,
    # closed-line mask, source wall sentinel, and linked sprite mask.
    mask=0xff87
    def masked(t):
        return 0<=t<16 and bool(mask&(1<<t))
    line_present=set()
    line_block=set()
    sprite_block=set()
    for rec in lines:
        x1,y1,x2,y2=(v*8 for v in rec[:4])
        texture,flags=struct.unpack_from('<HI',rec,4)
        t=defs.get(305+texture,(-1,0))[0]
        if t<0:
            if not flags&24: continue
            t=9
        dx=dy=0
        n=3 if flags&8 else -3 if flags&16 else 0
        if flags&512: dx=n
        elif flags&256: dy=n
        x=(x1+x2)//2+dx; y=(y1+y2)//2+dy
        if flags&2048: y-=1
        elif flags&8192: x+=1
        elif flags&4096: y+=1
        elif flags&16384: x-=1
        assert 0<=x<2048 and 0<=y<2048
        tile=y//64*32+x//64
        line_present.add(tile)
        if not flags&64 and masked(t): line_block.add(tile)
    for rec in sprites:
        info=rec[2]|rec[3]<<16|rec[4]<<24
        if info&0x1010000: continue
        key=(info&511)+(305 if info&0x40000 else 0)
        t=defs.get(key,(-1,0))[0]
        if t<0 and info&0x20000: t=15 if key==216 else 14
        if not masked(t): continue
        x,y=rec[0]*8,rec[1]*8
        if info&0x200000: x-=64
        elif info&0x100000: y-=64
        elif info&0x80000: y+=32
        elif info&0x400000: x+=32
        assert 0<=x<2048 and 0<=y<2048
        sprite_block.add(y//64*32+x//64)
    wall={i for i in range(1024) if (block[i//4]>>(2*(i%4)))&1 and i not in line_present}
    line=wall|line_block
    return bytes(int(i in line) for i in range(1024)),bytes(int(i in line|sprite_block) for i in range(1024))

def run(raw,label):
    pack=parse_pack(raw)
    raw_defs=pack[name_hash('entities.db')][2]
    fixtures=array('defs',raw_defs)
    defs={k:v for k,v in entity_defs(raw_defs).items() if k<817}
    cases=[]
    parent_show=child_show=0
    for mid,name in enumerate(MAPS,1):
        crc,_,payload=pack[name_hash(name+'.bsp')]
        events,sprites,lines=parse_bsp(payload)
        fixtures+=array(f'sprites{mid}',b''.join(sprites))
        expected=EXPECTED.get(name,())
        block=payload[-2304:-2048]
        line_expected,world_expected=raw_occupancy(sprites,lines,block,defs)
        fixtures+=array(f'lines{mid}',b''.join(lines))+array(f'block{mid}',block)
        fixtures+=array(f'lineExpected{mid}',line_expected)+array(f'worldExpected{mid}',world_expected)
        pairs={p for p,_,_,_ in expected}
        children={p+d for p in pairs for d in (1,2)}
        for e in events:
            for cmd in e['commands']:
                if cmd['opcode']==7:
                    target=cmd['arg1']&65535
                    parent_show+=target in pairs
                    child_show+=target in children
        recs=','.join('{'+f'{p},{k},0'+'}' for p,k,_,_ in expected) or '{0,0,0}'
        cases.append(f'    exercise(sprites{mid},sizeof(sprites{mid}),lines{mid},sizeof(lines{mid}),block{mid},lineExpected{mid},worldExpected{mid},0x{crc:08x}U,{len(expected)}U,(const EspNativeSubtype7CatalogRecord[]){{{recs}}});')
    code=r'''
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_checkpoint.h"
#include "esp_native_subtype7_migration.h"
#include "esp_native_subtype7_compatibility.h"
#include "esp_native_subtype7_restore.h"
#include "esp_native_subtype7_topology_restore.h"
#include "esp_native_subtype7_spatial.h"
#include "esp_native_subtype7_world.h"
#include "esp_native_subtype7_birth_batch.h"
#include "esp_map_line_topology_query.h"
#include "esp_map_line_texture_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_heap_caps.h"
'''+fixtures+r'''
static EspMapRuntimeView view;
static unsigned projected,allocations,reads,parents,children;
const EspMapRuntimeView* EspMapRuntime_view(void) {return &view;}
int EspMapRuntime_isLoaded(void) {return view.mapSprites!=NULL;}
static EspNativeGameplayMonsterRecord fixtureMonsters[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
static EspNativeGameplayMonsterView fixtureMonsterView;
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {return &fixtureMonsterView;}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t i) {
    for(unsigned j=0;j<fixtureMonsterView.count;++j)
        if(fixtureMonsters[j].spriteIndex==i)return &fixtureMonsters[j];
    return NULL;
}
static int crateResident=1,renderDeadMask;
int EspNativeGameplayCrateState_applyMapSprite(uint32_t i,EspMapSprite* s) {(void)i;(void)s;return 1;}
int EspNativeGameplayPlayerResources_isConsumed(uint32_t i) {(void)i;return 0;}
int EspNativeGameplayMonsterAttackVisual_isPoseSprite(uint32_t i) {(void)i;return 0;}
int EspNativeGameplayMonsterMovementPublish_isProjected(uint16_t i) {(void)i;return 0;}
int EspMapSpriteTopology_getVisualState(uint32_t i,uint8_t* v) {
    return EspMapSpriteTopology_getVisualStateBase(i,v);
}
int FixtureSpriteOverlay(uint32_t i,EspMapSprite* out);
int EspNativeGameplayCrateState_isResident(void) {return crateResident;}
int EspNativeGameplayProjectionOverlay_getEntity(uint32_t i,uint8_t* t,uint8_t* st,uint16_t* link,uint16_t* order) {
    return EspMapSpriteTopology_getEntityBase(i,t,st,link,order);
}
int EspMapRuntime_getLine(uint32_t i,EspMapLine* out) {
    return EspMapRuntime_getLineBase(i,out);
}
int EspMapSpriteTopology_getEntity(uint32_t i,uint8_t* t,uint8_t* st,uint16_t* link,uint16_t* order) {
    int ok=EspMapSpriteTopology_getEntityBase(i,t,st,link,order);
    const EspNativeGameplayMonsterRecord* m=i<=UINT16_MAX?EspNativeGameplayMonsterState_find((uint16_t)i):NULL;
    if(ok && renderDeadMask && m && !m->alive) {
        *link&=(uint16_t)~(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE|
                         ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK);
        *order=0U;
    }
    return ok;
}
int EspMapRuntime_getMapSprite(uint32_t i,EspMapSprite* out) {
    ++projected;
    return EspMapRuntime_getMapSpriteBase(i,out);
}
void* heap_caps_malloc(size_t n,unsigned caps) {(void)caps;++allocations;return malloc(n);}
void* heap_caps_realloc(void* p,size_t n,unsigned caps) {(void)caps;++allocations;return realloc(p,n);}
void heap_caps_free(void* p) {free(p);}
int EspAssetPack_isOpen(void) {return 1;}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t off,void* out,size_t n) {
    ++reads;
    if (!e || e->size!=sizeof(defs) || off>sizeof(defs) || n>sizeof(defs)-off) return 0;
    memcpy(out,defs+off,n);return 1;
}

static uint32_t migrationFNV(uint32_t h,const void* bytes,size_t n) {
    const uint8_t* p=bytes;
    while(n--) {h^=*p++;h*=16777619U;}
    return h;
}
static void sealMigration(EspNativeGameplayMonsterStateSnapshot* m,
    EspMapSpriteTopologyMonsterSnapshot* t,
    EspNativeGameplayMonsterPositionSnapshot* p,
    EspNativeGameplayMonsterActivationSnapshot* a) {
    m->stateFNV1a=migrationFNV(2166136261U,m->records,m->count*sizeof(m->records[0]));
    p->stateFNV1a=migrationFNV(2166136261U,p->records,p->count*sizeof(p->records[0]));
    uint32_t h=2166136261U;
    for(unsigned i=0;i<t->count;++i) h=migrationFNV(h,&t->records[i],7U);
    t->stateFNV1a=migrationFNV(h,&t->nextLinkOrder,2U);
    h=migrationFNV(2166136261U,a->activeBits,sizeof a->activeBits);
    h=migrationFNV(h,a->activeOrder,2U*a->activeOrderCount);
    h=migrationFNV(h,&a->activatedCount,2U);
    a->stateFNV1a=migrationFNV(h,&a->activeOrderCount,1U);
}

static unsigned compatibilityAccept,compatibilityRefuse;
typedef struct {
    uint32_t arena;
    EspNativeSubtype7LifeFacts rows[1024];
    unsigned reads, lateRefusals;
    uint16_t rejectSprite;
    uint8_t rejectWhenVisible;
} CompatibilityFacts;
static int readLife(void* context,uint32_t arena,uint16_t sprite,EspNativeSubtype7LifeFacts* out) {
    CompatibilityFacts* f=context;
    if(arena!=f->arena || sprite>=1024U || !out) return 0;
    ++f->reads;
    if(f->rejectWhenVisible && sprite==f->rejectSprite) {
        uint8_t visual;
        assert(EspMapSpriteTopology_getVisualStateBase(sprite,&visual));
        if(!(visual&0x80U)) {++f->lateRefusals;return 0;}
    }
    *out=f->rows[sprite];return 1;
}

static unsigned restoreAccept,restoreRefuse;
static void checkRestoreImage(const EspNativeSubtype7Catalog* expected) {
    EspNativeSubtype7Catalog actual;
    assert(EspNativeSubtype7Owner_snapshot(&actual));
    assert(!memcmp(&actual,expected,sizeof actual));
}
static void exerciseRestore(const EspNativeSubtype7Catalog* c,
    EspNativeGameplayMonsterStateSnapshot* m,EspMapSpriteTopologyMonsterSnapshot* t,
    EspNativeGameplayMonsterPositionSnapshot* p,EspNativeGameplayMonsterActivationSnapshot* a,
    CompatibilityFacts* facts) {
    EspNativeSubtype7Catalog image=*c,bad;
    EspNativeSubtype7RestorePlan plan,other,sentinel,wrong;
    uint8_t payload[ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES],changed[sizeof payload];
    memset(&sentinel,0xa5,sizeof sentinel);plan=sentinel;
    EspNativeSubtype7RestoreInput input={ESP_NATIVE_SUBTYPE7_RESTORE_CHECKPOINT,0,
        ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,payload,sizeof payload,m,t,p,a,
        facts?readLife:NULL,facts};
    EspNativeSubtype7Owner_reset();
    assert(EspNativeSubtype7Checkpoint_encode(&image,payload,sizeof payload));
    assert(!EspNativeSubtype7Restore_prepare(&input,&plan));
    assert(!memcmp(&plan,&sentinel,sizeof plan));++restoreRefuse;
    assert(EspNativeSubtype7Owner_admit());checkRestoreImage(c);
    /* Mixed multi-pair catalog, including blocked births and a resurrected
     * parent, restored in a single owner publication. */
    static const uint8_t flags[]={7,3,5,1,0};
    for(unsigned i=0;i<c->count;++i) {
        image.records[i].flags=flags[i%5U];
        for(unsigned role=1;role<=2U;++role)
            facts->rows[c->records[i].parentSprite+role].entityGib=
                (uint8_t)((image.records[i].flags&(1U<<role))!=0U);
    }
    assert(EspNativeSubtype7Checkpoint_encode(&image,payload,sizeof payload));
    assert(EspNativeSubtype7Restore_prepare(&input,&plan));++restoreAccept;
    assert(EspNativeSubtype7Restore_prepare(&input,&other));++restoreAccept;
    checkRestoreImage(c);
#define FAIL_COMMIT(q) do {assert(!EspNativeSubtype7Restore_commit(&input,q));checkRestoreImage(c);++restoreRefuse;} while(0)
    assert(!EspNativeSubtype7Restore_rollback(&plan));++restoreRefuse;
    wrong=plan;wrong.owner.seal^=1U;FAIL_COMMIT(&wrong);
    wrong=plan;wrong.owner.before.arenaFNV^=1U;FAIL_COMMIT(&wrong);
    memcpy(changed,payload,sizeof changed);changed[0]^=1U;
    input.payload=changed;FAIL_COMMIT(&plan);
    input.payload=payload;
    input.payloadBytes--;FAIL_COMMIT(&plan);input.payloadBytes++;
    input.historicalVersion=12;FAIL_COMMIT(&plan);input.historicalVersion=0;
    if(c->count) {
        bad=image;bad.records[0].flags=1;
        assert(EspNativeSubtype7Checkpoint_encode(&bad,changed,sizeof changed));
        input.payload=changed;FAIL_COMMIT(&plan);input.payload=payload;
        facts->arena^=1U;FAIL_COMMIT(&plan);
        other=sentinel;assert(!EspNativeSubtype7Restore_prepare(&input,&other));
        assert(!memcmp(&other,&sentinel,sizeof other));++restoreRefuse;
        facts->arena^=1U;
        assert(EspNativeSubtype7Restore_prepare(&input,&other));++restoreAccept;
        /* A structurally valid but contradictory checkpoint at commit. */
        const unsigned sprite=c->records[0].parentSprite+1U;
        facts->rows[sprite].entityGib^=1U;FAIL_COMMIT(&plan);
        facts->rows[sprite].entityGib^=1U;
    }
    assert(EspNativeSubtype7Restore_commit(&input,&plan));++restoreAccept;
    checkRestoreImage(&image);
    assert(!EspNativeSubtype7Restore_commit(&input,&plan));++restoreRefuse;
    assert(!EspNativeSubtype7Restore_commit(&input,&other));++restoreRefuse;
    wrong=plan;wrong.owner.before.records[0].flags^=1U;
    assert(!EspNativeSubtype7Restore_rollback(&wrong));++restoreRefuse;
    checkRestoreImage(&image);
    /* Late coordinator refusal: other owners can be in inverse publication,
     * so undo must not depend on the borrowed provider remaining available. */
    if(facts) facts->arena^=1U;
    assert(EspNativeSubtype7Restore_rollback(&plan));++restoreAccept;
    if(facts) facts->arena^=1U;
    checkRestoreImage(c);
    assert(!EspNativeSubtype7Restore_rollback(&plan));++restoreRefuse;
    FAIL_COMMIT(&plan);
    assert(EspNativeSubtype7Restore_prepare(&input,&plan));++restoreAccept;
    assert(EspNativeSubtype7Owner_restore(c)); /* identical image, new revision */
    FAIL_COMMIT(&plan);
    assert(EspNativeSubtype7Restore_prepare(&input,&plan));++restoreAccept;
    EspNativeSubtype7Owner_reset();assert(EspNativeSubtype7Owner_admit());
    FAIL_COMMIT(&plan);
    assert(EspNativeSubtype7Restore_prepare(&input,&plan));++restoreAccept;
    assert(EspNativeSubtype7Restore_commit(&input,&plan));++restoreAccept;
    assert(EspNativeSubtype7Owner_restore(&image)); /* exact image but stale undo */
    assert(!EspNativeSubtype7Restore_rollback(&plan));++restoreRefuse;
    checkRestoreImage(&image);
    /* Historic migration has a separate evidence path. It can replace an
     * already consumed resident catalog in a legitimate LOAD transaction;
     * rollback returns that exact prior image, not all-zero defaults. */
    EspNativeSubtype7RestoreInput historic={ESP_NATIVE_SUBTYPE7_RESTORE_HISTORICAL,12,
        ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,NULL,0,m,t,p,a,NULL,NULL};
    assert(EspNativeSubtype7Restore_prepare(&historic,&plan));++restoreAccept;
    if(c->count) {
        historic.history=ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN;
        assert(!EspNativeSubtype7Restore_commit(&historic,&plan));++restoreRefuse;
        historic.history=ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED;
    }
    checkRestoreImage(&image);
    assert(EspNativeSubtype7Restore_commit(&historic,&plan));++restoreAccept;
    checkRestoreImage(c);
    assert(EspNativeSubtype7Restore_rollback(&plan));++restoreAccept;
    checkRestoreImage(&image);
    /* Restore token invalidated by same-map teardown even after commit. */
    assert(EspNativeSubtype7Restore_prepare(&historic,&plan));++restoreAccept;
    assert(EspNativeSubtype7Restore_commit(&historic,&plan));++restoreAccept;
    EspNativeSubtype7Owner_reset();assert(EspNativeSubtype7Owner_admit());
    assert(!EspNativeSubtype7Restore_rollback(&plan));++restoreRefuse;
    checkRestoreImage(c);
    EspNativeSubtype7Owner_reset();
    if(facts) for(unsigned i=0;i<c->count;++i)
        for(unsigned role=1;role<=2U;++role) facts->rows[c->records[i].parentSprite+role].entityGib=0;
#undef FAIL_COMMIT
}


static unsigned jointAccept,jointRefuse,jointLate;
static void exerciseJoint(const EspNativeSubtype7Catalog* c,
    EspNativeGameplayMonsterStateSnapshot* m,EspMapSpriteTopologyMonsterSnapshot* t,
    EspNativeGameplayMonsterPositionSnapshot* p,EspNativeGameplayMonsterActivationSnapshot* a,
    CompatibilityFacts* facts) {
    EspNativeSubtype7TopologyJournal journal;
    EspMapSpriteTopologyMonsterSnapshot before,after,scratch,wrong;
    EspNativeSubtype7Catalog image=*c;
    uint8_t payload[ESP_NATIVE_SUBTYPE7_CHECKPOINT_BYTES];
    assert(c->count && facts);
    assert(EspMapSpriteTopology_snapshotMonsters(&before));
    assert(!memcmp(&before,t,sizeof before));
    after=before;
    const uint16_t child=(uint16_t)(c->records[0].parentSprite+1U);
    unsigned ti=0;
    while(ti<after.count && after.records[ti].spriteIndex!=child) ++ti;
    assert(ti<after.count && (after.records[ti].visualState&0x80U));
    after.records[ti].visualState&=(uint8_t)~0x80U;
    /* A real topology visual mutation, not renderer projection or a claim
     * that the future spawn placement/occupancy has already been published. */
    sealMigration(m,&after,p,a);
    assert(EspMapSpriteTopology_monsterSnapshotShapeValid(&after,c->arenaFNV));
    image.records[0].flags=1U;
    assert(EspNativeSubtype7Checkpoint_encode(&image,payload,sizeof payload));
    EspNativeSubtype7RestoreInput input={ESP_NATIVE_SUBTYPE7_RESTORE_CHECKPOINT,0,
        ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,payload,sizeof payload,m,&after,p,a,readLife,facts};
    EspNativeSubtype7Owner_reset();assert(EspNativeSubtype7Owner_admit());
#define CHECK_BOTH(b,top) do {checkRestoreImage(b);assert(EspMapSpriteTopology_snapshotMonsters(&scratch));assert(!memcmp(&scratch,top,sizeof scratch));} while(0)
    CHECK_BOTH(c,&before);
    wrong=after;wrong.stateFNV1a^=1U;input.topology=&wrong;
    assert(EspNativeSubtype7TopologyRestore_publish(&input,&journal,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(c,&before);input.topology=&after;
    /* A valid but incomplete old-scope snapshot cannot be used here. */
    wrong=after;memset(&wrong.records[--wrong.count],0,sizeof wrong.records[0]);
    sealMigration(m,&wrong,p,a);input.topology=&wrong;
    assert(EspNativeSubtype7TopologyRestore_publish(&input,&journal,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(c,&before);input.topology=&after;
    /* Inject refusal only after the actual native topology is visible.
     * Prepare reads the candidate while the live sprite is still hidden. */
    facts->rejectWhenVisible=1U;facts->rejectSprite=child;
    assert(EspNativeSubtype7TopologyRestore_publish(&input,&journal,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
    assert(facts->lateRefusals==1U);++jointLate;++jointRefuse;
    CHECK_BOTH(c,&before);facts->rejectWhenVisible=0;
    assert(EspNativeSubtype7TopologyRestore_publish(&input,&journal,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);++jointAccept;
    CHECK_BOTH(&image,&after);
    assert(EspNativeSubtype7TopologyRestore_undo(&journal,&before,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(&image,&after);
    /* Detect a real intervening topology change before inverse writes. */
    assert(EspMapSpriteTopology_restoreMonsterSnapshot(&before));
    assert(EspNativeSubtype7TopologyRestore_undo(&journal,&after,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(&image,&before);
    assert(EspMapSpriteTopology_restoreMonsterSnapshot(&after));
    facts->arena^=1U; /* undo must not depend on lifecycle provider */
    assert(EspNativeSubtype7TopologyRestore_undo(&journal,&after,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);++jointAccept;
    facts->arena^=1U;CHECK_BOTH(c,&before);
    assert(EspNativeSubtype7TopologyRestore_undo(&journal,&after,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(c,&before);
    assert(EspNativeSubtype7TopologyRestore_publish(&input,&journal,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);++jointAccept;
    assert(EspNativeSubtype7Owner_restore(&image)); /* exact bytes, stale receipt */
    assert(EspNativeSubtype7TopologyRestore_undo(&journal,&after,&scratch)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);++jointRefuse;
    CHECK_BOTH(&image,&after);
    assert(EspMapSpriteTopology_restoreMonsterSnapshot(&before));
    EspNativeSubtype7Owner_reset();
#undef CHECK_BOTH
}

static void exerciseCompatibility(const EspNativeSubtype7Catalog* c,
    EspNativeGameplayMonsterStateSnapshot* m,EspMapSpriteTopologyMonsterSnapshot* t,
    EspNativeGameplayMonsterPositionSnapshot* p,EspNativeGameplayMonsterActivationSnapshot* a) {
    CompatibilityFacts facts={0};facts.arena=c->arenaFNV;
    EspNativeSubtype7Catalog image=*c;
    for(unsigned i=0;i<c->count;++i) for(unsigned role=0;role<3U;++role) {
        const unsigned sprite=c->records[i].parentSprite+role;
        facts.rows[sprite]=(EspNativeSubtype7LifeFacts){ESP_NATIVE_SUBTYPE7_FATE_LIVE,0,0,1,0,1};
    }
#define COMP() EspNativeSubtype7Compatibility_validate(&image,m,t,p,a,readLife,&facts)
#define ACCEPT() do {assert(COMP());++compatibilityAccept;} while(0)
#define REJECT() do {assert(!COMP());++compatibilityRefuse;} while(0)
    ACCEPT();
    static const uint8_t flags[]={0,1,3,5,7};
    for(unsigned i=0;i<c->count;++i) {
        unsigned parent=c->records[i].parentSprite;
        for(unsigned n=0;n<sizeof flags;++n) {
            image.records[i].flags=flags[n];
            EspNativeSubtype7PairState pair={c->arenaFNV,(uint16_t)parent,c->records[i].parentDef,flags[n]};
            assert(EspNativeSubtype7Compatibility_classify(&pair,c->arenaFNV,(uint16_t)parent)==ESP_NATIVE_SUBTYPE7_MEMBER_PARENT);
            assert(EspNativeSubtype7Compatibility_classify(&pair,c->arenaFNV,(uint16_t)(parent+3U))==ESP_NATIVE_SUBTYPE7_MEMBER_INVALID);
            assert(EspNativeSubtype7Compatibility_classify(&pair,c->arenaFNV^1U,(uint16_t)parent)==ESP_NATIVE_SUBTYPE7_MEMBER_INVALID);
            for(unsigned role=1;role<=2U;++role) {
                const unsigned sprite=parent+role;
                const EspNativeSubtype7Member expected=!flags[n]?ESP_NATIVE_SUBTYPE7_MEMBER_DORMANT:
                    ((flags[n]&(1U<<role))?ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED:ESP_NATIVE_SUBTYPE7_MEMBER_BORN);
                assert(EspNativeSubtype7Compatibility_classify(&pair,c->arenaFNV,(uint16_t)sprite)==expected);
                facts.rows[sprite].entityGib=(uint8_t)(expected==ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED);
            }
            /* Parent after resurrection is allowed for every consumed flag;
             * the checkpoint's history, not visibility, identifies births. */
            ACCEPT();
            for(unsigned role=0;role<3U;++role) {
                const unsigned sprite=parent+role;
                unsigned mi=0,ti=0;
                while(mi<m->count && m->records[mi].spriteIndex!=sprite) ++mi;
                while(ti<t->count && t->records[ti].spriteIndex!=sprite) ++ti;
                assert(mi<m->count && ti<t->count);
                EspNativeSubtype7LifeFacts old=facts.rows[sprite];
                EspMapSpriteTopologyMonsterRecord oldTop=t->records[ti];
                const EspNativeSubtype7Member kind=EspNativeSubtype7Compatibility_classify(&pair,c->arenaFNV,(uint16_t)sprite);
                facts.rows[sprite].inactive=0;REJECT();facts.rows[sprite]=old;
                facts.rows[sprite].fate=0;REJECT();facts.rows[sprite]=old;
                if(kind==ESP_NATIVE_SUBTYPE7_MEMBER_DORMANT || kind==ESP_NATIVE_SUBTYPE7_MEMBER_BLOCKED) {
                    facts.rows[sprite].entityGib^=1;REJECT();facts.rows[sprite]=old;
                    facts.rows[sprite].active=1;facts.rows[sprite].inactive=0;REJECT();facts.rows[sprite]=old;
                    facts.rows[sprite].reserved=1;REJECT();facts.rows[sprite]=old;
                    facts.rows[sprite].dropAvailable=0;REJECT();facts.rows[sprite]=old;
                    t->records[ti].visualState^=0x80U;sealMigration(m,t,p,a);REJECT();
                    t->records[ti]=oldTop;
                }
                /* Independent real MonsterState + topology snapshot changes:
                 * corpse and gib are permitted only after an admitted birth
                 * or consumed parent death. A reserved corpse is not a raise. */
                m->records[mi].alive=0;
                t->records[ti].linkState&=(uint16_t)~(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE);
                t->records[ti].linkOrder=0;
                facts.rows[sprite]=(EspNativeSubtype7LifeFacts){ESP_NATIVE_SUBTYPE7_FATE_CORPSE,0,0,1,1,0};
                sealMigration(m,t,p,a);
                const int mayDie=kind==ESP_NATIVE_SUBTYPE7_MEMBER_BORN ||
                    (kind==ESP_NATIVE_SUBTYPE7_MEMBER_PARENT && flags[n]);
                if(mayDie) ACCEPT();else REJECT();
                facts.rows[sprite].fate=ESP_NATIVE_SUBTYPE7_FATE_HIDDEN_DEATH;
                facts.rows[sprite].entityGib=1;
                if(mayDie) ACCEPT();else REJECT();
                facts.rows[sprite].entityGib=0;REJECT();
                m->records[mi].alive=1;t->records[ti]=oldTop;facts.rows[sprite]=old;
                sealMigration(m,t,p,a);
                ACCEPT();
            }
        }
        image.records[i].flags=0;
        facts.rows[parent+1U].entityGib=facts.rows[parent+2U].entityGib=0;
    }
    image.records[0].flags=2;REJECT();image=*c;
    image.records[0].parentDef=(uint8_t)(image.records[0].parentDef==38U?39U:38U);REJECT();image=*c;
    facts.arena^=1;REJECT();facts.arena^=1;ACCEPT();
    assert(facts.reads!=0U);
    exerciseRestore(c,m,t,p,a,&facts);
    exerciseJoint(c,m,t,p,a,&facts);
#undef REJECT
#undef ACCEPT
#undef COMP
}

static unsigned migrationAccept,migrationRefuse;
static void exerciseMigration(const EspNativeSubtype7Catalog* c) {
    EspNativeSubtype7Catalog out, sentinel, bad=*c;
    memset(&sentinel,0xa5,sizeof sentinel);out=sentinel;
    assert(!EspNativeSubtype7Migration_prepareHistorical(0,ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,c,NULL,NULL,NULL,NULL,&out));
    assert(!EspNativeSubtype7Migration_prepareHistorical(13,ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,c,NULL,NULL,NULL,NULL,&out));
    assert(!memcmp(&out,&sentinel,sizeof out));
    migrationRefuse+=2;
    if (!c->count) {
        assert(EspNativeSubtype7Compatibility_validate(c,NULL,NULL,NULL,NULL,NULL,NULL));
        ++compatibilityAccept;
        exerciseRestore(c,NULL,NULL,NULL,NULL,NULL);
        for(unsigned v=1;v<=12U;++v) {
            assert(EspNativeSubtype7Migration_prepareHistorical(v,ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,c,NULL,NULL,NULL,NULL,&out));
            assert(!memcmp(&out,c,sizeof out));++migrationAccept;
        }
        return;
    }
    EspNativeGameplayMonsterStateSnapshot m={0};
    EspMapSpriteTopologyMonsterSnapshot t={0};
    EspNativeGameplayMonsterPositionSnapshot p={0};
    EspNativeGameplayMonsterActivationSnapshot a={0};
    assert(EspMapSpriteTopology_snapshotMonsters(&t));
    m.sourceArenaFNV1a=p.sourceArenaFNV1a=a.sourceArenaFNV1a=c->arenaFNV;
    m.recordBytes=sizeof m.records[0];p.recordBytes=sizeof p.records[0];
    for(unsigned i=0;i<t.count;++i) {
        const EspMapSpriteTopologyMonsterRecord* tr=&t.records[i];
        uint8_t type,sub;uint16_t link,order;EspMapSprite s;
        assert(EspMapSpriteTopology_getEntityBase(tr->spriteIndex,&type,&sub,&link,&order));
        if(type!=1U) continue;
        assert(m.count<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
        assert(EspMapRuntime_getMapSpriteBase(tr->spriteIndex,&s));
        unsigned j=m.count++;
        uint16_t key=(uint16_t)((s.info&511U)+((s.info&0x40000U)?305U:0U));
        m.records[j]=(EspNativeGameplayMonsterRecord){0x00001414U,0,tr->spriteIndex,key,sub,sub,0,1};
        uint16_t tile=(uint16_t)((s.y>>6U)*32U+(s.x>>6U));
        if(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED) tile=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        p.records[j]=(EspNativeGameplayMonsterPositionRecord){tr->spriteIndex,tile,(uint16_t)((tile%32U)*64U+32U),(uint16_t)((tile/32U)*64U+32U)};
    }
    p.count=m.count;sealMigration(&m,&t,&p,&a);
    assert(EspNativeGameplayMonsterState_snapshotShapeValid(&m,c->arenaFNV));
    assert(EspMapSpriteTopology_monsterSnapshotShapeValid(&t,c->arenaFNV));
    assert(EspNativeGameplayMonsterPosition_snapshotShapeValid(&p,c->arenaFNV));
    assert(EspNativeGameplayMonsterActivation_snapshotShapeValid(&a,c->arenaFNV));
#define MIG(v,h,canon) EspNativeSubtype7Migration_prepareHistorical(v,h,canon,&m,&t,&p,&a,&out)
#define REFUSE(v,h,canon) do {out=sentinel;assert(!MIG(v,h,canon));assert(!memcmp(&out,&sentinel,sizeof out));++migrationRefuse;} while(0)
    for(unsigned v=1;v<=12U;++v) {
        REFUSE(v,ESP_NATIVE_SUBTYPE7_HISTORY_UNKNOWN,c);
        if(v<9U) REFUSE(v,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
        else {
            assert(MIG(v,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c));
            assert(!memcmp(&out,c,sizeof out));++migrationAccept;
        }
    }
    bad.records[0].flags=1;REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,&bad);
    bad=*c;bad.arenaFNV^=1;REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,&bad);
    m.stateFNV1a^=1;REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
    sealMigration(&m,&t,&p,&a);
    for(unsigned i=0;i<c->count;++i) {
        unsigned parent=c->records[i].parentSprite;
        for(unsigned role=0;role<3U;++role) {
            unsigned sprite=parent+role,mi=0,ti=0;
            while(mi<m.count && m.records[mi].spriteIndex!=sprite) ++mi;
            while(ti<t.count && t.records[ti].spriteIndex!=sprite) ++ti;
            assert(mi<m.count && ti<t.count);
            m.records[mi].alive=0;sealMigration(&m,&t,&p,&a);
            REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
            m.records[mi].alive=1;
            ++m.records[mi].defTile;sealMigration(&m,&t,&p,&a);
            REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
            --m.records[mi].defTile;
            if(role) {
                t.records[ti].visualState^=0x80U;sealMigration(&m,&t,&p,&a);
                REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
                t.records[ti].visualState^=0x80U;
                EspNativeGameplayMonsterPositionRecord orig=p.records[mi];
                uint16_t tile=(uint16_t)((orig.tileIndex+1U)%1024U);
                p.records[mi].tileIndex=tile;
                p.records[mi].worldX=(uint16_t)((tile%32U)*64U+32U);
                p.records[mi].worldY=(uint16_t)((tile/32U)*64U+32U);
                sealMigration(&m,&t,&p,&a);
                REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
                p.records[mi]=orig;
                a.activeOrder[0]=(uint16_t)sprite;a.activeOrderCount=1;a.activatedCount=1;
                a.activeBits[sprite>>3U]=(uint8_t)(1U<<(sprite&7U));
                sealMigration(&m,&t,&p,&a);
                REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
                a.activeOrder[0]=0;a.activeOrderCount=0;a.activatedCount=0;a.activeBits[sprite>>3U]=0;
                uint16_t oldLink=t.records[ti].linkState;
                t.records[ti].linkState|=ESP_MAP_SPRITE_TOPOLOGY_LINKED|p.records[mi].tileIndex;
                t.records[ti].linkOrder=1;sealMigration(&m,&t,&p,&a);
                REFUSE(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c);
                t.records[ti].linkState=oldLink;t.records[ti].linkOrder=0;
            }
            sealMigration(&m,&t,&p,&a);
        }
    }
    assert(MIG(12,ESP_NATIVE_SUBTYPE7_HISTORY_GUARDED,c));
    assert(!memcmp(&out,c,sizeof out));++migrationAccept;
#undef REFUSE
#undef MIG
    exerciseCompatibility(c,&m,&t,&p,&a);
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
static unsigned spatialPairs,spatialBatches;
static void exerciseSpatial(const EspNativeSubtype7Catalog* fresh) {
    if (!fresh->count) return;
    EspMapSpriteTopologyMonsterSnapshot before,after,check;
    EspMapSpriteTopologyBirthJournal tx,bad,stack[8];
    const EspMapSpriteTopologyView* top=EspMapSpriteTopology_view();
    const uint32_t hash=top->stateFNV1a,hidden=top->hiddenCount,linked=top->linkedCount;
    const uint16_t initialOrder=top->nextLinkOrder,none=ESP_MAP_SPRITE_TOPOLOGY_BIRTH_BLOCKED;
    assert(EspMapSpriteTopology_snapshotMonsters(&before));
    for (unsigned i=0;i<fresh->count;++i) {
        const uint16_t parent=fresh->records[i].parentSprite;
        for (unsigned mask=0;mask<4U;++mask) {
            const uint16_t first=(mask&1U)?330U:none;
            const uint16_t second=(mask&2U)?329U:none;
            const unsigned born=!!(mask&1U)+!!(mask&2U);
            memset(&tx,0xa5,sizeof tx);bad=tx;
            assert(!EspMapSpriteTopology_publishSubtype7Children(parent,330U,331U,second,&tx));
            assert(!memcmp(&tx,&bad,sizeof tx));
            assert(!EspMapSpriteTopology_publishSubtype7Children(parent,320U,320U,319U,&tx));
            assert(!memcmp(&tx,&bad,sizeof tx));
            assert(!EspMapSpriteTopology_publishSubtype7Children(parent+1U,330U,first,second,&tx));
            assert(!memcmp(&tx,&bad,sizeof tx));
            assert(top->stateFNV1a==hash && top->nextLinkOrder==initialOrder);
            assert(EspMapSpriteTopology_publishSubtype7Children(parent,330U,first,second,&tx));
            assert(top->hiddenCount==hidden-born && top->linkedCount==linked+born);
            assert(top->nextLinkOrder==initialOrder+born);
            assert(EspMapSpriteTopology_snapshotMonsters(&after));
            assert(after.count==before.count);
            unsigned order=initialOrder;
            for (unsigned j=0;j<before.count;++j) {
                EspMapSpriteTopologyMonsterRecord expected=before.records[j];
                if (expected.spriteIndex==parent+1U && (mask&1U)) {
                    expected.linkState|=ESP_MAP_SPRITE_TOPOLOGY_LINKED|first;
                    expected.visualState&=0x7fU;expected.linkOrder=++order;
                }
                if (expected.spriteIndex==parent+2U && (mask&2U)) {
                    expected.linkState|=ESP_MAP_SPRITE_TOPOLOGY_LINKED|second;
                    expected.visualState&=0x7fU;expected.linkOrder=++order;
                }
                assert(!memcmp(&expected,&after.records[j],sizeof expected));
            }
            bad=tx;bad.before[0].linkOrder=1U;
            assert(!EspMapSpriteTopology_undoSubtype7Children(&bad));
            if (born) assert(!EspMapSpriteTopology_publishSubtype7Children(parent,330U,first,second,&bad));
            assert(EspMapSpriteTopology_snapshotMonsters(&check));
            assert(!memcmp(&after,&check,sizeof check));
            assert(EspMapSpriteTopology_undoSubtype7Children(&tx));
            if (born) assert(!EspMapSpriteTopology_undoSubtype7Children(&tx));
            assert(EspMapSpriteTopology_snapshotMonsters(&check));
            assert(!memcmp(&before,&check,sizeof check) && top->stateFNV1a==hash);
            ++spatialPairs;
        }
    }
    /* Distinct journals, one serialized transaction; no overwritten receipt.
     * Exercise full map parent capacity and reject out-of-order inverse. */
    for (unsigned i=0;i<fresh->count;++i) {
        const uint16_t parent=fresh->records[i].parentSprite;
        const uint16_t tile=(uint16_t)(330U+i*2U);
        assert(EspMapSpriteTopology_publishSubtype7Children(parent,tile,tile,tile-1U,&stack[i]));
    }
    if (fresh->count>1U) {
        const uint32_t last=top->stateFNV1a;
        assert(!EspMapSpriteTopology_undoSubtype7Children(&stack[0]));
        assert(top->stateFNV1a==last);
    }
    for (unsigned i=fresh->count;i>0U;--i)
        assert(EspMapSpriteTopology_undoSubtype7Children(&stack[i-1U]));
    assert(EspMapSpriteTopology_snapshotMonsters(&check));
    assert(!memcmp(&before,&check,sizeof check) && top->stateFNV1a==hash);
    assert(top->hiddenCount==hidden && top->linkedCount==linked);
    ++spatialBatches;
}

static unsigned positionPairs,positionBatches,positionRefused;
typedef struct {uint16_t parent;unsigned mask,calls;int unavailable;} SpatialOccupancy;
static int spatialQuery(void* ctx,uint16_t tile,uint16_t mask) {
    SpatialOccupancy* q=ctx;
    assert(mask==0xff87U);++q->calls;
    if(q->unavailable) return -1;
    return tile==q->parent?!(q->mask&1U):
           tile==q->parent-1U?!(q->mask&2U):1;
}
static unsigned renderChildren,renderDead,renderInverse,renderDormant;
static void checkChildProjection(uint16_t sprite,uint16_t tile) {
    EspMapSprite raw,project;
    assert(EspMapRuntime_getMapSpriteBase(sprite,&raw));
    assert(FixtureSpriteOverlay(sprite,&project));
    if(tile==0xffffU) assert(project.x==raw.x && project.y==raw.y);
    else assert(project.x==(tile%32U)*64U+32U && project.y==(tile/32U)*64U+32U);
}
static void exerciseRealPosition(const EspNativeSubtype7Catalog* fresh) {
    if (!fresh->count) return;
    memset(&fixtureMonsterView,0,sizeof fixtureMonsterView);
    memset(fixtureMonsters,0,sizeof fixtureMonsters);
    fixtureMonsterView.records=fixtureMonsters;
    fixtureMonsterView.sourceArenaFNV1a=fresh->arenaFNV;
    for (unsigned i=0U;i<fresh->spriteCount;++i) {
        uint8_t t,st;uint16_t l,o;
        assert(EspMapSpriteTopology_getEntityBase(i,&t,&st,&l,&o));
        if(t!=ESP_MAP_ENTITY_TYPE_ENEMY) continue;
        assert(fixtureMonsterView.count<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
        EspNativeGameplayMonsterRecord* m=&fixtureMonsters[fixtureMonsterView.count++];
        m->spriteIndex=i;m->subtype=st;m->alive=1U;
        EspMapSprite raw;
        assert(EspMapRuntime_getMapSpriteBase(i,&raw));
        m->defTile=(uint16_t)((raw.info&511U)+((raw.info&0x40000U)?305U:0U));
    }
    EspNativeGameplayMonsterPosition_reset();
    EspNativeSubtype7SpatialJournal tx,bad,batch[8];
    SpatialOccupancy q={330U,3U,0U,0};
    assert(EspNativeSubtype7Spatial_publish(fresh->records[0].parentSprite,0,spatialQuery,&q,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
    assert(!q.calls);
    assert(EspNativeGameplayMonsterPosition_ensure());
    EspNativeSubtype7Owner_reset();assert(EspNativeSubtype7Owner_admit());
    EspNativeGameplayMonsterPositionSnapshot original,before,after,check;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topCheck;
    assert(EspNativeGameplayMonsterPosition_snapshot(&original));
    assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
    const unsigned allocBefore=allocations,readBefore=reads,projectBefore=projected;
    for (unsigned i=0;i<fresh->count;++i) {
        const uint16_t parent=fresh->records[i].parentSprite;
        const EspNativeGameplayMonsterPositionRecord saved=*EspNativeGameplayMonsterPosition_find(parent);
        EspNativeGameplayMonsterPositionRecord moved=saved;
        moved.tileIndex=saved.tileIndex==330U?394U:330U;
        moved.worldX=(moved.tileIndex%32U)*64U+32U;
        moved.worldY=(moved.tileIndex/32U)*64U+32U;
        assert(EspNativeGameplayMonsterPosition_commitPrepared(&saved,&moved));
        q.parent=moved.tileIndex;
        for(unsigned j=1U;j<=2U;++j) {
            checkChildProjection(parent+j,0xffffU);
            ++renderDormant;
        }
        assert(EspNativeGameplayMonsterPosition_snapshot(&before));
        for(unsigned mask=0;mask<4U;++mask) {
            q.mask=mask;q.calls=0;q.unavailable=0;
            assert(EspNativeSubtype7Spatial_publish(parent,0,spatialQuery,&q,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
            assert(q.calls && tx.topology.parentTile==moved.tileIndex);
            assert(tx.topology.firstTile==((mask&1U)?q.parent:0xffffU));
            assert(tx.topology.secondTile==((mask&2U)?q.parent-1U:0xffffU));
            assert(EspNativeGameplayMonsterPosition_snapshot(&after));
            for(unsigned j=0;j<before.count;++j) {
                EspNativeGameplayMonsterPositionRecord expected=before.records[j];
                if(expected.spriteIndex==parent+1U && (mask&1U)) expected.tileIndex=q.parent;
                if(expected.spriteIndex==parent+2U && (mask&2U)) expected.tileIndex=q.parent-1U;
                expected.worldX=(expected.tileIndex%32U)*64U+32U;
                expected.worldY=(expected.tileIndex/32U)*64U+32U;
                assert(!memcmp(&expected,&after.records[j],sizeof expected));
            }
            const uint16_t tiles[2]={tx.topology.firstTile,tx.topology.secondTile};
            for(unsigned k=0;k<2U;++k) {
                const uint16_t sprite=parent+1U+k;
                checkChildProjection(sprite,tiles[k]);++renderChildren;
                if(tiles[k]!=0xffffU) {
                    EspNativeGameplayMonsterRecord* m=NULL;
                    for(unsigned j=0;j<fixtureMonsterView.count;++j)
                        if(fixtureMonsters[j].spriteIndex==sprite)m=&fixtureMonsters[j];
                    assert(m && m->alive==1U);
                    m->alive=0U;renderDeadMask=1;
                    checkChildProjection(sprite,tiles[k]);++renderDead;
                    renderDeadMask=0;m->alive=1U;
                }
            }
            bad=tx;bad.before[0].tileIndex^=1U;
            assert(EspNativeSubtype7Spatial_undo(&bad)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
            ++positionRefused;
            assert(EspNativeSubtype7Spatial_undo(&tx)==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
            assert(EspNativeGameplayMonsterPosition_snapshot(&check) && !memcmp(&before,&check,sizeof check));
            assert(EspMapSpriteTopology_snapshotMonsters(&topCheck) && !memcmp(&topBefore,&topCheck,sizeof topCheck));
            for(unsigned k=1U;k<=2U;++k) {
                checkChildProjection(parent+k,0xffffU);++renderInverse;
            }
            ++positionPairs;
        }
        q.unavailable=1;q.calls=0;
        memset(&tx,0xa5,sizeof tx);bad=tx;
        assert(EspNativeSubtype7Spatial_publish(parent,0,spatialQuery,&q,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
        assert(q.calls==1U && !memcmp(&tx,&bad,sizeof tx));
        assert(EspNativeGameplayMonsterPosition_snapshot(&check) && !memcmp(&before,&check,sizeof check));
        assert(EspMapSpriteTopology_snapshotMonsters(&topCheck) && !memcmp(&topBefore,&topCheck,sizeof topCheck));
        ++positionRefused;
        q.unavailable=0;q.mask=3U;q.calls=0;
        assert(EspNativeSubtype7Spatial_publish(parent,q.parent,spatialQuery,&q,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
        assert(tx.topology.firstTile==0xffffU && tx.topology.secondTile==q.parent-1U);
        assert(EspNativeSubtype7Spatial_undo(&tx)==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
        assert(EspNativeGameplayMonsterPosition_rollbackPrepared(&moved,&saved));
    }
    /* Stage distinct current parent positions BEFORE the batch so the
     * receipts contain no unrelated position changes between publishes. */
    for(unsigned i=0;i<fresh->count;++i) {
        const uint16_t parent=fresh->records[i].parentSprite;
        EspNativeGameplayMonsterPositionRecord a=*EspNativeGameplayMonsterPosition_find(parent),b=a;
        b.tileIndex=(uint16_t)(330U+i*2U);
        b.worldX=(b.tileIndex%32U)*64U+32U;b.worldY=(b.tileIndex/32U)*64U+32U;
        assert(EspNativeGameplayMonsterPosition_commitPrepared(&a,&b));
    }
    assert(EspNativeGameplayMonsterPosition_snapshot(&before));
    for(unsigned i=0;i<fresh->count;++i) {
        q.parent=(uint16_t)(330U+i*2U);q.mask=3U;
        assert(EspNativeSubtype7Spatial_publish(fresh->records[i].parentSprite,0,spatialQuery,&q,&batch[i])==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
    }
    if(fresh->count>1U) {
        assert(EspNativeSubtype7Spatial_undo(&batch[0])==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
        ++positionRefused;
    }
    for(unsigned i=fresh->count;i>0;--i)
        assert(EspNativeSubtype7Spatial_undo(&batch[i-1U])==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
    assert(EspNativeGameplayMonsterPosition_snapshot(&check) && !memcmp(&before,&check,sizeof check));
    assert(EspMapSpriteTopology_snapshotMonsters(&topCheck) && !memcmp(&topBefore,&topCheck,sizeof topCheck));
    assert(allocations==allocBefore && reads==readBefore && projected==projectBefore);
    ++positionBatches;
    EspNativeSubtype7Owner_reset();
    EspNativeGameplayMonsterPosition_reset();
}

static unsigned worldCells,worldPairs,doorCases,dropCases,birthBatches,birthBatchPairs,birthBatchLate,birthLaterDeaths;
static EspNativeGameplayMonsterRecord* fixtureMutable(uint16_t sprite) {
    for(unsigned i=0U;i<fixtureMonsterView.count;++i)
        if(fixtureMonsters[i].spriteIndex==sprite)return &fixtureMonsters[i];
    return NULL;
}
static void exerciseBirthBatch(const EspNativeSubtype7Catalog* fresh) {
    EspNativeSubtype7BirthBatch batch,stale;
    EspNativeSubtype7SpatialJournal receipts[8];
    EspNativeSubtype7Catalog actual;
    EspNativeGameplayMonsterPositionSnapshot before,after;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topAfter;
    CompatibilityFacts facts={0};
    facts.arena=fresh->arenaFNV;
    assert(EspNativeSubtype7BirthBatch_begin(&batch));
    assert(!EspNativeSubtype7BirthBatch_commit(&batch,readLife,&facts));
    assert(EspNativeGameplayMonsterPosition_snapshot(&before));
    assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
    for(unsigned i=0;i<fresh->count;++i) {
        uint16_t parent=fresh->records[i].parentSprite;
        assert(EspNativeSubtype7BirthBatch_pending(&batch,parent)==1);
        EspNativeGameplayMonsterRecord* root=fixtureMutable(parent);
        assert(root && root->alive==1U);
        root->alive=0U;
        facts.rows[parent]=(EspNativeSubtype7LifeFacts){ESP_NATIVE_SUBTYPE7_FATE_CORPSE,0,0,1,0,0};
        const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(parent);
        assert(pos);
        /* Alternate real first-tile placement and the player sentinel.
         * All placements query the actual staged world, including earlier
         * born children and logical death of each parent. */
        const uint16_t player=i%2U?pos->tileIndex:0U;
        EspNativeGameplayMonsterDropSpawnPlan drop;
        assert(EspNativeGameplayMonsterDrop_prepare(255U,root,&drop));
        assert(drop.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
        assert(EspNativeGameplayMonsterDrop_commit(&drop));
        assert(EspNativeSubtype7World_publish(parent,player,&receipts[i])==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
        assert(EspNativeSubtype7Spatial_isPublished(&receipts[i]));
        const uint16_t tiles[2]={receipts[i].topology.firstTile,receipts[i].topology.secondTile};
        for(unsigned j=0;j<2U;++j)
            facts.rows[parent+j+1U]=(EspNativeSubtype7LifeFacts){ESP_NATIVE_SUBTYPE7_FATE_LIVE,
                tiles[j]==0xffffU,0,1,0,1};
        /* Refuse incorrect common entity-gib evidence, even if all spatial
         * bytes are correct. Receipt stays byte-identical on refusal. */
        stale=batch;
        facts.rows[parent+1U].entityGib^=1U;
        assert(!EspNativeSubtype7BirthBatch_record(&batch,&receipts[i],readLife,&facts));
        assert(!memcmp(&batch,&stale,sizeof batch));
        facts.rows[parent+1U].entityGib^=1U;
        assert(EspNativeSubtype7BirthBatch_record(&batch,&receipts[i],readLife,&facts));
        assert(EspNativeSubtype7BirthBatch_pending(&batch,parent)==0);
        assert(!EspNativeSubtype7BirthBatch_record(&batch,&receipts[i],readLife,&facts));
        assert(EspNativeSubtype7Owner_snapshot(&actual) && !memcmp(&actual,fresh,sizeof actual));
        ++birthBatchPairs;
    }
    /* A born child can die in a later radial hit before final catalog
     * commit. Stage its logical/common facts only (not real death combat). */
    uint16_t later=0xffffU;
    for(unsigned i=0;i<fresh->count && later==0xffffU;++i) {
        if(receipts[i].topology.firstTile!=0xffffU)later=receipts[i].topology.parentSprite+1U;
        else if(receipts[i].topology.secondTile!=0xffffU)later=receipts[i].topology.parentSprite+2U;
    }
    if(later!=0xffffU) {
        fixtureMutable(later)->alive=0U;
        facts.rows[later]=(EspNativeSubtype7LifeFacts){ESP_NATIVE_SUBTYPE7_FATE_CORPSE,0,0,1,0,0};
        ++birthLaterDeaths;
    }
    uint16_t reject=(uint16_t)(fresh->records[0].parentSprite+1U);
    facts.rows[reject].dropAvailable=2U;
    assert(!EspNativeSubtype7BirthBatch_commit(&batch,readLife,&facts));
    assert(EspNativeSubtype7Owner_snapshot(&actual) && !memcmp(&actual,fresh,sizeof actual));
    facts.rows[reject].dropAvailable=(uint8_t)(reject!=later);
    ++birthBatchLate;
    assert(EspNativeSubtype7BirthBatch_commit(&batch,readLife,&facts));
    assert(EspNativeSubtype7Owner_snapshot(&actual) &&
           !memcmp(&actual,&batch.owner.after,sizeof actual));
    assert(!EspNativeSubtype7BirthBatch_commit(&batch,readLife,&facts));
    assert(EspNativeSubtype7BirthBatch_begin(&stale));
    for(unsigned i=0;i<fresh->count;++i)
        assert(EspNativeSubtype7BirthBatch_pending(&stale,fresh->records[i].parentSprite)==0);
    assert(EspNativeSubtype7BirthBatch_rollback(&batch));
    assert(!EspNativeSubtype7BirthBatch_rollback(&batch));
    assert(!EspNativeSubtype7BirthBatch_commit(&stale,readLife,&facts));
    assert(EspNativeSubtype7Owner_snapshot(&actual) && !memcmp(&actual,fresh,sizeof actual));
    if(later!=0xffffU)fixtureMutable(later)->alive=1U;
    for(unsigned i=fresh->count;i>0U;--i) {
        assert(EspNativeSubtype7Spatial_undo(&receipts[i-1U])==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
        fixtureMutable(fresh->records[i-1U].parentSprite)->alive=1U;
    }
    assert(EspNativeGameplayMonsterPosition_snapshot(&after) && !memcmp(&before,&after,sizeof before));
    assert(EspMapSpriteTopology_snapshotMonsters(&topAfter) && !memcmp(&topBefore,&topAfter,sizeof topBefore));
    EspNativeGameplayMonsterDrop_reset();assert(EspNativeGameplayMonsterDrop_ensure());
    ++birthBatches;
}
/* Real native spatial, drop, catalog and common-history owners together.
 * MonsterState records are supplied by the existing isolated host fixture.
 * No duplication of placement or disposition rules in this test. */
static unsigned composedBatches,composedPairs,composedAbort;
static void exercisePreparedWorld(const EspNativeSubtype7Catalog* fresh) {
    const uint32_t arena=fresh->arenaFNV;
    EspNativeGameplayMonsterPositionSnapshot before,after;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topAfter;
    EspNativeGameplayMonsterDropSnapshot dropBefore,dropAfter;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    assert(EspNativeGameplayMonsterPosition_borrow(arena,&positions));
    assert(EspNativeGameplayMonsterPosition_snapshot(&before));
    assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropBefore));
    for(unsigned round=0U;round<2U;++round) {
        EspNativeSubtype10DeathOrigins origins={0};
        EspNativeSubtype10Subtype7Journal history={0};
        EspNativeSubtype7BirthBatch births;
        EspNativeSubtype7SpatialJournal receipts[ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY];
        EspNativeSubtype7Catalog actual;
        assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
            &fixtureMonsterView,positions,&origins));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        assert(EspNativeSubtype10World_beginDeathJournal(&fixtureMonsterView,positions,&origins,&history));
        assert(EspNativeSubtype7BirthBatch_begin(&births));
        assert(EspNativeSubtype7World_commitPrepared(&history,&births,&origins)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
        for(unsigned i=0U;i<fresh->count;++i) {
            const uint16_t parent=fresh->records[i].parentSprite;
            EspNativeGameplayMonsterRecord* root=fixtureMutable(parent);
            const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(parent);
            const int ordinal=EspNativeMonsterLifecycle_ordinal(&fixtureMonsterView,parent);
            assert(root&&root->alive&&pos&&ordinal>=0);
            const uint16_t player=i%2U?pos->tileIndex:0U;
            uint8_t classify=0xffU;
            assert(EspNativeSubtype10World_deferSubtype7Placement(&history,parent,255U,
                &fixtureMonsterView,positions,&origins,&classify));
            memset(&receipts[i],0xa5,sizeof receipts[i]);
            const EspNativeSubtype7SpatialJournal untouched=receipts[i];
            assert(EspNativeSubtype7World_stagePrepared(parent,player,&history,&births,
                &origins,&receipts[i])==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
            assert(!memcmp(&untouched,&receipts[i],sizeof untouched));
            assert(EspNativeSubtype7World_commitPrepared(&history,&births,&origins)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
            root->alive=0U;
            assert(EspNativeSubtype10DeathOrigin_write(&origins,(uint16_t)ordinal,ESP_SUBTYPE10_DEATH_SPECIAL));
            EspNativeGameplayMonsterDropSpawnPlan drop;
            assert(EspNativeGameplayMonsterDrop_prepare(255U,root,&drop));
            assert(drop.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
            assert(EspNativeGameplayMonsterDrop_commit(&drop));
            assert(EspNativeSubtype7World_stagePrepared(parent,player,&history,&births,
                &origins,&receipts[i])==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
            assert(EspNativeSubtype7Spatial_isPublished(&receipts[i]));
            assert(EspNativeSubtype7BirthBatch_pending(&births,parent)==0);
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
            assert(EspNativeSubtype7Owner_snapshot(&actual)&&!memcmp(&actual,fresh,sizeof actual));
            ++composedPairs;
        }
        if(round==1U) {
            EspNativeSubtype7BirthBatch corrupt=births;
            corrupt.owner.seal^=1U;
            assert(EspNativeSubtype7World_commitPrepared(&history,&corrupt,&origins)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
            assert(EspNativeSubtype7World_commitPrepared(&history,&births,&origins)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
            assert(EspNativeSubtype7Owner_snapshot(&actual)&&!memcmp(&actual,&births.owner.after,sizeof actual));
            assert(!history.open);
            const EspNativeSubtype10World* resident=EspNativeSubtype10World_view(arena);
            assert(resident&&EspNativeSubtype10Reservations_valid(&resident->reservations,
                &resident->lifecycle,&fixtureMonsterView,positions,&origins));
            for(unsigned i=0U;i<fresh->count;++i) {
                const int ordinal=EspNativeMonsterLifecycle_ordinal(&fixtureMonsterView,fresh->records[i].parentSprite);
                assert(ordinal>=0&&EspNativeMonsterLifecycle_raw(&resident->lifecycle,(uint16_t)ordinal)==ESP_NATIVE_MONSTER_FATE_HIDDEN);
            }
            assert(EspNativeSubtype7World_commitPrepared(&history,&births,&origins)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
            ++composedBatches;
        }
        /* The host fixture explicitly restores its original world between
         * cases. Runtime callers must not undo an already sealed commit. */
        for(unsigned i=fresh->count;i>0U;--i) {
            assert(EspNativeSubtype7Spatial_undo(&receipts[i-1U])==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
            fixtureMutable(fresh->records[i-1U].parentSprite)->alive=1U;
        }
        memset(&origins,0,sizeof origins);
        assert(EspNativeGameplayMonsterDrop_restore(&dropBefore));
        if(round==0U) {
            assert(EspNativeSubtype10World_abortSubtype7(&history));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
            assert(EspNativeSubtype7Owner_snapshot(&actual)&&!memcmp(&actual,fresh,sizeof actual));
            ++composedAbort;
        }else{
            assert(EspNativeSubtype7Owner_restore(fresh));
        }
        assert(EspNativeSubtype10World_retire(arena));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topAfter)&&!memcmp(&topBefore,&topAfter,sizeof topBefore));
        assert(EspNativeGameplayMonsterDrop_snapshot(&dropAfter)&&!memcmp(&dropBefore,&dropAfter,sizeof dropBefore));
    }
}

/* Compile the actual direct adapter with the real spatial/drop/catalog/history
 * owners; only the outer MonsterCombat owner and record storage are fixtures. */
#include "esp_player_view_state.h"
static struct {
    struct { unsigned active, spriteIndex; } pending;
    EspNativeSubtype10DeathOrigins deathOrigins;
 } combatOwner,combatRollbackOwner;
const EspNativeSubtype10DeathOrigins* EspNativeSubtype10World_quiescentDeathOrigins(uint32_t arena) {
    return arena==fixtureMonsterView.sourceArenaFNV1a && !combatOwner.pending.active?
        &combatOwner.deathOrigins:NULL;
}
static void recordDeathOrigin(const EspNativeGameplayMonsterRecord* m,EspNativeSubtype10DeathOrigin o) {
    const int ordinal=EspNativeMonsterLifecycle_ordinal(&fixtureMonsterView,m->spriteIndex);
    assert(ordinal>=0 && EspNativeSubtype10DeathOrigin_write(&combatOwner.deathOrigins,(uint16_t)ordinal,o));
}
#include "esp_native_gameplay_prepared_death_test.inc"
static unsigned directCommits,directRefusals;
static void exerciseDirectAdapter(const EspNativeSubtype7Catalog* fresh) {
    const uint32_t arena=fresh->arenaFNV;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    EspNativeGameplayMonsterPositionSnapshot before,after;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topAfter;
    EspNativeGameplayMonsterDropSnapshot dropBefore,dropAfter;
    EspNativeSubtype7Catalog catalog;
    assert(EspNativeGameplayMonsterPosition_borrow(arena,&positions));
    assert(EspNativeGameplayMonsterPosition_snapshot(&before));
    assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropBefore));
    for(unsigned i=0;i<fresh->count;++i) {
        EspNativeGameplayMonsterRecord* root=fixtureMutable(fresh->records[i].parentSprite);
        assert(root&&root->alive);
        const EspNativeGameplayMonsterRecord originalRoot=*root;
        memset(&combatOwner,0,sizeof combatOwner);
        combatOwner.pending.active=1;
        combatOwner.pending.spriteIndex=root->spriteIndex;
        combatRollbackOwner=combatOwner;
        EspPlayerViewState player={0};
        player.destX=32; player.destY=32;
        EspNativeGameplayMonsterDropSpawnPlan drop;
        assert(EspNativeGameplayMonsterDrop_prepare(255U,root,&drop));
        assert(!preparedDirectDeathReady(root)); /* no admitted history */
        assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
            &fixtureMonsterView,positions,&combatOwner.deathOrigins));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        assert(preparedDirectDeathReady(root));
        /* Fail after opening history and staging the actual drop/death. */
        crateResident=0;
        assert(commitPreparedDirectDeath(root,&originalRoot,&player,&drop,255U)==0);
        crateResident=1;
        assert(!memcmp(root,&originalRoot,sizeof originalRoot));
        assert(!memcmp(&combatOwner.deathOrigins,&combatRollbackOwner.deathOrigins,sizeof combatOwner.deathOrigins));
        assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
        assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,fresh,sizeof catalog));
        assert(EspNativeGameplayMonsterDrop_snapshot(&dropAfter)&&!memcmp(&dropAfter,&dropBefore,sizeof dropBefore));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topAfter)&&!memcmp(&topBefore,&topAfter,sizeof topBefore));
        ++directRefusals;
        assert(commitPreparedDirectDeath(root,&originalRoot,&player,&drop,255U)==1);
        assert(!root->alive && !preparedDirectScratch.history.open && !preparedDirectDeathReady(&originalRoot));
        assert(EspNativeSubtype7Spatial_isPublished(&preparedDirectScratch.spatial));
        assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,&preparedDirectScratch.births.owner.after,sizeof catalog));
        ++directCommits;
        /* Reload only the catalog from the V13 shared history. No new birth
         * may be published after this round trip. Also verify the borrow is
         * refused while the enclosing combat owner is still active. */
        const EspNativeSubtype7Catalog committedCatalog=catalog;
        EspNativeSubtype7Owner_reset();
        assert(EspNativeSubtype7Owner_admit());
        assert(!EspNativeSubtype7World_adoptCheckpoint());
        assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,fresh,sizeof catalog));
        combatOwner.pending.active=0U;
        assert(EspNativeSubtype7World_adoptCheckpoint());
        assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,&committedCatalog,sizeof catalog));
        assert(EspNativeSubtype7Spatial_isPublished(&preparedDirectScratch.spatial));
        assert(!preparedDirectDeathReady(&originalRoot));
        /* Fixture teardown only: production never undoes a sealed commit. */
        assert(EspNativeSubtype7Spatial_undo(&preparedDirectScratch.spatial)==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
        *root=originalRoot;
        assert(EspNativeGameplayMonsterDrop_restore(&dropBefore));
        assert(EspNativeSubtype7Owner_restore(fresh));
        assert(EspNativeSubtype10World_retire(arena));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topAfter)&&!memcmp(&topBefore,&topAfter,sizeof topBefore));
    }
}

/* Compile the same production radius adapter against real native owners.
 * The fixture supplies only the outer already-existing before-image and
 * the read-only player/activation views. No placement or history stubs. */
static struct {
    EspNativeGameplayMonsterStateSnapshot monsters;
    struct { EspNativeSubtype10DeathOrigins deathOrigins; } combat;
} splashRollback;
static EspNativeMonsterDeathHistoryEvent splashHistory[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
static uint32_t splashHistoryArena;
static uint8_t splashHistoryCount,splashHistoryInvalid;
static void clearSplashHistory(void) {
    splashHistoryArena=0U; splashHistoryCount=splashHistoryInvalid=0U;
}
static EspPlayerViewState radiusPlayer;
const EspPlayerViewState* EspPlayerView_view(void) {return &radiusPlayer;}
int EspNativeGameplayMonsterActivation_currentOrder(uint32_t arena,const uint16_t** out,uint32_t* count) {
    if(arena!=fixtureMonsterView.sourceArenaFNV1a)return 0;
    *out=NULL;*count=0U;return 1;
}
static void projectCommittedCorpseTrims(const EspNativeGameplayMonsterView* m) {(void)m;}
#include "esp_native_gameplay_radius_death.inc"
static unsigned radiusCommits,radiusAborts,radiusMixed;
static void fixtureRadiusOrdinary(unsigned ordinal) {
    fixtureMonsters[ordinal].alive=0U;
    recordDeathOrigin(&fixtureMonsters[ordinal],ESP_SUBTYPE10_DEATH_NORMAL);
    splashHistoryArena=fixtureMonsterView.sourceArenaFNV1a;
    splashHistory[splashHistoryCount++]=(EspNativeMonsterDeathHistoryEvent){(uint8_t)ordinal,0U};
}
static void exerciseRadiusAdapter(const EspNativeSubtype7Catalog* fresh) {
    const uint32_t arena=fresh->arenaFNV;
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    EspNativeGameplayMonsterPositionSnapshot before,after;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topAfter;
    EspNativeGameplayMonsterDropSnapshot dropBefore,dropAfter;
    EspNativeSubtype7Catalog catalog;
    unsigned ordinary[2],ordinaryCount=0U;
    for(unsigned i=0U;i<fixtureMonsterView.count && ordinaryCount<2U;++i) {
        const EspNativeGameplayMonsterRecord* m=&fixtureMonsters[i];
        EspNativeSubtype7PairState pair;
        if(m->alive && m->subtype!=7U && m->subtype!=8U &&
           m->subtype!=12U && m->subtype!=13U &&
           EspNativeSubtype7Owner_find(arena,m->spriteIndex,&pair)==ESP_NATIVE_SUBTYPE7_ROLE_NONE)
            ordinary[ordinaryCount++]=i;
    }
    assert(EspNativeGameplayMonsterPosition_borrow(arena,&positions));
    assert(EspNativeGameplayMonsterPosition_snapshot(&before));
    assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropBefore));
    (void)rememberSplashRoot;
    radiusPlayer.destX=radiusPlayer.destY=32;
    for(unsigned round=0U;round<2U;++round) {
        memset(&combatOwner,0,sizeof combatOwner);
        assert(resetRadiusDeaths());
        clearSplashHistory();
        memset(&splashRollback,0,sizeof splashRollback);
        splashRollback.monsters.sourceArenaFNV1a=arena;
        splashRollback.monsters.count=(uint16_t)fixtureMonsterView.count;
        memcpy(splashRollback.monsters.records,fixtureMonsters,sizeof fixtureMonsters);
        splashRollback.combat.deathOrigins=combatOwner.deathOrigins;
        assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
            &fixtureMonsterView,positions,&combatOwner.deathOrigins));
        const EspNativeSubtype10World original=*EspNativeSubtype10World_view(arena);
        /* The first ordinary death is already staged when the first family
         * needs to acquire the common journal from the original snapshot. */
        if(ordinaryCount)fixtureRadiusOrdinary(ordinary[0]);
        for(unsigned i=0U;i<fresh->count;++i) {
            EspNativeGameplayMonsterRecord* root=fixtureMutable(fresh->records[i].parentSprite);
            EspNativeGameplayMonsterDropSpawnPlan drop;
            assert(root&&root->alive&&beginRadiusFamily(root));
            const uint32_t roll=i==0U?0U:255U;
            assert(EspNativeGameplayMonsterDrop_prepare(roll,root,&drop));
            assert(stageRadiusFamily(root,&drop,roll));
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
            assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,fresh,sizeof catalog));
            assert(!beginRadiusFamily(root)); /* duplicate family */
        }
        if(ordinaryCount>1U) {
            fixtureRadiusOrdinary(ordinary[1]);
            assert(flushRadiusHistory());
            ++radiusMixed;
        }
        const unsigned n=radiusDeaths.spatialCount;
        EspNativeSubtype7SpatialJournal receipts[ESP_NATIVE_SUBTYPE7_PAIR_CAPACITY];
        memcpy(receipts,radiusDeaths.spatial,sizeof receipts);
        if(round==0U) {
            /* A failure AFTER all spatial writes must restore every owner. */
            assert(prepareRadiusCommit());
            splashHistoryInvalid=1U;
            assert(!prepareRadiusCommit());
            assert(!commitRadiusDeaths());
            assert(rollbackRadiusSpatial());
            memcpy(fixtureMonsters,splashRollback.monsters.records,sizeof fixtureMonsters);
            combatOwner.deathOrigins=splashRollback.combat.deathOrigins;
            assert(EspNativeGameplayMonsterDrop_restore(&dropBefore));
            assert(rollbackRadiusHistory());
            assert(!memcmp(EspNativeSubtype10World_view(arena),&original,sizeof original));
            ++radiusAborts;
        } else {
            assert(commitRadiusDeaths());
            assert(!radiusDeaths.history.open&&!radiusDeaths.spatialCount);
            assert(EspNativeSubtype7Owner_snapshot(&catalog));
            for(unsigned i=0U;i<catalog.count;++i)
                assert(catalog.records[i].flags&ESP_NATIVE_SUBTYPE7_CONSUMED);
            assert(EspNativeSubtype10Reservations_valid(
                &EspNativeSubtype10World_view(arena)->reservations,
                &EspNativeSubtype10World_view(arena)->lifecycle,&fixtureMonsterView,
                positions,&combatOwner.deathOrigins));
            const EspNativeSubtype7Catalog committedCatalog=catalog;
            EspNativeSubtype7Owner_reset();
            assert(EspNativeSubtype7Owner_admit());
            assert(EspNativeSubtype7World_adoptCheckpoint());
            assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,&committedCatalog,sizeof catalog));
            ++radiusCommits;
            /* Fixture teardown only; production never undoes a sealed commit. */
            for(unsigned i=n;i>0U;--i)
                assert(EspNativeSubtype7Spatial_undo(&receipts[i-1U])==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
            memcpy(fixtureMonsters,splashRollback.monsters.records,sizeof fixtureMonsters);
            combatOwner.deathOrigins=splashRollback.combat.deathOrigins;
            assert(EspNativeGameplayMonsterDrop_restore(&dropBefore));
            assert(EspNativeSubtype7Owner_restore(fresh));
        }
        clearSplashHistory();
        assert(EspNativeSubtype10World_retire(arena));
        assert(EspNativeSubtype7Owner_snapshot(&catalog)&&!memcmp(&catalog,fresh,sizeof catalog));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topAfter)&&!memcmp(&topBefore,&topAfter,sizeof topBefore));
        assert(EspNativeGameplayMonsterDrop_snapshot(&dropAfter)&&!memcmp(&dropBefore,&dropAfter,sizeof dropBefore));
    }
}

static void exerciseWorld(const EspNativeSubtype7Catalog* fresh,const uint8_t* lineExpected,
                          const uint8_t* worldExpected,const EspAssetPackEntry* entry) {
    if(!fresh->count)return;
    assert(EspEntityDefTypeCatalog_buildFromPackEntry(entry));
    assert(EspMapLineState_buildFromRuntime() && EspMapLineTextureState_buildFromRuntime());
    assert(EspNativeGameplayMonsterPosition_ensure());
    EspNativeGameplayMonsterDrop_reset();
    assert(EspNativeGameplayMonsterDrop_ensure());
    EspNativeSubtype7Owner_reset();assert(EspNativeSubtype7Owner_admit());
    const unsigned a=allocations,r=reads,p=projected;
    const uint32_t arena=fresh->arenaFNV;
    for(unsigned i=0;i<1024U;++i) {
        assert(EspMapLineTopologyQuery_maskedOccupancy(i,0xff87U)==lineExpected[i]);
        assert(EspNativeSubtype7World_occupied(arena,i,0xff87U)==worldExpected[i]);
        ++worldCells;
    }
    assert(EspNativeSubtype7World_occupied(arena^1U,330,0xff87U)==-1);
    assert(EspNativeSubtype7World_occupied(arena,330,0x5687U)==-1);
    crateResident=0;
    assert(EspNativeSubtype7World_occupied(arena,330,0xff87U)==-1);
    crateResident=1;
    /* Find a closed line which is the only blocker on its tile. Opening it
     * must clear occupancy even on an authored wall tile with no sentinel. */
    for(unsigned i=0;i<view.lineCount;++i) {
        uint8_t open;
        assert(EspMapLineState_getOpen(i,&open));
        if(open)continue;
        assert(EspMapLineState_setOpen(i,1U));
        int changed=0;
        for(unsigned t=0;t<1024U;++t) if(lineExpected[t]) {
            int now=EspMapLineTopologyQuery_maskedOccupancy(t,0xff87U);
            assert(now>=0);
            if(!now){changed=1;break;}
        }
        assert(EspMapLineState_setOpen(i,0U));
        if(changed){++doorCases;break;}
    }
    EspNativeGameplayMonsterPositionSnapshot before,after;
    EspMapSpriteTopologyMonsterSnapshot topBefore,topAfter;
    for(unsigned i=0;i<fresh->count;++i) {
        const uint16_t parent=fresh->records[i].parentSprite;
        EspNativeGameplayMonsterRecord* root=NULL;
        for(unsigned j=0;j<fixtureMonsterView.count;++j)
            if(fixtureMonsters[j].spriteIndex==parent)root=&fixtureMonsters[j];
        assert(root && root->alive==1U);
        EspNativeSubtype7SpatialJournal tx;
        assert(EspNativeSubtype7World_publish(parent,0,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_REFUSED);
        root->alive=0U; /* staged logical death; composed query unlinks it */
        const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(parent);
        assert(pos);
        const uint16_t tile=pos->tileIndex;
        const int occupiedBeforeDrop=EspNativeSubtype7World_occupied(arena,tile,0xff87U);
        assert(occupiedBeforeDrop>=0);
        EspNativeGameplayMonsterDropSpawnPlan drop;
        assert(EspNativeGameplayMonsterDrop_prepare(255U,root,&drop));
        assert(drop.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN && drop.record.type==3U);
        assert(EspNativeGameplayMonsterDrop_commit(&drop));
        assert(EspNativeSubtype7World_occupied(arena,tile,0xff87U)==occupiedBeforeDrop);
        ++dropCases;
        assert(EspNativeGameplayMonsterPosition_snapshot(&before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topBefore));
        /* Parent cell is explicitly the player sentinel for this replay;
         * next eligible W/E/N/S comes from the real world, not a fixture. */
        uint16_t second=0xffffU;
        const int candidates[4]={(int)tile-1,(int)tile+1,(int)tile-32,(int)tile+32};
        assert(tile%32U>0U && tile%32U<31U && tile/32U>0U && tile/32U<31U);
        for(unsigned k=0;k<4U;++k) {
            int q=EspNativeSubtype7World_occupied(arena,(uint16_t)candidates[k],0xff87U);
            assert(q>=0);
            if(!q){second=(uint16_t)candidates[k];break;}
        }
        assert(EspNativeSubtype7World_publish(parent,tile,&tx)==ESP_NATIVE_SUBTYPE7_JOINT_COMMITTED);
        assert(tx.topology.parentTile==tile && tx.topology.firstTile==0xffffU &&
               tx.topology.secondTile==second);
        if(second!=0xffffU)
            assert(EspNativeSubtype7World_occupied(arena,second,0xff87U)==1);
        assert(EspNativeSubtype7Spatial_undo(&tx)==ESP_NATIVE_SUBTYPE7_JOINT_RESTORED);
        assert(EspNativeGameplayMonsterPosition_snapshot(&after) && !memcmp(&before,&after,sizeof before));
        assert(EspMapSpriteTopology_snapshotMonsters(&topAfter) && !memcmp(&topBefore,&topAfter,sizeof topBefore));
        root->alive=1U;
        EspNativeGameplayMonsterDrop_reset();assert(EspNativeGameplayMonsterDrop_ensure());
        ++worldPairs;
    }
    exerciseBirthBatch(fresh);
    exercisePreparedWorld(fresh);
    exerciseDirectAdapter(fresh);
    exerciseRadiusAdapter(fresh);
    assert(allocations==a && reads==r && projected==p);
    EspNativeSubtype7Owner_reset();
    EspNativeGameplayMonsterDrop_reset();
    EspNativeGameplayMonsterPosition_reset();
    EspMapLineTextureState_reset();EspMapLineState_reset();
}

static void exercise(const uint8_t* sp,size_t sb,const uint8_t* lines,size_t lb,
                     const uint8_t* block,const uint8_t* lineExpected,const uint8_t* worldExpected,
                     uint32_t crc,unsigned count,
                     const EspNativeSubtype7CatalogRecord* expected) {
    EspAssetPackEntry entry={0};
    EspMapSpriteTopology_reset();
    memset(&view,0,sizeof view);
    view.mapSprites=sp;view.mapSpriteBytes=sb;view.mapSpriteCount=sb/5U;
    view.arena=sp;view.arenaBytes=sb;view.lines=lines;view.lineCount=lb/10U;view.lineBytes=lb;
    view.blockMap=block;view.blockMapBytes=256U;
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
    exerciseSpatial(&c);
    exerciseMigration(&c);
    exerciseCheckpoint(&c);
    exerciseOwner(&c);
    assert(top->stateFNV1a==fnv && projected==p && allocations==a && reads==r);
    exerciseRealPosition(&c);
    assert(top->stateFNV1a==fnv && reads==r);
    exerciseWorld(&c,lineExpected,worldExpected,&entry);
    assert(top->stateFNV1a==fnv);
}
int main(void) {
'''+ '\n'.join(cases)+r'''
    assert(parents==19U && children==38U && ownerCases==19U);
    assert(directCommits==19U && directRefusals==19U);
    printf("[NATIVE-DEATH-TEST] HOST PASS commits=%u exactRefusals=%u\n",directCommits,directRefusals);
    printf("[SUBTYPE7-CHECKPOINT] PASS combinations=%u exact LE roundtrip; length, identity, flag and tail refusals\n",checkpointCases);
    printf("[SUBTYPE7-MIGRATION] PASS accepted=%u refused=%u guarded historical candidates and cross-owner witnesses\n",migrationAccept,migrationRefuse);
    printf("[SUBTYPE7-COMPATIBILITY] PASS accepted=%u refused=%u birth classes and independent fate witnesses\n",compatibilityAccept,compatibilityRefuse);
    printf("[SUBTYPE7-RESTORE] PASS accepted=%u refused=%u whole catalog commit undo and stale evidence\n",restoreAccept,restoreRefuse);
    printf("[SUBTYPE7-JOINT] PASS accepted=%u refused=%u late=%u actual topology and catalog exact inverse\n",jointAccept,jointRefuse,jointLate);
    assert(spatialPairs==76U && spatialBatches==6U);
    printf("[SUBTYPE7-SPATIAL-TOPOLOGY] PASS pairs=%u batches=%u exact rows/order/inverse; staged placement input only\n",spatialPairs,spatialBatches);
    assert(positionPairs==76U && positionBatches==6U);
    printf("[SUBTYPE7-SPATIAL-POSITION] PASS pairs=%u batches=%u refused=%u actual position and topology exact inverse; staged occupancy only\n",positionPairs,positionBatches,positionRefused);
    assert(worldCells==6144U && worldPairs==19U && dropCases==19U && doorCases>0U);
    printf("[SUBTYPE7-WORLD] PASS tiles=%u parents=%u doorMaps=%u realDrops=%u actual line/drop/position/topology owners; fixture sprite projection and MonsterState\n",worldCells,worldPairs,doorCases,dropCases);
    assert(birthBatches==6U && birthBatchPairs==19U && birthBatchLate==6U && birthLaterDeaths>0U);
    printf("[SUBTYPE7-BIRTH-BATCH] PASS batches=%u pairs=%u late=%u laterChildDeath=%u one catalog commit/inverse; fixture common lifecycle\n",birthBatches,birthBatchPairs,birthBatchLate,birthLaterDeaths);
    assert(composedBatches==6U && composedAbort==6U && composedPairs==38U);
    printf("[SUBTYPE7-PREPARED-WORLD] PASS placements=%u commits=%u aborts=%u actual native common and catalog owners\n",composedPairs,composedBatches,composedAbort);
    assert(radiusCommits==6U && radiusAborts==6U && radiusMixed>0U);
    printf("[NATIVE-RADIUS] HOST PASS commits=%u aborts=%u mixed=%u\n",radiusCommits,radiusAborts,radiusMixed);
    assert(renderChildren==152U && renderDead==76U && renderInverse==152U && renderDormant==38U);
    printf("[SUBTYPE7-RENDER-POSITION] PASS children=%u corpse=%u inverse=%u dormant=%u real sprite overlay; movement bit clear\n",renderChildren,renderDead,renderInverse,renderDormant);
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
        # Compile the actual sprite overlay under a test-only name so that
        # existing raw builder fixture keeps its independent projection counter.
        overlay=Path(work)/'sprite_overlay.c'
        overlay.write_text('#define EspMapRuntime_getMapSprite FixtureSpriteOverlay\n'+
                           (src/'esp_native_gameplay_sprite_overlay.c').read_text())
        subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror',
                        '-ffunction-sections','-fdata-sections',
                        '-I'+str(ROOT/'ESP32/include'),'-I'+str(ROOT/'ESP32/test/host_include'),'-I'+str(src),
                        str(source),str(overlay),*[str(src/f) for f in ('esp_map_access.c','esp_map_events.c','esp_map_sprite_topology.c','esp_native_subtype7_catalog.c','esp_native_subtype7_owner.c','esp_native_subtype7_checkpoint.c','esp_native_subtype7_migration.c','esp_native_subtype7_compatibility.c','esp_native_subtype7_restore.c','esp_native_subtype7_topology_restore.c','esp_native_gameplay_monster_position.c','esp_native_subtype7_world.c','esp_native_subtype10_world.c','esp_map_line_topology_query.c','esp_map_line_state.c','esp_map_line_texture_state.c','esp_entity_def_type_catalog.c','esp_native_gameplay_monster_drop.c')],
                        *migration_validator_sources(work),
                        '-Wl,--gc-sections','-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)
    print(f'[SUBTYPE7-CATALOG] {label} direct EV_SHOW parent={parent_show} child={child_show}',flush=True)

if __name__=='__main__':
    original=Path(sys.argv[1]).read_bytes()
    assert hashlib.sha256(original).hexdigest()==PACK_SHA
    run(original,'original')
    run(Path(sys.argv[2]).read_bytes(),'shipped')
