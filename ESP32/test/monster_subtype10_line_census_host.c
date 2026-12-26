/* Actual new native C implementation against extracted legacy loading
 * fragments. Controlled owners, not a real PAK or live chain witness. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_subtype10_line_census.h"
#include "esp_map_runtime.h"
#include "esp_map_line_state.h"
#include "esp_entity_def_type_catalog.h"
#define N 32U
static EspMapRuntimeView runtime;
static EspMapLineStateView state;
static EspMapLine lines[N];
static uint8_t openBits[N/8U], types[817], hasDef[817];
static int loaded=1,catalogReady=1,stateReady=1,failAt=-1;
static unsigned reads;
int EspMapRuntime_isLoaded(void){return loaded;}
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
const EspMapLineStateView* EspMapLineState_viewBase(void){return stateReady?&state:NULL;}
int EspMapRuntime_getLineBase(uint32_t i,EspMapLine* out){
    ++reads;
    if(i>=runtime.lineCount||i>=N||(int)i==failAt)return 0;
    *out=lines[i];return 1;
}
int EspEntityDefTypeCatalog_isReady(void){return catalogReady;}
int EspEntityDefTypeCatalog_getType(uint16_t i,uint8_t* out){
    if(i>=817U||!hasDef[i])return 0;
    *out=types[i];return 1;
}
typedef struct {int x,y;} Vert;
typedef struct {Vert vert1,vert2;int flags,texture;} Line_t;
typedef struct {int eType;} EntityDef_t;
static EntityDef_t defs[817],wallDef={9};
static EntityDef_t* EntityDef_lookup(void* ignored,int tile){
    (void)ignored;
    if(tile<0||tile>=817||!hasDef[tile])return NULL;
    defs[tile].eType=types[tile];return &defs[tile];
}
typedef struct {EntityDef_t* def;int info;} Entity_t;
typedef struct {void* entityDef;} Root;
typedef struct {Root* doomRpg;Entity_t entities[2];} Game;
#include "legacy_line.inc"

static void init(unsigned n){
    memset(lines,0,sizeof lines);memset(openBits,0,sizeof openBits);
    memset(types,0,sizeof types);memset(hasDef,0,sizeof hasDef);
    memset(&runtime,0,sizeof runtime);memset(&state,0,sizeof state);
    runtime.arena=(const uint8_t*)lines;runtime.lineCount=n;
    state.openBits=openBits;state.lineCount=n;state.bitsetBytes=(n+7U)>>3U;
    loaded=catalogReady=stateReady=1;failAt=-1;reads=0;
}
static void check(uint16_t tile){
    EspNativeSubtype10LineCensus expect={0},actual={0};
    expect.initialHead=UINT16_MAX;
    for(unsigned i=0;i<runtime.lineCount;++i){
        uint16_t link;uint8_t type;
        if(!original_line(&lines[i],&link,&type)||link!=tile)continue;
        expect.initialTypes|=UINT32_C(1)<<type;++expect.initialCount;
        expect.initialHead=(uint16_t)i;
        if(lines[i].flags&64U)++expect.sourceOpenCount;
        if(!(openBits[i>>3U]&(1U<<(i&7U)))){
            expect.closedSourceTypes|=UINT32_C(1)<<type;++expect.closedCount;
        }
    }
    const unsigned before=reads;
    assert(EspNativeSubtype10LineCensus_read(tile,&actual));
    assert(reads-before==runtime.lineCount);
    assert(!memcmp(&actual,&expect,sizeof actual));
}
int main(void){
    unsigned geometry=0,tiles=0;
    /* All combinations of nudge flags, with reversed and odd midpoint
     * geometries on both sides of tile boundaries, and source OPEN. */
    const uint32_t flags[]={8,16,256,512,2048,8192,4096,16384,64};
    for(unsigned bits=0;bits<512U;++bits)for(unsigned variant=0;variant<8U;++variant){
        init(1);hasDef[305]=1;types[305]=(uint8_t)(bits%17U);
        uint32_t f=0;for(unsigned b=0;b<9U;++b)if(bits&(1U<<b))f|=flags[b];
        const uint16_t x=(uint16_t)(64U+(variant&1U)),y=(uint16_t)(128U+(variant&2U));
        lines[0]=(EspMapLine){x,y,(uint16_t)(x+((variant&4U)?-3:3)),
            (uint16_t)(y+((variant&4U)?3:-3)),0,f};
        openBits[0]=(uint8_t)(variant&1U);
        uint16_t tile;uint8_t type;
        assert(original_line(&lines[0],&tile,&type));
        check(tile);check((uint16_t)((tile+1U)%1024U));++geometry;
    }
    init(N);
    for(unsigned i=0;i<N;++i){
        const unsigned tex=i;
        lines[i]=(EspMapLine){(uint16_t)(96+64*(i%4U)),96,
            (uint16_t)(96+64*(i%4U)),96,(uint16_t)tex,0};
        if(i%3U==0){hasDef[305U+tex]=1;types[305U+tex]=(uint8_t)(i%17U);}
        else if(i%3U==1)lines[i].flags|=8U; /* fallback type9 */
        if(i%5U==0)lines[i].flags|=64U;
        if(i%2U==0)openBits[i>>3U]|=(uint8_t)(1U<<(i&7U));
    }
    for(unsigned tile=0;tile<1024U;++tile){check((uint16_t)tile);++tiles;}
    EspNativeSubtype10LineCensus out,before;
    memset(&out,0x55,sizeof out);before=out;
#define BAD(expr) do{assert(!(expr));assert(!memcmp(&out,&before,sizeof out));}while(0)
    BAD(EspNativeSubtype10LineCensus_read(1024,&out));
    BAD(EspNativeSubtype10LineCensus_read(33,NULL));
    loaded=0;BAD(EspNativeSubtype10LineCensus_read(33,&out));loaded=1;
    catalogReady=0;BAD(EspNativeSubtype10LineCensus_read(33,&out));catalogReady=1;
    stateReady=0;BAD(EspNativeSubtype10LineCensus_read(33,&out));stateReady=1;
    state.lineCount--;BAD(EspNativeSubtype10LineCensus_read(33,&out));state.lineCount++;
    state.bitsetBytes--;BAD(EspNativeSubtype10LineCensus_read(33,&out));state.bitsetBytes++;
    failAt=31;BAD(EspNativeSubtype10LineCensus_read(33,&out));failAt=-1;
    types[305]=32;BAD(EspNativeSubtype10LineCensus_read(33,&out));types[305]=0;
    lines[0].x1=lines[0].x2=2048;BAD(EspNativeSubtype10LineCensus_read(33,&out));
    printf("[SUBTYPE10-P3B-B4B-LINES] PASS geometry=%u tiles=%u invalid=10 scope=initial-lines+canonical-open-diagnostic\n",geometry,tiles);
    return 0;
}
