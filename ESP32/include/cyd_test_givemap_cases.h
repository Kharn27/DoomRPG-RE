#ifndef DOOMRPG_TEST_GIVEMAP_CASES_H
#define DOOMRPG_TEST_GIVEMAP_CASES_H
/* Test-only immutable witnesses. Verified against the original PAK by
 * game_givemap_corpus.py; never include from a production owner. */
#include "esp_map_runtime.h"
typedef struct GiveMapFixture {
    uint8_t map,count,firstDialog,finalState;
    uint16_t event,tile,first,otherEvent,otherTile;
    uint32_t crc;
    EspMapByteCode code[5];
} GiveMapFixture;
static const GiveMapFixture giveMapCases[] = {
    {1U,5U,0U,1U,14U,217U,42U,19U,248U,0x623f34e4U, {{26U,0x17U,0x100U},{9U,0x0U,0x100U},{11U,0x10619U,0x100U},{11U,0x10718U,0x100U},{8U,0x18U,0x10100U}}},
    {2U,5U,2U,1U,25U,296U,70U,16U,169U,0xf60dfb2bU, {{9U,0x0U,0x100U},{11U,0x10509U,0x100U},{8U,0x24U,0x100U},{19U,0x908U,0x100U},{8U,0x25U,0x10100U}}},
    {3U,4U,0U,1U,68U,908U,198U,65535U,0U,0xf39f0256U, {{26U,0x1cU,0x100U},{9U,0x0U,0x100U},{19U,0x1c0cU,0x100U},{8U,0x1dU,0x10100U}}},
    {4U,4U,0U,1U,67U,743U,181U,65535U,0U,0x08b56a9eU, {{26U,0x3U,0x100U},{9U,0x0U,0x100U},{19U,0x1707U,0x100U},{8U,0x4U,0x10100U}}},
    {5U,4U,0U,1U,12U,169U,17U,65535U,0U,0x14e47619U, {{26U,0x7U,0x100U},{9U,0x0U,0x100U},{19U,0x509U,0x100U},{8U,0x8U,0x10100U}}},
    {6U,5U,0U,0U,29U,418U,101U,65535U,0U,0x58fbefaeU, {{8U,0x51U,0x100U},{9U,0x0U,0x100U},{11U,0x10619U,0x100U},{11U,0x10718U,0x100U},{8U,0x52U,0x10100U}}},
    {7U,4U,0U,1U,94U,662U,275U,65535U,0U,0x867c5466U, {{26U,0x3U,0x100U},{9U,0x0U,0x100U},{19U,0x1416U,0x100U},{8U,0x4U,0x10100U}}},
    {8U,4U,0U,1U,36U,558U,191U,65535U,0U,0x2ab2d682U, {{26U,0x1dU,0x100U},{9U,0x0U,0x100U},{19U,0x110eU,0x100U},{8U,0x1eU,0x10100U}}},
    {12U,4U,0U,1U,34U,793U,192U,65535U,0U,0x982c391dU, {{26U,0x12U,0x100U},{9U,0x0U,0x100U},{19U,0x1819U,0x100U},{8U,0x13U,0x10100U}}},
};
#define GIVEMAP_CASE_COUNT (sizeof(giveMapCases)/sizeof(giveMapCases[0]))
#endif
