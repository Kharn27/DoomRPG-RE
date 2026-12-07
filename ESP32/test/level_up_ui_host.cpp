#include "level_up_ui_fixture.h"
#include <assert.h>
#include <stdio.h>
int main(){
    for(unsigned i=1;i<=3;i++)assert(LevelUpUiFixture::check(i));
    puts("PASS LEVEL-UP-UI native band compositor: normal, cap, multi-level, guards");
}
