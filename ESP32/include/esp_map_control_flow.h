#ifndef DOOMRPG_ESP32_MAP_CONTROL_FLOW_H
#define DOOMRPG_ESP32_MAP_CONTROL_FLOW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Pure decoded GOTO intent. Legacy writes the new angle immediately but
 * offsets the transient view with the OLD cardinal basis. The settled
 * native view, dispatcher, arrival effects and turn remain caller-owned.
 * Several GOTO before a presentation replace the pending destination. */
typedef struct EspMapGotoIntent_s {
    int32_t destX, destY;
    int32_t transientX, transientY;
    uint32_t arrivalRunFlags;
    uint8_t angle, exitFlags, enterFlags, reserved;
} EspMapGotoIntent;

typedef struct EspMapTriggerIntent_s {
    uint32_t runFlags;
    uint16_t tile;
    uint8_t x, y;
} EspMapTriggerIntent;

/* Valid original map coordinates and cardinal angles only. The legacy
 * ignored high operand byte is not used. No collision check or mutation. */
int EspMapControlFlow_buildGoto(uint32_t arg1, int32_t oldSin,
                               int32_t oldCos, EspMapGotoIntent* out);
/* False means an invalid coordinate, not an outer opcode failure: legacy
 * TRIGGER warns if the nested tile call finds no event and still returns true. */
int EspMapControlFlow_buildTrigger(uint32_t arg1, EspMapTriggerIntent* out);
/* Caller owns the exactly-once gameplay RNG draw and all portal state. */
uint8_t EspMapControlFlow_portalInitialDelay(uint32_t randomWord);

#ifdef __cplusplus
}
#endif
#endif
