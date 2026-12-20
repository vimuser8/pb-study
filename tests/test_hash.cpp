#include <catch2/catch_test_macros.hpp>
#include <src/hash.h>
#include "src/secp256k1.h"
using namespace secp256k1;

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;
using boost::multiprecision::import_bits;

TEST_CASE("SHA256 Hex") {
    REQUIRE( hex(sha256("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" );
    REQUIRE( hex(hash256("abc")) == "4f8b42c22dd3729b519ba6f68d2da7cc5b2d606d05daed5ad5128cc03e6c6358" );
}

TEST_CASE("SHA256 Importbits ") {
    Bytes32 h = hash256("my message");
    uint256_t e;
    import_bits(e, h.begin(), h.end());
    REQUIRE(e == uint256_t("0x231c6f3d980a6b0fb7152f85cee7eb52bf92433d9919b9c5218cb08e79cce78"));
}
