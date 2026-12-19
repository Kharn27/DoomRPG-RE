/* Host-only pointer oracle. No legacy storage is linked into firmware. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_native_subtype10_initial_sprite.h"
#include "esp_native_subtype10_line_census.h"
#include "esp_native_subtype10_occupancy.h"
#include "esp_native_subtype10_line_lifecycle.h"
#include "esp_map_line_state.h"
#include "esp_map_line_texture_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_monster_drop_once.h"
#include "esp_native_subtype10_corpse_trim.h"
#include "esp_native_monster_lifecycle.h"
#include "esp_native_subtype7_owner.h"

_Static_assert(sizeof(EspNativeMonsterLifecycle)==380U,"bounded lifecycle candidate");
_Static_assert(ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT<=UINT8_MAX,"compact active roster ordinal");

_Static_assert(sizeof(EspNativeMonsterDropOnce)==36U,"bounded drop-once candidate");

#define N 4096
#define BIT_AM_WALL 1
typedef uint8_t byte;
typedef struct Entity Entity_t;
typedef struct {int x,y;} Vert;
typedef struct {Vert vert1,vert2;int flags,texture;} Line_t;
typedef struct {int x,y,info;Entity_t* ent;} Sprite_t;
typedef struct {int tileIndex,eType,eSubType;} EntityDef_t;
typedef struct {int numDefs;EntityDef_t list[1024];} EntityDefManager_t;
typedef struct {Entity_t *nextOnList,*prevOnList;} EntityMonster_t;
struct Entity {
    EntityDef_t* def;
    EntityMonster_t* monster;
    Entity_t *nextOnTile,*prevOnTile;
    int info,linkIndex;
};
typedef struct {
    Sprite_t mapSprites[N+8],*dropSprites[8];
    Line_t lines[N];
    int numMapSprites,linesLength,firstDropSprite,mapFlags[1024];
} Render_t;
typedef struct {int destX,destY;} Canvas;
typedef struct {int kronosTeleporterDest;} Combat;
typedef struct {Render_t* render;Canvas* doomCanvas;Combat* combat;EntityDefManager_t* entityDef;void* sound;} Root;
typedef struct {
    Root* doomRpg;
    Entity_t entities[2*N+10],*entityDb[1024],*activeMonsters,*inactiveMonsters;
    EntityMonster_t entityMonsters[N];
    Entity_t *spawnMonster,*soundMonster;
    int activePortal,powerCouplingDeaths,powerCouplingIndex,powerCouplingHealth[2];
    int entityMemory,numEntities,numMonsters,firstDropIndex,firstSpecialEntityIndex,lastSpecialEntityIndex;
} Game_t;
#include <stdbool.h>
typedef bool boolean;
static void EntityMonster_reset(EntityMonster_t* m){memset(m,0,sizeof *m);}
/* Controlled sight-sound leaf; ring activation executes the original body. */
static int EntityMonster_getSoundID(EntityMonster_t* m,int kind){assert(m&&kind==1);return 0;}
static void Entity_initspawn(Entity_t* e){assert(e && e->def);}
/* Original initspawn initializes stats/flags/render mode, not tile linkage,
 * entity definitions or coordinates. Deliberately not a stats/RNG oracle. */
static int DoomRPG_freeMemory(void){return 0;}
static void DoomCanvas_updateLoadingBar(Canvas* c){(void)c;}
static unsigned removeCalls;
static int removeX,removeY,removeFlags;
static void DoomCanvas_updatePlayerDoors(Canvas* c,Line_t* l){(void)c;(void)l;}
static void DoomCanvas_updateViewTrue(Canvas* c){(void)c;}
static void Sound_playSound(void* s,int id,int a,int b){(void)s;(void)id;(void)a;(void)b;}
/* REMOVE's original recursive tile dispatch is a controlled boundary.
 * Only record invocation here, never claim to execute that script. */
static void Game_executeTile(Game_t* game,int x,int y,int flags){
    (void)game;++removeCalls;removeX=x;removeY=y;removeFlags=flags;
}
#include "legacy_initial.inc"

static Game_t g;
static Render_t render;
static Canvas canvas;
static Combat combat;
static EntityDefManager_t manager;
static Root root={&render,&canvas,&combat,&manager,NULL};
static EspMapRuntimeView runtime;
static uint8_t rawSprites[5*N],rawLines[10*N],rawDefs[2+24*1024],block[256];
static unsigned defBytes, allocCalls, packReads, overlayCalls;
static uint32_t consumedIndex=UINT32_MAX;
static unsigned resourceProjection,resourcePackOpen,resourcePackFail,deathProjection,realMonsterState;
const EspNativeGameplayMonsterView* hostRealMonsterView(void);
const EspNativeGameplayMonsterRecord* hostRealMonsterFind(uint16_t index);
int hostCombatEntity(uint32_t index,uint8_t* t,uint8_t* sub,uint16_t* s,uint16_t* o);
int hostCombatVisual(uint32_t index,uint8_t* v);
void hostDeathInit(void);
void hostGibAudit(const char* map);
void hostDeathInterleave(const char* map);
void hostDeathFinish(void);
void hostDeathExercise(uint16_t sprite,const char* map,unsigned moved);
void hostDeathMoved(const EspNativeGameplayMonsterPositionRecord* before,const EspNativeGameplayMonsterPositionRecord* after,uint8_t subtype,const char* map);
int hostOriginalDrop(uint32_t roll,uint8_t sub,int32_t parm,int* type,int* subtype){return originalDropDefinition(roll,sub,parm,type,subtype);}
int hostRealResourceConsumed(uint32_t index);
void hostResourceExercise(uint16_t tile,uint16_t sprite,uint8_t mixed,const char* map);
static uint16_t le16(const uint8_t* b){return (uint16_t)(b[0]|(unsigned)b[1]<<8);}
static uint32_t le32(const uint8_t* b){return (uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;}
int EspMapRuntime_isLoaded(void){return runtime.arena!=NULL;}
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
/* The subtype10 initial-corpus probe has no live subtype7 catalog.
 * Its positioning fixture must not simulate first-birth projection; that
 * path is exercised separately against the real subtype7 owner and PAK. */
EspNativeSubtype7Role EspNativeSubtype7Owner_find(
    uint32_t arena,uint16_t sprite,EspNativeSubtype7PairState* out){
    (void)arena;(void)sprite;(void)out;
    return ESP_NATIVE_SUBTYPE7_ROLE_NONE;
}
/* Controlled non-rendering public line decoder: actual canonical raw leaf. */
int EspMapRuntime_getLine(uint32_t index,EspMapLine* out){return EspMapRuntime_getLineBase(index,out);}
/* Historical corpus keeps its pre-opened fixture. Only the resource
 * transaction exercises the real catalog's explicit name-read lease. */
int EspAssetPack_isOpen(void){return resourceProjection?(int)resourcePackOpen:1;}
int EspAssetPack_open(const char* path){
    assert(resourceProjection&&!resourcePackOpen&&path&&!strcmp(path,ESP_ASSET_PACK_DEFAULT_PATH));
    resourcePackOpen=1U;return 1;
}
void EspAssetPack_close(void){assert(resourceProjection&&resourcePackOpen);resourcePackOpen=0U;}
int EspAssetPack_findEntry(const char* name,EspAssetPackEntry* entry){
    assert(resourceProjection&&resourcePackOpen&&entry&&name&&(!strcmp(name,"/entities.db")||!strcmp(name,"entities.db")));
    memset(entry,0,sizeof *entry);entry->size=defBytes;return 1;
}
void hostResourceFailName(unsigned fail){assert(resourceProjection&&!resourcePackOpen);resourcePackFail=fail;}
int EspAssetPack_readRange(const EspAssetPackEntry* e,uint32_t offset,void* out,size_t len){
    if (!e||e->size!=defBytes||offset>defBytes||len>defBytes-offset) return 0;
    if(resourceProjection){assert(resourcePackOpen);if(resourcePackFail)return 0;}
    ++packReads;memcpy(out,rawDefs+offset,len);return 1;
}
void* heap_caps_realloc(void* ptr,size_t bytes,unsigned int caps){(void)caps;++allocCalls;return realloc(ptr,bytes);}
void* heap_caps_malloc(size_t bytes,unsigned int caps){(void)caps;++allocCalls;return malloc(bytes);}
void heap_caps_free(void* ptr){free(ptr);}

/* Real public sprite projection TU, with explicitly fresh external owners.
 * The public topology getters are controlled adapters to actual Base leaves;
 * the ActionEngine/MonsterCombat composition itself is NOT qualified here. */
/* Keep earlier corpus seams unchanged; enable the actual crate projection
 * only during its dedicated transaction audit. Renaming is host-link-only. */
static unsigned crateProjection,crateAllocCalls,crateFreeCalls;
void* hostCrateCalloc(size_t n,size_t size){++crateAllocCalls;return calloc(n,size);}
void hostCrateFree(void* p){++crateFreeCalls;free(p);}
int hostRealCrateApplyMapSprite(uint32_t index,EspMapSprite* s);
void hostSetCrateMap(void);
int EspNativeGameplayCrateState_applyMapSprite(uint32_t index,EspMapSprite* s){
    assert(s);++overlayCalls;
    return crateProjection?hostRealCrateApplyMapSprite(index,s):1;
}
int EspNativeGameplayPlayerResources_isConsumed(uint32_t index){
    return resourceProjection?hostRealResourceConsumed(index):index==consumedIndex;
}
int EspNativeGameplayActionEngine_getVisualState(uint32_t index,uint8_t* v){return EspMapSpriteTopology_getVisualStateBase(index,v);}
int EspNativeGameplayActionEngine_getEntity(uint32_t index,uint8_t* t,uint8_t* sub,uint16_t* s,uint16_t* o){return EspMapSpriteTopology_getEntityBase(index,t,sub,s,o);}
int EspNativeGameplayMonsterAttackVisual_apply(uint32_t index,uint8_t* v){(void)index;(void)v;return 0;}
int EspMapSpriteTopology_getVisualState(uint32_t index,uint8_t* v){
    if(deathProjection)return hostCombatVisual(index,v);
    return EspMapSpriteTopology_getVisualStateBase(index,v);
}
int EspMapSpriteTopology_getEntity(uint32_t index,uint8_t* t,uint8_t* sub,uint16_t* s,uint16_t* o){
    if(deathProjection)return hostCombatEntity(index,t,sub,s,o);
    if(!EspMapSpriteTopology_getEntityBase(index,t,sub,s,o))return 0;
    return !crateProjection||EspNativeGameplayCrateState_applyEntity(index,t,sub,s);
}
/* Controlled logical MonsterState records, sourced from real BSP topology.
 * Actual position and publication TUs are linked. The bridge owns a controlled
 * renderer and player; no native AI planning or MonsterState init claim. */
static EspNativeGameplayMonsterRecord monsterRecords[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
static EspNativeGameplayMonsterView monsterView;
const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void){
    return realMonsterState?hostRealMonsterView():(monsterView.count?&monsterView:NULL);
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t index){
    if(realMonsterState)return hostRealMonsterFind(index);
    for(unsigned i=0;i<monsterView.count;++i)
        if(monsterRecords[i].spriteIndex==index)return &monsterRecords[i];
    return NULL;
}
unsigned hostPublishExercise(const EspNativeGameplayMonsterPositionRecord* before,
                             const EspNativeGameplayMonsterPositionRecord* after,
                             uint8_t subtype, unsigned checkpoint);
int EspNativeGameplayMonsterAttackVisual_isPoseSprite(uint32_t index){(void)index;return 0;}

static uint8_t topologyCopy[7*N];

static void compareOwner(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    assert(v&&v->spriteCount==ns&&v->storageBytes==7*ns);
    memcpy(topologyCopy,v->storage,v->storageBytes);
    uint32_t fnv=v->stateFNV1a;
    unsigned alloc=allocCalls,reads=packReads,calls=overlayCalls;
    unsigned entity=2,order=0,divergence=0,linked=0,existCount=0,firstLinked=UINT32_MAX;
    for(unsigned i=0;i<ns;++i){
        EspNativeSubtype10InitialSprite row;
        uint8_t type,sub,visual;
        uint16_t link,rank;
        assert(EspNativeSubtype10InitialSprite_read(i,&row));
        assert(EspMapSpriteTopology_getEntityBase(i,&type,&sub,&link,&rank));
        assert(EspMapSpriteTopology_getVisualStateBase(i,&visual));
        Entity_t* e=entity<(unsigned)g.firstDropIndex?&g.entities[entity]:NULL;
        int exists=e&&(unsigned)(e->info&65535)==i+1;
        assert(exists==row.exists&&exists==!!(link&ESP_MAP_SPRITE_TOPOLOGY_EXISTS));
        if(!exists){assert(type==UINT8_MAX&&link==0&&rank==0);continue;}
        ++entity;++existCount;
        assert(type==e->def->eType&&sub==e->def->eSubType);
        assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_HAS_SPRITE_ENT)==(render.mapSprites[i].ent==e));
        assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)==!!(e->info&0x4000000));
        if(row.tile==UINT16_MAX){assert(rank==0);continue;}
        ++linked;
        assert(rank==++order);
        if(firstLinked==UINT32_MAX)firstLinked=i;
        unsigned actual=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        if(actual!=row.tile){
            /* Classify only the known missing Render nudge, not arbitrary drift.
             * The raw placement is also an extracted original Game.c fragment. */
            Sprite_t raw=render.mapSprites[i];
            raw.x=rawSprites[i*5]*8;raw.y=rawSprites[i*5+1]*8;
            assert(actual==original_sprite_tile(&raw));
            assert(row.tile==(unsigned)e->linkIndex);
            ++divergence;
            printf("[SUBTYPE10-P3B-B4D-NUDGE] map=%s sprite=%u type=%u owner=%u original=%u info=%08x\n",
                   map,i,type,actual,row.tile,(unsigned)raw.info);
        }
    }
    assert(entity==(unsigned)g.firstDropIndex&&v->entityCount==existCount&&v->linkedCount==linked&&v->nextLinkOrder==order);
    /* Source + actual Base getters must not call public projection, PAK,
     * allocator or change any bytes even when another overlay is polluted. */
    assert(allocCalls==alloc&&packReads==reads&&overlayCalls==calls);
    assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    assert(EspMapSpriteTopology_resetMutableFromRuntime());
    assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));

    /* Deliberate adverse control: existing reset uses public resource overlay.
     * Demonstrate why it is not an immutable reset and cannot certify a live
     * occupancy provider. Base queries do not observe or mutate the overlay. */
    assert(firstLinked!=UINT32_MAX);
    consumedIndex=firstLinked;
    calls=overlayCalls;alloc=allocCalls;reads=packReads;
    uint8_t type,sub,visual;uint16_t link,rank;
    assert(EspMapSpriteTopology_getEntityBase(firstLinked,&type,&sub,&link,&rank));
    assert(EspMapSpriteTopology_getVisualStateBase(firstLinked,&visual));
    assert(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED);
    assert(overlayCalls==calls&&allocCalls==alloc&&packReads==reads);
    assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    assert(EspMapSpriteTopology_resetMutableFromRuntime());
    assert(EspMapSpriteTopology_getEntityBase(firstLinked,&type,&sub,&link,&rank));
    assert(!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)&&rank==0);
    assert(v->stateFNV1a!=fnv&&overlayCalls>calls);
    consumedIndex=UINT32_MAX;
    assert(EspMapSpriteTopology_resetMutableFromRuntime());
    assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    printf("[SUBTYPE10-P3B-B4D-OWNER] %s map=%s rows=%u entities=%u linked=%u nudgeDelta=%u reset=exact pollutedReset=observed baseRead=pure storage=%u\n",
           divergence?"DIVERGENCE":"PARITY",map,ns,existCount,linked,divergence,(unsigned)v->storageBytes);
}


