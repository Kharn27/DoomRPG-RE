#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "esp_native_gameplay_hub.h"
#include "esp_native_gameplay_input.h"
#include "esp_native_gameplay_save_ui.h"
#include "esp_inventory_ui.h"

int EspNativeGameplayHubTouchUi_classify(
    int x, int y, EspNativeGameplayTouchHit* hit);
EspNativeGameplayInputStatus EspNativeGameplayInput_consume(
    EspNativeGameplayInputState* intent);

static EspNativeGameplayHubView hub;
static EspNativeGameplayInputState pending;
static uint8_t cursor;
static int navigationCalls;
static int navigationFails;
static EspNativeGameplayInputStatus consumeStatus;
static int slotSelector, slotResult, slotCalls;
static int slotX, slotY;

const EspNativeGameplayHubView* EspNativeGameplayHub_view(void) { return &hub; }
uint8_t EspNativeGameplaySave_statusCursor(void) { return cursor; }
static int artSelector;
#if ESP_INVENTORY_NATIVE
static int hdActive,baseCalls;
int EspHubHd_active(void){return hdActive;}
#endif
int EspNativeGameplaySave_slotSelectorActive(void) { return slotSelector; }
int EspNativeGameplaySave_artSelectorActive(void) { return artSelector; }
int EspNativeGameplaySave_touchSlot(int x, int y) {
    ++slotCalls;
    slotX = x; slotY = y;
    return slotResult;
}
const char* EspNativeGameplayHub_statusName(EspNativeGameplayHubStatus status) {
    (void)status;
    return "mock";
}
EspNativeGameplayHubStatus EspNativeGameplayHub_handleAction(uint8_t action) {
    ++navigationCalls;
    if (navigationFails) return ESP_NATIVE_GAMEPLAY_HUB_IO_FAILED;
    assert(action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK ||
           action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD);
    cursor = (uint8_t)((cursor + (action == ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK
                                 ? 1 : ESP_NATIVE_SYS_COUNT - 1)) %
                      ESP_NATIVE_SYS_COUNT);
    return ESP_NATIVE_GAMEPLAY_HUB_REDRAWN;
}
int EspNativeGameplayHubTouchUi_classifyBase(
    int x, int y, EspNativeGameplayTouchHit* hit) {
#if ESP_INVENTORY_NATIVE
    ++baseCalls;
    if(hdActive&&!slotSelector){
        const unsigned target=EspHubHd_hit(hub.page,x,y);
        if(target==ESP_INVENTORY_MISS)return -1;
        assert(target>=ESP_INVENTORY_TAB_INV&&target<=ESP_INVENTORY_BACK);
    }
#endif
    (void)x; (void)y; (void)hit;
    return 0; /* Distinct fallback witness: actual header/tab logic owns these. */
}
EspNativeGameplayInputStatus EspNativeGameplayInput_consumeBase(
    EspNativeGameplayInputState* intent) {
    if (intent != NULL) *intent = pending;
    return consumeStatus;
}

static int rowTop(int row) {
    return ESP_NATIVE_SYS_BUTTON_TOP + row *
        (ESP_NATIVE_SYS_BUTTON_HEIGHT + ESP_NATIVE_SYS_BUTTON_GAP);
}

