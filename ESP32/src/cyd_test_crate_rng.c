#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_crate_rng.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_gameplay_monster_turn.h"
#include "esp_native_rng_replay_guard.h"
#include "esp_player_view_state.h"
#include "cyd_test_subtype10_diagonal.h"

extern DoomRPG_t* doomRpg;
#include <string.h>

static Random_t before;
static Random_t* owned;
static uint16_t armedSubtype10Sprite=0xffffU;
/* Only the diagnostic lease owns this real-generator fixture. */
static Random_t refillExpected;
static uint32_t hiddenBefore[2],hiddenExpected[2];
static unsigned refillMode,refillStage,hiddenOwned,faultInjected;
static unsigned moveMode,moveStage;
static uint16_t moveDest;
static int pathPrefix;
static unsigned pathClose,pathCohortClosed,pathDiagonal;
static int hiddenExact(const uint32_t expected[2]){
    uint32_t current[2];
    EspNativeProcessRng_cydTestReadHidden(current);
    return memcmp(current,expected,sizeof current)==0;
}

int CydTestCrateRng_begin(void){
    Random_t* rng=EspNativeProcessRng_live();
    if(owned||!rng)return 0;
    before=*rng;
    owned=rng;
    armedSubtype10Sprite=0xffffU;
    refillMode=refillStage=hiddenOwned=faultInjected=0U;
    moveMode=moveStage=0U;moveDest=0xffffU;pathPrefix=-1;pathClose=pathCohortClosed=pathDiagonal=0U;
    memset(rng->randTable,2,sizeof rng->randTable);
    rng->nextRand=0;
    return 1;
}
int CydTestCrateRng_next(void){
    return owned&&owned==EspNativeProcessRng_live()?owned->nextRand:-1;
}
int CydTestCrateRng_exact(int next){
    unsigned i;
    if(next<0||next>=RANDTABLESIZE-1||CydTestCrateRng_next()!=next)return 0;
    for(i=0;i<RANDTABLESIZE;++i){
        uint8_t expected=2U;
        if(refillMode!=0U){
            if(refillStage!=0U){
                expected=refillExpected.randTable[i];
                if(refillStage==1U&&i>=2U&&i<9U)expected=2U;
            }else if(i==125U)expected=84U;
            if(owned->randTable[i]!=expected)return 0;
            continue;
        }
        if(pathClose||pathDiagonal){
            if(pathPrefix>=0){
                if(i==(unsigned)pathPrefix)expected=84U;
                if(!pathDiagonal&&i==(unsigned)pathPrefix+1U)expected=217U;
                if(!pathDiagonal&&i==(unsigned)pathPrefix+2U)expected=(uint8_t)pathClose;
            }
        }else if(armedSubtype10Sprite!=0xffffU){
            if(i==6U)expected=84U;
            if(moveMode){
                if(i==7U)expected=217U;
                if(i==8U)expected=37U;
                if(i==9U)expected=(uint8_t)(moveMode==4U?0U:255U);
            }else if(i==8U)expected=255U;
        }
        if(owned->randTable[i]!=expected)return 0;
    }
    return 1;
}
int CydTestCrateRng_restore(void){
    int exact;
    if(!owned)return 0;
    exact=CydTestCrateRng_exact(CydTestCrateRng_next());
    if(hiddenOwned){
        exact=exact&&hiddenExact(hiddenExpected)&&refillStage!=0U;
        EspNativeProcessRng_cydTestWriteHidden(hiddenBefore);
        exact=hiddenExact(hiddenBefore)&&exact;
    }
    *owned=before;
    exact=memcmp(owned,&before,sizeof before)==0&&exact;
    owned=0;armedSubtype10Sprite=0xffffU;memset(&before,0,sizeof before);
    refillMode=refillStage=hiddenOwned=faultInjected=0U;
    moveMode=moveStage=0U;moveDest=0xffffU;pathPrefix=-1;pathClose=pathCohortClosed=pathDiagonal=0U;
    return exact;
}
/* Run the six P1a decisions under the existing exclusive diagnostic lease.
 * Every case restores the fixture before returning, even on failure. */
