// Stand-in for the ESP32 BluetoothSerial class. A test sets `client`, and `slow_ms` makes every write take that long on the test clock.
#pragma once
#include <Arduino.h>

class BluetoothSerial : public Stream {
  public:
    std::string out;
    bool client = false;
    uint32_t slow_ms = 0;
    bool hasClient() { return client; }
    size_t write(const uint8_t* b, size_t n) override { out.append((const char*)b, n); g_ms += slow_ms; return n; }
    size_t write(uint8_t c) override { out.push_back((char)c); g_ms += slow_ms; return 1; }
};
