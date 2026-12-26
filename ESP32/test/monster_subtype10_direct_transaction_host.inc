/* Actual servicePending, with only the attack-roll input and presentation
 * leaves controlled. Included after production C and the b5e host fixture.
 * No firmware code, no attack legality, level-up, special death or real LCD. */
static struct {
    unsigned active,calls,failMask,weaponArmed,fxArmed,fxCanceled,texts,rolls;
    unsigned rejectDrop,dropAttempts,dropRejected;
    uint16_t sprite;
    int32_t damage,armorDamage;
    unsigned gib,baseHide;
    EspNativeGameplayMonsterDropSnapshot dropBefore;
} direct;
static Render_t directRender;
/* Controlled observation owner for this actual Combat TU fixture. No
 * simulated observations are supplied outside the scoped direct scenario. */
static uint16_t directHistoryObserved;
static uint32_t directHistoryArena;
static unsigned directHistoryReads;
int EspNativeGameplayMonsterActivation_initialOrder(uint32_t arena,
    const uint16_t** outSprites,uint32_t* outCount){
    assert(arena&&arena==directHistoryArena&&outSprites&&outCount);
    ++directHistoryReads;
    *outSprites=&directHistoryObserved;*outCount=1U;
    return 1;
}
unsigned hostDeathCueId(unsigned i);
unsigned hostDeathCuePriority(unsigned i);

/* The macro only redirects call sites in the production combat TU. Real
 * Drop_commit remains linked; every normal call delegates unchanged. */
int EspNativeGameplayMonsterDrop_commit(const EspNativeGameplayMonsterDropSpawnPlan* plan);
int hostDirectDropCommit(const EspNativeGameplayMonsterDropSpawnPlan* plan){
    if(!direct.active)return EspNativeGameplayMonsterDrop_commit(plan);
    assert(plan&&plan->outcome==ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SPAWN);
    assert(direct.calls==1U&&!direct.weaponArmed&&!direct.fxArmed&&!hostDeathCues()&&!direct.texts);
    assert(direct.dropAttempts++==0U);
    if(!direct.rejectDrop)return EspNativeGameplayMonsterDrop_commit(plan);
    EspNativeGameplayMonsterDropSnapshot before,after;
    assert(EspNativeGameplayMonsterDrop_snapshot(&before)&&!memcmp(&before,&direct.dropBefore,sizeof before));
    EspNativeGameplayMonsterDropSpawnPlan invalid=*plan;
    if(direct.rejectDrop==1U)invalid.spawnSerialBefore^=1U;
    else{assert(direct.rejectDrop==2U);invalid.slot=ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS;}
    assert(!EspNativeGameplayMonsterDrop_commit(&invalid));
    assert(EspNativeGameplayMonsterDrop_snapshot(&after)&&!memcmp(&before,&after,sizeof before));
    ++direct.dropRejected;
    return 0;
}

