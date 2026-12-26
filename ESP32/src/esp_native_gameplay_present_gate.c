#include <stdint.h>

#include "esp_native_gameplay_present_gate.h"
#include "platform_video_c_bridge.h"
#include "esp_native_gameplay_level_up.h"
#include "esp_native_gameplay_transition.h"
#include "esp_native_transition_presentation.h"

static uint8_t gateArmed;
static unsigned int suppressedCount;

/* The action layer is a leaf behind this permanent gate.  Keeping the gate as
 * the native public presentation facade preserves the already-validated one-shot suppression
 * contract while allowing Action feedback to decorate a frame immediately
 * before the physical present. */
extern int EspNativeGameplayActionEngine_present(void);

int EspNativeGameplayPresentGate_armOne(void) {
    if (gateArmed != 0U) return 0;
    gateArmed = 1U;
    return 1;
}

void EspNativeGameplayPresentGate_cancel(void) {
    gateArmed = 0U;
}

int EspNativeGameplayPresentGate_isArmed(void) {
    return gateArmed != 0U;
}

unsigned int EspNativeGameplayPresentGate_suppressedCount(void) {
    return suppressedCount;
}

int EspNativeGameplayPresentGate_canPresentUnsuppressed(void) {
    return gateArmed == 0U &&
        !EspNativeTransitionPresentation_isLoadingActive() &&
        !EspNativeGameplayTransition_isWaitingStats() &&
        !EspNativeGameplayLevelUp_isActive();
}

int Esp32PlatformVideo_present(void) {
    if (gateArmed != 0U) {
        gateArmed = 0U;
        ++suppressedCount;
        return 1;
    }

    /*
     * Full-screen transition loading is a stronger presentation owner than
     * every gameplay compositor. Stop here, before Action/GIB/HIT decorators
     * can touch the logical framebuffer and before the physical present.
     * TransitionPresentation itself uses Esp32PlatformVideo_presentBase()
     * for its own progress frames, so the loading UI remains publishable.
     */
    if (EspNativeTransitionPresentation_isLoadingActive()) {
        return 1;
    }

    /* A completed CHANGEMAP door may install the full-screen stats frame
     * while the source gameplay session is still active. That session may
     * continue ticking feedback/ambient owners, but NONE of its public
     * presents may publish source-world pixels over WAIT_STATS. Stats itself
     * uses the direct physical present; the tap handoff replaces this owner
     * with the existing loading presentation before the target is committed.
     * This guard has no effect on direct/no-stats map exits. */
    if (EspNativeGameplayTransition_isWaitingStats()) {
        return 1;
    }

    /*
     * LEVEL UP owns the physical screen until an explicit tap. World/death/gib
     * code may continue settling its internal framebuffer state, but none of
     * those gameplay presents can reach the CYD. Resident gameplay arms one
     * exact bypass only for the full world redraw that closes the modal.
     */
    if (EspNativeGameplayLevelUp_filterGameplayPresent()) {
        /*
         * Hidden gameplay compositors still draw into the one shared logical
         * framebuffer before they ask to present. Rebuild the modal here rather
         * than merely suppressing the physical publish, otherwise a later
         * direct/bounded presenter could expose that hidden world frame.
         */
        return EspNativeGameplayLevelUp_repaintOwned();
    }

    return EspNativeGameplayActionEngine_present();
}