_Static_assert(sizeof(EspNativeSubtype10LineLife)==6,"compact value leaf");
static Game_t savedGame;
static Render_t savedRender;
static unsigned lifeSteps,lifeNoops,lifeInvalid,lifeRemoves,lifeRelinks,lifeDefChanges,lifeSourceOpen,lifeSyntheticCycles;
static Entity_t* lineEntity(unsigned source){
    for(int i=g.firstSpecialEntityIndex;i<=g.lastSpecialEntityIndex;++i)
        if((unsigned)(g.entities[i].info&65535)==source+1)return &g.entities[i];
    return NULL;
}
static EspNativeSubtype10LineLife lifeRead(unsigned source,Entity_t* e){
    Line_t* l=&render.lines[source];
    EspNativeSubtype10LineLife result={(uint16_t)l->texture,UINT8_MAX,UINT8_MAX,0,0};
    if(e){
        assert(e->def);
        result.type=(uint8_t)e->def->eType;result.subtype=(uint8_t)e->def->eSubType;
        result.bits|=ESP_SUBTYPE10_LINE_EXISTS;
        if(e->info&0x4000000)result.bits|=ESP_SUBTYPE10_LINE_LINKED;
    }
    if(l->flags&64)result.bits|=ESP_SUBTYPE10_LINE_OPEN;
    if(l->flags&1024)result.bits|=ESP_SUBTYPE10_LINE_LOCKED;
    return result;
}
static unsigned readChain(unsigned tile,Entity_t** rows){
    unsigned n=0;Entity_t* prev=NULL;
    for(Entity_t* e=g.entityDb[tile];e;e=e->nextOnTile){
        assert(n<2*N+10);
        assert(e->prevOnTile==prev||e==&g.entities[0]);
        for(unsigned j=0;j<n;++j)assert(rows[j]!=e);
        rows[n++]=e;prev=e;
    }
    return n;
}
static Entity_t* beforeChain[2*N+10];
static Entity_t* afterChain[2*N+10];
static int lifeStep(unsigned source,unsigned cmd,unsigned eventFlags,unsigned force){
    Entity_t* e=lineEntity(source);
    Line_t* l=&render.lines[source];
    EspNativeSubtype10LineLife before=lifeRead(source,e),after={65535,77,88,99,66},sentinel=after;
    unsigned flags=(unsigned)l->flags;
    int result=EspNativeSubtype10LineLife_step(&before,flags,cmd,eventFlags,force,&after);
    unsigned tile=e?(unsigned)e->linkIndex:0;
    unsigned n=e?readChain(tile,beforeChain):0;
    unsigned removes=removeCalls;
    ++lifeSteps;
    if(result==ESP_SUBTYPE10_LINE_INVALID){
        assert(!memcmp(&after,&sentinel,sizeof after));
        assert(e&&(before.bits&ESP_SUBTYPE10_LINE_LINKED)&&
               (before.bits&ESP_SUBTYPE10_LINE_OPEN)&&!(before.bits&ESP_SUBTYPE10_LINE_LOCKED));
        assert(cmd==ESP_SUBTYPE10_LINE_CMD_CLOSE||cmd==ESP_SUBTYPE10_LINE_MOVE);
        /* Actual legacy blindly prepends an already-linked entity. Detect
         * a cycle without following it indefinitely; caller restores snapshot. */
        assert(Game_performDoorEvent(&g,(int)cmd,(int)source,(int)eventFlags));
        Entity_t* cursor=g.entityDb[tile];
        unsigned count=0;
        while(cursor&&count<=n){cursor=cursor->nextOnTile;++count;}
        assert(cursor!=NULL);
        ++lifeInvalid;
        return 0;
    }
    if(cmd==ESP_SUBTYPE10_LINE_CMD_LOCK||cmd==ESP_SUBTYPE10_LINE_CMD_UNLOCK)
        Game_setLineLocked(&g,(int)source,cmd==ESP_SUBTYPE10_LINE_CMD_LOCK,force!=0);
    else if(cmd==ESP_SUBTYPE10_LINE_CMD_REMOVE){
        assert(e);Game_remove(&g,e);++lifeRemoves;
        assert(removeCalls==removes+1&&removeFlags==256&&
               removeX==l->vert1.x+(l->vert2.x-l->vert1.x)/2&&
               removeY==l->vert1.y+(l->vert2.y-l->vert1.y)/2);
    }else{
        assert(Game_performDoorEvent(&g,(int)cmd,(int)source,(int)eventFlags)==(result==ESP_SUBTYPE10_LINE_APPLIED));
    }
    if(cmd!=ESP_SUBTYPE10_LINE_CMD_REMOVE)assert(removeCalls==removes);
    EspNativeSubtype10LineLife actual=lifeRead(source,e);
    assert(!memcmp(&after,&actual,sizeof actual));
    assert(((unsigned)l->flags&~(64U|1024U))==(flags&~(64U|1024U)));
    if(result==ESP_SUBTYPE10_LINE_NOOP)++lifeNoops;
    if(before.type!=after.type||before.subtype!=after.subtype)++lifeDefChanges;
    if(e){
        assert((unsigned)e->linkIndex==tile);
        unsigned was=!!(before.bits&ESP_SUBTYPE10_LINE_LINKED),now=!!(after.bits&ESP_SUBTYPE10_LINE_LINKED);
        unsigned m=readChain(tile,afterChain),j=0;
        if(!was&&now){assert(m&&afterChain[j++]==e);++lifeRelinks;}
        for(unsigned i=0;i<n;++i){
            if(was&&!now&&beforeChain[i]==e)continue;
            assert(j<m&&afterChain[j++]==beforeChain[i]);
        }
        assert(j==m);
        if(!now)assert(!e->nextOnTile&&!e->prevOnTile);
    }
    return 1;
}
static void lifeRestore(void){g=savedGame;render=savedRender;}
static void compareLineLife(unsigned nl,const char* map){
    savedGame=g;savedRender=render;
    for(unsigned i=0;i<nl;++i){
        Entity_t* e=lineEntity(i);
        EspNativeSubtype10LineLife initial=lifeRead(i,e);
        if(e&&(initial.bits&ESP_SUBTYPE10_LINE_OPEN))++lifeSourceOpen;
        /* Test both guards and accepted transitions from true source state. */
        (void)lifeStep(i,ESP_SUBTYPE10_LINE_CMD_CLOSE,0,0);
        lifeRestore();
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_LOCK,0,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_OPEN,0,0)); /* locked rejects */
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_UNLOCK,0,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_LOCK,0,1));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_UNLOCK,0,1));
        if(e){
            assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_REMOVE,0,0));
            assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_REMOVE,0,0));
        }
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_OPEN,0,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_CLOSE,0,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_OPEN,0,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_MOVE,1280,0));
        assert(lifeStep(i,ESP_SUBTYPE10_LINE_MOVE,0,0));
        lifeRestore();
        /* Independent clean OPEN -> CLOSE on a source-closed entity,
         * and a synthetic source-open-but-linked anomaly on each entity. */
        if(e){
            render.lines[i].flags&=~(64|1024);
            assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_OPEN,0,0));
            assert(lifeStep(i,ESP_SUBTYPE10_LINE_CMD_CLOSE,0,0));
            lifeRestore();
            render.lines[i].flags|=64;render.lines[i].flags&=~1024;
            assert(!lifeStep(i,ESP_SUBTYPE10_LINE_CMD_CLOSE,0,0));
            ++lifeSyntheticCycles;
            lifeRestore();
        }
    }
    assert(!memcmp(&savedGame,&g,sizeof g)&&!memcmp(&savedRender,&render,sizeof render));
    /* Explicit malformed/no-entity REMOVE cases: unchanged output. */
    EspNativeSubtype10LineLife before={0,UINT8_MAX,UINT8_MAX,0,0},out={42,1,2,3,4},copy=out;
    assert(EspNativeSubtype10LineLife_step(&before,0,ESP_SUBTYPE10_LINE_CMD_REMOVE,0,0,&out)==ESP_SUBTYPE10_LINE_INVALID&&!memcmp(&out,&copy,sizeof out));
    before.bits=ESP_SUBTYPE10_LINE_LINKED;
    assert(EspNativeSubtype10LineLife_step(&before,0,ESP_SUBTYPE10_LINE_CMD_OPEN,0,0,&out)==ESP_SUBTYPE10_LINE_INVALID&&!memcmp(&out,&copy,sizeof out));
    printf("[SUBTYPE10-P3B-B4E-LIFE] PASS map=%s lines=%u steps=%u noops=%u duplicateRejected=%u sourceOpenEntities=%u syntheticCycles=%u removes=%u relinks=%u defChanges=%u restored=exact\n",
           map,nl,lifeSteps,lifeNoops,lifeInvalid,lifeSourceOpen,lifeSyntheticCycles,lifeRemoves,lifeRelinks,lifeDefChanges);
}


/* Actual packed native line and texture owners: demonstrate which original
 * membership histories cannot be reconstructed from their current bytes.
 * No script dispatch, renderer scope or real ActionEngine owner in this seam. */

/* b4f-b2: actual raw native relink transactions, with original pointer-chain
 * differential on real map entities. Destination choices are artificial
 * topology operations, NOT admitted movement through walls or doors.
 * The native owner is sprite-only; original line/wall suffixes are frozen
 * witnesses, not a qualified native mixed-chain provider. */
