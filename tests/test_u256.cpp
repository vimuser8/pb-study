#include <catch2/catch_test_macros.hpp>
#include "src/secp256k1.h"
#include "src/u256.h"

#include <iostream>
#include <vector>

TEST_CASE("U256 HexString Conversion") {
    std::vector<std::string> hex_strings = {
        "79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798",
        "483ada7726a3c4655da4fbfc0e1108a8fd17b448a68554199c47d08ffb10d4b8",
        "fffffffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd0364141",
        "fffffffffffffffffffffffffffffffffffffffffffffffffffffffefffffc2f"
    }; 

    U256 gx(GX);
    REQUIRE(gx.to_hex() == hex_strings[0]);

    U256 gy(GY);
    REQUIRE(gy.to_hex() == hex_strings[1]);
    
    U256 n(N);
    REQUIRE(n.to_hex() == hex_strings[2]);

    U256 p(P);
    REQUIRE(p.to_hex() == hex_strings[3]);
}

TEST_CASE("U256 Equality") {
    U256 gx(GX);
    U256 gy(GY);
    U256 n(N);
    U256 p(P);

    REQUIRE((gx == gy) == false);
    REQUIRE((p == p) == true);
    REQUIRE((gy != gx) == true);
    REQUIRE((n != p) == true);
}

// TEST_CASE("U256 secp256k1 Infinity") {}
