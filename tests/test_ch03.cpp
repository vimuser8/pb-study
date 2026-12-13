#include <catch2/catch_test_macros.hpp>
#include "src/field_element.h"
#include <vector>
// Where answers to exercises from chapter 3 are tested.
// y² = x³ + 7 over 223
TEST_CASE("ECC Exercise1") {
    std::vector<std::vector<int>> v = {
        {192, 105, true},
        {17, 56, true},
        {200, 119, false},
        {1, 193, true},
        {42, 99, false}
    };

    int prime = 223;
    for (std::vector<int> vv : v) {
        FieldElement fex(vv[0], prime);
        FieldElement fey(vv[1], prime);
        FieldElement feb(7, prime);

        FieldElement lhs = fey.pow(2);
        FieldElement rhs = fex.pow(3) + feb;
        bool expected = vv[2];

        REQUIRE((lhs == rhs) == expected);
    }
}
