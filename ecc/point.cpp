#include "point.h"
#include <cmath>
#include <format>
#include <optional>

Point::Point(std::optional<int> x, std::optional<int> y, int a, int b)
    : x_(x), y_(y), a_(a), b_(b) {
    if (!x_.has_value() && !y_.has_value()) {  // means inf
        return;  // Does this work?
    }

    int xv = *x_;
    int yv = *y_;

    int lhs = yv * yv;
    int x_cubed = xv * xv * xv;
    int rhs = x_cubed + a_ * xv + b_;

    if (lhs != rhs) {
        std::string error_msg = std::format("({}, {}) is not on the curve", xv, yv);
        throw std::logic_error(error_msg);
    }
}