int CydTestCrateRng_previewSubtype10(uint16_t sprite,uint8_t alternate,
                                   unsigned* outMisses){
    if(!outMisses||!CydTestCrateRng_exact(0))return 0;
    *outMisses=0;
    Random_t* rng=owned;
    const Random_t saved=*rng;
    static const uint8_t cases[][3]={{0,216,0},{83,216,0},{84,216,0},
                                     {255,216,255},{84,217,0},{255,255,0}};
    unsigned attacks=0,ranged=0,deferred=0,misses=0;
    for(unsigned i=0;i<sizeof cases/sizeof cases[0];++i){
        const uint8_t* row=cases[i];
        rng->randTable[0]=row[0];
        rng->randTable[1]=row[1];
        rng->randTable[2]=row[2];
        const Random_t input=*rng;
        EspNativeSubtype10Preview out={0};
        const int valid=EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(
            doomRpg,sprite,&out);
        const int exact=memcmp(rng,&input,sizeof input)==0;
        *rng=saved;
        if(!valid||!exact||out.specialByte!=row[0]||
           out.alternateBefore!=alternate)return 0;
        if(row[0]<84U){
            if(out.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_DEFER_CORPSE||
               out.alternateAfter!=out.alternateBefore||out.draws!=1U||
               out.weapon||out.loops)return 0;
            ++deferred;
        }else{
            if(out.alternateAfter!=(out.alternateBefore^1U)||
               out.weapon!=15U||out.loops!=1U||out.aiByte!=row[1])return 0;
            if(row[1]>=217U){
                if(out.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_RANGED_MOVE||
                   out.draws!=2U||out.hitLoops||out.missProjectileRng)return 0;
                ++ranged;
            }else{
                const int hit=(int)row[2]<out.calcHit;
                if(out.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK||
                   out.draws!=4U||out.hitLoops!=(unsigned)hit||
                   out.missProjectileRng!=(unsigned)!hit||
                   out.calcHit<=0||out.damage<0||out.armorDamage<0||
                   (!hit&&(out.damage||out.armorDamage)))return 0;
                ++attacks;
                if(!hit)++misses;
            }
        }
    }
    rng->nextRand=RANDTABLESIZE-4;
    const Random_t boundary=*rng;
    EspNativeSubtype10Preview invalid={0};
    const int accepted=EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(
        doomRpg,sprite,&invalid);
    const int boundaryExact=memcmp(rng,&boundary,sizeof boundary)==0;
    *rng=saved;
    if(accepted||!boundaryExact||invalid.decision||
       !CydTestCrateRng_exact(0)||attacks!=2U||ranged!=2U||deferred!=2U)return 0;
    *outMisses=misses;
    return 1;
}
/* Real Sector1 turn baseline consumes six bytes before ordinal5. Change
 * only the special and hit bytes, not any other member's random stream.
 * Reject any drift in that prefix at the actual admission boundary. */
int CydTestCrateRng_armSubtype10Attack(uint16_t sprite,int32_t* damage,int32_t* calcHit){
    EspNativeSubtype10Preview planned={0};
    if(!damage||!calcHit||sprite==0xffffU||armedSubtype10Sprite!=0xffffU||
       !CydTestCrateRng_exact(0))return 0;
    const Random_t saved=*owned;
    owned->randTable[6]=84U;
    owned->randTable[8]=255U;
    owned->nextRand=6;
    if(!EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(doomRpg,sprite,&planned)||
       planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK||
       planned.draws!=4U||planned.calcHit<=0||
       planned.hitLoops!=(unsigned)(255<planned.calcHit)||
       planned.missProjectileRng!=(unsigned)!planned.hitLoops||
       (planned.hitLoops?(planned.damage+planned.armorDamage<=0||
                          planned.damage+planned.armorDamage>=30):
                         (planned.damage!=0||planned.armorDamage!=0))){
        *owned=saved;return 0;
    }
    *damage=planned.damage+planned.armorDamage;
    *calcHit=planned.calcHit;
    owned->nextRand=0;
    armedSubtype10Sprite=sprite;
    return CydTestCrateRng_exact(0);
}
int CydTestCrateRng_subtype10AttackArmed(uint16_t sprite){
    return sprite!=0xffffU&&sprite==armedSubtype10Sprite&&
           CydTestCrateRng_exact((pathClose||pathDiagonal)?pathPrefix:refillMode?125:6);
}

/* Six ordinary bytes before ordinal5. Start119 -> special125 -> AI126 ->
 * hit0 (actual refill), damage/miss jitter1. Fixed seeds exercise the real
 * original provider, not a synthetic reserved table. Predict the generated
 * table once locally, restore the hidden seed, then let the live guard
 * independently materialize the very same table. */
