#ifndef DOOMRPG_HOST_HEAP_CAPS_H
#define DOOMRPG_HOST_HEAP_CAPS_H
#include <stddef.h>
#define MALLOC_CAP_8BIT 1U
size_t heap_caps_get_free_size(unsigned int caps);
void* heap_caps_malloc(size_t bytes, unsigned int caps);
void* heap_caps_realloc(void* memory, size_t bytes, unsigned int caps);
void heap_caps_free(void* memory);
#endif
