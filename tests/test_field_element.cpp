#include <catch2/catch_test_macros.hpp>
#include "src/field_element.h"

TEST_CASE("FieldElement Equality") {
    FieldElement a(2, 31);
    FieldElement b(2, 31);
    FieldElement c(15, 31);

    REQUIRE(a == b);
    REQUIRE(a != c);
    REQUIRE_FALSE(a != b);
}

TEST_CASE("FieldElement Addition") {
    // Small field, no carry involved: 7 + 9 = 16, and 16 mod 13 = 3
    REQUIRE(FieldElement(2, 31) + FieldElement(15, 31) == FieldElement(17, 31));
    REQUIRE(FieldElement(17, 31) + FieldElement(21, 31) == FieldElement(7, 31));
}

TEST_CASE("FieldElement Subtraction") {
    REQUIRE(FieldElement(29, 31) - FieldElement(4, 31) == FieldElement(25, 31));
    REQUIRE(FieldElement(15, 31) - FieldElement(30, 31) == FieldElement(16, 31));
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