int hostDirectRoll(DoomRPG_t* runtime,uint8_t weapon,
    const EspNativeGameplayPlayerState* player,
    const EspNativeGameplayMonsterRecord* target,uint32_t distance,
    EspNativeGameplayAttackRoll* out){
    assert(direct.active&&runtime&&weapon==2U&&player&&target&&out&&distance==4096U);
    assert(target->spriteIndex==direct.sprite&&direct.weaponArmed&&direct.rolls++==0U);
    memset(out,0,sizeof *out);
    out->randHit[0]=DoomRPG_randNextByte(EspNativeProcessRng_live());
    out->randDamage[0]=DoomRPG_randNextByte(EspNativeProcessRng_live());
    assert(out->randHit[0]==17U&&out->randDamage[0]==34U);
    out->rngCalls=2U;out->loops=out->hitLoops=out->hitType[0]=1U;
    out->totalDamage=direct.damage;out->totalArmorDamage=direct.armorDamage;
    return 1;
}
int EspNativeGameplayWeapon_armAttack(uint8_t weapon){
    assert(direct.active&&weapon==2U&&!direct.weaponArmed);
    direct.weaponArmed=1U;return 1;
}
void EspNativeGameplayWeapon_cancelAttack(void){
    assert(direct.active);direct.weaponArmed=0U;
}
int EspNativeGameplayHitFeedback_arm(uint32_t sequence,uint16_t sprite,uint8_t weapon,
    uint8_t distance,int32_t health,int32_t armor,int32_t damage,int32_t armorDamage){
    assert(direct.active&&sequence==91U&&sprite==direct.sprite&&weapon==2U&&distance==1U);
    assert(health>0&&armor==direct.armorDamage&&damage==direct.damage&&armorDamage==direct.armorDamage);
    assert(!direct.fxArmed);direct.fxArmed=1U;return 1;
}
int EspNativeGameplayHitFeedback_cancel(uint32_t sequence){
    assert(direct.active&&sequence==91U);
    /* The successful first frame already consumed the visual lease. The
     * rollback may still cancel it idempotently before the recovery frame. */
    assert(direct.fxArmed||(direct.dropRejected&&direct.calls==1U));
    direct.fxArmed=0U;++direct.fxCanceled;return 1;
}
int EspNativeGameplayActionEngine_queueTextFeedback(EspNativeGameplayActionFeedback kind,
    const char* text,uint16_t flash){
    assert(direct.active&&kind==ESP_NATIVE_GAMEPLAY_ACTION_FEEDBACK_PLAYER_HIT&&text&&*text&&flash==0U);
    assert(direct.calls==1U&&!hostDeathCues());
    ++direct.texts;return 1;
}
/* Out-of-scope leaves must never execute for an ordinary single-hit fixture. */
int EspNativeGameplayActionEngine_prepareDeathBlast(uint16_t source,EspNativeGameplayDeathBlastPlan* plan){
    (void)source;(void)plan;assert(0);return 0;
}
int EspNativeGameplayActionEngine_runDeathBlast(DoomRPG_t* root,uint32_t seq,
    const EspNativeGameplayDeathBlastPlan* plan,EspNativeGameplayDeathBlastResult* result){
    (void)root;(void)seq;(void)plan;(void)result;assert(0);return 0;
}
int EspNativeGameplayPlayerDeath_armWithReservedRand(DoomRPG_t* root,uint32_t seq,uint16_t tile,uint8_t roll){
    (void)root;(void)seq;(void)tile;(void)roll;assert(0);return 0;
}
int EspNativeDynamicLineRender_renderAmbient(Render_t* render,EspNativeGameplayFrameStats* frame){
    (void)render;(void)frame;assert(0);return 0;
}
int Esp32PlatformVideo_present(void){assert(0);return 0;}
int EspNativeGameplayLevelUp_begin(const EspNativeGameplayPlayerXpResult* xp,uint32_t seq){
    (void)xp;(void)seq;assert(0);return 0;
}
int EspNativeAudioIntent_isSoundEnabled(void){return 1;}

int hostDirectFrameActive(void){return direct.active!=0U;}
int hostDirectFrame(Render_t* render,uint8_t angle,EspNativeGameplayFrameStats* stats){
    (void)angle;
    assert(direct.active&&render==&directRender&&stats&&direct.calls<2U);
    const unsigned ordinal=direct.calls++;
    const unsigned rollback=ordinal!=0U&&((direct.failMask&1U)||direct.dropRejected);
    uint8_t visual,type,sub;uint16_t link,order;
    const EspNativeGameplayMonsterRecord* m=EspNativeGameplayMonsterState_find(direct.sprite);
    assert(m&&m->alive==(rollback?1U:0U));
    assert(EspMapSpriteTopology_getEntity(direct.sprite,&type,&sub,&link,&order)&&type==1U);
    assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED)==!!rollback);
    assert(!!(link&ESP_MAP_SPRITE_TOPOLOGY_ALIVE)==!!rollback&&!!order==!!rollback);
    assert(EspMapSpriteTopology_getVisualState(direct.sprite,&visual));
    if(!rollback)assert((visual&0x8fU)==(4U|direct.baseHide));
    assert(EspNativeGameplayMonsterCombat_deathOrigin(direct.sprite)==
        (rollback?ESP_SUBTYPE10_DEATH_ALIVE:(direct.gib?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL)));
    if(ordinal==0U||rollback){
        EspNativeGameplayMonsterDropSnapshot ds;
        assert(EspNativeGameplayMonsterDrop_snapshot(&ds)&&!memcmp(&ds,&direct.dropBefore,sizeof ds));
        assert(!hostDeathCues()&&!direct.texts);
    }else assert(hostDeathCues()==2U&&direct.texts==1U);
    if(ordinal==0U)assert(direct.weaponArmed&&direct.fxArmed);
    else assert(!direct.weaponArmed&&!direct.fxArmed);
    memset(stats,0,sizeof *stats);
    if(direct.failMask&(1U<<ordinal))return 0;
    direct.weaponArmed=direct.fxArmed=0U;
    stats->finalPresented=1U;return 1;
}

