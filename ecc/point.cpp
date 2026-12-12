#include "point.h"
#include <cmath>
#include <format>
#include <string>
#include <stdexcept>
#include <iostream>

Point::Point(FieldElement fex, FieldElement fey, FieldElement fea, FieldElement feb)
    : fex_(fex), fey_(fey), fea_(fea), feb_(feb) {
    if (!fex_.num().has_value() && !fey_.num().has_value()) {  // looks like num becomes std::optional
        return;  // Does this work?
    }

    if (fex_.num().has_value() != fey_.num().has_value()) {
        throw std::invalid_argument("Point must have both coordinates or neither");
    }

    int xv = *x();
    int yv = *y();
    int av = *a();
    int bv = *b();

    int lhs = *fey_.pow(2).num();

    int x_cubed = *fex_.pow(3).num();
    int rhs = x_cubed + av * xv + bv;

    if (lhs != rhs) {
        std::string error_msg = std::format("({}, {}) is not on the curve", xv, yv);
        throw std::logic_error(error_msg);
    }
}

std::optional<int> Point::x() const {return fex_.num();}  // what to do if x_ is inf? what is the conditional?
std::optional<int> Point::y() const {return fey_.num();}
std::optional<int> Point::a() const {return fea_.num();}
std::optional<int> Point::b() const {return feb_.num();}

std::ostream& operator<<(std::ostream& os, const Point& point_obj) {
    if (!point_obj.x().has_value()) {
        os << "Point(Infinity)";
        return os;
    }
    int xv = *point_obj.x();  // could we drop the function call
    int yv = *point_obj.y();
    int av = *point_obj.a();
    int bv = *point_obj.b();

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
    int av1 = *a();
    int av2 = *other.a();
    int bv1 = *b();
    int bv2 = *other.b();

    if (av1 != av2 || bv1 != bv2) {
        std::string error_msg = "Points are not on the same curve";
        throw std::logic_error(error_msg);
    }

    if (!x().has_value()) {
        return Point(other.fex_, other.fey_, other.fea_, other.feb_);
    }

    if (!other.x().has_value()) {
        return Point(fex_, fey_, fea_, feb_);
    }

    // Once the conditionals above are past, we can be confident of nonnull values
    int xv1 = *x();  // disposable?
    int yv1 = *y();
    int xv2 = *other.x();
    int yv2 = *other.y();
    int prime = fex_.prime();

    std::string out = std::format("xv1: {}\nyv1: {}\nxv2: {}\nyv2: {}", xv1, yv1, xv2, yv2);
    std::cout << out << std::endl;

    if (xv1 == xv2 && yv1 != yv2) {
        FieldElement dummyfex(std::nullopt, prime);
        FieldElement dummyfey(std::nullopt, prime);

        return Point(dummyfex, dummyfey, fea_, feb_);
    }

    if (xv1 != xv2) {
        FieldElement num(other.fey_ - fey_);
        FieldElement den(other.fex_ - fex_);
        FieldElement s = num / den;

        FieldElement nfex = s.pow(2) - fex_ - other.fex_;
        FieldElement nfey = s * (fex_ - nfex) - fey_;

        return Point(nfex, nfey, fea_, feb_);
    }

    if (*this == other && yv1 == 0 * xv1) {
        FieldElement dummyfex(std::nullopt, prime);
        FieldElement dummyfey(std::nullopt, prime);

        return Point(dummyfex, dummyfey, fea_, feb_);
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
