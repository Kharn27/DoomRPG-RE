/* Host-only bridge: compile the complete production resource TU so that
 * processCommittedMove and its private owner are real. No runner code or
 * source copies in firmware. The old corpus projection adapter uses a
 * renamed consumed accessor only during the dedicated audit. */
#include <assert.h>
#define EspNativeGameplayPlayerResources_isConsumed hostRealResourceConsumed
#include "../src/esp_native_gameplay_player_resources.c"
#undef EspNativeGameplayPlayerResources_isConsumed

static unsigned draws,failFirst,feedback,cancels,cues,minis;
static unsigned deathCues;
static unsigned deathAudioMode;
static uint16_t deathIds[2];
static uint8_t deathPriorities[2];
void hostDeathAudio(unsigned mode){deathAudioMode=mode;deathCues=0U;memset(deathIds,0,sizeof deathIds);memset(deathPriorities,0,sizeof deathPriorities);}
unsigned hostDeathCues(void){return deathCues;}
unsigned hostDeathCueId(unsigned i){assert(i<deathCues&&i<2U);return deathIds[i];}
unsigned hostDeathCuePriority(unsigned i){assert(i<deathCues&&i<2U);return deathPriorities[i];}
void hostResourceFailName(unsigned fail);
static Render_t testRender;
static DoomRPG_t testRoot;

void EspNativeGameplaySave_clearTransitionRoute(void){}
int64_t esp_timer_get_time(void){return 12345000;}
EspNativeGameplayHazardTouchStatus EspNativeGameplayHazardTouch_processMove(
    struct DoomRPG_s* root,const EspPlayerViewState* before,const EspPlayerViewState* after){
    (void)root;(void)before;(void)after;
    return ESP_NATIVE_GAMEPLAY_HAZARD_TOUCH_NONE;
}
int EspNativeResidentGameplay_isAutomapActive(void){return 1;}
int EspNativeResidentGameplay_redrawAutomap(struct Render_s* render,const char* reason){
    assert(render==&testRender&&reason);
    ++draws;
    return !(failFirst&&draws==1U);
}
int EspNativeResidentGameplay_exitAutomapForModal(struct Render_s* render,const char* reason){
    (void)render;(void)reason;return 0;
}
int EspNativeGameplayActionEngine_queuePickupFeedbackBatch(
    const char* const* texts,uint8_t count,uint16_t flash){
    assert(texts&&count&&flash==0U);
    for(unsigned i=0;i<count;++i)assert(texts[i]&&texts[i][0]);
    ++feedback;return 1;
}
int EspNativeGameplayActionEngine_cancelQueuedFeedback(EspNativeGameplayActionFeedback kind){
    assert(kind==ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PICKUP);++cancels;return 1;
}
void EspPickupMini_enqueue(uint16_t logical){(void)logical;++minis;}
int EspNativeAudioIntent_publish(uint16_t id,uint8_t flags,uint8_t priority){
    if(deathAudioMode==2U){assert(id&&flags==0U&&deathCues<2U&&(priority==3U||priority==5U));deathIds[deathCues]=id;deathPriorities[deathCues]=priority;++deathCues;return 1;}
    if(deathAudioMode){assert(id&&flags==0U&&priority==5U);++deathCues;return 1;}
    assert((id==5057U||id==5060U)&&flags==0U&&priority==3U);++cues;return 1;
}
uint32_t EspNativeAudioIntent_count(void){return cues;}
int EspEntranceMusic_handoffPickupBeforeModal(uint32_t sequence){(void)sequence;return 1;}
EspNativeGameplayDialogBeginStatus EspNativeGameplayDialog_beginStandalone(const char* text){
    (void)text;return ESP_NATIVE_GAMEPLAY_DIALOG_BEGIN_NOT_READY;
}
const char* EspNativeGameplayDialog_beginStatusName(EspNativeGameplayDialogBeginStatus status){
    (void)status;return "controlled";
}

static void clearEffects(unsigned fail){
    draws=feedback=cancels=cues=minis=0U;failFirst=fail;
}

