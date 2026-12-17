/* C5c: run the existing actual PickupMini owner and compare staged fresh
 * publication with its historical fresh/before/after sequence. */
#define main historical_pickup_fixture_main
#include "pickup_miniature_host.c"
#undef main

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
uint32_t EspPickupMini_cydTestLcdFrame(void) { return 73U; }
#endif

static EspPickupMiniCandidateArt artScratch;
static uint16_t underlayScratch[ESP_PICKUP_MINI_PIXELS];
static uint16_t expectedPixels[160U * 120U + 2U];
static unsigned parityCases;

static void assertOwner(const PickupMini* expected) {
    assert(memcmp(&state, expected, sizeof(state)) == 0);
}

static void parity(uint32_t now, uint32_t presentedAt, int art, int underlay) {
    PickupMini before = state;
    PickupMini expected;
    EspPickupMiniFreshCandidate c;
    unsigned decodes;
    fill(0x578aU);
    decodes = decodeCount;
    EspPickupMini_markFreshFrame();
    EspPickupMini_beforePresent(now);
    EspPickupMini_afterPresent(presentedAt);
    expected = state;
    memcpy(expectedPixels, buffer, sizeof(buffer));
    decodes = decodeCount - decodes;
    state = before;
    fill(0x578aU);
    {
        const unsigned initialDecodes = decodeCount;
        assert(EspPickupMini_prepareFreshCandidate(
            now, art ? &artScratch : NULL, underlay ? underlayScratch : NULL, &c));
        assert(decodeCount - initialDecodes == decodes);
    }
    assertOwner(&before);
    assert(EspPickupMini_canCommitFreshCandidate(&c));
    assert(memcmp(buffer, expectedPixels, sizeof(buffer)) == 0);
    assert(EspPickupMini_commitFreshCandidate(
        &c, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED, presentedAt));
    assertOwner(&expected);
    assert(memcmp(buffer, expectedPixels, sizeof(buffer)) == 0);
    assert(!EspPickupMini_canCommitFreshCandidate(&c));
    assert(!EspPickupMini_commitFreshCandidate(
        &c, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED, presentedAt + 500U));
    assertOwner(&expected);
    ++parityCases;
}

static void start(uint16_t logical, uint32_t now) {
    EspPickupMini_enqueue(logical);
    EspPickupMini_markFreshFrame();
    EspPickupMini_beforePresent(now);
    EspPickupMini_afterPresent(now);
}

int main(void) {
    EspPickupMiniFreshCandidate c;
    PickupMini before;
    unsigned decodeBefore;
    assert(historical_pickup_fixture_main() == 0);
    EspPickupMini_reset();
    fill(0x578aU);
    parity(100U, 107U, 0, 0); /* no scratch on a quiet frame */
    EspPickupMini_enqueue(80U);
    parity(100U, 110U, 1, 1); /* staged new glyph */
    parity(150U, 155U, 0, 1); /* ON, borrow current glyph */
    parity(215U, 230U, 0, 0); /* ON -> OFF, no scratch */
    parity(250U, 255U, 0, 0); /* OFF unchanged */
    parity(290U, 300U, 0, 1); /* OFF -> ON */
    parity(405U, 410U, 0, 0);
    parity(470U, 480U, 0, 1);
    parity(585U, 595U, 0, 0);
    parity(660U, 670U, 0, 0); /* exact final retirement */
    assert(!state.active);

    /* Ordered skip + FIFO replacement in the same backlogged frame. */
    EspPickupMini_reset();
    start(81U, 1000U);
    EspPickupMini_enqueue(255U);
    EspPickupMini_enqueue(83U);
    parity(1105U, 1110U, 0, 0);
    parity(1165U, 1170U, 1, 1);
    assert(state.active && state.count == 0U);
    assert(pixel(MINI_X, MINI_Y) == (uint16_t)(0x4000U | 83U));

    EspPickupMini_reset();
    EspPickupMini_enqueue(255U);
    parity(2000U, 2010U, 1, 0); /* all art missing, exact FIFO skip */
    assert(!state.active && !state.count);
    EspPickupMini_enqueue(84U);
    busyPak = 1U;
    parity(2020U, 2030U, 0, 0); /* no stolen PAK lease */
    assert(state.count == 1U && !state.active);
    busyPak = 0U;

    /* Failures never alter live bytes, including colors, underlay, FIFO
     * and diagnostic clocks. Speculative framebuffer is discarded. */
    before = state;
    fill(0x578aU);
    decodeBefore = decodeCount;
    assert(!EspPickupMini_prepareFreshCandidate(2050U, NULL, NULL, &c));
    assertOwner(&before);
    assert(decodeCount == decodeBefore);
    entireBackground(0x578aU);
    assert(!EspPickupMini_prepareFreshCandidate(2050U, &artScratch, NULL, &c));
    assertOwner(&before);
    entireBackground(0x578aU);
    for (unsigned receipt = 0U; receipt < 2U; ++receipt) {
        fill(0x578aU);
        assert(EspPickupMini_prepareFreshCandidate(2050U, &artScratch, underlayScratch, &c));
        assertOwner(&before);
        assert(!EspPickupMini_commitFreshCandidate(&c, (Esp32PlatformVideoWorldReceipt)receipt, 2100U));
        assertOwner(&before);
        assert(!EspPickupMini_canCommitFreshCandidate(&c));
    }
    fill(0x578aU);
    assert(EspPickupMini_prepareFreshCandidate(2050U, &artScratch, underlayScratch, &c));
    EspPickupMini_abortFreshCandidate(&c);
    assertOwner(&before);
    assert(!EspPickupMini_canCommitFreshCandidate(&c));
    fill(0x578aU);
    assert(EspPickupMini_prepareFreshCandidate(2050U, &artScratch, underlayScratch, &c));
    EspPickupMini_enqueue(85U); /* lost serialization -> refuse, no overwrite */
    before = state;
    assert(!EspPickupMini_canCommitFreshCandidate(&c));
    assert(!EspPickupMini_commitFreshCandidate(&c, ESP_WORLD_SCANOUT_FULL_TRANSFER_RETURNED, 2100U));
    assertOwner(&before);
    parity(2050U, 2100U, 1, 1);

    EspPickupMini_reset();
    EspPickupMini_enqueue(86U);
    parity(UINT32_MAX-50U, UINT32_MAX-50U, 1, 1);
    parity(54U, 60U, 0, 0); /* wrap */
    EspPickupMini_suspend();
    parity(10000U, 10010U, 0, 0); /* awaiting OFF after modal */
    printf("C5C PICKUP fresh candidate PASS parity=%u receiptRefused=2 missingScratch=2 stale=1 abort=1 metadata=%u art=%u underlay=%u\n",
           parityCases, (unsigned)sizeof(c), (unsigned)sizeof(artScratch),
           (unsigned)sizeof(underlayScratch));
    return 0;
}
