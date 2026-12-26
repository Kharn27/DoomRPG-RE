"""C4 real route leaves, real collection/gate/Automap, controlled raster.

The full hardware compositor is built by PlatformIO; this test extracts its
actual routing expression, sprite collection block and public/scoped wrappers.
No claim of a full raster or physical presentation on the host.
"""
from pathlib import Path
from monster_subtype10_fresh_admission_host import extract

PREFIX = r"""
#include "esp_native_sprite_renderer.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_dynamic_line_render.h"
#include "esp_native_gameplay_player_pain_visual.h"
#include "esp_native_subtype10_frame_collection_internal.h"
struct Render_s { int tag; };
static struct Render_s routeRender;
static unsigned routeMode, routeRasterCalls, routeComposeCalls, routeAutomap, routePain;
static uint32_t ambientSampleMs;
static struct { uint8_t active; } transientWorldBatch;
static uint8_t dynamicFrameActive, dynamicAnimationFault;
static uint32_t dynamicOpenLineReads, dynamicAnimatedLineReads, dynamicTextureVariantReads;
static struct { uint8_t valid; } animatedClip;
const EspPlayerViewState* EspPlayerView_view(void){return &player;}
int EspNativeResidentGameplay_isAutomapActive(void){return routeAutomap!=0U;}
uint32_t DoomRPG_GetUpTimeMS(void){return 123U;}
int EspNativePlayerPainVisual_isActive(uint32_t now){assert(now==123U);return routePain!=0U;}
int EspNativeSpriteRenderer_render(struct Render_s* render,EspNativeSpriteStats* stats){
    (void)render;(void)stats;assert(0);return 0;
}
int EspNativeSpriteRenderer_renderVisual(struct Render_s* render,const EspPlayerViewState* view,
        EspNativeSpriteStats* stats){(void)render;(void)view;(void)stats;assert(0);return 0;}
static int renderImpl(struct Render_s* render,const EspPlayerViewState* view,
        int preview,EspNativeSubtype10FrameCollection* collection,EspNativeSpriteStats* outStats){
    struct { EspNativeBspVisibilityState visibility; uint8_t rejected[128]; } image={0},*workspace=&image;
    const unsigned dropOrderCount=0U;
    int ok=0;
    assert(render==&routeRender&&view==&player&&!preview&&outStats&&dynamicFrameActive);
    assert(EspNativeSubtype10FrameCollection_canCollect(collection));
    ++routeRasterCalls;ambientSampleMs=999U;
    if(routeMode==1U)goto done;
    assert(EspNativeGameplayMonsterActivation_observeVisible(7U,10U,0U));
    workspace->visibility.nodes=1U;workspace->visibility.visibleLeaves[0]=1U;
    workspace->visibility.visibleAutomapLines[0]=2U;
    memset(workspace->rejected,0xff,sizeof workspace->rejected);
    workspace->rejected[0]&=0x7fU;
#define ARDUINO 1
#define DOOMRPG_ESP32 1
/* ACTUAL_COLLECTION_BLOCK */
#undef DOOMRPG_ESP32
#undef ARDUINO
    outStats->objects=1024U;
    ok=routeMode!=2U;
done:
    return ok;
}
"""
COMPOSITOR = r"""
static int renderComposedImpl(struct Render_s* render,const EspPlayerViewState* view,
        uint8_t angle,int preview,int publish,EspNativeSubtype10FrameCollection* collection,
        EspNativeGameplayFrameStats* outStats){
    EspNativeSpriteStats storage={0},*sprites=&storage;
    int strictSpriteWitness;
    assert(render==&routeRender&&view==&player&&angle==0U&&!preview&&!publish&&outStats&&dynamicFrameActive);
    ++routeComposeCalls;
/* ACTUAL_COMPOSITOR_DISPATCH */
    if(!strictSpriteWitness||routeMode==3U)return 0;
    outStats->active=1U;
    if(routeMode==4U)dynamicAnimationFault=1U;
    return 1;
}
"""
CHECKS = r"""
static void exerciseCollected(unsigned testMode){
    seed(2U,1);routeMode=testMode;
    routeRasterCalls=routeComposeCalls=routeAutomap=routePain=0U;
    transientWorldBatch.active=dynamicFrameActive=dynamicAnimationFault=0U;
    ambientSampleMs=321U;
    EspNativeSubtype10FrameCollection candidate={0};
    EspNativeGameplayFrameStats stats={0};
    const EspNativeSubtype10World* world=EspNativeSubtype10World_view(123U);
    const EspNativeSubtype10World beforeWorld=*world;
    assert(EspNativeSubtype10FrameCollection_begin(123U,&candidate));
    assert(EspNativeSubtype10FrameCollection_canCollect(&candidate));
    if(testMode==6U)transientWorldBatch.active=1U;
    if(testMode==7U)routeAutomap=1U;
    if(testMode==8U)routePain=1U;
    if(testMode==9U)doors=1U;
    if(testMode==10U)dynamicFrameActive=1U;
    if(testMode==11U)assert(!EspNativeGameplayMonsterActivation_observeVisible(1024U,10U,0U));
    if(testMode==12U)player.destX=64;
    int ok=EspNativeDynamicLineRender_composeCollected(&routeRender,0U,&candidate,&stats);
    if(testMode==0U||testMode==5U){
        assert(ok&&stats.active&&!stats.finalPresented);
        assert(EspNativeSubtype10FrameCollection_ready(&candidate));
        assert(!EspNativeSubtype10FrameCollection_canCollect(&candidate));
        assert(routeRasterCalls==1U&&routeComposeCalls==1U&&collectQueries==1U);
        if(testMode==5U){
            assert(!EspNativeDynamicLineRender_composeCollected(&routeRender,0U,&candidate,&stats));
            assert(!EspNativeSubtype10FrameCollection_ready(&candidate));
            assert(routeRasterCalls==1U&&routeComposeCalls==1U&&collectQueries==1U);
        }
    }else{
        assert(!ok&&!stats.active&&!stats.finalPresented);
        assert(!EspNativeSubtype10FrameCollection_ready(&candidate));
        assert(!EspNativeSubtype10FrameCollection_canCollect(&candidate));
        assert(collectQueries==((testMode>=2U&&testMode<=4U)?1U:0U));
        assert(routeRasterCalls==((testMode>=1U&&testMode<=4U)?1U:0U));
        assert(routeComposeCalls==((testMode>=1U&&testMode<=4U)||testMode==6U?1U:0U));
    }
    assert(dynamicFrameActive==(testMode==10U?1U:0U));
    assert(ambientSampleMs==321U);
    checkRevealUnchanged();
    assert(!EspNativeGameplayMonsterActivation_count());
    assert(!memcmp(world,&beforeWorld,sizeof beforeWorld));
    assert(EspNativeSubtype10FrameCollection_abort(&candidate));
    assert(!candidate.ticket&&!candidate.phase);
    assert(EspNativeSubtype10World_retire(123U));
}
static void runCollectedRoutes(void){
    for(unsigned i=0U;i<=12U;++i)exerciseCollected(i);
    puts("[SUBTYPE10-B5MC2B3B2C4-ROUTE] PASS raster=controlled realRouting=yes success=1 late=3 refused=6 early=1 duplicate=1 pose=1 present=0 provider=INVALID");
}
"""


