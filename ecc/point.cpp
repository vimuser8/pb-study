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
    int xv = *obj.x();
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
 
    // Case #3: the perfectly vertical line, point at infinity is returned
    if (x_ == other.x_ && y_ != other.y_) {
        return Point(std::nullopt, std::nullopt, a_, b_);
    }

    // Case #4:
    if (x_ != other.x_) {
        int s = (other.y_ - y_) / (other.x_ - x_);
        int x = s * s - x_ - other.x_;
        int y = s * (x_ - x) - y_;
        return Point(x, y, a, b);
    }

    // Case #5: Vertical tangent
    if (this == other && y_ == 0 * x_) {
        return Point(std::nullopt, std::nullopt, a_, b_);
    }
    
    // Case #6: Coordinates are equivalent
    if (this == other) {
        int s = (3 * x_ * x_ + a_) / (2 * y_);
        int x = s * s - 2 * x_;
        int y = s * (x_ - x) - y_;
        return Point(x, y, x_, y_);
    }

    return Point(std::nullopt, std::nullopt, 0, 7);  // Fallback (Is this BTC's default values?)
}
