#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_root_state.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "esp_native_process_rng_owner.h"
#include "Render.h"

#include "doomrpg_log.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_hud.h"
#include "esp_main_menu_skin.h"
#include "esp_map_catalog.h"
#include "esp_native_startup.h"
#include "esp_native_gameplay_hub_theme.h"
#include "esp_native_gameplay_hub_touch_ui.h"
#include "esp_native_gameplay_player_death.h"
#include "esp_native_gameplay_player_state.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_load_save_ui.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_end_mission.h"
#include "esp_player_fresh_map_state.h"
#include "esp_map_level_exit_stats.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_entity_def_type_catalog.h"
#endif

#define DEATH_FALL_MS 750U
#define DEATH_MENU_READY_MS 3000U
#define DEATH_FRAME_MIN_MS 50U
#define DEATH_VIEWPORT_Y 20U
#define DEATH_VIEWPORT_HEIGHT 80U
#define DEATH_VIEWPORT_WIDTH 160U
#define DEATH_SCREEN_HEIGHT 120U

#define DEATH_MENU_LOAD 1U
#define DEATH_MENU_JUNCTION 2U
#define DEATH_MENU_RETRY 3U
#define DEATH_MENU_MAIN 4U

#define DEATH_MENU_LEFT 10
#define DEATH_MENU_RIGHT 149
#define DEATH_MENU_ROW0_TOP 33
#define DEATH_MENU_ROW_HEIGHT 19
#define DEATH_MENU_ROW_GAP 2

typedef struct EspNativeGameplayPlayerDeathState_s {
    uint32_t sequence;
    uint32_t startedMs;
    uint32_t lastFrameMs;
    uint16_t tileIndex;
    uint16_t framesPresented;
    int16_t lastViewZ;
    uint8_t active;
    uint8_t phase;
    uint8_t deathRand;
    uint8_t lastFade;
    uint8_t menuPainted;
    uint8_t loadAvailable;
    uint8_t pendingAction;
    uint8_t menuTaps;
    uint8_t routeQueued;
    uint8_t junctionConfirm;
    uint8_t preDeathCaptured;
    EspNativeGameplayPlayerState preDeathPlayer;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    uint8_t graphical;
    uint8_t reservedBarrelCause;
    char report[9][13];
#endif
} EspNativeGameplayPlayerDeathState;

static EspNativeGameplayPlayerDeathState deathState;
/* Recovery baseline (52 B); only captured at fresh WORLD admission.
 * A loaded session may have no trusted historical baseline. */
static EspNativeGameplayPlayerState entryPlayer;
static uint8_t entryMapId;
static uint8_t entryCaptured;
static uint16_t entryPose;
static uint32_t totalDeaths; /* campaign history, not rolled back by fresh-map recovery */

static int32_t legacyFallViewZ(uint32_t elapsed) {
    int64_t scaled;
    int32_t viewZ;
    if (elapsed >= DEATH_FALL_MS) elapsed = DEATH_FALL_MS - 1U;
    scaled = (((int64_t)elapsed << 16) / 192000LL);
    viewZ = 36 - (int32_t)((8192LL * scaled) >> 16);
    if (viewZ < 0) viewZ = 0;
    if (viewZ > 64) viewZ = 64;
    return viewZ;
}

static uint8_t legacyFadeCap(uint32_t fadeElapsed) {
    int64_t scaled;
    int32_t fade;
    if (fadeElapsed >= DEATH_MENU_READY_MS - DEATH_FALL_MS) return 0U;
    scaled = (((int64_t)fadeElapsed << 16) / 576000LL);
    fade = 255 - (int32_t)((65280LL * scaled) >> 16);
    if (fade < 0) fade = 0;
    if (fade > 255) fade = 255;
    return (uint8_t)fade;
}

static int fadeViewport(uint8_t fade) {
    uint16_t* framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    size_t expected =
        (size_t)DEATH_VIEWPORT_WIDTH * 120U * sizeof(uint16_t);
    uint32_t y;
    uint16_t rCap = (uint16_t)(fade >> 3);
    uint16_t gCap = (uint16_t)(fade >> 2);
    uint16_t bCap = (uint16_t)(fade >> 3);

    if (framebuffer == NULL ||
        Esp32PlatformVideo_framebufferSizeBytes() != expected) return 0;

    for (y = 0U; y < DEATH_VIEWPORT_HEIGHT; ++y) {
        uint16_t* row =
            framebuffer + (DEATH_VIEWPORT_Y + y) * DEATH_VIEWPORT_WIDTH;
        uint32_t x;
        for (x = 0U; x < DEATH_VIEWPORT_WIDTH; ++x) {
            uint16_t c = row[x];
            uint16_t r = (uint16_t)((c >> 11) & 0x1fU);
            uint16_t g = (uint16_t)((c >> 5) & 0x3fU);
            uint16_t b = (uint16_t)(c & 0x1fU);
            if (r > rCap) r = rCap;
            if (g > gCap) g = gCap;
            if (b > bCap) b = bCap;
            row[x] = (uint16_t)((r << 11) | (g << 5) | b);
        }
    }
    return 1;
}

