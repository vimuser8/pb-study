#include <iostream>
#include "src/s256_point.cpp"
#include "src/secp256k1.h"
using namespace secp256k1;

int main() {
    S256Point p(Gx, Gy);
    std::cout << p << std::endl;

    return 0;
}

