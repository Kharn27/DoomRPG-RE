#ifndef ESP_RES60_LOCOMOTION_POLICY_H
#define ESP_RES60_LOCOMOTION_POLICY_H
#include "esp_native_gameplay_input.h"
/* The actual camera image replaces the cosmetic touch flash in HD WORLD.
 * Existing modal/automap/weapon/select owners and a prior touch lease retain
 * their original presentation path. This predicate does not admit input. */
static inline int EspRes60Locomotion_cameraFeedback(
    unsigned action,int hdWorld,int priorLease) {
    if(!hdWorld||priorLease)return 0;
    switch(action){
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:return 1;
    default:return 0;
    }
}
#endif
