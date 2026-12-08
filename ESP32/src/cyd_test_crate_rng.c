#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_crate_rng.h"
#include "esp_native_process_rng_owner.h"
#include "esp_native_gameplay_monster_turn.h"

extern DoomRPG_t* doomRpg;
#include <string.h>

static Random_t before;
static Random_t* owned;
static uint16_t armedSubtype10Sprite=0xffffU;

int CydTestCrateRng_begin(void){
    Random_t* rng=EspNativeProcessRng_live();
    if(owned||!rng)return 0;
    before=*rng;
    owned=rng;
    armedSubtype10Sprite=0xffffU;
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
        if(armedSubtype10Sprite!=0xffffU){
            if(i==6U)expected=84U;
            if(i==8U)expected=255U;
        }
        if(owned->randTable[i]!=expected)return 0;
    }
    return 1;
}
int CydTestCrateRng_restore(void){
    int exact;
    if(!owned||!CydTestCrateRng_exact(CydTestCrateRng_next()))return 0;
    *owned=before;
    exact=memcmp(owned,&before,sizeof before)==0;
    if(exact){owned=0;armedSubtype10Sprite=0xffffU;memset(&before,0,sizeof before);}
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
    return sprite!=0xffffU&&sprite==armedSubtype10Sprite&&CydTestCrateRng_exact(6);
}
#endif
