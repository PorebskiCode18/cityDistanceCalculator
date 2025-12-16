#include "CityList.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <sstream>

bool CityList::empty() const {
    return list.empty();
}

std::size_t CityList::size() const {
    return list.size();
}

bool CityList::add(const City &new_city) {
    list.push_back(new_city);
    return true;
}

City CityList::get(std::vector<City>::size_type index) const {
    return list[index];
}

bool CityList::set(std::vector<City>::size_type index, 
        const City &new_city) {
    if (index >= list.size()) return false;
    list[index] = new_city;
    return true;
}

bool CityList::remove(std::vector<City>::size_type index) {
    if (index >= list.size()) return false;
    list.erase(list.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}


void CityList::print() const {
    if (list.empty()) {
        std::cout << "No cities stored.\n";
        return;
    }
    for (std::size_t i = 0; i < list.size(); ++i) {
        const City &c = list[i];
        std::cout << (i + 1) << ") "
                  << c.get_name()
                  << " at (" << c.get_location().get_x()
                  << ", " << c.get_location().get_y() << ")\n";
    }
}

static std::string trim(const std::string &s) {
    std::size_t a = s.find_first_not_of(" \t\n\r");
    if (a == std::string::npos) return "";
    std::size_t b = s.find_last_not_of(" \t\n\r");
    return s.substr(a, b - a + 1);
}

bool CityList::find_city_by_name_or_index(const std::string &user_input
        , std::vector<City>::size_type &out_index) const {
    std::string s = trim(user_input);
    if (s.empty()) return false;

    std::istringstream iss(s);
    long idx;
    if ((iss >> idx) && iss.eof()) {
        if (idx >= 1 && static_cast<std::size_t>(idx) <= list.size()) {
            out_index = static_cast<std::vector<City>::size_type>(idx - 1);
            return true;
        } else {
            return false;
        }
    }

    std::string lower_s = s;
    std::transform(lower_s.begin(), lower_s.end(), lower_s.begin()
        , [](unsigned char c){ return std::tolower(c); });

    for (std::size_t i = 0; i < list.size(); ++i) {
        std::string name = list[i].get_name();
        std::string lower_name = name;
        std::transform(lower_name.begin(), lower_name.end(), 
            lower_name.begin(), 
            [](unsigned char c){ return std::tolower(c); });
        if (lower_name == lower_s) {
            out_index = static_cast<std::vector<City>::size_type>(i);
            return true;
        }
    }

    return false;
}

void CityList::sort_by(CompareBy by) {
    std::size_t n = list.size();
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t min_idx = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (list[j].less(list[min_idx], by)) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(list[i], list[min_idx]);
        }
    }
}
