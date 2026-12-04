#include "archive_core.h"
#include <cassert>
#include <cmath>

using namespace archive_view;
int main(){
    assert(parseUtc("1970-01-01T00:00:00Z")==0); // unsupported historical range
    assert(parseUtc("2026-12-02T00:00:00Z")==1796169600);
    assert(parseUtc("2024-02-29T23:59:59Z")==1709251199);
    assert(!parseUtc("2026-02-29T00:00:00Z"));
    assert(!parseUtc("2026-12-02T24:00:00Z"));
    assert(!parseUtc("2026-12-02T00:00:00+01:00"));
    char csv[]="2026-12-02T00:00:00Z,optolink,0x088A,0.0000,Starts";Row row{};
    assert(parseLine(csv,row,[](const char* s,const char* k){return !strcmp(s,"optolink")&&!strcmp(k,"0x088A")?2:-1;}));
    assert(row.t==1796169600&&row.key==2&&row.value==0);
    Stats early,late;early.add(100,10);early.add(120,12);late.add(140,14);late.add(160,20);
    merge(early,late);assert(early.count==4&&early.sum==56&&early.positive==10&&early.first==10&&early.last==20);
    Stats reset;reset.add(200,2);reset.add(220,4);merge(early,reset);assert(early.resets==1&&early.positive==12);
    Stats hours;hours.add(100,100,true);hours.add(3700,101,true);assert(hours.positive==1&&!hours.flags);
    hours.add(3760,110,true);assert(hours.positive==1&&(hours.flags&2));
    Stats unordered;unordered.add(100,1);unordered.add(90,2);assert(unordered.flags&1);
    Stats a,b;a.add(1,10);a.add(2,20);b.add(3,30);merge(a,b);assert(std::abs(a.sum/a.count-20)<1e-12);
    return 0;
}
