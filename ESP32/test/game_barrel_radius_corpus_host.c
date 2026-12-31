/* Actual ActionEngine selector, definition lookup, cell and chain preflight.
 * Metadata comes from pinned original PAK; only world storage leaves are mocks. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_line_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_barrel_radius.h"
#include "esp_native_gameplay_explosion.h"
#include "esp_player_view_state.h"
__DEFINES__
typedef struct ActionTarget_s {
    uint16_t spriteIndex,tileIndex,lineIndex;
    uint8_t type,subtype,distance,isLine;
} ActionTarget;
typedef struct {uint16_t key; uint8_t type,sub; int32_t parm;} Def;
static const Def defs[]={__DEFS__};
static EspMapRuntimeView runtime;
static EspMapSpriteTopologyView topology;
static EspMapSprite sprites[183];
static EspMapLine line;
static uint8_t types[183],subs[183],lineOpen;
static uint16_t links[183],orders[183];
static int metadataFault,baseFault,parmOverride;
static EspNativeGameplayMonsterRecord monster;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void){return &topology;}
int EspMapRuntime_getMapSpriteBase(uint32_t i,EspMapSprite* out){
    if(i>=topology.spriteCount||baseFault)return 0;
    *out=sprites[i];return 1;
}
int EspMapRuntime_getLine(uint32_t i,EspMapLine* out){
    if(i>=runtime.lineCount)return 0;
    *out=line;return 1;
}
int EspMapLineState_getOpen(uint32_t i,uint8_t* out){
    if(i>=runtime.lineCount)return 0;
    *out=lineOpen;return 1;
}
int EspEntityDefTypeCatalog_getTypeAndSubtype(uint16_t key,uint8_t* t,uint8_t* sub){
    for(unsigned i=0;i<sizeof(defs)/sizeof(defs[0]);++i)if(defs[i].key==key){
        *t=defs[i].type;*sub=defs[i].sub;return 1;
    }
    return 0;
}
int EspEntityDefTypeCatalog_getMetadata(uint16_t key,uint8_t* t,uint8_t* sub,int32_t* parm){
    if(metadataFault==1)return 0;
    for(unsigned i=0;i<sizeof(defs)/sizeof(defs[0]);++i)if(defs[i].key==key){
        *t=defs[i].type;*sub=defs[i].sub;*parm=defs[i].parm;
        if(metadataFault==2)++*sub;
        if(metadataFault==3)*t=12;
        if(parmOverride)*parm=parmOverride;
        return 1;
    }
    return 0;
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t i){
    (void)i;return &monster;
}
static int actionGetEntity(uint32_t i,uint8_t* t,uint8_t* sub,uint16_t* link,uint16_t* order){
    if(i>=topology.spriteCount)return 0;
    *t=types[i];*sub=subs[i];*link=links[i];*order=orders[i];return 1;
}
static int removed(uint32_t i){(void)i;return 0;}
__ACTUAL__
static void reset(void){
    memset(&runtime,0,sizeof runtime);memset(&topology,0,sizeof topology);
    memset(sprites,0,sizeof sprites);memset(types,255,sizeof types);
    memset(subs,0,sizeof subs);memset(links,0,sizeof links);memset(orders,0,sizeof orders);
    memset(&line,0,sizeof line);topology.spriteCount=183;
    metadataFault=baseFault=parmOverride=lineOpen=0;
}
static void sprite(uint16_t i,uint16_t key,uint8_t t,uint8_t sub,uint16_t tile,uint16_t order){
    sprites[i].info=key>=305U?((uint32_t)(key-305U)|0x40000U):key;
    sprites[i].x=(uint16_t)((tile%32U)*64U+32U);
    sprites[i].y=(uint16_t)((tile/32U)*64U+32U);
    types[i]=t;subs[i]=sub;links[i]=tile|ESP_MAP_SPRITE_TOPOLOGY_LINKED;orders[i]=order;
}
static int cell(uint16_t tile,EspPlayerViewState* v,ActionTarget* t,int* b,int* p){
    return barrelRadiusCellSupportedExcept(tile,v,UINT16_MAX,t,b,p);
}
int main(void){
    EspPlayerViewState view={0};ActionTarget target;int b,p;
    unsigned dec=0,lines=0;
    for(unsigned i=0;i<sizeof(defs)/sizeof(defs[0]);++i){
        Def d=defs[i];if(d.type!=7)continue;++dec;
        reset();sprite(1,130,12,1,780,1);sprite(2,d.key,7,d.sub,780,2);
        assert(cell(780,&view,&target,&b,&p)&&target.spriteIndex==2&&!b&&!p);
        for(int fault=1;fault<=3;++fault){metadataFault=fault;assert(!cell(780,&view,&target,&b,&p)&&target.spriteIndex==2&&!b&&!p);}
        metadataFault=0;parmOverride=-1;assert(!cell(780,&view,&target,&b,&p));
        parmOverride=1;assert(!cell(780,&view,&target,&b,&p));parmOverride=0;
        baseFault=1;assert(!cell(780,&view,&target,&b,&p));baseFault=0;
        links[2]=0;assert(cell(780,&view,&target,&b,&p)&&target.spriteIndex==1&&b&&!p);
        if(d.key>=305U){
            ++lines;runtime.lineCount=1;line.texture=d.key-305U;
            line.x1=line.x2=800;line.y1=line.y2=1568;
            assert(cell(780,&view,&target,&b,&p)&&target.isLine&&target.lineIndex==0&&!b&&!p);
            parmOverride=1;assert(!cell(780,&view,&target,&b,&p)&&target.isLine);parmOverride=0;
            for(int fault=1;fault<=3;++fault){metadataFault=fault;assert(!cell(780,&view,&target,&b,&p)&&target.isLine);}
            metadataFault=0;lineOpen=1;assert(cell(780,&view,&target,&b,&p)&&!target.isLine&&b);
        }
    }
    assert(dec==8&&lines==4);
    reset();sprite(156,135,7,0,780,156);sprite(166,130,12,1,813,166);
    sprite(182,130,12,1,846,182);
    uint16_t chain[ACTION_BARREL_CHAIN_MAX];uint8_t count,monsters,players;
    assert(barrelChainPreflight(166,1,&view,chain,&count,&monsters,&players,&target));
    assert(count==2&&chain[0]==166&&chain[1]==182&&!monsters&&!players);
    parmOverride=1;assert(!barrelChainPreflight(166,1,&view,chain,&count,&monsters,&players,&target)&&target.spriteIndex==156&&target.tileIndex==780);
    parmOverride=0;view.destX=800;view.destY=1568;
    assert(cell(780,&view,&target,&b,&p)&&p&&!b&&target.type==0xfe);
    /* Exercise the actual radius selector and its shared capability under
     * both firmware policies: all currently owned death families, not a
     * subtype-specific selector exception. */
    view.destX=view.destY=0;
    for(uint8_t subtype=0U;subtype<14U;++subtype){
        reset();sprite(1,1,1,subtype,780,1);
        monster.alive=1U;monster.subtype=subtype;
        const int expected=(subtype!=8U&&subtype!=12U&&subtype!=13U&&
            (subtype!=7U||ESP_NATIVE_GAMEPLAY_FAMILY_COMBAT));
        assert(cell(780,&view,&target,&b,&p)==expected);
        assert(target.spriteIndex==1&&!b&&!p);
        assert((EspNativeGameplayMonsterCombat_radiusHandler(subtype)!=ESP_NATIVE_RADIUS_DEATH_UNOWNED)==expected);
        monster.alive=0U;
        assert(cell(780,&view,&target,&b,&p)&&target.spriteIndex==UINT16_MAX);
    }
    puts("[BARREL-C] PASS all 14 capability entries, 8 original definitions, line/sprite first target, invalid metadata/nonzero parm, player priority, two-barrel preflight");
    return 0;
}
