#pragma once
#include <array>
#include <cstdint>
#include <string>

class U256 {
public:
    U256(uint64_t v = 0);
    U256(const std::array<uint64_t, 4>& arr);

    bool operator==(const U256& o) const;
    U256 operator+(const U256& o) const;
    std::string to_hex() const;
private:
    std::array<uint64_t, 4> limbs_;
};