static void checkRawSpriteSubsequence(unsigned ns,unsigned tile){
    unsigned count=0,previousOrder=65536U;
    for(Entity_t* e=g.entityDb[tile];e;e=e->nextOnTile){
        if(e==&g.entities[0]||(e->info&0x200000))continue;
        assert(e>=g.entities+2&&e<g.entities+g.firstDropIndex);
        unsigned i=(unsigned)(e->info&65535)-1U;
        uint8_t type,sub;uint16_t link,rank;
        assert(i<ns&&EspMapSpriteTopology_getEntityBase(i,&type,&sub,&link,&rank));
        assert(type==e->def->eType&&sub==e->def->eSubType);
        assert((link&(ESP_MAP_SPRITE_TOPOLOGY_EXISTS|ESP_MAP_SPRITE_TOPOLOGY_LINKED))==
               (ESP_MAP_SPRITE_TOPOLOGY_EXISTS|ESP_MAP_SPRITE_TOPOLOGY_LINKED));
        assert((link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile&&rank>0U&&rank<previousOrder);
        previousOrder=rank;++count;
        assert(count<=ns);
    }
    unsigned nativeCount=0;
    for(unsigned i=0;i<ns;++i){
        uint8_t type,sub;uint16_t link,rank;
        assert(EspMapSpriteTopology_getEntityBase(i,&type,&sub,&link,&rank));
        if((link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)&&
           (link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)==tile)++nativeCount;
    }
    assert(count==nativeCount);
}
static void checkRelinkChain(unsigned tile,Entity_t** old,unsigned count,
                             Entity_t* moved,int insert){
    Entity_t* cursor=g.entityDb[tile];Entity_t* prev=NULL;Entity_t* firstMatch=NULL;
    if(insert){
        assert(cursor==moved&&cursor->prevOnTile==NULL&&cursor->linkIndex==(int)tile);
        if((UINT32_C(1)<<cursor->def->eType)&0x3f87U)firstMatch=cursor;
        prev=cursor;cursor=cursor->nextOnTile;
    }
    for(unsigned i=0;i<count;++i){
        if(old[i]==moved){assert(!insert);continue;}
        assert(cursor==old[i]&&cursor->def);
        assert(cursor==&g.entities[0]||cursor->prevOnTile==prev);
        if(!firstMatch&&((UINT32_C(1)<<cursor->def->eType)&0x3f87U))firstMatch=cursor;
        prev=cursor;cursor=cursor->nextOnTile;
    }
    assert(cursor==NULL);
    assert(Game_findMapEntityXYFlag(&g,(int)(tile%32U)*64+32,
               (int)(tile/32U)*64+32,0x3f87)==firstMatch);
}
static unsigned destinationKind(unsigned tile){
    Entity_t* e=g.entityDb[tile];
    if(!e)return 0U;
    if(e==&g.entities[0])return 3U;
    return (e->info&0x200000)?2U:1U;
}
static void compareSpriteRelinks(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    assert(v&&v->spriteCount==ns&&v->storageBytes==7U*ns);
    EspMapSpriteTopologyView baseline;
    memcpy(&baseline,v,sizeof baseline);
    memcpy(topologyCopy,v->storage,v->storageBytes);
    savedGame=g;
    Canvas savedCanvas=canvas;
    unsigned alloc=allocCalls,reads=packReads,calls=overlayCalls;
    unsigned moves[4]={0,0,0,0},rejected=0,stale=0,nested=0,linked=0;
    unsigned available[4]={0,0,0,0};
    for(unsigned t=0;t<1024U;++t)++available[destinationKind(t)];
    unsigned entity=2U;
    for(unsigned i=0;i<ns;++i){
        uint8_t type,sub;uint16_t link,rank;
        EspMapSpriteTopologyRelink tx;
        assert(EspMapSpriteTopology_getEntityBase(i,&type,&sub,&link,&rank));
        Entity_t* e=entity<(unsigned)g.firstDropIndex?&g.entities[entity]:NULL;
        int exists=e&&(unsigned)(e->info&65535)==i+1U;
        assert(exists==!!(link&ESP_MAP_SPRITE_TOPOLOGY_EXISTS));
        if(exists)++entity;
        if(!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)){
            assert(!EspMapSpriteTopology_prepareRelink((uint16_t)i,0U,&tx));
            ++rejected;continue;
        }
        assert(exists&&rank&&e->info&0x4000000);
        ++linked;
        unsigned src=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        assert(e->linkIndex==(int)src);
        assert(!EspMapSpriteTopology_prepareRelink((uint16_t)i,(uint16_t)src,&tx));
        assert(!EspMapSpriteTopology_prepareRelink((uint16_t)i,1024U,&tx));
        rejected+=2U;
        for(unsigned kind=0;kind<4U;++kind){
            unsigned dst=0;
            while(dst<1024U&&(dst==src||destinationKind(dst)!=kind))++dst;
            if(dst==1024U){
                assert(available[kind]==0U||
                       (available[kind]==1U&&destinationKind(src)==kind));
                continue;
            }
            unsigned elsewhere=(dst+1U)%1024U;
            if(elsewhere==src)elsewhere=(elsewhere+1U)%1024U;
            canvas.destX=(int)(elsewhere%32U)*64+32;
            canvas.destY=(int)(elsewhere/32U)*64+32;
            unsigned n=readChain(src,beforeChain),m=readChain(dst,afterChain);
            assert(n>0U);
            assert(EspMapSpriteTopology_prepareRelink((uint16_t)i,(uint16_t)dst,&tx));
            assert(!memcmp(&baseline,v,sizeof baseline)&&
                   !memcmp(topologyCopy,v->storage,v->storageBytes));
            assert(tx.sourceTile==src&&tx.destTile==dst&&tx.spriteIndex==i);
            assert(tx.linkStateBefore==link&&tx.linkOrderBefore==rank&&
                   tx.nextLinkOrderBefore==baseline.nextLinkOrder);
            assert(tx.linkStateAfter==((link&~ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK)|dst)&&
                   tx.linkOrderAfter==baseline.nextLinkOrder+1U);
            assert(!EspMapSpriteTopology_rollbackPreparedRelink(&tx));
            assert(EspMapSpriteTopology_commitPreparedRelink(&tx));
            assert(!EspMapSpriteTopology_commitPreparedRelink(&tx));
            stale+=2U;
            Game_unlinkEntity(&g,e);
            Game_linkEntity(&g,e,(int)(dst%32U),(int)(dst/32U));
            checkRelinkChain(src,beforeChain,n,e,0);
            checkRelinkChain(dst,afterChain,m,e,1);
            checkRawSpriteSubsequence(ns,src);
            checkRawSpriteSubsequence(ns,dst);
            uint8_t newType,newSub;uint16_t newLink,newRank;
            assert(EspMapSpriteTopology_getEntityBase(i,&newType,&newSub,&newLink,&newRank));
            assert(newType==type&&newSub==sub&&newLink==tx.linkStateAfter&&
                   newRank==tx.linkOrderAfter&&v->nextLinkOrder==newRank);
            assert(v->linkedCount==baseline.linkedCount&&v->entityCount==baseline.entityCount&&
                   v->stateFNV1a!=baseline.stateFNV1a);
            /* One real second relink per map; stale first rollback must fail
             * with no change. Both native and original follow head insertion. */
            if(!nested){
                unsigned next=elsewhere;
                EspMapSpriteTopologyRelink second;
                assert(EspMapSpriteTopology_prepareRelink((uint16_t)i,(uint16_t)next,&second));
                assert(EspMapSpriteTopology_commitPreparedRelink(&second));
                uint32_t nestedFNV=v->stateFNV1a;
                uint16_t nestedOrder=v->nextLinkOrder;
                assert(!EspMapSpriteTopology_rollbackPreparedRelink(&tx));
                assert(v->stateFNV1a==nestedFNV&&v->nextLinkOrder==nestedOrder);
                Game_unlinkEntity(&g,e);
                Game_linkEntity(&g,e,(int)(next%32U),(int)(next/32U));
                assert(g.entityDb[next]==e);
                checkRawSpriteSubsequence(ns,dst);
                checkRawSpriteSubsequence(ns,next);
                assert(EspMapSpriteTopology_rollbackPreparedRelink(&second));
                Game_unlinkEntity(&g,e);
                Game_linkEntity(&g,e,(int)(dst%32U),(int)(dst/32U));
                checkRelinkChain(dst,afterChain,m,e,1);
                checkRawSpriteSubsequence(ns,dst);
                ++nested;++stale;
            }
            assert(EspMapSpriteTopology_rollbackPreparedRelink(&tx));
            assert(!EspMapSpriteTopology_rollbackPreparedRelink(&tx));
            ++stale;
            assert(!memcmp(&baseline,v,sizeof baseline)&&
                   !memcmp(topologyCopy,v->storage,v->storageBytes));
            /* Fixture reset preserves exact original pointer order; a normal
             * legacy relink back would prepend instead of restoring old rank. */
            g=savedGame;
            ++moves[kind];
        }
    }
    assert(entity==(unsigned)g.firstDropIndex&&linked==baseline.linkedCount&&nested==1U);
    assert(!memcmp(&baseline,v,sizeof baseline)&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    assert(!memcmp(&g,&savedGame,sizeof g));
    canvas=savedCanvas;
    assert(alloc==allocCalls&&reads==packReads&&calls==overlayCalls);
    printf("[SUBTYPE10-P3B-B4F-B2-RELINK] PASS map=%s linked=%u empty=%u sprite=%u line=%u wall=%u rejected=%u stale=%u nested=%u restored=exact allocation=none provider=INVALID\n",
           map,linked,moves[0],moves[1],moves[2],moves[3],rejected,stale,nested);
}


/* Actual 8-byte spatial owner, actual topology, actual native publisher,
 * renderer projection and process RNG. Build logical enemy records from
 * source definitions rather than pretending to run MonsterState initialization. */

static void compareCrates(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    const uint8_t types[9]={3,3,4,3,6,6,6,6,6};
    const uint8_t subs[9]={23,22,25,21,0,1,2,3,4};
    uint16_t targets[9],crates[ESP_NATIVE_GAMEPLAY_CRATE_MAX_TRANSFORMS];
    unsigned count=0,transforms=0,linked=0,rolls=0;
    for(unsigned i=0;i<9U;++i){
        EntityDef_t* def=EntityDef_find(&manager,types[i],subs[i]);
        assert(def);targets[i]=(uint16_t)def->tileIndex;
    }
    hostSetCrateMap();crateProjection=1U;
    assert(EspNativeGameplayCrateState_ensure());
    assert(crateAllocCalls==1U);
    const EspNativeGameplayCrateStateView* cv=EspNativeGameplayCrateState_view();
    assert(cv&&cv->active&&!cv->fatal);
    for(unsigned i=0;i<ns;++i){
        uint8_t t,s;uint16_t l,o;
        assert(EspMapSpriteTopology_getEntityBase(i,&t,&s,&l,&o));
        if(t!=12U||s!=2U||!(l&ESP_MAP_SPRITE_TOPOLOGY_EXISTS))continue;
        assert(count<ESP_NATIVE_GAMEPLAY_CRATE_MAX_TRANSFORMS);
        crates[count++]=(uint16_t)i;
        if(l&ESP_MAP_SPRITE_TOPOLOGY_LINKED)++linked;
    }
    assert(count==cv->crateCount);
    EspNativeGameplayCrateTransformSnapshot initial,snap,restored;
    assert(EspNativeGameplayCrateState_snapshot(&initial)&&initial.transformedCount==0U);
    memcpy(topologyCopy,v->storage,v->storageBytes);
    uint32_t fnv=v->stateFNV1a;
    unsigned alloc=allocCalls,reads=packReads,ca=crateAllocCalls;
    /* Independent threshold table from Entity_died; no actual combat/RNG call. */
    for(unsigned first=0;first<256U;++first){
        unsigned needs=first>=150U&&first<213U;
        assert(EspNativeGameplayCrateState_requiresSecondRng((uint8_t)first)==(int)needs);
        for(unsigned second=0;second<(needs?256U:1U);++second){
            EspNativeGameplayCrateOutcome outcome;uint16_t def;
            assert(EspNativeGameplayCrateState_resolveOutcome((uint8_t)first,(uint8_t)second,
                                                              (uint8_t)needs,&outcome,&def));
            if(first<2U)assert(outcome==ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_TRAPPED_REMOVE&&def==0U);
            else if(first>=213U)assert(outcome==ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_BREAK_REMOVE&&def==0U);
            else{
                unsigned k=first<4U?0U:first<12U?1U:first<24U?2U:first<150U?3U:4U+second%5U;
                assert(outcome==ESP_NATIVE_GAMEPLAY_CRATE_OUTCOME_TRANSFORM&&def==targets[k]);
            }
            assert(!EspNativeGameplayCrateState_resolveOutcome((uint8_t)first,(uint8_t)second,
                                                               (uint8_t)!needs,&outcome,&def));
            ++rolls;
        }
    }
    for(unsigned i=0;i<count;++i){
        uint16_t sprite=crates[i],link,rank;
        uint8_t t,s;
        EspMapSprite raw,projected;
        assert(EspMapRuntime_getMapSpriteBase(sprite,&raw));
        assert(EspMapSpriteTopology_getEntityBase(sprite,&t,&s,&link,&rank));
        assert(!EspNativeGameplayCrateState_transform(sprite,UINT16_MAX));
        for(unsigned k=0;k<9U;++k){
            assert(EspNativeGameplayCrateState_transform(sprite,targets[k]));
            assert(EspNativeGameplayCrateState_transform(sprite,targets[k])); /* idempotent */
            assert(!EspNativeGameplayCrateState_transform(sprite,targets[(k+1U)%9U]));
            assert(EspMapSpriteTopology_getEntity(sprite,&t,&s,&link,&rank));
            uint8_t bt,bs;uint16_t bl,bo;
            assert(EspMapSpriteTopology_getEntityBase(sprite,&bt,&bs,&bl,&bo));
            assert(bt==12U&&bs==2U&&t==types[k]&&s==subs[k]&&rank==bo);
            assert(link==(bl&~ESP_MAP_SPRITE_TOPOLOGY_ALIVE));
            assert(EspMapRuntime_getMapSprite(sprite,&projected));
            assert(projected.x==raw.x&&projected.y==raw.y&&
                   projected.info==((raw.info&0xfffffe00UL)|targets[k]));
            assert(!EspNativeGameplayCrateState_rollbackTransform(sprite,targets[(k+1U)%9U]));
            assert(EspNativeGameplayCrateState_rollbackTransform(sprite,targets[k]));
            assert(!EspNativeGameplayCrateState_rollbackTransform(sprite,targets[k]));
            assert(EspNativeGameplayCrateState_snapshot(&restored)&&
                   !memcmp(&initial,&restored,sizeof initial));
            ++transforms;
        }
    }
    /* Restore a multi-crate canonical bitset and nibble-code image. */
    for(unsigned i=count;i>0U;--i)
        assert(EspNativeGameplayCrateState_transform(crates[i-1U],targets[(i-1U)%9U]));
    assert(EspNativeGameplayCrateState_snapshot(&snap)&&snap.transformedCount==count);
    assert(EspNativeGameplayCrateState_snapshotFileShapeValid(&snap,runtime.arenaFNV1a,1U));
    assert(!EspNativeGameplayCrateState_snapshotShapeValid(&snap,runtime.arenaFNV1a^1U,1U));
    assert(allocCalls==alloc&&packReads==reads&&crateAllocCalls==ca);
    EspNativeGameplayCrateState_reset();
    assert(crateFreeCalls==1U);
    assert(EspNativeGameplayCrateState_restore(&snap));
    assert(crateAllocCalls==ca+1U);
    assert(EspNativeGameplayCrateState_snapshot(&restored)&&!memcmp(&snap,&restored,sizeof snap));
    for(unsigned i=0;i<count;++i){
        uint16_t def;
        assert(EspNativeGameplayCrateState_effectiveDefTile(crates[i],&def)&&def==targets[i%9U]);
    }
    assert(EspNativeGameplayCrateState_restore(&initial));
    assert(EspNativeGameplayCrateState_snapshot(&restored)&&!memcmp(&initial,&restored,sizeof initial));
    assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    assert(allocCalls==alloc&&packReads==reads);
    EspNativeGameplayCrateState_reset();crateProjection=0U;
    assert(crateAllocCalls==crateFreeCalls);
    printf("[SUBTYPE10-P3B-B4F-B4-CRATE] PASS map=%s crates=%u linked=%u transforms=%u rollCases=%u checkpoint=1 restored=exact provider=INVALID\n",
           map,count,linked,transforms,rolls);
}


/* Differential lifecycle contract, separate from the production death path.
 * Three deterministic death rolls per witness, with the original raise flag
 * writes between them. No synthetic raise is admitted into gameplay. */
extern void hostDropOnceBegin(uint32_t first,uint32_t second,uint32_t third);
extern uint32_t hostDropOnceDraw(void);
extern void hostDropOnceEnd(void);
static void compareDropOnce(const char* map){
    const uint16_t count=(uint16_t)monsterView.count;
    const uint32_t arena=runtime.arenaFNV1a;
    uint32_t roster=2166136261U;
    for(unsigned i=0;i<count;++i){
        const EspNativeGameplayMonsterRecord* m=&monsterRecords[i];
        const uint8_t identity[]={(uint8_t)m->spriteIndex,(uint8_t)(m->spriteIndex>>8U),
            (uint8_t)m->defTile,(uint8_t)(m->defTile>>8U),m->subtype};
        for(unsigned j=0;j<sizeof identity;++j)roster=(roster^identity[j])*16777619U;
    }
    EspNativeMonsterDropOnce fresh,owner,unknown;
    assert(EspNativeMonsterDropOnce_init(&fresh,arena,roster,count,1U));
    assert(EspNativeMonsterDropOnce_init(&unknown,arena,roster,count,0U));
    assert(EspNativeMonsterDropOnce_shapeValid(&fresh,arena,roster,count));
    assert(EspNativeMonsterDropOnce_shapeValid(&unknown,arena,roster,count));
    assert(!EspNativeMonsterDropOnce_shapeValid(&fresh,arena^1U,roster,count));
    assert(!EspNativeMonsterDropOnce_shapeValid(&fresh,arena,roster^1U,count));
    assert(!EspNativeMonsterDropOnce_shapeValid(&fresh,arena,roster,(uint16_t)(count+1U)));
    owner=fresh;
    EspNativeMonsterDropOnce bad=fresh;
    bad.reserved=1U;
    assert(!EspNativeMonsterDropOnce_restore(&owner,&bad,arena,roster,count));
    assert(!memcmp(&owner,&fresh,sizeof owner));
    if(count<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT){
        bad=fresh;EspNativeMonsterDropOnce_write(&bad,count,1U);
        assert(!EspNativeMonsterDropOnce_restore(&owner,&bad,arena,roster,count));
    }
    EspNativeGameplayMonsterDrop_reset();
    EspNativeGameplayMonsterDropSnapshot empty,after;
    assert(EspNativeGameplayMonsterDrop_snapshot(&empty));
    unsigned probes=0,draws=0,spend=0,spentNoItem=0,blocked=0,excluded=0,low=0;
    unsigned unknownRefused=0,unknownSafe=0,rollback=0,pool=0;
    unsigned reads=packReads,alloc=allocCalls;
    static const unsigned n5s[]={0,75,76,114,115,229,230,232,237,242,243,255};
    for(uint16_t i=0;i<count;++i){
        const EspNativeGameplayMonsterRecord* m=&monsterRecords[i];
        int32_t parm;
        assert(EspEntityDefTypeCatalog_getParm(m->defTile,&parm));
        EspNativeMonsterDropOncePlan plan;
        assert(EspNativeMonsterDropOnce_read(&unknown,arena,roster,count,i)==ESP_NATIVE_DROP_ONCE_UNKNOWN);
        owner=unknown;
        assert(EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,50U,&plan));
        assert(!plan.classify&&EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
        assert(!memcmp(&owner,&unknown,sizeof owner));++unknownSafe;
        if(m->subtype==1U||m->subtype==12U||m->subtype==13U){
            assert(EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,0x1ffU,&plan));
            assert(!plan.classify&&EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
            ++unknownSafe;
        }else{
            assert(!EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,0x1ffU,&plan));++unknownRefused;
        }
        assert(!memcmp(&owner,&unknown,sizeof owner));
        bad=fresh;EspNativeMonsterDropOnce_write(&bad,i,ESP_NATIVE_DROP_ONCE_INVALID);
        assert(!EspNativeMonsterDropOnce_restore(&owner,&bad,arena,roster,count));
        assert(!memcmp(&owner,&unknown,sizeof owner));
        for(unsigned branch=0;branch<2U;++branch)
          for(unsigned n5=0;n5<sizeof n5s/sizeof n5s[0];++n5)
            for(unsigned n6=14;n6<=15U;++n6)
              for(unsigned lowByte=50;lowByte<=51U;++lowByte){
                uint32_t rolls[3]={lowByte|((branch+2U*n5s[n5]+512U*n6)<<8U),0x1ffU,0x1ffU};
                unsigned info=0x2000000U;
                int expected[3],type[3],sub[3];unsigned spent[3];
                hostDropOnceBegin(rolls[0],rolls[1],rolls[2]);
                for(unsigned j=0;j<3U;++j){
                    expected[j]=originalDropOnce(&info,m->subtype,parm,&type[j],&sub[j]);
                    spent[j]=!!(info&0x100000U);
                    originalRaiseFlags(&info);
                    assert(!!(info&0x100000U)==spent[j]&&(info&0x40000U));
                    info&=~0x40000U; /* Original death clears alive; not a full death call. */
                }
                hostDropOnceEnd();
                owner=fresh;
                hostDropOnceBegin(rolls[0],rolls[1],rolls[2]);
                for(unsigned j=0;j<3U;++j){
                    const uint32_t roll=hostDropOnceDraw();
                    assert(roll==rolls[j]);++draws;
                    EspNativeMonsterDropOnce before=owner;
                    assert(EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,roll,&plan));
                    assert(!memcmp(&before,&owner,sizeof owner));
                    assert(!EspNativeMonsterDropOnce_commit(&owner,&plan,arena^1U,roster,count));
                    assert(!EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster^1U,count));
                    EspNativeMonsterDropOncePlan forged=plan;forged.classify^=1U;
                    assert(!EspNativeMonsterDropOnce_commit(&owner,&forged,arena,roster,count));
                    assert(!memcmp(&before,&owner,sizeof owner));
                    if(plan.classify){
                        EspNativeGameplayMonsterDropSpawnPlan drop;
                        assert(EspNativeGameplayMonsterDrop_prepare(roll,m,&drop));
                        assert((drop.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN)==expected[j]);
                        if(expected[j])assert(drop.record.type==type[j]&&drop.record.subtype==sub[j]);
                        else ++spentNoItem;
                        ++spend;
                    }else{
                        assert(!expected[j]);
                        if(plan.before==ESP_NATIVE_DROP_ONCE_SPENT)++blocked;
                        else if(m->subtype==1U||m->subtype==12U||m->subtype==13U)++excluded;
                        else ++low;
                    }
                    assert(EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
                    assert((EspNativeMonsterDropOnce_read(&owner,arena,roster,count,i)==ESP_NATIVE_DROP_ONCE_SPENT)==spent[j]);
                    if(plan.classify){
                        assert(!EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
                        EspNativeMonsterDropOnce committed=owner;
                        assert(EspNativeMonsterDropOnce_restore(&owner,&before,arena,roster,count));
                        assert(!memcmp(&owner,&before,sizeof owner));
                        assert(EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
                        assert(!memcmp(&owner,&committed,sizeof owner));++rollback;
                    }
                    /* Only this ordinal may differ, including other 2-bit cells. */
                    EspNativeMonsterDropOnce isolated=fresh;
                    EspNativeMonsterDropOnce_write(&isolated,i,spent[j]?ESP_NATIVE_DROP_ONCE_SPENT:ESP_NATIVE_DROP_ONCE_AVAILABLE);
                    assert(!memcmp(&owner,&isolated,sizeof owner));
                }
                hostDropOnceEnd();++probes;
            }
        if(!pool&&m->subtype!=1U&&m->subtype!=12U&&m->subtype!=13U){
            /* One real pool witness per nonempty eligible map. The original
             * source's entitlement remains spent after pickup, rotating-slot
             * overwrite, and independent pool checkpoint reconstruction. */
            owner=fresh;
            assert(EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,0x1ffU,&plan)&&plan.classify);
            EspNativeGameplayMonsterDropSpawnPlan drop;
            assert(EspNativeGameplayMonsterDrop_prepare(0x1ffU,m,&drop)&&drop.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
            assert(EspNativeGameplayMonsterDrop_commit(&drop));
            assert(EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
            EspNativeMonsterDropOnce committed=owner;
            assert(EspNativeGameplayMonsterDrop_setTaken(drop.slot,1));
            EspNativeGameplayMonsterDrop_recordCommittedPickups(1U);
            assert(!EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,count,m->subtype,0x1ffU,&plan));
            for(unsigned k=0;k<8U;++k){
                EspNativeGameplayMonsterDropSpawnPlan dog;
                assert(EspNativeGameplayMonsterDrop_prepareDogCorpse(20U,32U,32U,&dog));
                assert(EspNativeGameplayMonsterDrop_commit(&dog));
            }
            EspNativeGameplayMonsterDropSnapshot filled;
            assert(EspNativeGameplayMonsterDrop_snapshot(&filled)&&filled.spawnSerial==9U);
            assert(filled.records[drop.slot].type==ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE);
            EspNativeGameplayMonsterDrop_reset();
            assert(EspNativeGameplayMonsterDrop_restore(&filled));
            assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&after,&filled,sizeof after));
            owner=unknown;
            assert(EspNativeMonsterDropOnce_restore(&owner,&committed,arena,roster,count));
            assert(EspNativeMonsterDropOnce_prepare(&owner,arena,roster,count,i,m->subtype,0x1ffU,&plan)&&!plan.classify);
            assert(EspNativeMonsterDropOnce_commit(&owner,&plan,arena,roster,count));
            assert(!memcmp(&owner,&committed,sizeof owner));
            assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&filled,&after,sizeof after));
            assert(EspNativeGameplayMonsterDrop_restore(&empty));
            ++pool;
        }
    }
    assert(draws==3U*probes&&draws==spend+blocked+excluded+low&&rollback==spend);
    assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&empty,&after,sizeof empty));
    assert(allocCalls==alloc&&packReads==reads);
    EspNativeGameplayMonsterDrop_reset();
    printf("[SUBTYPE10-P3B-B4F-B5C-DROPONCE] PASS map=%s roster=%u histories=%u rngWordsEach=%u spent=%u spentNoItem=%u repeatBlocked=%u excluded=%u lowRetry=%u unknownRefused=%u unknownSafe=%u rollback=%u pool=%u ownerBytes=%u provider=INVALID\n",
        map,count,probes,draws,spend,spentNoItem,blocked,excluded,low,unknownRefused,unknownSafe,rollback,pool,(unsigned)sizeof owner);
}

