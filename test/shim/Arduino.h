// Stand-ins for the Arduino and ESP32 headers, just enough to build the host tests in test/ with g++.
// The tests define the globals declared here (g_ms, Serial, ...).
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <cstdarg>
#include <cmath>
#include <string>
#include <mutex>
#include <chrono>

#define PROGMEM
class __FlashStringHelper;
#define F(x) (reinterpret_cast<const __FlashStringHelper*>(x))
#define UART_CLK_SRC_APB 7

class String : public std::string {
  public:
    String() {}
    String(const char* s) : std::string(s) {}
    String(const __FlashStringHelper* s) : std::string(reinterpret_cast<const char*>(s)) {}
    String(const std::string& s) : std::string(s) {}
    String(int v) : std::string(std::to_string(v)) {}
    String(unsigned int v) : std::string(std::to_string(v)) {}
    String(long v) : std::string(std::to_string(v)) {}
    String(unsigned long v) : std::string(std::to_string(v)) {}
    String(float v) : std::string(std::to_string(v)) {}
    const char* c_str() const { return std::string::c_str(); }
    unsigned int length() const { return (unsigned int)std::string::size(); }
    bool isEmpty() const { return std::string::empty(); }
};

class Stream {
  public:
    virtual ~Stream() {}
    virtual size_t write(const uint8_t* b, size_t n) = 0;
    virtual size_t write(uint8_t c) { return write(&c, 1); }
    virtual int available() { return 0; }
    virtual int read() { return -1; }
    virtual void flush() {}
};

extern uint32_t g_ms;                         // the test moves the clock
inline uint32_t millis() { return g_ms; }

extern uint32_t g_uart_baud;                  // what the UART was last started with
extern int g_uart_sclk;                       // the clock source that was set before begin()

class FakeSerial : public Stream {
  public:
    std::string out;
    int begins = 0, ends = 0, flushes = 0;
    uint32_t baud = 0;
    void setClockSource(int src) { g_uart_sclk = src; }
    void begin(uint32_t b) { begins++; baud = b; g_uart_baud = b; }
    void end() { ends++; }
    void flush() override { flushes++; }
    explicit operator bool() const { return true; }
    size_t write(const uint8_t* b, size_t n) override { out.append((const char*)b, n); return n; }
    size_t write(uint8_t c) override { out.push_back((char)c); return 1; }
};
extern FakeSerial Serial;
