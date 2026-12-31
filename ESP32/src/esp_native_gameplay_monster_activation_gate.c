#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "doomrpg_log.h"
#include "esp_map_runtime.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_subtype10_world.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_redraw_audit.h"
#endif

#define MONSTER_ACTIVATION_MAX_SPRITES \
    ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_SPRITES
#define MONSTER_ACTIVATION_BYTES \
    ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_BYTES
#define MONSTER_ACTIVATION_MAX_ORDER \
    ESP_NATIVE_GAMEPLAY_MONSTER_ACTIVATION_MAX_ORDER
#define MONSTER_ACTIVATION_NO_SPRITE 0xffffU

typedef struct MonsterActivationGateOwner_s {
    EspNativeGameplayMonsterTurnView filtered;
    uint8_t activeBits[MONSTER_ACTIVATION_BYTES];
    uint16_t activeOrder[MONSTER_ACTIVATION_MAX_ORDER];
    uint32_t sourceArenaFNV1a;
    uint32_t actualAttackProbesSeen;
    uint32_t deliveredAttackProbes;
    uint32_t activatedCount;
    uint32_t deferredCount;
    uint32_t producerMovementDeferredTurns;
    uint32_t producerNoAttackTurns;
    uint16_t selectedSprite;
    uint8_t activeOrderCount;
    uint8_t active;
    uint8_t selectionActive;
} MonsterActivationGateOwner;

static MonsterActivationGateOwner activationOwner;
static uint32_t soundRestoreBaseline; /* no checkpoint ABI change */
/* Borrow, never a second resident observation journal. The ticket is not
 * reset on map reset, so a same-address/same-arena reuse cannot close a
 * later scope with an old receipt. No caller opens a production scope yet. */
static EspNativeMonsterActivationCapture* captureOwner;
static uint32_t captureTicket;
_Static_assert(sizeof(EspNativeMonsterActivationCapture)==212U,"capture budget");

static uint32_t activationSnapshotFNV(
    const EspNativeGameplayMonsterActivationSnapshot* snapshot) {
    uint32_t hash = 2166136261U;
    uint32_t i;
    if (snapshot == NULL) return 0U;
    for (i = 0U; i < sizeof(snapshot->activeBits); ++i) {
        hash ^= snapshot->activeBits[i];
        hash *= 16777619U;
    }
    for (i = 0U; i < snapshot->activeOrderCount; ++i) {
        const uint16_t value = snapshot->activeOrder[i];
        hash ^= (uint8_t)(value & 0xffU);
        hash *= 16777619U;
        hash ^= (uint8_t)((value >> 8) & 0xffU);
        hash *= 16777619U;
    }
    hash ^= (uint8_t)(snapshot->activatedCount & 0xffU);
    hash *= 16777619U;
    hash ^= (uint8_t)((snapshot->activatedCount >> 8) & 0xffU);
    hash *= 16777619U;
    hash ^= snapshot->activeOrderCount;
    return hash * 16777619U;
}

int EspNativeGameplayDestructibleTurn_flush(void);

static int isActivated(uint16_t spriteIndex) {
    return spriteIndex < MONSTER_ACTIVATION_MAX_SPRITES &&
           ((activationOwner.activeBits[spriteIndex >> 3] >>
             (spriteIndex & 7U)) & 1U) != 0U;
}

static void resetForArena(uint32_t arena) {
    captureOwner=NULL;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_ACTIVATION);
#endif
    soundRestoreBaseline = 0U;
    memset(&activationOwner, 0, sizeof(activationOwner));
    activationOwner.sourceArenaFNV1a = arena;
    activationOwner.filtered.lastAttackerSpriteIndex =
        MONSTER_ACTIVATION_NO_SPRITE;
    activationOwner.selectedSprite = MONSTER_ACTIVATION_NO_SPRITE;
    activationOwner.active = 1U;
    printf("[MONSTERACT] READY arena=%08x ownerBytes=%u bitset=%uB orderBytes=%u maxSprites=%u maxOrdered=%u source=bsp-render-visible persistence=map-session inactiveAttack=fail-closed legacyRenderActivation=yes movementOrder=first-activation\n",
           (unsigned int)arena,
           (unsigned int)sizeof(activationOwner),
           (unsigned int)MONSTER_ACTIVATION_BYTES,
           (unsigned int)sizeof(activationOwner.activeOrder),
           (unsigned int)MONSTER_ACTIVATION_MAX_SPRITES,
           (unsigned int)MONSTER_ACTIVATION_MAX_ORDER);
}

