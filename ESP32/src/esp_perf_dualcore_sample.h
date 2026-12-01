#pragma once
#include <stdint.h>
enum class P7Phase : uint32_t { Boot, Intro, Help, Game, Exit, Sfx, Audio, House, Delay, Report, Count };
enum class P7Task : uint32_t { Idle, Loop, Timer, TimerSvc, Ipc0, Ipc1, Other, Count };
constexpr unsigned p7PhaseCount = static_cast<unsigned>(P7Phase::Count);
constexpr unsigned p7TaskCount = static_cast<unsigned>(P7Task::Count);
struct P7Known { const void* idle; const void* loop; const void* timer; const void* timerSvc; const void* ipc0; const void* ipc1; };
/* Inlined in IRAM tick callback; no dereference of task handles. */
static inline __attribute__((always_inline)) P7Task p7Classify(const P7Known& k, const void* current) {
    if (!current) return P7Task::Other;
    if (current == k.idle) return P7Task::Idle;
    if (current == k.loop) return P7Task::Loop;
    if (current == k.timer) return P7Task::Timer;
    if (current == k.timerSvc) return P7Task::TimerSvc;
    if (current == k.ipc0) return P7Task::Ipc0;
    if (current == k.ipc1) return P7Task::Ipc1;
    return P7Task::Other;
}
static inline __attribute__((always_inline)) unsigned p7PhaseBucket(P7Task t) {
    return t == P7Task::Loop ? 0U : t == P7Task::Idle ? 1U : 2U;
}
static inline uint32_t p7Delta(uint32_t now, uint32_t before) { return now - before; }
