#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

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

// Send each chunk as one bounded frame, avoiding separate tiny TCP writes for
// its size and CRLF. A failed frame must never be followed by another frame.
template<class Send>
bool writeHttpChunks(const uint8_t* data,size_t length,Send send) {
    if(!length)return send(reinterpret_cast<const uint8_t*>("0\r\n\r\n"),5)==5;
    if(!data)return false;
    char frame[1040];
    while(length){
        const size_t count=std::min(length,size_t(1024));
        const size_t header=std::snprintf(frame,sizeof frame,"%x\r\n",unsigned(count));
        std::memcpy(frame+header,data,count);std::memcpy(frame+header+count,"\r\n",2);
        const size_t bytes=header+count+2;
        if(send(reinterpret_cast<const uint8_t*>(frame),bytes)!=bytes)return false;
        data+=count;length-=count;
    }return true;
}
