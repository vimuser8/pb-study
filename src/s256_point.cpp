#include "s256_point.h"
#include "secp256k1.h"
using namespace secp256k1;

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::export_bits;
using boost::multiprecision::powm;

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
    uint256_t s_inv = powm(sig.s(), N - 2, N);

    uint256_t u = static_cast<uint256_t>((uint512_t(z) * s_inv) % N);  // TODO leverage Boost::powm();
    uint256_t v = static_cast<uint256_t>((uint512_t(sig.r()) * s_inv) % N);

    return ( (u*g_point + v * (*this)).fex().num() == sig.r() );  // TODO fix edge case where num() might not be uint256_t
}

std::vector<uint8_t> S256Point::sec() const {  // This method needs to be tested
    std::vector<uint8_t> x_bytes;  // uint8_t is alias for unsigned char
    std::vector<uint8_t> y_bytes;
    export_bits(fex().num(), std::back_inserter(x_bytes), 8);  // big endian; include false for little.
    export_bits(fey().num(), std::back_inserter(y_bytes), 8);

    std::vector<uint8_t> out;
    out.reserve(65);

    out.push_back(0x04);

    if (x_bytes.size() < 32) {
        const size_t x_pad = 32 - x_bytes.size();
        out.insert(out.end(), x_pad, 0x00);
    }
    out.insert(out.end(), x_bytes.begin(), x_bytes.end());

    if (y_bytes.size() < 32) {
        const size_t y_pad = 32 - y_bytes.size();
        out.insert(out.end(), y_pad, 0x00);
    } 
    out.insert(out.end(), y_bytes.begin(), y_bytes.end());

    return out;
}

