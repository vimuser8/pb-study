#include <format>
#include <string>
#include <iostream>
#include "ecc/field_element.h"
#include "ecc/point.h"

int main() {
    FieldElement x(192, 223);
    FieldElement y(105, 223);
    FieldElement a(0, 223);
    FieldElement b(7, 223);

    Point p(x, y, a, b);
    std::cout << p << std::endl;

    return 0;
}
