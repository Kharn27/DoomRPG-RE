/* Actual ActivationGate TU, controlled runtime and producer only. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "esp_map_runtime.h"
#include "esp_native_gameplay_monster_activation.h"
#include "esp_native_gameplay_monster_state.h"

_Static_assert(ESP_NATIVE_MONSTER_ACTIVATION_CAPTURE_MAX==
    ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT,"roster capacity");
static EspMapRuntimeView runtime;
static EspNativeGameplayMonsterTurnView producer;
static unsigned flushes;
const EspMapRuntimeView* EspMapRuntime_view(void){return &runtime;}
const EspNativeGameplayMonsterTurnView* EspNativeGameplayMonsterTurn_view(void){return &producer;}
int EspNativeGameplayDestructibleTurn_flush(void){++flushes;return 1;}

#define BEGIN(c) EspNativeGameplayMonsterActivation_beginCapture(arena,c)
#define READ(c,t) EspNativeGameplayMonsterActivation_readCapture(c,t)
#define ABORT(c,t) EspNativeGameplayMonsterActivation_abortCapture(c,t)
#define OBS(s) EspNativeGameplayMonsterActivation_observeVisible(s,10U,32U)

int main(void){
    const uint32_t arena=123U;
    runtime.arenaFNV1a=arena;runtime.mapSpriteCount=1024U;
    EspNativeMonsterActivationCapture capture={0},foreign={0};
    const EspNativeMonsterActivationCapture empty={0};
    EspNativeGameplayMonsterActivationSnapshot before,after;
    const uint16_t* prefix=NULL;uint32_t count=0U;
    EspNativeGameplayMonsterActivation_reset();
    assert(!EspNativeGameplayMonsterActivation_beginCapture(arena+1U,&capture));
    assert(!memcmp(&capture,&empty,sizeof capture));
    assert(BEGIN(&capture));uint32_t ticket=capture.ticket;
    assert(ticket&&OBS(100U)&&OBS(100U)&&OBS(2U));
    assert(READ(&capture,ticket)->count==2U);
    assert(!EspNativeGameplayMonsterActivation_count());
    assert(!BEGIN(&foreign)&&!BEGIN(&capture));
    assert(!READ(&foreign,ticket)&&!ABORT(&foreign,ticket)&&!ABORT(&capture,ticket+1U));
    assert(ABORT(&capture,ticket)&&!memcmp(&capture,&empty,sizeof capture));
    assert(!ABORT(&capture,ticket)&&!READ(&capture,ticket));
    assert(EspNativeGameplayMonsterActivation_initialOrder(arena,&prefix,&count)&&!prefix&&!count);

    /* Old owner full, restored audio baseline, actual producer/delivery and
     * selection state. Capture must not disturb any of them. */
    for(uint16_t i=0U;i<64U;++i)assert(OBS(i));
    assert(EspNativeGameplayMonsterActivation_snapshot(&before));
    assert(EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    producer.active=1U;producer.sourceArenaFNV1a=arena;
    producer.attackProbes=1U;producer.lastAttackerSpriteIndex=3U;
    assert(EspNativeGameplayMonsterActivation_serviceTurn());
    const EspNativeGameplayMonsterTurnView filtered=*EspNativeGameplayMonsterActivation_turnView();
    assert(filtered.attackProbes==1U&&flushes==1U);
    EspNativeGameplayMonsterActivation_selectOnly(3U);
    assert(BEGIN(&capture));const uint32_t fullTicket=capture.ticket;
    assert(fullTicket!=ticket&&!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(OBS(3U));
    for(uint16_t i=199U;i>=101U;--i)assert(OBS(i));
    const EspNativeMonsterActivationCapture* read=READ(&capture,fullTicket);
    assert(read&&read->count==100U&&read->sprites[0]==3U);
    for(uint16_t i=1U;i<100U;++i)assert(read->sprites[i]==200U-i);
    assert(OBS(3U)&&OBS(101U)&&READ(&capture,fullTicket)->count==100U);
    assert(EspNativeGameplayMonsterActivation_count()==64U);
    assert(EspNativeGameplayMonsterActivation_soundRestoreBaseline()==64U);
    assert(EspNativeGameplayMonsterActivation_isActive(3U)&&!EspNativeGameplayMonsterActivation_isActive(2U));
    assert(!EspNativeGameplayMonsterActivation_serviceTurn()&&flushes==1U);
    assert(!EspNativeGameplayMonsterActivation_snapshot(&after));
    assert(!EspNativeGameplayMonsterActivation_restoreSnapshot(&before));
    assert(!memcmp(&filtered,EspNativeGameplayMonsterActivation_turnView(),sizeof filtered));
    assert(!OBS(200U)&&capture.failed&&!READ(&capture,fullTicket)&&!OBS(3U));
    assert(ABORT(&capture,fullTicket));
    assert(EspNativeGameplayMonsterActivation_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
    assert(EspNativeGameplayMonsterActivation_soundRestoreBaseline()==64U);
    assert(!memcmp(&filtered,EspNativeGameplayMonsterActivation_turnView(),sizeof filtered));
    assert(EspNativeGameplayMonsterActivation_isActive(3U)&&!EspNativeGameplayMonsterActivation_isActive(2U));
    EspNativeGameplayMonsterActivation_clearSelection();

    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(OBS(5U)&&!OBS(1024U)&&!READ(&capture,ticket)&&ABORT(&capture,ticket));
    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(!EspNativeGameplayMonsterActivation_observeVisible(5U,14U,32U));
    assert(!READ(&capture,ticket)&&ABORT(&capture,ticket));
    assert(BEGIN(&capture));ticket=capture.ticket;
    runtime.arenaFNV1a=arena+1U;
    assert(!OBS(5U)&&!READ(&capture,ticket)&&ABORT(&capture,ticket));
    runtime.arenaFNV1a=arena;
    assert(EspNativeGameplayMonsterActivation_snapshot(&after)&&!memcmp(&before,&after,sizeof before));

    assert(BEGIN(&capture));ticket=capture.ticket;
    assert(OBS(10U));EspNativeGameplayMonsterActivation_reset();
    assert(!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(BEGIN(&capture));assert(capture.ticket!=ticket);
    assert(!READ(&capture,ticket)&&!ABORT(&capture,ticket));
    assert(ABORT(&capture,capture.ticket));
    assert(!EspNativeGameplayMonsterActivation_count());
    puts("[SUBTYPE10-B5MC2B1-CAPTURE] PASS actualGate=yes capacity=100 oldGate=64 exactAbort=yes counters=exact reset=closed provider=INVALID");
    return 0;
}
