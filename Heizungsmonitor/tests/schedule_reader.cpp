#include <cassert>
#include <cstdio>
#include "heating.h"
uint32_t fakeMillis=5000;
FakeSerial Serial,Serial2;
int main(){
    HeatingReader reader;
    assert(!reader.requestSchedules()); // unidentified must never read guessed plans
    reader.profileMask=1;reader.device=0x2098;reader.revision=2;
    for(auto& m:heatingMetrics){m.attempted=true;m.receivedAt=m.attemptedAt=fakeMillis;}
    assert(reader.requestSchedules());assert(!reader.requestCodes());
    const uint8_t raw[8]={0x2b,0x40,0x78,0xab,255,255,255,255};
    for(unsigned i=7;i<28;++i){
        unsigned spins=0;
        while(!reader.busy() && spins++<4){for(auto& m:heatingMetrics)m.receivedAt=m.attemptedAt=fakeMillis;fakeMillis+=600;Serial2.input.push_back(5);reader.tick();}
        assert(reader.busy());assert(Serial2.output.back().size()==5);
        const uint16_t address=scheduleAddress(i/7,i%7);
        const auto& sent=Serial2.output.back();assert(sent[1]==0xf7 && sent[2]==address>>8 && sent[3]==(address&255) && sent[4]==8);
        Serial2.input.insert(Serial2.input.end(),raw,raw+8);reader.tick();fakeMillis+=41;reader.tick();
        assert(reader.schedules[i].at==fakeMillis && !reader.schedules[i].error);
        assert(!memcmp(reader.schedules[i].bytes,raw,8));
    }
    assert(!reader.schedulesActive());assert(reader.requestSchedules());
    fakeMillis+=600;Serial2.input.push_back(5);reader.tick();fakeMillis+=4001;reader.tick();
    for(unsigned i=0;i<7;++i)assert(!reader.schedules[i].at && !reader.schedules[i].error);
    assert(reader.schedules[7].error);assert(!reader.busy());
    reader.profileMask=0;reader.tick();assert(!reader.schedulesActive());
    puts("All 21 weekly addresses, unused A1 slots, profile gate, scan exclusion and timeout passed.");
}