int CydTestCrateRng_armSubtype10Refill(uint16_t sprite,unsigned mode,
                                      int32_t* damage,int32_t* calcHit){
    EspNativeSubtype10Preview planned={0};
    uint32_t seed[2]={mode==2U?1568U:140665U,1U};
    const uint8_t hit=mode==2U?255U:0U;
    if(mode<1U||mode>3U||!damage||!calcHit||sprite==0xffffU||
       armedSubtype10Sprite!=0xffffU||!CydTestCrateRng_exact(0))return 0;
    EspNativeProcessRng_cydTestReadHidden(hiddenBefore);
    hiddenOwned=1U;
    EspNativeProcessRng_cydTestWriteHidden(seed);
    DoomRPG_setRand(&refillExpected);
    EspNativeProcessRng_cydTestReadHidden(hiddenExpected);
    EspNativeProcessRng_cydTestWriteHidden(seed);
    if(refillExpected.randTable[0]!=hit||refillExpected.randTable[1]!=2U)return 0;
    const Random_t saved=*owned;
    owned->randTable[0]=84U;owned->randTable[1]=2U;
    owned->randTable[2]=hit;owned->randTable[3]=2U;
    const int ok=EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(
        doomRpg,sprite,&planned);
    *owned=saved;
    if(!ok||planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK||
       planned.draws!=4U||planned.calcHit<=0||
       planned.hitLoops!=(unsigned)(mode!=2U)||
       planned.missProjectileRng!=(unsigned)(mode==2U)||
       (mode==2U?(planned.damage!=0||planned.armorDamage!=0):
          (planned.damage+planned.armorDamage<=0||planned.damage+planned.armorDamage>=30)))
        return 0;
    *damage=planned.damage+planned.armorDamage;*calcHit=planned.calcHit;
    owned->randTable[125]=84U;owned->nextRand=119;
    armedSubtype10Sprite=sprite;refillMode=mode;
    return CydTestCrateRng_exact(119);
}

/* After the real combat transaction has closed, isolate the remaining
 * seven ordinary cohort draws from unrelated randomized behavior. The full
 * actual refill table and both hidden globals MUST match first. Only the
 * unused test tail is overwritten; neither the attack nor replay is faked. */
int CydTestCrateRng_subtype10Resume(uint16_t sprite){
    if(!refillMode||sprite!=armedSubtype10Sprite)return 1;
    if(refillMode==3U||refillStage||!owned||owned->nextRand!=2||
       memcmp(owned->randTable,refillExpected.randTable,RANDTABLESIZE)||
       !hiddenExact(hiddenExpected))return 0;
    memset(owned->randTable+2,2,7);
    refillStage=1U;
    return 1;
}
int CydTestCrateRng_subtype10InjectFailure(uint16_t sprite){
    if(refillMode!=3U||sprite!=armedSubtype10Sprite||faultInjected)return 0;
    faultInjected=1U;
    return 1;
}
int CydTestCrateRng_subtype10CheckReplay(unsigned mode){
    if(mode!=refillMode||!owned)return 0;
    if(!mode)return CydTestCrateRng_exact(17);
    if(mode!=3U)return refillStage==1U&&CydTestCrateRng_exact(9)&&
                          hiddenExact(hiddenExpected);
    if(!faultInjected||refillStage||!CydTestCrateRng_exact(126)||
       !hiddenExact(hiddenExpected))return 0;
    /* The gameplay suffix has rolled back to126. Replay after the runner's
     * deliberate delay using the existing reservation, not the generator. */
    const Random_t saved=*owned;
    Random_t expected=refillExpected;expected.nextRand=2;
    if(!EspNativeRngReplayGuard_beginAttackProbe(owned))return 0;
    const uint8_t ai=DoomRPG_randNextByte(owned);
    const uint8_t hit=DoomRPG_randNextByte(owned);
    const uint8_t damage=DoomRPG_randNextByte(owned);
    const int bytes=ai==2U&&hit==refillExpected.randTable[0]&&
                    damage==refillExpected.randTable[1];
    if(!EspNativeRngReplayGuard_finishAttackReplay(owned,&saved,&expected,bytes)||
       !bytes||!hiddenExact(hiddenExpected))return 0;
    refillStage=2U;
    return CydTestCrateRng_exact(2);
}

