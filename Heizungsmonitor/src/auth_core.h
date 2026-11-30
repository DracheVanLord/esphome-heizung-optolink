#pragma once
#include <cstdint>
#include <cstring>
inline bool authEqual(const char* a,const char* b,size_t n){
    unsigned diff=0;for(size_t i=0;i<n;++i)diff|=uint8_t(a[i])^uint8_t(b[i]);return diff==0;
}
struct AdminSession {
    char token[65]{},csrf[65]{};uint32_t created=0,touched=0;bool active=false;
    bool valid(uint32_t now) const {return active && uint32_t(now-touched)<1200000 && uint32_t(now-created)<28800000;}
};
struct AuthThrottle {
    uint32_t attempted=0;unsigned failures=0;bool used=false;
    uint32_t wait(uint32_t now) const {
        const uint32_t delay=failures>=5?300000:2000;
        return used && uint32_t(now-attempted)<delay?delay-uint32_t(now-attempted):0;
    }
    void start(uint32_t now){used=true;attempted=now;}
    void result(bool ok,uint32_t now){if(ok){failures=0;}else if(failures<5)++failures;attempted=now;}
};
