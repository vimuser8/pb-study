#include <catch2/catch_test_macros.hpp>
#include "src/hash.h"
#include "src/s256_point.h"
#include "src/secp256k1.h"
#include "src/signature.h"

#include <iostream>
#include <vector>

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;
using boost::multiprecision::pow;  // mpow for modulo

using namespace secp256k1;

TEST_CASE("Order of G") {
    S256Point G(Gx, Gy);
    REQUIRE((N * G).is_infinity());
}

TEST_CASE("Pubpoint") {
    std::vector<std::vector<uint256_t>> points {
        {
            uint256_t(7),
            uint256_t("0x5cbdf0646e5db4eaa398f365f2ea7a0e3d419b7e0330e39ce92bddedcac4f9bc"),
            uint256_t("0x6aebca40ba255960a3178d6d861a54dba813d0b813fde7b5a5082628087264da")},
        {
            uint256_t(1485),
            uint256_t("0xc982196a7466fbbbb0e27a940b6af926c1a74d5ad07128c82824a11b5398afda"),
            uint256_t("0x7a91f9eae64438afb9ce6448a1c133db2d8fb9254e4546b6f001637d50901f55")},
        {
            pow(uint256_t(2), 128),
            uint256_t("0x8f68b9d2f63b5f339239c1ad981f162ee88c5678723ea3351b7b444c9ec4c0da"),
            uint256_t("0x662a9f2dba063986de1d90c2b6be215dbbea2cfe95510bfdf23cbf79501fff82")},
        {
            pow(uint256_t(2), 240) + pow(uint256_t(2), 31),
            uint256_t("0x9577ff57c8234558f293df502ca4f09cbc65a6572c842b39b366f21717945116"),
            uint256_t("0x10b49c67fa9365ad7b90dab070be339a1daf9052373ec30ffae4f72d5e66d053")}
    };

    S256Point G(Gx, Gy);
    for (std::vector<uint256_t> v : points) {
        S256Point p(v[1], v[2]);
        REQUIRE(v[0] * G == p);
    }
}

TEST_CASE("Verify") {
    S256Point p(
    uint256_t("0x887387e452b8eacc4acfde10d9aaf7f6d9a0f975aabb10d006e4da568744d06c"),
    uint256_t("0x61de6d95231cd89026e286df3b6ae4a894a3378e393e93a0f45b666329a0ae34")
    );

    uint256_t z1("0xec208baa0fc1c19f708a9ca96fdeff3ac3f230bb4a7ba4aede4942ad003c0f60");
    uint256_t r1("0xac8d1c87e51d0d441be8b3dd5b05c8795b48875dffe00b7ffcfac23010d3a395");
    uint256_t s1("0x68342ceff8935ededd102dd876ffd6ba72d6a427a3edb13d26eb0781cb423c4");
    
    REQUIRE(p.verify(z1, Signature(r1, s1)));

    uint256_t z2("0x7c076ff316692a3d7eb3c3bb0f8b1488cf72e1afcd929e29307032997a838a3d");
    uint256_t r2("0xeff69ef2b1bd93a66ed5219add4fb51e11a840f404876325a1e8ffe0529a2c");
    uint256_t s2("0xc7207fee197d27c618aea621406f6bf5ef6fca38681d82b2f06fddbdce6feab6");
    
    REQUIRE(p.verify(z2, Signature(r2, s2)));
}

TEST_CASE("SEC") {
    S256Point G(Gx, Gy);
    std::cout << hex(G.sec()) << std::endl;  // (65 bytes = 130 hex chars)
}

