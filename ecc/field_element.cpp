#include "field_element.h"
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

bool FieldElement::operator==(const FieldElement& other) const {
    if (this->num() == other.num() && this->prime() == other.prime()) {
        return true;
    }

    return false;  // equality conditional failure falls back to false.
}

// __add__ 
// FieldElement FieldElement::operator+(const FieldElement& other) const{
//     
// }
