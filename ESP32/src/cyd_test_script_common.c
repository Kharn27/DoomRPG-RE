#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_script_common.h"
#include "esp_map_state.h"
#include "esp_map_line_state.h"
#include "esp_map_sprite_topology.h"
#include "esp_map_automap_state.h"
#include "esp_asset_pack.h"
#include "esp_native_gameplay_dialog.h"
#include "esp_native_gameplay_store.h"
#include "esp_native_process_rng_owner.h"
#include "platform_video_c_bridge.h"
#include <string.h>

__attribute__((noinline))
int CydTestScript_snapshotWorld(uint32_t out[4]) {
    const EspMapStateView* map = EspMapState_view();
    const EspMapLineStateView* lines = EspMapLineState_view();
    const EspMapSpriteTopologyView* sprites = EspMapSpriteTopology_view();
    const EspMapAutomapStateView* automap = EspMapAutomapState_view();
    if (!map || !lines || !sprites || !automap) return 0;
    out[0] = map->stateFNV1a; out[1] = lines->stateFNV1a;
    out[2] = sprites->stateFNV1a; out[3] = automap->stateFNV1a;
    return 1;
}

__attribute__((noinline))
int CydTestScript_worldExact(const Render_t* render,const Random_t* rng,const uint32_t expected[4]){
    uint32_t now[4];
    return render && !render->shapeData && !render->mediaTexels &&
           Esp32PlatformVideo_framebufferSizeBytes() == 38400U &&
           !EspAssetPack_isOpen() && !EspNativeGameplayDialog_isActive() &&
           !EspNativeGameplayStore_isActive() &&
           !EspNativeGameplayStore_closePending() &&
           memcmp(rng, EspNativeProcessRng_live(), sizeof(*rng)) == 0 &&
           CydTestScript_snapshotWorld(now) && memcmp(now, expected, sizeof(now)) == 0;
}
#endif
