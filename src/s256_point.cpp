#include "s256_point.h"
#include "secp256k1.h"
using namespace secp256k1;

S256Point::S256Point(const FieldElement& x, const FieldElement& y)
    : Point(x, y, FieldElement(0, P), FieldElement(7, P)) {}

S256Point::S256Point(const uint256_t& x, const uint256_t& y)
    : Point(
        FieldElement(x, P),
        FieldElement(y, P),
        FieldElement(0, P),
        FieldElement(7, P)
    ) {}

