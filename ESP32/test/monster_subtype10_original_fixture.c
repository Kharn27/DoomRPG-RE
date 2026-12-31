/* Host-only scaffolding for actual extracted legacy functions.
 * No desktop object is imported into an ESP32 firmware translation unit. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../include/esp_native_subtype10_terminal.h"
#include "../include/esp_native_subtype10_corpse.h"
#include "../include/esp_native_subtype10_inactive_order.h"
#include "../include/esp_native_subtype10_corpse_trim.h"
#include "../include/esp_native_subtype10_occupancy.h"
#include "../include/esp_native_subtype10_raise.h"

typedef uint8_t byte;
typedef bool boolean;
#define RANDTABLESIZE 128
#define MS_PER_CHAR 128
#define SDL_snprintf snprintf
typedef struct Entity Entity_t;
typedef struct DoomRPG DoomRPG_t;
typedef struct { uint32_t param1; } CombatEntity_t;
typedef struct {
    Entity_t *target, *nextAttacker, *nextOnList, *prevOnList;
    int x, y, frameTime, animFrameTime;
    CombatEntity_t ce;
} EntityMonster_t;
typedef struct { int eType, eSubType; const char *name; } Def;
struct Entity {
    int info, linkIndex;
    EntityMonster_t *monster;
    DoomRPG_t *doomRpg;
    Def *def;
    Entity_t *nextOnTile, *prevOnTile;
};
typedef struct { int x,y; uint32_t info; Entity_t* ent; } Sprite_t;
typedef struct { Sprite_t mapSprites[8]; uint8_t mapFlags[1024]; } Render;
typedef struct { int destX,destY,viewStepX,viewStepY,viewX,viewY,time; } DoomCanvas_t;
typedef struct { char text[MS_PER_CHAR]; } Hud_t;
typedef struct { byte randTable[RANDTABLESIZE]; int nextRand; } Random_t;
typedef struct {
    DoomRPG_t *doomRpg;
    Entity_t *activeMonsters,*inactiveMonsters,*combatMonsters,*soundMonster;
    Entity_t *entityDb[1024],*traceEntities[8],entities[8];
    int numTraceEntities;
    boolean interpolatingMonsters;
} Game_t;
typedef struct {
    DoomRPG_t *doomRpg;
    struct { int rangeMin; } weaponInfo[19];
    Entity_t *curTarget;
    int attackerWeaponId;
} Combat_t;
struct DoomRPG {
    Render *render;
    DoomCanvas_t *doomCanvas;
    Game_t *game;
    Combat_t *combat;
    Hud_t *hud;
    Random_t random;
    void* sound;
};
static DoomRPG_t root;
static Game_t game;
static Combat_t combat;
static Render render;
static DoomCanvas_t canvas;
static Hud_t hud;
static EntityMonster_t monsters[8];
static Def defs[8];
static int refills, traceCalls, moveCalls, continuationCalls, facingCalls;
static int moveResult,moveTargetX,moveTargetY,traceBlock;
static byte refillFirst;
static void DoomRPG_setRand(Random_t *r) {
    ++refills;
    memset(r->randTable,0,sizeof(r->randTable));
    r->randTable[0]=refillFirst;
    r->nextRand=0;
}
static int EntityMonster_getSoundID(EntityMonster_t *m,int n) {
    (void)m; (void)n; return 0;
}
static void Game_trace(Game_t *g,int sx,int sy,int dx,int dy,Entity_t *e,int mask) {
    (void)g;(void)sx;(void)sy;(void)dx;(void)dy;(void)e;
    assert(mask==22151); ++traceCalls;
    g->numTraceEntities=traceBlock?1:0;
    if(traceBlock)g->traceEntities[0]=&g->entities[6];
}
static boolean Entity_aiGoal_MOVE(Entity_t *e,int sx,int sy,int dx,int dy) {
    (void)e;(void)sx;(void)sy;
    moveTargetX=dx;moveTargetY=dy;
    ++moveCalls; return moveResult!=0;
}
static int deathSoundEnabled,deathSoundID,deathSoundPriority,deathSoundLookups;
static int EntityMonster_getSoundRnd(EntityMonster_t* m,int n){
    (void)m;assert(deathSoundEnabled&&n==8);
    ++deathSoundLookups;return 4321;
}
static void Sound_playSound(void* sound,int id,int a,int b) {
    (void)sound;assert(deathSoundEnabled&&!deathSoundID&&a==0);
    deathSoundID=id;deathSoundPriority=b;
}
static int Entity_aiMoveToGoal(Entity_t *e);
static char *Hud_getMessageBuffer(Hud_t *h) {return h->text;}
static void Hud_finishMessageBuffer(Hud_t *h) {(void)h;}
static void Hud_addMessage(Hud_t *h,const char *s) {
    (void)snprintf(h->text,sizeof(h->text),"%s",s);
}
static void DoomCanvas_checkFacingEntity(DoomCanvas_t *c) {(void)c;++facingCalls;}
#include "legacy.inc"

static int Entity_aiMoveToGoal(Entity_t *e) {
    ++continuationCalls;return Original_aiMoveToGoal(e);
}

#define E(i) (&game.entities[(i)])
#define S(i) (&render.mapSprites[(i)])
#define SPECIAL 0x1000000
#define RESERVED 0x2000000
#define ALT 0x800000
#define ACTIVE 0x80000
#define ALIVE 0x40000
#define LINKED 0x4000000
#define QUEUED 0x10000

static void init(void) {
    memset(&root,0,sizeof(root)); memset(&game,0,sizeof(game));
    memset(&combat,0,sizeof(combat)); memset(&render,0,sizeof(render));
    memset(&canvas,0,sizeof(canvas)); memset(&hud,0,sizeof(hud));
    memset(monsters,0,sizeof(monsters)); memset(defs,0,sizeof(defs));
    root.game=&game; root.combat=&combat; root.render=&render;
    root.doomCanvas=&canvas;root.hud=&hud;game.doomRpg=&root;
    combat.doomRpg=&root;
    canvas.destX=352; canvas.destY=160; canvas.viewStepX=64;
    refills=traceCalls=moveCalls=continuationCalls=facingCalls=0;
    moveResult=1; refillFirst=0;moveTargetX=moveTargetY=traceBlock=0;
    canvas.viewX=canvas.destX;canvas.viewY=canvas.destY;canvas.time=1000;
    #include "ranges.inc"
    for(int i=2;i<=5;++i){
        E(i)->info=(i+1)|ACTIVE; E(i)->def=&defs[i];
        E(i)->monster=&monsters[i]; E(i)->doomRpg=&root;
        defs[i].eType=1; defs[i].eSubType=(i==2||i==5)?10:3;
        defs[i].name="fixture";
        S(i)->x=monsters[i].x=160;
        S(i)->y=monsters[i].y=160;S(i)->ent=E(i);
        Game_deactivate(&game,E(i));
    }
    Game_activate(&game,E(2)); E(2)->info|=ALIVE;
    assert(game.inactiveMonsters==E(3));
    assert(monsterAttacks[20]==15 && monsterAttacks[21]==15);
    assert(combat.weaponInfo[15].rangeMin==3);
}
static void corpse(int i,int dx,int dy) {
    S(i)->x=monsters[i].x=160+dx;
    S(i)->y=monsters[i].y=160+dy;
    S(i)->info=SPECIAL|0x800;
    E(i)->linkIndex=(S(i)->y>>6)*32+(S(i)->x>>6);
    monsters[i].ce.param1=(9U<<24)|(18U<<8);
}
/* P3a differential adapter: actual original inactive ring and occupancy
 * leaf. This is NOT a native topology adapter or inactive-order owner. */