static void compareDrops(const char* map){
    EspNativeGameplayMonsterDropSnapshot initial,snap,after;
    EspNativeGameplayMonsterDrop_reset();
    assert(!EspNativeGameplayMonsterDrop_view());
    assert(EspNativeGameplayMonsterDrop_snapshot(&initial));
    const EspNativeGameplayMonsterDropView* v=EspNativeGameplayMonsterDrop_view();
    assert(v&&v->sourceArenaFNV1a==runtime.arenaFNV1a&&v->visibleCount==0U);
    unsigned alloc=allocCalls,reads=packReads,probes=0,spawns=0,none=0;
    EspNativeGameplayMonsterDropSpawnPlan witness={0};
    static const unsigned n5s[]={0,75,76,114,115,229,230,232,237,242,243,255};
    for(unsigned i=0;i<monsterView.count;++i){
        EspNativeGameplayMonsterRecord* m=&monsterRecords[i];
        int32_t parm;
        assert(EspEntityDefTypeCatalog_getParm(m->defTile,&parm));
        const EspNativeGameplayMonsterPositionRecord* p=EspNativeGameplayMonsterPosition_find(m->spriteIndex);
        assert(p);
        for(unsigned branch=0;branch<2U;++branch)
          for(unsigned n5=0;n5<sizeof n5s/sizeof n5s[0];++n5)
            for(unsigned n6=14;n6<=15U;++n6)
              for(unsigned low=50;low<=51U;++low){
                uint32_t roll=low|((branch+2U*n5s[n5]+512U*n6)<<8U);
                int type,sub;
                int expected=originalDropDefinition(roll,m->subtype,parm,&type,&sub);
                EspNativeGameplayMonsterDropSpawnPlan plan;
                assert(EspNativeGameplayMonsterDrop_prepare(roll,m,&plan));
                ++probes;
                if(!expected){
                    assert(plan.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_NONE&&plan.slot==255U);
                    ++none;
                }else{
                    EntityDef_t* def=EntityDef_find(&manager,(byte)type,(byte)sub);
                    assert(def&&plan.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
                    assert(plan.record.type==type&&plan.record.subtype==sub&&plan.record.defTile==def->tileIndex);
                    assert(plan.record.tileIndex==p->tileIndex&&plan.record.worldX==p->worldX&&plan.record.worldY==p->worldY);
                    assert(plan.slot==0U&&plan.record.spawnOrder==1U&&plan.record.active&&!plan.record.taken);
                    if(!spawns)witness=plan;
                    ++spawns;
                }
            }
    }
    assert(probes==spawns+none);
    assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&initial,&after,sizeof initial));
    unsigned committed=0,taken=0,overwritten=0;
    if(spawns){
        /* Same explicit source can be reused here only to stress the pool;
         * this is NOT repeated deaths/drop-once gameplay. */
        const EspNativeGameplayMonsterRecord* source=NULL;
        for(unsigned i=0;i<monsterView.count;++i){
            EspNativeGameplayMonsterDropSpawnPlan plan;
            assert(EspNativeGameplayMonsterDrop_prepare(witness.dropRoll,&monsterRecords[i],&plan));
            if(plan.outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN&&
               !memcmp(&plan.record,&witness.record,sizeof plan.record)){source=&monsterRecords[i];break;}
        }
        assert(source);
        for(unsigned i=0;i<10U;++i){
            EspNativeGameplayMonsterDropSpawnPlan plan;
            assert(EspNativeGameplayMonsterDrop_prepare(witness.dropRoll,source,&plan));
            assert(plan.slot==i%8U&&plan.record.spawnOrder==i+1U);
            if(v->records[plan.slot].active)++overwritten;
            assert(EspNativeGameplayMonsterDrop_commit(&plan));++committed;
            assert(!EspNativeGameplayMonsterDrop_commit(&plan));
            assert(EspNativeGameplayMonsterDrop_snapshot(&snap));
            unsigned visible=v->visibleCount;
            assert(EspNativeGameplayMonsterDrop_setTaken(plan.slot,1)&&v->visibleCount==visible-1U);
            assert(EspNativeGameplayMonsterDrop_setTaken(plan.slot,0)&&v->visibleCount==visible);
            assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&snap,&after,sizeof snap));
            if(i==9U){
                assert(EspNativeGameplayMonsterDrop_setTaken(plan.slot,1));
                EspNativeGameplayMonsterDrop_recordCommittedPickups(1U);++taken;
            }
        }
        uint32_t picked;
        assert(EspNativeGameplayMonsterDrop_pickupCount(runtime.arenaFNV1a,&picked)&&picked==1U);
    }
    /* Custom dog corpse is a billboard class, never an entity/pickup. */
    EspNativeGameplayMonsterDropSpawnPlan dog;
    assert(EspNativeGameplayMonsterDrop_prepareDogCorpse(20U,32U,32U,&dog));
    assert(EspNativeGameplayMonsterDrop_commit(&dog));
    assert(!EspNativeGameplayMonsterDrop_setTaken(dog.slot,1));
    assert(v->records[dog.slot].type==ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE);
    assert(EspNativeGameplayMonsterDrop_snapshot(&snap));
    EspNativeGameplayMonsterDrop_reset();
    assert(EspNativeGameplayMonsterDrop_restore(&snap));
    assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&snap,&after,sizeof snap));
    unsigned visible=0;
    for(unsigned i=0;i<8U;++i)if(v->records[i].active&&!v->records[i].taken)++visible;
    assert(visible==v->visibleCount);
    assert(!EspNativeGameplayMonsterDrop_commit(&dog));
    /* view() alone does not validate current arena identity. */
    uint32_t arena=runtime.arenaFNV1a;runtime.arenaFNV1a^=1U;
    assert(EspNativeGameplayMonsterDrop_view()->sourceArenaFNV1a==arena);
    assert(!EspNativeGameplayMonsterDrop_restore(&snap));
    assert(EspNativeGameplayMonsterDrop_ensure()&&v->sourceArenaFNV1a==runtime.arenaFNV1a&&v->visibleCount==0U);
    assert(!EspNativeGameplayMonsterDrop_commit(&dog));
    runtime.arenaFNV1a=arena;
    assert(EspNativeGameplayMonsterDrop_restore(&initial));
    assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&initial,&after,sizeof initial));
    assert(allocCalls==alloc&&packReads==reads);
    EspNativeGameplayMonsterDrop_reset();
    printf("[SUBTYPE10-P3B-B4F-B4-DROP] PASS map=%s probes=%u spawnPlans=%u noDrop=%u committed=%u overwritten=%u taken=%u dog=1 checkpoint=1 staleArena=observed restored=exact provider=INVALID\n",
           map,probes,spawns,none,committed,overwritten,taken);
}


