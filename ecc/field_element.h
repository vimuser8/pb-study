#pragma once
#include <ostream>

class FieldElement {
public:
    FieldElement(int num, int prime);

    int num() const;
    int prime() const;

    // __eq__
    bool operator==(const FieldElement& other) const;

private:  // trailing underscore to mean class instance's property?
    int num_;
    int prime_;

};

// __repr__
std::ostream& operator<<(std::ostream& os, const FieldElement& obj);

// __eq__

// __add__
//FieldElement operator+(const FieldElement& other) const;
