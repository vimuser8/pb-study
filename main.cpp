#include <iostream>
#include "ecc/field_element.h"
#include "ecc/point.h"

int main() {
    Point pa(3, -7, 5, 7);
    Point pb(std::nullopt, std::nullopt, 5, 7);
    Point pc = pb + pa;
    std::cout << pc << std::endl;

    return 0;
}