static unsigned corpseComparisons;
static int corpseRead(void* context,uint16_t ordinal,EspNativeSubtype10CorpseCandidate* row) {
    Game_t* g=context;
    Entity_t* e=g->inactiveMonsters;
    if(!e)return 0;
    for(uint16_t i=0;i<ordinal;++i){
        e=e->monster->nextOnList;
        if(!e||e==g->inactiveMonsters)return 0;
    }
    unsigned sprite=(unsigned)((e->info&65535)-1);
    if(sprite>=8)return 0;
    *row=(EspNativeSubtype10CorpseCandidate){(uint16_t)sprite,
        (int16_t)S(sprite)->x,(int16_t)S(sprite)->y,
        (uint8_t)((S(sprite)->info&SPECIAL)!=0),
        (uint8_t)((e->info&RESERVED)!=0)};
    return 1;
}
static int corpseOccupied(void* context,int16_t x,int16_t y,uint16_t mask) {
    assert(mask==16263);
    return Game_findMapEntityXYFlag(context,x,y,mask)!=NULL;
}
static uint16_t corpseCount(void) {
    uint16_t count=0;
    Entity_t* e=game.inactiveMonsters;
    if(e)do{
        assert(e&&e->monster&&count<8);
        ++count;
        e=e->monster->nextOnList;
    }while(e!=game.inactiveMonsters);
    return count;
}
static void thinkCompared(int caster,byte special) {
    uint16_t selected=UINT16_MAX;
    EspNativeSubtype10CorpseResult result=ESP_SUBTYPE10_CORPSE_NONE;
    if(special<84){
        const Random_t before=root.random;
        result=EspNativeSubtype10Corpse_select((int16_t)S(caster)->x,
            (int16_t)S(caster)->y,corpseCount(),corpseRead,corpseOccupied,&game,&selected);
        assert(result!=ESP_SUBTYPE10_CORPSE_INVALID);
        assert(memcmp(&before,&root.random,sizeof(before))==0);
        ++corpseComparisons;
    }
    Entity_aiThink(E(caster));
    if(special<84){
        assert(((E(caster)->info&SPECIAL)!=0)==(result==ESP_SUBTYPE10_CORPSE_FOUND));
        if(result==ESP_SUBTYPE10_CORPSE_FOUND)assert(monsters[caster].target==E(selected));
        else assert(selected==UINT16_MAX);
    }
}
static void decide(byte special,byte normal) {
    root.random.randTable[0]=special;
    root.random.randTable[1]=normal;
    thinkCompared(2,special);
}
static int corpseUnavailable(void* context,int16_t x,int16_t y,uint16_t mask) {
    (void)context;(void)x;(void)y;(void)mask;return -1;
}
static void corpseInvalidFixtures(void) {
    init();corpse(3,64,0);
    uint16_t selected=UINT16_MAX;
    assert(EspNativeSubtype10Corpse_select(160,160,0,corpseRead,corpseOccupied,&game,&selected)==ESP_SUBTYPE10_CORPSE_NONE);
    assert(EspNativeSubtype10Corpse_select(160,160,1025,corpseRead,corpseOccupied,&game,&selected)==ESP_SUBTYPE10_CORPSE_INVALID);
    assert(EspNativeSubtype10Corpse_select(-1,160,1,corpseRead,corpseOccupied,&game,&selected)==ESP_SUBTYPE10_CORPSE_INVALID);
    assert(EspNativeSubtype10Corpse_select(160,160,1,NULL,corpseOccupied,&game,&selected)==ESP_SUBTYPE10_CORPSE_INVALID);
    assert(EspNativeSubtype10Corpse_select(160,160,1,corpseRead,corpseUnavailable,&game,&selected)==ESP_SUBTYPE10_CORPSE_INVALID);
    assert(selected==UINT16_MAX);
    S(3)->info=0;S(4)->info=0;S(5)->info=0;
    assert(EspNativeSubtype10Corpse_select(160,160,4,corpseRead,corpseOccupied,&game,&selected)==ESP_SUBTYPE10_CORPSE_INVALID);
    assert(selected==UINT16_MAX);
}
static void ordinary(void) {
    assert((E(2)->info&SPECIAL)==0);
    assert((E(2)->info&ALT)!=0);
    assert(monsters[2].target==NULL);
    assert(root.random.nextRand==2);
    assert(traceCalls==1);
}
static void raised(int i) {
    assert((E(2)->info&(SPECIAL|QUEUED))==(SPECIAL|QUEUED));
    assert((E(2)->info&ALT)==0);
    assert(monsters[2].target==E(i));
    assert((E(i)->info&RESERVED)!=0);
    assert(game.combatMonsters==E(2));
    assert(root.random.nextRand==1);
    assert(traceCalls==0 && moveCalls==0);
}
static void compareInactive(const EspNativeSubtype10InactiveOrder* order) {
    assert(order->count==corpseCount());
    Entity_t* e=game.inactiveMonsters;
    for(uint16_t i=0;i<order->count;++i){
        assert(e==E(order->sprites[i]));
        e=e->monster->nextOnList;
    }
    assert(e==game.inactiveMonsters);
}
static void compareActive(const EspNativeMonsterLifecycle* life,const EspNativeGameplayMonsterView* view){
    assert(EspNativeMonsterLifecycle_shapeValid(life,view));
    Entity_t* e=game.activeMonsters;
    if(!life->activeCount)assert(!e);
    for(uint16_t i=0;i<life->activeCount;++i){
        const uint8_t ordinal=life->activeOrdinals[i];
        assert(ordinal<view->count&&e==E(view->records[ordinal].spriteIndex));
        assert((e->info&ACTIVE)&&e->monster->nextOnList->monster->prevOnList==e&&
               e->monster->prevOnList->monster->nextOnList==e);
        e=e->monster->nextOnList;
    }
    assert(e==game.activeMonsters);
}
static void inactiveOrderFixtures(void) {
    unsigned transitions=0;
    /* All 4^5 activation/deactivation histories, including head, tail,
     * middle, singleton and empty transitions on actual legacy rings. */
    for(unsigned history=0;history<1024;++history){
        init();
        EspNativeSubtype10InactiveOrder order={0};
        for(unsigned i=3;i<=5;++i)assert(EspNativeSubtype10Inactive_append(&order,(uint16_t)i));
        compareInactive(&order);
        EspNativeGameplayMonsterRecord records[4]={0};
        for(unsigned i=0;i<4U;++i){
            records[i].spriteIndex=(uint16_t)(i+2U);
            records[i].defTile=(uint16_t)(40U+i);
            records[i].subtype=(uint8_t)defs[i+2U].eSubType;
            records[i].alive=1U;
        }
        EspNativeGameplayMonsterView view={.records=records,.count=4U,.sourceArenaFNV1a=1U};
        EspNativeMonsterLifecycle life;
        assert(EspNativeMonsterLifecycle_init(&life,&view,1U)&&
               EspNativeMonsterLifecycle_activate(&life,&view,2U));
        compareActive(&life,&view);
        unsigned choices=history;
        for(unsigned step=0;step<5;++step){
            const uint16_t sprite=(uint16_t)(2U+(choices&3U));choices>>=2;
            if(E(sprite)->info&ACTIVE){
                Game_deactivate(&game,E(sprite));
                assert(EspNativeSubtype10Inactive_append(&order,sprite));
                assert(EspNativeMonsterLifecycle_deactivate(&life,&view,sprite));
                const EspNativeMonsterLifecycle stable=life;
                assert(EspNativeMonsterLifecycle_deactivate(&life,&view,sprite)&&!memcmp(&stable,&life,sizeof life));
            }else{
                Game_activate(&game,E(sprite));
                assert(EspNativeSubtype10Inactive_remove(&order,sprite));
                assert(EspNativeMonsterLifecycle_activate(&life,&view,sprite));
                const EspNativeMonsterLifecycle stable=life;
                assert(EspNativeMonsterLifecycle_activate(&life,&view,sprite)&&!memcmp(&stable,&life,sizeof life));
            }
            assert(!memcmp(&life.inactive,&order,sizeof order));
            compareInactive(&order);compareActive(&life,&view);++transitions;
        }
    }
    EspNativeSubtype10InactiveOrder full={0};
    for(uint16_t i=0;i<ESP_SUBTYPE10_INACTIVE_MAX;++i)
        assert(EspNativeSubtype10Inactive_append(&full,i));
    EspNativeSubtype10InactiveOrder before=full;
    assert(!EspNativeSubtype10Inactive_append(&full,100));
    assert(!EspNativeSubtype10Inactive_remove(&full,100));
    assert(memcmp(&full,&before,sizeof full)==0);
    assert(EspNativeSubtype10Inactive_remove(&full,0));
    before=full;
    assert(!EspNativeSubtype10Inactive_append(&full,1));
    assert(!EspNativeSubtype10Inactive_append(&full,1024));
    assert(memcmp(&full,&before,sizeof full)==0);
    assert(EspNativeSubtype10Inactive_append(&full,100));
    assert(full.count==100&&full.sprites[0]==1&&full.sprites[99]==100);
    printf("[SUBTYPE10-P3B-ORIGINAL] PASS histories=1024 transitions=%u capacity=100 rejects=4 order=exact\n",transitions);
}
static unsigned trimCases,trimmedTotal;
static void trimFixture(const uint16_t ids[4],unsigned n,unsigned pattern){
    init();
    /* Remove every member, then rebuild the exact requested prefix.
     * E(6) is only the caller supplying doomRpg; it is not on either ring. */
    for(unsigned i=3;i<=5;++i)Game_activate(&game,E(i));
    assert(game.inactiveMonsters==NULL);
    E(6)->doomRpg=&root;
    EspNativeSubtype10InactiveOrder order={0};
    uint32_t spriteBefore[4]={0};
    int entityBefore[4]={0};
    for(unsigned i=0;i<n;++i){
        const unsigned id=ids[i],state=(pattern>>(2U*i))&3U;
        Game_deactivate(&game,E(id));
        assert(EspNativeSubtype10Inactive_append(&order,(uint16_t)id));
        S(id)->x=state==2U?224:160; S(id)->y=160;
        S(id)->info=UINT32_C(0x80000800)|(state?SPECIAL:0U);
        if(state==3U)E(id)->info|=RESERVED;
        spriteBefore[i]=S(id)->info; entityBefore[i]=E(id)->info;
    }
    compareInactive(&order);
    const Random_t rngBefore=root.random;
    EspNativeSubtype10TrimPlan plan={{0},0};
    assert(EspNativeSubtype10Trim_plan(160,160,&order,corpseRead,&game,&plan));
    for(unsigned i=0;i<n;++i){
        assert(S(ids[i])->info==spriteBefore[i]&&E(ids[i])->info==entityBefore[i]);
    }
    Entity_trimCorpsePile(E(6),160,160);
    unsigned actual=0;
    for(unsigned i=0;i<n;++i){
        const unsigned id=ids[i];
        const int hide=(plan.bits[i>>3]>>(i&7U))&1U;
        assert(S(id)->info==(hide?((spriteBefore[i]&~(uint32_t)SPECIAL)|UINT32_C(0x10000)):spriteBefore[i]));
        assert(E(id)->info==(entityBefore[i]|(hide?0x20000:0)));
        if(hide)++actual;
        if(!i)assert(!hide);
    }
    assert(actual==plan.count&&memcmp(&rngBefore,&root.random,sizeof rngBefore)==0);
    compareInactive(&order);
    trimmedTotal+=actual;++trimCases;
}
static void trimFixtures(void){
    /* 24 complete permutations x 256 flag/geometry rows, plus all
     * empty/singleton/pair/triple prefix permutations and patterns. */
    uint16_t ids[4];
    for(uint16_t a=2;a<=5;++a)for(uint16_t b=2;b<=5;++b)if(a!=b)
        for(uint16_t c=2;c<=5;++c)if(c!=a&&c!=b)
            for(uint16_t d=2;d<=5;++d)if(d!=a&&d!=b&&d!=c){
                ids[0]=a;ids[1]=b;ids[2]=c;ids[3]=d;
                for(unsigned n=0;n<=4;++n)
                    for(unsigned p=0;p<(1U<<(2U*n));++p)trimFixture(ids,n,p);
            }
    assert(trimCases==8184U&&trimmedTotal>0U);
    init();
    EspNativeSubtype10InactiveOrder order={0};
    assert(EspNativeSubtype10Inactive_append(&order,3));
    assert(EspNativeSubtype10Inactive_append(&order,4));
    assert(EspNativeSubtype10Inactive_append(&order,5));
    EspNativeSubtype10TrimPlan sentinel,before;
    memset(&sentinel,0xa5,sizeof sentinel);before=sentinel;
    assert(!EspNativeSubtype10Trim_plan(-1,160,&order,corpseRead,&game,&sentinel));
    order.sprites[1]=3;
    assert(!EspNativeSubtype10Trim_plan(160,160,&order,corpseRead,&game,&sentinel));
    order.sprites[1]=4;order.count=4;order.sprites[3]=2;
    assert(!EspNativeSubtype10Trim_plan(160,160,&order,corpseRead,&game,&sentinel));
    order.count=101;
    assert(!EspNativeSubtype10Trim_plan(160,160,&order,corpseRead,&game,&sentinel));
    assert(memcmp(&sentinel,&before,sizeof sentinel)==0);
    printf("[SUBTYPE10-P3B-TRIM-ORIGINAL] PASS cases=%u trimmed=%u rejects=4 head=excluded reserved=not-exempt order=exact publication=no\n",trimCases,trimmedTotal);
}
/* P3b-b4a: compare complete reachable type sets and exact boolean mask
 * to extracted original link, unlink, wall pass and XYFlag. No native
 * world adapter: the provider below is a controlled independent type set. */