static void fillRect(uint16_t* fb, int left, int top, int right, int bottom,
                     uint16_t color) {
    int x;
    int y;
    if (fb == NULL) return;
    for (y = top; y <= bottom; ++y) {
        if (y < 0 || y >= (int)DEATH_SCREEN_HEIGHT) continue;
        for (x = left; x <= right; ++x) {
            if (x < 0 || x >= (int)DEATH_VIEWPORT_WIDTH) continue;
            fb[y * DEATH_VIEWPORT_WIDTH + x] = color;
        }
    }
}

static void drawRect(uint16_t* fb, int left, int top, int right, int bottom,
                     uint16_t color) {
    int x;
    int y;
    if (fb == NULL) return;
    for (x = left; x <= right; ++x) {
        if (x < 0 || x >= (int)DEATH_VIEWPORT_WIDTH) continue;
        if (top >= 0 && top < (int)DEATH_SCREEN_HEIGHT)
            fb[top * DEATH_VIEWPORT_WIDTH + x] = color;
        if (bottom >= 0 && bottom < (int)DEATH_SCREEN_HEIGHT)
            fb[bottom * DEATH_VIEWPORT_WIDTH + x] = color;
    }
    for (y = top; y <= bottom; ++y) {
        if (y < 0 || y >= (int)DEATH_SCREEN_HEIGHT) continue;
        if (left >= 0 && left < (int)DEATH_VIEWPORT_WIDTH)
            fb[y * DEATH_VIEWPORT_WIDTH + left] = color;
        if (right >= 0 && right < (int)DEATH_VIEWPORT_WIDTH)
            fb[y * DEATH_VIEWPORT_WIDTH + right] = color;
    }
}

static int menuRowForY(int y) {
    int row;
    for (row = 0; row < 4; ++row) {
        int top = DEATH_MENU_ROW0_TOP +
                  row * (DEATH_MENU_ROW_HEIGHT + DEATH_MENU_ROW_GAP);
        int bottom = top + DEATH_MENU_ROW_HEIGHT - 1;
        if (y >= top && y <= bottom) return row + 1;
    }
    return 0;
}

