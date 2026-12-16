/* A2-P0: compile the actual post-drop special-death tail from Entity_died.
 * World leaves are fixtures: this establishes legacy contract, not native parity. */
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_subtype7_lifecycle.h"
_Static_assert(sizeof(EspNativeSubtype7PairState)==8U,"pair candidate size");

typedef struct { int eSubType; } Def;
typedef struct { int x,y; } Monster;
typedef struct Entity Entity_t;
typedef struct { uint32_t info; int x,y; Entity_t *ent; } Sprite_t;
typedef struct { int time; } GameSprite_t;
typedef struct { Sprite_t mapSprites[3]; } Render;
typedef struct { int destX,destY; } Canvas;
typedef struct { int god; } Player;
typedef struct { int dummy; } Game_t;
typedef struct { Render *render; } Doom;
struct Entity { Def *def; uint32_t info; Doom *doomRpg; Monster *monster; };

static const int dx[5]={0,-64,64,0,0}, dy[5]={0,0,0,-64,64};
static Game_t g;
static Render render;
static Canvas canvas;
static Player pl;
static Doom doom={&render};
static Def def;
static Monster monsters[3];
static Entity_t entities[3], blocker;
static GameSprite_t anim[3];
static int ax[3],ay[3],eventX,eventY,eventMask;
static unsigned occupied,queries,queryOrder[5],links,relinks,animations,events;
static unsigned linkOrder[2], calls[8], ncalls;
static int lx[2],ly[2];
static void record(unsigned v) { assert(ncalls<8); calls[ncalls++]=v; }
static Entity_t *Game_findMapEntityXYFlag(Game_t *game,int x,int y,int mask) {
    assert(game==&g && mask==0xFF87);
    for(unsigned i=0;i<5;i++) if(x==672+dx[i] && y==672+dy[i]) {
        assert(queries<5); queryOrder[queries++]=i;
        return (((x >> 6)==(canvas.destX >> 6) && (y >> 6)==(canvas.destY >> 6)) ||
                (occupied&(1U<<i))) ? &blocker : NULL;
    }
    assert(0); return NULL;
}
static void Render_relinkSprite(Render *r, Sprite_t *s) {
    assert(r==&render && relinks<2);
    assert(s==&render.mapSprites[1] || s==&render.mapSprites[2]);
    ++relinks; record(1);
}
static void Game_linkEntity(Game_t *game,Entity_t *e,int x,int y) {
    assert(game==&g && links<2);
    assert(e==&entities[1] || e==&entities[2]);
    assert(relinks==links+1);
    linkOrder[links]=(unsigned)(e-entities);
    lx[links]=x; ly[links]=y; ++links; record(2);
}
static void Game_executeTile(Game_t *game,int x,int y,int mask) {
    assert(game==&g && events==0); ++events;
    eventX=x; eventY=y; eventMask=mask; record(3);
}
static GameSprite_t *Game_gsprite_allocAnim(Game_t *game,int type,int x,int y) {
    assert(game==&g && type==1 && animations<3);
    ax[animations]=x; ay[animations]=y; anim[animations].time=1000;
    record(4); return &anim[animations++];
}
static void runLegacy(void) {
    Entity_t *entity=&entities[0];
    Sprite_t *sprite=&render.mapSprites[0],*sprTmp;
    Game_t *game=&g;
    Canvas *doomCanvas=&canvas;
    Player *player=&pl;
    GameSprite_t *gSprite;
    switch(1) {
        case 1:
__LEGACY_TAIL__
            break;
        default: assert(0);
    }
}
static void init(int subtype,int gib,unsigned blocked,int playerTile,int already) {
    memset(&render,0,sizeof render); memset(entities,0,sizeof entities);
    memset(monsters,0,sizeof monsters); memset(&pl,0,sizeof pl);
    memset(anim,0,sizeof anim);
    occupied=blocked; queries=links=relinks=animations=events=ncalls=0;
    eventX=eventY=eventMask=0;
    def.eSubType=subtype;
    for(unsigned i=0;i<3;i++) {
        entities[i].def=&def; entities[i].doomRpg=&doom;
        entities[i].monster=&monsters[i]; entities[i].info=i+1;
        render.mapSprites[i].ent=&entities[i];
        render.mapSprites[i].x=render.mapSprites[i].y=32;
        monsters[i].x=monsters[i].y=32;
        render.mapSprites[i].info=0x10000U;
    }
    entities[0].info|=(gib?0x20000U:0U)|(already?0x10000000U:0U);
    render.mapSprites[0].x=render.mapSprites[0].y=672;
    render.mapSprites[0].info=0x800U|(gib?0x10000U:0x1000000U)|0x20U;
    canvas.destX=playerTile<0?32:672+dx[playerTile];
    canvas.destY=playerTile<0?32:672+dy[playerTile];
}
static void child(unsigned id,int dest,unsigned *link) {
    Sprite_t *s=&render.mapSprites[id];
    if(dest<0) {
        assert((entities[id].info&0x20000U)!=0);
        assert((s->info&0x10000U)!=0);
        assert(s->x==32 && s->y==32);
    } else {
        assert((entities[id].info&0x20000U)==0);
        assert((s->info&0x10000U)==0);
        assert(s->x==672+dx[dest] && s->y==672+dy[dest]);
        assert(monsters[id].x==s->x && monsters[id].y==s->y);
        assert(*link<links && linkOrder[*link]==id);
        assert(lx[*link]==s->x/64 && ly[*link]==s->y/64);
        ++*link;
    }
}
static unsigned nativeQueries;
static uint16_t expectedTile(int i) {
    return i<0 ? ESP_NATIVE_SUBTYPE7_NO_TILE :
        (uint16_t)((672+dy[i])/64*32+(672+dx[i])/64);
}
static uint16_t playerDest(void) {
    return (uint16_t)(canvas.destY/64*32+canvas.destX/64);
}
static void skipSentinel(void) {
    while(nativeQueries<queries &&
          expectedTile((int)queryOrder[nativeQueries])==playerDest())
        ++nativeQueries;
}
static int nativeOccupied(void *ctx,uint16_t tile,uint16_t mask) {
    (void)ctx;
    assert(mask==0xff87U);
    skipSentinel();
    assert(nativeQueries<queries);
    unsigned i=queryOrder[nativeQueries++];
    assert(tile==expectedTile((int)i));
    return (occupied&(1U<<i))!=0;
}
static void compareNative(int first,int second,int already) {
    EspNativeSubtype7SpawnPlan p;
    nativeQueries=0;
    assert(EspNativeSubtype7Spawn_prepare(330,playerDest(),(uint8_t)already,
                                          nativeOccupied,NULL,&p));
    assert(p.firstTile==expectedTile(first));
    assert(p.secondTile==expectedTile(second));
    assert(p.consumeFirstDeath==(unsigned)!already);
    skipSentinel();
    assert(nativeQueries==queries);
    /* Compare the first-death lifecycle candidate for every legacy placement,
     * for all three authored parent/child definition pairs. */
    for (unsigned k=38U;k<=40U;++k) {
        const EspNativeSubtype7AuthoredSprite parent={k|(occupied&1U?0x10000U:0U),59,672,672,1,7};
        const EspNativeSubtype7AuthoredSprite a={(k-9U)|0x10000U,60,672,672,1,4};
        const EspNativeSubtype7AuthoredSprite b={(k-9U)|0x10000U,61,672,672,1,4};
        EspNativeSubtype7PairState s;
        EspNativeSubtype7FirstDeath tx;
        assert(EspNativeSubtype7Pair_init(123,&parent,&a,&b,&s));
        if (already) s.flags=(uint8_t)(1U|((occupied&3U)<<1));
        const EspNativeSubtype7PairState before=s;
        nativeQueries=0;
        assert(EspNativeSubtype7Pair_prepareFirstDeath(&s,123,330,playerDest(),
                                                      nativeOccupied,NULL,&tx));
        assert(memcmp(&s,&before,sizeof s)==0);
        assert(tx.next.arenaFNV==s.arenaFNV && tx.next.parentSprite==59 &&
               tx.next.parentDef==k);
        assert(tx.next.flags==(already?s.flags:(1U|(first<0?2U:0U)|(second<0?4U:0U))));
        assert(tx.placement.firstTile==p.firstTile && tx.placement.secondTile==p.secondTile &&
               tx.placement.consumeFirstDeath==p.consumeFirstDeath);
        skipSentinel();
        assert(nativeQueries==queries);
        /* Simulate a later parent death after resurrection at another tile. */
        const EspNativeSubtype7PairState consumed=tx.next;
        nativeQueries=0;
        assert(EspNativeSubtype7Pair_prepareFirstDeath(&consumed,123,500,0,
                                                      nativeOccupied,NULL,&tx));
        assert(memcmp(&consumed,&tx.next,sizeof consumed)==0);
        assert(tx.placement.firstTile==ESP_NATIVE_SUBTYPE7_NO_TILE &&
               tx.placement.secondTile==ESP_NATIVE_SUBTYPE7_NO_TILE &&
               !tx.placement.consumeFirstDeath && nativeQueries==0);
    }
}
static int unavailable(void *ctx,uint16_t tile,uint16_t mask) {
    (void)ctx; (void)tile; (void)mask; return -1;
}
static int emptyWorld(void *ctx,uint16_t tile,uint16_t mask) {
    (void)ctx; (void)tile; (void)mask; return 0;
}
static void invalidNative(void) {
    EspNativeSubtype7SpawnPlan p={17,23,1};
    assert(!EspNativeSubtype7Spawn_prepare(330,0,0,unavailable,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(0,100,0,emptyWorld,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(1024,0,0,emptyWorld,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(330,1024,0,emptyWorld,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(330,0,2,emptyWorld,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(330,0,0,NULL,NULL,&p));
    assert(!EspNativeSubtype7Spawn_prepare(330,0,0,emptyWorld,NULL,NULL));
    assert(p.firstTile==17 && p.secondTile==23 && p.consumeFirstDeath==1);
}
static void invalidLifecycle(void) {
    EspNativeSubtype7AuthoredSprite p={38,59,672,672,1,7},
        a={29|0x10000U,60,672,672,1,4},b={29|0x10000U,61,672,672,1,4};
    EspNativeSubtype7PairState s={44,1,40,7}, old=s;
    assert(!EspNativeSubtype7Pair_init(0,&p,&a,&b,&s));
    b.index=62;
    assert(!EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    b.index=61; b.info=29;
    assert(!EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    b.info=29|0x10000U; b.x++;
    assert(!EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    b.x--; b.subtype=7;
    assert(!EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    b.subtype=4; p.info=39;
    assert(!EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    p.info=38;
    assert(memcmp(&s,&old,sizeof s)==0);
    assert(EspNativeSubtype7Pair_init(123,&p,&a,&b,&s));
    EspNativeSubtype7FirstDeath tx, before;
    memset(&tx,0xa5,sizeof tx); memcpy(&before,&tx,sizeof tx);
    assert(!EspNativeSubtype7Pair_prepareFirstDeath(&s,124,330,0,emptyWorld,NULL,&tx));
    assert(!EspNativeSubtype7Pair_prepareFirstDeath(&s,123,330,0,unavailable,NULL,&tx));
    assert(!EspNativeSubtype7Pair_prepareFirstDeath(&s,123,0,100,emptyWorld,NULL,&tx));
    for (unsigned f=0;f<256U;++f) {
        s.flags=(uint8_t)f;
        const int valid=(f==0U || (f<=7U && (f&1U)));
        assert(EspNativeSubtype7Pair_valid(&s,123)==valid);
        if (!valid)
            assert(!EspNativeSubtype7Pair_prepareFirstDeath(&s,123,330,0,emptyWorld,NULL,&tx));
    }
    assert(memcmp(&tx,&before,sizeof tx)==0);
}
static void spawnCase(int gib,unsigned blocked,int playerTile,int already) {
    init(7,gib,blocked,playerTile,already); runLegacy();
    assert((entities[0].info&0x10000000U)!=0);
    assert(events==0 && animations==0 && pl.god==0);
    if(already) {
        assert(queries==0 && links==0 && relinks==0 && ncalls==0);
        assert(entities[1].info==2 && entities[2].info==3);
        assert(render.mapSprites[1].info==0x10000U && render.mapSprites[2].info==0x10000U);
        compareNative(-1,-1,already);
        return;
    }
    int first=((blocked&1U)||playerTile==0)?-1:0, second=-1;
    unsigned n=1, link=0;
    assert(queryOrder[0]==0);
    for(int i=1;i<5;i++) {
        assert(n<queries && queryOrder[n++]==(unsigned)i);
        if(!(blocked&(1U<<i)) && playerTile!=i) { second=i; break; }
    }
    assert(n==queries);
    child(1,first,&link); child(2,second,&link);
    assert(link==links && links==relinks && ncalls==2*links);
    for(unsigned i=0;i<ncalls;i++) assert(calls[i]==(i%2?2U:1U));
    compareNative(first,second,already);
}
static void otherCase(int subtype,int gib) {
    init(subtype,gib,0,-1,0); runLegacy();
    int hidden=gib||subtype==8||subtype==12||subtype==13;
    assert(render.mapSprites[0].info==(0x820U|(hidden?0x10000U:0x1000000U)));
    assert(entities[0].info==(1U|(hidden?0x20000U:0U)));
    assert(queries==0 && links==0 && relinks==0);
    assert(events==(unsigned)(subtype==12||subtype==13));
    if(events) {
        assert(eventX==(subtype==12?0x480:1984));
        assert(eventY==(subtype==12?0x4c0:0));
        assert(eventMask==0x100 && calls[0]==3);
    }
    assert(pl.god==(subtype==12&&!gib));
    unsigned count=subtype==8?1U:(subtype==12&&!gib?3U:0U);
    assert(animations==count && ncalls==events+count);
    for(unsigned i=0;i<count;i++) {
        assert(calls[events+i]==4 && ay[i]==672);
        assert(ax[i]==672+(count==3?(i==0?16:i==1?-16:0):0));
        assert(anim[i].time==1000+(count==3?(i==0?33:i==1?66:0):0));
    }
}
int main(void) {
    unsigned spawn=0,other=0;
    for(int gib=0;gib<2;gib++) {
        for(unsigned mask=0;mask<32;mask++) for(int player=-1;player<5;player++)
            for(int already=0;already<2;already++) {
                spawnCase(gib,mask,player,already); ++spawn;
            }
        for(int subtype=0;subtype<14;subtype++) if(subtype!=7) {
            otherCase(subtype,gib); ++other;
        }
    }
    assert(spawn==768 && other==26);
    invalidNative();
    invalidLifecycle();
    printf("[SUBTYPE7-LIFECYCLE] PASS 2304 paired candidates + repeat deaths; identity, 256 flag values, stale arena and failure atomicity\n");
    printf("GAMEAI14 A2-P0 PASS legacy special death: %u spawn + %u other cases; native placement paired; publication unproven\n",spawn,other);
    return 0;
}
