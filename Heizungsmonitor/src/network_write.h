#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>

// trySend returns bytes written, zero for temporary backpressure, or a negative
// value for a permanent error. Progress never extends the absolute deadline.
template<class Send, class Clock, class Pause>
size_t writeWithDeadline(const uint8_t* data, size_t length, uint32_t timeoutMs,
                         Send trySend, Clock now, Pause pause) {
    if (!data || !length) return 0;
    const uint32_t started = now();
    size_t sent = 0;
    while (sent < length && uint32_t(now() - started) < timeoutMs) {
        const size_t chunk = std::min(length - sent, size_t(1460));
        const auto written = trySend(data + sent, chunk);
        if (written < 0 || size_t(written) > chunk) break;
        sent += size_t(written);
        if (sent < length) pause();
    }
    return sent;
}
