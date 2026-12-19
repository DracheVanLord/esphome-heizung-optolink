#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>

namespace recording {
constexpr uint32_t firstEpoch=1704067200;
inline bool roomValid(uint32_t t, int temperature, int humidity, uint32_t now){
    return t>=firstEpoch && (now<firstEpoch || t<=now) &&
        temperature>=-5000 && temperature<=8000 && humidity>=0 && humidity<=10000;
}
// Keep the ring in acquisition order, including across wraparound.
template<class Point, unsigned N>
inline bool filterRoom(Point (&points)[N], size_t& next, size_t& count, uint32_t now){
    const size_t first=(next+N-count)%N;
    size_t kept=0;
    uint32_t previous=0;
    for(size_t i=0;i<count;++i){
        const auto point=points[(first+i)%N];
        if(!roomValid(point.seconds,point.temperature,point.humidity,now) || point.seconds<=previous)continue;
        points[(first+kept++)%N]=point;
        previous=point.seconds;
    }
    const bool removed=kept!=count;
    next=(first+kept)%N;
    count=kept;
    return removed;
}
// The packet clock is monotonic. An old flash timestamp can suppress a duplicate
// at boot, but cannot veto an earlier point after a clock correction.
inline bool roomDue(int64_t received, int64_t previous, uint32_t stamp, uint32_t saved){
    if(previous)return received>=previous && received-previous>=60000000LL;
    return !stamp || saved>stamp || stamp-saved>=60;
}
inline bool plausible(float v,float low,float high){
    return isfinite(v) && v>=low && v<=high;
}
// One observer per channel, evaluated only by loopTask. The SD writer
// publishes a monotonic acknowledgement independently of the wall clock.
struct Observer {
    uint32_t since=0;
    bool delayed(uint32_t now, bool fresh, uint32_t written, uint32_t interval){
        if(!fresh){since=0;return false;}
        if(!since)since=now;
        if(now-since<30000)return false;
        return !written || now-written>interval+30000;
    }
};
}
