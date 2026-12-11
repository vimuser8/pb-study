#include "ecc/point.h"
#include <cassert>

void test_eq() {
    Point a(3, -7, 5, 7);
    Point b(18, 77, 5, 7);
    assert(a != b == true);
    assert(a != a == false);
}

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

int main() {
    test_eq();
    test_add();

    return 0;
}