def route_bodies(src: Path):
    sprite=(src/"esp_native_sprite_renderer.c").read_text()
    frame=(src/"esp_native_gameplay_frame.c").read_text()
    dynamic=(src/"esp_native_dynamic_line_render.c").read_text()
    # The candidate is inside the real renderer, after its canonical order
    # queries and before any legacy Automap publisher or PAK draw. Compile
    # that exact block, not a second hand-written dispatch.
    start=sprite.index("    if (collection != NULL) {")
    end=sprite.index("    else if (!preview && EspMapAutomapState_isReady()) {",start)
    block=sprite[start:end]
    assert sprite.index("    if (!buildOrder(render, runtime, &workspace->visibility,")<start
    assert start<sprite.index("EspNativeBspVisibility_publishAutomapWithRejected(",end)
    assert start<sprite.index("    if (!EspAssetPack_open(ESP_ASSET_PACK_DEFAULT_PATH)) goto done;",end)
    assert "if (collection == NULL && ok)" in sprite
    assert "else if (collection == NULL) EspNativeSpriteRenderer_suspendAmbient();" in sprite
    dispatch_start=frame.index("    strictSpriteWitness = collection != NULL")
    dispatch_end=frame.index("    renderAfterSpritesFNV =",dispatch_start)
    assert "if (collection != NULL || !spriteViewAccountingComplete(sprites)" in frame
    return "\n".join((
        PREFIX.replace("/* ACTUAL_COLLECTION_BLOCK */",block),
        extract(sprite,"int EspNativeSpriteRenderer_renderCollected("),
        COMPOSITOR.replace("/* ACTUAL_COMPOSITOR_DISPATCH */",frame[dispatch_start:dispatch_end]),
        extract(frame,"int EspNativeGameplayFrame_composeCollectedBase("),
        extract(dynamic,"static int beginDynamicPreview("),
        extract(dynamic,"static int endDynamicPreview("),
        extract(dynamic,"int EspNativeDynamicLineRender_composeCollected("),
    ))