/* Real PlayerResources transaction runs over original tiles and the actual
 * CrateState/Drop owners. Synthetic credit drops isolate mixed pickup ordering
 * without pretending to execute monster death or a legal player movement. */
static void compareResourceTransactions(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    unsigned crates=0,credits=0,mixed=0;
    uint16_t creditDef;
    assert(EspEntityDefTypeCatalog_findTileIndex(3U,23U,&creditDef));
    hostSetCrateMap();
    crateProjection=resourceProjection=1U;
    assert(EspNativeGameplayCrateState_ensure());
    EspNativeGameplayCrateTransformSnapshot initial,after;
    assert(EspNativeGameplayCrateState_snapshot(&initial)&&!initial.transformedCount);
    memcpy(topologyCopy,v->storage,v->storageBytes);
    uint32_t fnv=v->stateFNV1a;
    EspNativeGameplayMonsterDrop_reset();
    for(unsigned i=0;i<ns;++i){
        uint8_t t,s;uint16_t l,o;
        assert(EspMapSpriteTopology_getEntityBase(i,&t,&s,&l,&o));
        if(!(l&ESP_MAP_SPRITE_TOPOLOGY_LINKED))continue;
        int crate=t==12U&&s==2U;
        if(!crate&&!(t==3U&&(s==22U||s==23U)))continue;
        uint16_t tile=l&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        if(crate)assert(EspNativeGameplayCrateState_transform((uint16_t)i,creditDef));
        if(!mixed){
            /* Two actual rotating-pool publications on the original pickup
             * tile, plus a dog gSprite which must never become a candidate. */
            for(unsigned k=0;k<2U;++k){
                EspNativeGameplayMonsterDropSpawnPlan plan={0};
                plan.sourceArenaFNV1a=runtime.arenaFNV1a;
                plan.spawnSerialBefore=k;plan.slot=plan.nextSlotBefore=(uint8_t)k;
                plan.outcome=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN;
                plan.record.spawnOrder=k+1U;plan.record.active=1U;
                plan.record.type=3U;plan.record.subtype=23U;plan.record.defTile=creditDef;
                plan.record.tileIndex=tile;
                plan.record.worldX=(uint16_t)((tile%32U)*64U+32U);
                plan.record.worldY=(uint16_t)((tile/32U)*64U+32U);
                assert(EspNativeGameplayMonsterDrop_commit(&plan));
            }
            EspNativeGameplayMonsterDropSpawnPlan dog;
            assert(EspNativeGameplayMonsterDrop_prepareDogCorpse(20U,
                (uint16_t)((tile%32U)*64U+32U),(uint16_t)((tile/32U)*64U+32U),&dog));
            assert(EspNativeGameplayMonsterDrop_commit(&dog)&&dog.slot==2U);
            hostResourceExercise(tile,(uint16_t)i,1U,map);
            EspNativeGameplayMonsterDrop_reset();
            ++mixed;
        }else hostResourceExercise(tile,(uint16_t)i,0U,map);
        if(crate){
            assert(EspNativeGameplayCrateState_rollbackTransform((uint16_t)i,creditDef));
            ++crates;
        }else ++credits;
        assert(EspNativeGameplayCrateState_snapshot(&after)&&!memcmp(&initial,&after,sizeof initial));
        assert(v->stateFNV1a==fnv&&!memcmp(topologyCopy,v->storage,v->storageBytes));
    }
    assert(mixed==(crates+credits?1U:0U));
    EspNativeGameplayMonsterDrop_reset();
    EspNativeGameplayCrateState_reset();
    assert(!resourcePackOpen&&!resourcePackFail);
    crateProjection=resourceProjection=0U;
    assert(crateAllocCalls==crateFreeCalls);
    printf("[SUBTYPE10-P3B-B4F-B5A-RESOURCE] PASS map=%s crates=%u sourceCredits=%u mixed=%u provider=INVALID\n",map,crates,credits,mixed);
}

static void compareLifecycle(const char* map);
static void comparePositions(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    assert(v&&v->spriteCount==ns);
    unsigned count=0,hidden=0,linked=0,ordinary=0,special=0,checkpoint=0;
    for(unsigned i=0;i<ns;++i){
        uint8_t type,sub;uint16_t link,rank;
        assert(EspMapSpriteTopology_getEntityBase(i,&type,&sub,&link,&rank));
        if(type!=ESP_MAP_ENTITY_TYPE_ENEMY)continue;
        assert(count<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT);
        assert(link&ESP_MAP_SPRITE_TOPOLOGY_EXISTS);
        monsterRecords[count].spriteIndex=(uint16_t)i;
        EspMapSprite raw;
        assert(EspMapRuntime_getMapSpriteBase(i,&raw));
        monsterRecords[count].defTile=(uint16_t)((raw.info&511U)+((raw.info&0x40000UL)?305U:0U));
        monsterRecords[count].subtype=sub;
        monsterRecords[count].alive=1U;
        ++count;
    }
    assert(count==v->enemyCount);
    monsterView.records=monsterRecords;
    monsterView.count=count;
    monsterView.sourceArenaFNV1a=runtime.arenaFNV1a;
    EspNativeGameplayMonsterMovementPublish_reset();
    if(!count){
        EspNativeGameplayMonsterPositionSnapshot empty;
        assert(EspNativeGameplayMonsterPosition_snapshot(&empty)&&empty.count==0U);
        compareDrops(map);
        compareDropOnce(map);
        compareLifecycle(map);
        printf("[SUBTYPE10-P3B-B4F-B3-PUBLISH] PASS map=%s enemies=0 linked=0 hidden=0 ordinary=0 specialDeferred=0 checkpoint=0\n",map);
        return;
    }
    unsigned reads=packReads,alloc=allocCalls;
    assert(EspNativeGameplayMonsterPosition_ensure());
    assert(allocCalls==alloc+1U&&packReads==reads);
    const EspNativeGameplayMonsterPositionView* p=EspNativeGameplayMonsterPosition_view();
    assert(p&&p->count==count&&p->ownerBytes==8U*count);
    EspNativeGameplayMonsterPositionSnapshot initial,after;
    assert(EspNativeGameplayMonsterPosition_snapshot(&initial));
    EspMapSpriteTopologyView baseline;
    memcpy(&baseline,v,sizeof baseline);
    memcpy(topologyCopy,v->storage,v->storageBytes);
    for(unsigned i=0;i<count;++i){
        uint16_t sprite=monsterRecords[i].spriteIndex;
        uint8_t type,sub;uint16_t link,rank;
        assert(EspMapSpriteTopology_getEntityBase(sprite,&type,&sub,&link,&rank));
        const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(sprite);
        assert(pos&&pos->spriteIndex==sprite);
        EspMapSprite raw;
        assert(EspMapRuntime_getMapSpriteBase(sprite,&raw));
        unsigned tile=link&ESP_MAP_SPRITE_TOPOLOGY_TILE_MASK;
        if(!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)&&(raw.info&0x10000UL)){
            tile=((unsigned)raw.y>>6U)*32U+((unsigned)raw.x>>6U);
        }
        assert(pos->tileIndex==tile&&pos->worldX==(tile%32U)*64U+32U&&
               pos->worldY==(tile/32U)*64U+32U);
        if(!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)){++hidden;continue;}
        ++linked;
        EspNativeGameplayMonsterPositionRecord b,a;
        int dx=tile%32U==31U?-64:64;
        assert(!EspNativeGameplayMonsterPosition_prepareCardinalMove(sprite,64,64,&b,&a));
        assert(EspNativeGameplayMonsterPosition_prepareCardinalMove(sprite,dx,0,&b,&a));
        assert(!memcmp(pos,&b,sizeof b)&&a.tileIndex==(unsigned)((int)tile+dx/64));
        alloc=allocCalls;reads=packReads;
        unsigned loaded=hostPublishExercise(&b,&a,sub,checkpoint==0U);
        if(sub==10U){assert(!loaded);++special;}
        else{++ordinary;checkpoint+=loaded;}
        assert(packReads==reads);
        /* A staged restore uses exactly one transient snapshot and one new
         * spatial owner. Normal publish/recovery requires no allocation. */
        assert(allocCalls==alloc+(loaded?2U:0U));
        assert(!memcmp(&baseline,v,sizeof baseline)&&
               !memcmp(topologyCopy,v->storage,v->storageBytes));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&
               !memcmp(&initial,&after,sizeof initial));
    }
    assert(linked+hidden==count&&ordinary+special==linked);
    assert(checkpoint==(ordinary?1U:0U));
    compareDrops(map);
    compareDropOnce(map);
    /* The controlled immutable roster is still bound here; the existing
     * position audit clears its view at handback. */
    compareLifecycle(map);
    EspNativeGameplayMonsterMovementPublish_reset();
    EspNativeGameplayMonsterPosition_reset();
    memset(&monsterView,0,sizeof monsterView);
    printf("[SUBTYPE10-P3B-B4F-B3-PUBLISH] PASS map=%s enemies=%u linked=%u hidden=%u ordinary=%u specialDeferred=%u checkpoint=%u restored=exact provider=INVALID\n",
           map,count,linked,hidden,ordinary,special,checkpoint);
}


/* Actual MonsterState and Combat owners, with the original immutable roster.
 * Earlier controlled movement and drop audits retain their original seams. */

/* Existing native order and trim primitives exercised against original
 * Game_loadMapEntities/activate/deactivate/trim on every source roster.
 * Coordinates/flags of pile deaths and raises are controlled, not world
 * linkage, combat, or legal resurrection. Restore original fixture exactly. */
