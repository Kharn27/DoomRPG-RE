#!/usr/bin/env python3
"""Compile the complete real facing trace with controlled semantic leaves."""
from pathlib import Path
import tempfile
import subprocess

root = Path(__file__).resolve().parents[1]
src = (root / "src/esp_native_gameplay_facing_label.c").read_text()
fixture = r'''
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_player_view_state.h"
#include "esp_native_gameplay_facing_label.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_crate_state.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_native_gameplay_projection_overlay.h"
#include "esp_native_gameplay_monster_movement_publish.h"

static EspMapRuntimeView runtime = {.arenaFNV1a=123, .mapSpriteCount=3, .lineCount=1};
static EspMapSpriteTopologyView topology = {.spriteCount=3, .enemyCount=2};
static EspPlayerViewState pose = {.viewX=96, .destX=96, .viewY=96, .destY=96,
                                  .active=1, .targetMapId=1};
static EspMapSprite sprites[3] = {{160,96,100}, {160,96,101}, {224,96,200}};
static EspNativeGameplayMonsterRecord monsters[2] = {
    {.spriteIndex=0, .alive=1, .subtype=10}, {.spriteIndex=1, .alive=1, .subtype=10}};
static EspNativeGameplayMonsterPositionRecord positions[2] = {
    {.spriteIndex=0, .worldX=160, .worldY=96, .tileIndex=34},
    {.spriteIndex=1, .worldX=160, .worldY=96, .tileIndex=34}};
static EspNativeGameplayMonsterPositionView positionView = {
    .records=positions, .count=2, .sourceArenaFNV1a=123, .active=1};
static uint16_t tiles[3]={34,34,35}, orders[3]={1,2,3};
static int linked[3]={1,1,1}, projected[2]={0,0};
static int crateReady=1, actionReady=1, resourceReady=1, positionsReady=1;
static int lineOpen=1, legacyReads, semanticReads, nameReady=1;
static int wallTile=-1, failEntity=-1;

const EspMapRuntimeView* EspMapRuntime_view(void) { return &runtime; }
const EspMapSpriteTopologyView* EspMapSpriteTopology_view(void) { return &topology; }
const EspPlayerViewState* EspPlayerView_view(void) { return &pose; }
int EspMapRuntime_isLoaded(void) { return 1; }
int EspMapSpriteTopology_isReady(void) { return 1; }
int EspMapState_isReady(void) { return 1; }
int EspMapLineState_isReady(void) { return 1; }
int EspEntityDefTypeCatalog_isReady(void) { return 1; }
int EspNativeGameplayCrateState_isResidentForCurrentMap(void) { return crateReady; }
int EspNativeGameplayActionEngine_isResidentForCurrentMap(void) { return actionReady; }
int EspNativeGameplayPlayerResources_isResidentForCurrentMap(void) { return resourceReady; }
int EspNativeGameplayMonsterPosition_borrow(uint32_t arena,
    const EspNativeGameplayMonsterPositionView** out) {
    if (!positionsReady || arena!=123) return 0;
    *out=topology.enemyCount ? &positionView : NULL; return 1;
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t i) {
    return i<2 ? &monsters[i] : NULL;
}
int EspNativeGameplayMonsterMovementPublish_isProjected(uint16_t i) {
    return i<2 && projected[i];
}
int EspMapLineState_getOpen(uint32_t i, uint8_t* out) {
    assert(i==0); *out=(uint8_t)lineOpen; return 1;
}
int EspMapRuntime_getLineBase(uint32_t i, EspMapLine* out) {
    assert(i==0); ++semanticReads;
    *out=(EspMapLine){.x1=160,.y1=80,.x2=160,.y2=112,.texture=1,.flags=8};
    return 1;
}
int EspMapRuntime_getLine(uint32_t i, EspMapLine* out) {
    ++legacyReads; return EspMapRuntime_getLineBase(i,out);
}
int EspMapState_getTileFlags(uint32_t i,uint8_t* out) {
    *out=(int)i==wallTile ? ESP_MAP_TILE_WALL : 0; return 1;
}
int EspEntityDefTypeCatalog_getTypeAndSubtype(uint16_t i,uint8_t* t,uint8_t* sub) {
    if (i==100 || i==101) {*t=1; *sub=10; return 1;}
    if (i==200) {*t=3; *sub=0; return 1;}
    return 0;
}
int EspEntityDefTypeCatalog_findTileIndex(uint8_t t,uint8_t sub,uint16_t* out) {
    (void)t; (void)sub; (void)out; return 0;
}
int EspEntityDefTypeCatalog_readName(uint16_t i,char* out,uint32_t cap) {
    const char* name=i==100?"Infernis":i==101?"Archvile":"Item";
    if (!nameReady) return 0;
    assert(strlen(name)<cap); strcpy(out,name); return 1;
}
int EspNativeGameplayCrateState_effectiveDefTile(uint32_t i,uint16_t* out) {
    (void)i; (void)out; return 0;
}
int EspNativeGameplayCrateState_applyMapSprite(uint32_t i,EspMapSprite* out) {
    (void)i; (void)out; return 1;
}
int EspNativeGameplayProjectionOverlay_getEntity(uint32_t i,uint8_t* t,uint8_t* sub,
                                                uint16_t* ls,uint16_t* lo) {
    assert(i<3); ++semanticReads;
    if ((int)i==failEntity) return 0;
    *t=i<2?1:3; *sub=i<2?10:0;
    *ls=tiles[i] | (linked[i] ? ESP_MAP_SPRITE_TOPOLOGY_LINKED |
        ESP_MAP_SPRITE_TOPOLOGY_ALIVE : 0);
    *lo=orders[i]; return 1;
}
int EspMapSpriteTopology_getEntity(uint32_t i,uint8_t* t,uint8_t* sub,
                                  uint16_t* ls,uint16_t* lo) {
    ++legacyReads;
    if (!EspNativeGameplayProjectionOverlay_getEntity(i,t,sub,ls,lo)) return 0;
    if (i<2 && !monsters[i].alive) {
        *ls &= (uint16_t)~(ESP_MAP_SPRITE_TOPOLOGY_LINKED|ESP_MAP_SPRITE_TOPOLOGY_ALIVE);
        *lo=0;
    }
    return 1;
}
int EspMapRuntime_getMapSpriteBase(uint32_t i,EspMapSprite* out) {
    assert(i<3); ++semanticReads; *out=sprites[i]; return 1;
}
int EspMapRuntime_getMapSprite(uint32_t i,EspMapSprite* out) {
    ++legacyReads;
    if (!EspMapRuntime_getMapSpriteBase(i,out)) return 0;
    if (i<2 && projected[i] && positions[i].tileIndex==tiles[i]) {
        out->x=positions[i].worldX; out->y=positions[i].worldY;
    }
    return 1;
}
static EspNativeGameplayFacingLabelView parity(void) {
    EspNativeGameplayFacingLabelView out;
    const EspNativeGameplayFacingLabelView before=*EspNativeGameplayFacingLabel_view();
    const int reads=legacyReads;
    assert(EspNativeGameplayFacingLabel_deriveCandidate(&out));
    assert(legacyReads==reads);
    assert(!memcmp(&before,EspNativeGameplayFacingLabel_view(),sizeof before));
    assert(EspNativeGameplayFacingLabel_refresh("oracle"));
    assert(!memcmp(&out,EspNativeGameplayFacingLabel_view(),sizeof out));
    return out;
}
static void refused(int noReads) {
    EspNativeGameplayFacingLabelView out, sentinel;
    memset(&out,0x5a,sizeof out); memcpy(&sentinel,&out,sizeof out);
    const EspNativeGameplayFacingLabelView before=*EspNativeGameplayFacingLabel_view();
    const int oldLegacy=legacyReads, oldSemantic=semanticReads;
    assert(!EspNativeGameplayFacingLabel_deriveCandidate(&out));
    assert(!memcmp(&out,&sentinel,sizeof out));
    assert(!memcmp(&before,EspNativeGameplayFacingLabel_view(),sizeof before));
    assert(legacyReads==oldLegacy);
    if (noReads) assert(semanticReads==oldSemantic);
}
int main(void) {
    EspNativeGameplayFacingLabel_reset();
    EspNativeGameplayFacingLabelView out=parity();
    assert(out.spriteIndex==1 && out.displayable && !strcmp(out.name,"Archvile"));
    EspNativeGameplayFacingLabel_markPainted();
    out=parity(); assert(out.dirty==0);
    monsters[1].alive=0; out=parity(); assert(out.spriteIndex==0 && out.dirty);
    /* Projected enemy on the source tile is skipped when its physical
       position is also there; stale immutable coordinates would win. */
    tiles[0]=33; projected[0]=1;
    positions[0].tileIndex=33; positions[0].worldX=96;
    out=parity(); assert(out.spriteIndex==2 && out.distance==2);
    projected[0]=0; out=parity(); assert(out.spriteIndex==0 && out.distance==0);
    projected[0]=1; positions[0].tileIndex=34; refused(0);
    positions[0].tileIndex=33;
    tiles[0]=34; positions[0].tileIndex=34; positions[0].worldX=160;
    lineOpen=0; out=parity(); assert(out.isLine && !out.displayable);
    lineOpen=1; nameReady=0; out=parity(); assert(out.active && !out.displayable);
    nameReady=1; linked[0]=0; wallTile=34; out=parity(); assert(!out.active);
    wallTile=-1; out=parity(); assert(out.spriteIndex==2);
    crateReady=0; refused(1); crateReady=1;
    actionReady=0; refused(1); actionReady=1;
    resourceReady=0; refused(1); resourceReady=1;
    positionsReady=0; refused(1); positionsReady=1;
    positionView.count=1; refused(1); positionView.count=2;
    pose.destAngle=64; refused(1); pose.viewAngle=64;
    out=parity(); assert(!out.active);
    pose.viewAngle=pose.destAngle=0;
    failEntity=0; refused(0);
    assert(!EspNativeGameplayFacingLabel_deriveCandidate(NULL));
    assert(!EspNativeGameplayFacingLabel_deriveCandidate(
        (EspNativeGameplayFacingLabelView*)EspNativeGameplayFacingLabel_view()));
    return 0;
}
'''
mutations = {
    "combat-adapter": ("EspNativeGameplayProjectionOverlay_getEntity(", "EspMapSpriteTopology_getEntity("),
    "dynamic-line": ("EspMapRuntime_getLineBase(i, &line)", "EspMapRuntime_getLine(i, &line)"),
    "dead-link": ("if (monster->alive == 0U)", "if (0)"),
    "stale-position": ("EspNativeGameplayMonsterMovementPublish_isProjected((uint16_t)i)", "0"),
    "action-residency": ("!EspNativeGameplayActionEngine_isResidentForCurrentMap()", "0"),
    "resource-residency": ("!EspNativeGameplayPlayerResources_isResidentForCurrentMap()", "0"),
}
with tempfile.TemporaryDirectory() as d:
    p = Path(d)
    (p / "fixture.c").write_text(fixture)
    variants = {"real": src}
    for name,(old,new) in mutations.items():
        assert src.count(old)==1, name
        variants[name]=src.replace(old,new)
    for name,code in variants.items():
        (p / "facing.c").write_text(code)
        subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                        "-DDOOMRPG_LOG_LEVEL=4","-I"+str(root/"include"),
                        "-I"+str(root/"test/host_include"),"-I"+str(root.parent/"src"),
                        str(p/"facing.c"),str(p/"fixture.c"),"-o",str(p/"test")],check=True)
        result=subprocess.run([str(p/"test")],cwd=p,capture_output=True)
        if (result.returncode==0)!=(name=="real"):
            raise AssertionError((name,result.returncode,result.stdout,result.stderr))
print("C5C2B2 FACING semantic trace PASS: actual owner, parity, no legacy adapters, refusal, six mutants rejected")
