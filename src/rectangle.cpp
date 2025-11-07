#include "rectangle.h"

namespace figure {

bool Rectangle::Validate(Point p1, Point p2, Point p3, Point p4) {
    double dot1 = (p2.x - p1.x) * (p4.x - p1.x) + (p2.y - p1.y) * (p4.y - p1.y);
    if (std::abs(dot1) > 1e-9) { return false; }
    double dot2 = (p1.x - p2.x) * (p3.x - p2.x) + (p1.y - p2.y) * (p3.y - p2.y);
    if (std::abs(dot2) > 1e-9) { return false; }
    double dot3 = (p2.x - p3.x) * (p4.x - p3.x) + (p2.y - p3.y) * (p4.y - p3.y);
    if (std::abs(dot3) > 1e-9) { return false; }
    if (DistSq(p1, p2) < 1e-9 || DistSq(p1, p4) < 1e-9) { return false; }
    return true;
}

Rectangle::Rectangle(Point p1, Point p2, Point p3, Point p4) {
    if (!Validate(p1, p2, p3, p4)) {
        throw  exept::GeomFigueExcept("Invalid points for Rectangle.");
    }
    vert_[0] = p1; vert_[1] = p2; vert_[2] = p3; vert_[3] = p4;
}

Point Rectangle::Center() const {
    return {(vert_[0].x + vert_[2].x) / 2.0, (vert_[0].y + vert_[2].y) / 2.0};
}

double Rectangle::Area() const {
    return std::sqrt(DistSq(vert_[0], vert_[1]) * DistSq(vert_[0], vert_[3]));
}

Rectangle::operator double() const {
    return Area();
}

void Rectangle::Print(std::ostream& os) const {
    os << "Rectangle: " << vert_[0] << ", " << vert_[1] << ", " << vert_[2] << ", " << vert_[3];
}

void Rectangle::Read(std::istream& is) {
    Point p1, p2, p3, p4;
    std::cout << "Enter 4 vertices for Rectangle (x1 y1 x2 y2 x3 y3 x4 y4): ";
    is >> p1 >> p2 >> p3 >> p4;
    if (is.fail()) {
        is.clear(); is.ignore(10000, '\n');
        throw  exept::GeomFigueExcept("Invalid input for Rectangle.");
    }
    *this = Rectangle(p1, p2, p3, p4);
}

bool Rectangle::Equals(const Figure& other) const {
    if (typeid(*this) != typeid(other)) return false;
    const auto& other_rect = static_cast<const Rectangle&>(other);
    double this_side1_sq = DistSq(vert_[0], vert_[1]);
    double this_side2_sq = DistSq(vert_[0], vert_[3]);
    double other_side1_sq = DistSq(other_rect.vert_[0], other_rect.vert_[1]);
    double other_side2_sq = DistSq(other_rect.vert_[0], other_rect.vert_[3]);
    constexpr double EPS = 1e-9;
    bool sides_match = 
        (std::abs(std::min(this_side1_sq, this_side2_sq) - std::min(other_side1_sq, other_side2_sq)) < EPS) &&
        (std::abs(std::max(this_side1_sq, this_side2_sq) - std::max(other_side1_sq, other_side2_sq)) < EPS);
    return sides_match;
}

} // namespace figure