#pragma once
#include <array>
#include <cstdint>
#include <cstring>

struct SdIdentity {
    std::array<uint8_t, 16> cid{};
    uint32_t sectors = 0;
    bool operator==(const SdIdentity& other) const {
        return sectors == other.sectors && cid == other.cid;
    }
};

// Both stages expire after 90 s. Tickets are replaced after confirmation one
// and consumed before a worker can start, including failed starts.
class SdFormatGuard {
public:
    void prepare(const SdIdentity& card, const char* ticket, uint32_t now) {
        identity = card;
        set(ticket, now, 1);
    }
    bool confirm(const char* ticket, const char* next, uint32_t now) {
        if (!matches(ticket, now, 1)) return false;
        set(next, now, 2);
        return true;
    }
    bool consume(const char* ticket, uint32_t now) {
        if (!matches(ticket, now, 2)) return false;
        clear();
        return true;
    }
    void clear() { stage = 0; token.fill(0); }
    SdIdentity identity;
private:
    unsigned stage = 0;
    uint32_t issuedAt = 0;
    std::array<char, 33> token{};
    void set(const char* ticket, uint32_t now, unsigned nextStage) {
        token.fill(0);
        std::strncpy(token.data(), ticket, token.size() - 1);
        issuedAt = now;
        stage = nextStage;
    }
    bool matches(const char* ticket, uint32_t now, unsigned expected) {
        if (uint32_t(now - issuedAt) >= 90000) { clear(); return false; }
        return stage == expected && std::strlen(ticket) == 32 &&
            std::strcmp(token.data(), ticket) == 0;
    }
};
