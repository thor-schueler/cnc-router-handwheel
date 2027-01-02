// Stand-in for esp_heap_caps.h. The test sets g_heap_fail to make every allocation fail and reads g_heap_calls.
#pragma once
#include <cstdlib>
#include <cstdint>
#define MALLOC_CAP_SPIRAM 1
#define MALLOC_CAP_8BIT 2
extern bool g_heap_fail;
extern int g_heap_calls;
inline void* heap_caps_malloc(size_t size, uint32_t) { g_heap_calls++; return g_heap_fail ? nullptr : malloc(size); }
inline void heap_caps_free(void* p) { free(p); }