static int paintClassicDeathMenu(void) {
    uint16_t* fb = (uint16_t*)Esp32PlatformVideo_framebuffer();
    const size_t expected =
        (size_t)DEATH_VIEWPORT_WIDTH * DEATH_SCREEN_HEIGHT * sizeof(uint16_t);
    static const char* const labels[4] = {
        "LOAD GAME", "GO TO JUNCTION", "RETRY SECTOR", "MAIN MENU"
    };
    int row;

    if (fb == NULL ||
        Esp32PlatformVideo_framebufferSizeBytes() != expected) return 0;

    /* One opaque 160x120 owner: the dying framebuffer must not leak through.
     * Chassis geometry/colors match MENU_MAIN and the PR #251 LOADING card. */
    fillRect(fb, 0, 0, 159, 119, ESP_HUB_COLOR_BLACK);
    fillRect(fb, 3, 3, 156, 116, ESP_HUB_COLOR_BG);
    drawRect(fb, 3, 3, 156, 116, ESP_HUB_COLOR_STEEL_DARK);
    /* Non-interactive hazard stencil: same gunmetal/copper vocabulary as
     * the industrial action plates, but NO raised rectangle, bevel, border
     * or filled card. The lettering is printed directly on the console
     * bulkhead, with symmetric diagonal caution hatches and open-ended
     * steel rules. That visual distinction matters on a touch display. */
    fillRect(fb, 15, 7, 45, 7, ESP_HUB_COLOR_STEEL);
    fillRect(fb, 114, 7, 144, 7, ESP_HUB_COLOR_STEEL);
    {
        int stripe;
        for (stripe = 0; stripe < 3; ++stripe) {
            const uint16_t tone = stripe == 1 ? 0x632bU : 0xd344U;
            int y;
            for (y = 10; y <= 23; ++y) {
                const int x = 14 + stripe * 8 + (y - 10) / 4;
                fillRect(fb, x, y, x + 1, y, tone);
                fillRect(fb, 158 - x, y, 159 - x, y, tone);
            }
        }
    }
    fillRect(fb, 47, 27, 112, 27, EspMainMenuSkin_uiAccentDim());
    fillRect(fb, 73, 27, 86, 27, ESP_HUB_COLOR_RED);
    EspNativeGameplayHubTouchUi_drawCrispText(
        fb, "YOU DIED", 80, 11, ESP_HUB_COLOR_RED);
    EspNativeGameplayHubTouchUi_drawMiniText(
        fb, "MISSION FAILED", 80, 20, EspMainMenuSkin_uiInk());

    for (row = 0; row < 4; ++row) {
        const int top = DEATH_MENU_ROW0_TOP +
            row * (DEATH_MENU_ROW_HEIGHT + DEATH_MENU_ROW_GAP);
        const int bottom = top + DEATH_MENU_ROW_HEIGHT - 1;
        const int enabled =
            (row == 0 && deathState.loadAvailable != 0U) ||
            (row == 1 && entryMapId != ESP_MAP_ID_INTRO &&
             entryCaptured != 0U) ||
            (row == 2 && entryCaptured != 0U && entryPose != 0U) || row == 3;

        /* First JUNCTION tap in late sectors must remain visible after
         * removing the crowded second-line hint. Confirm uses the shared
         * pressed industrial palette and replaces the single action face. */
        const int confirming = row == 1 && deathState.junctionConfirm != 0U;
        if (!EspMainMenuSkin_paintPlate(
                fb, DEATH_VIEWPORT_WIDTH, DEATH_VIEWPORT_WIDTH,
                DEATH_SCREEN_HEIGHT, DEATH_MENU_LEFT, top,
                DEATH_MENU_RIGHT, bottom,
                confirming ? ESP_MAIN_MENU_SKIN_CONFIRM :
                             ESP_MAIN_MENU_SKIN_IDLE))
            return 0;
        /* The 19px plate has room for ONE 5x7 face, not stacked 5x7 +
         * 3x5 captions: their pixels otherwise collide with the copper
         * seams at top+3 and bottom-3. Keep the glyph wholly in the
         * dark inset (top+6..12), without changing finger hitboxes. */
        EspNativeGameplayHubTouchUi_drawCrispText(
            fb, confirming ? "CONFIRM JUNCTION" : labels[row],
            80, top + 6,
            enabled ? (confirming ? 0xffffU : EspMainMenuSkin_uiInk()) : 0x9cd3U);
    }
    return Esp32PlatformVideo_present();
}

#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
/* The reserved-RNG death API is exclusively the barrel transaction's
 * admission boundary. Direct monster deaths must have the exact committed
 * retaliation witness, never a speculative probe or last nonlethal hit.
 * Name lookup is optional and may only use verified map-flash backing. */
static void captureDeathCause(void) {
    unsigned cause=ESP_PLAYER_DEATH_CAUSE_UNKNOWN;
    uint16_t sprite=0xffffU, tile=0xffffU;
    char name[17]={0};
    if(deathState.reservedBarrelCause){
        cause=ESP_PLAYER_DEATH_CAUSE_BARREL;
    }else{
        const EspNativeGameplayMonsterRetaliationView* ret=EspNativeGameplayMonsterRetaliation_view();
        const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
        if(ret&&monsters&&ret->active&&ret->lethalCommitted==1U&&
           ret->lastResolvedProbe==deathState.sequence&&
           ret->observedAttackProbes==deathState.sequence&&
           ret->sourceArenaFNV1a==monsters->sourceArenaFNV1a&&
           ret->lastAttackerSpriteIndex!=0xffffU){
            const EspNativeGameplayMonsterRecord* killer=
                EspNativeGameplayMonsterState_find(ret->lastAttackerSpriteIndex);
            if(killer&&killer->alive&&killer->subtype<14U){
                cause=ESP_PLAYER_DEATH_CAUSE_MONSTER;
                sprite=killer->spriteIndex;
                tile=killer->defTile;
                if(EspAssetPack_isMapFlashActive()&&!EspAssetPack_isOpen())
                    (void)EspEntityDefTypeCatalog_readName(tile,name,sizeof(name));
            }
        }
    }
    EspPlayerDeath_formatCause(cause,name,deathState.report[0],deathState.report[1]);
    printf("[DEATHCAUSE] SNAPSHOT seq=%u kind=%u sprite=%u defTile=%u line1=\"%s\" line2=\"%s\"\n",
           (unsigned)deathState.sequence,cause,(unsigned)sprite,(unsigned)tile,
           deathState.report[0],deathState.report[1]);
}
/* Snapshot only after the lethal transaction has committed, before the
 * fade/selector/route can destroy the current world. No completion commit. */
