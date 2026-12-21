#include "archive_core.h"
#include <cassert>
#include <cmath>

using namespace archive_view;
int main(){
    const FinishedIndex finished{86400,500,1000000};
    assert(finished.usable(86400,500,520,45999999));
    assert(!finished.usable(86400,500,520,46000000));
    assert(!finished.usable(86400,500,499,1000001));
    assert(!finished.usable(172800,500,520,1000001));
    assert(!finished.usable(86400,480,520,1000001));
    uint32_t epoch=0,uptime=0;
    assert(parseBootAnchor("{\"utc_epoch_s\":1796169600,\"uptime_s\":0}",epoch,uptime));
    assert(epoch==1796169600&&uptime==0);
    assert(parseBootAnchor("{\"uptime_s\" \n : 3601 , \"utc_epoch_s\": 1796169600 }",epoch,uptime));
    assert(epoch-uptime==1796165999);
    const char* invalid[]={"{}","{\"utc_epoch_s\":1796169600}",
        "{\"utc_epoch_s\":1796169600,\"uptime_s\":-1}",
        "{\"utc_epoch_s\":4294967296,\"uptime_s\":1}",
        "{\"utc_epoch_s\":999999999999999999999999,\"uptime_s\":1}",
        "{\"utc_epoch_s\":1704067199,\"uptime_s\":0}",
        "{\"utc_epoch_s\":1704067200,\"uptime_s\":1}",
        "{\"utc_epoch_s\":1796169600,\"uptime_s\":1796169600}",
        "{\"utc_epoch_s\":1796169600.5,\"uptime_s\":0}",
        "{\"utc_epoch_s\":1796169600,\"uptime_s\":1x}"};
    for(auto text:invalid)assert(!parseBootAnchor(text,epoch,uptime));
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
    CounterHour<8> batch;
    batch.add({200,4,0,0});batch.add({100,10,0,0});batch.add({150,13,0,0});
    batch.add({200,2,0,0});batch.add({250,5,0,0});
    auto chronological=batch.finish(false);
    assert(chronological.count==4&&chronological.first==10&&chronological.last==5);
    assert(chronological.positive==6&&chronological.resets==1&&!chronological.flags);
    CounterHour<1> dense;dense.add({100,1,0,0});dense.add({200,2,0,0});
    assert(dense.finish(false).flags&1);
    CounterHour<4> runtimeBatch;runtimeBatch.add({3700,101,0,0});runtimeBatch.add({100,100,0,0});runtimeBatch.add({3760,110,0,0});
    auto checked=runtimeBatch.finish(true);assert(checked.positive==1&&(checked.flags&2));
    CounterHour<2> following;following.add({4000,102,0,0});following.add({5000,103,0,0});
    auto followingStats=following.finish(false);Stats joined;
    merge(joined,chronological);merge(joined,followingStats);
    assert(joined.positive==104&&joined.resets==1);
    // Day parts reconstructed from hourly sufficient statistics retain the
    // weighted mean and chronological counter growth, including 22/23 UTC.
    Stats hourly[24]{},direct[3]{},rebuilt[3]{};
    for(unsigned hour=0;hour<24;++hour)for(unsigned n=0;n<hour%4+1;++n){
        const uint32_t t=1796169600+hour*3600+n*60;
        const float value=100+hour+n*.1f;
        hourly[hour].add(t,value);direct[hour<22?0:hour-21].add(t,value);
    }
    for(unsigned hour=0;hour<24;++hour)merge(rebuilt[hour<22?0:hour-21],hourly[hour]);
    for(unsigned part=0;part<3;++part){
        assert(rebuilt[part].count==direct[part].count&&rebuilt[part].sum==direct[part].sum);
        assert(rebuilt[part].firstAt==direct[part].firstAt&&rebuilt[part].lastAt==direct[part].lastAt);
        assert(rebuilt[part].positive==direct[part].positive&&rebuilt[part].resets==direct[part].resets);
        assert(rebuilt[part].minimum==direct[part].minimum&&rebuilt[part].maximum==direct[part].maximum);
    }
    return 0;
}
