#include <cassert>
#include <cstdio>
#include <string>
#include "heating.h"

uint32_t fakeMillis = 5000;
FakeSerial Serial, Serial2;

HeatingReader request(size_t metric) {
    Serial2.input.clear();
    Serial2.output.clear();
    for (auto& item : heatingMetrics) {
        item.attempted = true;
        item.attemptedAt = fakeMillis;
        item.receivedAt = 0;
        item.value = NAN;
    }
    heatingMetrics[metric].attempted = false;
    HeatingReader reader;
    reader.begin();
    Serial2.input.push_back(0x05);
    reader.tick();
    assert(reader.busy());
    assert(Serial2.output.size() == 1);
    const auto& bytes = Serial2.output[0];
    assert(bytes.size() == 5 && bytes[0] == 0x01 && bytes[1] == 0xF7);
    assert(bytes[2] == uint8_t(heatingMetrics[metric].address >> 8));
    assert(bytes[3] == uint8_t(heatingMetrics[metric].address));
    assert(bytes[4] == heatingMetrics[metric].bytes);
    return reader;
}

void receive(HeatingReader& reader, std::initializer_list<uint8_t> bytes) {
    Serial2.input.insert(Serial2.input.end(), bytes.begin(), bytes.end());
    reader.tick();
    fakeMillis += 41;
    reader.tick();
    assert(!reader.busy());
}

