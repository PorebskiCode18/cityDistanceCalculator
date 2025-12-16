#ifndef POINT_H
#define POINT_H

class Point {
private:
    double x, y;

public:
    Point();
    Point(double X, double Y);

    double get_x() const;
    double get_y() const;

    double distance(const Point &other) const;
};

#endif
