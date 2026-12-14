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
    bool operator<(const U256& o) const;
    bool add_with_carry(const U256& o, U256& out) const;
    bool sub_with_borrow(const U256& o, U256& out) const;
    std::string to_hex() const;
private:
    std::array<uint64_t, 4> limbs_;
};
