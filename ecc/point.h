#pragma once
#include "point.h"
#include <ostream>
#include <optional>

class Point {
public:
    Point(std::optional<int> x, std::optional<int>y, int a, int b);
    
private:
    std::optional<int> x_;
    std::optional<int> y_;
    int a_;
    int b_;
};
