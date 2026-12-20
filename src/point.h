#pragma once
#include "field_element.h"
#include <ostream>

#include <boost/multiprecision/cpp_int.hpp>
using boost::multiprecision::uint256_t;

class Point {
public:
    Point(FieldElement fex, FieldElement fey, FieldElement fea, FieldElement feb);
    static Point infinity(FieldElement a, FieldElement b);

    FieldElement fex() const;
    FieldElement fey() const;
    FieldElement fea() const;
    FieldElement feb() const;
    bool is_infinity() const;
    
    // __eq__
    bool operator==(const Point& o) const;

    // __add__
    Point operator+(const Point& o) const;
    
private:
    Point(FieldElement fea, FieldElement feb);  // builds infinity

    FieldElement fex_;
    FieldElement fey_;
    FieldElement fea_;
    FieldElement feb_;
    bool infinity_;
};

// __repr__
std::ostream& operator<<(std::ostream& os, const Point& obj);

// __rmul__
Point operator*(uint256_t n, const Point& p);