typedef struct CorpseAuditRow_s {
    EspNativeSubtype10CorpseCandidate row;
    Entity_t* entity;
    uint8_t gib,hidden;
} CorpseAuditRow;
typedef struct CorpseAudit_s {
    EspNativeSubtype10InactiveOrder order;
    CorpseAuditRow rows[ESP_SUBTYPE10_INACTIVE_MAX];
    uint16_t count;
} CorpseAudit;
static CorpseAuditRow* auditRow(CorpseAudit* a,uint16_t sprite){
    for(uint16_t i=0;i<a->count;++i)if(a->rows[i].row.sprite==sprite)return &a->rows[i];
    return NULL;
}
static int auditCorpseRead(void* context,uint16_t ordinal,EspNativeSubtype10CorpseCandidate* out){
    CorpseAudit* a=context;
    if(ordinal>=a->order.count||!out)return 0;
    CorpseAuditRow* row=auditRow(a,a->order.sprites[ordinal]);
    if(!row)return 0;
    *out=row->row;return 1;
}
static void auditRing(CorpseAudit* a){
    Entity_t* e=g.inactiveMonsters;
    if(!a->order.count){assert(!e);}
    else {
        assert(e);
        for(unsigned i=0;i<a->order.count;++i){
            assert(e&&e->monster&&!(e->info&0x80000));
            assert((unsigned)(e->info&65535)==a->order.sprites[i]+1U);
            assert(e->monster->nextOnList->monster->prevOnList==e);
            assert(e->monster->prevOnList->monster->nextOnList==e);
            e=e->monster->nextOnList;
        }
        assert(e==g.inactiveMonsters);
    }
    for(unsigned i=0;i<a->count;++i){
        CorpseAuditRow* row=&a->rows[i];
        Entity_t* entity=row->entity;
        Sprite_t* s=&render.mapSprites[row->row.sprite];
        assert(row->row.x==s->x&&row->row.y==s->y);
        assert(row->row.corpse==!!(s->info&0x1000000));
        assert(row->row.reserved==!!(entity->info&0x2000000));
        assert(row->gib==!!(entity->info&0x20000));
        assert(row->hidden==!!(s->info&0x10000));
        assert((EspNativeSubtype10Inactive_index(&a->order,row->row.sprite)>=0)==!(entity->info&0x80000));
    }
}
static void auditActivate(CorpseAudit* a,CorpseAuditRow* row){
    assert(EspNativeSubtype10Inactive_remove(&a->order,row->row.sprite));
    Game_activate(&g,row->entity);auditRing(a);
}
static unsigned auditDeath(CorpseAudit* a,CorpseAuditRow* row,unsigned gib,unsigned reserve,unsigned* reservedTrim,unsigned* headKept){
    Entity_t* e=row->entity;
    Sprite_t* s=&render.mapSprites[row->row.sprite];
    assert(e->info&0x40000);
    e->info&=~0x40000; /* controlled original death entry */
    s->info=(s->info&0xffffe1ffU)|0x800U;
    row->gib=(uint8_t)gib;
    if(gib){
        e->info|=0x20000;s->info|=0x10000;row->hidden=1U;
    }else{
        s->info|=0x1000000;row->row.corpse=1U;
    }
    unsigned trimmed=0;
    if(!gib){
        EspNativeSubtype10TrimPlan plan;
        assert(EspNativeSubtype10Trim_plan(row->row.x,row->row.y,&a->order,auditCorpseRead,a,&plan));
        if(a->order.count){
            CorpseAuditRow* head=auditRow(a,a->order.sprites[0]);
            assert(head);
            if(head->row.corpse&&head->row.x==row->row.x&&head->row.y==row->row.y)++*headKept;
            assert(!(plan.bits[0]&1U));
        }
        originalTrim(&g,row->row.x,row->row.y);
        for(unsigned i=0;i<a->order.count;++i)if(plan.bits[i>>3]&(1U<<(i&7U))){
            CorpseAuditRow* target=auditRow(a,a->order.sprites[i]);assert(target&&target->row.corpse);
            if(target->row.reserved)++*reservedTrim;
            target->row.corpse=0U;target->gib=target->hidden=1U;++trimmed;
        }
        assert(trimmed==plan.count);
    }
    if(reserve){row->row.reserved=1U;e->info|=0x2000000;}
    /* Original Game_deactivate appends only if active. Inactive death
     * retains its ordinal, including the deliberately excluded head. */
    if(e->info&0x80000)assert(EspNativeSubtype10Inactive_append(&a->order,row->row.sprite));
    Game_deactivate(&g,e);auditRing(a);
    return trimmed;
}
static void compareCorpseRings(const char* map){
    savedGame=g;savedRender=render;
    unsigned scenarios=0,roster=0,initial=0,activations=0,normal=0,gibs=0,trimmed=0,reservedTrim=0,headKept=0,raises=0;
    for(unsigned scenario=0;scenario<3U;++scenario){
        g=savedGame;render=savedRender;
        CorpseAudit a={0};
        for(int i=2;i<g.firstDropIndex;++i){
            Entity_t* e=&g.entities[i];
            if(e->def->eType!=1)continue;
            assert(a.count<ESP_SUBTYPE10_INACTIVE_MAX);
            uint16_t sprite=(uint16_t)((e->info&65535)-1U);
            Sprite_t* s=&render.mapSprites[sprite];
            CorpseAuditRow* row=&a.rows[a.count++];
            row->entity=e;row->row.sprite=sprite;
            /* Actual original coordinates in scenario 0; controlled same
             * point / neighboring point pile arrangements in 1/2. */
            if(scenario==1U){s->x=160;s->y=160;}
            if(scenario==2U){s->x=(i%3==0)?224:160;s->y=160;}
            row->row.x=(int16_t)s->x;row->row.y=(int16_t)s->y;
            e->info|=0x40000;
            e->info&=~(0x20000|0x2000000);
            s->info&=~0x1000000;
            row->hidden=(uint8_t)!!(s->info&0x10000);
            assert(EspNativeSubtype10Inactive_append(&a.order,sprite));++initial;
        }
        assert(a.count==(unsigned)g.numMonsters);
        if(!scenario)roster=a.count;
        if(!a.count)continue;
        ++scenarios;auditRing(&a);
        /* Activate all but the original head in scenario 2. Reverse order
         * ensures the original roster ordinal cannot stand in for ring order. */
        for(unsigned i=a.count;i>(scenario==2U?1U:0U);--i){
            auditActivate(&a,&a.rows[i-1U]);++activations;
        }
        for(unsigned j=0;j<a.count;++j){
            unsigned i=scenario==0U?a.count-1U-j:j;
            unsigned gib=(i%4U)==3U;
            trimmed+=auditDeath(&a,&a.rows[i],gib,!gib&&(i%3U)==1U,&reservedTrim,&headKept);
            if(gib)++gibs;else ++normal;
        }
        /* Controlled raise flag/activation only. No occupancy check, HP,
         * actual resurrection admission, drop history or relink here. */
        for(unsigned i=0;i<a.count;++i){
            CorpseAuditRow* row=&a.rows[i];
            if(!row->row.corpse||row->gib)continue;
            Sprite_t* s=&render.mapSprites[row->row.sprite];
            s->info&=0xfeffe1ffU;row->row.corpse=0U;
            unsigned info=(unsigned)row->entity->info;
            originalRaiseFlags(&info);row->entity->info=(int)info;
            row->row.reserved=0U;
            auditActivate(&a,row);++raises;++activations;
            trimmed+=auditDeath(&a,row,0U,0U,&reservedTrim,&headKept);++normal;
            break;
        }
        auditRing(&a);
    }
    g=savedGame;render=savedRender;
    assert(!memcmp(&g,&savedGame,sizeof g)&&!memcmp(&render,&savedRender,sizeof render));
    printf("[SUBTYPE10-P3B-B4F-B5D-RING] PASS map=%s roster=%u scenarios=%u initialRows=%u activations=%u normal=%u gib=%u trimmed=%u reservedTrim=%u headKept=%u raises=%u restored=exact provider=INVALID\n",
        map,roster,scenarios,initial,activations,normal,gibs,trimmed,reservedTrim,headKept,raises);
}


/* b5h: independent composition against the original pointer ring and flags.
 * Reuse the earlier differential's raw roster and source coordinates, but
 * compare one staged lifecycle image (fate + order + DROP-ONCE) at each step.
 * No production hook, no occupancy authorization or real combat mutation. */
