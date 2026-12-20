#pragma once
#include <ostream>

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;

class Signature {
public:
    Signature(uint256_t r, uint256_t s);
    uint256_t r() const;
    uint256_t s() const;

private:
    uint256_t r_;
    uint256_t s_;
};

std::ostream& operator<<(std::ostream&, const Signature& obj);

