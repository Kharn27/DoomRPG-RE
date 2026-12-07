/* Host-only: all monster families share one audio lifecycle.
 * Sound sight = high-subtype newly activated once; idle = sparse active. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_audio_intent.h"
#include "esp_native_monster_ambience.h"
#include "DoomRPG.h"
static uint32_t fakeBootMs;
int64_t esp_timer_get_time(void) {return (int64_t)fakeBootMs*1000LL;}

static EspNativeGameplayMonsterRecord fakeRecords[6];
static EspNativeGameplayMonsterView fakeView;
static uint16_t order[6];
static uint32_t activeCount,restored;
static int soundOn=1;
static uint32_t published;
static uint16_t lastId;
static uint8_t lastPriority;
static uint32_t sightCount,idleCount;

const EspNativeGameplayMonsterView* EspNativeGameplayMonsterState_view(void) {
    return fakeView.sourceArenaFNV1a!=0U ? &fakeView : NULL;
}
const EspNativeGameplayMonsterRecord* EspNativeGameplayMonsterState_find(uint16_t sprite) {
    for (unsigned i=0;i<6U;++i)
        if (fakeRecords[i].spriteIndex==sprite) return &fakeRecords[i];
    return NULL;
}
uint32_t EspNativeGameplayMonsterActivation_count(void) {return activeCount;}
uint32_t EspNativeGameplayMonsterActivation_soundRestoreBaseline(void) {return restored;}
int EspNativeGameplayMonsterActivation_getOrdered(uint32_t n,uint16_t* sprite) {
    if (n>=activeCount || sprite==NULL) return 0;
    *sprite=order[n];return 1;
}
int EspNativeAudioIntent_isSoundEnabled(void) {return soundOn;}
int EspNativeAudioIntent_publish(uint16_t id,uint8_t flags,uint8_t priority) {
    (void)flags;
    assert(id!=0U);
    ++published;lastId=id;lastPriority=priority;
    if (priority==3U) ++sightCount;
    if (priority==1U) ++idleCount;
    return 1;
}

static void setup(uint32_t arena) {
    EspNativeMonsterAmbience_service(0U,0,0);
    memset(fakeRecords,0,sizeof(fakeRecords));
    memset(&fakeView,0,sizeof(fakeView));
    fakeView.sourceArenaFNV1a=arena;
    fakeView.count=6U;
    fakeView.records=fakeRecords;
    for (unsigned i=0;i<6U;++i) {
        fakeRecords[i].spriteIndex=(uint16_t)(100U+i);
        fakeRecords[i].alive=1U;
        order[i]=(uint16_t)(100U+i);
    }
    published=0U;lastId=0U;activeCount=0U;restored=0U;
    sightCount=0U;idleCount=0U;soundOn=1;
}
int main(void) {
    setup(0x12345678U);
    fakeRecords[0].mType=3U;fakeRecords[0].subtype=3U; /* Imp, 5070|5071 */
    fakeRecords[1].mType=5U;fakeRecords[1].subtype=5U; /* Pinky, 5093 */
    fakeRecords[2].mType=6U;fakeRecords[2].subtype=6U; /* Malwrath, 5097 */
    fakeRecords[3].mType=1U;fakeRecords[3].subtype=1U; /* Hellhound */
    EspNativeMonsterAmbience_service(100U,1,1);
    assert(published==0U);
    activeCount=2U; /* one visual frame activates Imp+Pinky: highest is Pinky */
    EspNativeMonsterAmbience_service(150U,1,1);
    assert(published==1U && sightCount==1U && lastId==5093U && lastPriority==3U);
    assert(EspNativeMonsterAmbience_sightSettling(101U,150U));
    assert(EspNativeMonsterAmbience_sightSettling(101U,499U));
    assert(!EspNativeMonsterAmbience_sightSettling(101U,500U));
    /* A same-frame Imp must wait even though the Pinky won the ONE sight
     * sound: this is the exact zombie+other-monster field regression. */
    assert(EspNativeMonsterAmbience_sightSettling(100U,151U));
    assert(EspNativeMonsterAmbience_sightSettling(100U,499U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,500U));
    assert(!EspNativeMonsterAmbience_sightSettling(102U,151U));
    /* A confirmed first door frame pumps sight while idle is disabled.
     * Subsequent animation frames and the later main-loop tick are deduped. */
    EspNativeMonsterAmbience_service(250U,1,0);
    EspNativeMonsterAmbience_service(450U,1,0);
    EspNativeMonsterAmbience_service(1000U,1,1);
    assert(published==1U); /* no duplicate on later door frames or main loop */
    activeCount=3U;
    EspNativeMonsterAmbience_service(1200U,1,1);
    assert(sightCount==2U && lastId==5097U); /* only new Malwrath */
    assert(EspNativeMonsterAmbience_sightSettling(102U,1549U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,1201U));
    assert(!EspNativeMonsterAmbience_sightSettling(102U,1550U));
    /* Initial timer 8100ms from first gameplay tick. */
    EspNativeMonsterAmbience_service(8100U,1,0);
    assert(idleCount==0U); /* combat/modal defers idle, not sight */
    EspNativeMonsterAmbience_service(8100U,1,1);
    assert(idleCount==1U && lastPriority==1U);
    assert(lastId==5069U || lastId==5108U); /* Imp or Pinky/Malwrath idle */
    EspNativeMonsterAmbience_service(8101U,1,1);
    assert(idleCount==1U); /* bounded interval, not per loop */
    /* SOUND OFF consumes newly activated status without replay later. */
    soundOn=0;activeCount=4U;
    EspNativeMonsterAmbience_service(9500U,1,1);
    soundOn=1;
    EspNativeMonsterAmbience_service(9501U,1,1);
    assert(sightCount==2U);

    /* LOAD restores three already-active monsters; no sight blast. */
    setup(0x12345678U);
    fakeRecords[3].mType=1U;
    fakeRecords[3].subtype=1U;
    activeCount=3U;restored=3U;
    EspNativeMonsterAmbience_service(15000U,1,1);
    assert(published==0U);
    assert(!EspNativeMonsterAmbience_sightSettling(102U,15000U));
    activeCount=4U;
    EspNativeMonsterAmbience_service(15001U,1,1);
    assert(sightCount==1U && lastId==5087U);
    /* New map arena restarts the 8-second initial idle timer and guard. */
    fakeView.sourceArenaFNV1a=0xaabbccddU;activeCount=1U;restored=0U;
    EspNativeMonsterAmbience_service(16000U,1,1);
    assert(sightCount==2U);
    assert(!EspNativeMonsterAmbience_sightSettling(103U,16000U));

    /* Reproduction from CYD: a Zombie subtype 0 (sprite 100) and Imp
     * subtype 3 (sprite 101) activate in one render batch. Only one Imp
     * cry is played, but BOTH attack poses must wait until t=500. */
    setup(0x87654321U);
    fakeRecords[0].mType=0U;fakeRecords[0].subtype=0U; /* Zombie */
    fakeRecords[1].mType=3U;fakeRecords[1].subtype=3U; /* Imp */
    fakeRecords[2].mType=5U;fakeRecords[2].subtype=5U; /* Pinky */
    EspNativeMonsterAmbience_service(100U,1,0);
    activeCount=2U;
    EspNativeMonsterAmbience_service(150U,1,0);
    assert(sightCount==1U && (lastId==5070U || lastId==5071U));
    assert(EspNativeMonsterAmbience_sightSettling(100U,150U));
    assert(EspNativeMonsterAmbience_sightSettling(101U,499U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,500U));
    assert(!EspNativeMonsterAmbience_sightSettling(102U,200U));
    /* A second newly visible group arrives DURING the first 350ms hold.
     * The earlier cohort still expires on schedule, independently. */
    activeCount=3U;
    EspNativeMonsterAmbience_service(300U,1,0);
    assert(sightCount==2U && lastId==5093U);
    assert(EspNativeMonsterAmbience_sightSettling(100U,499U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,500U));
    assert(EspNativeMonsterAmbience_sightSettling(102U,649U));
    assert(!EspNativeMonsterAmbience_sightSettling(102U,650U));

    /* Four overlapping cohorts fit in fixed slots; the fifth must safely
     * merge with the latest, NEVER evict a live earlier sight hold. */
    setup(0x55667788U);
    EspNativeMonsterAmbience_service(50U,1,0);
    for (uint32_t i=0U;i<5U;++i) {
        activeCount=i+1U;
        EspNativeMonsterAmbience_service(100U+i*50U,1,0);
    }
    assert(sightCount==5U);
    assert(EspNativeMonsterAmbience_sightSettling(100U,449U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,450U));
    assert(EspNativeMonsterAmbience_sightSettling(103U,649U));
    assert(EspNativeMonsterAmbience_sightSettling(104U,649U));
    assert(!EspNativeMonsterAmbience_sightSettling(103U,650U));
    assert(!EspNativeMonsterAmbience_sightSettling(104U,650U));
    EspNativeMonsterAmbience_service(700U,0,0);
    assert(!EspNativeMonsterAmbience_sightSettling(104U,700U));
    /* #503: real guard uses an absolute publication deadline, not a
     * per-poll countdown. Exercise the exact UINT32 rollover, late first
     * observation, repeated service and reset without changing the owner. */
    setup(0x50300001U);
    fakeRecords[0].mType=3U;fakeRecords[0].subtype=3U;
    EspNativeMonsterAmbience_service(UINT32_MAX-200U,1,0);
    activeCount=1U;
    EspNativeMonsterAmbience_service(UINT32_MAX-100U,1,0);
    assert(sightCount==1U);
    /* (UINT32_MAX - 100) + 350 wraps to 249. */
    assert(EspNativeMonsterAmbience_sightSettling(100U,UINT32_MAX));
    assert(EspNativeMonsterAmbience_sightSettling(100U,0U));
    assert(EspNativeMonsterAmbience_sightSettling(100U,248U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,249U));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,900U));
    EspNativeMonsterAmbience_service(901U,1,0);
    assert(sightCount==1U && !EspNativeMonsterAmbience_sightSettling(100U,901U));

    /* First query after a deliberately late service must not restart hold. */
    setup(0x50300002U);
    fakeRecords[0].mType=3U;fakeRecords[0].subtype=3U;
    EspNativeMonsterAmbience_service(100U,1,0);
    activeCount=1U;
    EspNativeMonsterAmbience_service(200U,1,0);
    EspNativeMonsterAmbience_service(700U,1,0);
    assert(sightCount==1U && !EspNativeMonsterAmbience_sightSettling(100U,700U));
    activeCount=2U;
    soundOn=0;
    EspNativeMonsterAmbience_service(701U,1,0);
    assert(!EspNativeMonsterAmbience_sightSettling(101U,701U));
    soundOn=1;
    EspNativeMonsterAmbience_service(702U,1,0);
    assert(sightCount==1U && !EspNativeMonsterAmbience_sightSettling(101U,702U));
    activeCount=3U;
    EspNativeMonsterAmbience_service(703U,1,0);
    assert(sightCount==2U && EspNativeMonsterAmbience_sightSettling(102U,703U));
    EspNativeMonsterAmbience_service(704U,0,0);
    assert(!EspNativeMonsterAmbience_sightSettling(102U,704U));
    /* Actual process clock and guard with a 20s boot/engine epoch offset. */
    setup(0x50300003U);
    fakeRecords[0].mType=3U;fakeRecords[0].subtype=3U;
    fakeBootMs=20000U;
    assert(DoomRPG_GetUpTimeMS()==0U);
    assert(DoomRPG_GetTimeMS()==20000U);
    fakeBootMs=70000U;
    EspNativeMonsterAmbience_service(DoomRPG_GetTimeMS(),1,0);
    activeCount=1U;
    EspNativeMonsterAmbience_service(DoomRPG_GetTimeMS(),1,0);
    assert(sightCount==1U);
    fakeBootMs=70349U;
    assert(EspNativeMonsterAmbience_sightSettling(100U,DoomRPG_GetTimeMS()));
    fakeBootMs=70350U;
    assert(EspNativeMonsterAmbience_sightSettling(100U,DoomRPG_GetUpTimeMS()));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,DoomRPG_GetTimeMS()));
    fakeBootMs=90350U;
    assert(!EspNativeMonsterAmbience_sightSettling(100U,DoomRPG_GetUpTimeMS()));
    assert(!EspNativeMonsterAmbience_sightSettling(100U,DoomRPG_GetTimeMS()));
    assert(sightCount==1U);
    puts("[MONSTERAMBIENT-CLOCK] PASS real clock/guard, boot epoch +20000ms, exact 350ms expiry, old comparison delayed 20000ms");
    puts("[MONSTERAMBIENT-HOST] PASS one winner sound, all sight-cohort guards, independent overlap, bounded saturation, idle, SOUND OFF, LOAD and arena reset");
    return 0;
}
