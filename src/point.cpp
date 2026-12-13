#include "point.h"
#include <cmath>
#include <format>
#include <string>
#include <stdexcept>
#include <iostream>

Point::Point(FieldElement fex, FieldElement fey, FieldElement fea, FieldElement feb)
    : fex_(fex), fey_(fey), fea_(fea), feb_(feb), infinity_(false) {
    FieldElement lhs = fey.pow(2);
    FieldElement rhs = fex.pow(3) + fea * fex + feb;

    if (lhs != rhs) {
        std::string error_msg = std::format("({}, {}) is not on the curve", fex.num(), fey.num());
        throw std::invalid_argument(error_msg);
    }
}

Point::Point(FieldElement fea, FieldElement feb)
    : fex_(0, fea.prime()), fey_(0, fea.prime()), fea_(fea), feb_(feb), infinity_(true) {
}

Point Point::infinity(FieldElement a, FieldElement b) {
    return Point(a, b);
}

bool Point::is_infinity() const {return infinity_;}

FieldElement Point::fex() const {return fex_;}
FieldElement Point::fey() const {return fey_;}
FieldElement Point::fea() const {return fea_;}
FieldElement Point::feb() const {return feb_;}

std::ostream& operator<<(std::ostream& os, const Point& point_obj) {
    if (point_obj.is_infinity()) {
        os << "Point(Infinity)";
        return os;
    }
    int xv = point_obj.fex().num();
    int yv = point_obj.fey().num();
    int av = point_obj.fea().num();
    int bv = point_obj.feb().num();

    std::string out = std::format("Point({}, {})_{}_{}", xv, yv, av, bv);
    os << out;
    return os; 
}

bool Point::operator==(const Point& other) const {
    if (fex_ == other.fex_ && fey_ == other.fey_ && fea_ == other.fea_ && feb_ == other.feb_) {
        return true;
    }
    return false;
}

Point Point::operator+(const Point& other) const {
    int av1 = fea_.num();
    int av2 = other.fea_.num();
    int bv1 = feb_.num();
    int bv2 = other.feb_.num();

    if (av1 != av2 || bv1 != bv2) {
        std::string error_msg = "Points are not on the same curve";
        throw std::invalid_argument(error_msg);
    }

    if (is_infinity()) {
        return other;
    }

    if (other.is_infinity()) {
        return *this;
    }

    // Once the conditionals above are past, we can be confident of nonnull values
    int x1 = fex_.num();
    int y1 = fey_.num();
    int x2 = other.fex_.num();
    int y2 = other.fey_.num(); 

    int prime = fea_.prime();
    if (x1 == x2 && y1 != y2) {
        return Point::infinity(fea_, feb_);
    }

    if (x1 != x2) {
        FieldElement num(other.fey_ - fey_);
        FieldElement den(other.fex_ - fex_);
        FieldElement s = num / den;

        FieldElement nfex = s.pow(2) - fex_ - other.fex_;
        FieldElement nfey = s * (fex_ - nfex) - fey_;

        return Point(nfex, nfey, fea_, feb_);
    }

    if (*this == other && y1 == 0 * x1) {
        return Point::infinity(fea_, feb_);
    }

    if (*this == other) {
        FieldElement fec1(3, prime);
        FieldElement fec2(2, prime);

        FieldElement num = fec1 * fex_.pow(2) + fea_;
        FieldElement den = fec2 * fey_;
        FieldElement s = num / den;

        FieldElement nfex = s.pow(2) - fec2 * fex_;
        FieldElement nfey = s * (fex_ - nfex) - fey_;

        return Point(nfex, nfey, fea_, feb_);
    }

    return other;
}

// __rmul__
Point operator*(int n, const Point& p) {
    int coef = n;
    Point curr = p;
    Point result = Point::infinity(p.fea(), p.feb());
    while (coef) {
        if (coef & 1) {
            result = result + curr;  // result starts at infinity (proxy for undefined)
        }
        curr = curr + curr;
        coef >>= 1;
    }
    return result;
}
