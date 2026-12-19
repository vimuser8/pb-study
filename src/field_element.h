#pragma once
#include <ostream>

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;
using boost::multiprecision::uint512_t;

class FieldElement {
public:
    FieldElement(uint256_t num, uint256_t prime);

    uint256_t num() const;
    uint256_t prime() const;

    // __eq__
    bool operator==(const FieldElement& o) const;

    // __add__
    FieldElement operator+(const FieldElement& o) const;

    // __sub__
    FieldElement operator-(const FieldElement& o) const;

    // __mul__
    FieldElement operator*(const FieldElement& o) const;

    // __pow__ operator: this is probably to become a built-in class method like FieldElement.pow()
    FieldElement pow(uint256_t& exp) const;
    FieldElement pow(int exp) const;// this is probably sharing ostream function's fate down below!

    // __truediv__
    FieldElement operator/(const FieldElement& o) const;

private:  // trailing underscore to mean class instance's property?
    uint256_t num_;
    uint256_t prime_;
};

// __repr__
std::ostream& operator<<(std::ostream& os, const FieldElement& obj);

