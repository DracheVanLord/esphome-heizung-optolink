#include "network_write.h"
#include <cassert>
#include <vector>

int main() {
    const uint8_t input[] = {1, 2, 3, 4, 5};
    uint32_t clock = 0;
    auto now = [&] { return clock; };
    auto pause = [&] { ++clock; };
    std::vector<uint8_t> received;
    const size_t complete = writeWithDeadline(input, sizeof(input), 250,
        [&](const uint8_t* p, size_t) -> ptrdiff_t {
            received.push_back(*p); return 1;
        }, now, pause);
    assert(complete == sizeof(input));
    assert(received == std::vector<uint8_t>(input, input + sizeof(input)));
    clock = 0;
    assert(writeWithDeadline(input, sizeof(input), 250,
        [](const uint8_t*, size_t) -> ptrdiff_t { return 0; }, now, pause) == 0);
    assert(clock == 250);
    clock = 0;
    unsigned attempts = 0;
    assert(writeWithDeadline(input, sizeof(input), 3,
        [&](const uint8_t*, size_t) -> ptrdiff_t { return ++attempts % 2 ? 0 : 1; }, now, pause) == 1);
    assert(clock == 3); // Partial progress must not restart the deadline.
    clock = 0;
    assert(writeWithDeadline(input, sizeof(input), 250,
        [](const uint8_t*, size_t) -> ptrdiff_t { return -1; }, now, pause) == 0);
    assert(clock == 0);
    clock = UINT32_MAX - 2;
    assert(writeWithDeadline(input, sizeof(input), 5,
        [](const uint8_t*, size_t) -> ptrdiff_t { return 0; }, now, pause) == 0);
    assert(clock == 2); // millis() wraparound.
}
