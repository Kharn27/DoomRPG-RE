#include <assert.h>
#include <stdio.h>
#include "esp_turn_lamp.h"
int main(void) {
    EspTurnLampState s = {0};
    assert(EspTurnLamp_update(&s, 100, 0) == 0);
    assert(EspTurnLamp_update(&s, 100, 1) == 1);
    assert(EspTurnLamp_update(&s, 299, 1) == 0);
    EspTurnLamp_replaced(&s);
    assert(EspTurnLamp_update(&s, 299, 1) == 1);
    assert(EspTurnLamp_update(&s, 300, 1) == -1);
    EspTurnLamp_replaced(&s);
    assert(EspTurnLamp_update(&s, 499, 1) == 0);
    assert(EspTurnLamp_update(&s, 500, 1) == 1);
    assert(EspTurnLamp_update(&s, 501, 0) == -1);
    assert(EspTurnLamp_update(&s, 502, 0) == 0);
    assert(EspTurnLamp_update(&s, 503, 1) == 1);
    EspTurnLamp_reset(&s);
    assert(EspTurnLamp_update(&s, UINT32_MAX-100U, 1) == 1);
    assert(EspTurnLamp_update(&s, 99U, 1) == -1);
    assert(EspTurnLamp_update(&s, 299U, 1) == 1);
    assert(EspTurnLamp_update(&s, 300U, 0) == -1);
    EspTurnLamp_reset(&s);
    assert(EspTurnLamp_updateShared(&s, 1000, 1, 0) == 1);
    assert(EspTurnLamp_updateShared(&s, 1010, 1, 1) == -1);
    assert(EspTurnLamp_updateShared(&s, 1200, 1, 1) == 0);
    EspTurnLamp_replaced(&s);
    assert(EspTurnLamp_updateShared(&s, 1499, 1, 1) == 0);
    assert(EspTurnLamp_updateShared(&s, 1500, 1, 0) == 1);
    assert(EspTurnLamp_updateShared(&s, 1699, 1, 0) == 0);
    assert(EspTurnLamp_updateShared(&s, 1700, 1, 0) == -1);
    assert(EspTurnLamp_updateShared(&s, 1800, 1, 1) == 0);
    assert(EspTurnLamp_updateShared(&s, 1900, 0, 1) == 0);
    assert(EspTurnLamp_updateShared(&s, 2300, 0, 0) == 0);
    puts("PASS turn lamp blink/full present/release/wrap and pickup priority");
    return 0;
}
