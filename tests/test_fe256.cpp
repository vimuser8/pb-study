#include <catch2/catch_test_macros.hpp>
#include "src/fe256.h"

TEST_CASE("FE256 Equality") {
    FE256 a(2, 31);
    FE256 b(2, 31);
    FE256 c(15, 31);

    REQUIRE(a == b);
    REQUIRE(a != c);
    REQUIRE_FALSE(a != b);
}

TEST_CASE("FE256 Addition") {
    // Small field, no carry involved: 7 + 9 = 16, and 16 mod 13 = 3
    FE256 a(2, 31);
    FE256 b(15, 31);
    REQUIRE(a + b == FE256(17, 31));

    FE256 c(17, 31);
    FE256 d(21, 31);
    REQUIRE(c + d == FE256(7, 31));

    // Near p, the sum overflows 256 bits (the carry case)o
    U256 p({0xfffffffefffffc2f, UINT64_MAX, UINT64_MAX, UINT64_MAX});
    U256 p_minus_1({0xfffffffefffffc2e, UINT64_MAX, UINT64_MAX, UINT64_MAX});
    U256 p_minus_2({0xfffffffefffffc2d, UINT64_MAX, UINT64_MAX, UINT64_MAX});

    FE256 e(p_minus_1, p);

    // (p-1) + (p-1) = 2p - 2, which mod p is p - 2
    REQUIRE(e + e == FE256(p_minus_2, p));
    
    // (p-1) + 1 = p, which mod p is 0
    REQUIRE(e + FE256(1, p) == FE256(0, p));
}

/*
TEST_CASE("FieldElement Addition") {
    FieldElement a(2, 31);
    FieldElement b(15, 31);
    REQUIRE(a + b == FieldElement(17, 31));

    FieldElement c(17, 31);
    FieldElement d(21, 31);
    REQUIRE(c + d == FieldElement(7, 31));
}

TEST_CASE("FieldElement Subtraction") {
    FieldElement a(29, 31);
    FieldElement b(4, 31);
    REQUIRE(a - b == FieldElement(25, 31));

    FieldElement c(15, 31);
    FieldElement d(30, 31);
    REQUIRE(c - d == FieldElement(16, 31));
}

TEST_CASE("FieldElement Multiplication") {
    FieldElement a(24, 31);
    FieldElement b(19, 31);
    REQUIRE(a * b == FieldElement(22, 31));

}

TEST_CASE("FieldElement Power") {
    FieldElement a(17, 31);
    REQUIRE(a.pow(3) == FieldElement(15, 31));

    FieldElement b(5, 31);
    FieldElement c(18, 31);
    REQUIRE(b.pow(5) * c == FieldElement(16, 31));
}

TEST_CASE("FieldElement Division") {
    FieldElement a(3, 31);
    FieldElement b(24, 31);
    REQUIRE(a / b == FieldElement(4, 31));

    FieldElement c(17, 31);
    REQUIRE(c.pow(-3) == FieldElement(29, 31));

    FieldElement d(4, 31);
    FieldElement e(11, 31);
    REQUIRE(d.pow(-4) * e == FieldElement(13, 31));
}
*/
