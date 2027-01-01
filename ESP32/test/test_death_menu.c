/* Compile production death presentation + shared HUB font unchanged. Only
 * clock, gameplay and video boundaries are mocked; no board/SD is needed. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "SDL.h"
#include "DoomRPG.h"
#include "esp_native_root_state.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_hub_theme.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_startup.h"
#include "esp_map_catalog.h"
#include "esp_player_view_state.h"

static EspNativeRootOwners_t hostRootOwners;
EspNativeRootOwners_t* EspNativeRootOwners_live(void) { return &hostRootOwners; }

static uint16_t pixels[160 * 120 + 2];
static EspPlayerViewState view;
static EspNativeGameplayHudState hud;
static EspNativeGameplayPlayerState player;
static uint32_t clockMs;
static int available, loads, presents, presentOk = 1, validBuffer = 1;
static int selectorActive, selectorReady, selectorBegins, selectorFinishes;
static int selectorBeginOk = 1, selectorTapResult, selectorTaps;
static int loadOk = 1;
static unsigned int deathRngCalls;
/* Death-session RNG is now a separate permanent process owner. */
static Random_t hostProcessRng;
Random_t* EspNativeProcessRng_live(void) { return &hostProcessRng; }
static int automapOwnsScreen, liveHudRepaints, failLiveHud;
static int deathRoutes, exitRequests, routeAllowed = 1;
static uint8_t lastRouteMap;
static uint16_t lastRoutePose;
static EspNativeGameplayPlayerState lastRoutePlayer;
int EspNativeStartup_queueDeathRoute(
    uint8_t target, const EspNativeGameplayPlayerState* source, uint16_t pose) {
    if (!routeAllowed || source == NULL) return 0;
    ++deathRoutes;
    lastRouteMap = target;
    lastRoutePose = pose;
    lastRoutePlayer = *source;
    return 1;
}
int EspNativeResidentGameplay_requestExitToMenuFromDeath(void) {
    ++exitRequests; return 1;
}

void* Esp32PlatformVideo_framebuffer(void) { return pixels + 1; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) {
    return validBuffer ? 160 * 120 * sizeof(uint16_t) : 0;
}
int Esp32PlatformVideo_present(void) { ++presents; return presentOk; }
unsigned int DoomRPG_GetUpTimeMS(void) { return clockMs; }
byte DoomRPG_randNextByte(Random_t* rng) {
    assert(rng == EspNativeProcessRng_live());
    ++deathRngCalls;
    return 1;
}
const EspPlayerViewState* EspPlayerView_view(void) { return &view; }
const EspNativeGameplayHudState* EspNativeGameplayHud_view(void) { return &hud; }
const EspNativeGameplayPlayerState* EspNativeGameplayPlayerState_view(void) { return &player; }
int EspNativeGameplayPlayerState_snapshot(EspNativeGameplayPlayerState* out) { *out = player; return 1; }
int EspNativeGameplayPlayerState_restore(const EspNativeGameplayPlayerState* in) { player = *in; return 1; }
uint32_t EspNativeGameplayPlayerState_fingerprint(void) { return 123; }
int EspNativeGameplayPlayerState_enterDeath(uint16_t* weapons, uint8_t* weapon) {
    *weapons = player.weapons; *weapon = player.weapon;
    player.weapons = player.weapon = 0; return 1;
}
int EspNativeResidentGameplay_isAutomapActive(void) {
    return automapOwnsScreen;
}
EspNativeGameplayHudStatus EspNativeGameplayHud_repaintLive(
    const EspNativeGameplayHudState* retained,
    const EspNativeGameplayPlayerState* livePlayer,
    uint8_t angle,
    EspNativeGameplayHudStats* stats) {
    assert(!automapOwnsScreen); /* Never paint HUD into a full-screen map. */
    assert(retained == &hud && retained->model.weapon == 1U);
    assert(livePlayer == &player);
    assert(livePlayer->active && livePlayer->weapon == 0U &&
           livePlayer->weapons == 0U && (livePlayer->param1 & 0xffU) == 0U);
    assert(angle == view.viewAngle);
    ++liveHudRepaints;
    memset(stats, 0, sizeof(*stats));
    if (failLiveHud) return ESP_NATIVE_GAMEPLAY_HUD_UNSUPPORTED_CONTEXT;
    stats->pixelsWritten = 160U * 20U;
    /* Pixel witness: the CURRENT death state is painted, not stale retained
     * ammo/health/weapon from map entry. No extra framebuffer allocation. */
    for (unsigned x = 0U; x < 160U; ++x)
        pixels[1U + 110U * 160U + x] = 0x003fU;
    return ESP_NATIVE_GAMEPLAY_HUD_OK;
}
int EspPlayerView_commitDeathViewZ(int32_t before, int32_t after) {
    assert(view.viewZ == before); view.viewZ = after; return 1;
}
int EspNativeGameplayFrame_renderTurn(struct Render_s* render, uint8_t angle,
                                     EspNativeGameplayFrameStats* stats) {
    (void)render; (void)angle; memset(stats, 0, sizeof(*stats)); return 1;
}
int EspNativeGameplaySave_hasReadableCheckpoint(void) { return available; }
int EspNativeGameplaySave_mainSelectorActive(void) { return selectorActive; }
int EspNativeGameplaySave_mainSelectorReady(void) { return selectorReady; }
int EspNativeGameplaySave_mainSelectorBegin(void) {
    ++selectorBegins;
    selectorActive = selectorBeginOk;
    selectorReady = 0;
    return selectorBeginOk;
}
int EspNativeGameplaySave_mainSelectorTap(int x, int y) {
    (void)x; (void)y;
    assert(selectorActive);
    ++selectorTaps;
    if (selectorTapResult == -1) selectorActive = selectorReady = 0;
    return selectorTapResult;
}
void EspNativeGameplaySave_mainSelectorFinish(void) {
    ++selectorFinishes;
    selectorActive = selectorReady = 0;
}
int EspNativeGameplaySave_loadCheckpoint(void) {
    assert(selectorActive && selectorReady);
    ++loads;
    if (!loadOk) return 0;
    EspNativeGameplayPlayerDeath_reset(); return 1;
}

