#include <format>
#include <string>
#include <iostream>
#include "ecc/field_element.h"
#include "ecc/point.h"

int main() {
    int prime = 223;
    // Case #1: (192, 105) 
    // left-hand
    FieldElement y0(105, prime);
    FieldElement x0(192, prime);

    FieldElement lhs = y0.pow(2);

    int m = 192*192*192;
    m += 7;
    int rhs = m % prime;
    
    std::cout << lhs.num() << " " << rhs << std::endl;

    return 0;
}
