#ifndef ESP_NATIVE_SUBTYPE10_WORLD_H
#define ESP_NATIVE_SUBTYPE10_WORLD_H

#include "esp_native_subtype10_reservation.h"
#include "esp_native_monster_turn_roster.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Persistent logical history, owned together because reservation validity
 * depends on lifecycle. DeathOrigins remains in MonsterCombat. Pending cast,
 * pause, sight and UI intents are transient and must keep their own owners.
 * This is an in-memory owner, NOT a SAVE wire format. */
typedef struct EspNativeSubtype10World_s {
    EspNativeMonsterLifecycle lifecycle;
    EspNativeSubtype10Reservations reservations;
} EspNativeSubtype10World;

/* Pure composition leaf for a caller-owned outer radial candidate.
 * Each invocation sees the staged external views BEFORE this parent's
 * death. After staging SPECIAL provenance and spatial changes, the caller
 * must validate the candidate against the new views before the next hit.
 * No session admission, resident publication or RNG occurs here.
 * Supports in-place candidate advancement, with outputs untouched on refusal.
 * The outer transaction still needs an authenticated resident commit/inverse. */
static inline int EspNativeSubtype10World_stageSubtype7Family(
    EspNativeSubtype10World* candidate,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    uint16_t parent,uint32_t roll,unsigned firstBlocked,unsigned secondBlocked,
    uint8_t* classify){
    if(!candidate||!classify)return 0;
    EspNativeMonsterLifecycle next;
    uint8_t result;
    if(!EspNativeSubtype10Reservations_prepareSubtype7Family(
        &candidate->reservations,&candidate->lifecycle,monsters,positions,
        origins,parent,roll,firstBlocked,secondBlocked,&next,&result))return 0;
    candidate->lifecycle=next;
    *classify=result;
    return 1;
}

/* Current checkpoint admission, never an old-save migration. */
int EspNativeSubtype10World_checkpointValid(const EspNativeSubtype10World* candidate,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,const uint16_t* observed,uint32_t observedCount);
int EspNativeSubtype10World_beginCheckpoint(const EspNativeSubtype10World* candidate,
    const EspNativeGameplayMonsterView* monsters,const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,const uint16_t* observed,uint32_t observedCount);
int EspNativeGameplayMonsterCombat_restoreHistory(uint32_t arena,
    const EspNativeMonsterLifecycle* lifecycle,const EspNativeSubtype10DeathOrigins* origins);
typedef enum EspNativeSubtype10WorldSource_e {
    ESP_SUBTYPE10_WORLD_FRESH_MAP=1,
    ESP_SUBTYPE10_WORLD_LEGACY_LOAD=2
} EspNativeSubtype10WorldSource;

/* Explicit session-boundary operations. FRESH_MAP is a caller guarantee
 * from the true map bootstrap,
 * never an inference from living HP, empty drops, or matching arena. A
 * legacy LOAD binds unknown history even if every monster is alive.
 * No lazy initialization, no replacement of an existing same/different
 * arena, no SAVE upgrade, and no weapon18 admission in this milestone.
 * Caller must own the complete serialized map transition. */
