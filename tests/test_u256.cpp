#include <catch2/catch_test_macros.hpp>
#include "src/secp256k1.h"
#include "src/u256.h"

#include <iostream>
#include <string>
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

/*
TEST_CASE("U256 Addition") {
    U256 x(5);
    U256 y(7);
    REQUIRE((x + y).to_hex() == std::string(63, '0') + "c");

    // c1: first addition wraps
    U256 a({UINT64_MAX, 0, 0, 0});
    REQUIRE((a + U256(1)).to_hex() == std::string(47, '0') + "1" + std::string(16, '0'));

    // c2: carry-in causes the wrap in limb 1
    U256 m({UINT64_MAX, UINT64_MAX, 0, 0});
    REQUIRE((m + U256(1)).to_hex() == std::string(31, '0') + "1" + std::string(32, '0'));

    // carry ripples through every limb and out the top
    U256 all({UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX});
    REQUIRE((all + U256(1)).to_hex() == std::string(64, '0'));
}
*/
// TEST_CASE("U256 secp256k1 Infinity") {}
