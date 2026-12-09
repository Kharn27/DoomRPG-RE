#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_native_gameplay_hub.h"
#include "esp_native_gameplay_hub_touch_ui.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_inventory_ui.h"

static const char* targetName(uint8_t target) {
    return target == ESP_NATIVE_SYS_SAVE ? "SAVE" :
           target == ESP_NATIVE_SYS_LOAD ? "LOAD" : "EXIT";
}

int EspNativeGameplayHubTouchUi_classifyBase(
    int logicalX,
    int logicalY,
    struct EspNativeGameplayTouchHit_s* outHit);

EspNativeGameplayInputStatus EspNativeGameplayInput_consumeBase(
    EspNativeGameplayInputState* outIntent);

static int targetForPoint(int logicalX,
                          int logicalY,
                          uint8_t* outTarget,
                          uint8_t* outTop,
                          uint8_t* outBottom) {
#if ESP_INVENTORY_NATIVE
    if(EspHubHd_active()&&!EspNativeGameplaySave_slotSelectorActive()){
        if(!outTarget||!outTop||!outBottom)return 0;
        const uint8_t hit=EspHubHd_hit(ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM,logicalX,logicalY);
        if(hit<ESP_HUB_HD_SYS_FIRST||hit>=ESP_HUB_HD_SYS_FIRST+3U)return 0;
        *outTarget=(uint8_t)(hit-ESP_HUB_HD_SYS_FIRST);
        const EspInventoryRect q=EspHubHd_systemRect(*outTarget);
        *outTop=(uint8_t)((q.t+1)/2);*outBottom=(uint8_t)((q.b-1)/2);
        return 1;
    }
#endif
    if (outTarget == NULL || outTop == NULL || outBottom == NULL ||
        logicalX < ESP_NATIVE_SYS_BUTTON_LEFT ||
        logicalX > ESP_NATIVE_SYS_BUTTON_RIGHT) {
        return 0;
    }
    for (uint8_t row = 0U; row < ESP_NATIVE_SYS_COUNT; ++row) {
        const int top = ESP_NATIVE_SYS_BUTTON_TOP + row *
            (ESP_NATIVE_SYS_BUTTON_HEIGHT + ESP_NATIVE_SYS_BUTTON_GAP);
        const int bottom = top + ESP_NATIVE_SYS_BUTTON_HEIGHT - 1;
        if (logicalY >= top && logicalY <= bottom) {
            *outTarget = row;
            *outTop = (uint8_t)top;
            *outBottom = (uint8_t)bottom;
            return 1;
        }
    }
    return 0;
}

int EspNativeGameplayHubTouchUi_classify(
    int logicalX,
    int logicalY,
    struct EspNativeGameplayTouchHit_s* outHitBase) {
    const EspNativeGameplayHubView* hub = EspNativeGameplayHub_view();
    EspNativeGameplayTouchHit* outHit =
        (EspNativeGameplayTouchHit*)outHitBase;
    uint8_t target;
    uint8_t top;
    uint8_t bottom;

    if (hub == NULL || hub->active == 0U ||
        hub->page != ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM) {
        return EspNativeGameplayHubTouchUi_classifyBase(
            logicalX, logicalY, outHitBase);
    }

    if (EspNativeGameplaySave_slotSelectorActive()) {
        if (EspNativeGameplaySave_artSelectorActive()) {
            // Full-screen physical modal: no invisible HUB tabs or SYS controls.
            if(logicalX<0 || logicalX>=160 || logicalY<0 || logicalY>=120)return -1;
            if(outHit != NULL){
                memset(outHit,0,sizeof(*outHit));
                outHit->action=ESP_NATIVE_GAMEPLAY_ACTION_SELECT;
                outHit->zone=ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
                outHit->left=0;outHit->top=0;outHit->right=159;outHit->bottom=119;
            }
            return 1;
        }
        if (logicalY >= 47 && logicalY <= 116) {
            if (outHit != NULL) {
                memset(outHit, 0, sizeof(*outHit));
                outHit->action = ESP_NATIVE_GAMEPLAY_ACTION_SELECT;
                outHit->zone = ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
                outHit->left = 0; outHit->top = 47;
                outHit->right = 159; outHit->bottom = 116;
            }
            return 1;
        }
        if (logicalY >= 21) return -1;
    }
    if (outHit != NULL &&
        targetForPoint(logicalX, logicalY, &target, &top, &bottom)) {
        memset(outHit, 0, sizeof(*outHit));
        outHit->action = ESP_NATIVE_GAMEPLAY_ACTION_SELECT;
        outHit->zone = ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
        outHit->left = ESP_NATIVE_SYS_BUTTON_LEFT;
        outHit->top = top;
        outHit->right = ESP_NATIVE_SYS_BUTTON_RIGHT;
        outHit->bottom = bottom;
#if ESP_INVENTORY_NATIVE
        if(EspHubHd_active()){
            const EspInventoryRect q=EspHubHd_systemRect(target);
            outHit->left=(uint8_t)((q.l+1)/2);outHit->right=(uint8_t)((q.r-1)/2);
        }
#endif
        printf("[NATIVESAVE] TOUCH-HIT row=%s logical=%d,%d action=SELECT direct=yes\n",
               targetName(target),
               logicalX, logicalY);
        return 1;
    }

    /* Preserve tabs/header Back, but never let blank SYS content synthesize a
     * generic SELECT that could confirm Exit outside its own button. */
#if ESP_INVENTORY_NATIVE
    if(EspHubHd_active()&&!EspNativeGameplaySave_slotSelectorActive())
        return EspNativeGameplayHubTouchUi_classifyBase(logicalX,logicalY,outHitBase);
#endif
    if (logicalY >= 21 && logicalY < 120) return -1;
    return EspNativeGameplayHubTouchUi_classifyBase(
        logicalX, logicalY, outHitBase);
}

