#include <format>
#include <string>
#include <iostream>
#include "src/field_element.h"
#include "src/point.h"
#include "src/fe256.h"

int main() {
    FE256 a(7, 13);
    FE256 b(9, 13);
    FE256 c(3, 13);

    if (a + b == c) {
        std::cout << "Checks out" << std::endl;
    }
    else {
        std::cout << "Does not" << std::endl;
    }

    return 0;
}
