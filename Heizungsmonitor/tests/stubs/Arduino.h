#pragma once
#include <cstddef>
#include <cstdint>
#include <deque>
#include <vector>
extern uint32_t fakeMillis;
inline uint32_t millis() { return fakeMillis; }
constexpr unsigned SERIAL_8E2 = 0;
struct FakeSerial {
    std::deque<uint8_t> input;
    std::vector<std::vector<uint8_t>> output;
    void setRxBufferSize(size_t) {}
    void begin(unsigned, unsigned, int, int) {}
    int available() { return input.size(); }
    int read() { const auto value = input.front(); input.pop_front(); return value; }
    size_t write(const uint8_t* bytes, size_t count) {
        output.emplace_back(bytes, bytes + count);
        return count;
    }
    template<class... Args> void printf(const char*, Args...) {}
};
extern FakeSerial Serial, Serial2;
