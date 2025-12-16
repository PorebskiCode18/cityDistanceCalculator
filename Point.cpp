#include "Point.h"
#include <cmath>

Point::Point() : x(0), y(0) {}

Point::Point(double X, double Y) : x(X), y(Y) {}

double Point::get_x() const { return x; }
double Point::get_y() const { return y; }

double Point::distance(const Point &other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return sqrt(dx*dx + dy*dy);
}
