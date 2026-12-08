#include "ecc/field_element.h"
#include <cassert>

void test_te() {
    FieldElement a(2, 31);
    FieldElement b(2, 31);
    FieldElement c(15, 31);

    assert(a == b);
    assert(a != c == true);  // formerly: true
    assert(a != b == false);
}

int main() {
    test_te();

    return 0;
}