static void directCheckRecords(const EspNativeGameplayMonsterStateSnapshot* before,uint16_t sprite){
    EspNativeGameplayMonsterStateSnapshot now;
    assert(EspNativeGameplayMonsterState_snapshot(&now)&&now.count==before->count);
    assert(now.sourceArenaFNV1a==before->sourceArenaFNV1a&&now.recordBytes==before->recordBytes);
    for(unsigned i=0;i<before->count;++i){
        EspNativeGameplayMonsterRecord expected=before->records[i];
        if(expected.spriteIndex==sprite){expected.alive=0U;expected.param1&=0xff00ff00U;}
        assert(!memcmp(&expected,&now.records[i],sizeof expected));
    }
}
static void directCheckDrop(const EspNativeGameplayMonsterDropSnapshot* before,
    const EspNativeGameplayMonsterRecord* target,uint32_t roll){
    EspNativeGameplayMonsterDropSnapshot now;
    int32_t parm;int type,sub;
    assert(EspEntityDefTypeCatalog_getParm(target->defTile,&parm));
    unsigned spawn=(unsigned)hostOriginalDrop(roll,target->subtype,parm,&type,&sub);
    assert(EspNativeGameplayMonsterDrop_snapshot(&now));
    assert(now.spawnSerial==before->spawnSerial+spawn);
    if(!spawn){assert(!memcmp(before,&now,sizeof now));return;}
    const unsigned slot=before->nextSlot;
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(target->spriteIndex);
    const EspNativeGameplayMonsterDropRecord* item=&now.records[slot];
    assert(pos&&item->active&&!item->taken&&item->tileIndex==pos->tileIndex);
    assert(item->worldX==pos->worldX&&item->worldY==pos->worldY);
    assert(item->type==type&&item->subtype==sub&&item->spawnOrder==now.spawnSerial);
    for(unsigned i=0;i<ESP_NATIVE_GAMEPLAY_MONSTER_DROP_SLOTS;++i)
        if(i!=slot)assert(!memcmp(&now.records[i],&before->records[i],sizeof *item));
}

