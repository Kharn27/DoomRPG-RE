#if !defined(DOOMRPG_ESP32) || defined(DOOMRPG_ESP32_GEOMETRY_ORACLE)
#include <SDL.h>
#endif
#include "esp_native_root_state.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "DoomRPG.h"
#include "Render.h"

#include <esp_heap_caps.h>
#include <esp_system.h>

#include "doomrpg_log.h"
#include "esp_asset_pack.h"
#include "esp_audio_entrance_music.h" /* LOAD-L1: after full loading, before gameplay present */
#include "esp_audio_loading_route.h"
#include "esp_native_audio_intent.h" /* SOUND OFF never scans PAK before first frame */
#include "esp_native_sfx_probe.h" /* drain one-shot PAK metadata before music starts */
#include "esp_map_sprite_topology.h"
#include "esp_map_runtime.h"
#include "esp_native_subtype10_world.h"
#include "esp_native_subtype7_owner.h"
#include "esp_native_subtype7_world.h"
#include "esp_native_first_frame.h"
#include "esp_native_gameplay_action_engine.h"
#include "esp_native_gameplay_monster_combat.h"
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_frame.h"
#include "esp_native_gameplay_hud.h"
#include "esp_native_gameplay_gib_fx.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_active_sequence.h"
#include "esp_native_gameplay_monster_attack_visual.h"
#include "esp_native_gameplay_monster_retaliation.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_gameplay_monster_movement_probe.h"
#include "esp_native_gameplay_monster_drop.h"
#include "esp_native_gameplay_monster_position.h"
#include "esp_native_gameplay_monster_movement_publish.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_monster_projectile204_contract.h"
#include "esp_native_gameplay_session.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_native_gameplay_status_message.h"
#include "esp_native_gameplay_note_prefix.h"
#include "esp_native_rng_replay_guard.h"
#include "esp_native_gameplay_transition.h"
#include "esp_native_graphics_catalog.h"
#include "esp_native_resident_gameplay.h"
#include "esp_native_transition_presentation.h"
#include "esp_player_view_state.h"
#include "platform_video_c_bridge.h"
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
#include "platform_video_config.h"
#include "esp_native_gameplay_frame_hd.h"
#include "esp_native_gameplay_player_resources.h"
#include "esp_map_catalog.h"
#include "esp_map_runtime.h"
#include "esp_res60_layout.h"
#include "esp_res60_world_probe.h"
#include "esp_native_font_sd.h"
#if !defined(DOOMRPG_RES60_TEST_RUNNER) || !DOOMRPG_RES60_TEST_RUNNER
#error "HD session prime requires the isolated RES60 runner"
#endif
#endif

#define SESSION_STAGE_IDLE 0U
#define SESSION_STAGE_FIRST_FRAME 1U
#define SESSION_STAGE_HUD 2U
#define SESSION_STAGE_DEPENDENCIES 3U
#define SESSION_STAGE_SMALL_BEGIN 4U
#define SESSION_STAGE_SMALL_COLD 5U
#define SESSION_STAGE_SMALL_WARM 6U
#define SESSION_STAGE_LARGE_BEGIN 7U
#define SESSION_STAGE_LARGE_LEARN 8U
#define SESSION_STAGE_LARGE_WARM 9U
#define SESSION_STAGE_GAMEPLAY 10U
#define SESSION_STAGE_ACTIVE 11U
#define SESSION_STAGE_HD_PRIMED 12U
#define SESSION_STAGE_HD_ACTIVATING 13U
#define SESSION_STAGE_FAILED 255U

/* Hardware-budget guardrails for this A/B only. They are deliberately
 * advisory, not gameplay gates or architectural invariants. DMA-capable memory
 * overlaps the 8-bit heap on ESP32, so these figures must never be summed with
 * the capability snapshots as if they were independent pools. */
#define RESIDENT_OWNER_MAIN_BASELINE_BYTES 21160U
#define RAM_AUDIO_I2S_DMA_RESERVE_BYTES (16U * 1024U)
#define RAM_AUDIO_BUFFER_RESERVE_BYTES (8U * 1024U)
#define RAM_GENERAL_HEADROOM_RESERVE_BYTES (32U * 1024U)
#define RAM_TOTAL_8BIT_RESERVE_BYTES \
    (RAM_AUDIO_I2S_DMA_RESERVE_BYTES + RAM_AUDIO_BUFFER_RESERVE_BYTES + \
     RAM_GENERAL_HEADROOM_RESERVE_BYTES)
#define RAM_LARGEST_8BIT_TARGET_BYTES (16U * 1024U)
#define RAM_LARGEST_DMA_TARGET_BYTES (8U * 1024U)

typedef struct EspRamBudgetSnapshot_s {
    uint32_t heapFree;
    uint32_t heap8Free;
    uint32_t largest8;
    uint32_t dmaFree;
    uint32_t largestDma;
} EspRamBudgetSnapshot;

typedef struct EspNativeGameplaySessionState_s {
    EspNativeGameplaySessionConfig config;
    EspRamBudgetSnapshot gameplayBudgetBefore;
    uint8_t configured;
    uint8_t stage;
    uint8_t failed;
    uint8_t gameplayBudgetStarted;
    uint8_t checkpointResume;
    uint8_t historyAdmitted;
    uint8_t historyObservedCount;
    uint8_t historyRejectedCount; /* count + 1; zero means no refusal */
} EspNativeGameplaySessionState;

static EspNativeGameplaySessionState sessionState;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
/* One verified, pointer-free BSP inventory per session, not a second map.
 * Retained only by the isolated HD priming profile, not by Classic. */
static EspBspInventory hdInventory;
static uint32_t hdPrimeFNV;
static uint32_t hdPrimeBottom;
static uint8_t hdPrimeSdFont;
static uint32_t hdBandFNV(const uint16_t* fb, size_t first, size_t end) {
    uint32_t hash=2166136261U;
    for(size_t i=first;i<end;++i){
        hash=(hash^(uint8_t)fb[i])*16777619U;
        hash=(hash^(uint8_t)(fb[i]>>8U))*16777619U;
    }
    return hash;
}
_Static_assert(sizeof(EspBspInventory)<=512U,"bounded HD session source");
#endif

static uint32_t heap8(void) {
    return (uint32_t)heap_caps_get_free_size(MALLOC_CAP_8BIT);
}

static uint32_t largest8(void) {
    return (uint32_t)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
}

static EspRamBudgetSnapshot ramBudgetSnapshot(void) {
    EspRamBudgetSnapshot snapshot;
    snapshot.heapFree = (uint32_t)esp_get_free_heap_size();
    snapshot.heap8Free = heap8();
    snapshot.largest8 = largest8();
    snapshot.dmaFree = (uint32_t)heap_caps_get_free_size(MALLOC_CAP_DMA);
    snapshot.largestDma =
        (uint32_t)heap_caps_get_largest_free_block(MALLOC_CAP_DMA);
    return snapshot;
}

static uint32_t consumedBytes(uint32_t before, uint32_t after) {
    return before >= after ? before - after : 0U;
}

static uint32_t reserveMargin(uint32_t freeBytes, uint32_t reserveBytes) {
    return freeBytes >= reserveBytes ? freeBytes - reserveBytes : 0U;
}

