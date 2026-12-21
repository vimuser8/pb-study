#include <catch2/catch_test_macros.hpp>
#include "src/private_key.h"

TEST_CASE("Secret Hex") {  // ????
    uint256_t secret = 5000;
    PrivateKey pk(secret);
    std::cout << pk.hex() << std::endl;
}