/* P2b: the physical P2a fixture has no legal direction. Preserve its
 * geometry and compare the actual two-byte fallback combat suffix against
 * an ordinary preview with the same combat bytes, before arming AI217. */
int CydTestCrateRng_armSubtype10Move(uint16_t sprite,unsigned mode,
    int32_t* damage,int32_t* calcHit){
    EspNativeSubtype10Preview planned={0};
    const uint8_t hit=mode==4U?0U:255U;
    if((mode!=4U&&mode!=5U)||!damage||!calcHit||sprite!=149U||
       !CydTestCrateRng_exact(0)||armedSubtype10Sprite!=0xffffU)return 0;
    const Random_t saved=*owned;
    owned->randTable[6]=84U;owned->randTable[7]=2U;
    owned->randTable[8]=hit;owned->nextRand=6;
    if(!EspNativeGameplayMonsterTurn_previewSubtype10Ordinary(doomRpg,sprite,&planned)||
       planned.decision!=ESP_NATIVE_SUBTYPE10_PREVIEW_ATTACK||
       planned.draws!=4U||planned.weapon!=15U||planned.calcHit<=0||
       planned.hitLoops!=(unsigned)(mode==4U)||
       planned.missProjectileRng!=(unsigned)(mode==5U)||
       (mode==4U?(planned.damage+planned.armorDamage<=0||
                  planned.damage+planned.armorDamage>=30):
                 (planned.damage!=0||planned.armorDamage!=0))){
        *owned=saved;return 0;
    }
    *damage=planned.damage+planned.armorDamage;*calcHit=planned.calcHit;
    *owned=saved;
    owned->randTable[6]=84U;owned->randTable[7]=217U;
    owned->randTable[8]=37U;owned->randTable[9]=hit;
    armedSubtype10Sprite=sprite;moveMode=mode;
    return CydTestCrateRng_exact(0);
}
int CydTestCrateRng_armSubtype10Path(unsigned close){
    if((close!=0U&&close!=37U&&close!=38U)||!CydTestCrateRng_exact(0)||
       armedSubtype10Sprite!=0xffffU)return 0;
    if(close==0U){
        const EspPlayerViewState* view=EspPlayerView_view();
        if(!view||!CydTestSubtype10Diagonal_find(view->destX,view->destY,view->destAngle))return 0;
    }
    pathClose=close;pathDiagonal=close==0U;moveMode=6U;armedSubtype10Sprite=129U;return 1;
}
/* A separate path mode keeps ranged fallback and the historical open paths
 * disjoint. The same real ordered prefix lease owns special84. */
int CydTestCrateRng_armSubtype10BlockedPath(void){
    if(!CydTestCrateRng_armSubtype10Path(0U))return 0;
    moveMode=7U;
    return 1;
}
int CydTestCrateRng_subtype10BlockedArmed(uint16_t sprite){
    return moveMode==7U&&sprite==129U&&sprite==armedSubtype10Sprite;
}
int CydTestCrateRng_subtype10BlockedPublished(uint16_t sprite,unsigned suffixCalls){
    if(!CydTestCrateRng_subtype10BlockedArmed(sprite)||moveStage!=1U||
       moveDest!=871U||pathPrefix!=0||suffixCalls||!CydTestCrateRng_exact(1))return 0;
    moveStage=2U;
    return 1;
}
int CydTestCrateRng_subtype10BlockedDelivered(uint16_t sprite){
    if(!CydTestCrateRng_subtype10BlockedArmed(sprite)||moveStage!=2U||
       !CydTestCrateRng_exact(1))return 0;
    moveStage=3U;
    return 1;
}
/* Only at the real ordered member boundary. The preceding unmodified
 * diagonal Hellhound can consume zero (blocked) or one (tie) byte. */