typedef struct {
    uint32_t types;
    uint16_t tile;
    unsigned calls;
    int status;
} OccupancyFixture;
static int occupancyTypes(void* context,uint16_t tile,uint32_t* out) {
    OccupancyFixture* f=context;
    ++f->calls;
    assert(tile==f->tile);
    if(f->status!=1)return f->status;
    *out=f->types;
    return 1;
}
static uint32_t originalReachableTypes(uint16_t tile) {
    uint32_t bits=0;
    unsigned count=0;
    for(Entity_t* e=game.entityDb[tile];e;e=e->nextOnTile){
        assert(e->def&&e->def->eType>=0&&e->def->eType<=16&&++count<=8U);
        bits|=UINT32_C(1)<<e->def->eType;
    }
    return bits;
}
static void occupancyFixtures(void) {
    unsigned cases=0, later=0;
    const uint16_t tile=33U;
    for(unsigned n=0,limit=1;n<=3;++n,limit*=17U)
    for(unsigned code=0;code<limit;++code)
    for(unsigned wall=0;wall<=1;++wall)
    for(unsigned headLine=0;headLine<=1;++headLine){
        if(!n&&headLine)continue;
        init();
        E(0)->def=&defs[0]; defs[0].eType=9;
        E(1)->def=&defs[1]; defs[1].eType=8;
        canvas.destX=160;canvas.destY=96;
        canvas.viewX=96;canvas.viewY=96;
        unsigned digits=code;
        uint32_t types=0,projected=UINT32_MAX;
        for(unsigned j=0;j<n;++j){
            unsigned type=digits%17U;digits/=17U;
            Entity_t* e=E(j+2U);
            e->def=&defs[j+2U];e->def->eType=(int)type;
            if(headLine&&j+1U==n)e->info|=0x200000;
            Game_linkEntity(&game,e,1,1);
            types|=UINT32_C(1)<<type;
        }
        render.mapFlags[tile]=(uint8_t)wall;
        assert(EspNativeSubtype10Occupancy_initialTypes(types,(uint8_t)headLine,(uint8_t)wall,&projected));
        original_wall_pass(&game);
        assert(projected==originalReachableTypes(tile));
        OccupancyFixture f={projected,tile,0,1};
        const Random_t rng=root.random;
        for(unsigned edge=0;edge<2;++edge){
            int16_t q=edge?127:64;
            const int expected=Game_findMapEntityXYFlag(&game,q,q,16263)!=NULL;
            assert(EspNativeSubtype10Occupancy_query(q,q,160,96,16263,occupancyTypes,&f)==expected);
        }
        assert(f.calls==2U);
        /* Same destination tile, different sub-tile coordinate. The
         * current view is on the other tile; it must not block that tile. */
        assert(Game_findMapEntityXYFlag(&game,191,127,16263)==E(1));
        assert(EspNativeSubtype10Occupancy_query(191,127,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_BLOCKED);
        assert(f.calls==2U);
        /* A later entity can prepend to a wall sentinel. Recomputing the
         * original wall initialization here would lose that new type. */
        if(wall&&!headLine){
            E(6)->def=&defs[6];defs[6].eType=1;
            Game_linkEntity(&game,E(6),1,1);
            f.types=projected|(UINT32_C(1)<<1);
            assert(originalReachableTypes(tile)==f.types);
            assert(EspNativeSubtype10Occupancy_query(96,96,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_BLOCKED);
            Game_unlinkEntity(&game,E(6));
            f.types=projected;
            assert(originalReachableTypes(tile)==projected);
            ++later;
        }
        assert(!memcmp(&root.random,&rng,sizeof rng));
        ++cases;
    }
    assert(cases==20878U&&later==5220U);
    uint32_t out=0xdeadbeefU;
    assert(!EspNativeSubtype10Occupancy_initialTypes(0,1,1,&out)&&out==0xdeadbeefU);
    assert(!EspNativeSubtype10Occupancy_initialTypes(1,2,1,&out)&&out==0xdeadbeefU);
    assert(!EspNativeSubtype10Occupancy_initialTypes(1,0,2,&out)&&out==0xdeadbeefU);
    assert(!EspNativeSubtype10Occupancy_initialTypes(1,0,0,NULL));
    OccupancyFixture f={0,33,0,0};
    assert(EspNativeSubtype10Occupancy_query(96,96,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(f.calls==1);
    f.status=-1;
    assert(EspNativeSubtype10Occupancy_query(96,96,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(EspNativeSubtype10Occupancy_query(96,96,160,96,0xf287U,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(EspNativeSubtype10Occupancy_query(-1,96,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(EspNativeSubtype10Occupancy_query(96,96,2048,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(EspNativeSubtype10Occupancy_query(96,96,160,96,16263,NULL,&f)==ESP_SUBTYPE10_OCCUPANCY_INVALID);
    assert(f.calls==2);
    assert(EspNativeSubtype10Occupancy_query(191,127,160,96,16263,occupancyTypes,&f)==ESP_SUBTYPE10_OCCUPANCY_BLOCKED);
    assert(f.calls==2);
    printf("[SUBTYPE10-P3B-B4A-ORIGINAL] PASS initialChains=%u laterLinkUnlink=%u mask=3f87 sentinel=destination invalid=10 scope=controlled-chain\n",cases,later);
}


/* Compare candidate stage2 against the actual extracted legacy body.
 * The fixture explicitly supplies a previously acquired reservation,
 * including the original trim flags for an in-flight masked target. */
static int raiseOracleTypes(void* context,uint16_t tile,uint32_t* types){
    Game_t* g=context;
    uint32_t mask=0;unsigned visited=0;
    for(Entity_t* e=g->entityDb[tile];e;e=e->nextOnTile){
        assert(e->def&&e->def->eType>=0&&e->def->eType<32&&++visited<=8U);
        mask|=UINT32_C(1)<<e->def->eType;
    }
    *types=mask;return 1;
}
static int secondDeathPosition(void* context,uint16_t sprite,int16_t* x,int16_t* y){
    (void)context;
    if(sprite>=8U)return 0;
    *x=(int16_t)S(sprite)->x;*y=(int16_t)S(sprite)->y;return 1;
}
static void raiseStageFixtures(void){
    unsigned cases=0,hiddenReady=0,ready=0,blocked=0,repeatGib=0,repeatNormal=0,shownGib=0;
    for(unsigned hidden=0;hidden<2U;++hidden)
    for(unsigned occupation=0;occupation<3U;++occupation)
    for(unsigned spent=0;spent<2U;++spent)
    for(unsigned alternate=0;alternate<2U;++alternate)
    for(unsigned stats=0;stats<2U;++stats){
        init();corpse(3,64,0);decide(83,0);raised(3);
        combat.curTarget=E(3);combat.attackerWeaponId=18;
        E(4)->info|=ALIVE;E(5)->info|=ALIVE;
        E(3)->info|=(spent?0x100000:0)|(alternate?ALT:0);
        if(hidden){S(3)->info=(S(3)->info&~SPECIAL)|0x10000U;E(3)->info|=0x20000;}
        monsters[3].nextAttacker=E(4);
        uint32_t packed=stats?UINT32_C(0xffff0100):UINT32_C(0x0107ff00);
        monsters[3].ce.param1=packed;
        if(occupation!=2U){
            E(6)->def=&defs[6];defs[6].eType=occupation==1U?1:3;
            Game_linkEntity(&game,E(6),S(3)->x>>6,S(3)->y>>6);
        }else{canvas.destX=S(3)->x;canvas.destY=S(3)->y;}
        EspNativeGameplayMonsterRecord records[4]={0};
        EspNativeGameplayMonsterPositionRecord positions[4]={0};
        for(unsigned i=0;i<4U;++i){
            unsigned sprite=i+2U;
            records[i].spriteIndex=(uint16_t)sprite;records[i].defTile=(uint16_t)(40U+i);
            records[i].subtype=(uint8_t)defs[sprite].eSubType;
            records[i].alive=1U;records[i].param1=UINT32_C(0x01010101);
            positions[i].spriteIndex=(uint16_t)sprite;
            positions[i].worldX=(uint16_t)S(sprite)->x;positions[i].worldY=(uint16_t)S(sprite)->y;
            positions[i].tileIndex=(uint16_t)((S(sprite)->y>>6)*32+(S(sprite)->x>>6));
        }
        EspNativeGameplayMonsterView m={.records=records,.count=4U,.sourceArenaFNV1a=1U};
        EspNativeGameplayMonsterPositionView p={.records=positions,.count=4U,.sourceArenaFNV1a=1U,.active=1U};
        EspNativeMonsterLifecycle life;EspNativeSubtype10Reservations claims;
        EspNativeSubtype10DeathOrigins origins={0};
        assert(EspNativeMonsterLifecycle_init(&life,&m,1U));
        assert(EspNativeSubtype10Reservations_init(&claims,&life,&m,&p,&origins,1U));
        assert(EspNativeMonsterLifecycle_activate(&life,&m,2U));
        records[1].alive=0U;records[1].param1=packed;
        records[1].alternateAttack=(uint8_t)alternate;records[1].param2=UINT32_C(0xabcdef01);
        EspNativeMonsterLifecycle_write(&life,1U,hidden?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE);
        if(spent)EspNativeMonsterDropOnce_write(&life.drops,1U,ESP_NATIVE_DROP_ONCE_SPENT);
        claims.bits[0]|=2U;
        assert(EspNativeSubtype10DeathOrigin_write(&origins,1U,ESP_SUBTYPE10_DEATH_NORMAL));
        EspNativeSubtype10RaiseStage stage,unchanged;
        memset(&stage,0xa5,sizeof stage);unchanged=stage;
        const Random_t rng=root.random;
        EspNativeSubtype10RaiseResult result=EspNativeSubtype10Raise_prepare(&life,&claims,&origins,&m,&p,
            2U,3U,(uint16_t)E(3)->linkIndex,(int16_t)canvas.destX,(int16_t)canvas.destY,raiseOracleTypes,&game,&stage);
        assert(!memcmp(&rng,&root.random,sizeof rng));
        compareActive(&life,&m);
        resolve_raise(&combat);
        assert(!memcmp(&rng,&root.random,sizeof rng));
        if(occupation){
            assert(result==ESP_SUBTYPE10_RAISE_BLOCKED&&!memcmp(&stage,&unchanged,sizeof stage));
            assert(strcmp(hud.text,"Raise failed!")==0&&E(3)->info&RESERVED);
            assert(!(E(3)->info&ALIVE)&&monsters[3].ce.param1==packed&&!facingCalls);
            compareActive(&life,&m);
            ++blocked;
        }else{
            assert(result==ESP_SUBTYPE10_RAISE_READY&&stage.retainTrimHidden==hidden);
            assert(stage.linkTile==E(3)->linkIndex&&stage.after.param1==monsters[3].ce.param1);
            assert(stage.after.alive&&stage.after.param2==records[1].param2&&stage.after.alternateAttack==alternate);
            assert(!memcmp(&stage.before,&records[1],sizeof stage.before));
            assert(!!(S(3)->info&0x10000U)==hidden&&!!(E(3)->info&0x20000)==hidden);
            assert(!(S(3)->info&(SPECIAL|0x1e00U))&&!(E(3)->info&RESERVED));
            assert((E(3)->info&(ACTIVE|ALIVE|LINKED))==(ACTIVE|ALIVE|LINKED));
            assert(monsters[3].nextAttacker==NULL&&facingCalls==1);
            assert(game.entityDb[E(3)->linkIndex]==E(3)&&E(3)->nextOnTile==E(6)&&E(6)->prevOnTile==E(3));
            assert(strcmp(hud.text,"fixture is revived!")==0);
            assert(!EspNativeSubtype10Reservations_raw(&stage.reservations,1U)&&
                   !memcmp(&life.drops,&stage.lifecycle.drops,sizeof life.drops));
            assert(!!(E(3)->info&0x100000)==spent);
            records[1]=stage.after;
            assert(stage.lifecycle.activeCount==life.activeCount+1U&&
                   stage.lifecycle.activeOrdinals[stage.lifecycle.activeCount-1U]==1U);
            compareActive(&stage.lifecycle,&m);
            assert(EspNativeSubtype10Reservations_valid(&stage.reservations,&stage.lifecycle,&m,&p,&stage.origins));
            assert(corpseCount()==stage.lifecycle.inactive.count);
            for(uint16_t j=0;j<corpseCount();++j){
                EspNativeSubtype10CorpseCandidate row;
                assert(corpseRead(&game,j,&row)&&row.sprite==stage.lifecycle.inactive.sprites[j]);
            }
            assert(EspNativeMonsterLifecycle_gibHistory(&stage.lifecycle,1U)==hidden);
            /* SHOW-equivalent controlled sprite flag change, NOT a script
             * execution. It cannot change the legacy entity gib history. */
            if(alternate)S(3)->info&=~0x10000U;
            uint8_t effective=99U,classify=99U;
            EspNativeMonsterLifecycle second=stage.lifecycle,stale=second;
            assert(EspNativeMonsterLifecycle_deathGib(&stage.lifecycle,&m,3U,0U,&effective)&&effective==hidden);
            assert(!EspNativeMonsterLifecycle_deathGib(&stage.lifecycle,&m,3U,2U,&effective)&&effective==hidden);
            /* Tail, unknown-history and contradictory corpse/gib images
             * cannot be admitted as a trusted lifecycle. */
            EspNativeMonsterLifecycle bad=stage.lifecycle;
            bad.entityGib[0]|=0x80U;
            assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&m));
            bad=stage.lifecycle;bad.reserved[0]=1U;
            assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&m));
            assert(EspNativeMonsterLifecycle_prepareDeath(&stage.lifecycle,&m,3U,0U,0x1ffU,
                secondDeathPosition,NULL,&second,&classify));
            assert(!memcmp(&stage.lifecycle,&stale,sizeof stale)&&classify==!spent);
            assert(EspNativeMonsterLifecycle_gibHistory(&second,1U)==hidden);
            assert(EspNativeMonsterLifecycle_raw(&second,1U)==
                (hidden?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE));
            assert(EspNativeMonsterDropOnce_raw(&second.drops,1U)==ESP_NATIVE_DROP_ONCE_SPENT);
            if(hidden){
                bad=second;
                bad.entityGib[0]&=(uint8_t)~2U;
                assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&m));
            }else{
                bad=second;bad.entityGib[0]|=2U;
                assert(!EspNativeMonsterLifecycle_shapeValid(&bad,&m));
            }
            deathSoundEnabled=1;deathSoundID=deathSoundPriority=deathSoundLookups=0;
            E(3)->info&=~ALIVE;
            originalDeathBranch(E(3),S(3));
            deathSoundEnabled=0;
            assert(deathSoundID==(hidden?5091:4321)&&deathSoundPriority==(hidden?3:5));
            assert(deathSoundLookups==!hidden);
            assert(!!(S(3)->info&SPECIAL)==!hidden);
            assert(!hidden||(S(3)->info&0x10000U));
            assert(!!(E(3)->info&0x20000)==hidden);
            Game_deactivate(&game,E(3));
            compareInactive(&second.inactive);
            compareActive(&second,&m);
            assert(second.activeCount==life.activeCount&&
                   !memcmp(second.activeOrdinals,life.activeOrdinals,sizeof life.activeOrdinals));
            EspNativeMonsterLifecycle again=stage.lifecycle;uint8_t againClassify=99U;
            assert(EspNativeMonsterLifecycle_prepareDeath(&stage.lifecycle,&m,3U,0U,0x1ffU,
                secondDeathPosition,NULL,&again,&againClassify));
            assert(!memcmp(&second,&again,sizeof second)&&againClassify==classify);
            records[1].alive=0U;
            assert(EspNativeMonsterLifecycle_residentValid(&second,&m,&p));
            ++ready;hiddenReady+=hidden;repeatGib+=hidden;repeatNormal+=!hidden;shownGib+=hidden&&alternate;
        }
        ++cases;
    }
    assert(cases==48U&&ready==16U&&hiddenReady==8U&&blocked==32U);
    assert(repeatGib==8U&&repeatNormal==8U&&shownGib==4U);
    printf("[SUBTYPE10-P3B-B4F-B5LB3-ORIGINAL] PASS repeatGib=%u repeatNormal=%u shownGib=%u originalDeathBranch=yes dropOnce=exact provider=INVALID\n",repeatGib,repeatNormal,shownGib);
    printf("[SUBTYPE10-P3B-B4F-B5LA-ORIGINAL] PASS cases=%u ready=%u trimmedReady=%u blocked=%u originalStage2=yes\n",cases,ready,hiddenReady,blocked);
}

int main(void) {
    for(int i=0;i<256;++i) {
        init(); decide((byte)i,0); ordinary();
        assert(game.combatMonsters==E(2));
        init(); corpse(3,64,0); decide((byte)i,0);
        if(i<84) raised(3); else ordinary();
    }
    /* Exact inclusive squared radius and excluded zero/over-radius. */
    const int offsets[][3]={{0,0,0},{128,0,1},{-128,0,1},
        {0,128,1},{128,1,0},{129,0,0},{64,64,1},{0,-128,1}};
    for(unsigned i=0;i<sizeof(offsets)/sizeof(offsets[0]);++i){
        init(); corpse(3,offsets[i][0],offsets[i][1]); decide(83,0);
        if(offsets[i][2]) raised(3); else ordinary();
    }
    /* Real occupancy lookup, all entity type bits + player sentinel. */
    for(int type=0;type<16;++type){
        init(); corpse(3,64,0);
        E(6)->def=&defs[6]; defs[6].eType=type;
        Game_linkEntity(&game,E(6),S(3)->x>>6,S(3)->y>>6);
        decide(83,0);
        if(16263&(1<<type)) ordinary(); else raised(3);
    }
    init();corpse(3,64,0);canvas.destX=S(3)->x;canvas.destY=S(3)->y;
    decide(83,0);ordinary();
    init();corpse(3,64,0);corpse(4,128,0);E(3)->info|=RESERVED;
    decide(83,0);raised(4);
    init();corpse(3,64,0);corpse(4,128,0);S(3)->info=0;
    decide(83,0);raised(4);
    /* Actual circular list order can differ from sprite and distance order. */
    init();corpse(3,64,0);corpse(4,128,0);
    Game_activate(&game,E(3));Game_activate(&game,E(4));
    Game_deactivate(&game,E(4));Game_deactivate(&game,E(3));
    assert(game.inactiveMonsters==E(5));
    assert(monsters[5].nextOnList==E(4));
    decide(83,0);raised(4);
    /* Second caster sees first caster's reservation. */
    init();corpse(3,64,0);corpse(4,128,0);Game_activate(&game,E(5));
    decide(83,0);raised(3);
    root.random.randTable[1]=83;thinkCompared(5,83);
    assert(monsters[5].target==E(4) && (E(4)->info&RESERVED));
    assert(root.random.nextRand==2 && game.combatMonsters==E(5));
    assert(monsters[5].nextAttacker==E(2));
    /* Continuation does not clear target/flags or consume RNG. */
    init();corpse(3,64,0);monsters[2].x+=64;monsters[2].target=E(3);
    E(2)->info|=SPECIAL|ALT;
    root.random.nextRand=127;Entity_aiThink(E(2));
    assert(root.random.nextRand==127 && refills==0);
    assert((E(2)->info&(SPECIAL|ALT))==(SPECIAL|ALT));
    assert(monsters[2].target==E(3) && continuationCalls==1);
    assert(S(2)->x==monsters[2].x);
    assert(monsters[2].frameTime==1&&moveCalls==0&&traceCalls==0);
    assert((S(2)->info&0x1e00)==0x600);
    assert(game.combatMonsters==NULL);
    /* Boundary 127 is skipped by the original byte RNG. */
    init();corpse(3,64,0);root.random.nextRand=127;
    root.random.randTable[127]=255;refillFirst=83;
    thinkCompared(2,83);raised(3);assert(refills==1);
    init();root.random.nextRand=126;root.random.randTable[126]=84;
    root.random.randTable[127]=255;refillFirst=0;
    Entity_aiThink(E(2));
    assert(refills==1 && root.random.nextRand==1 && game.combatMonsters==E(2));
    /* Actual ordinary 217 gate, with alternate frame state retained. */
    init();decide(84,216);ordinary();assert(moveCalls==0 && game.combatMonsters==E(2));
    init();decide(84,217);ordinary();assert(moveCalls==1 && game.combatMonsters==NULL);
    assert(game.interpolatingMonsters);
    init();moveResult=0;decide(84,217);ordinary();
    assert(moveCalls==1 && game.combatMonsters==E(2));
    init();E(2)->info|=ALT|SPECIAL;decide(84,0);
    assert((E(2)->info&(ALT|SPECIAL))==0 && root.random.nextRand==2);
    /* P2e: no immediate attack => no >=217 decision draw.
     * Actual aiThink and aiMoveToGoal; path and trace leaf results are
     * controlled fixtures, not a PAK geometry or native-publication proof. */
    for(int alt=0;alt<2;++alt){
        for(int success=0;success<2;++success){
            init();canvas.destX=224;canvas.destY=224;canvas.viewStepX=0;canvas.viewStepY=64;
            canvas.viewX=224;canvas.viewY=224;
            moveResult=success;E(2)->info|=alt?ALT:0;
            decide(84,217);
            assert(root.random.nextRand==1&&traceCalls==0&&moveCalls==1);
            assert(moveTargetX==224&&moveTargetY==288);
            assert((E(2)->info&ALT)==(alt?0:ALT));
            assert(game.combatMonsters==NULL&&game.interpolatingMonsters==success);
        }
    }
    /* Cardinal blocked target: close roll exists, but AI roll does not. */
    for(int close=37;close<=38;++close){
        init();canvas.destX=224;canvas.destY=160;canvas.viewX=224;
        E(6)->def=&defs[6];defs[6].eType=9;traceBlock=1;
        moveResult=0;decide(84,(byte)close);
        assert(traceCalls==1&&moveCalls==1&&root.random.nextRand==2);
        assert(moveTargetX==(close==37?224:288)&&moveTargetY==160);
        assert(game.combatMonsters==NULL&&!game.interpolatingMonsters);
    }
    /* Real continuation body for subtype10: one terminal frame, no
     * new path/attack/trace/RNG even when adjacent to player. */
    for(int alt=0;alt<2;++alt){
        init();canvas.destX=canvas.viewX=288;canvas.destY=canvas.viewY=160;
        monsters[2].x=224;monsters[2].frameTime=0;
        E(2)->info|=alt?ALT:0;root.random.nextRand=127;
        Entity_aiThink(E(2));
        assert(S(2)->x==224&&S(2)->y==160&&monsters[2].frameTime==1);
        assert(continuationCalls==1&&traceCalls==0&&moveCalls==0&&refills==0);
        assert(root.random.nextRand==127&&game.combatMonsters==NULL);
        assert((E(2)->info&ALT)==(alt?ALT:0));
        assert((S(2)->info&0x1e00)==0x600);
        assert(monsters[2].animFrameTime==canvas.time+4000+8*(byte)(uintptr_t)E(2));
    }
    puts("[SUBTYPE10-P2E-ORIGINAL] PASS diagonal=4 blocked=2 terminalContinuation=2 scope=actual-ai-bodies-controlled-leaves");
    /* Actual legacy terminal body versus the native leaf: every four-bit
     * input pose, both alternate flags, and an explicit original phase byte. */
    for(int alt=0;alt<2;++alt)for(unsigned pose=0;pose<16;++pose){
        init();canvas.destX=canvas.viewX=288;canvas.destY=canvas.viewY=160;
        monsters[2].x=224;monsters[2].frameTime=0;
        E(2)->info|=alt?ALT:0;root.random.nextRand=127;
        S(2)->info=UINT32_C(0x80000000)|(pose<<9)|77U;
        const uint32_t other=S(2)->info&~UINT32_C(0x1e00);
        const uint8_t phase=(byte)(uintptr_t)E(2);
        EspNativeSubtype10TerminalState native={0};
        assert(EspNativeSubtype10Terminal_arrive(&native,(uint8_t)pose,phase,(uint32_t)canvas.time));
        Entity_aiThink(E(2));
        assert(native.pose==((S(2)->info&0x1e00U)>>9));
        assert(native.dueMs==(uint32_t)monsters[2].animFrameTime);
        assert(native.frameTime==monsters[2].frameTime);
        assert((S(2)->info&~UINT32_C(0x1e00))==other);
        assert(root.random.nextRand==127&&refills==0&&traceCalls==0&&moveCalls==0);
        assert(continuationCalls==1&&game.combatMonsters==NULL);
        assert((E(2)->info&ALT)==(alt?ALT:0));
    }
    /* Native wrap-safe timer: strict boundary, one toggle after a long gap,
     * all explicit phase tokens. The original C uses strict <, not >=. */
    for(unsigned phase=0;phase<256;++phase){
        EspNativeSubtype10TerminalState native={0};
        const uint32_t start=UINT32_MAX-2000U;
        assert(EspNativeSubtype10Terminal_arrive(&native,0U,(uint8_t)phase,start));
        const uint32_t delay=4000U+8U*phase,due=start+delay;
        assert(native.pose==3U&&native.dueMs==due&&native.frameTime==1U);
        assert(EspNativeSubtype10Terminal_sample(&native,due-1U)&&native.pose==3U);
        assert(EspNativeSubtype10Terminal_sample(&native,due)&&native.pose==3U);
        assert(EspNativeSubtype10Terminal_sample(&native,due+1U)&&native.pose==0U);
        assert(native.dueMs==due+1U+delay&&native.frameTime==1U);
        const uint32_t late=native.dueMs+3U*delay;
        assert(EspNativeSubtype10Terminal_sample(&native,late)&&native.pose==3U);
        assert(native.dueMs==late+delay&&native.frameTime==1U);
    }
    puts("[SUBTYPE10-P2I-ORIGINAL] PASS terminal=32 timerPhases=256 wrap=exact source=original-continuation native=explicit-phase");
    /* Actual raise resolution body: stats, activation, relink, and failure. */
    init();corpse(3,64,0);decide(83,0);raised(3);
    combat.curTarget=E(3);combat.attackerWeaponId=18;
    monsters[3].nextAttacker=E(4);
    resolve_raise(&combat);
    assert(CombatEntity_getHealth(&monsters[3].ce)==18);
    assert(CombatEntity_getArmor(&monsters[3].ce)==9);
    assert(CombatEntity_getMaxHealth(&monsters[3].ce)==18);
    assert(CombatEntity_getMaxArmor(&monsters[3].ce)==9);
    assert((E(3)->info&(ACTIVE|ALIVE|LINKED|RESERVED))==(ACTIVE|ALIVE|LINKED));
    assert((S(3)->info&(SPECIAL|0x1e00))==0);
    assert(monsters[3].nextAttacker==NULL && game.inactiveMonsters==E(4));
    assert(monsters[2].nextOnList==E(3) && monsters[3].nextOnList==E(2));
    assert(Game_findMapEntityXY(&game,S(3)->x,S(3)->y)==E(3));
    assert(strcmp(hud.text,"fixture is revived!")==0 && facingCalls==1);
    assert(root.random.nextRand==1);
    Game_unlinkEntity(&game,E(3));Game_deactivate(&game,E(3));
    assert(monsters[5].nextOnList==E(3) && monsters[3].nextOnList==E(4));
    init();corpse(3,64,0);decide(83,0);raised(3);
    combat.curTarget=E(3);combat.attackerWeaponId=18;
    E(6)->def=&defs[6];defs[6].eType=1;
    Game_linkEntity(&game,E(6),S(3)->x>>6,S(3)->y>>6);
    resolve_raise(&combat);
    assert(strcmp(hud.text,"Raise failed!")==0);
    assert((E(3)->info&(ACTIVE|ALIVE|LINKED))==0);
    assert((E(3)->info&RESERVED)!=0 && (S(3)->info&SPECIAL)!=0);
    assert(CombatEntity_getHealth(&monsters[3].ce)==0);
    assert(root.random.nextRand==1 && facingCalls==0);
    raiseStageFixtures();
    corpseInvalidFixtures();
    inactiveOrderFixtures();
    trimFixtures();
    occupancyFixtures();
    assert(corpseComparisons>=190);
    printf("[SUBTYPE10-P3A-ORIGINAL] PASS differential=%u invalid=5 empty=1 scope=original-ring-and-occupancy-adapter nativeOwner=deferred\n",corpseComparisons);
    puts("SUBTYPE10 ORIGINAL PASS: 512 gate fixtures, radius, mask, list order, reservation, continuation, refill, ordinary AI, raise resolution");
    return 0;
}
