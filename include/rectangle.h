#pragma once

#include "figure.h"

namespace figure {

class Rectangle : public Figure {
public:
    Rectangle() = default;

    Rectangle(Point p1, Point p2, Point p3, Point p4);

    Point Center() const override;

    double Area() const override;

    operator double() const override;

    bool Equals(const Figure& other) const override;

    void Print(std::ostream& os) const override;

    void Read(std::istream& is) override;

private:
    static bool Validate(Point p1, Point p2, Point p3, Point p4);

    Point vert_[4];
};

} // namespace figure