int EspNativeSubtype10World_begin(EspNativeSubtype10WorldSource source,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Fresh bootstrap after the actual MonsterState generation, before action
 * dispatch. The renderer may already have activated a prefix in its original
 * first-visible order; import that actual order atomically, not a rescan.
 * A zero-enemy map owns neither MonsterState nor Position allocations.
 * All views are borrowed from the serialized session; no SAVE migration. */
int EspNativeSubtype10World_beginFreshMap(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* activeSprites, uint32_t activeCount);

/* Pure borrow of the actual private MonsterCombat provenance for initial
 * fresh admission only; rejects pending/splash or wrong bound arena. */
const EspNativeSubtype10DeathOrigins*
EspNativeSubtype10World_freshDeathOrigins(uint32_t arena);

/* Same pure quiescent borrow predicate as bootstrap; does not establish
 * freshness, empty history, or authority inside pending combat/splash. */
const EspNativeSubtype10DeathOrigins*
EspNativeSubtype10World_quiescentDeathOrigins(uint32_t arena);

/* Historical checkpoint admission after authoritative topology/monster
 * restoration. A zero-enemy map owns no MonsterState or Position allocation;
 * only this boundary may construct its empty logical roster from the arena
 * and the independently supplied topology count. Nonempty views must match.
 * Never call for a fresh map, even if a legacy checkpoint has no dead enemies. */
int EspNativeSubtype10World_beginLegacyLoad(uint32_t arena, uint32_t enemyCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions);

typedef enum EspNativeSubtype10LivingTransition_e {
    ESP_SUBTYPE10_LIVING_ACTIVATE=1,
    ESP_SUBTYPE10_LIVING_DEACTIVATE=2
} EspNativeSubtype10LivingTransition;

typedef enum EspNativeSubtype10LivingResult_e {
    ESP_SUBTYPE10_LIVING_INVALID=0,
    ESP_SUBTYPE10_LIVING_UNCHANGED=1,
    ESP_SUBTYPE10_LIVING_COMMITTED=2
} EspNativeSubtype10LivingResult;

/* Commit-only mutation of a living member at an authenticated, serialized
 * gameplay boundary. Caller supplies already acquired authoritative views and
 * the actual MonsterCombat origins. No ensure, rendering, RNG, sound, turn,
 * allocation, or historical activation-gate mutation. The enclosing caller
 * must have completed fallible work (or own the joint rollback); never call
 * from a speculative render or infer a deactivation from visibility.
 * UNKNOWN history, stale/mismatched owners and dead members reject unchanged.
 * The two ring orders alone may change; DROP-ONCE/reservations/fate/gib
 * history are preserved exactly. Not an admission predicate for resurrection.
 * Production composition is a separate transaction milestone. */
EspNativeSubtype10LivingResult EspNativeSubtype10World_commitLivingTransition(
    EspNativeSubtype10LivingTransition transition,uint16_t sprite,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Commit an ordered batch of distinct living sprite IDs after the enclosing
 * gameplay owner has completed its fallible work. Existing active members
 * are idempotent and do not move; new members append in supplied order.
 * All inputs (including the last member) are checked before any world write.
 * Borrowed views must remain authoritative and stable for this serialized
 * call. This leaf neither captures renderer observations nor authenticates
 * their producer/transaction; that belongs to the enclosing owner. */
EspNativeSubtype10LivingResult EspNativeSubtype10World_commitActivationBatch(
    const uint16_t* sprites,uint32_t count,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Reconcile the already published append-only visibility order at a
 * quiescent outer service boundary. Only new living members may append;
 * previously recorded dead observations are filtered, never reactivated.
 * UNKNOWN, an incomplete/reordered prefix and inconsistent external owners
 * fail unchanged. This is not a renderer callback or a history migration. */
EspNativeSubtype10LivingResult EspNativeSubtype10World_reconcileObserved(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount);

/* Read-only production turn receipt. The living gate projection must
 * match the exact ordered world ring; retained dead slots stay in place
 * for stable scheduler ordinals. A refusal leaves the output untouched. */
int EspNativeSubtype10World_captureTurnRoster(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount,
    EspNativeMonsterTurnRoster* out);

/* Publication of a death already committed by the generic combat owner.
 * The current visibility gate supplies its actual historical observation
 * order. This bridge is valid while that gate is append-only for living
 * members. It grants no right to resurrect and rebuilds no legacy history.
 * The native corpse-pile plan updates logical fate in the
 * committed batch; the combat owner mirrors hidden fates to presentation
 * only after COMMITTED. No additional damage, RNG or drop is applied.
 * The enclosing caller must have closed its render/drop transaction.
 * A refusal leaves the whole common world byte-identical. */
typedef enum EspNativeMonsterDeathHistoryResult_e {
    ESP_MONSTER_DEATH_HISTORY_INVALID=0,
    ESP_MONSTER_DEATH_HISTORY_UNKNOWN=1,
    ESP_MONSTER_DEATH_HISTORY_COMMITTED=2
} EspNativeMonsterDeathHistoryResult;

/* Compact journal for deaths already committed by one combat sequence.
 * The ordinal is tied to the caller's unchanged immutable roster. Only
 * the low byte of the real roll participates in drop entitlement. */
typedef struct EspNativeMonsterDeathHistoryEvent_s {
    uint8_t ordinal, dropByte;
} EspNativeMonsterDeathHistoryEvent;

EspNativeMonsterDeathHistoryResult EspNativeSubtype10World_recordCommittedDeaths(
    const EspNativeMonsterDeathHistoryEvent* events,uint16_t eventCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount);

EspNativeMonsterDeathHistoryResult EspNativeSubtype10World_recordCommittedDeath(
    uint16_t sprite,uint32_t dropRoll,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount);

/* Subtype7 common-history publication. This does not publish the separate
 * subtype7 catalog, MonsterState, Combat death origins, spatial receipts or
 * renderer capture. The enclosing serialized transaction must already have
 * staged those external effects and hold their exact inverse; nothing may
 * observe the intermediate world before closure.
 *
 * The journal is caller-owned (not resident or SAVE), contains one 404 B
 * before-image and an exact candidate, and binds its session to a borrowed
 * MonsterState/Position view and the external SPECIAL origin image. The
 * candidate is prepared against the original LIVE parent before that
 * external owner's death publication. Stale/UNKNOWN or non-SPECIAL images
 * refuse unchanged. A successful rollback is one-time and refuses if any
 * owner diverged since publication. The journal must stay at the same address
 * AND its before/after images, staged origins, arena, epoch, parent and pendingFamily must remain byte-exact
 * until abort/rollback/finish; changing those fields fails closed. The outer
 * caller may restore an accidentally modified journal in place to retry.
 * This integrity fingerprint is not cryptographic. */
typedef struct EspNativeSubtype10Subtype7Journal_s {
    EspNativeSubtype10World before;
    EspNativeSubtype10World after;
    EspNativeSubtype10DeathOrigins stagedOrigins; /* ordinal-keyed expected deaths */
    uint32_t arena;
    uint32_t epoch;
    uint16_t parent; /* first special parent or UINT16_MAX */
    uint16_t pendingFamily; /* sprite + 1; zero when placement resolved */
    uint8_t open;
    uint8_t reserved;
} EspNativeSubtype10Subtype7Journal;

/* Begin a mixed death transaction before the first external mutation.
 * The detached candidate starts empty. Empty commit/borrow is refused.
 * Only the serialized outer owner may stage subsequent external mutations. */
int EspNativeSubtype10World_beginDeathJournal(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10Subtype7Journal* out);

/* Stage externally committed ordinary deaths in the SAME open transaction.
 * The existing history validator checks ordering, drops and reservations.
 * Earlier staged deaths must retain their exact provenance. No resident
 * write; failed staging leaves the candidate byte-identical. */
int EspNativeSubtype10World_extendCommittedDeaths(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeMonsterDeathHistoryEvent* events,uint16_t eventCount,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const uint16_t* observed,uint32_t observedCount);

/* Caller must have validated authored parent/children and birth flags via
 * the subtype7 catalog and occupancy owner, rather than deriving them here.
 * No owner writes on prepare. The provisional parent is still LIVE. */
int EspNativeSubtype10World_prepareSubtype7(
    uint16_t parent,uint32_t dropRoll,
    unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    EspNativeSubtype10Subtype7Journal* out,uint8_t* classify);

/* Extend the SAME open caller-owned journal during a serialized radial
 * sequence. Earlier SPECIAL parents must already be published to the borrowed
 * MonsterState/origin views; the next parent is still LIVE. The common world
 * stays at journal.before until the final commit. On refusal neither journal,
 * classify nor resident world changes. On success the new candidate is
 * re-sealed in place; no additional resident owner, image or RNG.
 * The outer caller owns ALL spatial/birth/MonsterCombat inverses. */
int EspNativeSubtype10World_extendSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    uint16_t parent,uint32_t dropRoll,
    unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint8_t* classify);

/* Two-phase adapter for existing spatial owners. Start the family while its
 * root is LIVE, without guessing the later spatial result. Complete only
 * after the caller staged the real death and obtained the spatial receipt.
 * While placement is unresolved no borrow, extension or commit is allowed.
 * The caller still owns all external receipts and their inverses. */
int EspNativeSubtype10World_deferSubtype7Placement(
    EspNativeSubtype10Subtype7Journal* journal,
    uint16_t parent,uint32_t dropRoll,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,uint8_t* classify);
/* Pure preflight for the serialized spatial publisher, after the external
 * parent death is staged. No mutation, allocation or lazy owner admission. */
int EspNativeSubtype10World_canCompleteSubtype7Placement(
    const EspNativeSubtype10Subtype7Journal* journal,uint16_t parent,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);
int EspNativeSubtype10World_completeSubtype7Placement(
    EspNativeSubtype10Subtype7Journal* journal,
    uint16_t parent,unsigned firstBlocked,unsigned secondBlocked,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Read-only validated lease of the fully staged common-history candidate
 * for the enclosing subtype7 BirthBatch LifeRead provider. The caller must
 * have staged ALL parents dead SPECIAL in its external MonsterCombat owner.
 * The resident common world remains unchanged; every new hidden parent is
 * authenticated against the original before-image and actual external
 * MonsterState/Position/provenance. No allocation, RNG, renderer or SAVE.
 * Returns zero without touching *out on stale/partial/tampered input.
 * The borrowed pointer is valid only until the next extend, commit,
 * rollback, abort or finish; never retain it across owner mutations.
 * This is NOT a right to publish the catalog or activate a child. */
int EspNativeSubtype10World_borrowSubtype7Candidate(
    const EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins,
    const EspNativeSubtype10World** out);

/* Abandon an uncommitted candidate after restoring any staged external
 * mutations. An open journal blocks session retirement. */
int EspNativeSubtype10World_abortSubtype7(
    EspNativeSubtype10Subtype7Journal* journal);

/* Called only after parent MonsterState.alive becomes zero and the actual
 * Combat origin is SPECIAL. All staged spatial changes are private. */
int EspNativeSubtype10World_commitSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* The outer caller must first restore the external MonsterState and origin
 * to the exact original pre-death image, then call this inverse while no
 * renderer/turn services have observed the transaction. */
int EspNativeSubtype10World_rollbackSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Seal a committed common lifecycle transaction only AFTER the enclosing
 * subtype7 spatial/catalog/MonsterCombat publication is complete. Refuse on
 * stale resident owners; a successful seal releases the session lock and
 * invalidates the caller-owned journal. No further rollback is possible. */
int EspNativeSubtype10World_finishSubtype7(
    EspNativeSubtype10Subtype7Journal* journal,
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins);

/* Pure identity borrow for explicit serialized session teardown, including
 * failed admission after the immutable runtime has ceased to be available. */
/* Generic synchronous revival using the existing native reservation and
 * publication owners. A single nearby eligible corpse is attempted per
 * member, without a new RNG draw. Callback commits the actual topology,
 * record, origins and gate or refuses unchanged. The candidate is borrowed
 * only during the call; success is followed by the infallible world copy. */
typedef int (*EspNativeMonsterRevivalCommit)(void* context,
    EspNativeMonsterLifecycle* lifecycle, EspNativeSubtype10Reservations* claims,
    uint16_t target);
int EspNativeSubtype10World_tryRevive(
    const EspNativeGameplayMonsterView* monsters,
    const EspNativeGameplayMonsterPositionView* positions,
    const EspNativeSubtype10DeathOrigins* origins, uint16_t caster,
    int16_t playerX, int16_t playerY, EspNativeSubtype10TileTypes readTypes,
    void* occupancyContext, EspNativeMonsterRevivalCommit publish,
    void* context, uint16_t* outTarget);

uint32_t EspNativeSubtype10World_boundArena(void);

/* Pure read of the bound history, including UNKNOWN. Not a readiness
 * predicate: later consumers must cross-check live owners and provider.
 * Returned pointer is borrowed only within a serialized owner operation. */
const EspNativeSubtype10World* EspNativeSubtype10World_view(uint32_t arena);

/* Retire the exact bound arena only after all transactions are quiescent.
 * Same-arena reload still requires explicit retirement at the boundary.
 * No forced reset or hidden replacement on read. */
int EspNativeSubtype10World_retire(uint32_t arena);

#ifdef __cplusplus
}
#endif
#endif
