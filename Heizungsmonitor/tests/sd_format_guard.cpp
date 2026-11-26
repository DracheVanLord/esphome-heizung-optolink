#include <cassert>
#include <iostream>
#include "sd_format_guard.h"

int main() {
    constexpr auto first = "0123456789abcdef0123456789abcdef";
    constexpr auto second = "fedcba9876543210fedcba9876543210";
    SdIdentity card;
    card.sectors = 62500000;
    card.cid[9] = 42;
    SdFormatGuard guard;
    assert(!guard.consume(second, 1));
    guard.prepare(card, first, 100);
    assert(!guard.consume(first, 101)); // cannot skip confirmation one
    assert(!guard.confirm("wrong", second, 101));
    assert(guard.confirm(first, second, 102));
    assert(!guard.consume(first, 103)); // old ticket cannot format
    assert(!guard.confirm(first, second, 104)); // stage one cannot replay
    assert(guard.consume(second, 105));
    assert(guard.identity == card);
    assert(!guard.consume(second, 106)); // final ticket is single use
    guard.prepare(card, first, 1000);
    assert(!guard.confirm(first, second, 91000));
    guard.prepare(card, first, 1000);
    assert(guard.confirm(first, second, 1100));
    assert(!guard.consume(second, 91100));
    guard.prepare(card, first, UINT32_MAX - 1000);
    assert(guard.confirm(first, second, 50)); // rollover-safe expiry
    assert(guard.consume(second, 51));
    guard.prepare(card, first, 100);
    guard.clear();
    assert(!guard.confirm(first, second, 101));
    auto swapped = card;
    swapped.cid[9] = 43;
    assert(!(swapped == card));
    swapped = card;
    --swapped.sectors;
    assert(!(swapped == card));
    guard.prepare(card, first, 100);
    guard.prepare(swapped, second, 101);
    assert(!guard.confirm(first, second, 102)); // new request invalidates old
    std::cout << "SD confirmation guard passed\n";
}
