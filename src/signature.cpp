#include "secp256k1.h"
#include "signature.h"
#include <format>
#include <stdexcept>
#include <string>

Signature::Signature(uint256_t r, uint256_t s)
    : r_(r), s_(s) {}

std::ostream& operator<<(std::ostream& os, const Signature& signature_obj) {
    std::string out = std::format("Signature({},{})", signature_obj.r().str(), signature_obj.s().str());
    os << out;
    return os; 
}

uint256_t Signature::r() const {return r_;}
uint256_t Signature::s() const {return s_;}