static void captureDeathReport(const EspPlayerViewState* view,uint32_t now,
                               const EspNativeGameplayPlayerState* player){
    EspPlayerLevelProgress progress;
    EspMapLevelExitStats stats;
    int i;
    for(i=0;i<9;++i)strcpy(deathState.report[i],"--");
    deathState.report[1][0]=0;
    deathState.report[3][0]=0;
    captureDeathCause();
    if(!view||!EspMapCatalog_isValidId(view->targetMapId))return;
    strcpy(deathState.report[2],EspPlayerDeath_locationLine(view->targetMapId,0));
    strcpy(deathState.report[3],EspPlayerDeath_locationLine(view->targetMapId,1));
    if(EspMapLevelExitStats_collect(view->gameplayLoadMapId,0,&stats)==ESP_MAP_LEVEL_EXIT_STATS_OK){
        snprintf(deathState.report[5],13,"%u",(unsigned)stats.monstersDead);
        snprintf(deathState.report[6],13,"%u/%u",(unsigned)stats.secretsFound,(unsigned)stats.secretsTotal);
        if(strlen(deathState.report[6])>7)strcpy(deathState.report[6],"--");
    }
    if(player&&EspPlayerFreshMap_snapshotProgress(now,&progress)&&progress.complete&&
       progress.targetMapId==view->targetMapId&&progress.xpBaseline<=player->xpGained){
        const unsigned long sec=progress.elapsedMs/1000U;
        snprintf(deathState.report[4],13,"%02lu:%02lu:%02lu",sec/3600U,(sec/60U)%60U,sec%60U);
        snprintf(deathState.report[8],13,"+%lu",(unsigned long)(player->xpGained-progress.xpBaseline));
        if(strlen(deathState.report[8])>7)strcpy(deathState.report[8],"--");
    }
}
#endif
static int paintDeathMenu(void){
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    deathState.graphical=0;
    /* One verified background for every catalog map. The footer preserves
     * the existing three/four-action distinction and confirmation policy. */
    if(EspMapCatalog_isValidId(entryMapId)){
        EspPlayerDeathReport report;
        int i;
        for(i=0;i<9;++i)report.lines[i]=deathState.report[i];
        report.loadEnabled=deathState.loadAvailable;
        report.retryEnabled=entryCaptured&&entryPose!=0U;
        report.mapId=entryMapId;
        report.junctionEnabled=entryMapId!=ESP_MAP_ID_INTRO&&entryCaptured;
        report.junctionConfirm=deathState.junctionConfirm;
        deathState.graphical=EspPlayerDeath_present(&report)?1U:0U;
        printf("[DEATHUI] REPORT mode=%s cause=%s location=%s time=%s enemies=%s secrets=%s itemsUsed=%s xp=%s load=%u retry=%u map=%u junction=%u confirm=%u\n",
               deathState.graphical?"physical":"classic",report.lines[0],report.lines[2],report.lines[4],
               report.lines[5],report.lines[6],report.lines[7],report.lines[8],
               (unsigned)report.loadEnabled,(unsigned)report.retryEnabled,
               (unsigned)report.mapId,(unsigned)report.junctionEnabled,(unsigned)report.junctionConfirm);
        if(deathState.graphical)return 1;
    }
#endif
    return paintClassicDeathMenu();
}

void EspNativeGameplayPlayerDeath_reset(void) {
    memset(&deathState, 0, sizeof(deathState));
    memset(&entryPlayer, 0, sizeof(entryPlayer));
    entryMapId = 0U;
    entryCaptured = 0U;
    entryPose = 0U;
}

void EspNativeGameplayPlayerDeath_resetCampaign(void) {
    EspNativeGameplayPlayerDeath_reset();
    totalDeaths = 0U;
}

uint32_t EspNativeGameplayPlayerDeath_count(void) { return totalDeaths; }

int EspNativeGameplayPlayerDeath_snapshotRecovery(uint8_t mapId, EspRecoveryCheckpoint* out) {
    if (!out || !EspMapCatalog_isValidId(mapId) ||
        (entryMapId != 0U && entryMapId != mapId)) return 0;
    memset(out, 0, sizeof(*out));
    out->mapId = mapId;
    out->deaths = totalDeaths;
    out->known = entryCaptured;
    out->pose = entryPose;
    if (entryCaptured) out->entry = entryPlayer;
    return EspRecoveryCheckpoint_valid(out, mapId);
}