static int lifecyclePosition(void* context,uint16_t sprite,int16_t* x,int16_t* y){
    CorpseAuditRow* row=auditRow(context,sprite);
    if(!row||!x||!y)return 0;
    *x=row->row.x;*y=row->row.y;return 1;
}
static int lifecycleBadPosition(void* context,uint16_t sprite,int16_t* x,int16_t* y){
    (void)context;(void)sprite;(void)x;(void)y;return 0;
}
static unsigned lifecycleSpecial(uint8_t subtype){
    return subtype==7U||subtype==8U||subtype==12U||subtype==13U;
}
static void lifecycleCompare(const EspNativeMonsterLifecycle* life,CorpseAudit* a){
    assert(EspNativeMonsterLifecycle_shapeValid(life,&monsterView)&&life->orderKnown);
    assert(!memcmp(&life->inactive,&a->order,sizeof a->order));
    auditRing(a);
    Entity_t* active=g.activeMonsters;
    if(!life->activeCount)assert(!active);
    for(uint16_t i=0;i<life->activeCount;++i){
        const uint8_t ordinal=life->activeOrdinals[i];
        assert(ordinal<a->count&&active==a->rows[ordinal].entity);
        assert(active->info&0x80000);
        assert(active->monster->nextOnList->monster->prevOnList==active);
        assert(active->monster->prevOnList->monster->nextOnList==active);
        active=active->monster->nextOnList;
    }
    assert(active==g.activeMonsters);
    for(unsigned i=0;i<a->count;++i){
        const CorpseAuditRow* row=&a->rows[i];
        unsigned fate=(row->entity->info&0x40000)?ESP_NATIVE_MONSTER_FATE_LIVE:
            row->row.corpse?ESP_NATIVE_MONSTER_FATE_CORPSE:ESP_NATIVE_MONSTER_FATE_HIDDEN;
        assert(monsterRecords[i].spriteIndex==row->row.sprite);
        assert(EspNativeMonsterLifecycle_raw(life,(uint16_t)i)==fate);
        assert(EspNativeMonsterLifecycle_gibHistory(life,(uint16_t)i)==!!(row->entity->info&0x20000));
        assert(EspNativeMonsterDropOnce_raw(&life->drops,(uint16_t)i)==
            ((row->entity->info&0x100000)?ESP_NATIVE_DROP_ONCE_SPENT:ESP_NATIVE_DROP_ONCE_AVAILABLE));
    }
}
static void lifecycleDeath(EspNativeMonsterLifecycle* life,CorpseAudit* a,
    unsigned i,unsigned gib,uint32_t roll,unsigned* trimmed,unsigned* blocked,
    unsigned* spentNoItem,unsigned* rollback){
    CorpseAuditRow* row=&a->rows[i];
    EspNativeMonsterLifecycle before=*life,next=*life,untouched=next;
    const uint16_t sprite=row->row.sprite;
    uint8_t classify=99U;
    assert(!EspNativeMonsterLifecycle_prepareDeath(life,&monsterView,sprite,gib,roll,
        lifecycleBadPosition,a,&next,&classify));
    assert(!memcmp(&next,&untouched,sizeof next)&&classify==99U&&!memcmp(life,&before,sizeof before));
    assert(EspNativeMonsterLifecycle_prepareDeath(life,&monsterView,sprite,gib,roll,
        lifecyclePosition,a,&next,&classify));
    assert(!memcmp(life,&before,sizeof before));
    /* Simulate aborted outer journal, then prepare again and publish only
     * the identical image. No external pool/world commit is claimed here. */
    EspNativeMonsterLifecycle repeat=before;uint8_t classifyAgain=99U;
    assert(EspNativeMonsterLifecycle_prepareDeath(life,&monsterView,sprite,gib,roll,
        lifecyclePosition,a,&repeat,&classifyAgain));
    assert(classify==classifyAgain&&!memcmp(&next,&repeat,sizeof next));
    assert(EspNativeMonsterLifecycle_restore(life,&before,&monsterView)&&!memcmp(life,&before,sizeof before));
    ++*rollback;
    unsigned reservedTrim=0,headKept=0;
    *trimmed+=auditDeath(a,row,gib,!gib&&(i%3U)==1U,&reservedTrim,&headKept);
    unsigned info=(unsigned)row->entity->info,prior=info;
    int type,sub,parm;
    assert(EspEntityDefTypeCatalog_getParm(monsterRecords[i].defTile,&parm));
    hostDropOnceBegin(roll,0U,0U);
    int hasItem=originalDropOnce(&info,monsterRecords[i].subtype,parm,&type,&sub);
    (void)hostDropOnceDraw();(void)hostDropOnceDraw();hostDropOnceEnd();
    assert(classify==(!(prior&0x100000)&&!!(info&0x100000)));
    if((prior&0x100000)&&(roll&255U)>=51U)++*blocked;
    if(classify&&!hasItem)++*spentNoItem;
    row->entity->info=(int)info;
    assert(EspNativeMonsterLifecycle_restore(life,&next,&monsterView));
    lifecycleCompare(life,a);
    next=*life;classify=99U;
    assert(!EspNativeMonsterLifecycle_prepareDeath(life,&monsterView,sprite,gib,roll,
        lifecyclePosition,a,&next,&classify));
    assert(!memcmp(life,&next,sizeof next)&&classify==99U);
}
static void compareLifecycle(const char* map){
    savedGame=g;savedRender=render;
    unsigned activations=0,liveDeactivations=0,normal=0,gibs=0,trimmed=0,raises=0,blocked=0,spentNoItem=0,rollback=0,special=0;
    unsigned reads=packReads,alloc=allocCalls;
    for(unsigned scenario=0;scenario<3U;++scenario){
        g=savedGame;render=savedRender;
        CorpseAudit a={0};
        for(int i=2;i<g.firstDropIndex;++i){
            Entity_t* e=&g.entities[i];if(e->def->eType!=1)continue;
            assert(a.count<ESP_SUBTYPE10_INACTIVE_MAX);
            uint16_t sprite=(uint16_t)((e->info&65535)-1U);
            Sprite_t* s=&render.mapSprites[sprite];
            CorpseAuditRow* row=&a.rows[a.count++];
            row->entity=e;row->row.sprite=sprite;
            if(scenario==1U){s->x=160;s->y=160;}
            if(scenario==2U){s->x=(i%3==0)?224:160;s->y=160;}
            row->row.x=(int16_t)s->x;row->row.y=(int16_t)s->y;
            e->info|=0x40000;e->info&=~(0x20000|0x2000000|0x100000);
            s->info&=~0x1000000;row->hidden=(uint8_t)!!(s->info&0x10000);
            assert(EspNativeSubtype10Inactive_append(&a.order,sprite));
        }
        assert(a.count==monsterView.count);
        EspNativeMonsterLifecycle life,unknown;
        assert(EspNativeMonsterLifecycle_init(&life,&monsterView,1U));
        assert(EspNativeMonsterLifecycle_init(&unknown,&monsterView,0U));
        lifecycleCompare(&life,&a);
        assert(!unknown.orderKnown&&!unknown.inactive.count);
        EspNativeMonsterLifecycle old=unknown,bad=life;
        bad.drops.roster^=1U;
        assert(!EspNativeMonsterLifecycle_restore(&unknown,&bad,&monsterView)&&!memcmp(&old,&unknown,sizeof old));
        if(!a.count)continue;
        uint16_t first=a.rows[0].row.sprite;
        uint8_t classify=99U;
        assert(!EspNativeMonsterLifecycle_activate(&unknown,&monsterView,first));
        assert(!EspNativeMonsterLifecycle_deactivate(&unknown,&monsterView,first));
        assert(!EspNativeMonsterLifecycle_afterAuthorizedRaise(&unknown,&monsterView,first));
        bad=life;
        assert(!EspNativeMonsterLifecycle_prepareDeath(&unknown,&monsterView,first,0U,0x1ffU,
            lifecyclePosition,&a,&bad,&classify)&&!memcmp(&bad,&life,sizeof bad)&&classify==99U);
        assert(!memcmp(&unknown,&old,sizeof old));
        bad=life;bad.inactive.sprites[0]=1024U;
        assert(!EspNativeMonsterLifecycle_restore(&unknown,&bad,&monsterView)&&!memcmp(&old,&unknown,sizeof old));
        if(a.count>1U){
            bad=life;bad.inactive.sprites[1]=bad.inactive.sprites[0];
            assert(!EspNativeMonsterLifecycle_restore(&unknown,&bad,&monsterView)&&!memcmp(&old,&unknown,sizeof old));
        }
        /* Fresh is explicit, never inferred from an arbitrary record view. */
        EspNativeGameplayMonsterRecord changed[ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT];
        memcpy(changed,monsterRecords,a.count*sizeof *changed);
        EspNativeGameplayMonsterView fake=monsterView;fake.records=changed;
        changed[0].alive=0U;bad=life;
        assert(!EspNativeMonsterLifecycle_init(&bad,&fake,1U)&&!memcmp(&bad,&life,sizeof bad));
        assert(EspNativeMonsterLifecycle_roster(&fake)==life.drops.roster);
        changed[0].defTile^=1U;
        assert(!EspNativeMonsterLifecycle_shapeValid(&life,&fake));
        for(unsigned i=a.count;i>(scenario==2U?1U:0U);--i){
            uint16_t sprite=a.rows[i-1U].row.sprite;
            assert(EspNativeMonsterLifecycle_activate(&life,&monsterView,sprite));
            auditActivate(&a,&a.rows[i-1U]);++activations;
            EspNativeMonsterLifecycle stable=life;
            assert(EspNativeMonsterLifecycle_activate(&life,&monsterView,sprite)&&!memcmp(&life,&stable,sizeof life));
            lifecycleCompare(&life,&a);
            bad=life;bad.activeOrdinals[0]=UINT8_MAX;
            assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&monsterView));
            bad=life;--bad.activeCount;
            assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&monsterView));
            if(life.activeCount>1U){
                bad=life;bad.activeOrdinals[1]=bad.activeOrdinals[0];
                assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&monsterView));
            }
            if(life.activeCount<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT){
                bad=life;bad.activeOrdinals[life.activeCount]=1U;
                assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&monsterView));
            }
        }
        /* Explicit living deactivation/re-activation changes real ring order.
         * A deliberate inactive head remains in scenario 2. */
        if(a.count>(scenario==2U?1U:0U)){
            unsigned i=a.count-1U;
            uint16_t sprite=a.rows[i].row.sprite;
            assert(EspNativeMonsterLifecycle_deactivate(&life,&monsterView,sprite));
            assert(EspNativeSubtype10Inactive_append(&a.order,sprite));
            Game_deactivate(&g,a.rows[i].entity);++liveDeactivations;
            lifecycleCompare(&life,&a);
            EspNativeMonsterLifecycle stable=life;
            assert(EspNativeMonsterLifecycle_deactivate(&life,&monsterView,sprite)&&!memcmp(&life,&stable,sizeof life));
            assert(EspNativeMonsterLifecycle_activate(&life,&monsterView,sprite));
            auditActivate(&a,&a.rows[i]);++activations;
            lifecycleCompare(&life,&a);
        }
        for(unsigned j=0;j<a.count;++j){
            unsigned i=scenario==0U?a.count-1U-j:j;
            uint16_t sprite=a.rows[i].row.sprite;
            if(lifecycleSpecial(monsterRecords[i].subtype)){
                bad=life;classify=99U;
                assert(!EspNativeMonsterLifecycle_prepareDeath(&life,&monsterView,sprite,0U,0x1ffU,
                    lifecyclePosition,&a,&bad,&classify)&&!memcmp(&bad,&life,sizeof bad)&&classify==99U);
                ++special;continue;
            }
            unsigned gib=(i%4U)==3U;
            lifecycleDeath(&life,&a,i,gib,scenario==0U?50U:scenario==1U?0x1ffU:0x132U,
                &trimmed,&blocked,&spentNoItem,&rollback);
            if(gib)++gibs;else ++normal;
        }
        /* Raise only a remaining visible ordinary corpse; this is a controlled
         * post-authorization transition, not actual weapon18 or occupancy. */
        for(unsigned i=0;i<a.count;++i){
            CorpseAuditRow* row=&a.rows[i];
            if(!row->row.corpse||row->gib)continue;
            EspNativeMonsterDropOnce drops=life.drops;
            uint16_t sprite=row->row.sprite;
            assert(EspNativeMonsterLifecycle_afterAuthorizedRaise(&life,&monsterView,sprite));
            assert(!memcmp(&drops,&life.drops,sizeof drops));
            Sprite_t* s=&render.mapSprites[sprite];
            s->info&=0xfeffe1ffU;row->row.corpse=0U;
            unsigned info=(unsigned)row->entity->info;
            originalRaiseFlags(&info);row->entity->info=(int)info;
            row->row.reserved=0U;auditActivate(&a,row);++raises;++activations;
            lifecycleCompare(&life,&a);
            lifecycleDeath(&life,&a,i,0U,0x1ffU,&trimmed,&blocked,&spentNoItem,&rollback);++normal;
            break;
        }
        for(unsigned i=0;i<a.count;++i)if(EspNativeMonsterLifecycle_raw(&life,(uint16_t)i)!=ESP_NATIVE_MONSTER_FATE_CORPSE){
            bad=life;assert(!EspNativeMonsterLifecycle_afterAuthorizedRaise(&bad,&monsterView,a.rows[i].row.sprite));
            assert(!memcmp(&bad,&life,sizeof bad));
        }
        lifecycleCompare(&life,&a);
    }
    g=savedGame;render=savedRender;
    assert(!memcmp(&g,&savedGame,sizeof g)&&!memcmp(&render,&savedRender,sizeof render));
    assert(packReads==reads&&allocCalls==alloc);
    printf("[SUBTYPE10-P3B-B4F-B5LC1-ACTIVE] PASS map=%s roster=%u activations=%u deactivations=%u deaths=%u raises=%u activeAndInactiveRings=exact invalid=closed ownerBytes=%u provider=INVALID\n",
        map,(unsigned)monsterView.count,activations,liveDeactivations,normal+gibs,raises,(unsigned)sizeof(EspNativeMonsterLifecycle));
    printf("[SUBTYPE10-P3B-B4F-B5H-LIFECYCLE] PASS map=%s roster=%u activations=%u liveDeactivations=%u normal=%u gib=%u trim=%u raiseFlags=%u repeatBlocked=%u spentNoItem=%u stagedRollback=%u specialRejected=%u ownerBytes=%u unknown=closed provider=INVALID\n",
        map,(unsigned)monsterView.count,activations,liveDeactivations,normal,gibs,trimmed,raises,blocked,spentNoItem,rollback,special,(unsigned)sizeof(EspNativeMonsterLifecycle));
}

static void compareDeathTransactions(unsigned ns,const char* map){
    const EspMapSpriteTopologyView* v=EspMapSpriteTopology_view();
    unsigned moved=0,stationary=0,special=0;
    if(v->enemyCount){
        hostSetCrateMap();
        resourceProjection=crateProjection=realMonsterState=1U;
        assert(EspNativeGameplayCrateState_ensure());
        hostDeathInit();
        hostGibAudit(map);
        deathProjection=1U;
        assert(EspNativeGameplayMonsterPosition_ensure());
        memcpy(topologyCopy,v->storage,v->storageBytes);
        uint32_t fnv=v->stateFNV1a;
        EspMapSpriteTopologyView baseline;
        memcpy(&baseline,v,sizeof baseline);
        EspNativeGameplayMonsterPositionSnapshot initial,after;
        assert(EspNativeGameplayMonsterPosition_snapshot(&initial));
        unsigned alloc=allocCalls,reads=packReads,ca=crateAllocCalls;
        for(unsigned i=0;i<ns;++i){
            uint8_t t,s;uint16_t l,o;
            assert(EspMapSpriteTopology_getEntityBase(i,&t,&s,&l,&o));
            if(t!=1U||!(l&ESP_MAP_SPRITE_TOPOLOGY_LINKED))continue;
            if(s==7U||s==8U||s==12U||s==13U){
                hostDeathExercise((uint16_t)i,map,0U);++special;
            }else if(s==10U){
                /* Normal movement publisher must not admit subtype10. */
                hostDeathExercise((uint16_t)i,map,0U);++stationary;
            }else{
                hostSetCrateMap();
                EspNativeGameplayMonsterPositionRecord before,dest;
                int dx=(l&31U)==31U?-64:64;
                assert(EspNativeGameplayMonsterPosition_prepareCardinalMove((uint16_t)i,dx,0,&before,&dest));
                hostDeathMoved(&before,&dest,s,map);++moved;
            }
            assert(v->stateFNV1a==fnv&&!memcmp(&baseline,v,sizeof baseline)&&!memcmp(topologyCopy,v->storage,v->storageBytes));
            assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&initial,&after,sizeof initial));
            assert(allocCalls==alloc&&packReads==reads&&crateAllocCalls==ca);
        }
        hostDeathInterleave(map);
        assert(v->stateFNV1a==fnv&&!memcmp(&baseline,v,sizeof baseline)&&!memcmp(topologyCopy,v->storage,v->storageBytes));
        assert(EspNativeGameplayMonsterPosition_snapshot(&after)&&!memcmp(&initial,&after,sizeof initial));
        assert(allocCalls==alloc&&packReads==reads&&crateAllocCalls==ca);
        deathProjection=0U;
        hostDeathFinish();
        EspNativeGameplayMonsterPosition_reset();
        EspNativeGameplayMonsterMovementPublish_reset();
        EspNativeGameplayCrateState_reset();
        assert(!resourcePackOpen&&!resourcePackFail&&crateAllocCalls==crateFreeCalls);
        resourceProjection=crateProjection=realMonsterState=0U;
    }
    printf("[SUBTYPE10-P3B-B4F-B5B-DEATH] PASS map=%s moved=%u stationarySubtype10=%u specialRejected=%u provider=INVALID\n",map,moved,stationary,special);
}

