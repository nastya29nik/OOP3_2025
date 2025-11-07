#include "triangle.h"

namespace figure {

bool Triangle::Validate(Point p1, Point p2, Point p3) {
    double area = 0.5 * std::abs(p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y));
    return area > 1e-9;
}

Triangle::Triangle(Point p1, Point p2, Point p3) {
    if (!Validate(p1, p2, p3)) {
        throw exept::GeomFigueExcept("Invalid Triangle: points are collinear.");
    }
    vert_[0] = p1; vert_[1] = p2; vert_[2] = p3;
}

Point Triangle::Center() const {
    return {
        (vert_[0].x + vert_[1].x + vert_[2].x) / 3.0,
        (vert_[0].y + vert_[1].y + vert_[2].y) / 3.0
    };
}

double Triangle::Area() const {
    return 0.5 * std::abs(vert_[0].x * (vert_[1].y - vert_[2].y) + vert_[1].x 
        * (vert_[2].y - vert_[0].y) + vert_[2].x * (vert_[0].y - vert_[1].y));
}

Triangle::operator double() const {
    return Area();
}

void Triangle::Print(std::ostream& os) const {
    os << "Triangle: " << vert_[0] << ", " << vert_[1] << ", " << vert_[2];
}

void Triangle::Read(std::istream& is) {
    Point p1, p2, p3;
    std::cout << "Enter 3 vertices for Triangle (x1 y1 x2 y2 x3 y3): ";
    is >> p1 >> p2 >> p3;
    if (is.fail()) {
        is.clear(); is.ignore(10000, '\n');
        throw exept::GeomFigueExcept("Invalid input for Triangle.");
    }
    *this = Triangle(p1, p2, p3);
}

bool Triangle::Equals(const Figure& other) const {
    if (typeid(*this) != typeid(other)) { return false; }
    const auto& other_tri = static_cast<const Triangle&>(other);
    double this_sides_sq[3];
    this_sides_sq[0] = DistSq(vert_[0], vert_[1]);
    this_sides_sq[1] = DistSq(vert_[1], vert_[2]);
    this_sides_sq[2] = DistSq(vert_[2], vert_[0]);
    double other_sides_sq[3];
    other_sides_sq[0] = DistSq(other_tri.vert_[0], other_tri.vert_[1]);
    other_sides_sq[1] = DistSq(other_tri.vert_[1], other_tri.vert_[2]);
    other_sides_sq[2] = DistSq(other_tri.vert_[2], other_tri.vert_[0]);
    std::sort(std::begin(this_sides_sq), std::end(this_sides_sq));
    std::sort(std::begin(other_sides_sq), std::end(other_sides_sq));
    constexpr double EPS = 1e-9;
    for (size_t i = 0; i < 3; ++i) {
        if (std::abs(this_sides_sq[i] - other_sides_sq[i]) > EPS) {
            return false;
        }
    }

    return true;
}

} // namespace figure