int main(void) {
    EspNativeGameplayTouchHit hit;
    EspNativeGameplayInputState intent;
    hub.active = 1;
    hub.page = ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM;

    /* Every logical content pixel must belong to exactly its painted card or
     * be rejected, especially gaps/margins while Exit is armed. */
    for (int y = 21; y < 120; ++y) {
        for (int x = 0; x < 160; ++x) {
            int expectedRow = -1;
            for (int row = 0; row < ESP_NATIVE_SYS_COUNT; ++row) {
                if (x >= ESP_NATIVE_SYS_BUTTON_LEFT &&
                    x <= ESP_NATIVE_SYS_BUTTON_RIGHT && y >= rowTop(row) &&
                    y < rowTop(row) + ESP_NATIVE_SYS_BUTTON_HEIGHT)
                    expectedRow = row;
            }
            const int result = EspNativeGameplayHubTouchUi_classify(x, y, &hit);
            assert(result == (expectedRow < 0 ? -1 : 1));
            if (expectedRow >= 0) {
                assert(hit.action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
                assert(hit.top == rowTop(expectedRow));
                assert(hit.bottom == rowTop(expectedRow) + ESP_NATIVE_SYS_BUTTON_HEIGHT - 1);
            }
        }
    }
    assert(EspNativeGameplayHubTouchUi_classify(10, 10, &hit) == 0);
    assert(EspNativeGameplayHubTouchUi_classify(80, 25, &hit) == -1);

    consumeStatus = ESP_NATIVE_GAMEPLAY_INPUT_OK;
    pending.action = ESP_NATIVE_GAMEPLAY_ACTION_SELECT;
    pending.zone = ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
    pending.logicalX = 80;
    /* All nine cursor/target pairs: row changes cancel the old confirmation
     * through the normal owner, then preserve SELECT for the new target. */
    for (int from = 0; from < ESP_NATIVE_SYS_COUNT; ++from) {
        for (int to = 0; to < ESP_NATIVE_SYS_COUNT; ++to) {
            cursor = (uint8_t)from;
            pending.logicalY = (uint8_t)(rowTop(to) + 10);
            navigationCalls = 0;
            assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
            assert(cursor == to);
            assert(navigationCalls == (from == to ? 0 : 1));
            assert(intent.action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
        }
    }
    cursor = ESP_NATIVE_SYS_COUNT;
    assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(intent.action == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    cursor = ESP_NATIVE_SYS_SAVE;
    navigationFails = 1;
    assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(intent.action == ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    assert(cursor == ESP_NATIVE_SYS_SAVE);
    consumeStatus = ESP_NATIVE_GAMEPLAY_INPUT_EMPTY;
    navigationCalls = 0;
    assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_EMPTY);
    assert(navigationCalls == 0);

    /* The multislot overlay owns SYS content while open. No tap may navigate
     * the underlying SAVE/LOAD/EXIT cards, even when Exit is selected. */
    slotSelector = 1;
    cursor = ESP_NATIVE_SYS_EXIT;
    navigationFails = 0;
    for (int y = 21; y < 120; ++y) {
        for (int x = 0; x < 160; ++x) {
            int result = EspNativeGameplayHubTouchUi_classify(x, y, &hit);
            assert(result == (y >= 47 && y <= 116 ? 1 : -1));
            if (result == 1) {
                assert(hit.top == 47 && hit.bottom == 116);
                assert(hit.left == 0 && hit.right == 159);
                assert(hit.action == ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
            }
        }
    }
    assert(EspNativeGameplayHubTouchUi_classify(80, 25, &hit) == -1);
    consumeStatus = ESP_NATIVE_GAMEPLAY_INPUT_OK;
    pending.logicalX = 123; pending.logicalY = 60;
    for (slotResult = 0; slotResult <= 2; ++slotResult) {
        slotCalls = navigationCalls = 0;
        assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
        assert(slotCalls == 1 && slotX == 123 && slotY == 60);
        assert(navigationCalls == 0 && cursor == ESP_NATIVE_SYS_EXIT);
        assert(intent.action == (slotResult == 2
               ? ESP_NATIVE_GAMEPLAY_ACTION_SELECT : ESP_NATIVE_GAMEPLAY_ACTION_NONE));
        assert(intent.zone == (slotResult == 2
               ? ESP_NATIVE_GAMEPLAY_ZONE_SELECT : ESP_NATIVE_GAMEPLAY_ZONE_NONE));
    }
    pending.action = ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK;
    slotCalls = 0;
    assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(intent.action == pending.action && slotCalls == 0);
    assert(EspNativeGameplayInput_consume(NULL) == ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(slotCalls == 0);
    pending.action = ESP_NATIVE_GAMEPLAY_ACTION_SELECT;
    consumeStatus = ESP_NATIVE_GAMEPLAY_INPUT_EMPTY;
    assert(EspNativeGameplayInput_consume(&intent) == ESP_NATIVE_GAMEPLAY_INPUT_EMPTY);
    assert(slotCalls == 0);
    artSelector=1;
    for(int y=0;y<120;++y)for(int x=0;x<160;++x){
        assert(EspNativeGameplayHubTouchUi_classify(x,y,&hit)==1);
        assert(hit.action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
    }
    artSelector=0;
    slotSelector = 0;
    hub.page = ESP_NATIVE_GAMEPLAY_HUB_PAGE_STATUS;
    assert(EspNativeGameplayHubTouchUi_classify(80, rowTop(2), &hit) == 0);
    hub.page = ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM;
    hub.active = 0;
    assert(EspNativeGameplayHubTouchUi_classify(80, rowTop(2), &hit) == 0);
#if ESP_INVENTORY_NATIVE
    hub.active=1;hub.page=ESP_NATIVE_GAMEPLAY_HUB_PAGE_SYSTEM;
    hdActive=1;slotSelector=artSelector=0;
    for(int y=0;y<120;++y)for(int x=0;x<160;++x){
        const uint8_t target=EspHubHd_hit(hub.page,x,y);
        baseCalls=0;
        const int result=EspNativeGameplayHubTouchUi_classify(x,y,&hit);
        if(target>=ESP_HUB_HD_SYS_FIRST&&target<ESP_HUB_HD_SYS_FIRST+3U){
            const EspInventoryRect q=EspHubHd_systemRect(target-ESP_HUB_HD_SYS_FIRST);
            assert(result==1&&!baseCalls&&hit.action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
            assert(hit.left==(q.l+1)/2&&hit.right==(q.r-1)/2);
            assert(hit.top==(q.t+1)/2&&hit.bottom==(q.b-1)/2);
        }else{
            assert(baseCalls==1);
            assert(result==(target==ESP_INVENTORY_MISS?-1:0));
        }
    }
    consumeStatus=ESP_NATIVE_GAMEPLAY_INPUT_OK;
    pending.action=ESP_NATIVE_GAMEPLAY_ACTION_SELECT;pending.zone=ESP_NATIVE_GAMEPLAY_ZONE_SELECT;
    pending.logicalX=80;
    for(unsigned from=0;from<3;++from)for(unsigned to=0;to<3;++to){
        const EspInventoryRect q=EspHubHd_systemRect(to);
        cursor=(uint8_t)from;pending.logicalY=(uint8_t)((q.t+q.b)/4);
        navigationCalls=0;
        assert(EspNativeGameplayInput_consume(&intent)==ESP_NATIVE_GAMEPLAY_INPUT_OK);
        assert(cursor==to&&navigationCalls==(from!=to)&&intent.action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT);
    }
    cursor=0;navigationFails=1;
    assert(EspNativeGameplayInput_consume(&intent)==ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(cursor==0&&intent.action==ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    navigationFails=0;
    // Even an erroneously retained HD display lease cannot steal the selector.
    slotSelector=artSelector=1;cursor=ESP_NATIVE_SYS_EXIT;
    for(int y=0;y<120;++y)for(int x=0;x<160;++x){
        baseCalls=0;
        assert(EspNativeGameplayHubTouchUi_classify(x,y,&hit)==1);
        assert(hit.action==ESP_NATIVE_GAMEPLAY_ACTION_SELECT&&!baseCalls);
    }
    slotResult=1;slotCalls=navigationCalls=0;
    assert(EspNativeGameplayInput_consume(&intent)==ESP_NATIVE_GAMEPLAY_INPUT_OK);
    assert(slotCalls==1&&!navigationCalls&&cursor==ESP_NATIVE_SYS_EXIT&&intent.action==ESP_NATIVE_GAMEPLAY_ACTION_NONE);
    puts("PASS HD SYS actual save touch wrapper: 19200 pixels, nine cursor routes, selector precedence and fail-closed navigation");
#endif
    puts("SYS touch: PASS (card/slot pixels, margins, nine routes, slot dispatch, fail-closed)");
    return 0;
}