static uint16_t pixel(int x, int y) { return pixels[1 + y * 160 + x]; }
static int colorCount(int top, int bottom, uint16_t color) {
    int count = 0;
    for (int y = top; y <= bottom; ++y)
        for (int x = 0; x < 160; ++x) count += pixel(x, y) == color;
    return count;
}
static void startSession(DoomRPG_t* doom, int hasSave, uint8_t mapId, int resumed) {
    EspNativeGameplayPlayerDeath_reset();
    memset(&view, 0, sizeof(view)); memset(&hud, 0, sizeof(hud));
    memset(&player, 0, sizeof(player));
    view.active = 1; view.viewZ = 36; view.viewAngle = view.destAngle = 64;
    view.targetMapId = mapId;
    view.viewX=view.destX=288; view.viewY=view.destY=1952;
    hud.active = hud.painted = 1;
    hud.model.weapon = 1; /* Intentionally obsolete immutable map-entry HUD. */
    player.active = 1;
    player.level = 1;
    player.weapons = (uint16_t)(1U << 3);
    player.weapon = 3; /* Chosen with the native weapon grid before death. */
    player.ammo[2] = 17;
    player.param1 = 8U | (34U << 8) | (12U << 16) | (23U << 24);
    player.currentXP = 20U;
    player.credits = 5U;
    player.inventory[0] = 1U;
    assert(EspNativeGameplayPlayerDeath_captureEntry(resumed));
    /* Simulate gains and a move in the now-consumed world before the lethal hit. */
    view.viewX=view.destX=352; view.viewY=view.destY=1888;
    player.currentXP = 90U;
    player.credits = 60U;
    player.inventory[0] = 4U;
    player.ammo[2] = 33U;
    assert(EspNativeGameplayPlayerDeath_captureEntry(resumed)); /* no recapture */
    player.param1 &= ~0xffU; /* Lethal hit committed before death arm. */
    automapOwnsScreen = failLiveHud = liveHudRepaints = 0;
    available = hasSave; clockMs = 0; presents = 0;
    selectorActive = selectorReady = selectorBegins = selectorFinishes = 0;
    selectorTaps = selectorTapResult = 0;
    selectorBeginOk = loadOk = 1;
    routeAllowed = validBuffer = presentOk = 1;
    for (int i = 0; i < 160 * 120 + 2; ++i) pixels[i] = 0xdead;
    assert(EspNativeGameplayPlayerDeath_arm(doom, 1, 0));
    assert(liveHudRepaints == 1);
    assert(player.weapon == 0U && player.weapons == 0U);
    assert(pixel(30, 110) == 0x003fU);
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 40));
    clockMs = 500;
    assert(EspNativeGameplayPlayerDeath_service(doom));
    assert(view.viewZ < 36 && !EspNativeGameplayPlayerDeath_isMenuReady());
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 40));
    clockMs = 2999;
    assert(EspNativeGameplayPlayerDeath_service(doom));
    assert(!EspNativeGameplayPlayerDeath_isMenuReady());
    clockMs = 3000;
    assert(EspNativeGameplayPlayerDeath_service(doom));
    assert(EspNativeGameplayPlayerDeath_isMenuReady());
    assert(pixels[0] == 0xdead && pixels[160 * 120 + 1] == 0xdead);
}
static void start(DoomRPG_t* doom, int hasSave, uint8_t mapId) {
    startSession(doom, hasSave, mapId, 0);
}
static void preview(const char* path) {
    FILE* f = fopen(path, "wb"); assert(f);
    fprintf(f, "P6\n320 240\n255\n");
    for (int y = 0; y < 240; ++y) for (int x = 0; x < 320; ++x) {
        const uint16_t c = pixel(x / 2, y / 2);
        const unsigned char rgb[3] = { (unsigned char)(((c >> 11) & 31) * 255 / 31),
            (unsigned char)(((c >> 5) & 63) * 255 / 63), (unsigned char)((c & 31) * 255 / 31) };
        assert(fwrite(rgb, 1, 3, f) == 3);
    }
    assert(fclose(f) == 0);
}
int main(int argc, char** argv) {
    DoomRPG_t doom = {0}; hostRootOwners.render = (void*)1;
    EspNativeGameplayPlayerDeath_resetCampaign();
    start(&doom, 1, ESP_MAP_ID_INTRO);
    {
        EspRecoveryCheckpoint saved, after, invalid;
        assert(EspNativeGameplayPlayerDeath_count()==1U);
        assert(EspNativeGameplayPlayerDeath_snapshotRecovery(ESP_MAP_ID_INTRO,&saved));
        assert(saved.known&&saved.deaths==1U&&saved.entry.currentXP==20U&&saved.entry.credits==5U);
        assert(!EspNativeGameplayPlayerDeath_arm(&doom,2,0));
        assert(EspNativeGameplayPlayerDeath_count()==1U);
        EspNativeGameplayPlayerDeath_reset();
        assert(EspNativeGameplayPlayerDeath_count()==1U);
        assert(saved.pose==EspRecoveryPose_encode(288,1952,64));
        invalid=saved;invalid.pose=1U;
        assert(!EspNativeGameplayPlayerDeath_restoreRecovery(ESP_MAP_ID_INTRO,&invalid));
        assert(!EspNativeGameplayPlayerDeath_restoreRecovery(ESP_MAP_ID_JUNCTION,&saved));
        assert(EspNativeGameplayPlayerDeath_restoreRecovery(ESP_MAP_ID_INTRO,&saved));
        assert(EspNativeGameplayPlayerDeath_captureEntry(1));
        assert(EspNativeGameplayPlayerDeath_snapshotRecovery(ESP_MAP_ID_INTRO,&after));
        assert(!memcmp(&saved,&after,sizeof(saved)));
        EspNativeGameplayPlayerDeath_resetCampaign();
        assert(EspNativeGameplayPlayerDeath_count()==0U);
        start(&doom, 1, ESP_MAP_ID_INTRO);
    }
    assert(pixel(3, 3) == ESP_HUB_COLOR_STEEL_DARK);
    /* The passive warning stencil must NOT resemble a fifth button:
     * no gunmetal raised bezel or copper border across y=8/26; the title
     * is printed on the screen bulkhead. Caution chevrons mirror exactly. */
    assert(pixel(80, 5) == ESP_HUB_COLOR_BG);
    assert(pixel(25, 8) == ESP_HUB_COLOR_BG);
    assert(pixel(25, 26) == ESP_HUB_COLOR_BG);
    assert(pixel(14, 11) == 0xd344U);
    assert(pixel(145, 11) == 0xd344U);
    assert(pixel(80, 27) == ESP_HUB_COLOR_RED);
    assert(colorCount(5, 10, ESP_HUB_COLOR_RED) == 0);
    assert(colorCount(11, 17, ESP_HUB_COLOR_RED) > 40);
    /* CLASSIC uiInk follows the gold 3rd stop: #FFD252 (RGB565).
     * Assert its real glyph pixels/bounds, not the retired orange. */
    assert(colorCount(18, 24, 0xfe8aU) > 30);
    assert(colorCount(25, 29, 0xfe8aU) == 0);
    assert(pixel(25, 36) == 0xd344U);
    /* The physical photo exposed overlapping text/seams in 19px plates.
     * Each action now has exactly one 5x7 face centered at top+6..12.
     * No ivory/gray caption may intrude into the copper bottom seam. */
    assert(colorCount(39, 45, 0xfe8aU) > 40);
    assert(colorCount(33, 38, 0xfe8aU) == 0);
    assert(colorCount(46, 51, 0xfe8aU) == 0);
    assert(colorCount(60, 66, 0x9cd3U) > 40); /* INTRO Junction muted but legible */
    assert(colorCount(67, 72, 0x9cd3U) == 0);
    if (argc > 1) preview(argv[1]);
    /* Header, margin, all gaps, footer and out-of-screen taps stay inert. */
    const int gaps[] = {-1, 0, 28, 32, 52, 53, 73, 74, 94, 95, 115, 119, 120};
    for (size_t i = 0; i < sizeof(gaps) / sizeof(gaps[0]); ++i)
        assert(!EspNativeGameplayPlayerDeath_handleTap(80, gaps[i]));
    assert(!EspNativeGameplayPlayerDeath_handleTap(9, 40));
    assert(!EspNativeGameplayPlayerDeath_handleTap(150, 40));
    assert(EspNativeGameplayPlayerDeath_handleTap(10, 33));
    assert(loads == 0); /* Touch only queues: LOAD runs in service, unchanged. */
    assert(!EspNativeGameplayPlayerDeath_handleTap(149, 51));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(loads == 0 && selectorBegins == 1 && selectorActive);
    assert(EspNativeGameplayPlayerDeath_isMenuReady());
    /* Pagination/arming is consumed without dispatching a checkpoint load. */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(selectorTaps == 1 && loads == 0);
    selectorTapResult = -1; /* BACK repaints the death menu. */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 8));
    assert(!selectorActive && loads == 0);
    assert(pixel(25, 36) == 0xd344U);
    assert(EspNativeGameplayPlayerDeath_handleTap(10, 33));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(selectorBegins == 2 && loads == 0);
    selectorTapResult = 1; selectorReady = 1; /* Explicit slot confirmation. */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(loads == 0);
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 60)); /* Already queued. */
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(loads == 1 && !EspNativeGameplayPlayerDeath_isActive());
    assert(selectorFinishes == 1 && !selectorActive);

    /* Selector open failure, unready choice and restore failure stay closed. */
    start(&doom, 1, ESP_MAP_ID_INTRO);
    selectorBeginOk = 0;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 40));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(!selectorActive && loads == 1);
    selectorBeginOk = 1;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 40));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    selectorTapResult = 1; /* A callback alone does not prove Ready. */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(loads == 1 && selectorFinishes == 0);
    selectorReady = 1; loadOk = 0;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(!EspNativeGameplayPlayerDeath_service(&doom));
    assert(loads == 2 && selectorActive && selectorFinishes == 0);
    assert(EspNativeGameplayPlayerDeath_isActive());
    loadOk = 1;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(loads == 3 && selectorFinishes == 1 && !selectorActive);

    /* Disabled LOAD and INTRO Junction never queue. Retry and MAIN route
     * solely from confirmed death-menu taps, then block duplicate inputs. */
    start(&doom, 0, ESP_MAP_ID_INTRO);
    assert(pixel(25, 36) == 0xd344U); /* industrial top copper seam */
    assert(colorCount(39, 45, 0x9cd3U) > 40); /* LOAD disabled, still legible */
    assert(colorCount(46, 51, 0x9cd3U) == 0);
    if (argc > 2) preview(argv[2]);
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 40));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 60));
    const int routesBefore = deathRoutes;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 84));
    assert(deathRoutes == routesBefore);
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(deathRoutes == routesBefore + 1 &&
           lastRouteMap == ESP_MAP_ID_INTRO && lastRoutePose==EspRecoveryPose_encode(288,1952,64) &&
           (lastRoutePlayer.param1 & 0xffU) == 8U);
    assert(lastRoutePlayer.currentXP == 20U && lastRoutePlayer.credits == 5U &&
           lastRoutePlayer.inventory[0] == 1U && lastRoutePlayer.ammo[2] == 17U);
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 108));

    start(&doom, 0, ESP_MAP_ID_INTRO);
    const int exitsBefore = exitRequests;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 108));
    assert(exitRequests == exitsBefore);
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(exitRequests == exitsBefore + 1);
    assert(EspNativeGameplayPlayerDeath_isMenuReady());

    /* Fresh-world recovery restores the fresh-entry state, not earned loot. */
    start(&doom, 0, 2U);
    assert(colorCount(60, 66, 0xfe8aU) > 40); /* JUNCTION enabled */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(lastRouteMap == ESP_MAP_ID_JUNCTION && lastRoutePose==0U);
    assert((lastRoutePlayer.param1 & 0xffU) == 8U);
    assert(lastRoutePlayer.currentXP == 20U && lastRoutePlayer.credits == 5U &&
           lastRoutePlayer.inventory[0] == 1U && lastRoutePlayer.ammo[2] == 17U);
    assert(lastRoutePlayer.weapon == 3U &&
           lastRoutePlayer.weapons == (1U << 3));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 108));

    /* The loaded player's gains cannot be used with a regenerated world.
     * LOAD still remains selectable and neither unsafe route queues anything. */
    startSession(&doom, 1, 2U, 1);
    const int routesBeforeResume = deathRoutes;
    assert(colorCount(60, 66, 0x9cd3U) > 40);
    assert(colorCount(81, 87, 0x9cd3U) > 40);
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 84));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(deathRoutes == routesBeforeResume);
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 40));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(selectorActive);

    /* Actual V15 checkpoint restores the entry through a mid-sector load;
     * repeated deaths retain only gains from before entry and keep count. */
    start(&doom,0,2U);
    EspRecoveryCheckpoint cp;
    assert(EspNativeGameplayPlayerDeath_snapshotRecovery(2U,&cp));
    const uint32_t previous=cp.deaths;
    assert(cp.pose!=0U && cp.known);
    EspNativeGameplayPlayerDeath_reset();
    view.viewZ=36;
    assert(EspNativeGameplayPlayerDeath_restoreRecovery(2U,&cp));
    assert(EspNativeGameplayPlayerDeath_captureEntry(1));
    player.param1 &= ~0xffU;
    clockMs=0;
    assert(EspNativeGameplayPlayerDeath_arm(&doom,2,0));
    clockMs=3000;
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(EspNativeGameplayPlayerDeath_count()==previous+1U);
    assert(EspNativeGameplayPlayerDeath_handleTap(80,84));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(lastRouteMap==2U && lastRoutePose==cp.pose);
    assert(!memcmp(&lastRoutePlayer,&cp.entry,sizeof cp.entry));
    EspNativeGameplayPlayerDeath_reset();
    view.viewZ=36; cp.pose=0U; /* P2 draft V15, no exact position */
    assert(EspNativeGameplayPlayerDeath_restoreRecovery(2U,&cp));
    assert(EspNativeGameplayPlayerDeath_captureEntry(1));
    clockMs=0;
    assert(EspNativeGameplayPlayerDeath_arm(&doom,3,0));
    clockMs=3000;
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80,84));
    assert(EspNativeGameplayPlayerDeath_handleTap(80,60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(lastRouteMap==ESP_MAP_ID_JUNCTION && lastRoutePose==0U);

    /* Post-Junction zones use the legacy safety confirmation. */
    start(&doom, 0, 10U);
    const int routeBeforeConfirm = deathRoutes;
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(deathRoutes == routeBeforeConfirm);
    assert(colorCount(60, 66, 0xffffU) > 40); /* visible pressed confirmation */
    assert(colorCount(67, 72, 0xffffU) == 0); /* no second-line overlap */
    assert(EspNativeGameplayPlayerDeath_handleTap(80, 60));
    assert(EspNativeGameplayPlayerDeath_service(&doom));
    assert(deathRoutes == routeBeforeConfirm + 1 &&
           lastRouteMap == ESP_MAP_ID_JUNCTION);
    assert(pixels[0] == 0xdead &&
           pixels[160 * 120 + 1] == 0xdead);

    /* A malformed buffer or failed present must not publish a usable menu. */
    EspNativeGameplayPlayerDeath_reset();
    view.viewZ = 36; clockMs = 0;
    assert(EspNativeGameplayPlayerDeath_arm(&doom, 2, 0));
    clockMs = 3000; validBuffer = 0;
    assert(!EspNativeGameplayPlayerDeath_service(&doom));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 40));
    validBuffer = 1;
    EspNativeGameplayPlayerDeath_reset(); view.viewZ = 36; clockMs = 0;
    assert(EspNativeGameplayPlayerDeath_arm(&doom, 3, 0));
    clockMs = 3000; presentOk = 0;
    assert(!EspNativeGameplayPlayerDeath_service(&doom));
    assert(!EspNativeGameplayPlayerDeath_handleTap(80, 40));
    assert(pixels[0] == 0xdead && pixels[160 * 120 + 1] == 0xdead);
    /* The single-blast barrel consumes death RNG before monster splash, then
     * commits into this same terminal owner WITHOUT drawing another byte. */
    EspNativeGameplayPlayerDeath_reset();
    view.viewZ = 36;
    clockMs = 0;
    presentOk = 1;
    unsigned int beforeDeathRng = deathRngCalls;
    assert(EspNativeGameplayPlayerDeath_armWithReservedRand(
        &doom, 487U, 486U, 0xa5U));
    assert(EspNativeGameplayPlayerDeath_isActive());
    assert(deathRngCalls == beforeDeathRng);
    assert(player.weapon == 0U && player.weapons == 0U);
    EspNativeGameplayPlayerDeath_reset();
    view.viewZ = 36;
    assert(EspNativeGameplayPlayerDeath_arm(&doom, 488U, 486U));
    assert(deathRngCalls == beforeDeathRng + 1U);
    /* Fail-closed world HUD repaint: the post-death PlayerState rolls back,
     * no death RNG is consumed and there is no armed death owner. */
    {
        const unsigned int rngBefore = deathRngCalls;
        EspNativeGameplayPlayerState before;
        EspNativeGameplayPlayerDeath_reset();
        view.viewZ = 36;
        player.active = 1;
        player.weapon = 3U;
        player.weapons = (uint16_t)(1U << 3);
        player.param1 = 34U << 8;
        before = player;
        failLiveHud = 1;
        liveHudRepaints = 0;
        assert(!EspNativeGameplayPlayerDeath_arm(&doom, 501U, 181U));
        assert(liveHudRepaints == 1 && !EspNativeGameplayPlayerDeath_isActive());
        assert(memcmp(&player, &before, sizeof(player)) == 0);
        assert(deathRngCalls == rngBefore);
        failLiveHud = 0;
    }
    /* Lethal hit while AUTOMAP owns the full screen: arming death may mutate
     * PlayerState but MUST NOT paint even the LIVE 3D HUD on map pixels.
     * Monster retaliation's raw present must still see the original map. */
    {
        const unsigned int rngBefore = deathRngCalls;
        EspNativeGameplayPlayerDeath_reset();
        view.viewZ = 36;
        player.weapon = 3U;
        player.weapons = (uint16_t)(1U << 3);
        player.param1 = 34U << 8;
        automapOwnsScreen = 1;
        liveHudRepaints = 0;
        for (unsigned i = 1U; i < 160U * 120U + 1U; ++i)
            pixels[i] = 0x49a2U;
        pixels[0] = pixels[160U * 120U + 1U] = 0xdeadU;
        assert(EspNativeGameplayPlayerDeath_arm(&doom, 502U, 181U));
        assert(player.weapon == 0U && player.weapons == 0U);
        assert(liveHudRepaints == 0 && deathRngCalls == rngBefore + 1U);
        assert(Esp32PlatformVideo_present());
        for (unsigned i = 1U; i < 160U * 120U + 1U; ++i)
            assert(pixels[i] == 0x49a2U);
        assert(pixels[0] == 0xdeadU && pixels[160U * 120U + 1U] == 0xdeadU);
        automapOwnsScreen = 0;
        EspNativeGameplayPlayerDeath_reset();
    }
    puts("Death menu: PASS industrial plates, safe four-way dispatch, explicit save slots, entry snapshot, death HUD/automap/rollback/RNG");
    return 0;
}
