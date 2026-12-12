#pragma once
#include <optional>
#include <ostream>

class FieldElement {
public:
    FieldElement(std::optional<int> num, int prime);

    std::optional<int> num() const;
    int prime() const;

    // __eq__
    bool operator==(const FieldElement& other) const;

    // __add__
    FieldElement operator+(const FieldElement& other) const;

    // __sub__
    FieldElement operator-(const FieldElement& other) const;

    // __mul__
    FieldElement operator*(const FieldElement& other) const;

    // __pow__ operator: this is probably to become a built-in class method like FieldElement.pow()
    FieldElement pow(int exp) const;// this is probably sharing ostream function's fate down below!

    // __truediv__
    FieldElement operator/(const FieldElement& other) const;

private:  // trailing underscore to mean class instance's property?
    std::optional<int> num_;
    int prime_;

};

// __repr__
std::ostream& operator<<(std::ostream& os, const FieldElement& obj);
