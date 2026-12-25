#pragma once
#include <stdint.h>
namespace tank {
constexpr const char* path="/logs/tank-v1.csv";
// Integer fields only. No free-form strings enter the SD journal.
inline bool number(const char* s,uint32_t& result){
    if(!s||!*s)return false;
    uint32_t v=0;
    for(;*s;++s){
        if(*s<'0'||*s>'9')return false;
        const unsigned digit=*s-'0';
        if(v>(UINT32_MAX-digit)/10)return false;
        v=v*10+digit;
    }
    result=v;return true;
}
inline bool valid(uint32_t type,uint32_t a,uint32_t b,uint32_t c){
    switch(type){
        case 1:return a>0&&a<=1000000&&b>0&&b<=a&&c<=10000; // nominal, usable, warning bp
        case 2:return a<=10000&&b>0&&b<=1000000&&!c; // gauge bp and usable L at reading
        case 3:return a>0&&a<=10000000&&b<=1000000000&&!c; // delivery dL, total cents (0 unknown)
        case 4:return a>0&&!b&&!c; // void by journal line number
        case 5:return a<=10000000&&!b&&!c; // direct dL
        case 6:return a<=1000000&&!b&&!c; // reference EUR/L x 10000 (0 unset)
        case 7:return a<=10000&&!b&&!c; // tank model, hundredths of L/h or 0 for controller
        default:return false;
    }
}
}
