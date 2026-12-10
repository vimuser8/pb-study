#pragma once
#include "point.h"
#include <ostream>
#include <optional>

class Point {
public:
    Point(std::optional<int> x, std::optional<int>y, int a, int b);
    
    std::optional<int> x() const;  // std::optional<FieldElement>
    std::optional<int> y() const;
    int a() const;
    int b() const;
    
    // __eq__
    bool operator==(const Point& other) const;

    // __add__
    Point operator+(const Point& other) const;
    
private:
    std::optional<int> x_;
    std::optional<int> y_;
    int a_;
    int b_;
};

// __repr__
std::ostream& operator<<(std::ostream& os, const Point& obj);
