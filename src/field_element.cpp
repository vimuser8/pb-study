#include "field_element.h"
#include <cmath>
#include <format>
#include <stdexcept>
#include <string>

FieldElement::FieldElement(uint256_t num, uint256_t prime)  // a prime is always a prime.
    : num_(num), prime_(prime) {

    if (num >= prime || num < 0) {
        std::string error_msg = std::format("Num {} not in field range 0 to {}", num.str(), (prime-1).str());
        throw std::invalid_argument(error_msg);
    }
}

uint256_t FieldElement::num() const {return num_;}
uint256_t FieldElement::prime() const {return prime_;}

// __repr__
std::ostream& operator<<(std::ostream& os, const FieldElement& field_element_obj) {
    os << "FieldElement_" << field_element_obj.num().str() << "(" << field_element_obj.prime().str() << ")";
    return os;
}

// __eq__
bool FieldElement::operator==(const FieldElement& o) const {
    if (num_ == o.num_ && prime_ == o.prime_) {
        return true;
    }

    return false;
}

// __add__
FieldElement FieldElement::operator+(const FieldElement& o) const {
    uint256_t p1 = prime_;
    uint256_t p2 = o.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot add two numbers in different fields");
    }

    uint256_t nv1 = num_;
    uint256_t nv2 = o.num_;
    uint256_t num = (nv1 >= p1 - nv2) ? nv1 - (p1 - nv2) : nv1 + nv2;
    return FieldElement(num, p1);
}

// __sub__
FieldElement FieldElement::operator-(const FieldElement& o) const {
    uint256_t p1 = prime_;
    uint256_t p2 = o.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot subtract two numbers in different fields");
    }

    uint256_t nv1 = num_;
    uint256_t nv2 = o.num_;
    uint256_t diff = nv1 - nv2;
    uint256_t num = (nv1 >= nv2) ? nv1 - nv2 : p1 - (nv2 - nv1);  // replaces ((diff%p1)+p1)%p1

    return FieldElement(num, p1);
}

// __mul__
FieldElement FieldElement::operator*(const FieldElement& o) const {
    uint256_t p1 = prime_;
    uint256_t p2 = o.prime_;
    if (p1 != p2) {
        throw std::invalid_argument("Cannot multiply two numbers in different fields");
    }
    
    uint256_t nv1 = num_;
    uint256_t nv2 = o.num_;
    uint256_t num = static_cast<uint256_t>((uint512_t(nv1) * nv2) % p1);
    
    return FieldElement(num, p1);
}

// __pow__(uint256_t)
FieldElement FieldElement::pow(uint256_t& exp) const {  // this might require a second parameter for modulo
    uint256_t mod = prime_;
    uint256_t base = num_;

    uint256_t e = exp;
    uint256_t num = 1;
    while (e > 0) {
        if (e % 2 == 1) {
            num = static_cast<uint256_t>( (uint512_t(num) * base) % mod );
        }
        base = static_cast<uint256_t>( (uint512_t(base) * base) % mod );
        e /= 2;
    }

    return FieldElement(num, prime_);
}

// __pow__(int)
FieldElement FieldElement::pow(int exp) const {  // int exp might cause an overflow problem in the future
    uint256_t e;
    if (exp < 0) {
        uint256_t m = prime_ - 1;
        unsigned mag = 0u - static_cast<unsigned>(exp);
        e = (m - (mag % m)) % m;
    } else {
        e = exp;
    }
    
    return this->pow(e);
}

// __truediv__
FieldElement FieldElement::operator/(const FieldElement& o) const {
    if (o.num_ == 0) {
        throw std::invalid_argument("Can't divide by zero");
    }

    if (prime_ != o.prime_) {
        throw std::invalid_argument("Cannot divide two numbers in different fields");
    }

    uint256_t p1 = prime_;
    uint256_t p2 = o.prime_;
    uint256_t nv1 = num_;
    uint256_t nv2 = o.num_;

    uint256_t mod = p1;
    uint256_t base = nv2 % p1;
    uint256_t e = p1 - 2;

    uint256_t inv = 1;
    while (e > 0) {  // TODO this becomes a function in itself btw "inv"
        if (e % 2 == 1) {
            inv = static_cast<uint256_t>((uint512_t(inv) * base) % mod);
        }
        base = static_cast<uint256_t>((uint512_t(base) * base) % mod);
        e /= 2;
    }
    
    uint256_t num = static_cast<uint256_t>((uint512_t(nv1) * inv) % mod);

    return FieldElement(num, p1);
}

