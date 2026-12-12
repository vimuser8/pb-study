#include <vector>
#include <catch2/catch_test_macros.hpp>
#include "ecc/field_element.h"
#include "ecc/point.h"

TEST_CASE("ECC OnCurve") {
    int prime = 223;
    FieldElement fea(0, prime);
    FieldElement feb(7, prime);

    std::vector<std::vector<int>> valid_points = {
        {192, 105}, {17, 56}, {1, 193}
    };
    
    std::vector<std::vector<int>> invalid_points = {
        {200, 119}, {42, 99}
    };

    for (std::vector<int> p : valid_points) {
        int x = p[0];
        int y = p[1];

        FieldElement fex(x, prime);
        FieldElement fey(y, prime);
        Point curr_point(fex, fey, fea, feb);
    }

    for (std::vector<int> p : invalid_points) {
        int x = p[0];
        int y = p[1];
    
        FieldElement fex(x, prime);
        FieldElement fey(y, prime);

        REQUIRE_THROWS_AS(Point(fex, fey, fea, feb), std::logic_error);  // TODO change to invalid_argument exc
    }
}

TEST_CASE("ECC Addition") {
    int prime = 223;
    FieldElement a(0, prime);
    FieldElement b(7, prime);

    std::vector<std::vector<int>> additions = {
        {192, 105, 17, 56, 170, 142},
        {47, 71, 117, 141, 60, 139},
        {143, 98, 76, 66, 47, 71},

        // p1 = p2 case
        {192, 105, 192, 105, 49, 71},
        {47, 71, 47, 71, 36, 111}
    };

    for (std::vector<int> v : additions) {
        FieldElement x1(v[0], prime);
        FieldElement y1(v[1], prime);

        FieldElement x2(v[2], prime);
        FieldElement y2(v[3], prime);

        FieldElement x3(v[4], prime);
        FieldElement y3(v[5], prime);

        Point p1(x1, y1, a, b);
        Point p2(x2, y2, a, b);
        Point p3(x3, y3, a, b);

        REQUIRE(p1 + p2 == p3);
    }
}

/*
void test_add() {
    // #0
    Point a(std::nullopt, std::nullopt, 5, 7);
    Point b(2, 5, 5, 7);
    Point c(2, -5, 5, 7);
    
    assert(a + b == b);
    assert(b + a == b);
    assert(b + c == a);

    // #1
    Point d(3, 7, 5, 7);
    Point e(-1, -1, 5, 7);
    assert(d + e == Point(2, -5, 5, 7));

    // #2
    Point f(-1, -1, 5, 7);
    assert(f + f == Point(18, 77, 5, 7));
}
*/
