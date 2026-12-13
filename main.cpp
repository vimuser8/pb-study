#include <format>
#include <string>
#include <iostream>
#include "src/field_element.h"
#include "src/point.h"

int main() {
    int prime = 223;
    FieldElement a(0, prime);
    FieldElement b(7, prime);
    FieldElement x1(192, prime);
    FieldElement y1(105, prime);

    Point p1(x1, y1, a, b);

    std::cout << 5 * p1 << std::endl;

    return 0;
}