int main() {
    auto identity = request(0);
    receive(identity, {0x20,0x98,0,2});
    assert(identity.responses == 1 && heatingMetrics[0].value == 0x2098);

    auto invalidId = request(0);
    receive(invalidId, {5,5,5,5});
    assert(invalidId.rejected==1 && isnan(heatingMetrics[0].value));
    auto scan = request(0);
    receive(scan,{0x20,0x98,0,2});
    assert(scan.requestCodes());
    fakeMillis+=1000;
    Serial2.input.push_back(5);scan.tick();
    assert((Serial2.output.back()==std::vector<uint8_t>{1,0xf7,0,0xf8,4}));
    Serial2.input.insert(Serial2.input.end(),{0x20,0x98,3,4});scan.tick();fakeMillis+=50;scan.tick();
    assert(!scan.scanActive() && scan.revision==0x0304);
    assert(std::string(scan.scanState)=="unsupported_profile");

    assert(codingProfileMask(0x2098,0x0002)==1);
    assert(codingProfileMask(0x2098,0x0104)==2);
    assert(codingProfileMask(0x2098,0x0105)==4);
    assert(codingProfileMask(0x2098,0x010f)==8);
    assert(codingProfileMask(0x2094,0x0002)==0);
    auto early=request(0);
    receive(early,{0x20,0x98,0,2});
    assert(early.requestCodes());
    fakeMillis+=1000;Serial2.input.push_back(5);early.tick();
    receive(early,{0x20,0x98,0,2});
    assert(early.scanActive() && early.profileMask==1);
    unsigned count=0;
    for(unsigned step=0;early.scanActive() && step<400;++step){
        fakeMillis+=1000;
        for(auto& metric:heatingMetrics){metric.attempted=true;metric.attemptedAt=fakeMillis;}
        const size_t before=Serial2.output.size();
        Serial2.input.push_back(5);early.tick();
        if(Serial2.output.size()==before)continue;
        const auto& command=Serial2.output.back();
        const uint16_t address=(command[2]<<8)|command[3];
        bool documented=false;
        for(const auto& reg:codingRegisters)documented|=reg.address==address && (reg.profiles&1);
        assert(!unusedA1(address));
        assert(documented && command[1]==0xf7);
        if(command[4]==1)receive(early,{2});else receive(early,{2,0});
        ++count;
    }
    assert(!early.scanActive() && count==88);
    assert(std::string(early.scanState)=="complete");
    auto missingIdentity=request(0);
    receive(missingIdentity,{0x20,0x98,0,2});
    assert(missingIdentity.requestCodes());
    unsigned attempts=0;
    for(unsigned step=0;missingIdentity.scanActive() && step<20;++step){
        fakeMillis+=1000;
        for(auto& metric:heatingMetrics){metric.attempted=true;metric.attemptedAt=fakeMillis;}
        size_t before=Serial2.output.size();
        Serial2.input.push_back(5);missingIdentity.tick();
        if(Serial2.output.size()>before){
            ++attempts;fakeMillis+=2001;missingIdentity.tick();
        }
    }
    assert(attempts==3 && !missingIdentity.scanActive());
    assert(std::string(missingIdentity.scanState)=="identity_timeout");

    auto supported=request(0);
    receive(supported,{0x20,0x98,0,2});
    assert(supported.requestCodes());
    auto enq=[&](){fakeMillis+=1100;Serial2.input.push_back(5);supported.tick();};
    enq();
    receive(supported,{0x20,0x98,1,6});
    assert(supported.scanActive() && supported.revision==0x0106);
    enq(); // yield one handshake to routine heating queries
    enq();
    auto command=Serial2.output.back();
    size_t first=0;
    while(first<codingCount && codingRegisters[first].address!=0x37A0)++first;
    assert(first<codingCount);
    assert(command[1]==0xf7 && command[2]==uint8_t(codingRegisters[first].address>>8) &&
           command[3]==uint8_t(codingRegisters[first].address) && command[4]==1);
    receive(supported,{1});
    assert(supported.codes[first].value==1 && supported.codes[first].at!=0);
    fakeMillis+=600001; supported.tick();
    assert(!supported.scanActive());

    auto m2=request(0);
    receive(m2,{0x20,0x98,0,2});
    unsigned skipped=0;
    for(auto& metric:heatingMetrics){
        metric.attemptedAt=fakeMillis;
        metric.attempted=!unusedA1(metric.address);
        if(metric.attempted)continue;
        ++skipped;
    }
    assert(skipped==7);
    fakeMillis+=600;
    Serial2.input.push_back(5);m2.tick();
    assert(m2.busy() && Serial2.output.back()[2]==0x30 && Serial2.output.back()[3]==0);

    receive(m2,{255,255,255,255,255,255,255,255});
    fakeMillis+=600;
    Serial2.input.push_back(5);m2.tick();
    assert(!m2.busy()); // ordinary poll turn, only A1 metrics due

    auto negative = request(1);
    receive(negative, {0xce, 0xff});
    assert(negative.responses == 1 && heatingMetrics[1].value == -5);
    assert(heatingMetrics[1].fresh(fakeMillis));
    assert(!heatingMetrics[1].fresh(fakeMillis + 500000));

    auto binary = request(8);
    receive(binary, {0x05});
    assert(binary.rejected == 1 && isnan(heatingMetrics[8].value));
    assert(binary.lastRejectedMetric == 8 && binary.lastRejectedAt == fakeMillis);

    auto overflow = request(8);
    receive(overflow, {1, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5});
    assert(overflow.rejected == 1 && isnan(heatingMetrics[8].value));

    auto partial = request(1);
    Serial2.input.push_back(1);
    partial.tick();
    assert(partial.busy());
    fakeMillis += 4001;
    partial.tick();
    assert(!partial.busy() && partial.timeouts == 1);
    assert(isnan(heatingMetrics[1].value));

    auto valid = request(8);
    receive(valid, {1});
    assert(valid.responses == 1 && heatingMetrics[8].value == 1);
    auto oilSync=request(22);
    receive(oilSync,{5,5,5,5});
    assert(oilSync.responses==1); // The payload itself is a valid 32-bit counter.
    auto repeatedSync=request(22);
    for(unsigned i=0;i<4;++i){Serial2.input.push_back(5);repeatedSync.tick();fakeMillis+=200;}
    repeatedSync.tick();
    assert(repeatedSync.rejected==1 && isnan(heatingMetrics[22].value));
    std::puts("KW reads, signed values, sync rejection, extra bytes, timeout and freshness passed.");
}
