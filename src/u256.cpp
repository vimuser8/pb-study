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

//U256 U256::operator+(const U256& o) const {
//    std::cout << "" << std::endl;    
//}
