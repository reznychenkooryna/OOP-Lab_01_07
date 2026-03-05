//#include "pch.h"
#include "Date.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>

bool Date::isLeap(unsigned int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

unsigned int Date::daysInMonth(unsigned int y, unsigned int m) const {
    if (m < 1 || m > 12) return 0;
    static const unsigned int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && isLeap(y)) return 29;
    return days[m - 1];
}

bool Date::isValid(unsigned int y, unsigned int m, unsigned int d) const {
    return (m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(y, m));
}

bool Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    if (isValid(y, m, d)) {
        year = y; month = m; day = d;
        return true;
    }
    return false;
}

bool Date::Init(const std::string& s) {
    std::stringstream ss(s);
    unsigned int y, m, d;
    char dot1, dot2;
    // Замість sscanf (C4996) використовуємо безпечний потік
    if (ss >> y >> dot1 >> m >> dot2 >> d && dot1 == '.' && dot2 == '.') {
        return Init(y, m, d);
    }
    return false;
}

bool Date::Init(const Date& other) {
    year = other.year; month = other.month; day = other.day;
    return true;
}

void Date::setYear(unsigned int y) { if (isValid(y, month, day)) year = y; }
void Date::setMonth(unsigned int m) { if (isValid(year, m, day)) month = m; }
void Date::setDay(unsigned int d) { if (isValid(year, month, d)) day = d; }

void Date::Read() {
    std::string input;
    while (true) {
        std::cout << "Введіть дату (рік.місяць.день): ";
        std::cin >> input;
        if (Init(input)) break;
        std::cout << "Помилка! ";
    }
}

void Date::Display() const {
    std::cout << toString() << std::endl;
}

std::string Date::toString() const {
    std::stringstream ss; // Замість sprintf (C4996)
    ss << std::setfill('0') << std::setw(4) << year << "."
        << std::setw(2) << month << "." << std::setw(2) << day;
    return ss.str();
}

int Date::compare(const Date& other) const {
    if (year != other.year) return year > other.year ? 1 : -1;
    if (month != other.month) return month > other.month ? 1 : -1;
    if (day != other.day) return day > other.day ? 1 : -1;
    return 0;
}

void Date::addDays(int days) {
    for (int i = 0; i < days; ++i) {
        day++;
        if (day > daysInMonth(year, month)) {
            day = 1; month++;
            if (month > 12) { month = 1; year++; }
        }
    }
}

void Date::subtractDays(int days) {
    for (int i = 0; i < days; ++i) {
        if (day == 1) {
            if (month == 1) { month = 12; year--; }
            else month--;
            day = daysInMonth(year, month);
        }
        else day--;
    }
}

int Date::daysBetween(const Date& d1, const Date& d2) {
    auto toDays = [](const Date& d) {
        long total = d.day;
        for (unsigned int y = 1; y < d.year; ++y)
            total += ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 366 : 365;
        for (unsigned int m = 1; m < d.month; ++m) {
            static const unsigned int ds[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            total += ds[m - 1];
            if (m == 2 && ((d.year % 4 == 0 && d.year % 100 != 0) || (d.year % 400 == 0))) total++;
        }
        return total;
        };
    // Виправлено C4018 (порівняння знаків) шляхом явного приведення до int
    return static_cast<int>(std::abs(toDays(d1) - toDays(d2)));
}