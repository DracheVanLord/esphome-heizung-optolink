#include <cassert>
#include <cstdio>
#include "control_policy.h"
int main() {
    assert(!realControlWritesEnabled);
    for(unsigned a=0;a<=0xffff;++a)assert(!realControlWriteAllowed(a));
    assert(!findControl("0x5706"));
    assert(!findControl("arbitrary"));
    const auto& room=*findControl("normal_m2");
    assert(validControlValue(room,200));
    assert(!validControlValue(room,201));
    assert(!validControlValue(room,29));
    assert(!validControlValue(room,371));
    const auto& slope=*findControl("slope_m2");
    assert(validControlValue(slope,14));
    assert(!validControlValue(slope,36));
    const auto& level=*findControl("level_m2");
    assert(validControlValue(level,-130));
    assert(!validControlValue(level,-131));
    assert(!validControlValue(*findControl("hot_water"),610));
    puts("Control preview positive list, integer ranges and all 65536 hardware write denials passed.");
}
