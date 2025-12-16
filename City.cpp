#include "City.h"
#include <algorithm> // for std::transform
#include <cctype>

City::City() : location(Point()), name("") {}
City::City(const std::string &n, const Point &p) : location(p), name(n) {}

std::string City::get_name() const { return name; }
Point City::get_location() const { return location; }

double City::distance(const City &other) const {
    return location.distance(other.location);
}

bool City::less(const City &other, CompareBy by) const {
    switch (by) {
        case CompareBy::NAME: {
            // case-insensitive compare
            std::string a = name;
            std::string b = other.name;
            std::transform(a.begin(), a.end(), a.begin(), 
                [](unsigned char c){ return std::tolower(c); });
            std::transform(b.begin(), b.end(), b.begin(), 
                [](unsigned char c){ return std::tolower(c); });
            return a < b;
        }
        case CompareBy::X:
            return location.get_x() < other.location.get_x();
        case CompareBy::Y:
            return location.get_y() < other.location.get_y();
        default:
            return false;
    }
}
