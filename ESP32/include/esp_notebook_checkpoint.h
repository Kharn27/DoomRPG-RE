#ifndef ESP_NOTEBOOK_CHECKPOINT_H
#define ESP_NOTEBOOK_CHECKPOINT_H
#include <stdint.h>
#include <string.h>
#include "esp_map_notebook.h"

/* Fixed-width V14 suffix. Zero-filled unused bytes make the CRC canonical. */
typedef struct {
    uint16_t length;
    char text[ESP_MAP_NOTEBOOK_CAPACITY];
} EspNotebookCheckpoint;

static inline int EspNotebookCheckpoint_valid(const EspNotebookCheckpoint* s) {
    if (!s || s->length >= sizeof(s->text)) return 0;
    for (unsigned i = 0; i < sizeof(s->text); ++i)
        if ((i < s->length) != (s->text[i] != 0)) return 0;
    return 1;
}
static inline int EspNotebookCheckpoint_capture(EspNotebookCheckpoint* s,
                                                const char* text, uint16_t length) {
    if (!s || !text || length >= sizeof(s->text) || memchr(text, 0, length)) return 0;
    memset(s, 0, sizeof(*s));
    s->length = length;
    memcpy(s->text, text, length);
    return 1;
}
#endif
