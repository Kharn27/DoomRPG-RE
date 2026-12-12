#ifndef ESP_NATIVE_SUBTYPE10_LINE_CENSUS_H
#define ESP_NATIVE_SUBTYPE10_LINE_CENSUS_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define ESP_SUBTYPE10_LINE_NONE UINT16_MAX

/* Initial chain contribution (before wall pass), plus a diagnostic of
 * canonical OPEN bits at query time. closedSourceTypes is NOT the current
 * entityDb chain: source-open lines, texture/definition changes, removal
 * and relink history still need qualification. Do not feed it to selector. */
typedef struct EspNativeSubtype10LineCensus_s {
    uint32_t initialTypes;
    uint32_t closedSourceTypes;
    uint16_t initialCount;
    uint16_t closedCount;
    uint16_t sourceOpenCount;
    uint16_t initialHead;
} EspNativeSubtype10LineCensus;

/* Scan only raw immutable geometry/definitions and canonical door bits.
 * No mask filtering, rendering facade, allocation or mutation.
 * 1 = complete line census (including known empty), 0 = unavailable.
 * Output unchanged on failure. Initial head is highest source line index.
 * Initial OPEN lines are included: original load links them too. */
int EspNativeSubtype10LineCensus_read(uint16_t tile,
                                    EspNativeSubtype10LineCensus* out);

#ifdef __cplusplus
}
#endif
#endif