int CydTestCrateRng_subtype10DiagonalArmed(uint16_t sprite){
    return pathDiagonal&&sprite==armedSubtype10Sprite;
}
int CydTestCrateRng_subtype10PathPrepare(uint16_t sprite,unsigned ordinal,
    unsigned delivered,unsigned count){
    if((!pathClose&&!pathDiagonal)||sprite!=129U)return 1;
    const int cursor=CydTestCrateRng_next();
    if(pathPrefix>=0||ordinal!=count||delivered+1U!=count||
       (count==2U?!pathCohortClosed:(!pathDiagonal||count!=1U||pathCohortClosed||cursor!=0))||
       cursor<0||cursor>1||!CydTestCrateRng_exact(cursor))return 0;
    pathPrefix=cursor;
    owned->randTable[cursor]=84U;
    if(!pathDiagonal){owned->randTable[cursor+1]=217U;
        owned->randTable[cursor+2]=(uint8_t)pathClose;}
    return CydTestCrateRng_exact(cursor);
}
int CydTestCrateRng_subtype10PathCohort(uint16_t sprite,unsigned ordinal,
    int status,int committed,int noAttack){
    if((!pathClose&&!pathDiagonal)||sprite==129U)return 1;
    const int cursor=CydTestCrateRng_next();
    if(sprite!=109U||ordinal!=1U||pathCohortClosed||!status||!noAttack||
       cursor!=(committed?1:0)||!CydTestCrateRng_exact(cursor))return 0;
    pathCohortClosed=1U;return 1;
}
int CydTestCrateRng_subtype10PathPrefix(void){return pathPrefix;}
int CydTestCrateRng_subtype10MoveArmed(uint16_t sprite){
    return moveMode!=0U&&sprite==armedSubtype10Sprite;
}
int CydTestCrateRng_subtype10MovePlan(uint16_t sprite,int32_t x,int32_t y,
    uint16_t mask,uint16_t source,uint16_t dest,unsigned calls){
    const EspPlayerViewState* view=EspPlayerView_view();
    const CydTestSubtype10Diagonal* witness=pathDiagonal&&view?CydTestSubtype10Diagonal_find(view->destX,view->destY,view->destAngle):NULL;
    if(CydTestCrateRng_subtype10BlockedArmed(sprite)||
       (!pathClose&&!pathDiagonal)||pathPrefix<0||sprite!=129U||moveStage||
       (pathDiagonal&&!witness)||!CydTestCrateRng_exact(pathPrefix+1)||
       x!=(witness?witness->goalX:480)||y!=(witness?witness->goalY:pathClose==37U?1824:1760)||mask!=0xfb87U||
       source!=871U||dest!=(witness?witness->dest:903U)||calls!=(pathDiagonal?1U:3U))return 0;
    moveStage=1U;moveDest=dest;return 1;
}
int CydTestCrateRng_subtype10NoMovePlan(uint16_t sprite,int32_t x,int32_t y,
    uint16_t mask,uint16_t source,unsigned calls){
    if(CydTestCrateRng_subtype10BlockedArmed(sprite)){
        if(moveStage||pathPrefix!=0||!CydTestCrateRng_exact(1)||
           x!=416||y!=1632||mask!=0xfb87U||source!=871U||calls)return 0;
        moveStage=1U;moveDest=source;return 1;
    }
    if(!CydTestCrateRng_subtype10MoveArmed(sprite)||moveStage||
       !CydTestCrateRng_exact(7)||x!=864||y!=544||mask!=0xfb87U||
       source!=268U||calls!=2U)return 0;
    moveStage=1U;moveDest=source;return 1;
}
int CydTestCrateRng_subtype10FallbackReady(uint16_t sprite){
    return CydTestCrateRng_subtype10MoveArmed(sprite)&&moveStage==1U&&
           moveDest==268U&&CydTestCrateRng_exact(9);
}
int CydTestCrateRng_subtype10FallbackResolved(uint16_t sprite){
    if(!CydTestCrateRng_subtype10MoveArmed(sprite)||moveStage!=1U||
       !CydTestCrateRng_exact(11))return 0;
    moveStage=2U;return 1;
}
int CydTestCrateRng_subtype10MoveCommitted(uint16_t sprite,int committed){
    if((!pathClose&&!pathDiagonal)||sprite!=129U||moveStage!=1U||!committed||
       !CydTestCrateRng_exact(pathPrefix+(pathDiagonal?2:4)))return 0;
    moveStage=2U;return 1;
}
int CydTestCrateRng_subtype10MoveResult(uint16_t sprite,uint16_t tile){
    if(CydTestCrateRng_subtype10BlockedArmed(sprite))
        return moveStage==3U&&tile==871U&&moveDest==tile&&CydTestCrateRng_exact(1);
    return CydTestCrateRng_subtype10MoveArmed(sprite)&&moveStage==2U&&
           tile==moveDest&&CydTestCrateRng_exact(pathDiagonal?pathPrefix+2:pathClose?pathPrefix+4:11);
}
#endif
