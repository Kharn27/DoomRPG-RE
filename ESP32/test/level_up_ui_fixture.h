#ifndef LEVEL_UP_UI_FIXTURE_H
#define LEVEL_UP_UI_FIXTURE_H
#include "esp_level_up_ui.h"
#include "esp_level_up_index_lz4.h"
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
    const int xs[6]={29,119,211,86,178,270};
    const int xe[6]={81,171,263,104,196,288};
    if((y>=103 && y<119)||(y>=149 && y<165))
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
    unsigned cellRows[2][6]={};
    for(int top=0;ok && top<ESP_LU_HEIGHT;top+=ESP_LU_ROWS){
        for(int i=0;i<ESP_LU_PIXELS+2;i++)raw[i]=0x1234;
        ok=EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,top,&v) &&
           raw[0]==0x1234 && raw[ESP_LU_PIXELS+1]==0x1234;
        for(int i=0;ok && i<ESP_LU_PIXELS;i++)if(raw[i+1]!=0x1234){
            const int x=i%ESP_LU_WIDTH,y=top+i/ESP_LU_WIDTH;
            ok=permitted(x,y);
            ++changes;
            if(y<57)++header;
            if(y>=103 && y<119)++first;
            if(y>=149 && y<165)++last;
            const int xs[6]={29,119,211,86,178,270};
            const int xe[6]={81,171,263,104,196,288};
            for(int row=0;row<2;row++){
                const int start=row?149:103;
                if(y>=start && y<start+16)
                    for(int cell=0;cell<6;cell++)
                        if(x>=xs[cell] && x<xe[cell])
                            cellRows[row][cell]|=1U<<(y-start);
            }
        }
    }
    /* Every value/gain occupies exactly 12 centered physical rows:
     * two clear rows above and below, no hidden shrink-to-fit. */
    for(int row=0;row<2;row++)for(int cell=0;cell<6;cell++)
        ok=ok && cellRows[row][cell]==0x3ffcU;
    ok=ok && changes>100 && header && first && last &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,1,&v) &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS-1,0,&v) &&
       !EspLevelUpUi_composeBand(raw+1,ESP_LU_PIXELS,240,&v) &&
       memcmp(&v,&copy,sizeof(v))==0;
    if(ok && id==3U){
        // Reuse existing fixture allocation, no extra band or runner profile.
        const uint8_t invalid[]={0x10,0x42,0,0,0};
        raw[0]=raw[ESP_LU_PIXELS+1]=0x1234;
        for(unsigned i=0;i<ESP_LU_PIXELS;i++)raw[i+1]=0xa55a;
        ok=!EspLevelUpIndexLz4::decodeIndices(invalid,sizeof(invalid),0,sizeof(invalid),raw+1,ESP_LU_PIXELS) &&
           !EspLevelUpIndexLz4::decodeIndices(invalid,sizeof(invalid),0,sizeof(invalid)+1,raw+1,ESP_LU_PIXELS);
        for(unsigned i=ESP_LU_PIXELS/2;i<ESP_LU_PIXELS;i++)ok=ok && raw[i+1]==0xa55a;
        ok=ok && raw[0]==0x1234 && raw[ESP_LU_PIXELS+1]==0x1234;
        // Generic smaller blocks, direct random access and exact RGB565 raw path.
        const uint8_t pack[]={1,2,3,4,5,6,7,8};
        uint16_t palette[256]={};
        palette[5]=0x1235;palette[6]=0x1236;palette[7]=0x1237;palette[8]=0x1238;
        ok=ok && EspUiAssetBlock::decodeIndices(pack,sizeof(pack),4,8,raw+1,4,4) &&
           EspUiAssetBlock::expand(raw+1,4,4,palette,256) &&
           raw[1]==0x1235 && raw[4]==0x1238 && raw[5]==0xa55a &&
           EspUiAssetBlock::decodeIndices(pack,sizeof(pack),0,4,raw+1,4,4) &&
           memcmp(raw+1,pack,4)==0 &&
           !EspUiAssetBlock::decodeIndices(pack,sizeof(pack),4,8,raw+1,4,3) &&
           !EspUiAssetBlock::expand(raw+1,4,4,palette,255) &&
           EspUiAssetBlock::decode(pack,sizeof(pack),4,8,reinterpret_cast<uint8_t*>(raw+1),4,8) &&
           memcmp(raw+1,pack+4,4)==0 && raw[0]==0x1234 && raw[ESP_LU_PIXELS+1]==0x1234;
    }
    free(raw);
    return ok;
}
}
#endif
