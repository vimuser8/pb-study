#include <catch2/catch_test_macros.hpp>
#include "src/field_element.h"
#include "src/point.h"

#include <iostream>
#include <vector>
// Where answers to exercises from chapter 3 are tested.

// For the curve y² = x³ + 7 over F223, find:
TEST_CASE("ECC Exercise1") {
    std::vector<std::vector<int>> values = {
        {192, 105, true},
        {17, 56, true},
        {200, 119, false},
        {1, 193, true},
        {42, 99, false}
    };

    int prime = 223;
    FieldElement feb(7, prime);
    for (std::vector<int> v : values) {
        FieldElement fex(v[0], prime);
        FieldElement fey(v[1], prime);

        FieldElement lhs = fey.pow(2);
        FieldElement rhs = fex.pow(3) + feb;
        bool expected = v[2];

        REQUIRE((lhs == rhs) == expected);
    }
}

// For the curve y² = x³ + 7 over F223, find:
// Ironically this is also an answer to Exercise 3
TEST_CASE("ECC Exercise2") {
    std::vector<std::vector<int>> coords = {
        {170, 142, 60, 139, 220, 181},
        {47, 71, 17, 56, 215, 68},
        {143, 98, 76, 66, 47, 71}
    };

    int prime = 223;
    FieldElement fea(0, prime);
    FieldElement feb(7, prime);
    for (std::vector<int> c : coords) {
        FieldElement fex1(c[0], prime);
        FieldElement fey1(c[1], prime);
        FieldElement fex2(c[2], prime);
        FieldElement fey2(c[3], prime);

        Point p1(fex1, fey1, fea, feb);
        Point p2(fex2, fey2, fea, feb);

        FieldElement fex3(c[4], prime);
        FieldElement fey3(c[5], prime);
        Point p3(fex3, fey3, fea, feb);

        REQUIRE(p1 + p2 == p3);
    }
}

// For the curve y2 = x3 + 7 over F223, find:
TEST_CASE("ECC Exercise 4") {
    std::vector<std::vector<int>> values {
        {2, 192, 105, 49, 71},
        {2, 143, 98, 64, 168},
        {2, 47, 71, 36, 111},
        {4, 47, 71, 194, 51},
        {8, 47, 71, 116, 55},
    };

    int prime = 223;
    FieldElement fea(0, prime);
    FieldElement feb(7, prime);
    for (std::vector<int> v : values) {
        int k = v[0];
        FieldElement fex(v[1], prime);
        FieldElement fey(v[2], prime);
        
        Point p(fex, fey, fea, feb);

        FieldElement rfex(v[3], prime);
        FieldElement rfey(v[4], prime);
        Point r(rfex, rfey, fea, feb);

        REQUIRE(k * p == r);
    }

    FieldElement fex(47, prime);
    FieldElement fey(71, prime);
    Point p(fex, fey, fea, feb);
    REQUIRE(21 * p == Point::infinity(fea, feb));
}
