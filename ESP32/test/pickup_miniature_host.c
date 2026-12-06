/* Bounded PAK pickup icon: exercise the REAL compositor/FIFO/timing code
 * with deterministic fake asset decoder, shared 160x120 pixels and clock.
 * No hardware performance or palette equivalence is implied. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../src/esp_native_gameplay_pickup_miniature.c"

static uint16_t buffer[160U * 120U + 2U];
static unsigned decodeCount;
static unsigned busyPak;
static unsigned absentLogical = 255U;
static EspNativeGameplayInputState testInput;
const EspNativeGameplayInputState* EspNativeGameplayInput_peek(void) {
    return &testInput;
}

void* Esp32PlatformVideo_framebuffer(void) { return buffer + 1U; }
size_t Esp32PlatformVideo_framebufferSizeBytes(void) {
    return 160U * 120U * sizeof(uint16_t);
}
int EspAssetPack_isOpen(void) { return busyPak; }

int EspNativeSpriteRenderer_decodePickupMini(
    uint16_t logical,
    uint16_t colors[ESP_PICKUP_MINI_PIXELS],
    uint8_t opaque[ESP_PICKUP_MINI_MASK_BYTES]) {
    unsigned i;
    ++decodeCount;
    if (logical == absentLogical) return 0;
    for (i = 0; i < ESP_PICKUP_MINI_PIXELS; ++i)
        colors[i] = (uint16_t)(0x4000U | logical);
    memset(opaque, 0xff, ESP_PICKUP_MINI_MASK_BYTES);
    return 1;
}

static void fill(uint16_t value) {
    unsigned i;
    for (i = 1U; i <= 160U * 120U; ++i) buffer[i] = value;
    buffer[0] = 0xabcdU;
    buffer[160U * 120U + 1U] = 0xdcbaU;
}
static uint16_t pixel(unsigned x, unsigned y) {
    return buffer[1U + y * 160U + x];
}
static void unchangedHudAndGuard(uint16_t expected) {
    unsigned x, y;
    assert(buffer[0] == 0xabcdU);
    assert(buffer[160U * 120U + 1U] == 0xdcbaU);
    /* Every pixel OUTSIDE the icon canvas must stay untouched:
     * top HUD, bottom HUD, left damage cue inset and nearby 3D world. */
    for (y = 0; y < 120U; ++y)
        for (x = 0; x < 160U; ++x)
            if (x < MINI_X || x >= MINI_X + ESP_PICKUP_MINI_SIZE ||
                y < MINI_Y || y >= MINI_Y + ESP_PICKUP_MINI_SIZE)
                assert(pixel(x, y) == expected);
}
static void entireBackground(uint16_t expected) {
    unsigned x, y;
    unchangedHudAndGuard(expected);
    for (y = MINI_Y; y < MINI_Y + ESP_PICKUP_MINI_SIZE; ++y)
        for (x = MINI_X; x < MINI_X + ESP_PICKUP_MINI_SIZE; ++x)
            assert(pixel(x, y) == expected);
}

