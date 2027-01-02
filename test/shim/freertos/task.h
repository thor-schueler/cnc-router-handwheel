// Stand-in for the FreeRTOS task API (host tests only). The handle is an index into g_hwm, set by the test.
#pragma once
#include <cstdint>
#include "FreeRTOS.h"
typedef void* TaskHandle_t;
extern uint32_t g_hwm[4];
inline UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t h) { return g_hwm[(uintptr_t)h & 3]; }
