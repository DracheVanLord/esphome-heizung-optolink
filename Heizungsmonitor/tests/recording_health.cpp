#include "recording_health.h"
#include <cassert>
#include <cstdio>
using namespace recording;
int main(){
    constexpr uint32_t now=1797698516, future=2108126352;
    assert(!roomValid(future,2010,5680,now));
    assert(roomValid(now,2010,5680,now));
    assert(!roomValid(now-10,8001,5680,now));
    assert(!roomValid(now-10,2010,10001,now));
    assert(!roomValid(10,2010,5680,now));
    assert(roomDue(1000000,0,now,future));
    assert(roomDue(1000000,0,now,UINT32_MAX));
    assert(!roomDue(1000000,0,now,now-30));
    assert(roomDue(1000000,0,now,now-60));
    assert(roomDue(1000000,0,0,future));
    assert(!roomDue(60999999,1000000,now+600,future));
    assert(roomDue(61000000,1000000,now-500,future));
    assert(!plausible(NAN,0,80)&&!plausible(INFINITY,-55,125));
    assert(plausible(-20,-55,125)&&!plausible(-127,-55,125));
    struct Point { uint32_t seconds; int temperature,humidity; };
    Point ring[4]={{future,2010,5680},{now,2010,5680},{now-120,2010,5680},{now-60,2010,5680}};
    size_t next=2,count=4;
    assert(filterRoom(ring,next,count,now));
    assert(next==1 && count==3 && ring[0].seconds==now && ring[2].seconds==now-120);
    assert(!filterRoom(ring,next,count,now));
    Observer state;
    assert(!state.delayed(1000,true,0,60000));
    assert(state.delayed(31001,true,0,60000));
    assert(!state.delayed(32000,true,31999,60000));
    assert(!state.delayed(121999,true,31999,60000));
    assert(state.delayed(122000,true,31999,60000));
    assert(!state.delayed(122001,false,31999,60000));
    assert(!state.delayed(200000,true,31999,60000));
    assert(!state.delayed(240000,true,200001,1800000));
    Observer wrap;
    assert(!wrap.delayed(UINT32_MAX-40000,true,UINT32_MAX-41000,60000));
    assert(wrap.delayed(60000,true,UINT32_MAX-41000,60000));
    puts("Recording: 2036 regression, monotonic cadence, value bounds, write lag and millis wrap passed");
}
