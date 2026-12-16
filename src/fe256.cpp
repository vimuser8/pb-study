#include "fe256.h"
#include <stdexcept>

FE256::FE256(U256 num, U256 prime) : num_(num), prime_(prime) {}

// __eq__
bool FE256::operator==(const FE256& other) const {
    U256 nv1 = num_;
    U256 nv2 = other.num_;
    U256 p1 = prime_;
    U256 p2 = other.prime_;

    if (nv1 == nv2 && p1 == p2) {
        return true;
    }

    return false;
}

// __add__
FE256 FE256::operator+(const FE256& other) const {
    if (prime_ != other.prime_) {  // we've defined equalizers for U256
        throw std::invalid_argument("Cannot add two numbers in different fields");
    }

    U256 sum;
    bool carry = num_.add_with_carry(other.num_, sum);
    if (carry || !(sum < prime_)) {
        sum.sub_with_borrow(prime_, sum);
    }

    return FE256(sum, prime_);
}

// __sub__
FE256 FE256::operator-(const FE256& other) const {
    if (prime_ != other.prime_) {
        throw std::invalid_argument("Cannot subtract two numbers in different fields");
    }

    U256 diff;
    bool borrow = num_.sub_with_borrow(other.num_, diff);
    if (borrow) {
        diff.add_with_carry(prime_, diff);
    }
    
    return FE256(diff, prime_);
}

// __mul__
//FE256 FE256::operator*(const FE256& other) const {
//    if (prime_ != other.prime_) {
//        throw std::invalid_argument("Cannot multiply two numbers in different fields");
//    }
//
//    U256 prod;
//    return FE256(sum, prime_)
//}

/*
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
*/
