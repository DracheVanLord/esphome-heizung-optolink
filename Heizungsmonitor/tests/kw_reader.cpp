#include <cassert>
#include <cstdio>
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
    receive(identity, {0x20, 0x98});
    assert(identity.responses == 1 && heatingMetrics[0].value == 0x2098);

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
    std::puts("KW reads, signed values, sync rejection, extra bytes, timeout and freshness passed.");
}
