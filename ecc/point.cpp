#include "point.h"
#include <cmath>
#include <format>
#include <string>
#include <stdexcept>

Point::Point(std::optional<int> x, std::optional<int> y, int a, int b)
    : x_(x), y_(y), a_(a), b_(b) {
    if (!x_.has_value() && !y_.has_value()) {  // means inf
        return;  // Does this work?
    }

    if (x_.has_value() != y_.has_value()) {
        throw std::invalid_argument("Point must have both coordinates or neither");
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

std::optional<int> Point::x() const {return x_;}  // what to do if x_ is inf? what is the conditional?
std::optional<int> Point::y() const {return y_;}
int Point::a() const {return a_;}
int Point::b() const {return b_;}

std::ostream& operator<<(std::ostream& os, const Point& obj) {
    if (!obj.x().has_value()) {
        os << "Point(Infinity)";
        return os;
    }
    int xv = *obj.x();  // could we drop the function call
    int yv = *obj.y();

    std::string out = std::format("Point({}, {})_{}_{}", xv, yv, obj.a(), obj.b());
    os << out;
    return os; 
}

bool Point::operator==(const Point& other) const {
    if (x_ == other.x_ && y_ == other.y_ && a_ == other.a_ && b_ == other.b_) {
        return true;
    }
    return false;
}

Point Point::operator+(const Point& other) const {
    // Case #0: Coordinates don't belong on the same curve, throws error
    if (a_ != other.a_ || b_ != other.b_) {
        std::string error_msg = "Points are not on the same curve";
        throw std::logic_error(error_msg);
    }

    // Case #1: this point is infinite, other point is returned
    if (!x_.has_value()) {
        return Point(other.x_, other.y_, other.a_, other.b_);
    }

    // Case #2: other point is infinite, this point is returned
    if (!other.x_.has_value()) {
        return Point(x_, y_, a_, b_);
    }

    int xv1 = *x_;
    int xv2 = *other.x_;
    int yv1 = *y_;
    int yv2 = *other.y_;
 
    // Case #3: the perfectly vertical line, point at infinity is returned
    if (xv1 == xv2 && yv1 != yv2) {
        return Point(std::nullopt, std::nullopt, a_, b_);
    }
   
    // Case #4:
    if (x_ != other.x_) {
        int s = (yv2 - yv1) / (xv2 - xv1);
        int x = s * s - xv1 - xv2;
        int y = s * (xv1 - x) - yv1;
        return Point(x, y, a_, b_);
    }

    // Case #5: Vertical tangent
    if (*this == other && yv1 == 0 * xv1) {
        return Point(std::nullopt, std::nullopt, a_, b_);
    }
    
    // Case #6: Coordinates are equivalent
    if (*this == other) {
        int s = (3 * xv1 * xv1 + a_) / (2 * yv1);
        int x = s * s - 2 * xv1;
        int y = s * (xv1 - x) - yv1;
        return Point(x, y, a_, b_);
    }

    return Point(std::nullopt, std::nullopt, 0, 7);  // Fallback (Is this BTC's default values?)
}