static int ensureArena(void) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();
    if (runtime == NULL || runtime->arenaFNV1a == 0U) return 0;
    if (activationOwner.active == 0U ||
        activationOwner.sourceArenaFNV1a != runtime->arenaFNV1a) {
        resetForArena(runtime->arenaFNV1a);
    }
    return 1;
}

static int setActivated(uint16_t spriteIndex) {
    uint8_t mask;
    if (spriteIndex >= MONSTER_ACTIVATION_MAX_SPRITES) return 0;
    if (isActivated(spriteIndex)) return 1;
    if (activationOwner.activeOrderCount >= MONSTER_ACTIVATION_MAX_ORDER) {
        ++activationOwner.deferredCount;
        printf("[MONSTERACT] DEFER sprite=%u cause=activation-order-capacity max=%u mutation=no rngConsumed=0\n",
               (unsigned int)spriteIndex,
               (unsigned int)MONSTER_ACTIVATION_MAX_ORDER);
        return 0;
    }

    mask = (uint8_t)(1U << (spriteIndex & 7U));
    activationOwner.activeBits[spriteIndex >> 3] |= mask;
    activationOwner.activeOrder[activationOwner.activeOrderCount++] = spriteIndex;
    ++activationOwner.activatedCount;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_ACTIVATION);
#endif
    return 1;
}

int EspNativeGameplayMonsterActivation_beginCapture(uint32_t arena,
    EspNativeMonsterActivationCapture* capture){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!capture||captureOwner||captureTicket==UINT32_MAX||!arena||
       !runtime||runtime->arenaFNV1a!=arena||
       activationOwner.active>1U||
       (activationOwner.active&&activationOwner.sourceArenaFNV1a!=arena)||
       (!activationOwner.active&&activationOwner.sourceArenaFNV1a))return 0;
    memset(capture,0,sizeof *capture);
    capture->arena=arena;
    capture->ticket=++captureTicket;
    captureOwner=capture;
    return 1;
}

const EspNativeMonsterActivationCapture*
EspNativeGameplayMonsterActivation_readCapture(
    const EspNativeMonsterActivationCapture* capture,uint32_t ticket){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!capture||capture!=captureOwner||!ticket||ticket!=captureTicket||
       capture->ticket!=ticket||!runtime||!capture->arena||
       runtime->arenaFNV1a!=capture->arena||capture->failed||capture->reserved||
       capture->count>ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX)return NULL;
    return capture;
}

int EspNativeGameplayMonsterActivation_abortCapture(
    EspNativeMonsterActivationCapture* capture,uint32_t ticket){
    /* Exact owner may discard even a poisoned or arena-stale capture. */
    if(!capture||capture!=captureOwner||!ticket||ticket!=captureTicket)return 0;
    captureOwner=NULL;
    memset(capture,0,sizeof *capture);
    return 1;
}

/* Check the old gate without ensure, reset, copying its image or invoking
 * consumers. Dead historical members may still belong to its prefix. */
static int captureGateValid(uint32_t arena,const EspNativeGameplayMonsterView* monsters){
    if(activationOwner.active>1U||
       activationOwner.sourceArenaFNV1a!=(activationOwner.active?arena:0U)||
       activationOwner.activeOrderCount>MONSTER_ACTIVATION_MAX_ORDER||
       activationOwner.activatedCount!=activationOwner.activeOrderCount||
       soundRestoreBaseline>activationOwner.activeOrderCount||
       (!activationOwner.active&&(activationOwner.activeOrderCount||
         activationOwner.deferredCount||activationOwner.selectionActive||
         activationOwner.filtered.active||activationOwner.actualAttackProbesSeen||
         activationOwner.deliveredAttackProbes)))return 0;
    uint16_t bits=0U;
    for(uint16_t s=0U;s<MONSTER_ACTIVATION_MAX_SPRITES;++s)
        if(isActivated(s))++bits;
    if(bits!=activationOwner.activeOrderCount)return 0;
    for(uint16_t i=0U;i<MONSTER_ACTIVATION_MAX_ORDER;++i){
        const uint16_t sprite=activationOwner.activeOrder[i];
        if(i>=activationOwner.activeOrderCount){
            if(sprite)return 0;
            continue;
        }
        if(!isActivated(sprite)||EspNativeMonsterLifecycle_ordinal(monsters,sprite)<0)return 0;
        for(uint16_t j=0U;j<i;++j)if(activationOwner.activeOrder[j]==sprite)return 0;
    }
    return 1;
}

