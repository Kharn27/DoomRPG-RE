#ifndef ESP_AUDIO_PDM_BUDGET_H
#define ESP_AUDIO_PDM_BUDGET_H
#include <stdint.h>
/* Based on the actual P3 driver delta (~17116B). The expanded reserve
 * is optional; the live heap/contiguity guard remains authoritative. */
constexpr uint32_t kPdmMinCount=12U,kPdmBaseCount=16U,kPdmExpandedCount=18U;
// Only retry an admission rejected by the unchanged measured heap guard.
static inline uint32_t EspPdmBudget_smaller(uint32_t count) {
    return count>kPdmMinCount ? count-2U : 0U;
}
constexpr uint32_t kPdmExpandedMinOpen=65536U;
static inline uint32_t EspPdmBudget_count(uint32_t heapOpen) {
    return heapOpen>=kPdmExpandedMinOpen?kPdmExpandedCount:kPdmBaseCount;
}
static inline uint32_t EspPdmBudget_credit(uint32_t current,uint32_t count,bool overflow) {
    const uint32_t cap=count-1U;
    return overflow||current>=cap?cap:current+1U;
}
static inline bool EspPdmBudget_urgent(uint32_t credits,uint32_t count) {
    return credits>=count/2U;
}
static inline uint32_t EspPdmBudget_limit(uint32_t count,bool urgent) {
    return urgent?count-1U:8U;
}
static inline uint32_t EspPdmBudget_us(bool urgent) {
    return urgent?24000U:12000U;
}
#endif
