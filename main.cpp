#include <iostream>
#include "ecc/field_element.h"

int main() {
    FieldElement fe_x(5, 13);
    FieldElement fe_y(5, 13);
    FieldElement fe_z(3, 13);

    if (fe_x == fe_y) {
        std::cout << "passes #1" << std::endl;
    }
    if (fe_x != fe_z) {
        std::cout << "passes #2" << std::endl;
    }

    return 0;
}