int EspNativeGameplayMonsterActivation_commitCapture(
    EspNativeMonsterActivationCapture* capture,uint32_t ticket,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins){
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!EspNativeGameplayMonsterActivation_readCapture(capture,ticket)||
       !runtime||!monsters||monsters->sourceArenaFNV1a!=capture->arena||
       !EspNativeMonsterLifecycle_roster(monsters)||
       !captureGateValid(capture->arena,monsters))return 0;
    uint16_t newMembers=0U;
    for(uint16_t i=0U;i<capture->count;++i){
        const uint16_t sprite=capture->sprites[i];
        if(sprite>=runtime->mapSpriteCount||sprite>=MONSTER_ACTIVATION_MAX_SPRITES||
           EspNativeMonsterLifecycle_ordinal(monsters,sprite)<0)return 0;
        if(!isActivated(sprite))++newMembers;
    }
    const uint16_t first=activationOwner.activeOrderCount;
    const uint16_t available=(uint16_t)(MONSTER_ACTIVATION_MAX_ORDER-first);
    const uint16_t deferred=newMembers>available?(uint16_t)(newMembers-available):0U;
    if(activationOwner.deferredCount>UINT32_MAX-deferred)return 0;
    /* This is the final fallible call. It rejects the complete batch before
     * writing, including duplicates, UNKNOWN, dead or inconsistent owners.
     * Its success proves the final roster and position identities for logs. */
    const EspNativeSubtype10LivingResult result=EspNativeSubtype10World_commitActivationBatch(
        capture->sprites,capture->count,monsters,positions,origins);
    if(result==ESP_SUBTYPE10_LIVING_INVALID)return 0;

    /* Serialized joint publication: no fallible call, observer or audit
     * callback between the world write and completion of the old gate.
     * Cold gate initialization matches resetForArena's private state;
     * emit diagnostic/audit effects only after both owners are committed. */
    const int cold=!activationOwner.active&&capture->count!=0U;
    if(cold){
        memset(&activationOwner,0,sizeof activationOwner);
        activationOwner.sourceArenaFNV1a=capture->arena;
        activationOwner.filtered.lastAttackerSpriteIndex=MONSTER_ACTIVATION_NO_SPRITE;
        activationOwner.selectedSprite=MONSTER_ACTIVATION_NO_SPRITE;
        activationOwner.active=1U;
    }
    for(uint16_t i=0U;i<capture->count;++i){
        const uint16_t sprite=capture->sprites[i];
        if(isActivated(sprite)||activationOwner.activeOrderCount==MONSTER_ACTIVATION_MAX_ORDER)continue;
        activationOwner.activeBits[sprite>>3U]|=(uint8_t)(1U<<(sprite&7U));
        activationOwner.activeOrder[activationOwner.activeOrderCount++]=sprite;
        ++activationOwner.activatedCount;
    }
    activationOwner.deferredCount+=deferred;
    const uint16_t captured=capture->count;
    captureOwner=NULL;
    memset(capture,0,sizeof *capture);
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    if(cold||activationOwner.activeOrderCount!=first||result==ESP_SUBTYPE10_LIVING_COMMITTED)
        EspRedrawAudit_event(ESP_REDRAW_ACTIVATION);
#endif
    /* Final authoritative metadata, not reconstructed observation-time tile. */
    for(uint16_t i=first;i<activationOwner.activeOrderCount;++i){
        const uint16_t sprite=activationOwner.activeOrder[i];
        const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,sprite);
        printf("[MONSTERACT] ACTIVE sprite=%u subtype=%u tile=%u activeCount=%u activationOrder=%u source=transaction-final\n",
            (unsigned)sprite,(unsigned)monsters->records[ordinal].subtype,
            (unsigned)positions->records[ordinal].tileIndex,(unsigned)(i+1U),(unsigned)i);
    }
    printf("[MONSTERACT] CAPTURE-COMMIT observed=%u gateAdded=%u gateDeferred=%u world=%u cold=%u\n",
        (unsigned)captured,(unsigned)(activationOwner.activeOrderCount-first),
        (unsigned)deferred,(unsigned)result,(unsigned)cold);
    return 1;
}

