#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <esp_timer.h>

#include "esp_native_gameplay_controls.h"
#include "platform_video_c_bridge.h"
#include "platform_video_config.h"
#include "esp_res60_layout.h"

#define NEON_BLUE_HALO   0x0008U
#define NEON_BLUE_CORE   0x001fU
#define NEON_GREEN_HALO  0x0200U
#define NEON_GREEN_CORE  0x07e0U
#define NEON_YELLOW_HALO 0x4200U
#define NEON_YELLOW_CORE 0xffe0U
#define NEON_RED_HALO    0x4000U
#define NEON_RED_CORE    0xf800U

#define TOUCH_FEEDBACK_CORE_BIT   0x8000U
#define TOUCH_FEEDBACK_OFFSET_MASK 0x7fffU

typedef struct TouchFeedbackEdit_s {
    /* Both 160x120 and 192x144 fit below 32768 pixels. Use bit 15 to record
     * whether this edit used the current core or halo additive. The painted
     * RGB565 value is reconstructed exactly from saved+additive on restore. */
    uint16_t offsetAndTone;
    uint16_t saved;
} TouchFeedbackEdit;

_Static_assert(sizeof(TouchFeedbackEdit) == 4U,
               "touch feedback edit must remain compact");
_Static_assert((DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT) <=
                   TOUCH_FEEDBACK_CORE_BIT,
               "logical framebuffer must fit in 15-bit touch offset");
_Static_assert(ESP_RES60_WIDTH * ESP_RES60_HEIGHT <= TOUCH_FEEDBACK_CORE_BIT,
               "HD framebuffer must fit in 15-bit touch offset");

typedef struct TouchFeedback_s {
    TouchFeedbackEdit edits[ESP_NATIVE_GAMEPLAY_FEEDBACK_MAX_EDITS];
    uint32_t expiresMs;
    uint32_t baselineFNV;
    uint32_t overlayFNV;
    uint16_t count;
    uint16_t halo;
    uint16_t core;
    uint8_t action;
    uint8_t zone;
    uint8_t active;
    uint8_t width; /* active lease pitch in pixels, 160 or 192 */
} TouchFeedback;

typedef struct FeedbackPalette_s {
    uint16_t halo;
    uint16_t core;
} FeedbackPalette;

static TouchFeedback feedback;

static uint32_t fnv1a(const void* data, uint32_t bytes) {
    const uint8_t* p = (const uint8_t*)data;
    uint32_t hash = 2166136261U;
    uint32_t i;
    if (p == NULL && bytes != 0U) return 0U;
    for (i = 0U; i < bytes; ++i) {
        hash ^= p[i];
        hash *= 16777619U;
    }
    return hash;
}

static unsigned feedbackWidth(size_t bytes) {
    if (bytes == (size_t)DOOMRPG_LOGICAL_WIDTH * DOOMRPG_LOGICAL_HEIGHT * sizeof(uint16_t))
        return DOOMRPG_LOGICAL_WIDTH;
    if (bytes == ESP_RES60_FRAMEBUFFER_BYTES) return ESP_RES60_WIDTH;
    return 0U;
}

static unsigned feedbackHeight(unsigned width) {
    return width == ESP_RES60_WIDTH ? ESP_RES60_HEIGHT : DOOMRPG_LOGICAL_HEIGHT;
}

static uint32_t frameFNV(void) {
    const void* framebuffer = Esp32PlatformVideo_framebuffer();
    const size_t bytes = Esp32PlatformVideo_framebufferSizeBytes();
    if (framebuffer == NULL || !feedbackWidth(bytes)) return 0U;
    return fnv1a(framebuffer, (uint32_t)bytes);
}

static uint32_t nowMs(void) {
    return (uint32_t)(esp_timer_get_time() / 1000LL);
}

