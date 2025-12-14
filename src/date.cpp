#include "DSA/date.h"
#include "GUI.h"

int date::day_in_month[13] = {
    0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

date::date(const int& d, const int& m, const int& y) 
    : day(d), month(m), year(y)
{}

date::date(const string& bd) { // d/m/y
    int p1 = bd.find('/');
    int p2 = bd.find('/', p1+1);

    string d = bd.substr(0, p1);
    string m = bd.substr(p1+1, p2-p1-1);
    string y = bd.substr(p2+1);

    this->day = stoi(d);
    this->month = stoi(m);
    this->year = stoi(y);
}

string date::getDate_String() const {
    string d = to_string(this->day);
    if (d.size() == 1) d = "0"+d;
    
    string m = to_string(this->month);
    if (m.size() == 1) m = "0"+m;

    string s = d + "/" + m + "/" + to_string(this->year);
    return s;
}

ostream& operator<<(ostream& o, const date& d) {
    o << d.day << "/" << d.month << "/" << d.year << "\n";
    return o;
}
istream& operator>>(istream& i, date& d) {
    // Day
    while (true) {
        string input = GuiCin("Day (1-31):");
        
        if (input.empty()) continue; 

        try {
            int val = std::stoi(input);
            if (val >= 1 && val <= 31) {
                d.day = val;
                break;
            } else {
                GuiCout("Invalid day range! Day must be between 1 and 31.");
            }
        } catch (...) {
            GuiCout("Invalid input! Please enter a number.");
        }
    }
    // Month
    while (true) {
        string input = GuiCin("Month (1-12):");
        if (input.empty()) continue;

        try {
            int val = std::stoi(input);
            if (val >= 1 && val <= 12) {
                d.month = val;
                break;
            } else {
                GuiCout("Invalid month range! Month must be between 1 and 12.");
            }
        } catch (...) {
            GuiCout("Invalid input! Please enter a number.");
        }
    }
    // Year
    while (true) {
        string input = GuiCin("Year (1-2025):");
        if (input.empty()) continue;

        try {
            int val = std::stoi(input);
            if (val >= 1 && val <= 2025) {
                d.year = val;
                break;
            } else {
                GuiCout("Invalid year range! Year must be between 1 and 2025.");
            }
        } catch (...) {
            GuiCout("Invalid input! Please enter a number.");
        }
    }

    int maxDay = date::day_in_month[d.month];
    
    if (d.month == 2 && d.isLeapYear()) {
        maxDay = 29;
    }
    
    if (d.day > maxDay) {
        d.day = maxDay;
        string msg = "Day adjusted to " + to_string(maxDay) + " because of the month/year limit.";
        GuiCout(msg);
    }
    
    return i;
}