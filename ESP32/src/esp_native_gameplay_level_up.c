#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "esp_native_gameplay_hub_theme.h"
#include "esp_main_menu_skin.h"
#include "esp_native_gameplay_hub_touch_ui.h"
#include "esp_native_gameplay_level_up.h"
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
#include "esp_level_up_ui.h"
#endif
#include "platform_touch_events.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"

#if DOOMRPG_LOGICAL_WIDTH != 160 || DOOMRPG_LOGICAL_HEIGHT != 120
#error "Level-up presentation is defined for the 160x120 logical framebuffer"
#endif

#define COLOR_BLACK      ESP_HUB_COLOR_BLACK
#define COLOR_BG         ESP_HUB_COLOR_BG
#define COLOR_PANEL      ESP_HUB_COLOR_PANEL
#define COLOR_PANEL_ALT  ESP_HUB_COLOR_PANEL_ALT
#define COLOR_STEEL_DARK ESP_HUB_COLOR_STEEL_DARK
#define COLOR_STEEL      ESP_HUB_COLOR_STEEL
#define COLOR_IVORY      ESP_HUB_COLOR_IVORY
#define COLOR_AMBER_DIM  ESP_HUB_COLOR_AMBER_DIM
#define COLOR_AMBER      ESP_HUB_COLOR_AMBER
#define COLOR_GREEN      ESP_HUB_COLOR_GREEN

static EspNativeGameplayLevelUpView levelUp;
/* Physical LCD lease; no pixel cache. Cleared on owner reset/close. */
static uint8_t physicalRetained;

/* Full-frame presentation owner: do not let gameplay feedback compositing
 * repaint over this modal. */
int Esp32PlatformVideo_presentBase(void);

static int framebufferReady(void) {
    return Esp32PlatformVideo_framebuffer() != NULL &&
           Esp32PlatformVideo_framebufferSizeBytes() ==
               (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT *
                   sizeof(uint16_t);
}

static uint16_t* framebuffer(void) {
    return (uint16_t*)Esp32PlatformVideo_framebuffer();
}

static void pixel(int x, int y, uint16_t color) {
    uint16_t* fb = framebuffer();
    if (fb == NULL || x < 0 || x >= DOOMRPG_LOGICAL_WIDTH ||
        y < 0 || y >= DOOMRPG_LOGICAL_HEIGHT) return;
    fb[(uint32_t)y * DOOMRPG_LOGICAL_WIDTH + (uint32_t)x] = color;
}

static void fillRect(int left, int top, int right, int bottom, uint16_t color) {
    int x;
    int y;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= DOOMRPG_LOGICAL_WIDTH) right = DOOMRPG_LOGICAL_WIDTH - 1;
    if (bottom >= DOOMRPG_LOGICAL_HEIGHT) bottom = DOOMRPG_LOGICAL_HEIGHT - 1;
    if (right < left || bottom < top) return;
    for (y = top; y <= bottom; ++y) {
        for (x = left; x <= right; ++x) pixel(x, y, color);
    }
}

static void rect(int left, int top, int right, int bottom, uint16_t color) {
    int x;
    int y;
    for (x = left; x <= right; ++x) {
        pixel(x, top, color);
        pixel(x, bottom, color);
    }
    for (y = top + 1; y < bottom; ++y) {
        pixel(left, y, color);
        pixel(right, y, color);
    }
}

static uint32_t frameFNV(void) {
    const uint8_t* data = (const uint8_t*)Esp32PlatformVideo_framebuffer();
    const size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    uint32_t hash = 2166136261U;
    size_t i;
    if (data == NULL) return 0U;
    for (i = 0U; i < bytes; ++i) {
        hash ^= data[i];
        hash *= 16777619U;
    }
    return hash;
}

static void drawGainCard(int left,
                         int top,
                         const char* label,
                         uint8_t current,
                         uint8_t gain) {
    char currentText[4];
    char gainText[5];
    const int right = left + 67;
    const int bottom = top + 16;
    const int center = (left + right) / 2;
    const uint16_t accent = gain != 0U ? COLOR_GREEN : COLOR_STEEL_DARK;

    fillRect(left, top, right, bottom, COLOR_PANEL);
    rect(left, top, right, bottom, COLOR_STEEL_DARK);
    fillRect(left + 1, top + 1, left + 2, bottom - 1, accent);

    EspNativeGameplayHubTouchUi_drawCrispText(
        framebuffer(), label, center, top + 1, COLOR_STEEL);

    snprintf(currentText, sizeof(currentText), "%u", (unsigned int)current);
    snprintf(gainText, sizeof(gainText), "+%u", (unsigned int)gain);
    EspNativeGameplayHubTouchUi_drawMiniText(
        framebuffer(), currentText, center - 10, top + 10, COLOR_IVORY);
    EspNativeGameplayHubTouchUi_drawMiniText(
        framebuffer(), gainText, center + 11, top + 10,
        gain != 0U ? COLOR_GREEN : COLOR_STEEL);
}