static FeedbackPalette feedbackPalette(const EspNativeGameplayTouchHit* hit) {
    FeedbackPalette palette;

    /* Top-HUD/default blue. World controls are grouped by semantics instead of
     * by physical row so the invisible 3x3 grid reads consistently on touch. */
    palette.halo = NEON_BLUE_HALO;
    palette.core = NEON_BLUE_CORE;
    if (hit == NULL) return palette;

    switch (hit->action) {
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:
        palette.halo = NEON_GREEN_HALO;
        palette.core = NEON_GREEN_CORE;
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_SELECT:
        palette.halo = NEON_RED_HALO;
        palette.core = NEON_RED_CORE;
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_PREV_WEAPON:
    case ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON:
    case ESP_NATIVE_GAMEPLAY_ACTION_WEAPON_MENU:
        palette.halo = NEON_YELLOW_HALO;
        palette.core = NEON_YELLOW_CORE;
        break;

    case ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN:
    case ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN:
    case ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP:
    default:
        break;
    }
    return palette;
}

static uint16_t glowAdd565(uint16_t destination, uint16_t additive) {
    unsigned int r = ((destination >> 11) & 31U) + ((additive >> 11) & 31U);
    unsigned int g = ((destination >> 5) & 63U) + ((additive >> 5) & 63U);
    unsigned int b = (destination & 31U) + (additive & 31U);
    if (r > 31U) r = 31U;
    if (g > 63U) g = 63U;
    if (b > 31U) b = 31U;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

static int editFeedbackPixel(uint16_t* framebuffer,
                             int x,
                             int y,
                             uint16_t additive) {
    TouchFeedbackEdit* edit;
    uint16_t* pixel;
    unsigned int offset;

    if (framebuffer == NULL ||
        x < 0 || x >= (int)feedback.width ||
        y < 0 || y >= (int)feedbackHeight(feedback.width) ||
        feedback.count >= ESP_NATIVE_GAMEPLAY_FEEDBACK_MAX_EDITS) {
        return 0;
    }

    offset = (unsigned int)y * feedback.width + (unsigned int)x;
    if (additive != feedback.halo && additive != feedback.core) return 0;

    edit = &feedback.edits[feedback.count++];
    pixel = framebuffer + offset;
    edit->offsetAndTone = (uint16_t)offset |
        (additive == feedback.core ? TOUCH_FEEDBACK_CORE_BIT : 0U);
    edit->saved = *pixel;
    *pixel = glowAdd565(*pixel, additive);
    return 1;
}

static int drawFeedbackLine(uint16_t* framebuffer,
                            int x0,
                            int y0,
                            int x1,
                            int y1,
                            uint16_t additive) {
    int dx = x1 >= x0 ? x1 - x0 : x0 - x1;
    int sx = x0 < x1 ? 1 : -1;
    int dyAbs = y1 >= y0 ? y1 - y0 : y0 - y1;
    int dy = -dyAbs;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    for (;;) {
        if (!editFeedbackPixel(framebuffer, x0, y0, additive)) return 0;
        if (x0 == x1 && y0 == y1) break;
        {
            const int e2 = err * 2;
            if (e2 >= dy) {
                err += dy;
                x0 += sx;
            }
            if (e2 <= dx) {
                err += dx;
                y0 += sy;
            }
        }
    }
    return 1;
}

static int drawFeedbackRect(uint16_t* framebuffer,
                            int left,
                            int top,
                            int right,
                            int bottom,
                            uint16_t additive) {
    int x;
    int y;
    if (left > right || top > bottom) return 0;
    for (x = left; x <= right; ++x) {
        if (!editFeedbackPixel(framebuffer, x, top, additive)) return 0;
    }
    if (bottom != top) {
        for (x = left; x <= right; ++x) {
            if (!editFeedbackPixel(framebuffer, x, bottom, additive)) return 0;
        }
    }
    for (y = top + 1; y < bottom; ++y) {
        if (!editFeedbackPixel(framebuffer, left, y, additive)) return 0;
        if (right != left &&
            !editFeedbackPixel(framebuffer, right, y, additive)) return 0;
    }
    return 1;
}

static int drawCardinalArrow(uint16_t* framebuffer,
                             int cx,
                             int cy,
                             int dx,
                             int dy,
                             uint16_t color) {
    if (dx < 0) {
        return drawFeedbackLine(framebuffer, cx + 5, cy, cx - 4, cy, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy, cx - 1, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy, cx - 1, cy + 4, color);
    }
    if (dx > 0) {
        return drawFeedbackLine(framebuffer, cx - 5, cy, cx + 4, cy, color) &&
               drawFeedbackLine(framebuffer, cx + 5, cy, cx + 1, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx + 5, cy, cx + 1, cy + 4, color);
    }
    if (dy < 0) {
        return drawFeedbackLine(framebuffer, cx, cy + 5, cx, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx, cy - 5, cx - 4, cy - 1, color) &&
               drawFeedbackLine(framebuffer, cx, cy - 5, cx + 4, cy - 1, color);
    }
    return drawFeedbackLine(framebuffer, cx, cy - 5, cx, cy + 4, color) &&
           drawFeedbackLine(framebuffer, cx, cy + 5, cx - 4, cy + 1, color) &&
           drawFeedbackLine(framebuffer, cx, cy + 5, cx + 4, cy + 1, color);
}

static int drawWeaponChevron(uint16_t* framebuffer,
                             int cx,
                             int cy,
                             int direction,
                             uint16_t color) {
    if (direction < 0) {
        return drawFeedbackLine(framebuffer, cx + 5, cy - 4, cx + 1, cy, color) &&
               drawFeedbackLine(framebuffer, cx + 1, cy, cx + 5, cy + 4, color) &&
               drawFeedbackLine(framebuffer, cx, cy - 4, cx - 4, cy, color) &&
               drawFeedbackLine(framebuffer, cx - 4, cy, cx, cy + 4, color);
    }
    return drawFeedbackLine(framebuffer, cx - 5, cy - 4, cx - 1, cy, color) &&
           drawFeedbackLine(framebuffer, cx - 1, cy, cx - 5, cy + 4, color) &&
           drawFeedbackLine(framebuffer, cx, cy - 4, cx + 4, cy, color) &&
           drawFeedbackLine(framebuffer, cx + 4, cy, cx, cy + 4, color);
}

static int drawActionGlyph(uint16_t* framebuffer,
                           const EspNativeGameplayTouchHit* hit,
                           uint16_t color) {
    const int cx = ((int)hit->left + (int)hit->right) >> 1;
    const int cy = ((int)hit->top + (int)hit->bottom) >> 1;

    switch (hit->action) {
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_LEFT:
        return drawCardinalArrow(framebuffer, cx, cy, -1, 0, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_FORWARD:
        return drawCardinalArrow(framebuffer, cx, cy, 0, -1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_RIGHT:
        return drawCardinalArrow(framebuffer, cx, cy, 1, 0, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_MOVE_BACK:
        return drawCardinalArrow(framebuffer, cx, cy, 0, 1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_LEFT:
        return drawFeedbackLine(framebuffer, cx + 5, cy + 4, cx + 5, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx + 5, cy - 2, cx - 4, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy - 2, cx - 1, cy - 5, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy - 2, cx - 1, cy + 1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_TURN_RIGHT:
        return drawFeedbackLine(framebuffer, cx - 5, cy + 4, cx - 5, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy - 2, cx + 4, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx + 5, cy - 2, cx + 1, cy - 5, color) &&
               drawFeedbackLine(framebuffer, cx + 5, cy - 2, cx + 1, cy + 1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_SELECT:
        return drawFeedbackLine(framebuffer, cx - 5, cy, cx - 2, cy, color) &&
               drawFeedbackLine(framebuffer, cx + 2, cy, cx + 5, cy, color) &&
               drawFeedbackLine(framebuffer, cx, cy - 5, cx, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx, cy + 2, cx, cy + 5, color) &&
               editFeedbackPixel(framebuffer, cx, cy, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_PREV_WEAPON:
        return drawWeaponChevron(framebuffer, cx, cy, -1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_NEXT_WEAPON:
        return drawWeaponChevron(framebuffer, cx, cy, 1, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_WEAPON_MENU:
        /* W-shaped armory glyph within the 60x20 lower-HUD hit rectangle.
         * Unlike NEXT_WEAPON's chevron, this means open the full grid.
         * Four bounded segments fit the existing 640-edit overlay journal. */
        return drawFeedbackLine(framebuffer, cx - 6, cy - 4,
                                cx - 3, cy + 4, color) &&
               drawFeedbackLine(framebuffer, cx - 3, cy + 4,
                                cx, cy - 1, color) &&
               drawFeedbackLine(framebuffer, cx, cy - 1,
                                cx + 3, cy + 4, color) &&
               drawFeedbackLine(framebuffer, cx + 3, cy + 4,
                                cx + 6, cy - 4, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_MENU_OPEN:
        return drawFeedbackLine(framebuffer, cx - 5, cy - 4, cx + 5, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy, cx + 5, cy, color) &&
               drawFeedbackLine(framebuffer, cx - 5, cy + 4, cx + 5, cy + 4, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_AUTOMAP:
        return drawFeedbackLine(framebuffer, cx - 6, cy + 4, cx - 6, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx - 6, cy - 4, cx - 2, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx - 2, cy - 2, cx + 2, cy - 4, color) &&
               drawFeedbackLine(framebuffer, cx + 2, cy - 4, cx + 6, cy - 2, color) &&
               drawFeedbackLine(framebuffer, cx + 6, cy - 2, cx + 6, cy + 4, color) &&
               drawFeedbackLine(framebuffer, cx - 2, cy - 2, cx - 2, cy + 4, color) &&
               drawFeedbackLine(framebuffer, cx + 2, cy - 4, cx + 2, cy + 2, color);
    case ESP_NATIVE_GAMEPLAY_ACTION_PASS_TURN:
        return drawFeedbackLine(framebuffer, cx - 6, cy, cx + 2, cy, color) &&
               drawFeedbackLine(framebuffer, cx + 3, cy, cx, cy - 3, color) &&
               drawFeedbackLine(framebuffer, cx + 3, cy, cx, cy + 3, color) &&
               drawFeedbackLine(framebuffer, cx + 6, cy - 5, cx + 6, cy + 5, color);
    default:
        return 0;
    }
}

static void fillStats(EspNativeGameplayControlsStats* outStats) {
    if (outStats == NULL) return;
    memset(outStats, 0, sizeof(*outStats));
    outStats->baselineFNV = feedback.baselineFNV;
    outStats->overlayFNV = feedback.overlayFNV;
    outStats->edits = feedback.count;
    outStats->action = feedback.action;
    outStats->zone = feedback.zone;
}

void EspNativeGameplayControls_reset(void) {
    memset(&feedback, 0, sizeof(feedback));
}

int EspNativeGameplayControls_begin(
    const EspNativeGameplayTouchHit* hit,
    EspNativeGameplayControlsStats* outStats) {
    uint16_t* framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    FeedbackPalette palette;
    EspNativeGameplayTouchHit mapped;
    const unsigned width = feedbackWidth(Esp32PlatformVideo_framebufferSizeBytes());
    const unsigned height = feedbackHeight(width);
    uint32_t baseline;
    int innerLeft;
    int innerTop;
    int innerRight;
    int innerBottom;

    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (hit == NULL || framebuffer == NULL || feedback.active || !width ||
        hit->left > hit->right || hit->top > hit->bottom ||
        hit->right >= DOOMRPG_LOGICAL_WIDTH || hit->bottom >= DOOMRPG_LOGICAL_HEIGHT) {
        return 0;
    }
    /* Touch remains canonical 160x120. Map half-open zone boundaries to
     * the actual framebuffer; neighboring zones never overlap. Keep the
     * original compact glyph and one-pixel double ring at either pitch. */
    mapped = *hit;
    mapped.left = (uint8_t)(hit->left * width / DOOMRPG_LOGICAL_WIDTH);
    mapped.right = (uint8_t)(((hit->right + 1U) * width / DOOMRPG_LOGICAL_WIDTH) - 1U);
    mapped.top = (uint8_t)(hit->top * height / DOOMRPG_LOGICAL_HEIGHT);
    mapped.bottom = (uint8_t)(((hit->bottom + 1U) * height / DOOMRPG_LOGICAL_HEIGHT) - 1U);
    hit = &mapped;

    baseline = frameFNV();
    if (baseline == 0U) return 0;

    memset(&feedback, 0, sizeof(feedback));
    feedback.width = (uint8_t)width;
    feedback.baselineFNV = baseline;
    feedback.action = hit->action;
    feedback.zone = hit->zone;
    feedback.active = 1U;

    palette = feedbackPalette(hit);
    feedback.halo = palette.halo;
    feedback.core = palette.core;
    innerLeft = (int)hit->left + 1;
    innerTop = (int)hit->top + 1;
    innerRight = (int)hit->right - 1;
    innerBottom = (int)hit->bottom - 1;

    if (!drawFeedbackRect(framebuffer,
                          hit->left, hit->top, hit->right, hit->bottom,
                          palette.halo) ||
        !drawFeedbackRect(framebuffer,
                          innerLeft, innerTop, innerRight, innerBottom,
                          palette.core) ||
        !drawActionGlyph(framebuffer, hit, palette.core)) {
        (void)EspNativeGameplayControls_restore(0, NULL);
        return 0;
    }

    feedback.overlayFNV = frameFNV();
    if (feedback.overlayFNV == 0U || feedback.overlayFNV == baseline) {
        (void)EspNativeGameplayControls_restore(0, NULL);
        return 0;
    }
    feedback.expiresMs = nowMs() + ESP_NATIVE_GAMEPLAY_FEEDBACK_MS;
    fillStats(outStats);
    return 1;
}

int EspNativeGameplayControls_isActive(void) {
    return feedback.active != 0U;
}

int EspNativeGameplayControls_isExpired(void) {
    return feedback.active != 0U &&
           (int32_t)(nowMs() - feedback.expiresMs) >= 0;
}

int EspNativeGameplayControls_restore(
    int present,
    EspNativeGameplayControlsStats* outStats) {
    uint16_t* framebuffer = (uint16_t*)Esp32PlatformVideo_framebuffer();
    uint16_t index;
    uint16_t conflicts = 0U;
    uint32_t restoredFNV;
    int ok = 1;

    if (outStats != NULL) memset(outStats, 0, sizeof(*outStats));
    if (!feedback.active) return 1;
    if (framebuffer == NULL ||
        feedbackWidth(Esp32PlatformVideo_framebufferSizeBytes()) != feedback.width) return 0;

    fillStats(outStats);
    index = feedback.count;
    while (index > 0U) {
        const TouchFeedbackEdit* edit = &feedback.edits[--index];
        const uint16_t offset =
            edit->offsetAndTone & TOUCH_FEEDBACK_OFFSET_MASK;
        const uint16_t additive =
            (edit->offsetAndTone & TOUCH_FEEDBACK_CORE_BIT) != 0U
                ? feedback.core : feedback.halo;
        const uint16_t painted = glowAdd565(edit->saved, additive);
        /* Restore only pixels still carrying the value written by this
         * overlay. A later status message, view flash or modal painter owns
         * any changed value and must win instead of being rolled back. Reverse
         * traversal also preserves the exact stack for duplicate line pixels. */
        if (framebuffer[offset] == painted) {
            framebuffer[offset] = edit->saved;
        }
        else {
            ++conflicts;
        }
    }

    restoredFNV = frameFNV();
    if (restoredFNV == 0U) ok = 0;
    if (outStats != NULL) {
        outStats->restoredFNV = restoredFNV;
        outStats->conflicts = conflicts;
    }
    if (ok && present && !Esp32PlatformVideo_present()) ok = 0;
    memset(&feedback, 0, sizeof(feedback));
    return ok;
}
