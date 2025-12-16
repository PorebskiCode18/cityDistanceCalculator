#ifndef CITYLIST_H
#define CITYLIST_H

#include <vector>
#include <string>
#include "City.h"

class CityList {
private:
    std::vector<City> list;

public:
    CityList() : list() {}

    bool empty() const;
    std::size_t size() const;

    bool add(const City &new_city);

    City get(std::vector<City>::size_type index) const;

    bool set(std::vector<City>::size_type index, const City &new_city);

   
    bool remove(std::vector<City>::size_type index);

    void print() const;

    bool find_city_by_name_or_index(const std::string &user_input, 
        std::vector<City>::size_type &out_index) const;

    void sort_by(CompareBy by);
};

#endif