static void printRamBudgetSnapshot(const char* label,
                                   const EspRamBudgetSnapshot* snapshot) {
    if (label == NULL || snapshot == NULL) return;
    printf("[RAMBUDGET] %s heap=%u heap8=%u largest8=%u dma=%u largestDMA=%u\n",
           label,
           (unsigned int)snapshot->heapFree,
           (unsigned int)snapshot->heap8Free,
           (unsigned int)snapshot->largest8,
           (unsigned int)snapshot->dmaFree,
           (unsigned int)snapshot->largestDma);
}

/* Both reset and failed session admission own this serialized boundary.
 * No subtype10 transaction is installed yet. Use the actual history identity,
 * not a possibly already retired immutable runtime or an inferred fresh map. */
static void retireSubtype10History(void) {
    const uint32_t arena = EspNativeSubtype10World_boundArena();
    if (arena != 0U && EspNativeSubtype10World_retire(arena)) {
        printf("[SUBTYPE10WORLD] RETIRE arena=%08x history=empty\n",
               (unsigned int)arena);
    }
}

static void failSessionAt(uint8_t stage, const char* reason) {
    retireSubtype10History();
    if (EspAssetPack_isOpen()) EspAssetPack_close();
    if (sessionState.checkpointResume != 0U &&
        EspNativeTransitionPresentation_isLoadingActive()) {
        EspNativeTransitionPresentation_abortLoading(
            reason != NULL ? reason : "checkpoint-session-failed");
    }
    sessionState.failed = 1U;
    sessionState.stage = SESSION_STAGE_FAILED;
    printf("[ENGINESESSION] FAILED stage=%u reason=%s resident=%u large=%u packOpen=%u\n",
           (unsigned int)stage,
           reason != NULL ? reason : "unknown",
           (unsigned int)EspAssetPack_isResident(),
           (unsigned int)EspAssetPack_isResidentLargeRangeEnabled(),
           (unsigned int)EspAssetPack_isOpen());
}

static void failSession(const char* reason) {
    failSessionAt(sessionState.stage, reason);
}

void EspNativeGameplaySession_failMonsterHistory(void) {
    if(!sessionState.configured||sessionState.failed)return;
    /* First action dispatch has not been admitted. Disarm the resident input
     * callback even when the initial world frame was already presented. */
    EspNativeResidentGameplay_reset();
    failSession("subtype10 world admission");
}

/* Import only the append-only visibility owner already published by the
 * running engine. This is a quiescent serialized boundary, not a render
 * callback; the cache avoids roster validation on every idle tick. Legacy
 * checkpoints deliberately keep unknown history. */
static void reconcileMonsterHistory(uint32_t arena,const EspNativeSubtype10World* bound) {
    if(!bound||!bound->lifecycle.orderKnown||!bound->lifecycle.drops.count)return;
    const uint16_t* observed=NULL;
    uint32_t count=0U;
    if(!EspNativeGameplayMonsterActivation_currentOrder(arena,&observed,&count)||
       count==sessionState.historyObservedCount||count>=UINT8_MAX||
       sessionState.historyRejectedCount==(uint8_t)(count+1U))return;
    const EspNativeSubtype10DeathOrigins* origins=EspNativeSubtype10World_quiescentDeathOrigins(arena);
    if(!origins)return; /* pending direct or radial combat: retry after closure */
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    if(!monsters||monsters->sourceArenaFNV1a!=arena||
       !EspNativeGameplayMonsterPosition_borrow(arena,&positions))return;
    EspNativeSubtype10LivingResult result=ESP_SUBTYPE10_LIVING_INVALID;
    if(count>sessionState.historyObservedCount)
        result=EspNativeSubtype10World_reconcileObserved(monsters,positions,origins,observed,count);
    if(result==ESP_SUBTYPE10_LIVING_INVALID){
        /* Refusal preserves the last proven history. No legacy input gate
         * or turn counter changes, and no repeated scan/log at this count. */
        sessionState.historyRejectedCount=(uint8_t)(count+1U);
        printf("[MONSTERHISTORY] ACTIVATE observed=%u result=REFUSED history=unchanged\n",
            (unsigned)count);
        return;
    }
    sessionState.historyObservedCount=(uint8_t)count;
    sessionState.historyRejectedCount=0U;
    if(result==ESP_SUBTYPE10_LIVING_COMMITTED)
        printf("[MONSTERHISTORY] ACTIVATE observed=%u result=COMMIT active=%u\n",
            (unsigned)count,(unsigned)bound->lifecycle.activeCount);
}

int EspNativeGameplaySession_admitMonsterHistory(void) {
    if(!sessionState.configured||sessionState.failed)return 0;
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    const EspMapSpriteTopologyView* topology=EspMapSpriteTopology_view();
    if(!runtime||!topology||!EspMapRuntime_isLoaded()||
       !EspMapSpriteTopology_isReady()||!runtime->arenaFNV1a||
       runtime->mapSpriteCount!=topology->spriteCount||
       (sessionState.stage!=SESSION_STAGE_GAMEPLAY&&
        sessionState.stage!=SESSION_STAGE_ACTIVE))goto reject;
    if(sessionState.historyAdmitted){
        const EspNativeSubtype10World* bound=EspNativeSubtype10World_view(runtime->arenaFNV1a);
        if(bound&&(sessionState.checkpointResume||bound->lifecycle.orderKnown==1U)){
            if(sessionState.stage==SESSION_STAGE_ACTIVE)
                reconcileMonsterHistory(runtime->arenaFNV1a,bound);
            return 1;
        }
        goto reject;
    }
    /* Legacy admission happened after checkpoint projection adoption. An
     * absent legacy owner is a contract failure, never a new fresh map. */
    if(sessionState.checkpointResume||EspNativeSubtype10World_boundArena())goto reject;
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    if(topology->enemyCount!=0U){
        if(!monsters||monsters->count!=topology->enemyCount)goto reject;
        positions=EspNativeGameplayMonsterPosition_view();
        if(!positions)goto reject;
    }
    const EspNativeSubtype10DeathOrigins* origins=
        EspNativeSubtype10World_freshDeathOrigins(runtime->arenaFNV1a);
    const uint16_t* activeSprites=NULL;
    uint32_t activeCount=0U;
    if(!origins||!EspNativeGameplayMonsterActivation_initialOrder(runtime->arenaFNV1a,
        &activeSprites,&activeCount)||
       !EspNativeSubtype10World_beginFreshMap(runtime->arenaFNV1a,topology->enemyCount,
        monsters,positions,origins,activeSprites,activeCount))goto reject;
    sessionState.historyAdmitted=1U;
    sessionState.historyObservedCount=(uint8_t)activeCount;
    printf("[SUBTYPE10WORLD] BEGIN source=fresh-map arena=%08x monsters=%u activePrefix=%u history=known\n",
           (unsigned int)runtime->arenaFNV1a,(unsigned int)topology->enemyCount,
           (unsigned int)activeCount);
    return 1;
reject:
    EspNativeGameplaySession_failMonsterHistory();
    return 0;
}

/* Admit map-owned history before the session publishes READY. The action
 * chain still authenticates the existing admission on subsequent ticks. */
static int prepareMonsterHistory(DoomRPG_t* doomRpg) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    if (topology == NULL || !EspMapSpriteTopology_isReady() ||
        (!sessionState.historyAdmitted && sessionState.checkpointResume) ||
        (!sessionState.historyAdmitted && topology->enemyCount != 0U &&
         !EspNativeGameplayMonsterState_ensure(doomRpg))) {
        EspNativeGameplaySession_failMonsterHistory();
        return 0;
    }
    return EspNativeGameplaySession_admitMonsterHistory();
}

