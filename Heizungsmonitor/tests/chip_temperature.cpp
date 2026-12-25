#include "chip_temperature.h"
#include <cassert>
#include <string>
int main(){
    ChipTemperature t;
    std::string json;
    t.append(json);
    assert(json==",\"chipTempC\":[null,null,null]");
    uint32_t first=UINT32_MAX-2000;
    t.tick(first,[]{return 38.5f;});
    t.tick(first+4999u,[]{return 90.f;});
    assert(t.current==38.5f);
    t.tick(first+5000u,[]{return 35.f;});
    t.tick(first+10000u,[]{return 41.5f;});
    json.clear();t.append(json);
    assert(json==",\"chipTempC\":[41.5,35.0,41.5]");
    for(float sample:{NAN,INFINITY,-32.f/1.8f,223.f/1.8f}){
        t.tick(t.lastMs+5000u,[sample]{return sample;});
        assert(std::isnan(t.current)&&t.low==35.f&&t.high==41.5f);
    }
    t.tick(t.lastMs+5000u,[]{return 0.f;});
    assert(t.low==0.f);
}
