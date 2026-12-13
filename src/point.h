#pragma once
#include "field_element.h"
#include <ostream>
#include <optional>

class Point {
public:
    Point(FieldElement fex, FieldElement fey, FieldElement fea, FieldElement feb);
    
    std::optional<int> x() const;
    std::optional<int> y() const;
    std::optional<int> a() const;
    std::optional<int> b() const;
    
    // __eq__
    bool operator==(const Point& other) const;

    // __add__
    Point operator+(const Point& other) const;
    
private:
    FieldElement fex_;
    FieldElement fey_;
    FieldElement fea_;
    FieldElement feb_;
};

// __repr__
std::ostream& operator<<(std::ostream& os, const Point& obj);