static int settledView(const EspPlayerViewState* view) {
    return view != NULL && view->active == 1U &&
           view->viewAngle == view->destAngle &&
           (view->viewAngle & 63) == 0;
}

static void printPackFrame(const char* label,
                           const EspNativeGameplayFrameStats* frame,
                           const EspAssetPackResidentStats* pack) {
    if (label == NULL || frame == NULL || pack == NULL) return;
    printf("[ENGINECACHE] %s physical=%u/%uB entry=%uH/%uM range=%uH/%uM/%uS/%uB cache=%u/%uB entries=%u/%u large=%u time=%u/%u/%u/%u total=%u frame=%08x\n",
           label,
           (unsigned int)pack->physicalReads,
           (unsigned int)pack->physicalBytes,
           (unsigned int)pack->entryCacheHits,
           (unsigned int)pack->entryCacheMisses,
           (unsigned int)pack->rangeCacheHits,
           (unsigned int)pack->rangeCacheMisses,
           (unsigned int)pack->rangeCacheStores,
           (unsigned int)pack->rangeCacheBypasses,
           (unsigned int)pack->rangeCacheBytesUsed,
           (unsigned int)pack->rangeCacheCapacityBytes,
           (unsigned int)pack->rangeCacheEntries,
           (unsigned int)pack->rangeCacheEntryCapacity,
           (unsigned int)pack->largeRangeEntries,
           (unsigned int)frame->worldMicros,
           (unsigned int)frame->spriteMicros,
           (unsigned int)frame->hudMicros,
           (unsigned int)frame->presentMicros,
           (unsigned int)frame->totalMicros,
           (unsigned int)frame->frameAfterFNV);
}

static int renderCacheWitness(struct DoomRPG_s* doomRpgBase,
                              const EspPlayerViewState* view,
                              const char* label,
                              EspNativeGameplayFrameStats* outFrame,
                              EspAssetPackResidentStats* outPack) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL || !settledView(view) ||
        label == NULL || outFrame == NULL || outPack == NULL) {
        return 0;
    }
    memset(outFrame, 0, sizeof(*outFrame));
    memset(outPack, 0, sizeof(*outPack));
    EspAssetPack_residentResetStats();
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    {
        EspNativeGameplayFrameHDReport hd;
        if (!EspNativeGameplayFrame_primeSessionHD(&hdInventory,&hd) ||
            hd.finalPresented || hd.presentMicros || !hd.finalFNV ||
            !EspAssetPack_isResident() || EspAssetPack_isOpen() ||
            hd.rawFrameFNV!=0x8dad14a5U || hd.worldFNV!=0x3d3c7da5U ||
            hd.weaponWorldFNV!=0xc883cc79U) return 0;
        const uint16_t* fb=(const uint16_t*)Esp32PlatformVideo_framebuffer();
        const uint32_t top=hdBandFNV(fb,0,ESP_RES60_WORLD_Y*ESP_RES60_WIDTH);
        const uint32_t bottom=hdBandFNV(fb,ESP_RES60_HUD_BOTTOM_Y*ESP_RES60_WIDTH,
                                         Esp32PlatformVideo_framebufferSizeBytes()/sizeof(*fb));
        const uint8_t sdFont=!EspNativeFontSd_cydTestIdle();
        if (top!=0x40324299U || !bottom || !hd.totalMicros ||
            hd.hudStats.packReads!=72U ||
            (!sdFont && (bottom!=0xfad33665U || hd.finalFNV!=0x7ecd9cedU))) return 0;
        if (!hdPrimeFNV) {
            hdPrimeFNV=hd.finalFNV;
            hdPrimeBottom=bottom;
            hdPrimeSdFont=sdFont;
        }
        if (hdPrimeFNV!=hd.finalFNV || hdPrimeBottom!=bottom ||
            hdPrimeSdFont!=sdFont) return 0;
        outFrame->active=1U;
        outFrame->frameAfterFNV=hd.finalFNV;
        outFrame->totalMicros=hd.totalMicros;
        outFrame->hudPackReads=hd.hudStats.packReads;
        EspAssetPack_residentGetStats(outPack);
        printPackFrame(label,outFrame,outPack);
        if (outPack->physicalOpens || outPack->validationPasses ||
            !EspAssetPack_isMapFlashActive()) return 0;
        printf("[CYDTEST] RES60-PRIME-PHASE phase=%s raw=%08x world=%08x weapon=%08x top=%08x bottom=%08x final=%08x font=%s us=%u present=0 reads=%u hits=%u stores=%u entryHits=%u opens=%u validations=%u large=%u\n",
               label,(unsigned)hd.rawFrameFNV,(unsigned)hd.worldFNV,
               (unsigned)hd.weaponWorldFNV,(unsigned)top,(unsigned)bottom,
               (unsigned)hd.finalFNV,sdFont?"SD":"PAK",
               (unsigned)hd.totalMicros,(unsigned)outPack->physicalReads,
               (unsigned)outPack->rangeCacheHits,(unsigned)outPack->rangeCacheStores,
               (unsigned)outPack->entryCacheHits,(unsigned)outPack->physicalOpens,
               (unsigned)outPack->validationPasses,(unsigned)EspAssetPack_isResidentLargeRangeEnabled());
        return 1;
    }
#endif
    if (!EspNativeGameplayFrame_renderTurn(
            EspNativeRootOwners_live()->render, (uint8_t)view->viewAngle, outFrame)) {
        return 0;
    }
    EspAssetPack_residentGetStats(outPack);
    printPackFrame(label, outFrame, outPack);
    return outFrame->active && outFrame->finalPresented &&
           EspAssetPack_isResident() && !EspAssetPack_isOpen();
}

void EspNativeGameplaySession_reset(void) {
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspEntranceMusic_stopResidentWorker();
#endif
    /* These owners contain map-local presentation/runtime references and must
     * never survive a world handoff. In particular FORCE_MESSAGE stores an
     * EspMapStringRef into the source BSP; repainting it after CHANGEMAP would
     * interpret the old offset against the target BSP and fail the first
     * target-frame top-bar composition. ActionEngine also owns timed feedback,
     * framebufferFresh and transient sprite/weapon state tied to that world. */
    EspNativeGameplayMonsterCombat_actionReset();
    /*
     * An arena fingerprint identifies immutable map data, not a session
     * generation. A same-arena LOAD must discard in-flight probes, ordered
     * turn receipts, visual timers and movement transactions before the
     * checkpoint can restore spatial/activation owners. Never replay a
     * pending action from the old session into the restored player state.
     * MovementProbe_reset already composes position and movement owners.
     */
    EspNativeGameplayMonsterActiveSequence_reset();
    EspNativeGameplayMonsterAttackVisual_reset();
    EspNativeGameplayMonsterRetaliation_reset();
    EspNativeGameplayMonsterTurn_reset();
    EspNativeGameplayMonsterMovementProbe_reset();
    EspNativeGameplayMonsterActivation_reset();
    EspNativeGameplayMonsterDrop_reset();
    EspNativeSubtype7Owner_reset();
    EspNativeRngReplayGuard_reset();
    EspNativeGameplayStatusMessage_reset();
    EspNativeGameplayNotePrefix_reset();
    EspNativeResidentGameplay_reset();
    /* The last rollback opportunity ended with the gameplay owner. Do not
     * carry its lazy journal or topology snapshot into MENU/LOAD/CHANGEMAP. */
    EspNativeGameplayEventChain_reset();
    retireSubtype10History();
    EspNativeGameplayHud_reset();
    EspNativeFirstFrame_reset();
    EspNativeGraphicsCatalog_reset();

    if (EspAssetPack_isOpen()) EspAssetPack_close();
    #if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    EspRes60WorldProbe_releaseResidentRaster();
    EspNativeFontSd_suspend();
#endif
    if (!EspAssetPack_isOpen() && EspAssetPack_isResident()) {
        (void)EspAssetPack_residentEnd();
    }
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    memset(&hdInventory,0,sizeof(hdInventory));
    hdPrimeFNV=0U;
    hdPrimeBottom=0U;
    hdPrimeSdFont=0U;
#endif
    memset(&sessionState, 0, sizeof(sessionState));
}

