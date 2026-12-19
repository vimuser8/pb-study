#pragma once
#include <boost/multiprecision/cpp_int.hpp>

namespace secp256k1 {
using boost::multiprecision::uint256_t;

inline const uint256_t P("0xfffffffffffffffffffffffffffffffffffffffffffffffffffffffefffffc2f");
inline const uint256_t N("0xfffffffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd0364141");
inline const uint256_t Gx("0x79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798");
inline const uint256_t Gy("0x483ada7726a3c4655da4fbfc0e1108a8fd17b448a68554199c47d08ffb10d4b8");
}

