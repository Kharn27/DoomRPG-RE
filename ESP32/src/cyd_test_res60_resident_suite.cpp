#if defined(DOOMRPG_RES60_TEST_RUNNER) && DOOMRPG_RES60_TEST_RUNNER
#include <Arduino.h>
#include <cstring>
#include "cyd_test_res60.h"
#include "cyd_test_live.h"
#include "platform_video.h"
#include "esp_res60_world_probe.h"
#include "esp_res60_map_lease.h"
#include "esp_res60_layout.h"
#include "esp_map_resident_lifecycle.h"
#include "esp_map_catalog.h"
#include "esp_player_view_state.h"
#include "esp_entity_def_type_catalog.h"
#include "esp_map_runtime.h"
namespace {
struct Context {
    CydTestFixture fixture;
    EspMapResidentSnapshot before;
    EspPlayerViewState player;
    const uint8_t* arena;
    bool owns;
};
Context context{};
static_assert(sizeof(Context)<=1024,"bounded resident HD witness");
bool exact(Context& c){
    EspMapResidentSnapshot after{};
    const auto* map=EspMapRuntime_view();
    const auto* player=EspPlayerView_view();
    return c.owns&&map&&map->arena==c.arena&&player&&
        EspMapResidentLifecycle_capture(&after)&&
        !std::memcmp(&after,&c.before,sizeof(after))&&
        !std::memcmp(player,&c.player,sizeof(c.player))&&
        CydTestFixture_matchesRuntime(&c.fixture)&&!EspRes60MapLease_isReady();
}
CydTestResult setup(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(id!=1U||c.owns||!CydTestLive_unbootedIdle()||
        !CydTestFixture_inventory(&c.fixture,ESP_MAP_ID_INTRO)||
        !CydTestLive_unbootedIdle())return CYD_TEST_FAIL;
    c.owns=true;
    if(EspMapResidentLifecycle_loadFromEmpty(EspMapCatalog_nameForId(ESP_MAP_ID_INTRO),
        &c.fixture.inventory,&c.before)!=ESP_MAP_RESIDENT_OK||
        !CydTestFixture_matchesRuntime(&c.fixture))return CYD_TEST_FAIL;
    EspPlayerSpawnState spawn{};
    if(EspPlayerSpawn_prepareInitial(ESP_MAP_ID_INTRO,&c.fixture.inventory,0,0,&spawn)!=ESP_PLAYER_SPAWN_OK||
        spawn.tileIndex!=904U||spawn.worldX!=544U||spawn.worldY!=1824U||spawn.angle!=64U||
        EspPlayerView_applySpawn(&spawn)!=ESP_PLAYER_VIEW_APPLY_OK)return CYD_TEST_FAIL;
    c.arena=EspMapRuntime_view()->arena;
    c.player=*EspPlayerView_view();
    // Pending spawn obligations intentionally stay pending: no fake ST_PLAYING.
    if(!c.player.hudRefreshPending||!c.player.facingRefreshPending||
       !c.player.playerSetupPending||!c.player.tileEnterPending||!exact(c))return CYD_TEST_FAIL;
    return CYD_TEST_PASS;
}
CydTestResult step(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    auto* fb=PlatformVideo_framebuffer();
    const size_t bytes=PlatformVideo_framebufferSizeBytes();
    if(id!=1U||!exact(c)||!fb||bytes!=55296U)return CYD_TEST_FAIL;
    EspRes60WorldProbeReport report{};
    const uint32_t original=EspRes60Layout_fnv(fb,bytes);
    // Wrong source and wrong pitch must be rejected before writes or teardown.
    EspBspInventory wrong=c.fixture.inventory;
    wrong.crc32^=1U;
    if(EspRes60WorldProbe_renderResidentPlayer(fb,bytes,&wrong,&report)||
       EspRes60WorldProbe_renderResidentPlayer(fb,38400U,&c.fixture.inventory,&report)||
       EspRes60Layout_fnv(fb,bytes)!=original||!exact(c))return CYD_TEST_FAIL;
    uint32_t frames[2]={};
    for(unsigned i=0;i<2;++i){
        if(!EspRes60WorldProbe_renderResidentPlayer(fb,bytes,&c.fixture.inventory,&report)||
           report.arenaFNV!=0xc3882516U||report.cameraX!=544U||report.cameraY!=1840U||
           report.spawnAngle!=64U||report.raster.visibleColumns!=192U||!exact(c))
            return CYD_TEST_FAIL;
        frames[i]=EspRes60Layout_fnv(fb,bytes);
        if(!frames[i]||!PlatformVideo_present())return CYD_TEST_FAIL;
        delay(1);
    }
    if(frames[0]!=0x8dad14a5U||frames[0]!=frames[1]||!exact(c))return CYD_TEST_FAIL;
    Serial.printf("[CYDTEST] RES60-RESIDENT PASS map=1 tile=904 angle=64 camera=544,1840 arenaFNV=c3882516 frame=%08lx/%08lx owners=exact player=exact negative=2 pending=4 gameplay=NOT_STARTED\n",
        (unsigned long)frames[0],(unsigned long)frames[1]);
    return CYD_TEST_PASS;
}
int teardown(void* p,uint8_t id){
    auto& c=*static_cast<Context*>(p);
    if(c.owns){
        EspRes60WorldProbe_releaseResidentRaster();
        EspPlayerView_reset();
        EspMapResidentLifecycle_resetAll();
        if(EspMapResidentLifecycle_isEmpty()){
            EspEntityDefTypeCatalog_cydTestRelease();
            c.owns=false;
        }
    }
    const bool clean=!c.owns&&CydTestLive_unbootedIdle()&&!EspRes60MapLease_isReady();
    Serial.printf("[CYDTEST] RES60-RESIDENT-OWNER map=%u idle=%u root=none\n",id,(unsigned)clean);
    return clean;
}
}
extern const CydTestSuite cydTestRes60ResidentSuite={
    "res60_resident",1,60000U,setup,step,teardown,
    "RES60 RESIDENT",CYD_TEST_RUNTIME_ONLY,&context
};
#endif
