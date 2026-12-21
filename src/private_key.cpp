#include "point.h"
#include "private_key.h"
#include "secp256k1.h"
#include "s256_point.h"
using namespace secp256k1;

PrivateKey::PrivateKey(uint256_t secret)
    : secret_(secret) {  // point_(secret * generator())
    static const S256Point G(Gx, Gy);

    Point point_ = secret * G;  // What is the point of this? Public key storage?
}

std::string PrivateKey::hex() const {
    std::string s = secret_.str(0, std::ios_base::hex);
    s = std::string(64 - s.size(), '0') + s;

    return s;
}
