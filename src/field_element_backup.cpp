#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;

#include "field_element.h"
#include <cmath>
#include <format>
#include <stdexcept>
#include <string>

FieldElement::FieldElement(int num, int prime)  // a prime is always a prime.
    : num_(num), prime_(prime) {

    if (num >= prime || num < 0) {
        std::string error_msg = std::format("Num {} not in field range 0 to {}", num, prime-1);
        throw std::invalid_argument(error_msg);
    }
}

int FieldElement::num() const {return num_;}
int FieldElement::prime() const {return prime_;}

// __repr__
std::ostream& operator<<(std::ostream& os, const FieldElement& obj) {
    os << "FieldElement_" << obj.num() << "(" << obj.prime() << ")";  // assumes num has value
    return os;
}

// __eq__
bool FieldElement::operator==(const FieldElement& other) const {
    int nv1 = num_;
    int nv2 = other.num_;
    
    if (nv1 == nv2 && prime_ == other.prime_) {
        return true;
    }

    return false;  // equality conditional failure falls back to false.
}

// __add__
FieldElement FieldElement::operator+(const FieldElement& other) const {
    int p1 = prime_;
    int p2 = other.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot add two numbers in different fields");
    }

    int nv1 = num_;
    int nv2 = other.num_;

    int num = (nv1 + nv2) % p1;
    return FieldElement(num, p1);
}

// __sub__
FieldElement FieldElement::operator-(const FieldElement& other) const {
    int p1 = prime_;
    int p2 = other.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot subtract two numbers in different fields");
    }

    int nv1 = num_;
    int nv2 = other.num_;
    int diff = nv1 - nv2;
    int num = ((diff % p1) + p1) % p1;

    return FieldElement(num, p1);
}

// __mul__
FieldElement FieldElement::operator*(const FieldElement& other) const {
    int p1 = prime_;
    int p2 = other.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot multiply two numbers in different fields");
    }
    
    int nv1 = num_;
    int nv2 = other.num_;
    int num = (nv1 * nv2) % p1;
    
    return FieldElement(num, p1);
}

// __pow__
FieldElement FieldElement::pow(int exp) const {
    int mod = prime_;
    int base = num_;
    int e = exp;

    if (e < 0) {
        int m = mod - 1;
        e = ((e % m) + m) % m;
    }
    
    int num = 1;
    while (e > 0) {
        if (e % 2 == 1) {
            num = (num * base) % mod;
        }
        base = (base * base) % mod;
        e /= 2;
    }

    return FieldElement(static_cast<int>(num), prime_);
}

// __truediv__
FieldElement FieldElement::operator/(const FieldElement& other) const {
    int p1 = prime_;
    int p2 = other.prime_;
    int nv1 = num_;
    int nv2 = other.num_;

    if (p1 != p2) {
        throw std::invalid_argument("Cannot divide two numbers in different fields");
    }

    int mod = p1;
    int base = nv2 % p1;
    int e = p1 - 2;

    int inv = 1;
    while (e > 0) {
        if (e % 2 == 1) {
            inv = (inv * base)  % mod;
        }
        base = (base * base) % mod;
        e /= 2;
    }
    
    int num = static_cast<int>((nv1 * inv) % mod);

    return FieldElement(num, p1);
}
