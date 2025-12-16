#ifndef CITY_H
#define CITY_H

#include <string>
#include "Point.h"

enum class CompareBy { NAME = 0, X = 1, Y = 2 };

class City {
private:
    Point location;
    std::string name;

public:
    City();
    City(const std::string &n, const Point &p);

    std::string get_name() const;
    Point get_location() const;

    double distance(const City &other) const;

    
    bool less(const City &other, CompareBy by) const;
};

#endif
