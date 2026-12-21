#pragma once
#include "point.h"
#include "secp256k1.h"
#include "signature.h"
#include <boost/multiprecision/cpp_int.hpp>

class S256Point : public Point {
public:
    S256Point(const FieldElement& x, const FieldElement& y);
    S256Point(const uint256_t& x, const uint256_t& y);

    bool verify(const uint256_t& z, const Signature& sig);
    std::vector<uint8_t> sec() const;
};

