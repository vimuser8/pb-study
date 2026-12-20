#include "s256_point.h"
#include "secp256k1.h"
using namespace secp256k1;

// TODO is it worth it to force Point operations to return this inheritance class as opposed to Point?
S256Point::S256Point(const FieldElement& x, const FieldElement& y)
    : Point(x, y, FieldElement(0, P), FieldElement(7, P)) {}

S256Point::S256Point(const uint256_t& x, const uint256_t& y)
    : Point(
        FieldElement(x, P),
        FieldElement(y, P),
        FieldElement(0, P),
        FieldElement(7, P)
    ) {}

bool S256Point::verify(const uint256_t& z, const Signature& sig) {
    if (this->is_infinity()) {  // is the infinity case handled properly here?
        return false;
    }

    if (sig.r() < 1 || sig.s() < 1) {  // TODO should check whether sig points are within range [1, N-1].
        return false;
    }

    static S256Point g_point(Gx, Gy);
    uint256_t s_inv = inv_mod(sig.s(), N);

    uint256_t u = static_cast<uint256_t>((uint512_t(z) * s_inv) % N);
    uint256_t v = static_cast<uint256_t>((uint512_t(sig.r()) * s_inv) % N);

    return ( (u*g_point + v* (*this)).fex().num() == sig.r() );  // TODO fix edge case where num() might not be uint256_t
}

uint256_t inv_mod(uint256_t a, uint256_t m) {  // Will this return 0 is a == 0 as expected?
    uint256_t m_minus_2 = m - 2;
    uint256_t inv = 1;
    uint256_t a_dummy = a;
    while (m_minus_2 > 0) {  // s_inv = pow(s, N-2, N)
        if (m_minus_2 % 2) {
            inv = static_cast<uint256_t>( (uint512_t(inv) * a_dummy) % m );
        }
        a_dummy = static_cast<uint256_t>( (uint512_t(a_dummy) * a_dummy) % m );
        m_minus_2 /= 2;
    }

    return inv;
}
