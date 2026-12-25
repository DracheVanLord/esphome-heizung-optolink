#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>

struct ChipTemperature {
    uint32_t lastMs=0;
    float current=NAN,low=NAN,high=NAN;
    bool started=false;

    template<typename Read>
    void tick(uint32_t now,Read read){
        if(started&&uint32_t(now-lastMs)<5000)return;
        started=true;lastMs=now;
        const float value=read();
        // Arduino-ESP32 2.0.17 converts a classic ESP32 ROM byte from F to C.
        // Suppress both rail codes, which cannot give a reliable temperature.
        current=std::isfinite(value)&&value>-17.77f&&value<123.88f?value:NAN;
        if(!std::isfinite(current))return;
        if(!std::isfinite(low)||current<low)low=current;
        if(!std::isfinite(high)||current>high)high=current;
    }
    template<typename Out>
    void append(Out& out)const{
        auto number=[&](float v){
            if(!std::isfinite(v)){out+="null";return;}
            char text[16];std::snprintf(text,sizeof text,"%.1f",double(v));out+=text;
        };
        out+=",\"chipTempC\":[";number(current);out+=",";number(low);out+=",";number(high);out+="]";
    }
};
