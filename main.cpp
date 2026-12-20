#include <format>
#include <iostream>
#include <openssl/rand.h>
#include "src/hash.cpp"
#include "src/s256_point.h"
#include "src/secp256k1.h"
#include <stdexcept>
using namespace secp256k1;

int main() {
    // std::array<uint8_t, 32> key;
    // if (RAND_bytes(key.data(), key.size()) != 1) {
    //     std::runtime_error("RAND_bytes failed");
    // }

    //for (uint8_t b : key) {
    //    std::cout << std::format("{:02x}", static_cast<unsigned>(b));
    //}

    std::cout << hash256("I fucking love programming!") << '\n';

    return 0;
}

