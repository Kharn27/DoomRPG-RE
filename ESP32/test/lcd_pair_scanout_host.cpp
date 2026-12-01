#include "esp_lcd_pair_scanout.h"
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <vector>

struct MockDisplay {
    bool swap = true, writing = false, window = false;
    unsigned starts = 0, ends = 0, pushes = 0, witnesses = 0;
    std::vector<uint8_t> bytes;
    bool getSwapBytes() const { return swap; }
    void setSwapBytes(bool s) { assert(writing && window); swap = s; }
    void startWrite() { assert(!writing && swap); writing = true; ++starts; }
    void setAddrWindow(int x, int y, int w, int h) {
        assert(writing && !window && x == 0 && y == 0 && w == 320 && h == 240);
        window = true;
    }
    void pushPixels(const void* data, unsigned count) {
        assert(writing && window && !swap && witnesses == 1);
        assert(count == 640 && (reinterpret_cast<uintptr_t>(data) & 3u) == 0);
        const uint32_t* words = static_cast<const uint32_t*>(data);
        for (unsigned i = 0; i < count / 2; ++i)
            for (unsigned b = 0; b < 4; ++b)
                bytes.push_back(static_cast<uint8_t>(words[i] >> (8*b)));
        ++pushes;
    }
    void endWrite() { assert(writing && window && swap); writing = false; window = false; ++ends; }
};

int main() {
    // Exhaust all possible RGB565 values, including asymmetric byte patterns.
    uint16_t row[160];
    uint32_t out[322];
    out[0] = 0x12345678; out[321] = 0x87654321;
    for (unsigned base = 0; base < 65536; base += 160) {
        for (unsigned x = 0; x < 160; ++x) row[x] = static_cast<uint16_t>(base+x);
        EspLcdPair_prepare(row, out+1);
        for (unsigned x = 0; x < 160; ++x) {
            const unsigned c = row[x];
            const unsigned word = out[1+x];
            assert((word & 255) == (c >> 8));
            assert(((word >> 8) & 255) == (c & 255));
            assert((word >> 16) == (word & 65535));
            assert(out[1+x+160] == word);
        }
        assert(out[0] == 0x12345678 && out[321] == 0x87654321);
    }
    std::vector<uint16_t> fb(160*120);
    for (unsigned i = 0; i < fb.size(); ++i)
        fb[i] = static_cast<uint16_t>(i*7919u + (i/160)*17u);
    const auto before = fb;
    MockDisplay d;
    auto witness = [&]() {
        assert(d.writing && d.window && d.swap);
        ++d.witnesses;
    };
    assert(EspLcdPair_present(d, fb.data(), witness));
    assert(d.starts == 1 && d.ends == 1 && d.pushes == 120 && d.witnesses == 1);
    assert(d.swap && !d.writing && !d.window && fb == before);
    assert(d.bytes.size() == 153600);
    size_t index = 0;
    for (unsigned y = 0; y < 240; ++y)
        for (unsigned x = 0; x < 320; ++x) {
            const uint16_t c = fb[(y/2)*160 + x/2];
            assert(d.bytes[index++] == (c >> 8));
            assert(d.bytes[index++] == (c & 255));
        }
    MockDisplay reject;
    reject.swap = false;
    assert(!EspLcdPair_present(reject, fb.data(), [](){ assert(false); }));
    reject.swap = true;
    assert(!EspLcdPair_present(reject, nullptr, [](){ assert(false); }));
    assert(reject.starts == 0 && reject.ends == 0 && reject.pushes == 0);
    assert(EspLcdPair_clockHz(80000000, 0x80000000) == 80000000);
    assert(EspLcdPair_clockHz(80000000, 1u << 12) == 40000000);
    assert(EspLcdPair_clockHz(80000000, 2u << 12) == 26666666);
    assert(EspLcdPair_clockHz(80000000, (1u << 18) | (1u << 12)) == 20000000);
    assert(EspLcdPair_clockHz(0, 0) == 0);
    std::puts("LCD P1 host PASS: all RGB565, 153600 wire bytes, transaction, guards and clock decode");
}
