#include <catch2/catch_test_macros.hpp>
#include "src/field_element.h"
#include "src/point.h"
#include "src/secp256k1.h"
using namespace secp256k1;

TEST_CASE("Test OnCurve") {
    FieldElement gx_fe(Gx, P);
    FieldElement gy_fe(Gy, P);
    FieldElement b_fe(7, P);

    REQUIRE((gy_fe.pow(2) == (gx_fe.pow(3) + b_fe)) == true);
}

TEST_CASE("Test Has Order N") {
    FieldElement gx_fe(Gx, P);
    FieldElement gy_fe(Gy, P);
    FieldElement a_fe(0, P);
    FieldElement b_fe(7, P);

    Point G = Point(gx_fe, gy_fe, a_fe, b_fe);
    REQUIRE((N*G).is_infinity() == true);
}
