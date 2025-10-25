#pragma once

#include "figure.h"

namespace figure {

class Triangle : public Figure {
public:
    Triangle() = default;

    Triangle(Point p1, Point p2, Point p3);

    Point Center() const override;

    double Area() const override;

    operator double() const override;

    bool Equals(const Figure& other) const override;

    void Print(std::ostream& os) const override;

    void Read(std::istream& is) override;

private:
    static bool Validate(Point p1, Point p2, Point p3);

    Point vert_[3];
};

} // namespace figure