void hostResourceExercise(uint16_t tile,uint16_t sprite,uint8_t mixed,const char* map){
    EspNativeGameplayPlayerState saved,fixture,player;
    EspNativeGameplayPlayerResourcesSnapshot start,check,committed;
    EspNativeGameplayMonsterDropSnapshot dropStart,dropCheck,dropCommitted;
    EspPlayerViewState before=*EspPlayerView_view(),after=before;
    ResourceCandidate candidates[RESOURCE_MAX_TOUCHES_PER_TILE], remaining[RESOURCE_MAX_TOUCHES_PER_TILE];
    uint8_t count=0U,left=0U;
    uint32_t picked=0U,creditDelta=0U,bsp=0U,dynamic=0U;
    unsigned targetFound=0U;
    EspMapSprite raw,projected;
    struct Render_s* oldRender=EspNativeRootOwners_live()->render;
    EspNativeRootOwners_live()->render=&testRender;
    assert(before.active&&before.spawnApplied&&before.targetMapId==1U&&tile<1024U);
    after.viewX=(int)(tile%32U)*64+32;after.viewY=(int)(tile/32U)*64+32;
    before.viewX=after.viewX+(tile%32U==31U?-64:64);before.viewY=after.viewY;
    before.destX=before.viewX;before.destY=before.viewY;
    after.destX=after.viewX;after.destY=after.viewY;
    assert(EspNativeGameplayPlayerState_snapshot(&saved));
    fixture=saved;
    fixture.param1=0x63006301U; /* HP 1/99, armor 0/99 */
    fixture.credits=0U;
    memset(fixture.ammo,0,sizeof fixture.ammo);
    memset(fixture.inventory,0,sizeof fixture.inventory);
    assert(EspNativeGameplayPlayerState_restore(&fixture));
    EspNativeGameplayPlayerResources_reset();
    assert(EspNativeGameplayPlayerResources_snapshot(&start)&&!start.consumedCount);
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropStart));
    assert(EspNativeGameplayMonsterDrop_pickupCount(start.sourceArenaFNV1a,&picked)&&!picked);
    assert(EspMapRuntime_getMapSpriteBase(sprite,&raw));
    assert(EspMapRuntime_getMapSprite(sprite,&projected)&&!(projected.info&0x10000UL));
    assert(collectCandidates(tile,candidates,&count)&&count>0U);
    for(unsigned i=0;i<count;++i){
        const ResourceCandidate* candidate=&candidates[i];
        if(i)assert(candidates[i-1U].linkOrder>candidate->linkOrder);
        if(candidate->dynamicDrop){
            assert(mixed&&i<2U&&candidate->dropSlot==1U-i);
        }else if(candidate->spriteIndex==sprite){
            assert(candidate->type==3U&&(candidate->subtype==22U||candidate->subtype==23U));
            assert(candidate->parm>0);++targetFound;
        }
    }
    assert(targetFound==1U);
    if(mixed)assert(count>=3U&&candidates[0].dynamicDrop&&candidates[1].dynamicDrop);

    /* A real catalog name read failure occurs after tentative consumed/taken
     * writes but before any presentation or feedback. */
    clearEffects(0U);hostResourceFailName(1U);
    assert(processCommittedMove(&testRoot,&before,&after));
    hostResourceFailName(0U);
    assert(!draws&&!feedback&&!cancels&&!cues&&!minis&&!resources.view.fatal);
    assert(EspNativeGameplayPlayerState_snapshot(&player)&&!memcmp(&fixture,&player,sizeof player));
    assert(EspNativeGameplayPlayerResources_snapshot(&check)&&!memcmp(&start,&check,sizeof check));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropCheck)&&!memcmp(&dropStart,&dropCheck,sizeof dropCheck));

    /* Synchronous presentation failure after real world/player mutations;
     * rollback renders once, cancels feedback and publishes no success cues. */
    clearEffects(1U);
    assert(processCommittedMove(&testRoot,&before,&after));
    assert(draws==2U&&feedback==1U&&cancels==1U&&!cues&&!minis&&!resources.view.fatal);
    assert(EspNativeGameplayPlayerState_snapshot(&player)&&!memcmp(&fixture,&player,sizeof player));
    assert(EspNativeGameplayPlayerResources_snapshot(&check)&&!memcmp(&start,&check,sizeof check));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropCheck)&&!memcmp(&dropStart,&dropCheck,sizeof dropCheck));
    assert(!hostRealResourceConsumed(sprite));
    assert(EspMapRuntime_getMapSprite(sprite,&projected)&&!(projected.info&0x10000UL));

    clearEffects(0U);
    assert(processCommittedMove(&testRoot,&before,&after));
    assert(draws==1U&&feedback==1U&&!cancels&&cues==1U&&!resources.view.fatal);
    assert(hostRealResourceConsumed(sprite));
    assert(EspMapRuntime_getMapSprite(sprite,&projected)&&(projected.info&0x10000UL));
    assert(EspNativeGameplayPlayerResources_snapshot(&committed));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropCommitted));
    for(unsigned i=0;i<count;++i){
        const ResourceCandidate* candidate=&candidates[i];
        int taken=candidate->dynamicDrop?
            dropCommitted.records[candidate->dropSlot].taken:hostRealResourceConsumed(candidate->spriteIndex);
        if(!taken)continue;
        if(candidate->dynamicDrop)++dynamic;else ++bsp;
        if(candidate->type==3U&&(candidate->subtype==22U||candidate->subtype==23U))
            creditDelta+=(uint32_t)candidate->parm;
    }
    assert(bsp>=1U&&committed.consumedCount==bsp&&dynamic==(mixed?2U:0U));
    assert(EspNativeGameplayPlayerResources_pickupCount(1U,&picked)&&picked==bsp);
    assert(EspNativeGameplayMonsterDrop_pickupCount(start.sourceArenaFNV1a,&picked)&&picked==dynamic);
    assert(EspNativeGameplayPlayerState_view()->credits==creditDelta&&creditDelta>0U);
    if(mixed)assert(dropCommitted.records[2].active&&!dropCommitted.records[2].taken&&
                    dropCommitted.records[2].type==ESP_NATIVE_GAMEPLAY_DOG_CORPSE_TYPE);
    assert(collectCandidates(tile,remaining,&left));
    for(unsigned i=0;i<left;++i){
        assert(!remaining[i].dynamicDrop&&remaining[i].spriteIndex!=sprite);
    }
    /* A second touch must neither count accepted resources again nor take a
     * saturated resource. The full actual move processor is called again. */
    assert(EspNativeGameplayPlayerState_snapshot(&player));
    clearEffects(0U);
    assert(processCommittedMove(&testRoot,&before,&after));
    EspNativeGameplayPlayerState playerAgain;
    assert(EspNativeGameplayPlayerState_snapshot(&playerAgain)&&!memcmp(&player,&playerAgain,sizeof player));
    assert(EspNativeGameplayPlayerResources_snapshot(&check)&&!memcmp(&committed,&check,sizeof check));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropCheck)&&!memcmp(&dropCommitted,&dropCheck,sizeof dropCheck));
    assert(!draws&&!feedback&&!cancels&&!cues&&!minis);

    /* Real consumed-owner restore validates identity and count before write. */
    check=committed;check.sourceArenaFNV1a^=1U;
    assert(!EspNativeGameplayPlayerResources_restore(&check));
    check=committed;++check.consumedCount;
    assert(!EspNativeGameplayPlayerResources_restore(&check));
    assert(EspNativeGameplayPlayerResources_snapshot(&check)&&!memcmp(&committed,&check,sizeof check));
    EspNativeGameplayPlayerResources_reset();
    assert(EspNativeGameplayPlayerResources_restore(&committed)&&hostRealResourceConsumed(sprite));
    assert(EspNativeGameplayPlayerResources_snapshot(&check)&&!memcmp(&committed,&check,sizeof check));
    assert(EspNativeGameplayPlayerResources_restore(&start)&&!hostRealResourceConsumed(sprite));
    assert(EspNativeGameplayMonsterDrop_restore(&dropStart));
    assert(EspNativeGameplayMonsterDrop_snapshot(&dropCheck)&&!memcmp(&dropStart,&dropCheck,sizeof dropCheck));
    assert(EspNativeGameplayPlayerState_restore(&saved));
    assert(EspMapRuntime_getMapSpriteBase(sprite,&projected)&&!memcmp(&raw,&projected,sizeof raw));
    EspNativeGameplayPlayerResources_reset();
    EspNativeRootOwners_live()->render=oldRender;
    printf("[SUBTYPE10-P3B-B4F-B5A-TX] PASS map=%s tile=%u sprite=%u candidates=%u bsp=%u dynamic=%u credits=%u nameRollback=exact renderRollback=exact repeat=noop restore=exact renderer=controlled\n",
           map,(unsigned)tile,(unsigned)sprite,(unsigned)count,(unsigned)bsp,(unsigned)dynamic,(unsigned)creditDelta);
}
