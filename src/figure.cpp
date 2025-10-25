#include "figure.h"

namespace figure {

constexpr double EPS = 1e-9;

bool operator==(const Point& l, const Point& r) {
    return std::abs(l.x - r.x) < EPS && std::abs(l.y - r.y) < EPS;
}

std::istream& operator>>(std::istream& is, Point& p) {
    return is >> p.x >> p.y;
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << "(" << p.x << ", " << p.y << ")";
}

double DistSq(const Point& p1, const Point& p2) {
    return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
}

bool operator==(const Figure& l, const Figure& r) {
    return l.Equals(r);
}

bool operator!=(const Figure& l, const Figure& r) {
    return !(l == r);
}

std::ostream& operator<<(std::ostream& os, const Figure& f) {
    f.Print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Figure& f) {
    f.Read(is);
    return is;
}

} // namespace figure