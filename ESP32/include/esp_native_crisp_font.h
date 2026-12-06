#ifndef ESP_NATIVE_CRISP_FONT_H
#define ESP_NATIVE_CRISP_FONT_H
#include <stdint.h>
#include <string.h>
/* Exact shared native HUB 5x7 glyph masks; no atlas or mutable state. */
#define HUB_UI_GLYPH7(a, b, c, d, e, f, g) \
    (((uint64_t)(a) << 30) | ((uint64_t)(b) << 25) | \
     ((uint64_t)(c) << 20) | ((uint64_t)(d) << 15) | \
     ((uint64_t)(e) << 10) | ((uint64_t)(f) << 5) | (uint64_t)(g))

static inline uint64_t tabLetterBits(char c) {
    switch (c) {
    case 'A': return HUB_UI_GLYPH7(14, 17, 17, 31, 17, 17, 17);
    case 'B': return HUB_UI_GLYPH7(30, 17, 17, 30, 17, 17, 30);
    case 'C': return HUB_UI_GLYPH7(14, 17, 16, 16, 16, 17, 14);
    case 'D': return HUB_UI_GLYPH7(30, 17, 17, 17, 17, 17, 30);
    case 'E': return HUB_UI_GLYPH7(31, 16, 16, 30, 16, 16, 31);
    case 'F': return HUB_UI_GLYPH7(31, 16, 16, 30, 16, 16, 16);
    case 'G': return HUB_UI_GLYPH7(14, 17, 16, 23, 17, 17, 15);
    case 'H': return HUB_UI_GLYPH7(17, 17, 17, 31, 17, 17, 17);
    case 'I': return HUB_UI_GLYPH7(31, 4, 4, 4, 4, 4, 31);
    case 'J': return HUB_UI_GLYPH7(7, 2, 2, 2, 2, 18, 12);
    case 'K': return HUB_UI_GLYPH7(17, 18, 20, 24, 20, 18, 17);
    case 'L': return HUB_UI_GLYPH7(16, 16, 16, 16, 16, 16, 31);
    case 'M': return HUB_UI_GLYPH7(17, 27, 21, 21, 17, 17, 17);
    case 'N': return HUB_UI_GLYPH7(17, 25, 21, 19, 17, 17, 17);
    case 'O': return HUB_UI_GLYPH7(14, 17, 17, 17, 17, 17, 14);
    case 'P': return HUB_UI_GLYPH7(30, 17, 17, 30, 16, 16, 16);
    case 'Q': return HUB_UI_GLYPH7(14, 17, 17, 17, 21, 18, 13);
    case 'R': return HUB_UI_GLYPH7(30, 17, 17, 30, 20, 18, 17);
    case 'S': return HUB_UI_GLYPH7(15, 16, 16, 14, 1, 1, 30);
    case 'T': return HUB_UI_GLYPH7(31, 4, 4, 4, 4, 4, 4);
    case 'U': return HUB_UI_GLYPH7(17, 17, 17, 17, 17, 17, 14);
    case 'V': return HUB_UI_GLYPH7(17, 17, 17, 17, 17, 10, 4);
    case 'W': return HUB_UI_GLYPH7(17, 17, 17, 21, 21, 21, 10);
    case 'X': return HUB_UI_GLYPH7(17, 17, 10, 4, 10, 17, 17);
    case 'Y': return HUB_UI_GLYPH7(17, 17, 10, 4, 4, 4, 4);
    case 'Z': return HUB_UI_GLYPH7(31, 1, 2, 4, 8, 16, 31);
    case ':': return HUB_UI_GLYPH7(0, 4, 4, 0, 4, 4, 0);
    case '+': return HUB_UI_GLYPH7(0, 4, 4, 31, 4, 4, 0);
    case '-': return HUB_UI_GLYPH7(0, 0, 0, 31, 0, 0, 0);
    case '>': return HUB_UI_GLYPH7(16, 8, 4, 2, 4, 8, 16);
    case '%': return HUB_UI_GLYPH7(25, 25, 2, 4, 8, 19, 19);
    case '?': return HUB_UI_GLYPH7(14, 17, 1, 2, 4, 0, 4);
    case ' ': return HUB_UI_GLYPH7(0, 0, 0, 0, 0, 0, 0);
    default: return 0U;
    }
}

#undef HUB_UI_GLYPH7

static inline int crispRows(char c, uint8_t rows[7]) {
    static const uint8_t digits[10][7] = {
        {14U, 17U, 19U, 21U, 25U, 17U, 14U},
        {4U, 12U, 4U, 4U, 4U, 4U, 14U},
        {14U, 17U, 1U, 2U, 4U, 8U, 31U},
        {30U, 1U, 1U, 14U, 1U, 1U, 30U},
        {2U, 6U, 10U, 18U, 31U, 2U, 2U},
        {31U, 16U, 16U, 30U, 1U, 1U, 30U},
        {14U, 16U, 16U, 30U, 17U, 17U, 14U},
        {31U, 1U, 2U, 4U, 8U, 8U, 8U},
        {14U, 17U, 17U, 14U, 17U, 17U, 14U},
        {14U, 17U, 17U, 15U, 1U, 1U, 14U}
    };
    static const uint8_t slash[7] = {1U, 1U, 2U, 4U, 8U, 16U, 16U};
    const uint8_t* source = NULL;
    uint64_t bits;
    int row;

    if (c >= '0' && c <= '9') source = digits[c - '0'];
    else if (c == '/') source = slash;
    if (source != NULL) {
        memcpy(rows, source, 7U);
        return 1;
    }

    bits = tabLetterBits(c);
    if (bits == 0U && c != ' ') return 0;
    for (row = 0; row < 7; ++row) {
        rows[row] = (uint8_t)((bits >> ((6 - row) * 5)) & 31U);
    }
    return 1;
}

#endif
