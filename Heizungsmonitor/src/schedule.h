#pragma once
#include <cstdint>
#include <cstring>
constexpr uint16_t scheduleBases[]={0x2000,0x3000,0x2100,0x2200};
inline uint16_t scheduleAddress(unsigned group,unsigned day){return group<4 && day<7?scheduleBases[group]+8*day:0;}
inline int decodeScheduleTime(uint8_t b){
    if(b==255)return -1;
    const int h=b>>3,m=(b&7)*10;return h<=24 && m<60 && (h!=24 || !m)?h*60+m:-2;
}
inline bool validScheduleDay(const uint8_t* data){
    int previous=0;
    for(unsigned i=0;i<8;i+=2){
        if(data[i]==255 && data[i+1]==255)continue;
        const int a=decodeScheduleTime(data[i]),b=decodeScheduleTime(data[i+1]);
        if(a<previous || a<0 || b<=a || b>1440)return false;
        previous=b;
    }
    return true;
}
inline bool parseScheduleHex(const char* text,uint8_t* data){
    if(strlen(text)!=16)return false;
    for(unsigned i=0;i<16;++i){const char c=text[i];const int n=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;if(n<0)return false;if(i%2)data[i/2]|=n;else data[i/2]=n<<4;}
    return validScheduleDay(data);
}