static int configureSession(const EspNativeGameplaySessionConfig* config,
                            uint8_t checkpointResume) {
    if (config == NULL || checkpointResume > 1U ||
        sessionState.configured || sessionState.failed ||
        config->maxHealth == 0U || config->health > config->maxHealth ||
        config->armor > config->maxArmor) {
        return 0;
    }
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    /* No checkpoint/loading/Classic presenter admission in the prime-only
     * HD profile. Do not silently fall through to Classic. */
    if (checkpointResume != 0U ||
        Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES)
        return 0;
#endif
    if (checkpointResume != 0U &&
        !EspNativeResidentGameplay_armCheckpointResume()) {
        return 0;
    }
    sessionState.config = *config;
    sessionState.configured = 1U;
    sessionState.checkpointResume = checkpointResume;
    sessionState.stage = SESSION_STAGE_FIRST_FRAME;
    return 1;
}

/* Raw session configuration leaf: SAVE reprime owner calls this once. */
int EspNativeGameplaySession_configureBase(
    const EspNativeGameplaySessionConfig* config) {
    return configureSession(config, 0U);
}

int EspNativeGameplaySession_configureResume(
    const EspNativeGameplaySessionConfig* config) {
    return configureSession(config, 1U);
}

int EspNativeGameplaySession_canService(void) {
    return sessionState.configured != 0U && sessionState.failed == 0U &&
           settledView(EspPlayerView_view());
}

int EspNativeGameplaySession_isActive(void) {
    return sessionState.stage == SESSION_STAGE_ACTIVE &&
           sessionState.failed == 0U &&
           EspNativeResidentGameplay_isActive();
}

int EspNativeGameplaySession_hasFailed(void) {
    return sessionState.failed != 0U;
}

int EspNativeGameplaySession_isHDPriming(void) {
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    return sessionState.configured && !sessionState.failed &&
           sessionState.stage>=SESSION_STAGE_SMALL_COLD &&
           sessionState.stage<=SESSION_STAGE_LARGE_WARM &&
           settledView(EspPlayerView_view()) &&
           !EspNativeResidentGameplay_isActive();
#else
    return 0;
#endif
}
int EspNativeGameplaySession_isHDPrimed(void) {
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    return sessionState.configured && !sessionState.failed &&
           sessionState.stage==SESSION_STAGE_HD_PRIMED &&
           hdPrimeFNV && EspAssetPack_isResident() &&
           EspAssetPack_isMapFlashActive() &&
           EspAssetPack_isResidentLargeRangeEnabled() && !EspAssetPack_isOpen() &&
           !EspNativeResidentGameplay_isActive() &&
           !EspNativeResidentGameplay_ownsWorldPresent();
#else
    return 0;
#endif
}

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME

/* HD activation is an ordinary session-state transition, not an input owner. */
int EspNativeGameplaySession_beginHDGameplay(void) {
    if (!EspNativeGameplaySession_isHDPrimed()) return 0;
    sessionState.stage=SESSION_STAGE_HD_ACTIVATING;
    return 1;
}

const EspBspInventory* EspNativeGameplaySession_hdGameplayInventory(void) {
    const EspPlayerViewState* view=EspPlayerView_view();
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    return sessionState.configured && !sessionState.failed && hdPrimeFNV &&
        (sessionState.stage==SESSION_STAGE_HD_ACTIVATING ||
         sessionState.stage==SESSION_STAGE_ACTIVE) &&
        view && view->targetMapId==ESP_MAP_ID_INTRO && runtime &&
        hdInventory.crc32==runtime->sourceCrc32 &&
        Esp32PlatformVideo_framebufferSizeBytes()==ESP_RES60_FRAMEBUFFER_BYTES &&
        EspAssetPack_isResident() && EspAssetPack_isResidentLargeRangeEnabled()
            ? &hdInventory : NULL;
}
#endif

/* The immutable BSP resource set cannot list runtime-created missiles.
 * Preflight this sprite once during session loading, never during combat. */
static int mapNeedsMonsterProjectile204(void) {
    const EspMapSpriteTopologyView* topology = EspMapSpriteTopology_view();
    uint32_t i;

    if (topology == NULL || topology->storage == NULL) return -1;
    for (i = 0U; i < topology->spriteCount; ++i) {
        uint8_t type = 0U, subtype = 0U;
        uint16_t link = 0U, order = 0U;
        if (!EspMapSpriteTopology_getEntity(i, &type, &subtype,
                                             &link, &order)) return -1;
        if (type == ESP_MAP_ENTITY_TYPE_ENEMY &&
            EspNativeMonsterProjectile204_needsResource(subtype)) return 1;
    }
    return 0;
}

