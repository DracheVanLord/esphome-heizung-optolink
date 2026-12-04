#include "network_write.h"
#include <cassert>
#include <vector>
#include <string>

int main() {
    const uint8_t input[] = {1, 2, 3, 4, 5};
    uint32_t clock = 0;
    auto now = [&] { return clock; };
    auto pause = [&] { ++clock; };
    std::vector<uint8_t> received;
    const size_t complete = writeWithDeadline(input, sizeof(input), 250,
        [&](const uint8_t* p, size_t) -> ptrdiff_t {
            received.push_back(*p); return 1;
        }, now, pause);
    assert(complete == sizeof(input));
    assert(received == std::vector<uint8_t>(input, input + sizeof(input)));
    clock = 0;
    assert(writeWithDeadline(input, sizeof(input), 250,
        [](const uint8_t*, size_t) -> ptrdiff_t { return 0; }, now, pause) == 0);
    assert(clock == 250);
    clock = 0;
    unsigned attempts = 0;
    assert(writeWithDeadline(input, sizeof(input), 3,
        [&](const uint8_t*, size_t) -> ptrdiff_t { return ++attempts % 2 ? 0 : 1; }, now, pause) == 1);
    assert(clock == 3); // Partial progress must not restart the deadline.
    clock = 0;
    assert(writeWithDeadline(input, sizeof(input), 250,
        [](const uint8_t*, size_t) -> ptrdiff_t { return -1; }, now, pause) == 0);
    assert(clock == 0);
    clock = UINT32_MAX - 2;
    assert(writeWithDeadline(input, sizeof(input), 5,
        [](const uint8_t*, size_t) -> ptrdiff_t { return 0; }, now, pause) == 0);
    assert(clock == 2); // millis() wraparound.
    std::string framed;
    auto sink=[&](const uint8_t* p,size_t n){framed.append(reinterpret_cast<const char*>(p),n);return n;};
    assert(writeHttpChunks(reinterpret_cast<const uint8_t*>("hello"),5,sink));
    assert(writeHttpChunks(nullptr,0,sink));
    assert(framed=="5\r\nhello\r\n0\r\n\r\n");
    framed.clear();const uint8_t binary[]={0,255,1};
    assert(writeHttpChunks(binary,sizeof binary,sink));
    assert(framed==std::string("3\r\n\0\xff\x01\r\n",8));
    std::vector<uint8_t> large(1025,'x');unsigned frames=0;
    assert(writeHttpChunks(large.data(),large.size(),[&](const uint8_t* p,size_t n){
        if(!frames){assert(n==1031&&!memcmp(p,"400\r\n",5));}
        else {assert(n==6&&!memcmp(p,"1\r\nx\r\n",6));}
        ++frames;return n;}));
    assert(frames==2);frames=0;
    assert(!writeHttpChunks(large.data(),large.size(),[&](const uint8_t*,size_t n){++frames;return n-1;}));
    assert(frames==1);
    const std::string header="HTTP/1.1 200 OK\r\nContent-Length: 3\r\nConnection: close\r\n\r\n";
    std::string actual;bool reuse=true;
    auto headerSink=[&](const char* p,size_t n){actual.append(p,n);return n;};
    assert(writeReusableHttpHeader(header.data(),header.size(),reuse,headerSink)==header.size());
    assert(reuse&&actual=="HTTP/1.1 200 OK\r\nContent-Length: 3\r\nConnection: keep-alive\r\n\r\n");
    actual.clear();reuse=false;
    assert(writeReusableHttpHeader(header.data(),header.size(),reuse,headerSink)==header.size());
    assert(actual==header&&!reuse);
    reuse=true;unsigned calls=0;
    assert(!writeReusableHttpHeader(header.data(),header.size(),reuse,[&](const char*,size_t n){++calls;return n-1;}));
    assert(!reuse&&calls==1);
    actual.clear();reuse=true;const std::string old="HTTP/1.0 200 OK\r\nConnection: close\r\n\r\n";
    assert(writeReusableHttpHeader(old.data(),old.size(),reuse,headerSink)==old.size());
    assert(!reuse&&actual==old);
}
