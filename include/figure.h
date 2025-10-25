#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <typeinfo>

#include "exception.h"

namespace figure {

struct Point {
    double x = 0.0, y = 0.0;
};

bool operator==(const Point& l, const Point& r);

std::istream& operator>>(std::istream& is, Point& p);

std::ostream& operator<<(std::ostream& os, const Point& p);

double DistSq(const Point& p1, const Point& p2);

class Figure {
public:
    virtual ~Figure() = default;

    virtual Point Center() const = 0;

    virtual double Area() const = 0;

    virtual operator double() const = 0;

    virtual bool Equals(const Figure& other) const = 0;

    virtual void Print(std::ostream& os) const = 0;

    virtual void Read(std::istream& is) = 0;
};

bool operator==(const Figure& l, const Figure& r);

bool operator!=(const Figure& l, const Figure& r);

std::ostream& operator<<(std::ostream& os, const Figure& f);

std::istream& operator>>(std::istream& is, Figure& f);

} // namespace figure