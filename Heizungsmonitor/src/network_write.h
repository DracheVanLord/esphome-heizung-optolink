#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

// WebServer 2.0.17 hardcodes Connection: close. Its virtual writer still lets
// our adapter advertise reuse without copying or changing the body length.
template<class Send>
size_t writeReusableHttpHeader(const char* data,size_t length,bool& reuse,Send send){
    static const char oldHeader[]="Connection: close\r\n";
    static const char newHeader[]="Connection: keep-alive\r\n";
    const char* at=std::search(data,data+length,oldHeader,oldHeader+sizeof(oldHeader)-1);
    if(!reuse||length<9||std::memcmp(data,"HTTP/1.1 ",9)||at==data+length){
        reuse=false;return send(data,length);
    }
    const size_t before=size_t(at-data),after=length-before-(sizeof(oldHeader)-1);
    if((before&&send(data,before)!=before)||send(newHeader,sizeof(newHeader)-1)!=sizeof(newHeader)-1||
       (after&&send(at+sizeof(oldHeader)-1,after)!=after)){reuse=false;return 0;}
    return length; // The caller accounts for the original header buffer.
}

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