int EspNativeGameplayPlayerDeath_restoreRecovery(uint8_t mapId, const EspRecoveryCheckpoint* in) {
    if (!EspMapCatalog_isValidId(mapId) || !EspRecoveryCheckpoint_valid(in, mapId) ||
        deathState.active) return 0;
    entryMapId = mapId;
    entryCaptured = in->known;
    entryPose = in->pose;
    entryPlayer = in->entry;
    totalDeaths = in->deaths;
    return 1;
}

/* A resumed SAVE can include gains from a partially consumed world. It is
 * not safe to pair that player state with a rebuilt world. Record the map
 * identity for the death menu, but leave fresh-world recovery unavailable
 * until a genuine fresh entry or a validated historical baseline exists. */
int EspNativeGameplayPlayerDeath_captureEntry(int resumed) {
    const EspPlayerViewState* view = EspPlayerView_view();
    if (deathState.active || view == NULL || view->active != 1U ||
        !EspMapCatalog_isValidId(view->targetMapId) ||
        view->viewX != view->destX || view->viewY != view->destY ||
        view->viewAngle != view->destAngle) return 0;
    if (entryMapId != 0U) return entryMapId == view->targetMapId;
    if (!resumed) {
        entryPose=EspRecoveryPose_encode(view->viewX,view->viewY,view->viewAngle);
        if (!entryPose) return 0;
    }
    if (!resumed &&
        (!EspNativeGameplayPlayerState_snapshot(&entryPlayer) ||
         (entryPlayer.param1 & 0xffU) == 0U)) return 0;
    entryMapId = view->targetMapId;
    entryCaptured = resumed ? 0U : 1U;
    if (entryCaptured) {
        printf("[DEATHROUTE] ENTRY map=%u playerFNV=%08x bytes=%u pose=%04x source=fresh-native-session-frame\n",
               (unsigned int)entryMapId,
               (unsigned int)EspNativeGameplayPlayerState_fingerprint(),
               (unsigned int)sizeof(entryPlayer),(unsigned)entryPose);
    } else {
        printf("[DEATHROUTE] ENTRY map=%u provenance=unknown source=manual-load freshWorldRecovery=no\n",
               (unsigned int)entryMapId);
    }
    return 1;
}

void EspNativeGameplayPlayerDeath_cancelQueuedRoute(void) {
    if (!deathState.routeQueued ||
        deathState.phase != ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY)
        return;
    deathState.routeQueued = 0U;
    deathState.junctionConfirm = 0U;
    deathState.menuPainted = paintDeathMenu() ? 1U : 0U;
    printf("[DEATHROUTE] RETURN menu=death painted=%u sourceWorld=unchanged\n",
           (unsigned int)deathState.menuPainted);
}

int EspNativeGameplayPlayerDeath_isActive(void) {
    return deathState.active != 0U;
}

int EspNativeGameplayPlayerDeath_isMenuReady(void) {
    return deathState.active != 0U &&
           deathState.phase == ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY;
}

static int handleDeathTap(int logicalX,int logicalY,int physicalX,int physicalY) {
    int action;
    if (!EspNativeGameplayPlayerDeath_isMenuReady() ||
        deathState.menuPainted == 0U ||
        deathState.pendingAction != 0U || deathState.routeQueued != 0U) {
        return 0;
    }
    if (EspNativeGameplaySave_mainSelectorActive()) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
        // The shared selector owns its actual physical art/fallback hitboxes.
        const int result = EspNativeGameplaySave_mainSelectorTapPhysical(physicalX, physicalY);
        printf("[DEATHMENU] SLOT-TOUCH x=%d y=%d result=%d\n",physicalX,physicalY,result);
#else
        const int result = EspNativeGameplaySave_mainSelectorTap(logicalX, logicalY);
#endif
        if (result == -1) {
            if (!paintDeathMenu()) return 0;
            printf("[DEATHMENU] SLOT-BACK return=death-menu\n");
        } else if (result == 1) {
            deathState.pendingAction = DEATH_MENU_LOAD;
        }
        return 1;
    }
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(deathState.graphical){
        action=EspPlayerDeath_hitPhysical(physicalX,physicalY,entryMapId);
        printf("[DEATHUI] TOUCH x=%d y=%d action=%d\n",physicalX,physicalY,action);
    }else
#else
    (void)physicalX;(void)physicalY;
