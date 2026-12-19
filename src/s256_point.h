#pragma once
#include "point.h"
#include "secp256k1.h"

class S256Point : public Point {
public:
    S256Point(const FieldElement& x, const FieldElement& y);
    S256Point(const uint256_t& x, const uint256_t& y);
};