int main(void) {
    unsigned before;
    uint16_t selected = 0xeeeeU;
    uint32_t drawW = 0U, drawH = 0U;
    /* The old 20px icon ended at y=95. The 24px version expands upward,
     * retaining the exact old bottom alignment and avoiding both HUD bands.
     * The cosmetic state stays bounded without an extra framebuffer. */
    _Static_assert(ESP_PICKUP_MINI_SIZE == 24U, "24px icon requested");
    _Static_assert(ESP_PICKUP_MINI_PIXELS == 576U, "24px RGB565 count");
    _Static_assert(ESP_PICKUP_MINI_MASK_BYTES == 72U, "24px opacity mask");
    _Static_assert(MINI_X == 13U && MINI_Y == 72U, "same bottom anchor");
    _Static_assert(sizeof(state.colors) == 1152U, "bounded 24px colors");
    _Static_assert(sizeof(state.background) == 1152U, "bounded underlay");
    /* Real PAK bitshapes can be much smaller than the icon canvas.
     * The actual pixels must grow, not just transparent padding. */
    assert(EspPickupMini_fitDimensions(12U, 12U, &drawW, &drawH));
    assert(drawW == 24U && drawH == 24U); /* Small original UPSCALES. */
    assert(EspPickupMini_fitDimensions(20U, 8U, &drawW, &drawH));
    assert(drawW == 24U && drawH == 10U); /* Aspect ratio retained. */
    assert(EspPickupMini_fitDimensions(64U, 32U, &drawW, &drawH));
    assert(drawW == 24U && drawH == 12U); /* Large original DOWNSCALES. */
    assert(EspPickupMini_fitDimensions(12U, 20U, &drawW, &drawH));
    assert(drawW == 14U && drawH == 24U); /* Tall original. */
    assert(EspPickupMini_fitDimensions(1U, 64U, &drawW, &drawH));
    assert(drawW == 1U && drawH == 24U); /* Extremely narrow. */
    assert(!EspPickupMini_fitDimensions(0U, 8U, &drawW, &drawH));
    assert(!EspPickupMini_fitDimensions(12U, 65U, &drawW, &drawH));
    assert(!EspPickupMini_fitDimensions(12U, 12U, NULL, &drawH));
    /* The immutable sprite of a smashed crate is still the CRATE.
     * The effective entity-def tile is the loot visual, just as in the
     * production crate-state/renderer overlay. Verify all three sources. */
    assert(EspPickupMini_resolveVisualLogical(140U, 79U, 1, &selected));
    assert(selected == 79U); /* Transformed crate -> actual loot, not 140. */
    assert(EspPickupMini_resolveVisualLogical(140U, 79U, 0, &selected));
    assert(selected == 140U); /* Regular immutable world sprite. */
    assert(EspPickupMini_resolveVisualLogical(83U, 83U, 0, &selected));
    assert(selected == 83U); /* Dynamic monster drop. */
    assert(EspPickupMini_resolveVisualLogical(82U, 82U, 0, &selected));
    assert(selected == 81U); /* Original CROSS atlas resource. */
    assert(EspPickupMini_resolveVisualLogical(140U, 82U, 1, &selected));
    assert(selected == 81U); /* Crate loot with CROSS format. */
    assert(!EspPickupMini_resolveVisualLogical(140U, 256U, 1, &selected));
    assert(selected == 81U); /* Invalid art never queues or overwrites. */
    assert(!EspPickupMini_resolveVisualLogical(400U, 77U, 0, &selected));
    assert(!EspPickupMini_resolveVisualLogical(140U, 79U, 1, NULL));
    /* The actual sprite decoder calls this helper once per opaque texel.
     * Saturation, black shadow lines and source color hue are invariant.
     * The animation/underlay fixture below remains pixel-exact. */
    assert(EspPickupMini_brighten565(0x0000U) == 0x0000U);
    assert(EspPickupMini_brighten565(0xffffU) == 0xffffU);
    assert(EspPickupMini_brighten565(0xf800U) == 0xf800U);
    assert(EspPickupMini_brighten565(0x07e0U) == 0x07e0U);
    assert(EspPickupMini_brighten565(0x001fU) == 0x001fU);
    assert(EspPickupMini_brighten565(0x2104U) == 0x3186U);
    assert(EspPickupMini_brighten565(0x4208U) == 0x630cU);
    for (unsigned n = 0U; n < 32U; ++n) {
        uint16_t c = (uint16_t)(n << 11);
        assert(EspPickupMini_brighten565(c) >= c);
        assert((EspPickupMini_brighten565(c) & 0x07ffU) == 0U);
    }
    fill(0x1234U);
    EspPickupMini_reset();
    assert(!EspPickupMini_due(100U));
    EspPickupMini_enqueue(80U);
    /* Test the isolated 500ms stable icon first, then a separate backlog. */
    assert(state.count == 1U && !state.active);
    busyPak = 1U;
    EspPickupMini_beforePresent(100U);
    assert(state.count == 1U && !state.active && !decodeCount);
    busyPak = 0U;
    assert(EspPickupMini_due(100U));
    EspPickupMini_beforePresent(100U);
    assert(state.active && state.count == 0U && state.first);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 80U));
    assert(pixel(MINI_X + ESP_PICKUP_MINI_SIZE - 1U,
                 MINI_Y + ESP_PICKUP_MINI_SIZE - 1U) ==
           (uint16_t)(0x4000U | 80U));
    unchangedHudAndGuard(0x1234U);
    EspPickupMini_afterPresent(100U);
    assert(!state.first && state.shownMs == 100U);
    assert(!EspPickupMini_due(104U));
    assert(decodeCount == 1U);

    /* Original visual cadence: 105ms ON / 60ms OFF, three pulses.
     * Cosmetic-only presents are still skipped when a gameplay input
     * is pending; this fixture drives the exact transitions directly. */
    assert(!EspPickupMini_due(204U));
    assert(EspPickupMini_due(205U));
    EspPickupMini_beforePresent(205U);
    EspPickupMini_afterPresent(205U);
    assert(!state.lit && decodeCount == 1U);
    entireBackground(0x1234U);
    assert(!EspPickupMini_due(264U));
    assert(EspPickupMini_due(265U));
    EspPickupMini_beforePresent(265U);
    EspPickupMini_afterPresent(265U);
    assert(state.lit);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 80U));

    /* A new camera frame must discard the old background, then restore
     * the NEW underlay, never a stale world pixel. */
    fill(0x5678U);
    EspPickupMini_markFreshFrame();
    EspPickupMini_beforePresent(275U);
    EspPickupMini_afterPresent(275U);
    assert(state.lit && pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 80U));
    assert(decodeCount == 1U);
    assert(EspPickupMini_due(370U));
    EspPickupMini_beforePresent(370U);
    EspPickupMini_afterPresent(370U);
    assert(!state.lit);
    entireBackground(0x5678U);
    assert(!EspPickupMini_due(429U));
    assert(EspPickupMini_due(430U));
    EspPickupMini_beforePresent(430U);
    EspPickupMini_afterPresent(430U);
    assert(state.lit);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 80U));
    assert(EspPickupMini_due(535U));
    EspPickupMini_beforePresent(535U);
    EspPickupMini_afterPresent(535U);
    assert(!state.lit);
    entireBackground(0x5678U);

    /* Elapsed 500ms: isolated icon expires after all three pulses.
     * Pending gameplay input prevents an optional, standalone LCD flush. */
    testInput.pending = 1U;
    assert(!EspPickupMini_due(600U));
    testInput.pending = 0U;
    assert(EspPickupMini_due(600U));
    /* A gameplay-owned normal world frame retires the expired icon. */
    fill(0x5678U);
    EspPickupMini_markFreshFrame();
    EspPickupMini_beforePresent(600U);
    EspPickupMini_afterPresent(600U);
    assert(!state.active && state.count == 0U);
    assert(decodeCount == 1U);
    entireBackground(0x5678U);
    assert(!EspPickupMini_due(600U));
    unchangedHudAndGuard(0x5678U);

    /* A second pickup does not wait for an old icon to finish all 500ms.
     * The first has at least 160ms of visibility, then next FIFO item starts
     * on the same presentation (zero extra gameplay turn or framebuffer). */
    EspPickupMini_enqueue(120U);
    EspPickupMini_beforePresent(2000U);
    EspPickupMini_afterPresent(2000U);
    assert(state.active && state.count == 0U);
    EspPickupMini_enqueue(121U);
    /* Preemption of a backlogged miniature stays bounded; its first
     * 105ms ON pulse and 55ms OFF lease remain observable. */
    assert(!EspPickupMini_due(2104U));
    assert(EspPickupMini_due(2105U));
    EspPickupMini_beforePresent(2105U);
    EspPickupMini_afterPresent(2105U);
    assert(!state.lit);
    entireBackground(0x5678U);
    assert(!EspPickupMini_due(2159U));
    assert(EspPickupMini_due(2160U));
    fill(0x5678U);
    EspPickupMini_markFreshFrame();
    EspPickupMini_beforePresent(2160U);
    EspPickupMini_afterPresent(2160U);
    assert(state.active && state.count == 0U);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 121U));
    unchangedHudAndGuard(0x5678U);
    assert(!EspPickupMini_due(2161U));
    /* A large jump must advance one edge, never expire a visible icon. */
    EspPickupMini_beforePresent(2660U);
    assert(state.active && state.phase == 1U && !state.lit && state.awaiting);
    EspPickupMini_afterPresent(2660U);
    for (unsigned p = 2U; p <= 5U; ++p) {
        uint32_t now = 2660U + (p - 1U) * 500U;
        EspPickupMini_beforePresent(now);
        assert(state.phase == p && state.active && state.awaiting);
        EspPickupMini_afterPresent(now);
    }
    EspPickupMini_beforePresent(5160U);
    assert(!state.active);
    entireBackground(0x5678U);

    /* Absent source does not poison queue, and waits for PAK unlock. */
    EspPickupMini_enqueue(255U);
    EspPickupMini_enqueue(83U);
    before = decodeCount;
    busyPak = 1U;
    EspPickupMini_beforePresent(1200U);
    assert(state.count == 2U && decodeCount == before);
    busyPak = 0U;
    EspPickupMini_beforePresent(1200U);
    EspPickupMini_afterPresent(1200U);
    assert(state.active && !state.count && decodeCount == before + 2U);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 83U));

    EspPickupMini_reset();
    fill(0x2222U);
    for (unsigned n = 0; n < ESP_PICKUP_MINI_FIFO_CAP + 1U; ++n)
        EspPickupMini_enqueue((uint16_t)(100U + n));
    assert(state.count == ESP_PICKUP_MINI_FIFO_CAP && !state.active);
    assert(state.pending[state.head] == 101U); /* Drop only oldest waiting. */
    EspPickupMini_beforePresent(1400U);
    assert(state.active && state.count == ESP_PICKUP_MINI_FIFO_CAP - 1U);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 101U));
    unchangedHudAndGuard(0x2222U);

    /* Delayed/failed transport, duplicate acknowledgements and a fresh
     * world composition before the first actual present. */
    EspPickupMini_reset();
    fill(0x3333U);
    EspPickupMini_enqueue(80U);
    EspPickupMini_beforePresent(10U);
    assert(state.phase == 0U && state.awaiting && state.lit);
    EspPickupMini_beforePresent(900U);
    assert(state.phase == 0U && state.awaiting && state.lit);
    fill(0x4444U);
    EspPickupMini_markFreshFrame();
    EspPickupMini_afterPresent(950U); /* no valid composition */
    assert(state.awaiting);
    EspPickupMini_beforePresent(1000U);
    EspPickupMini_afterPresent(1100U);
    EspPickupMini_afterPresent(1190U); /* duplicate must not restart clock */
    assert(state.phaseAtMs == 1100U && !state.awaiting);
    assert(!EspPickupMini_due(1204U));
    assert(EspPickupMini_due(1205U));
    EspPickupMini_beforePresent(1900U);
    assert(state.phase == 1U && state.awaiting && !state.lit);
    entireBackground(0x4444U);
    EspPickupMini_beforePresent(3000U);
    assert(state.phase == 1U && state.awaiting);
    EspPickupMini_afterPresent(3100U);
    assert(!EspPickupMini_due(3159U) && EspPickupMini_due(3160U));
    /* Modal hides the screen: resume OFF, never skip its visible dwell. */
    EspPickupMini_suspend();
    fill(0x5555U);
    EspPickupMini_beforePresent(9000U);
    assert(state.phase == 1U && state.awaiting && !state.lit);
    EspPickupMini_afterPresent(9050U);
    assert(!EspPickupMini_due(9109U) && EspPickupMini_due(9110U));
    EspPickupMini_beforePresent(9110U);
    EspPickupMini_afterPresent(9120U);
    assert(state.phase == 2U && state.lit);
    /* 32-bit wrap and pending input priority. */
    EspPickupMini_reset();
    fill(0x6666U);
    EspPickupMini_enqueue(83U);
    EspPickupMini_beforePresent(UINT32_MAX-50U);
    EspPickupMini_afterPresent(UINT32_MAX-50U);
    assert(!EspPickupMini_due(53U) && EspPickupMini_due(54U));
    testInput.pending = 1U;
    assert(!EspPickupMini_due(500U));
    testInput.pending = 0U;
    EspPickupMini_beforePresent(500U);
    EspPickupMini_afterPresent(530U);
    assert(state.phase == 1U && !state.lit);
    entireBackground(0x6666U);
    EspPickupMini_reset();
    assert(!state.active && !state.count && !state.prepared);

    puts("pickup_miniature_host: PASS 24px actual up/downscale, aspect-safe, bottom-anchored, full HUD/world guards, exact underlay restore, crate-loot, CROSS, RGB565, FIFO, original 3x105ms blink/500ms, 160ms backlog, priority input, PAK lease, cosmetic-only");
    return 0;
}