#endif
    {
        if (logicalX < DEATH_MENU_LEFT || logicalX > DEATH_MENU_RIGHT) return 0;
        action = menuRowForY(logicalY);
    }
    if (action == 0) return 0;
    if ((action == DEATH_MENU_LOAD && !deathState.loadAvailable) ||
        (action == DEATH_MENU_JUNCTION &&
         (entryMapId == ESP_MAP_ID_INTRO ||
          !entryCaptured)) ||
        (action == DEATH_MENU_RETRY && (!entryCaptured || !entryPose))) return 0;
    if (action != DEATH_MENU_JUNCTION) deathState.junctionConfirm = 0U;
    deathState.pendingAction = (uint8_t)action;
    if (deathState.menuTaps != UINT8_MAX) ++deathState.menuTaps;
    printf("[DEATHMENU] TAP n=%u logical=%d,%d action=%u route=%s queued=yes\n",
           (unsigned int)deathState.menuTaps,
           logicalX,
           logicalY,
           (unsigned int)deathState.pendingAction,
           action == DEATH_MENU_LOAD ? "LOAD" :
           action == DEATH_MENU_JUNCTION ? "JUNCTION" :
           action == DEATH_MENU_RETRY ? "RETRY" : "MAIN");
    return 1;
}

int EspNativeGameplayPlayerDeath_handleTap(int logicalX,int logicalY){
    return handleDeathTap(logicalX,logicalY,logicalX*2,logicalY*2);
}
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
int EspNativeGameplayPlayerDeath_handlePhysicalTap(int x,int y){
    if(x<0||x>=320||y<0||y>=240)return 0;
    return handleDeathTap(x/2,y/2,x,y);
}
#endif

static int armDeath(struct DoomRPG_s* doomRpgBase,
                    uint32_t sequence, uint16_t tileIndex,
                    int useReservedRand, uint8_t reservedRand) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* view = EspPlayerView_view();
    const EspNativeGameplayPlayerState* player;
    const EspNativeGameplayHudState* hud;
    EspNativeGameplayPlayerState playerBefore;
    EspNativeGameplayHudStats hudStats;
    uint16_t weaponsBefore = 0U;
    uint8_t weaponBefore = 0U;
    uint32_t fnvBefore;
    uint32_t fnvAfter;

    if (deathState.active != 0U || doomRpg == NULL ||
        EspNativeRootOwners_live()->render == NULL || view == NULL || view->active != 1U ||
        view->viewX != view->destX || view->viewY != view->destY ||
        view->viewAngle != view->destAngle || (view->viewAngle & 63) != 0 ||
        view->viewZ != 36 ||
        !EspNativeGameplayPlayerState_snapshot(&playerBefore)) return 0;

    player = EspNativeGameplayPlayerState_view();
    if (player == NULL || (player->param1 & 0xffU) != 0U) return 0;

    fnvBefore = EspNativeGameplayPlayerState_fingerprint();
    if (!EspNativeGameplayPlayerState_enterDeath(
            &weaponsBefore, &weaponBefore)) return 0;

    hud = EspNativeGameplayHud_view();
    memset(&hudStats, 0, sizeof(hudStats));
    /*
     * Death has already cleared weapons and selected weapon in PlayerState.
     * Never repaint the retained map-entry HUD: after a weapon-grid change
     * it would resurrect stale HP/weapon/ammo across the entire death fall.
     *
     * AUTOMAP owns every pixel while it remains active, including the lethal
     * raw-present from monster retaliation and the fall/fade frames. Do not
     * write even a correct world HUD into that full-screen modal. The death
     * menu replaces the whole screen when its own owner becomes ready.
     */
    if (hud == NULL || hud->active != 1U || hud->painted != 1U ||
        (!EspNativeResidentGameplay_isAutomapActive() &&
         EspNativeGameplayHud_repaintLive(
             hud, EspNativeGameplayPlayerState_view(),
             (uint8_t)view->viewAngle, &hudStats) !=
                 ESP_NATIVE_GAMEPLAY_HUD_OK)) {
        (void)EspNativeGameplayPlayerState_restore(&playerBefore);
        printf("[PLAYERDEATH] ARM-DEFER seq=%u tile=%u reason=hud-live-repaint playerRollback=yes rngConsumed=0 active=no\n",
               (unsigned int)sequence, (unsigned int)tileIndex);
        return 0;
    }

    fnvAfter = EspNativeGameplayPlayerState_fingerprint();
    memset(&deathState, 0, sizeof(deathState));
    deathState.sequence = sequence;
    deathState.tileIndex = tileIndex;
    deathState.startedMs = DoomRPG_GetUpTimeMS();
    deathState.lastFrameMs = deathState.startedMs;
    deathState.lastViewZ = 36;
    deathState.lastFade = 255U;
    deathState.deathRand = useReservedRand
        ? reservedRand : DoomRPG_randNextByte(EspNativeProcessRng_live());
    deathState.preDeathPlayer = playerBefore;
    deathState.preDeathCaptured = 1U;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    deathState.reservedBarrelCause = useReservedRand ? 1U : 0U;
