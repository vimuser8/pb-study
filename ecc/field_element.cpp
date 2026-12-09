#include "field_element.h"
#include <cmath>
#include <format>
#include <stdexcept>
#include <string>

FieldElement::FieldElement(int num, int prime)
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
    os << "FieldElement_" << obj.num() << "(" << obj.prime() << ")";
    return os;
}

// __eq__
bool FieldElement::operator==(const FieldElement& other) const {
    if (this->num() == other.num() && this->prime() == other.prime()) {
        return true;
    }

    return false;  // equality conditional failure falls back to false.
}

// __add__ 
FieldElement FieldElement::operator+(const FieldElement& other) const {
    if (this->prime() != other.prime()) {
        throw std::logic_error("Cannot add two numbers in different fields");
    }

    int num = (this->num() + other.num()) % this->prime();
    return FieldElement(num, this->prime());
}

// __sub__
FieldElement FieldElement::operator-(const FieldElement& other) const {
    if (this->prime() != other.prime()) {
        throw std::logic_error("Cannot subtract two numbers in different fields");
    }

    int p = this->prime();
    int diff = this->num() - other.num();
    int num = ((diff % p) + p) % p;

    return FieldElement(num, this->prime());
}

// __mul__
FieldElement FieldElement::operator*(const FieldElement& other) const {
    if (this->prime() != other.prime()) {
       throw std::logic_error("Cannot multiply two numbers in different fields");
    }

    int num = (this->num() * other.num()) % this->prime();
    return FieldElement(num, this->prime());
}

// __pow__
FieldElement FieldElement::pow(int exp) const {
    int mod = this->prime();
    int base = this->num();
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

    return FieldElement(static_cast<int>(num), this->prime());
}

// __truediv__
FieldElement FieldElement::operator/(const FieldElement& other) const {
    if (this->prime() != other.prime()) {
       throw std::logic_error("Cannot divide two numbers in different fields");
    }
    
    int mod = this->prime();
    int base = other.num() % this->prime();
    int e = this->prime() - 2;
   
    int inv = 1;
    while (e > 0) {
        if (e % 2 == 1) {
            inv = (inv * base) % mod;
        }
        base = (base * base) % mod;
        e /= 2;
    }
    
    int num = static_cast<int>((this->num() * inv) % mod);

    return FieldElement(num, mod);
}