static int paint(void) {
    char levelText[24];

    if (!framebufferReady()) return 0;

    fillRect(0, 0, DOOMRPG_LOGICAL_WIDTH - 1,
             DOOMRPG_LOGICAL_HEIGHT - 1, COLOR_BLACK);
    fillRect(3, 3, 156, 116, COLOR_BG);
    rect(3, 3, 156, 116, COLOR_STEEL_DARK);

    /* The death-menu title is a stencil on the bulkhead, NOT a button:
     * no raised plate / border / inner seam behind either title line.
     * Keep the six gain cards, touch dismiss and semantic gains untouched. */
    if (!EspMainMenuSkin_paintModalTitleStencil(
            framebuffer(), DOOMRPG_LOGICAL_WIDTH,
            DOOMRPG_LOGICAL_WIDTH, DOOMRPG_LOGICAL_HEIGHT)) return 0;

    EspNativeGameplayHubTouchUi_drawCrispText(
        framebuffer(), "LEVEL UP", 80, 11, EspMainMenuSkin_uiAccent());
    snprintf(levelText, sizeof(levelText), "LEVEL %u -> %u",
             (unsigned int)levelUp.levelBefore,
             (unsigned int)levelUp.levelAfter);
    EspNativeGameplayHubTouchUi_drawCrispText(
        framebuffer(), levelText, 80, 20, COLOR_IVORY);

    drawGainCard(10, 34, "MAX HP",
                 levelUp.maxHealthCurrent, levelUp.maxHealthGain);
    drawGainCard(82, 34, "MAX ARM",
                 levelUp.maxArmorCurrent, levelUp.maxArmorGain);
    drawGainCard(10, 52, "DEFENSE",
                 levelUp.defenseCurrent, levelUp.defenseGain);
    drawGainCard(82, 52, "STRENGTH",
                 levelUp.strengthCurrent, levelUp.strengthGain);
    drawGainCard(10, 70, "AGILITY",
                 levelUp.agilityCurrent, levelUp.agilityGain);
    drawGainCard(82, 70, "ACCURACY",
                 levelUp.accuracyCurrent, levelUp.accuracyGain);

    fillRect(20, 91, 139, 102, COLOR_PANEL_ALT);
    EspNativeGameplayHubTouchUi_drawCrispText(
        framebuffer(), "HEALTH RESTORED", 80, 94, COLOR_GREEN);
    EspNativeGameplayHubTouchUi_drawCrispText(
        framebuffer(), "TAP TO CONTINUE", 80, 108, COLOR_IVORY);

    /* Preserve the logical modal and its FNV as the canonical fallback. */
#if defined(ARDUINO) && defined(DOOMRPG_ESP32)
    /* Hidden world requests still rebuild the logical modal above. The LCD
     * already contains this immutable presentation: never stream it again. */
    if (physicalRetained != 0U) return 1;
    if (EspLevelUpUi_present(&levelUp)) {
        physicalRetained = 1U;
        return 1;
    }
#endif
    return Esp32PlatformVideo_presentBase();
}

void EspNativeGameplayLevelUp_reset(void) {
    physicalRetained = 0U;
    memset(&levelUp, 0, sizeof(levelUp));
}

int EspNativeGameplayLevelUp_isActive(void) {
    return levelUp.active != 0U;
}

const EspNativeGameplayLevelUpView* EspNativeGameplayLevelUp_view(void) {
    return levelUp.active != 0U ? &levelUp : NULL;
}

