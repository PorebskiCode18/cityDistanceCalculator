#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include "CityList.h"
#include "City.h"
#include "Point.h"

using namespace std;

static void show_main_menu() {
    cout << "\n===== City Distance Program =====\n";
    cout << "1) Enter city information\n";
    cout << "2) Calculate distance between two cities\n";
    cout << "3) Print all cities\n";
    cout << "4) Sort cities\n";
    cout << "5) Remove a city\n";
    cout << "6) Quit\n";
    cout << "Choose an option: ";
}

static void show_sort_menu() {
    cout << "\nSort by:\n";
    cout << "1) Name\n";
    cout << "2) X coordinate\n";
    cout << "3) Y coordinate\n";
    cout << "4) nevermind\n";
    cout << "Choose: ";
}

static string get_line_trimmed() {
    string s;
    getline(cin, s);

    size_t a = s.find_first_not_of(" \t\n\r");
    if (a == string::npos) return "";

    size_t b = s.find_last_not_of(" \t\n\r");
    return s.substr(a, b - a + 1);
}

int main() {
    CityList cities;
    bool running = true;

    while (running) {
        show_main_menu();

        string choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // letter shortcuts
        if (choice == "E") choice = "1";
        if (choice == "C") choice = "2";
        if (choice == "P") choice = "3";
        if (choice == "S") choice = "4";
        if (choice == "R") choice = "5";
        if (choice == "Q") choice = "6";

        if (choice == "1") {
            cout << "Enter city name: ";
            string name = get_line_trimmed();

            cout << "Enter x-coordinate: ";
            double x;
            while (!(cin >> x)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid number. Enter x-coordinate: ";
            }

            cout << "Enter y-coordinate: ";
            double y;
            while (!(cin >> y)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid number. Enter y-coordinate: ";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cities.add(City(name, Point(x, y)));
            cout << "City added!\n";
        }
        else if (choice == "2") {
            if (cities.size() < 2) {
                cout << "Need at least TWO cities to calculate.\n";
                continue;
            }

            cities.print();
            cout << "Enter first city (name or number): ";
            string s1 = get_line_trimmed();
            cout << "Enter second city (name or number): ";
            string s2 = get_line_trimmed();

            vector<City>::size_type i1, i2;

            if (!cities.find_city_by_name_or_index(s1, i1)) {
                cout << "First city not found.\n";
                continue;
            }
            if (!cities.find_city_by_name_or_index(s2, i2)) {
                cout << "Second city not found.\n";
                continue;
            }
            if (i1 == i2) {
                cout << "Cannot choose the same city twice.\n";
                continue;
            }

            City a = cities.get(i1);
            City b = cities.get(i2);
            double d = a.distance(b);

            cout << "Distance between " << a.get_name()
                 << " and " << b.get_name()
                 << " = " << d << "\n";
        }
        else if (choice == "3") {
            cities.print();
        }
        else if (choice == "4") {
            show_sort_menu();
            string s;
            cin >> s;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (s == "1") {
                cities.sort_by(CompareBy::NAME);
                cout << "Sorted by name.\n";
            } else if (s == "2") {
                cities.sort_by(CompareBy::X);
                cout << "Sorted by X coordinate.\n";
            } else if (s == "3") {
                cities.sort_by(CompareBy::Y);
                cout << "Sorted by Y coordinate.\n";
            } else {
                cout << "No sorting performed.\n";
            }
        }
        else if (choice == "5") {
            if (cities.size() == 0) {
                cout << "No cities to remove.\n";
                continue;
            }
            cities.print();
            cout << "Enter city to remove (name or number): ";
            string s = get_line_trimmed();

            vector<City>::size_type idx;
            if (!cities.find_city_by_name_or_index(s, idx)) {
                cout << "City not found.\n";
                continue;
            }

            string name = cities.get(idx).get_name();

            if (cities.remove(idx)) {
                cout << "Removed city: " << name << "\n";
            } else {
                cout << "Failed to remove city.\n";
            }
        }
        else if (choice == "6") {
            cout << "Goodbye!\n";
            running = false;
        }
        else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}
