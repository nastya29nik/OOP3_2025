#include "square.h"

namespace figure {

bool Square::Validate(Point p1, Point p2, Point p3, Point p4) {
    Point mid1 = {(p1.x + p3.x) / 2, (p1.y + p3.y) / 2};
    Point mid2 = {(p2.x + p4.x) / 2, (p2.y + p4.y) / 2};
    if (!(mid1 == mid2)) { return false; }
    double dot = (p2.x - p1.x) * (p4.x - p1.x) + (p2.y - p1.y) * (p4.y - p1.y);
    if (std::abs(dot) > 1e-9) { return false; }
    if (std::abs(DistSq(p1, p2) - DistSq(p1, p4)) > 1e-9) { return false; }
    if (DistSq(p1, p2) < 1e-9) { return false; }
    return true;
}

Square::Square(Point p1, Point p2, Point p3, Point p4) {
    if (!Validate(p1, p2, p3, p4)) {
        throw exept::GeomFigueExcept("Invalid points for Square.");
    }
    vert_[0] = p1; vert_[1] = p2; vert_[2] = p3; vert_[3] = p4;
}

Point Square::Center() const {
    return {(vert_[0].x + vert_[2].x) / 2.0, (vert_[0].y + vert_[2].y) / 2.0};
}

double Square::Area() const {
    return DistSq(vert_[0], vert_[1]);
}

Square::operator double() const {
    return Area();
}

void Square::Print(std::ostream& os) const {
    os << "Square: " << vert_[0] << ", " << vert_[1] << ", " << vert_[2] << ", " << vert_[3];
}

void Square::Read(std::istream& is) {
    Point p1, p2, p3, p4;
    std::cout << "Enter 4 vertices for Square (x1 y1 x2 y2 x3 y3 x4 y4): ";
    is >> p1 >> p2 >> p3 >> p4;
    if (is.fail()) {
        is.clear(); is.ignore(10000, '\n');
        throw exept::GeomFigueExcept("Invalid input for Square.");
    }
    *this = Square(p1, p2, p3, p4);
}

bool Square::Equals(const Figure& other) const {
    if (typeid(*this) != typeid(other)) { return false; }
    const auto& other_sq = static_cast<const Square&>(other);
    double this_side_sq = DistSq(vert_[0], vert_[1]);
    double other_side_sq = DistSq(other_sq.vert_[0], other_sq.vert_[1]);
    constexpr double EPS = 1e-9;
    return std::abs(this_side_sq - other_side_sq) < EPS;
}

} // namespace figure