int EspNativeGameplayLevelUp_begin(
    const EspNativeGameplayPlayerXpResult* xp,
    uint32_t sequence) {
    if (xp == NULL || xp->levelUps == 0U || xp->levelAfter <= xp->levelBefore ||
        levelUp.active != 0U || !framebufferReady()) {
        return 0;
    }

    memset(&levelUp, 0, sizeof(levelUp));
    physicalRetained = 0U;
    levelUp.sequence = sequence;
    levelUp.levelBefore = xp->levelBefore;
    levelUp.levelAfter = xp->levelAfter;
    levelUp.levelUps = xp->levelUps;
    levelUp.maxHealthGain = xp->lastMaxHealthGain;
    levelUp.maxArmorGain = xp->lastMaxArmorGain;
    levelUp.defenseGain = xp->lastDefenseGain;
    levelUp.strengthGain = xp->lastStrengthGain;
    levelUp.agilityGain = xp->lastAgilityGain;
    levelUp.accuracyGain = xp->lastAccuracyGain;
    levelUp.maxHealthCurrent = EspNativeGameplayPlayerState_maxHealth();
    levelUp.maxArmorCurrent = EspNativeGameplayPlayerState_maxArmor();
    levelUp.defenseCurrent = EspNativeGameplayPlayerState_defense();
    levelUp.strengthCurrent = EspNativeGameplayPlayerState_strength();
    levelUp.agilityCurrent = EspNativeGameplayPlayerState_agility();
    levelUp.accuracyCurrent = EspNativeGameplayPlayerState_accuracy();
    levelUp.active = 1U;

    /* Do not let the attack SELECT press (or a noisy release tail) become the
     * dismissal press for the screen that it just opened. */
    PlatformInput_requireFreshTapAfterRelease();

    if (!paint()) {
        memset(&levelUp, 0, sizeof(levelUp));
        return 0;
    }
    levelUp.frameFNV1a = frameFNV();

    printf("[LEVELUP] PRESENT seq=%u level=%u->%u levelUps=%u gains=hp+%u/armor+%u/def+%u/str+%u/agi+%u/acc+%u health=restored frame=%08x input=fresh-release+continue-only stats=current+gain-mini owner=dedicated-fullscreen timer=none theme=%u\n",
           (unsigned int)levelUp.sequence,
           (unsigned int)levelUp.levelBefore,
           (unsigned int)levelUp.levelAfter,
           (unsigned int)levelUp.levelUps,
           (unsigned int)levelUp.maxHealthGain,
           (unsigned int)levelUp.maxArmorGain,
           (unsigned int)levelUp.defenseGain,
           (unsigned int)levelUp.strengthGain,
           (unsigned int)levelUp.agilityGain,
           (unsigned int)levelUp.accuracyGain,
           (unsigned int)levelUp.frameFNV1a,
           (unsigned int)EspMainMenuSkin_getTheme());
    return 1;
}

int EspNativeGameplayLevelUp_requestDismiss(int16_t logicalX,
                                            int16_t logicalY) {
    if (levelUp.active == 0U || levelUp.dismissPending != 0U) return 0;
    if (!EspNativeGameplayLevelUp_continueHit(logicalX, logicalY)) {
        printf("[LEVELUP-UI] TOUCH rejected=outside-continue logical=%d,%d\n",
               (int)logicalX, (int)logicalY);
        return 0;
    }
    printf("[LEVELUP-UI] TOUCH accepted=continue logical=%d,%d\n",
           (int)logicalX, (int)logicalY);

    /* Fresh-release barrier remains mandatory. Only the visible CONTINUE
     * button accepts a new deliberate tap; all others remain modal-owned. */
    levelUp.dismissPending = 1U;
    return 1;
}

int EspNativeGameplayLevelUp_isDismissPending(void) {
    return levelUp.active != 0U && levelUp.dismissPending != 0U;
}

int EspNativeGameplayLevelUp_armDismissPresent(void) {
    if (levelUp.active == 0U || levelUp.dismissPending == 0U ||
        levelUp.dismissPresentArmed != 0U) {
        return 0;
    }
    levelUp.dismissPresentArmed = 1U;
    return 1;
}

int EspNativeGameplayLevelUp_filterGameplayPresent(void) {
    if (levelUp.active == 0U) return 0;
    if (levelUp.dismissPresentArmed != 0U) {
        levelUp.dismissPresentArmed = 0U;
        return 0;
    }
    return 1;
}

int EspNativeGameplayLevelUp_repaintOwned(void) {
    if (levelUp.active == 0U || levelUp.dismissPresentArmed != 0U) return 0;
    if (!paint()) return 0;
    levelUp.frameFNV1a = frameFNV();
    if (physicalRetained != 0U)
        printf("[LEVELUP-UI] RETAIN seq=%u lcdWrites=0 assetSdReads=0 logicalModal=restored\n",
               (unsigned int)levelUp.sequence);
    return 1;
}

int EspNativeGameplayLevelUp_finishDismiss(void) {
    EspNativeGameplayLevelUpView before;
    if (levelUp.active == 0U || levelUp.dismissPending == 0U) return 0;
    before = levelUp;
    EspNativeGameplayLevelUp_reset();
    printf("[LEVELUP] CLOSE seq=%u level=%u->%u input=tap worldRedraw=complete turnAdvance=no owner=released\n",
           (unsigned int)before.sequence,
           (unsigned int)before.levelBefore,
           (unsigned int)before.levelAfter);
    return 1;
}
