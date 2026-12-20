#include <openssl/evp.h>
#include <span>
#include <string>
#include <stdexcept>
#include <vector>

using Bytes32 = std::array<uint8_t, 32>;

Bytes32 sha256(std::span<const uint8_t> data) {
    Bytes32 out;
    unsigned int len = 0;
    if (EVP_Digest(data.data(), data.size(), out.data(), &len,
                   EVP_sha256(), nullptr) != 1)
        throw std::runtime_error("EVP_Digest failed");
    return out; 
}

Bytes32 sha256(const std::string& s) {
    return sha256(std::vector<uint8_t>(s.begin(), s.end()));
}

Bytes32 hash256(std::span<const uint8_t> data) {
    return sha256(sha256(data));
}

Bytes32 hash256(const std::string& s) {
    return sha256(sha256(s));
}

std::string hex(std::span<const uint8_t> b) {
    static const char* d = "0123456789abcdef";
    std::string s;
    s.reserve(b.size() * 2);
    for (uint8_t x : b) { s += d[x >> 4]; s += d[x & 15]; }
    return s;
}

std::ostream& operator<<(std::ostream& os, const Bytes32& b) {
    return os << hex(b);
}
