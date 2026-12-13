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
