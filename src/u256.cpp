#include "u256.h"
#include <format>
#include <iostream>
#include <ostream>

U256::U256(uint64_t v) : limbs_{v, 0, 0, 0} {}  // our single 64 integer initializer

U256::U256(const std::array<uint64_t, 4>& v) : limbs_(v) {}

std::string U256::to_hex() const {
    std::string out;
    for (int i = 3; i >= 0; --i) {
        out += std::format("{:016x}", limbs_[i]);
    }
    return out;
}

bool U256::operator==(const U256& o) const {return limbs_ == o.limbs_;}

U256 U256::operator+(const U256& o) const {
    U256 r;
    uint64_t carry = 0;
    for (int i = 0; i < 4; ++i) {
        uint64_t s1 = limbs_[i] + o.limbs_[i];
        uint64_t c1 = s1 < limbs_[i];  // first addition wrapped
        uint64_t s2 = s1 + carry;
        uint64_t c2 = s2 < s1;  // adding the carry wrapped
        r.limbs_[i] = s2;
        carry = c1 | c2;
    }
    return r;  // final carry is discarded (this is just for tests for now)
}
