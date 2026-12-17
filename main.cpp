#include <iostream>
#include "src/field_element.cpp"

int main() {
    // std::cout << uint256_t("0x79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798") << std::endl;
    FieldElement a(7, 13);
    std::cout << (a == a) << std::endl;

    return 0;
}