static int captureVisible(uint16_t spriteIndex,uint8_t subtype,uint16_t tileIndex){
    EspNativeMonsterActivationCapture* capture=captureOwner;
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!EspNativeGameplayMonsterActivation_readCapture(capture,captureTicket)||
       !runtime||spriteIndex>=runtime->mapSpriteCount||
       spriteIndex>=MONSTER_ACTIVATION_MAX_SPRITES||subtype>=14U||tileIndex>=1024U){
        capture->failed=1U;
        return 0;
    }
    /* Include even previously observed legacy members: current active
     * membership is a different history and may need a real reactivation. */
    for(uint16_t i=0U;i<capture->count;++i)
        if(capture->sprites[i]==spriteIndex)return 1;
    if(capture->count==ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX){
        capture->failed=1U;
        return 0;
    }
    capture->sprites[capture->count++]=spriteIndex;
    return 1;
}

int EspNativeGameplayMonsterActivation_observeVisible(uint16_t spriteIndex,
                                                      uint8_t subtype,
                                                      uint16_t tileIndex) {
    uint32_t before;
    if(captureOwner)return captureVisible(spriteIndex,subtype,tileIndex);
    if (!ensureArena()) return 0;
    if (isActivated(spriteIndex)) return 1;
    before = activationOwner.activatedCount;
    if (!setActivated(spriteIndex)) return 0;
    /* P4b: retain one ordered witness per activation, but avoid transmitting
     * invariant prose for every monster on the renderer's critical path. */
#if DOOMRPG_LOG_LEVEL >= DOOMRPG_LOG_TRACE
    printf("[MONSTERACT] ACTIVE sprite=%u subtype=%u tile=%u source=bsp-render-visible activeCount=%u activationOrder=%u persistence=map-session mutation=activation-bit+order-only gameplayRng=untouched\n",
#else
    printf("[MONSTERACT] ACTIVE sprite=%u subtype=%u tile=%u activeCount=%u activationOrder=%u\n",
#endif
           (unsigned int)spriteIndex,
           (unsigned int)subtype,
           (unsigned int)tileIndex,
           (unsigned int)activationOwner.activatedCount,
           (unsigned int)before);
    return 1;
}

int EspNativeGameplayMonsterActivation_isActive(uint16_t spriteIndex) {
    if (activationOwner.active == 0U || !isActivated(spriteIndex)) return 0;
    if (activationOwner.selectionActive != 0U) {
        return activationOwner.selectedSprite == spriteIndex;
    }
    return 1;
}

uint32_t EspNativeGameplayMonsterActivation_count(void) {
    return activationOwner.active != 0U ? activationOwner.activatedCount : 0U;
}

uint32_t EspNativeGameplayMonsterActivation_soundRestoreBaseline(void) {
    return activationOwner.active != 0U ? soundRestoreBaseline : 0U;
}

int EspNativeGameplayMonsterActivation_getOrdered(uint32_t ordinal,
                                                  uint16_t* outSpriteIndex) {
    if (outSpriteIndex == NULL || activationOwner.active == 0U ||
        ordinal >= activationOwner.activeOrderCount) {
        return 0;
    }
    *outSpriteIndex = activationOwner.activeOrder[ordinal];
    return 1;
}

int EspNativeGameplayMonsterActivation_currentOrder(uint32_t arena,
    const uint16_t** outSprites,uint32_t* outCount) {
    if(!arena||!outSprites||!outCount)return 0;
    if(!activationOwner.active){
        if(activationOwner.sourceArenaFNV1a||activationOwner.activatedCount||
           activationOwner.activeOrderCount||soundRestoreBaseline)return 0;
        *outSprites=NULL;*outCount=0U;
        return 1;
    }
    if(activationOwner.active!=1U||activationOwner.sourceArenaFNV1a!=arena||
       activationOwner.selectionActive||
       activationOwner.activeOrderCount>MONSTER_ACTIVATION_MAX_ORDER||
       activationOwner.activatedCount!=activationOwner.activeOrderCount)return 0;
    *outSprites=activationOwner.activeOrderCount?activationOwner.activeOrder:NULL;
    *outCount=activationOwner.activeOrderCount;
    return 1;
}

int EspNativeGameplayMonsterActivation_initialOrder(uint32_t arena,
    const uint16_t** outSprites,uint32_t* outCount) {
    return !soundRestoreBaseline &&
        EspNativeGameplayMonsterActivation_currentOrder(arena,outSprites,outCount);
}

int EspNativeGameplayMonsterActivation_publishRevival(uint32_t arena,
    uint16_t sprite, EspNativeMonsterRevivalPublish publish, void* context) {
    const EspMapRuntimeView* runtime=EspMapRuntime_view();
    if(!publish||!arena||!runtime||runtime->arenaFNV1a!=arena||
       sprite>=runtime->mapSpriteCount||sprite>=MONSTER_ACTIVATION_MAX_SPRITES||
       captureOwner||activationOwner.selectionActive||
       activationOwner.active!=1U||activationOwner.sourceArenaFNV1a!=arena||
       activationOwner.activatedCount!=activationOwner.activeOrderCount||
       activationOwner.activeOrderCount>MONSTER_ACTIVATION_MAX_ORDER)return 0;
    uint16_t index=activationOwner.activeOrderCount;
    for(uint16_t i=0;i<activationOwner.activeOrderCount;++i){
        if(activationOwner.activeOrder[i]!=sprite)continue;
        if(index!=activationOwner.activeOrderCount)return 0;
        index=i;
    }
    const int already=index<activationOwner.activeOrderCount;
    if(already!=isActivated(sprite)||
       (!already&&activationOwner.activeOrderCount==MONSTER_ACTIVATION_MAX_ORDER))return 0;
    if(!publish(context))return 0;
    /* A dead historical slot must not become a live prefix member again:
     * append it at the end, matching the committed lifecycle order. */
    if(already){
        for(uint16_t i=index;i+1U<activationOwner.activeOrderCount;++i)
            activationOwner.activeOrder[i]=activationOwner.activeOrder[i+1U];
        activationOwner.activeOrder[activationOwner.activeOrderCount-1U]=sprite;
    }else{
        activationOwner.activeBits[sprite>>3U]|=(uint8_t)(1U<<(sprite&7U));
        activationOwner.activeOrder[activationOwner.activeOrderCount++]=sprite;
        ++activationOwner.activatedCount;
    }
    printf("[MONSTERACT] REVIVE sprite=%u order=%u existing=%u\n",
        (unsigned)sprite,(unsigned)activationOwner.activeOrderCount-1U,(unsigned)already);
    return 1;
}

void EspNativeGameplayMonsterActivation_reset(void) {
    captureOwner=NULL;
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    EspRedrawAudit_event(ESP_REDRAW_ACTIVATION);
#endif
    soundRestoreBaseline=0U;
    memset(&activationOwner, 0, sizeof(activationOwner));
    activationOwner.filtered.lastAttackerSpriteIndex =
        MONSTER_ACTIVATION_NO_SPRITE;
    activationOwner.selectedSprite = MONSTER_ACTIVATION_NO_SPRITE;
}

int EspNativeGameplayMonsterActivation_snapshotShapeValid(
    const EspNativeGameplayMonsterActivationSnapshot* snapshot,
    uint32_t expectedArenaFNV1a) {
    uint8_t expectedBits[MONSTER_ACTIVATION_BYTES];
    uint32_t i;

    if (snapshot == NULL || expectedArenaFNV1a == 0U ||
        snapshot->sourceArenaFNV1a != expectedArenaFNV1a ||
        snapshot->stateFNV1a == 0U || snapshot->reserved0 != 0U ||
        snapshot->activeOrderCount > MONSTER_ACTIVATION_MAX_ORDER ||
        snapshot->activatedCount != snapshot->activeOrderCount ||
        activationSnapshotFNV(snapshot) != snapshot->stateFNV1a) {
        return 0;
    }

    memset(expectedBits, 0, sizeof(expectedBits));
    for (i = 0U; i < snapshot->activeOrderCount; ++i) {
        const uint16_t spriteIndex = snapshot->activeOrder[i];
        const uint8_t mask = (uint8_t)(1U << (spriteIndex & 7U));
        if (spriteIndex >= MONSTER_ACTIVATION_MAX_SPRITES ||
            (expectedBits[spriteIndex >> 3] & mask) != 0U) {
            return 0;
        }
        expectedBits[spriteIndex >> 3] |= mask;
    }
    if (memcmp(expectedBits, snapshot->activeBits,
               sizeof(expectedBits)) != 0) {
        return 0;
    }
    for (i = snapshot->activeOrderCount;
         i < MONSTER_ACTIVATION_MAX_ORDER; ++i) {
        if (snapshot->activeOrder[i] != 0U) return 0;
    }
    return 1;
}

int EspNativeGameplayMonsterActivation_snapshot(
    EspNativeGameplayMonsterActivationSnapshot* outSnapshot) {
    if (captureOwner || outSnapshot == NULL || !ensureArena()) return 0;

    memset(outSnapshot, 0, sizeof(*outSnapshot));
    outSnapshot->sourceArenaFNV1a = activationOwner.sourceArenaFNV1a;
    memcpy(outSnapshot->activeBits, activationOwner.activeBits,
           sizeof(outSnapshot->activeBits));
    memcpy(outSnapshot->activeOrder, activationOwner.activeOrder,
           activationOwner.activeOrderCount *
               sizeof(outSnapshot->activeOrder[0]));
    outSnapshot->activatedCount =
        (uint16_t)activationOwner.activatedCount;
    outSnapshot->activeOrderCount = activationOwner.activeOrderCount;
    outSnapshot->stateFNV1a = activationSnapshotFNV(outSnapshot);
    return EspNativeGameplayMonsterActivation_snapshotShapeValid(
        outSnapshot, activationOwner.sourceArenaFNV1a);
}

int EspNativeGameplayMonsterActivation_restoreSnapshot(
    const EspNativeGameplayMonsterActivationSnapshot* snapshot) {
    const EspMapRuntimeView* runtime = EspMapRuntime_view();

    if (captureOwner || runtime == NULL || runtime->arenaFNV1a == 0U ||
        !EspNativeGameplayMonsterActivation_snapshotShapeValid(
            snapshot, runtime->arenaFNV1a)) {
        return 0;
    }

    EspNativeGameplayMonsterActivation_reset();
    activationOwner.sourceArenaFNV1a = runtime->arenaFNV1a;
    memcpy(activationOwner.activeBits, snapshot->activeBits,
           sizeof(activationOwner.activeBits));
    memcpy(activationOwner.activeOrder, snapshot->activeOrder,
           sizeof(activationOwner.activeOrder));
    activationOwner.activatedCount = snapshot->activatedCount;
    activationOwner.activeOrderCount = snapshot->activeOrderCount;
    soundRestoreBaseline = snapshot->activeOrderCount;
    activationOwner.active = 1U;

    printf("[MONSTERACT] RESTORE arena=%08x activeCount=%u orderCount=%u stateFNV=%08x source=checkpoint-v9 producerCounters=fresh selection=clear\n",
           (unsigned int)activationOwner.sourceArenaFNV1a,
           (unsigned int)activationOwner.activatedCount,
           (unsigned int)activationOwner.activeOrderCount,
           (unsigned int)snapshot->stateFNV1a);
    return 1;
}

void EspNativeGameplayMonsterActivation_selectOnly(uint16_t spriteIndex) {
    activationOwner.selectedSprite = spriteIndex;
    activationOwner.selectionActive = 1U;
}

void EspNativeGameplayMonsterActivation_clearSelection(void) {
    activationOwner.selectedSprite = MONSTER_ACTIVATION_NO_SPRITE;
    activationOwner.selectionActive = 0U;
}

void EspNativeGameplayMonsterActivation_overrideTurnCounters(
    uint32_t movementDeferredTurns,
    uint32_t noAttackTurns) {
    if (activationOwner.filtered.active != 1U) return;
    activationOwner.filtered.movementDeferredTurns = movementDeferredTurns;
    activationOwner.filtered.noAttackTurns = noAttackTurns;
}

void EspNativeGameplayMonsterActivation_clearTurnCounterOverride(void) {
    if (activationOwner.filtered.active != 1U) return;
    activationOwner.filtered.movementDeferredTurns =
        activationOwner.producerMovementDeferredTurns;
    activationOwner.filtered.noAttackTurns =
        activationOwner.producerNoAttackTurns;
}

int EspNativeGameplayMonsterActivation_serviceTurn(void) {
    const EspNativeGameplayMonsterTurnView* actual;
    uint32_t newProbeCount;

    /* A successfully committed destructible player attack uses the existing
     * pass-request transport only after its action-service rollback window is
     * closed. This explicit service runs immediately after the MonsterTurn
     * producer, replacing the historical side effect hidden in Turn_view(). */
    if(captureOwner)return 0;
    (void)EspNativeGameplayDestructibleTurn_flush();
    actual = EspNativeGameplayMonsterTurn_view();

    if (actual == NULL || actual->active != 1U ||
        actual->sourceArenaFNV1a == 0U) {
        activationOwner.filtered.active = 0U;
        return 0;
    }

    if (activationOwner.active == 0U ||
        activationOwner.sourceArenaFNV1a != actual->sourceArenaFNV1a) {
        resetForArena(actual->sourceArenaFNV1a);
    }

    activationOwner.filtered = *actual;
    activationOwner.producerMovementDeferredTurns =
        actual->movementDeferredTurns;
    activationOwner.producerNoAttackTurns = actual->noAttackTurns;

    if (actual->attackProbes < activationOwner.actualAttackProbesSeen) {
        /* A producer reset inside the same arena should never happen. Reset the
         * delivery counters rather than replaying an unknown historical probe. */
        activationOwner.actualAttackProbesSeen = actual->attackProbes;
        activationOwner.deliveredAttackProbes = 0U;
        printf("[MONSTERACT] RESET producerProbes=%u cause=producer-counter-regressed failClosed=yes\n",
               (unsigned int)actual->attackProbes);
    }

    newProbeCount = actual->attackProbes - activationOwner.actualAttackProbesSeen;
    if (newProbeCount > 1U) {
        activationOwner.actualAttackProbesSeen = actual->attackProbes;
        ++activationOwner.deferredCount;
        printf("[MONSTERACT] DEFER actualProbe=%u gap=%u cause=probe-sequence-gap delivered=%u mutation=no rngConsumed=0\n",
               (unsigned int)actual->attackProbes,
               (unsigned int)newProbeCount,
               (unsigned int)activationOwner.deliveredAttackProbes);
    }
    else if (newProbeCount == 1U) {
        activationOwner.actualAttackProbesSeen = actual->attackProbes;
        if (actual->lastAttackerSpriteIndex != MONSTER_ACTIVATION_NO_SPRITE &&
            isActivated(actual->lastAttackerSpriteIndex)) {
            ++activationOwner.deliveredAttackProbes;
            printf("[MONSTERACT] DELIVER actualProbe=%u deliveredProbe=%u sprite=%u reason=%u activated=yes\n",
                   (unsigned int)actual->attackProbes,
                   (unsigned int)activationOwner.deliveredAttackProbes,
                   (unsigned int)actual->lastAttackerSpriteIndex,
                   (unsigned int)actual->lastReason);
        }
        else {
            ++activationOwner.deferredCount;
            printf("[MONSTERACT] ACTIVATION-DEFER actualProbe=%u sprite=%u reason=%u active=no deferred=%u mutation=no rngConsumed=0\n",
                   (unsigned int)actual->attackProbes,
                   (unsigned int)actual->lastAttackerSpriteIndex,
                   (unsigned int)actual->lastReason,
                   (unsigned int)activationOwner.deferredCount);
        }
    }

    activationOwner.filtered.attackProbes =
        activationOwner.deliveredAttackProbes;
    return 1;
}

const EspNativeGameplayMonsterTurnView*
EspNativeGameplayMonsterActivation_turnView(void) {
    if (activationOwner.filtered.active != 1U ||
        activationOwner.filtered.sourceArenaFNV1a == 0U ||
        activationOwner.filtered.sourceArenaFNV1a !=
            activationOwner.sourceArenaFNV1a) {
        return NULL;
    }
    return &activationOwner.filtered;
}
