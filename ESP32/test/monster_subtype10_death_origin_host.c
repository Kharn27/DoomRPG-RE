#include "esp_native_subtype10_death_origin.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(EspNativeSubtype10DeathOrigins)==25U,"packed origin size");

int main(void) {
    EspNativeSubtype10DeathOrigins origins={0}, before, saved;
    unsigned cases=0;
    for (uint16_t i=0;i<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++i) {
        assert(EspNativeSubtype10DeathOrigin_classify(&origins,i,0)==ESP_SUBTYPE10_DEATH_UNKNOWN);
        assert(EspNativeSubtype10DeathOrigin_classify(&origins,i,1)==ESP_SUBTYPE10_DEATH_ALIVE);
    }
    for (uint16_t i=0;i<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++i) {
        for (int origin=ESP_SUBTYPE10_DEATH_UNKNOWN;origin<=ESP_SUBTYPE10_DEATH_SPECIAL;++origin) {
            for (uint16_t j=0;j<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++j)
                assert(EspNativeSubtype10DeathOrigin_write(&origins,j,(EspNativeSubtype10DeathOrigin)(j%4U)));
            before=origins;
            assert(EspNativeSubtype10DeathOrigin_write(&origins,i,(EspNativeSubtype10DeathOrigin)origin));
            assert(EspNativeSubtype10DeathOrigin_classify(&origins,i,0)==origin);
            assert(EspNativeSubtype10DeathOrigin_classify(&origins,i,1)==
                (origin==ESP_SUBTYPE10_DEATH_UNKNOWN?ESP_SUBTYPE10_DEATH_ALIVE:ESP_SUBTYPE10_DEATH_INVALID));
            for (uint16_t j=0;j<ESP_NATIVE_GAMEPLAY_MONSTER_MAX_COUNT;++j)
                if (i!=j) assert(EspNativeSubtype10DeathOrigin_read(&origins,j)==
                                 EspNativeSubtype10DeathOrigin_read(&before,j));
            saved=origins;
            assert(!EspNativeSubtype10DeathOrigin_write(&origins,100U,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(!EspNativeSubtype10DeathOrigin_write(&origins,i,ESP_SUBTYPE10_DEATH_ALIVE));
            assert(!EspNativeSubtype10DeathOrigin_write(&origins,i,ESP_SUBTYPE10_DEATH_INVALID));
            assert(!EspNativeSubtype10DeathOrigin_write(NULL,i,ESP_SUBTYPE10_DEATH_NORMAL));
            assert(!memcmp(&saved,&origins,sizeof saved));
            assert(EspNativeSubtype10DeathOrigin_classify(&origins,i,2)==ESP_SUBTYPE10_DEATH_INVALID);
            assert(EspNativeSubtype10DeathOrigin_read(&origins,100U)==ESP_SUBTYPE10_DEATH_INVALID);
            assert(EspNativeSubtype10DeathOrigin_read(NULL,i)==ESP_SUBTYPE10_DEATH_INVALID);
            origins=before;
            assert(!memcmp(&origins,&before,sizeof before));
            ++cases;
        }
    }
    printf("SUBTYPE10 P3b-b3 packed origin PASS slots=100 states=4 cases=%u bytes=%u unknown=preserved\n",cases,(unsigned)sizeof origins);
    return 0;
}
