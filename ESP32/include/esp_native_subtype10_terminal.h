#ifndef ESP_NATIVE_SUBTYPE10_TERMINAL_H
#define ESP_NATIVE_SUBTYPE10_TERMINAL_H
#include <stdint.h>

/* Original Entity_aiMoveToGoal subtype10: one terminal goal, no follow-up
 * attack, path or RNG. phase is explicit: the original used the low byte of
 * a desktop entity pointer; native visual policy uses the BSP index byte.
 * Do not turn either address or visual timing into gameplay RNG. */
typedef struct EspNativeSubtype10TerminalState_s {
    uint32_t dueMs;
    uint8_t pose;
    uint8_t frameTime;
    uint8_t phase;
} EspNativeSubtype10TerminalState;

static inline uint32_t EspNativeSubtype10Terminal_delay(uint8_t phase) {
    return 4000U + 8U * (uint32_t)phase;
}
static inline int EspNativeSubtype10Terminal_arrive(
    EspNativeSubtype10TerminalState* state, uint8_t previousPose,
    uint8_t phase, uint32_t nowMs) {
    if (!state || previousPose > 15U) return 0;
    state->pose = previousPose == 0U ? 3U : 0U;
    state->frameTime = 1U;
    state->phase = phase;
    state->dueMs = nowMs + EspNativeSubtype10Terminal_delay(phase);
    return 1;
}
/* Render_renderSpriteObject uses strict deadline < time, toggles once on
 * each eligible render, and re-arms from that render (not catch-up ticks).
 * Modular comparison preserves that contract through the native ms wrap. */
static inline int EspNativeSubtype10Terminal_sample(
    EspNativeSubtype10TerminalState* state, uint32_t nowMs) {
    if (!state || state->frameTime != 1U ||
        (state->pose != 0U && state->pose != 3U)) return 0;
    const uint32_t sinceDue = nowMs - state->dueMs;
    if (sinceDue != 0U && sinceDue < UINT32_C(0x80000000)) {
        state->pose = state->pose == 0U ? 3U : 0U;
        state->dueMs = nowMs + EspNativeSubtype10Terminal_delay(state->phase);
    }
    return 1;
}
#endif