#endif
    deathState.phase = ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_FALL;
    deathState.active = 1U;
    if (totalDeaths != UINT32_MAX) ++totalDeaths;
    printf("[DEATHCOUNT] COMMIT total=%lu\n", (unsigned long)totalDeaths);

    printf("[PLAYERDEATH] ARM seq=%u tile=%u playerFNV=%08x->%08x hp=0 weapons=%04x->0000 weapon=%u->0 rngByte=%u deathSound=%u-deferred shake=350/5-deferred viewZ=36 fallMs=750 fadeMs=750..3000 menu=deferred input=blocked hudPixels=%u ownerBytes=%u\n",
           (unsigned int)sequence, (unsigned int)tileIndex,
           (unsigned int)fnvBefore, (unsigned int)fnvAfter,
           (unsigned int)weaponsBefore, (unsigned int)weaponBefore,
           (unsigned int)deathState.deathRand,
           (unsigned int)((deathState.deathRand & 1U) ? 5058U : 5059U),
           (unsigned int)hudStats.pixelsWritten,
           (unsigned int)sizeof(deathState));
    return 1;
}

int EspNativeGameplayPlayerDeath_arm(struct DoomRPG_s* doomRpgBase,
                                     uint32_t sequence,
                                     uint16_t tileIndex) {
    return armDeath(doomRpgBase, sequence, tileIndex, 0, 0U);
}

int EspNativeGameplayPlayerDeath_armWithReservedRand(
    struct DoomRPG_s* doomRpgBase, uint32_t sequence,
    uint16_t tileIndex, uint8_t reservedDeathRand) {
    return armDeath(doomRpgBase, sequence, tileIndex,
                    1, reservedDeathRand);
}

int EspNativeGameplayPlayerDeath_service(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* view;
    uint32_t now;
    uint32_t elapsed;

    if (deathState.active == 0U) return 1;
    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL) return 0;
    if (deathState.phase == ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY) {
        uint8_t action = deathState.pendingAction;
        if (action == 0U) return 1;
        deathState.pendingAction = 0U;

        if (action == DEATH_MENU_LOAD) {
            if (deathState.loadAvailable == 0U) {
                printf("[DEATHMENU] DEFER action=LOAD reason=no-readable-checkpoint mutation=no sessionReplace=no\n");
                return 1;
            }
            if (!EspNativeGameplaySave_mainSelectorActive()) {
                (void)EspNativeGameplaySave_mainSelectorBegin();
                printf("[DEATHMENU] SLOT-OPEN slots=%u choice=required\n",(unsigned)ESP_LOAD_SAVE_SLOTS);
                return 1;
            }
            if (!EspNativeGameplaySave_mainSelectorReady()) return 1;
            printf("[DEATHMENU] DISPATCH action=LOAD slot=confirmed sessionReplace=checkpoint-native input=blocked-until-reset\n");
            if (!EspNativeGameplaySave_loadCheckpoint()) {
                printf("[DEATHMENU] FAILED action=LOAD checkpointRestore=no state=fail-closed\n");
                return 0;
            }
            EspNativeGameplaySave_mainSelectorFinish();
            printf("[DEATHMENU] TRANSITION action=LOAD result=session-replaced ownerReset=checkpoint-load\n");
            return 1;
        }

        if (action == DEATH_MENU_RETRY) {
            if (entryCaptured && entryMapId != 0U && entryPose != 0U &&
                EspNativeStartup_queueDeathRoute(entryMapId, &entryPlayer, entryPose)) {
                deathState.routeQueued = 1U;
                printf("[DEATHMENU] DISPATCH action=RETRY target=%u route=PAK-fresh-map player=entry-snapshot saveWrite=no\n",
                       (unsigned int)entryMapId);
            } else {
                printf("[DEATHMENU] REFUSED action=RETRY reason=no-safe-native-entry menu=retained\n");
                if (!paintDeathMenu()) return 0;
            }
            return 1;
        }
        if (action == DEATH_MENU_JUNCTION) {
            const uint8_t sourceMap = entryMapId;
            if (sourceMap == ESP_MAP_ID_INTRO ||
                !entryCaptured) return 1;
            /* Legacy after the destroyed Junction asks for confirmation
             * before returning to normal Junction. Keep the native contract
             * visible without importing desktop MenuSystem states. */
            if (sourceMap >= 10U && !deathState.junctionConfirm) {
                deathState.junctionConfirm = 1U;
                if (!paintDeathMenu()) return 0;
                printf("[DEATHMENU] CONFIRM action=JUNCTION source=%u tap-again=yes\n",
                       (unsigned int)sourceMap);
                return 1;
            }
            if (EspNativeStartup_queueDeathRoute(
                    ESP_MAP_ID_JUNCTION, &entryPlayer, 0U)) {
                deathState.routeQueued = 1U;
                printf("[DEATHMENU] DISPATCH action=JUNCTION target=%u route=PAK-fresh-map player=entry-snapshot saveWrite=no\n",
                       (unsigned int)ESP_MAP_ID_JUNCTION);
            } else {
                printf("[DEATHMENU] REFUSED action=JUNCTION reason=unsafe-native-entry menu=retained\n");
            }
            return 1;
        }
        if (action == DEATH_MENU_MAIN) {
            if (EspNativeResidentGameplay_requestExitToMenuFromDeath()) {
                printf("[DEATHMENU] DISPATCH action=MAIN route=native-outer-loop checkpoint=unchanged\n");
                return 1;
            }
            printf("[DEATHMENU] REFUSED action=MAIN reason=unsafe-teardown-boundary menu=retained\n");
            return paintDeathMenu();
        }

    }

    now = DoomRPG_GetUpTimeMS();
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(deathState.report[0][0]==0)
        captureDeathReport(EspPlayerView_view(),deathState.startedMs,&deathState.preDeathPlayer);
