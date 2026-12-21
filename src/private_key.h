#pragma once

#include "s256_point.h"
#include <string>
#include <boost/multiprecision/cpp_int.hpp>
#include "secp256k1.h"

using boost::multiprecision::uint256_t;
using namespace secp256k1;

class PrivateKey {
public:
    PrivateKey(uint256_t secret);
    std::string hex() const;
private:
    uint256_t secret_;
};