static uint16_t directPair(uint16_t sprite){
    const EspNativeGameplayMonsterView* v=EspNativeGameplayMonsterState_view();
    uint16_t pair[2]={MONSTER_NO_SPRITE,MONSTER_NO_SPRITE};unsigned found=0;
    for(unsigned i=0;i<v->count&&found<2U;++i){
        const EspNativeGameplayMonsterRecord* m=&v->records[i];
        uint8_t type,sub;uint16_t link,order;
        if(!m->alive||specialDeath(m->subtype))continue;
        assert(EspMapSpriteTopology_getEntityBase(m->spriteIndex,&type,&sub,&link,&order));
        if(type==1U&&(link&ESP_MAP_SPRITE_TOPOLOGY_LINKED))pair[found++]=m->spriteIndex;
    }
    return pair[0]==sprite&&found==2U?pair[1]:MONSTER_NO_SPRITE;
}
static void directSplash(DoomRPG_t* runtime,uint16_t first,uint16_t second,unsigned gib){
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds;
    EspNativeGameplayPlayerState ps,expected;
    Random_t rng=*EspNativeProcessRng_live(),afterRng=rng;
    MonsterCombatOwner owner=combatOwner;
    const EspNativeGameplayMonsterRecord target=*EspNativeGameplayMonsterState_find(second);
    assert(EspNativeGameplayMonsterState_snapshot(&ms));
    assert(EspNativeGameplayMonsterDrop_snapshot(&ds));
    assert(EspNativeGameplayPlayerState_snapshot(&ps));
    hostDeathAudio(1U);hostDeathClock(12346U);
    EspNativeGameplaySplashHit hit={second,255U,255U};
    const EspNativeSubtype10World* history=EspNativeSubtype10World_view(directHistoryArena);
    assert(history);
    const EspNativeSubtype10World historyBefore=*history;
    const unsigned readsBefore=directHistoryReads;
    assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,92U));
    assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,92U));
    assert(gibbed(first)==(int)gib&&corpseReady(first)==!gib);
    assert(!memcmp(history,&historyBefore,sizeof historyBefore)&&directHistoryReads==readsBefore);
    assert(!EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,92U));
    assert(!memcmp(history,&historyBefore,sizeof historyBefore)&&directHistoryReads==readsBefore);
    assert(!splashHistoryCount&&!splashHistoryInvalid);
    interleaveExact(&ms,&ds,&ps,&rng,&owner);
    assert(!hostDeathCues());
    assert(EspNativeGameplayMonsterCombat_beginSplashSequence(runtime,93U));
    assert(EspNativeGameplayMonsterCombat_applySplash(runtime,&hit,1U,93U));
    assert(!memcmp(history,&historyBefore,sizeof historyBefore)&&directHistoryReads==readsBefore);
    assert(EspNativeGameplayMonsterCombat_commitSplashSequence(93U));
    const EspNativeGameplayMonsterView* monsters=EspNativeGameplayMonsterState_view();
    const EspNativeGameplayMonsterPositionView* positions=NULL;
    assert(EspNativeGameplayMonsterPosition_borrow(directHistoryArena,&positions));
    const int ordinal=EspNativeMonsterLifecycle_ordinal(monsters,second);
    assert(ordinal>=0&&directHistoryReads==readsBefore+1U);
    assert(EspNativeMonsterLifecycle_raw(&history->lifecycle,(uint16_t)ordinal)==ESP_NATIVE_MONSTER_FATE_CORPSE);
    assert(EspNativeSubtype10Reservations_valid(&history->reservations,&history->lifecycle,
        monsters,positions,&combatOwner.deathOrigins));
    assert(!splashHistoryCount&&!splashHistoryInvalid);
    assert(EspNativeGameplayMonsterCombat_publishSplashAudioAfterCommit(93U)&&hostDeathCues()==1U);
    afterRng.nextRand+=5U;
    assert(!memcmp(&afterRng,EspNativeProcessRng_live(),sizeof rng));
    expected=ps;
    uint32_t xp=EspNativeGameplayCombatMath_monsterExp(&target);
    expected.currentXP+=xp;expected.xpGained+=xp;
    assert(!memcmp(&expected,EspNativeGameplayPlayerState_view(),sizeof expected));
    directCheckRecords(&ms,second);
    directCheckDrop(&ds,&target,0x1ffU);
    assert(gibbed(first)==(int)gib&&corpseReady(first)==!gib);
    assert(EspNativeGameplayMonsterCombat_deathOrigin(first)==(gib?ESP_SUBTYPE10_DEATH_GIB:ESP_SUBTYPE10_DEATH_NORMAL));
    uint8_t visual;
    assert(EspMapSpriteTopology_getVisualState(first,&visual));
    assert(gib?(visual&0x80U)!=0U:(visual&0x8fU)==2U);
    hostDeathClock(12596U);
    assert(EspMapSpriteTopology_getVisualState(second,&visual)&&(visual&0x8fU)==2U);
}