#endif
    elapsed = now - deathState.startedMs;

    if (elapsed >= DEATH_MENU_READY_MS) {
        if (deathState.lastFade != 0U) {
            if (!fadeViewport(0U) || !Esp32PlatformVideo_present()) return 0;
            deathState.lastFade = 0U;
            ++deathState.framesPresented;
        }
        deathState.loadAvailable =
            EspNativeGameplaySave_hasReadableCheckpoint() ? 1U : 0U;
        deathState.phase = ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_MENU_READY;
        if (!paintDeathMenu()) return 0;
        deathState.menuPainted = 1U;
        ++deathState.framesPresented;
        printf("[PLAYERDEATH] READY seq=%u tile=%u elapsedMs=%u phase=death-menu-ready viewZ=%d fade=0 frames=%u input=death-menu load=%s routes=LOAD+JUNCTION+RETRY+MAIN-native menuOwner=native\n",
               (unsigned int)deathState.sequence,
               (unsigned int)deathState.tileIndex,
               (unsigned int)elapsed,
               (int)deathState.lastViewZ,
               (unsigned int)deathState.framesPresented,
               deathState.loadAvailable ? "available" : "missing");
        return 1;
    }

    if (now - deathState.lastFrameMs < DEATH_FRAME_MIN_MS) return 1;
    deathState.lastFrameMs = now;

    if (elapsed < DEATH_FALL_MS) {
        int32_t targetViewZ = legacyFallViewZ(elapsed);
        EspNativeGameplayFrameStats frame;
        view = EspPlayerView_view();
        if (view == NULL || view->viewZ != deathState.lastViewZ) return 0;
        if (targetViewZ == deathState.lastViewZ) return 1;
        if (!EspPlayerView_commitDeathViewZ(deathState.lastViewZ,
                                            targetViewZ)) return 0;
        memset(&frame, 0, sizeof(frame));
        if (!EspNativeGameplayFrame_renderTurn(
                EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, &frame)) return 0;
        deathState.lastViewZ = (int16_t)targetViewZ;
        ++deathState.framesPresented;
        DRPG_LOGD("[PLAYERDEATH] FALL seq=%u elapsedMs=%u viewZ=%d frame=%08x presented=%u\n",
                  (unsigned int)deathState.sequence, (unsigned int)elapsed,
                  (int)targetViewZ, (unsigned int)frame.frameAfterFNV,
                  (unsigned int)frame.finalPresented);
        return 1;
    }

    if (deathState.phase != ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_FADE) {
        deathState.phase = ESP_NATIVE_GAMEPLAY_PLAYER_DEATH_FADE;
        printf("[PLAYERDEATH] PHASE seq=%u elapsedMs=%u fall=complete viewZ=%d fade=begin input=blocked\n",
               (unsigned int)deathState.sequence, (unsigned int)elapsed,
               (int)deathState.lastViewZ);
    }

    {
        uint8_t fade = legacyFadeCap(elapsed - DEATH_FALL_MS);
        if (fade < deathState.lastFade) {
            if (!fadeViewport(fade) || !Esp32PlatformVideo_present()) return 0;
            deathState.lastFade = fade;
            ++deathState.framesPresented;
            DRPG_LOGT("[PLAYERDEATH] FADE seq=%u elapsedMs=%u cap=%u frames=%u\n",
                      (unsigned int)deathState.sequence,
                      (unsigned int)elapsed, (unsigned int)fade,
                      (unsigned int)deathState.framesPresented);
        }
    }
    return 1;
}