static void compareMutableOwners(unsigned nl,const char* map){
    const EspMapLineStateView* v=EspMapLineState_viewBase();
    const EspMapLineTextureStateView* t=EspMapLineTextureState_view();
    assert(v&&t&&v->lineCount==nl&&t->lineCount==nl);
    assert(v->storageBytes<=N/4&&t->storageBytes<=N/8);
    uint8_t lineCopy[N/4],texCopy[N/8];
    memcpy(lineCopy,v->openBits,v->storageBytes);
    memcpy(texCopy,t->texture10Bits,t->storageBytes);
    uint32_t lineFNV=v->stateFNV1a,texFNV=t->stateFNV1a;
    unsigned openCount=v->openCount,lockedCount=v->lockedCount,texture10Count=t->texture10Count;
    unsigned alloc=allocCalls,reads=packReads,calls=overlayCalls;
    unsigned removed=0,changed=0,ordered=0,wallMixed=0,variants=0;
    Canvas savedCanvas=canvas;
    for(unsigned i=0;i<nl;++i){
        uint8_t open,locked,read;
        uint16_t texture,readTexture;
        assert(EspMapLineState_getOpen(i,&open)&&EspMapLineState_getLocked(i,&locked));
        assert(EspMapLineTextureState_getEffectiveTexture(i,&texture));
        EspNativeSubtype10LineLife initial=lifeRead(i,lineEntity(i));
        assert(open==!!(initial.bits&ESP_SUBTYPE10_LINE_OPEN));
        assert(locked==!!(initial.bits&ESP_SUBTYPE10_LINE_LOCKED));
        assert(texture==initial.texture);
        /* Actual canonical owner write/read/rollback; not a claim that the
         * script/animation transaction uses this sequence. */
        assert(EspMapLineState_setOpen(i,(uint8_t)!open));
        assert(EspMapLineState_getOpen(i,&read)&&read==!open);
        assert(EspMapLineState_setOpen(i,open));
        assert(EspMapLineState_setLocked(i,(uint8_t)!locked));
        assert(EspMapLineState_getLocked(i,&read)&&read==!locked);
        assert(EspMapLineState_setLocked(i,locked));
        if(texture==9U||texture==10U){
            ++variants;
            uint16_t opposite=(uint16_t)(19U-texture);
            assert(EspMapLineTextureState_setDoorTexture(i,opposite));
            assert(EspMapLineTextureState_getEffectiveTexture(i,&readTexture)&&readTexture==opposite);
            assert(EspMapLineTextureState_setDoorTexture(i,texture));
        }
        Entity_t* e=lineEntity(i);
        if(!e||!(initial.bits&ESP_SUBTYPE10_LINE_LINKED))continue;
        unsigned tile=(unsigned)e->linkIndex,other=(tile+1U)%1024U;
        int x=(int)(tile%32U),y=(int)(tile/32U);
        canvas.destX=(int)(other%32U)*64+32;canvas.destY=(int)(other/32U)*64+32;
        int before=Game_findMapEntityXYFlag(&g,x*64+32,y*64+32,0x3f87)!=NULL;
        unsigned n=readChain(tile,beforeChain),removeBefore=removeCalls;
        Game_remove(&g,e); /* recursive tile dispatch remains the recording stub */
        ++removed;
        assert(removeCalls==removeBefore+1);
        EspNativeSubtype10LineLife after=lifeRead(i,e);
        assert(after.bits==(initial.bits&~ESP_SUBTYPE10_LINE_LINKED));
        assert(after.type==initial.type&&after.subtype==initial.subtype&&after.texture==initial.texture);
        unsigned m=readChain(tile,afterChain),j=0;
        assert(n==m+1U);
        for(unsigned k=0;k<n;++k)if(beforeChain[k]!=e){assert(j<m&&afterChain[j++]==beforeChain[k]);}
        assert(j==m);
        int blocked=Game_findMapEntityXYFlag(&g,x*64+32,y*64+32,0x3f87)!=NULL;
        if(before!=blocked)++changed;
        /* Same exact native owner bytes, different original reachable chain. */
        assert(!memcmp(lineCopy,v->openBits,v->storageBytes)&&lineFNV==v->stateFNV1a);
        assert(!memcmp(texCopy,t->texture10Bits,t->storageBytes)&&texFNV==t->stateFNV1a);
        lifeRestore();
        /* Controlled synthetic sprite inserted at the real line's tile.
         * Actual original unlink/link must prepend, not sort by source kind. */
        EntityDef_t syntheticDef={0,3,0};
        Entity_t sprite={0};sprite.def=&syntheticDef;
        Entity_t* head=g.entityDb[tile];
        Game_linkEntity(&g,&sprite,x,y);
        assert(g.entityDb[tile]==&sprite&&sprite.nextOnTile==head);
        Game_unlinkEntity(&g,e);
        Game_linkEntity(&g,e,x,y);
        assert(g.entityDb[tile]==e&&e->nextOnTile==&sprite&&sprite.prevOnTile==e);
        Game_unlinkEntity(&g,&sprite);
        ++ordered;
        lifeRestore();
    }
    /* Synthetic mixed chain on one real wall sentinel tile. Original wall
     * replacement was an initialization event, not an OR/rebuild on read. */
    for(unsigned tile=0;tile<1024U;++tile){
        if(g.entityDb[tile]!=&g.entities[0])continue;
        EntityDef_t spriteDef={0,3,0},lineDef={0,0,0};
        Entity_t sprite={0},line={0};
        sprite.def=&spriteDef;line.def=&lineDef;line.info=0x200000;
        int x=(int)(tile%32U),y=(int)(tile/32U);
        Game_linkEntity(&g,&sprite,x,y);
        Game_linkEntity(&g,&line,x,y);
        assert(g.entityDb[tile]==&line&&line.nextOnTile==&sprite&&sprite.nextOnTile==&g.entities[0]);
        Game_unlinkEntity(&g,&line);
        assert(g.entityDb[tile]==&sprite&&sprite.nextOnTile==&g.entities[0]);
        Game_unlinkEntity(&g,&sprite);
        assert(g.entityDb[tile]==&g.entities[0]);
        ++wallMixed;
        lifeRestore();
        break;
    }
    canvas=savedCanvas;
    assert(!memcmp(&savedGame,&g,sizeof g)&&!memcmp(&savedRender,&render,sizeof render));
    assert(!memcmp(lineCopy,v->openBits,v->storageBytes)&&lineFNV==v->stateFNV1a);
    assert(!memcmp(texCopy,t->texture10Bits,t->storageBytes)&&texFNV==t->stateFNV1a);
    assert(openCount==v->openCount&&lockedCount==v->lockedCount&&texture10Count==t->texture10Count);
    assert(alloc==allocCalls&&reads==packReads&&calls==overlayCalls);
    printf("[SUBTYPE10-P3B-B4F-OWNER] PASS map=%s lines=%u variants=%u removeAmbiguous=%u occupancyChanged=%u mixedRelink=%u wallMixed=%u restored=exact readWrite=bounded provider=INVALID\n",
           map,nl,variants,removed,changed,ordered,wallMixed);
}

static uint32_t types[1024];
static uint16_t spriteCount[1024],lineCount[1024],lineHead[1024],sourceOpen[1024];
static uint32_t spriteTypes[1024],lineTypes[1024];
static int readTypes(void* ignored,uint16_t tile,uint32_t* out){
    (void)ignored;
    if(tile>=1024||!out)return 0;
    *out=types[tile];return 1;
}
static void readExact(void* dst,size_t len){assert(fread(dst,1,len,stdin)==len);}

int main(int argc,char** argv){
    assert(argc==6);
    defBytes=(unsigned)strtoul(argv[1],NULL,10);
    unsigned ns=(unsigned)strtoul(argv[2],NULL,10),nl=(unsigned)strtoul(argv[3],NULL,10);
    assert(defBytes>=2&&defBytes<=sizeof rawDefs&&ns<=N&&nl<=N);
    readExact(rawDefs,defBytes);readExact(rawSprites,ns*5U);readExact(rawLines,nl*10U);readExact(block,sizeof block);
    assert(fgetc(stdin)==EOF);
    manager.numDefs=le16(rawDefs);
    assert(defBytes==2U+24U*(unsigned)manager.numDefs&&manager.numDefs<=1024);
    for(int i=0;i<manager.numDefs;++i){
        const uint8_t* b=rawDefs+2+24*i;
        manager.list[i]=(EntityDef_t){le16(b),b[2],b[3]};
        assert(manager.list[i].eType<32);
    }
    EspAssetPackEntry entry={0};entry.size=defBytes;
    assert(EspEntityDefTypeCatalog_buildFromPackEntry(&entry));
    runtime.arena=rawSprites;runtime.mapSprites=rawSprites;runtime.mapSpriteCount=ns;runtime.mapSpriteBytes=ns*5;
    /* Original BSP CRC is a nonzero host identity, not a runtime arena FNV. */
    runtime.arenaFNV1a=(uint32_t)strtoul(argv[5],NULL,10);assert(runtime.arenaFNV1a);
    runtime.lines=rawLines;runtime.lineCount=nl;runtime.lineBytes=nl*10;
    runtime.blockMap=block;runtime.blockMapBytes=sizeof block;
    g.doomRpg=&root;
    render.numMapSprites=(int)ns;render.linesLength=(int)nl;render.firstDropSprite=(int)ns;
    for(unsigned i=0;i<ns;++i){
        const uint8_t* b=rawSprites+5*i;
        Sprite_t* s=&render.mapSprites[i];
        s->x=b[0]*8;s->y=b[1]*8;s->info=(int)((uint32_t)b[2]|(uint32_t)le16(b+3)<<16);
        original_sprite_nudge(s);
    }
    for(unsigned i=0;i<8;++i)render.dropSprites[i]=&render.mapSprites[ns+i];
    for(unsigned i=0;i<nl;++i){
        const uint8_t* b=rawLines+10*i;
        Line_t* l=&render.lines[i];
        l->vert1=(Vert){b[0]*8,b[1]*8};l->vert2=(Vert){b[2]*8,b[3]*8};
        l->texture=le16(b+4);l->flags=(int)le32(b+6);
        original_line_nudge(l);
    }
    for(unsigned t=0;t<1024;++t)render.mapFlags[t]=(block[t>>2]>>((t&3)*2))&3;
    assert(EspMapLineState_buildFromRuntime());
    assert(EspMapLineTextureState_buildFromRuntime());
    Game_loadMapEntities(&g);
    assert(g.entities[0].def&&g.entities[0].def->eType==9);
    assert(g.entities[1].def&&g.entities[1].def->eType==8);
    assert(EspMapSpriteTopology_buildFromRuntime(&entry));
    compareOwner(ns,argv[4]);
    compareSpriteRelinks(ns,argv[4]);
    comparePositions(ns,argv[4]);
    compareCrates(ns,argv[4]);
    compareResourceTransactions(ns,argv[4]);
    compareDeathTransactions(ns,argv[4]);
    compareCorpseRings(argv[4]);
    EspMapSpriteTopology_reset();
    assert(!EspMapSpriteTopology_isReady());

    unsigned entity=2,sprites=0,hidden=0,lines=0,wallReplaced=0,maskedSprites=0,mixed=0,blocked=0;
    /* Compare each source sprite against the original allocated entity row,
     * including unlinked sprites, fallbacks and excluded source sort bias. */
    for(unsigned i=0;i<ns;++i){
        EspNativeSubtype10InitialSprite row;
        assert(EspNativeSubtype10InitialSprite_read(i,&row));
        Entity_t* e=entity<(unsigned)g.firstDropIndex?&g.entities[entity]:NULL;
        int exists=e&&(unsigned)(e->info&65535)==i+1;
        assert(row.exists==exists);
        if(!exists)continue;
        ++entity;++sprites;
        assert(row.type==e->def->eType);
        if(!(e->info&0x4000000)){assert(row.tile==UINT16_MAX);++hidden;continue;}
        assert(row.tile==(unsigned)e->linkIndex&&row.tile<1024);
        ++spriteCount[row.tile];spriteTypes[row.tile]|=UINT32_C(1)<<row.type;
    }
    assert(entity==(unsigned)g.firstDropIndex);
    assert(g.firstSpecialEntityIndex==g.firstDropIndex+8);
    for(int i=g.firstDropIndex;i<g.firstSpecialEntityIndex;++i)
        assert(!(g.entities[i].info&0x4000000));
    for(unsigned t=0;t<1024;++t)lineHead[t]=UINT16_MAX;
    for(int i=g.firstSpecialEntityIndex;i<=g.lastSpecialEntityIndex;++i){
        Entity_t* e=&g.entities[i];
        unsigned t=(unsigned)e->linkIndex,source=(unsigned)(e->info&65535)-1U;
        assert((e->info&0x200000)&&(e->info&0x4000000)&&source<nl&&t<1024);
        lineTypes[t]|=UINT32_C(1)<<e->def->eType;
        ++lineCount[t];lineHead[t]=(uint16_t)source;++lines;
        if(render.lines[source].flags&64)++sourceOpen[t];
    }
    /* First compare pre-wall line census, then exact post-wall reachable
     * type masks, member counts and actual head order from original links. */
    for(unsigned t=0;t<1024;++t){
        EspNativeSubtype10LineCensus c={0};
        c.initialHead=UINT16_MAX;
        if(nl)assert(EspNativeSubtype10LineCensus_read((uint16_t)t,&c));
        assert(c.initialTypes==lineTypes[t]&&c.initialCount==lineCount[t]&&
               c.initialHead==lineHead[t]&&c.sourceOpenCount==sourceOpen[t]);
        assert(c.closedCount+c.sourceOpenCount==c.initialCount);
        uint8_t flags;
        assert(EspMapRuntime_getBlockCell(t,&flags)&&flags==render.mapFlags[t]);
        assert(EspNativeSubtype10Occupancy_initialTypes(spriteTypes[t]|c.initialTypes,
                    c.initialCount!=0,flags&1U,&types[t]));
        uint32_t originalTypes=0;
        unsigned members=0;
        const int wall=(flags&1U)&&!c.initialCount;
        if(wall){++wallReplaced;maskedSprites+=spriteCount[t];}
        if(c.initialCount&&spriteCount[t])++mixed;
        int lastLine=N,lastSprite=N,sawSprite=0;
        for(Entity_t* e=g.entityDb[t];e;e=e->nextOnTile){
            assert(++members<=2*N+10&&e->def);
            originalTypes|=UINT32_C(1)<<e->def->eType;
            if(wall){assert(e==&g.entities[0]&&e->nextOnTile==NULL);continue;}
            assert((unsigned)e->linkIndex==t);
            int source=(e->info&65535)-1;
            if(e->info&0x200000){
                assert(!sawSprite&&source<lastLine);
                lastLine=source;
            }else{
                sawSprite=1;assert(source<lastSprite);lastSprite=source;
            }
        }
        assert(members==(wall?1U:(unsigned)spriteCount[t]+lineCount[t]));
        assert(types[t]==originalTypes);
        if(types[t]&0x3f87U)++blocked;
    }
    /* Every tile with player destination elsewhere, then destination on it.
     * Actual original Game_findMapEntityXYFlag, not a segment trace. */
    for(unsigned t=0;t<1024;++t){
        int x=(int)(t%32)*64+32,y=(int)(t/32)*64+32;
        unsigned elsewhere=(t+1U)%1024U;
        canvas.destX=(int)(elsewhere%32)*64+32;canvas.destY=(int)(elsewhere/32)*64+32;
        int expected=Game_findMapEntityXYFlag(&g,x,y,0x3f87)!=NULL;
        assert(EspNativeSubtype10Occupancy_query(x,y,canvas.destX,canvas.destY,0x3f87,readTypes,NULL)==expected);
        canvas.destX=x;canvas.destY=y;
        assert(Game_findMapEntityXYFlag(&g,x,y,0x3f87)==&g.entities[1]);
        assert(EspNativeSubtype10Occupancy_query(x,y,x,y,0x3f87,readTypes,NULL)==ESP_SUBTYPE10_OCCUPANCY_BLOCKED);
    }
    EspNativeSubtype10InitialSprite bad={42,17,1},copy=bad;
    assert(!EspNativeSubtype10InitialSprite_read(ns,&bad)&&!memcmp(&bad,&copy,sizeof bad));
    assert(!EspNativeSubtype10InitialSprite_read(0,NULL));
    printf("[SUBTYPE10-P3B-B4C-MAP] PASS map=%s sprites=%u unlinked=%u lines=%u wallHeads=%u maskedSprites=%u mixed=%u blocked=%u tiles=1024 queries=2048\n",
           argv[4],sprites,hidden,lines,wallReplaced,maskedSprites,mixed,blocked);
    compareLineLife(nl,argv[4]);
    compareMutableOwners(nl,argv[4]);
    EspMapLineTextureState_reset();
    EspMapLineState_reset();
    assert(!EspMapLineTextureState_isReady()&&!EspMapLineState_isReady());
    EspEntityDefTypeCatalog_cydTestRelease();
    return 0;
}
