#include <stdint.h>
#include <stdio.h>

#include "esp_native_gameplay_hub.h"
#include "esp_inventory_ui.h"
#if ESP_INVENTORY_NATIVE
#include "esp_native_gameplay_input.h"
#include <esp_timer.h>
#endif
#include "esp_native_gameplay_event_chain.h"
#include "esp_native_gameplay_hub_action_gate.h"
#include "esp_native_gameplay_monster_state.h"
#include "esp_native_resident_gameplay.h"

/*
 * Resident gameplay already gives HUB exclusive input ownership, but the
 * action/feedback service sits higher in the composed session chain. Without
 * this gate a pickup message or viewport flash can expire while HUB owns the
 * framebuffer, restoring stale world pixels underneath the menu overlay.
 *
 * Pause only this world/action presentation leaf. The HUB itself, checkpoint
 * SAVE/LOAD input, and the generic resident gameplay service remain live. Time
 * is not rebased: once HUB closes, the real service observes the actual elapsed
 * lease and expires feedback immediately when it is already due.
 */
int EspNativeGameplayHubActionGate_service(struct DoomRPG_s* doomRpg) {
    static uint8_t paused;

    if (EspNativeGameplayHub_isActive() ||
        EspNativeResidentGameplay_isAutomapActive() ||
        EspNativeGameplayEventChain_isWaiting()) {
#if ESP_INVENTORY_NATIVE
        /* The existing modal action gate is serviced on the main task.
         * Never compete with a queued touch or reopen the resident owner. */
        if(EspInventoryUi_active()){
            const EspNativeGameplayInputState* input=EspNativeGameplayInput_peek();
            if(!input||!input->pending)EspInventoryUi_service((uint32_t)(esp_timer_get_time()/1000));
        }
#endif
        if (paused == 0U) {
            paused = 1U;
            printf("[HUBACTIONGATE] PAUSE owner=%s worldActionFeedback=yes timer=realtime mutation=no\n",
                   EspNativeGameplayHub_isActive() ? "hub" :
                   EspNativeGameplayEventChain_isWaiting() ? "script-wait" : "automap");
        }
        return 1;
    }

    if (paused != 0U) {
        paused = 0U;
        printf("[HUBACTIONGATE] RESUME owner=world worldActionFeedback=yes timer=realtime mutation=no\n");
    }
    return EspNativeGameplayMonsterState_actionService(doomRpg);
}
