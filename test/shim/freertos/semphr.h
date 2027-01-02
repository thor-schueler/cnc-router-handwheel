// Stand-in for the FreeRTOS mutex API on top of std::timed_mutex (host tests only).
#pragma once
#include <mutex>
#include <chrono>
#include "FreeRTOS.h"
typedef std::timed_mutex* SemaphoreHandle_t;
inline SemaphoreHandle_t xSemaphoreCreateMutex() { return new std::timed_mutex(); }
inline BaseType_t xSemaphoreTake(SemaphoreHandle_t m, TickType_t ms) { return m->try_lock_for(std::chrono::milliseconds(ms)) ? pdTRUE : pdFALSE; }
inline BaseType_t xSemaphoreGive(SemaphoreHandle_t m) { m->unlock(); return pdTRUE; }
