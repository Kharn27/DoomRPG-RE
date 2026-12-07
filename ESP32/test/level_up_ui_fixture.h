#ifndef LEVEL_UP_UI_FIXTURE_H
#define LEVEL_UP_UI_FIXTURE_H
#include "esp_level_up_ui.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
namespace LevelUpUiFixture {
inline EspNativeGameplayLevelUpView sample(unsigned id){
    EspNativeGameplayLevelUpView v{};
    v.levelBefore=4;v.levelAfter=5;v.levelUps=1;
    v.maxHealthCurrent=47;v.maxHealthGain=5;
    v.maxArmorCurrent=36;v.maxArmorGain=4;
    v.defenseCurrent=23;v.defenseGain=2;
    v.strengthCurrent=18;v.strengthGain=1;
    v.agilityCurrent=20;v.agilityGain=1;
    v.accuracyCurrent=23;v.accuracyGain=2;
    if(id==2U){
        v.levelBefore=98;v.levelAfter=100;v.levelUps=2;
        v.maxHealthCurrent=99;v.maxHealthGain=0;
        v.maxArmorCurrent=99;v.maxArmorGain=1;
        v.defenseCurrent=99;v.defenseGain=0;
        v.accuracyCurrent=99;v.accuracyGain=0;
    }
    return v;
}
inline bool permitted(int x,int y){
    if(x>=145 && x<252 && y>=40 && y<57)return true;
    const int xs[6]={36,126,218,88,180,272};
    const int xe[6]={77,169,264,104,195,287};
    if((y>=122 && y<131)||(y>=157 && y<166))
        for(int i=0;i<6;i++)if(x>=xs[i]&&x<xe[i])return true;
    return false;
}
inline bool check(unsigned id){
    auto v=sample(id);
    /* Exhaustive physical-to-logical hit rectangle, including its four edges. */
    for(int y=-1;y<=120;y++)for(int x=-1;x<=160;x++){
        const bool expected=(x>=43 && x<117 && y>=102 && y<116);
        if(!!EspNativeGameplayLevelUp_continueHit(x,y)!=expected)return false;
    }
    if(!EspLevelUpUi_validate(&v) || EspLevelUpUi_crc("123456789",9)!=0xcbf43926U)return false;
    auto bad=v;bad.maxHealthGain=6;
    if(EspLevelUpUi_validate(&bad) || EspLevelUpUi_validate(nullptr))return false;
    bad=v;bad.levelUps=0;
    if(EspLevelUpUi_validate(&bad))return false;
    bad=v;bad.accuracyCurrent=100;
    if(EspLevelUpUi_validate(&bad))return false;
    const auto copy=v;
    uint16_t* raw=(uint16_t*)malloc((ESP_LU_PIXELS+2)*sizeof(uint16_t));
    if(!raw)return false;
    bool ok=true;unsigned changes=0,header=0,first=0,last=0;
    for(int top=0;ok && top<ESP_LU_HEIGHT;top+=ESP_LU_ROWS){
        for(int i=0;i<ESP_LU_PIXELS+2;i++)raw[i]=0x1234;
        ok=EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,top,&v) &&
           raw[0]==0x1234 && raw[ESP_LU_PIXELS+1]==0x1234;
        for(int i=0;ok && i<ESP_LU_PIXELS;i++)if(raw[i+1]!=0x1234){
            const int x=i%ESP_LU_WIDTH,y=top+i/ESP_LU_WIDTH;
            ok=permitted(x,y);
            ++changes;
            if(y<57)++header;
            if(y>=122 && y<131)++first;
            if(y>=157 && y<166)++last;
        }
    }
    ok=ok && changes>100 && header && first && last &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,1,&v) &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS-1,0,&v) &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,240,&v) &&
       memcmp(&v,&copy,sizeof(v))==0;
    free(raw);
    return ok;
}
}
#endif