void EspNativeGameplaySession_service(struct DoomRPG_s* doomRpgBase) {
    DoomRPG_t* doomRpg = (DoomRPG_t*)doomRpgBase;
    const EspPlayerViewState* view;

    if (!sessionState.configured || sessionState.failed) return;
    if (doomRpg == NULL || EspNativeRootOwners_live()->render == NULL) {
        failSession("missing DoomRPG/render owner");
        return;
    }

    view = EspPlayerView_view();
    if (!settledView(view)) return;
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
    if (sessionState.stage==SESSION_STAGE_HD_PRIMED) return;
    if (view->targetMapId!=ESP_MAP_ID_INTRO ||
        EspNativeTransitionPresentation_isLoadingActive() ||
        (EspNativeResidentGameplay_ownsWorldPresent() &&
         !EspNativeGameplaySession_hdGameplayInventory())) {
        failSession("HD prime unsupported owner/map");
        return;
    }
#endif

    /* A level load pays cache priming exactly once. Gameplay input is armed only
     * after the PR #96/#97 hardware-proven order has completed:
     * small cold -> small warm -> enable 2048 B tail -> learn -> warm. */
    for (;;) {
        if (sessionState.stage == SESSION_STAGE_FIRST_FRAME) {
            EspNativeGraphicsCatalogStatus catalogStatus;
            EspNativeFirstFrameStatus frameStatus;
            const EspNativeFirstFrameState* frame;
            const EspNativeGraphicsCatalogView* catalog;

            if (!EspNativeGraphicsCatalog_isReady()) {
                catalogStatus = EspNativeGraphicsCatalog_buildFromRuntime();
                if (catalogStatus != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
                    catalogStatus != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) {
                    failSession("graphics catalog build");
                    return;
                }
            }
            catalog = EspNativeGraphicsCatalog_view();
            if (catalog == NULL) {
                failSession("graphics catalog missing");
                return;
            }

            printf("\n=== Doom RPG ESP32-native generic gameplay session ===\n");
            printf("[ENGINESESSION] CONTRACT current resident runtime + EspPlayerView select map/pose; generic graphics, HUD, small cache cold/warm, shared-payload 2048B learn/warm, then collision/input/gameplay. Historical Junction/Entrance probes are regression witnesses, never runtime prerequisites.\n");
            printf("[ENGINESESSION] CATALOG map=%u textures=%u sprites=%u storage=%u fnv=%08x\n",
                   (unsigned int)view->targetMapId,
                   (unsigned int)catalog->textureCount,
                   (unsigned int)catalog->spriteCount,
                   (unsigned int)catalog->storageBytes,
                   (unsigned int)catalog->stateFNV1a);

            if (sessionState.checkpointResume != 0U) {
                const EspMapSpriteTopologyView* topology =
                    EspMapSpriteTopology_view();
                const EspNativeGameplayMonsterView* monsters = NULL;
                const EspNativeGameplayMonsterPositionView* positions = NULL;

                /*
                 * A checkpoint load may stage exact monster records before this
                 * session begins. Hydrate them now, before HUD/cache witness
                 * frames are allowed to render BSP enemies. Otherwise the cache
                 * priming path can publish a fresh alive sprite for a monster
                 * whose restored record is already dead, leaving that stale
                 * frame visible until the next world redraw.
                 *
                 * A zero-enemy map is different: MonsterState/MonsterPosition
                 * intentionally own no zero-length allocation. The restored
                 * empty snapshots are authoritative and checkpoint resume must
                 * continue without manufacturing live owners.
                 *
                 * Older checkpoints with enemies have no staged monster
                 * snapshot; ensure() deliberately builds their historical fresh
                 * owner here.
                 */
                if (topology == NULL || !EspMapSpriteTopology_isReady()) {
                    failSession("checkpoint monster topology");
                    return;
                }

                if (topology->enemyCount != 0U) {
                    if (!EspNativeGameplayMonsterState_ensure(doomRpg)) {
                        failSession("checkpoint monster state");
                        return;
                    }
                    monsters = EspNativeGameplayMonsterState_view();
                    if (monsters == NULL || monsters->records == NULL ||
                        monsters->count == 0U ||
                        monsters->count != topology->enemyCount) {
                        failSession("checkpoint monster state view");
                        return;
                    }
                    positions = EspNativeGameplayMonsterPosition_view();
                    if (positions == NULL || positions->records == NULL ||
                        positions->count != monsters->count ||
                        positions->sourceArenaFNV1a !=
                            monsters->sourceArenaFNV1a) {
                        failSession("checkpoint monster position view");
                        return;
                    }
                    if (!EspNativeGameplayMonsterMovementPublish_adoptCheckpointPositions()) {
                        failSession("checkpoint monster projection adoption");
                        return;
                    }
                }

                if (!EspNativeGameplayGibFx_adoptCheckpointState()) {
                    failSession("checkpoint gib presentation adoption");
                    return;
                }

                /* This explicit LOAD route is the provenance, not HP or an
                 * arena match. Bind only after the actual restored projections
                 * have been adopted, including the zero-enemy no-allocation case. */
                const EspMapRuntimeView* runtime = EspMapRuntime_view();
                if (runtime == NULL || !EspMapRuntime_isLoaded() ||
                    runtime->mapSpriteCount != topology->spriteCount) {
                    failSession("checkpoint subtype10 history");
                    return;
                }
                const int history=EspNativeGameplaySave_adoptMonsterHistory(runtime->arenaFNV1a,topology->enemyCount);
                if(!history||(history==1&&!EspNativeSubtype10World_beginLegacyLoad(runtime->arenaFNV1a,
                        topology->enemyCount,monsters,positions))){
                    failSession("checkpoint subtype10 history");
                    return;
                }
                sessionState.historyAdmitted=1U;
                sessionState.historyObservedCount=(uint8_t)EspNativeGameplayMonsterActivation_count();
                printf("[SUBTYPE10WORLD] BEGIN source=%s arena=%08x monsters=%u history=%s\n",
                       history==2?"checkpoint":"legacy-load",(unsigned)runtime->arenaFNV1a,
                       (unsigned)topology->enemyCount,history==2?"known":"unknown");

                if (topology->enemyCount == 0U) {
                    printf("[ENGINESESSION] RESUME checkpoint=restored monsterState=empty/0 monsterPosition=empty preRender=yes freshFirstFrame=skipped dynamicLines=gameplay-wrapper allocation=none\n");
                }
                else {
                    printf("[ENGINESESSION] RESUME checkpoint=restored monsterState=%08x/%u monsterPosition=%08x preRender=yes freshFirstFrame=skipped dynamicLines=gameplay-wrapper\n",
                           (unsigned int)monsters->stateFNV1a,
                           (unsigned int)monsters->count,
                           (unsigned int)positions->stateFNV1a);
                }
                sessionState.stage = SESSION_STAGE_HUD;
                continue;
            }

#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
            {
                const EspMapRuntimeView* runtime=EspMapRuntime_view();
                EspNativeGameplayPlayerResourcesSnapshot resources;
                /* The real native session owns this verified source; no
                 * fixture pointer is passed to the renderer or retained. */
                if (!runtime || !runtime->arena ||
                    !EspBspReader_inventoryPackEntry(
                        EspMapCatalog_nameForId(view->targetMapId),&hdInventory) ||
                    hdInventory.crc32!=runtime->sourceCrc32 ||
                    hdInventory.sourceBytes!=runtime->sourceBytes ||
                    hdInventory.plan.persistentBytes!=runtime->arenaBytes ||
                    !EspNativeGameplayPlayerResources_snapshot(&resources) ||
                    EspAssetPack_isOpen()) {
                    failSession("HD source/resource owner");
                    return;
                }
                printf("[RES60P85] SOURCE map=%u crc=%08x arena=%08x inventoryBytes=%u root=real\n",
                       (unsigned)view->targetMapId,(unsigned)runtime->sourceCrc32,
                       (unsigned)runtime->arenaFNV1a,(unsigned)sizeof(hdInventory));
                sessionState.stage=SESSION_STAGE_HUD;
                continue;
            }
#endif
            frameStatus = EspNativeFirstFrame_route(EspNativeRootOwners_live()->render, view);
            if (frameStatus != ESP_NATIVE_FIRST_FRAME_OK) {
                failSession("first resident frame");
                return;
            }
            frame = EspNativeFirstFrame_view();
            if (frame == NULL || frame->rendered != 1U || frame->presented != 1U) {
                failSession("first frame publication");
                return;
            }
            printf("[ENGINESESSION] FIRST_FRAME map=%u angle=%u frame=%08x walls=%u pixels=%u presented=1\n",
                   (unsigned int)view->targetMapId,
                   (unsigned int)view->viewAngle,
                   (unsigned int)frame->frameAfterFNV,
                   (unsigned int)frame->wallDraws,
                   (unsigned int)frame->pixelsDrawn);
            sessionState.stage = SESSION_STAGE_HUD;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_HUD) {
            EspNativeGameplayHudModel model;
            EspNativeGameplayHudStats stats;
            EspNativeGameplayHudStatus status;

            memset(&model, 0, sizeof(model));
            memset(&stats, 0, sizeof(stats));
            model.targetMapId = view->targetMapId;
            model.gameplayLoadMapId = view->gameplayLoadMapId;
            model.loadType = view->loadType;
            model.health = sessionState.config.health;
            model.maxHealth = sessionState.config.maxHealth;
            model.armor = sessionState.config.armor;
            model.maxArmor = sessionState.config.maxArmor;
            model.ammo = sessionState.config.ammo;
            model.weapon = sessionState.config.weapon;
            model.ammoType = sessionState.config.ammoType;
            model.weaponsPresent = sessionState.config.weaponsPresent;
            model.destAngle = (uint8_t)view->destAngle;

            status = EspNativeGameplayHud_routeInitial(&model, &stats);
            if (status != ESP_NATIVE_GAMEPLAY_HUD_OK &&
                status != ESP_NATIVE_GAMEPLAY_HUD_ALREADY_ACTIVE) {
                failSession("initial HUD");
                return;
            }
            if (!EspNativeGameplayHud_isReady()) {
                failSession("initial HUD ready");
                return;
            }
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
            /* The HD HUD is only a partial composition until cache priming. */
            if (Esp32PlatformVideo_framebufferSizeBytes()!=ESP_RES60_FRAMEBUFFER_BYTES) {
                failSession("HD initial HUD geometry");
                return;
            }
#else
            if (!EspNativeTransitionPresentation_isLoadingActive() &&
                !Esp32PlatformVideo_present()) {
                failSession("initial HUD present");
                return;
            }
#endif
            printf("[ENGINESESSION] HUD map=%u hp=%u/%u armor=%u/%u weapon=%u ammo=%u resources=%u pixels=%u reads=%u presented=%u loadingSuppressed=%u\n",
                   (unsigned int)view->targetMapId,
                   (unsigned int)model.health,
                   (unsigned int)model.maxHealth,
                   (unsigned int)model.armor,
                   (unsigned int)model.maxArmor,
                   (unsigned int)model.weapon,
                   (unsigned int)model.ammo,
                   (unsigned int)stats.resourcesValidated,
                   (unsigned int)stats.pixelsWritten,
                   (unsigned int)stats.packReads,
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
                   0U,1U);
#else
                   EspNativeTransitionPresentation_isLoadingActive() ? 0U : 1U,
                   EspNativeTransitionPresentation_isLoadingActive() ? 1U : 0U);
#endif
            sessionState.stage = SESSION_STAGE_DEPENDENCIES;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_DEPENDENCIES) {
            EspNativeGraphicsCatalogStatus status =
                EspNativeGraphicsCatalog_expandSpriteDependencies();
            const EspNativeGraphicsCatalogView* catalog;
            int needsProjectile204;

            if (status != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
                status != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) {
                failSession("sprite dependency closure");
                return;
            }

            /* Restore V13 first-birth facts before the first resident frame. */
            if (!EspNativeSubtype7Owner_admit() ||
                (sessionState.checkpointResume && !EspNativeSubtype7World_adoptCheckpoint())) {
                failSession("subtype7 lifecycle admission");
                return;
            }
            needsProjectile204 = mapNeedsMonsterProjectile204();
            if (needsProjectile204 < 0) {
                failSession("monster projectile 204 topology census");
                return;
            }
            if (needsProjectile204 != 0) {
                /* Legacy weapon 15 uses 204 for both Imp (subtype 3)
                 * and Malwrath/Cacodemon (subtype 6) primary attacks.
                 * This runtime-only missile is not in the BSP sprite set. */
                status = EspNativeGraphicsCatalog_ensureSprite(204U);
                if (status != ESP_NATIVE_GRAPHICS_CATALOG_OK &&
                    status != ESP_NATIVE_GRAPHICS_CATALOG_ALREADY_ACTIVE) {
                    printf("[ENGINESESSION] MONSTERPROJECTILE resource=204 status=%d catalog=unchanged gameplay=not-armed\n",
                           (int)status);
                    failSession("monster projectile 204 sprite dependency");
                    return;
                }
            }
            catalog = EspNativeGraphicsCatalog_view();
            if (catalog == NULL ||
                (needsProjectile204 != 0 &&
                 EspNativeGraphicsCatalog_findSprite(204U) == NULL)) {
                failSession("sprite dependency publication");
                return;
            }
            printf("[ENGINESESSION] SPRITES dependencyStatus=%d monsterProjectile204=%s catalogSprites=%u\n",
                   (int)status,
                   needsProjectile204 != 0 ? "primed" : "not-required",
                   (unsigned int)catalog->spriteCount);
            sessionState.stage = SESSION_STAGE_SMALL_BEGIN;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_SMALL_BEGIN) {
            EspAssetPackResidentStats owner;
            EspRamBudgetSnapshot before = ramBudgetSnapshot();
            EspRamBudgetSnapshot after;
            uint32_t configuredDelta;

            printRamBudgetSnapshot("CACHE_PRE", &before);
            if (EspAssetPack_isOpen() || EspAssetPack_isResident() ||
                !EspAssetPack_residentBegin() || EspAssetPack_isOpen() ||
                !EspAssetPack_isResident() ||
                EspAssetPack_isResidentLargeRangeEnabled()) {
                failSession("resident small-cache begin");
                return;
            }
            after = ramBudgetSnapshot();
            memset(&owner, 0, sizeof(owner));
            EspAssetPack_residentGetStats(&owner);
            configuredDelta =
                owner.ownerBytes >= RESIDENT_OWNER_MAIN_BASELINE_BYTES
                    ? owner.ownerBytes - RESIDENT_OWNER_MAIN_BASELINE_BYTES
                    : 0U;
            printRamBudgetSnapshot("CACHE_POST", &after);
            printf("[RAMBUDGET] CACHE_DELTA mainOwner=%u owner=%u configured=%u observedHeap=%u observed8=%u observedDMA=%u largest8=%u->%u largestDMA=%u->%u\n",
                   (unsigned int)RESIDENT_OWNER_MAIN_BASELINE_BYTES,
                   (unsigned int)owner.ownerBytes,
                   (unsigned int)configuredDelta,
                   (unsigned int)consumedBytes(before.heapFree, after.heapFree),
                   (unsigned int)consumedBytes(before.heap8Free, after.heap8Free),
                   (unsigned int)consumedBytes(before.dmaFree, after.dmaFree),
                   (unsigned int)before.largest8,
                   (unsigned int)after.largest8,
                   (unsigned int)before.largestDma,
                   (unsigned int)after.largestDma);
            printf("[ENGINECACHE] OWNER bytes=%u payload=%u entries=%u heap8=%u->%u largest8=%u->%u large=off physicalOpen=%u validate=%u\n",
                   (unsigned int)owner.ownerBytes,
                   (unsigned int)owner.rangeCacheCapacityBytes,
                   (unsigned int)owner.rangeCacheEntryCapacity,
                   (unsigned int)before.heap8Free,
                   (unsigned int)after.heap8Free,
                   (unsigned int)before.largest8,
                   (unsigned int)after.largest8,
                   (unsigned int)owner.physicalOpens,
                   (unsigned int)owner.validationPasses);
            sessionState.stage = SESSION_STAGE_SMALL_COLD;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_SMALL_COLD) {
            EspNativeGameplayFrameStats frame;
            EspAssetPackResidentStats pack;
            if (!renderCacheWitness(doomRpgBase, view, "SMALL-COLD",
                                    &frame, &pack) ||
                pack.rangeCacheStores == 0U ||
                EspAssetPack_isResidentLargeRangeEnabled()) {
                failSession("small-cache cold frame");
                return;
            }
            if (EspNativeTransitionPresentation_isLoadingActive()) {
                EspNativeTransitionPresentation_checkpointProgress(90U, "CACHE-COLD");
            }
            sessionState.stage = SESSION_STAGE_SMALL_WARM;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_SMALL_WARM) {
            EspNativeGameplayFrameStats frame;
            EspAssetPackResidentStats pack;
            if (!renderCacheWitness(doomRpgBase, view, "SMALL-WARM",
                                    &frame, &pack) ||
                pack.rangeCacheHits == 0U || pack.entryCacheHits == 0U ||
                EspAssetPack_isResidentLargeRangeEnabled()) {
                failSession("small-cache warm frame");
                return;
            }
            if (EspNativeTransitionPresentation_isLoadingActive()) {
                EspNativeTransitionPresentation_checkpointProgress(93U, "CACHE-WARM");
            }
            sessionState.stage = SESSION_STAGE_LARGE_BEGIN;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_LARGE_BEGIN) {
            EspAssetPackResidentStats pack;
            uint32_t heapBefore = heap8();
            uint32_t largestBefore = largest8();
            if (!EspAssetPack_residentLargeRangeBegin() ||
                !EspAssetPack_isResidentLargeRangeEnabled() ||
                EspAssetPack_isOpen() || heap8() != heapBefore ||
                largest8() != largestBefore) {
                failSession("large-cache activation");
                return;
            }
            memset(&pack, 0, sizeof(pack));
            EspAssetPack_residentGetStats(&pack);
            printf("[ENGINECACHE] LARGE_READY cache=%u/%uB entries=%u/%u largeEntries=%u ownerDelta=0 heap8=%u largest8=%u\n",
                   (unsigned int)pack.rangeCacheBytesUsed,
                   (unsigned int)pack.rangeCacheCapacityBytes,
                   (unsigned int)pack.rangeCacheEntries,
                   (unsigned int)pack.rangeCacheEntryCapacity,
                   (unsigned int)pack.largeRangeEntries,
                   (unsigned int)heapBefore,
                   (unsigned int)largestBefore);
            sessionState.stage = SESSION_STAGE_LARGE_LEARN;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_LARGE_LEARN) {
            EspNativeGameplayFrameStats frame;
            EspAssetPackResidentStats pack;
            if (!renderCacheWitness(doomRpgBase, view, "LARGE-LEARN",
                                    &frame, &pack) ||
                !EspAssetPack_isResidentLargeRangeEnabled()) {
                failSession("large-cache learn frame");
                return;
            }
            if (pack.rangeCacheStores == 0U || pack.largeRangeEntries == 0U) {
                printf("[ENGINECACHE] LARGE-LEARN-HOT stores=%u largeEntries=%u rangeHits=%u entryHits=%u acceptance=already-warm-or-bypass\n",
                       (unsigned int)pack.rangeCacheStores,
                       (unsigned int)pack.largeRangeEntries,
                       (unsigned int)pack.rangeCacheHits,
                       (unsigned int)pack.entryCacheHits);
            }
            if (EspNativeTransitionPresentation_isLoadingActive()) {
                EspNativeTransitionPresentation_checkpointProgress(96U, "CACHE-LEARN");
            }
            sessionState.stage = SESSION_STAGE_LARGE_WARM;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_LARGE_WARM) {
            EspNativeGameplayFrameStats frame;
            EspAssetPackResidentStats pack;
            if (!renderCacheWitness(doomRpgBase, view, "LARGE-WARM",
                                    &frame, &pack) ||
                !EspAssetPack_isResidentLargeRangeEnabled() ||
                pack.rangeCacheHits == 0U || pack.entryCacheHits == 0U) {
                failSession("large-cache warm frame");
                return;
            }
            /*
             * A warm render may legitimately evict the learned large-range
             * entries while still hitting the cache.  The historical witness
             * only needs LARGE mode active plus real cache hits; requiring a
             * non-zero post-frame largeRangeEntries count makes session
             * readiness depend on cache replacement details.
             */
            printf("[ENGINECACHE] PRIMED map=%u angle=%u totalUs=%u largeEntries=%u heap8=%u largest8=%u next=collision+input\n",
                   (unsigned int)view->targetMapId,
                   (unsigned int)view->viewAngle,
                   (unsigned int)frame.totalMicros,
                   (unsigned int)pack.largeRangeEntries,
                   (unsigned int)heap8(),
                   (unsigned int)largest8());
            sessionState.stage = SESSION_STAGE_GAMEPLAY;
            continue;
        }

        if (sessionState.stage == SESSION_STAGE_GAMEPLAY ||
            sessionState.stage == SESSION_STAGE_HD_ACTIVATING) {
#if defined(DOOMRPG_RES60_LIVE_PRIME) && DOOMRPG_RES60_LIVE_PRIME
            if (sessionState.stage == SESSION_STAGE_GAMEPLAY) {
            /* Exactly one complete HD publication. Neither the Classic
             * first-world lease nor any Classic decorators are admitted. */
            if (!hdPrimeFNV || EspAssetPack_isOpen() ||
                !EspAssetPack_isResidentLargeRangeEnabled() ||
                EspNativeResidentGameplay_ownsWorldPresent() ||
                EspRes60Layout_fnv((const uint16_t*)Esp32PlatformVideo_framebuffer(),
                    Esp32PlatformVideo_framebufferSizeBytes())!=hdPrimeFNV ||
                !Esp32PlatformVideo_present() ||
                EspRes60Layout_fnv((const uint16_t*)Esp32PlatformVideo_framebuffer(),
                    Esp32PlatformVideo_framebufferSizeBytes())!=hdPrimeFNV) {
                failSession("HD final publication");
                return;
            }
            sessionState.stage=SESSION_STAGE_HD_PRIMED;
            printf("[CYDTEST] RES60-PRIME-PRESENT map=%u frame=%08x present=1 root=real gameplay=NOT_STARTED heap8=%u largest8=%u\n",
                   (unsigned)view->targetMapId,(unsigned)hdPrimeFNV,
                   (unsigned)heap8(),(unsigned)largest8());
            return;
            }
#endif
            if (!sessionState.gameplayBudgetStarted) {
                sessionState.gameplayBudgetBefore = ramBudgetSnapshot();
                sessionState.gameplayBudgetStarted = 1U;
                printRamBudgetSnapshot("LAZY_PRE",
                                       &sessionState.gameplayBudgetBefore);
            }

            EspNativeResidentGameplay_service(doomRpgBase);
            if (EspNativeResidentGameplay_isActive()) {
                if (!prepareMonsterHistory(doomRpg)) return;
                EspAssetPackResidentStats pack;
                EspRamBudgetSnapshot after = ramBudgetSnapshot();
                const EspRamBudgetSnapshot* before =
                    &sessionState.gameplayBudgetBefore;
                const int reserveHealthy =
                    after.heap8Free >= RAM_TOTAL_8BIT_RESERVE_BYTES &&
                    after.largest8 >= RAM_LARGEST_8BIT_TARGET_BYTES &&
                    after.dmaFree >= RAM_AUDIO_I2S_DMA_RESERVE_BYTES &&
                    after.largestDma >= RAM_LARGEST_DMA_TARGET_BYTES;

                memset(&pack, 0, sizeof(pack));
                EspAssetPack_residentGetStats(&pack);
                printRamBudgetSnapshot("LAZY_POST", &after);
                printf("[RAMBUDGET] LAZY_DELTA heap=%u heap8=%u dma=%u largest8=%u->%u largestDMA=%u->%u cache=%u/%uB entries=%u/%u\n",
                       (unsigned int)consumedBytes(before->heapFree,
                                                   after.heapFree),
                       (unsigned int)consumedBytes(before->heap8Free,
                                                   after.heap8Free),
                       (unsigned int)consumedBytes(before->dmaFree,
                                                   after.dmaFree),
                       (unsigned int)before->largest8,
                       (unsigned int)after.largest8,
                       (unsigned int)before->largestDma,
                       (unsigned int)after.largestDma,
                       (unsigned int)pack.rangeCacheBytesUsed,
                       (unsigned int)pack.rangeCacheCapacityBytes,
                       (unsigned int)pack.rangeCacheEntries,
                       (unsigned int)pack.rangeCacheEntryCapacity);
                printf("[RAMBUDGET] RESERVE audioI2SDMA=%u audioBuffers=%u general=%u total8Target=%u largest8Target=%u largestDMATarget=%u margin8=%u marginDMA=%u advisory=%s\n",
                       (unsigned int)RAM_AUDIO_I2S_DMA_RESERVE_BYTES,
                       (unsigned int)RAM_AUDIO_BUFFER_RESERVE_BYTES,
                       (unsigned int)RAM_GENERAL_HEADROOM_RESERVE_BYTES,
                       (unsigned int)RAM_TOTAL_8BIT_RESERVE_BYTES,
                       (unsigned int)RAM_LARGEST_8BIT_TARGET_BYTES,
                       (unsigned int)RAM_LARGEST_DMA_TARGET_BYTES,
                       (unsigned int)reserveMargin(after.heap8Free,
                                                   RAM_TOTAL_8BIT_RESERVE_BYTES),
                       (unsigned int)reserveMargin(after.dmaFree,
                                                   RAM_AUDIO_I2S_DMA_RESERVE_BYTES),
                       reserveHealthy ? "HEADROOM_OK" : "REVIEW_HEADROOM");

                sessionState.stage = SESSION_STAGE_ACTIVE;
                if (EspNativeTransitionPresentation_isLoadingActive()) {
                    /* Both checkpoint resume and fresh intro startup retain the
                     * same full-screen owner through cache priming. By this
                     * point LARGE-WARM has left a complete world+HUD frame in
                     * the logical framebuffer. Release without repainting the
                     * loading UI, then publish that complete frame atomically. */
                    const char* releaseReason =
                        sessionState.checkpointResume != 0U
                            ? "checkpoint-session-active"
                            : "fresh-session-active";
                    EspNativeGameplayFrameStats finalFrame;
                    EspAssetPackResidentStats finalPack;

                    /*
                     * Show completion only when session ownership is actually
                     * ready. checkpointProgress() repaints the complete loading
                     * frame, so rebuild one final gameplay frame behind the
                     * suppressed present before releasing the owner.
                     */
                    EspNativeTransitionPresentation_checkpointProgress(100U, "READY");
                    if (!renderCacheWitness(doomRpgBase, view, "FINAL-READY",
                                            &finalFrame, &finalPack)) {
                        failSession("transition final frame rebuild");
                        return;
                    }
                    /*
                     * renderCacheWitness() rebuilds the 3D world after the
                     * READY loading repaint, but that render also overwrites
                     * the HUD bands. Restore both retained HUD bands into the
                     * completed logical framebuffer before releasing the
                     * full-screen loading owner.
                     */
                    {
                        const EspNativeGameplayHudState* hud =
                            EspNativeGameplayHud_view();
                        EspNativeGameplayHudStats hudStats;
                        EspNativeGameplayHudStatus hudStatus;

                        /*
                         * The loading owner deliberately suppresses HUD repaint
                         * while active. FINAL-READY has already rebuilt the
                         * complete world behind the physical loading screen, so
                         * release ownership now (without presenting), restore
                         * both HUD bands into that logical framebuffer, then
                         * publish exactly once below.
                         */
                        EspNativeTransitionPresentation_releaseLoading(releaseReason);
                        memset(&hudStats, 0, sizeof(hudStats));
                        hudStatus = EspNativeGameplayHud_repaint(hud, &hudStats);
                        if (hudStatus != ESP_NATIVE_GAMEPLAY_HUD_OK) {
                            failSession("transition final HUD repaint");
                            return;
                        }
                        printf("[ENGINESESSION] FINAL-HUD pixels=%u reads=%u bands=top+bottom owner=retained afterRelease=yes\n",
                               (unsigned int)hudStats.pixelsWritten,
                               (unsigned int)hudStats.packReads);
                    }
                    /* LOAD-L1: the full 3D world and HUD are in the retained
                     * logical framebuffer, but the physical screen is STILL
                     * the final 100% READY loading card. No BSP/flash/cache
                     * access remains. Finish the one-shot SFX PAK scan BEFORE
                     * opening the music SD File; then start selected music
                     * (with bounded clock guard) immediately before presenting
                     * the world. Missing/unknown tracks fail silently. */
                    if (EspAudioLoadingRoute_forMap(view->targetMapId) !=
                            ESP_AUDIO_LOADING_TRACK_DEFERRED &&
                        EspNativeAudioIntent_isSoundEnabled()) {
                        EspNativeSfxProbe_service(true);
                    }
                    (void)EspEntranceMusic_prestartGameplayBeforeFirstFrame(
                        view->targetMapId);
                    if (!Esp32PlatformVideo_present()) {
                        failSession("transition final world present");
                        return;
                    }
                    printf("[ENGINESESSION] %s-VISIBLE map=%u loadingOwner=released finalWorldPresent=yes intermediatePresents=blocked\n",
                           sessionState.checkpointResume != 0U ? "RESUME" : "FRESH",
                           (unsigned int)view->targetMapId);
                }
                printf("[ENGINESESSION] READY map=%u angle=%u residentCache=yes largeCache=yes touch=invisible-120ms TURN+MOVE=armed shapeData=%p mediaTexels=%p\n",
                       (unsigned int)view->targetMapId,
                       (unsigned int)view->viewAngle,
                       EspNativeRootOwners_live()->render != NULL ?
                           (void*)EspNativeRootOwners_live()->render->shapeData : NULL,
                       EspNativeRootOwners_live()->render != NULL ?
                           (void*)EspNativeRootOwners_live()->render->mediaTexels : NULL);
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_DEBUG
                /* Historical read-only Junction exit census. Keep it available
                 * in DEBUG/TRACE bringup, but never execute it in normal INFO
                 * gameplay readiness. */
                (void)EspNativeGameplayTransition_probeJunctionExitCensus();
#endif
            }
            return;
        }

        if (sessionState.stage == SESSION_STAGE_ACTIVE) {
            /* The first outer service must bind history before any later
             * resident input dispatch, even if an action gate was deferred. */
            if(!sessionState.historyAdmitted){
                EspNativeGameplaySession_failMonsterHistory();
                return;
            }
            EspNativeResidentGameplay_service(doomRpgBase);
            /* The input body has returned from its commit or rollback. The
             * subsequent borrow never runs inside speculative rendering. */
            if(EspNativeResidentGameplay_isActive()&&!sessionState.failed&&
               sessionState.stage==SESSION_STAGE_ACTIVE){
                const uint32_t arena=EspNativeSubtype10World_boundArena();
                reconcileMonsterHistory(arena,EspNativeSubtype10World_view(arena));
            }
            return;
        }

        failSession("invalid session stage");
        return;
    }
}
