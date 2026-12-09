#include "ecc/field_element.h"
#include <cassert>

void test_te() {
    FieldElement a(2, 31);
    FieldElement b(2, 31);
    FieldElement c(15, 31);

    assert(a == b);
    assert(a != c == true);
    assert(a != b == false);
}

void test_add() {
    FieldElement a(2, 31);
    FieldElement b(15, 31);
    assert(a + b == FieldElement(17, 31));

    FieldElement c(17, 31);
    FieldElement d(21, 31);
    assert(c + d == FieldElement(7, 31));
}

void test_sub() {
    FieldElement a(29, 31);
    FieldElement b(4, 31);
    assert(a - b == FieldElement(25, 31));

    FieldElement c(15, 31);
    FieldElement d(30, 31);
    assert(c - d == FieldElement(16, 31));
}

void test_mul() {
    FieldElement a(24, 31);
    FieldElement b(19, 31);
    assert(a * b == FieldElement(22, 31));
}

void test_pow() {
    FieldElement a(17, 31);
    assert(a.pow(3) == FieldElement(15, 31));

    FieldElement b(5, 31);
    FieldElement c(18, 31);
    assert(b.pow(5) * c == FieldElement(16, 31));
}

void test_div() {
    FieldElement a(3, 31);
    FieldElement b(24, 31);
    assert(a / b == FieldElement(4, 31));

    FieldElement c(17, 31);
    assert(c.pow(-3) == FieldElement(29, 31));

    FieldElement d(4, 31);
    FieldElement e(11, 31);
    assert(d.pow(-4) * e == FieldElement(13, 31));
}

int main() {
    test_te();
    test_add();
    test_sub();
    test_mul();
    test_pow();
    test_div();

    return 0;
}