EspNativeGameplayInputStatus EspNativeGameplayInput_consume(
    EspNativeGameplayInputState* outIntent) {
    EspNativeGameplayInputStatus inputStatus =
        EspNativeGameplayInput_consumeBase(outIntent);
    const EspNativeGameplayHubView* hub;
    uint8_t target;
    uint8_t top;
    uint8_t bottom;

    if (inputStatus != ESP_NATIVE_GAMEPLAY_INPUT_OK || outIntent == NULL) {
        return inputStatus;
    }

    hub = EspNativeGameplayHub_view();
    if (hub == NULL || hub->active == 0U ||
        hub->page != ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM) {
        return inputStatus;
    }

    if (EspNativeGameplaySave_slotSelectorActive() &&
        outIntent->action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT) {
        const int selected = EspNativeGameplaySave_touchSlot(
            (int)outIntent->logicalX, (int)outIntent->logicalY);
        if (selected != 2) {
            outIntent->action = ESP_NATIVE_GAMEPLAY_ACTION_NONE;
            outIntent->zone = ESP_NATIVE_GAMEPLAY_ZONE_NONE;
        }
        return inputStatus;
    }
    if (outIntent->action != ESP_NATIVE_GAMEPLAY_ACTION_SELECT ||
        !targetForPoint((int)outIntent->logicalX,
                        (int)outIntent->logicalY,
                        &target, &top, &bottom)) {
        return inputStatus;
    }

    {
        const uint8_t current = EspNativeGameplaySave_statusCursor();
        if (current >= ESP_NATIVE_SYS_COUNT) {
            printf("[NATIVESAVE] TOUCH-PRESELECT row=%s cursor=%u direct=blocked reason=invalid-owner\n",
                   targetName(target),
                   (unsigned int)current);
            outIntent->action = ESP_NATIVE_GAMEPLAY_ACTION_NONE;
            outIntent->zone = ESP_NATIVE_GAMEPLAY_ZONE_NONE;
            return inputStatus;
        }
        if (target != current) {
            const uint8_t cursorAction =
                target == (uint8_t)((current + 1U) % ESP_NATIVE_SYS_COUNT)
                    ? ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK
                    : ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD;
            EspNativeGameplayHubStatus hubStatus =
                EspNativeGameplayHub_handleAction(cursorAction);
            const uint8_t after = EspNativeGameplaySave_statusCursor();
            if ((hubStatus != ESP_NATIVE_GAMEPLAY_HUB_REDRAWN &&
                 hubStatus != ESP_NATIVE_GAMEPLAY_HUB_OK) ||
                after != target) {
                printf("[NATIVESAVE] TOUCH-PRESELECT row=%s status=%s cursor=%u->%u direct=blocked\n",
                       targetName(target),
                       EspNativeGameplayHub_statusName(hubStatus),
                       (unsigned int)current, (unsigned int)after);
                outIntent->action = ESP_NATIVE_GAMEPLAY_ACTION_NONE;
                outIntent->zone = ESP_NATIVE_GAMEPLAY_ZONE_NONE;
                return inputStatus;
            }
        }
    }

    printf("[NATIVESAVE] TOUCH-DISPATCH row=%s logical=%u,%u action=SELECT direct=yes\n",
           targetName(target),
           (unsigned int)outIntent->logicalX,
           (unsigned int)outIntent->logicalY);
    return inputStatus;
}