void hostDirectExercise(DoomRPG_t* runtime,uint16_t sprite,const char* map,unsigned moved){
    hostDeathClock(12345U);assert(syncOwner());
    MonsterCombatOwner owner=combatOwner;
    EspNativeGameplayMonsterStateSnapshot ms;
    EspNativeGameplayMonsterDropSnapshot ds;
    EspNativeGameplayPlayerState saved,fixture,expected;
    Random_t savedRng=*EspNativeProcessRng_live();
    assert(EspNativeGameplayMonsterState_snapshot(&ms));
    assert(EspNativeGameplayMonsterDrop_snapshot(&ds));
    assert(EspNativeGameplayPlayerState_snapshot(&saved));
    const EspNativeGameplayMonsterRecord target=*EspNativeGameplayMonsterState_find(sprite);
    const EspNativeGameplayMonsterPositionRecord* pos=EspNativeGameplayMonsterPosition_find(sprite);
    assert(pos&&target.alive&&!specialDeath(target.subtype));
    const unsigned threshold=(unsigned)((((int32_t)p1MaxHealth(target.param1)<<16)/637)>>8);
    assert(threshold>0U);
    const uint16_t second=directPair(sprite);
    const EspNativeGameplayWeaponSpec* weapon=EspNativeGameplayCombatMath_weapon(2U);
    assert(weapon&&weapon->ammoUsage==1U);
    struct Render_s* oldRender=EspNativeRootOwners_live()->render;
    EspNativeRootOwners_live()->render=&directRender;
    unsigned interleaves=0,dropRejects=0,dropRecoveryFailures=0;
    int32_t parm;int type,sub;
    assert(EspEntityDefTypeCatalog_getParm(target.defTile,&parm));
    const unsigned canSpawn=(unsigned)hostOriginalDrop(0x1ffU,target.subtype,parm,&type,&sub);
    for(unsigned gib=0;gib<2U;++gib){
        for(unsigned mode=0;mode<(canSpawn?8U:4U);++mode){
            /* first-render fail/recover, both renders fail, normal commit,
             * and postcommit settle failure. Both low/high drop rolls. */
            memset(&direct,0,sizeof direct);direct.active=1U;direct.sprite=sprite;
            direct.failMask=mode==0U?1U:mode==1U?3U:(mode==3U||(mode>=4U&&(mode&1U)))?2U:0U;
            direct.rejectDrop=mode>=6U?2U:mode>=4U?1U:0U;
            direct.gib=gib;direct.dropBefore=ds;
            direct.armorDamage=p1Armor(target.param1);
            direct.damage=p1Health(target.param1)+(gib?threshold:0U);
            hostDeathClock(12345U);hostDeathAudio(2U);
            fixture=saved;fixture.currentXP=fixture.xpGained=0U;fixture.nextLevelXP=1000000U;
            fixture.weapon=2U;fixture.weapons|=1U<<2;fixture.ammo[weapon->ammoType]=8U;
            assert(EspNativeGameplayPlayerState_restore(&fixture));
            Random_t start={0},after;
            start.randTable[0]=17U;start.randTable[1]=34U;
            unsigned offset=gib?2U:3U;
            if(!gib)start.randTable[2]=7U;
            start.randTable[offset]=(mode>=4U||(mode&1U))?255U:0U;
            start.randTable[offset+1U]=1U;
            /* exact next splash's death byte + word, in same live stream */
            start.randTable[offset+4U]=7U;start.randTable[offset+5U]=255U;start.randTable[offset+6U]=1U;
            *EspNativeProcessRng_live()=start;
            memset(&combatOwner.pending,0,sizeof combatOwner.pending);
            combatOwner.pending=(MonsterCombatPending){.sequence=91U,.worldDistance=4096U,
                .spriteIndex=sprite,.tileIndex=pos->tileIndex,.subtype=target.subtype,
                .distance=1U,.weapon=2U,.active=1U};
            combatOwner.view.pending=1U;combatOwner.view.pendingSpriteIndex=sprite;
            MonsterCombatOwner rejected=combatOwner;
            rejected.pending.active=0U;
            const EspNativeGameplayMonsterView* historyMonsters=EspNativeGameplayMonsterState_view();
            const EspNativeGameplayMonsterPositionView* historyPositions=EspNativeGameplayMonsterPosition_view();
            directHistoryArena=historyMonsters->sourceArenaFNV1a;
            directHistoryObserved=sprite;directHistoryReads=0U;
            assert(EspNativeSubtype10World_begin(ESP_SUBTYPE10_WORLD_FRESH_MAP,
                historyMonsters,historyPositions,&combatOwner.deathOrigins));
            const EspNativeSubtype10World* history=EspNativeSubtype10World_view(directHistoryArena);
            const EspNativeSubtype10World historyBefore=*history;
            assert(servicePending(runtime)==(mode!=1U&&mode<4U));
            if(mode<2U||mode>=4U){
                assert(!directHistoryReads&&!memcmp(history,&historyBefore,sizeof historyBefore));
            }else{
                const int ordinal=EspNativeMonsterLifecycle_ordinal(historyMonsters,sprite);
                assert(directHistoryReads==1U&&ordinal>=0);
                assert(EspNativeSubtype10Reservations_valid(&history->reservations,
                    &history->lifecycle,historyMonsters,historyPositions,&combatOwner.deathOrigins));
                assert(EspNativeMonsterLifecycle_raw(&history->lifecycle,(uint16_t)ordinal)==
                    (gib?ESP_NATIVE_MONSTER_FATE_HIDDEN:ESP_NATIVE_MONSTER_FATE_CORPSE));
                assert(EspNativeMonsterLifecycle_gibHistory(&history->lifecycle,(uint16_t)ordinal)==gib);
                assert(EspNativeSubtype10Inactive_index(&history->lifecycle.inactive,sprite)==
                    (int)historyMonsters->count-1);
                EspNativeMonsterDropOncePlan expectedDrop;
                assert(EspNativeMonsterDropOnce_prepare(&historyBefore.lifecycle.drops,
                    directHistoryArena,historyBefore.lifecycle.drops.roster,
                    historyBefore.lifecycle.drops.count,(uint16_t)ordinal,target.subtype,
                    (mode&1U)?0x1ffU:0x100U,&expectedDrop));
                assert(EspNativeMonsterDropOnce_raw(&history->lifecycle.drops,(uint16_t)ordinal)==expectedDrop.after);
            }
            assert(direct.calls==2U&&direct.rolls==1U&&!direct.weaponArmed&&!direct.fxArmed);
            assert(direct.dropAttempts==(mode>=4U||(mode==3U&&canSpawn)));
            assert(direct.dropRejected==(mode>=4U));
            if(mode>=4U){++dropRejects;dropRecoveryFailures+=mode&1U;}
            if(mode<2U||mode>=4U){
                assert(!hostDeathCues()&&!direct.texts&&direct.fxCanceled==1U);
                interleaveExact(&ms,&ds,&fixture,&start,&rejected);
                const EspNativeGameplayMonsterCombatView* v=EspNativeGameplayMonsterCombat_view();
                assert(v&&!v->pending&&v->pendingSpriteIndex==MONSTER_NO_SPRITE);
            }else{
                assert(!direct.fxCanceled&&direct.texts==1U&&hostDeathCues()==2U);
                assert(hostDeathCueId(0U)==weapon->resourceId&&hostDeathCuePriority(0U)==5U);
                unsigned count=0;while(count<3U&&deathSounds[target.subtype][count])++count;
                assert(count);
                assert(hostDeathCueId(1U)==(gib?5091U:deathSounds[target.subtype][7U%count]));
                assert(hostDeathCuePriority(1U)==(gib?3U:5U));
                after=start;after.nextRand=offset+4U;
                assert(!memcmp(&after,EspNativeProcessRng_live(),sizeof after));
                expected=fixture;--expected.ammo[weapon->ammoType];
                uint32_t xp=EspNativeGameplayCombatMath_monsterExp(&target);
                expected.currentXP+=xp;expected.xpGained+=xp;
                assert(!memcmp(&expected,EspNativeGameplayPlayerState_view(),sizeof expected));
                directCheckRecords(&ms,sprite);
                directCheckDrop(&ds,&target,(mode&1U)?0x1ffU:0x100U);
                assert(!combatOwner.pending.active&&!combatOwner.view.pending);
                assert(combatOwner.deathSpriteIndex==sprite&&combatOwner.deathFinalGib==gib);
                assert(combatOwner.view.kills==owner.view.kills+1U&&combatOwner.view.xpApplied==owner.view.xpApplied+xp);
                direct.active=0U;
                if(mode==2U&&second!=MONSTER_NO_SPRITE){
                    directSplash(runtime,sprite,second,gib);++interleaves;
                }else{
                    uint8_t visual;
                    hostDeathClock(12594U);
                    assert(EspMapSpriteTopology_getVisualState(sprite,&visual)&&(visual&0x8fU)==4U);
                    hostDeathClock(12595U);
                    assert(EspMapSpriteTopology_getVisualState(sprite,&visual));
                    assert(gib?(visual&0x80U)!=0U:(visual&0x8fU)==2U);
                    assert(gibbed(sprite)==(int)gib&&corpseReady(sprite)==!gib);
                }
            }
            assert(EspNativeSubtype10World_retire(directHistoryArena));
            directHistoryArena=0U;
            direct.active=0U;
            assert(EspNativeGameplayMonsterState_restoreInPlace(&ms));
            assert(EspNativeGameplayMonsterDrop_restore(&ds));
            assert(EspNativeGameplayPlayerState_restore(&saved));
            *EspNativeProcessRng_live()=savedRng;combatOwner=owner;
            hostDeathClock(12345U);
            interleaveExact(&ms,&ds,&saved,&savedRng,&owner);
        }
    }
    hostDeathAudio(0U);EspNativeRootOwners_live()->render=oldRender;
    printf("[SUBTYPE10-P3B-B4F-B5F-DIRECT] PASS map=%s sprite=%u subtype=%u moved=%u normal=2 gib=2 renderRollback=4 recoveryFailed=2 settleFailed=2 interleave=%u provider=INVALID\n",
           map,(unsigned)sprite,(unsigned)target.subtype,moved,interleaves);
    printf("[SUBTYPE10-P3B-B4F-B5G-DROP] PASS map=%s sprite=%u eligible=%u rejected=%u recoveryFailed=%u failClosed=%u restored=exact provider=INVALID\n",
           map,(unsigned)sprite,canSpawn,dropRejects,dropRecoveryFailures,dropRejects);
}
