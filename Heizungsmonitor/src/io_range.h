#pragma once
#include <cstdint>
#include <cstring>
struct ByteRange { uint32_t first, length; };
inline bool parseByteRange(const char* header,uint32_t size,ByteRange& result){
    if(!size||!header||std::strncmp(header,"bytes=",6))return false;
    const char* p=header+6;
    auto decimal=[&](uint32_t& v){
        v=0;
        if(*p<'0'||*p>'9')return false;
        while(*p>='0'&&*p<='9'){
            unsigned d=*p++-'0';
            if(v>(UINT32_MAX-d)/10)return false;
            v=v*10+d;
        }
        return true;
    };
    uint32_t a=0,b=size-1;
    if(*p=='-'){
        ++p;
        if(!decimal(a)||*p||!a)return false;
        if(a>size)a=size;
        result={size-a,a};
    }else{
        if(!decimal(a)||a>=size||*p++!='-')return false;
        if(*p&&(!decimal(b)||*p||b<a))return false;
        if(b>=size)b=size-1;
        result={a,b-a+1};
    }
    return true;
}
