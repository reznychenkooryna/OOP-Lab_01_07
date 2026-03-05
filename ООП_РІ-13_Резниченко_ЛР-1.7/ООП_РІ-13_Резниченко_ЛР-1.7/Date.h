#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
private:
    unsigned int year, month, day;

    bool isValid(unsigned int y, unsigned int m, unsigned int d) const;
    bool isLeap(unsigned int y) const;
    unsigned int daysInMonth(unsigned int y, unsigned int m) const;

public:
    Date() : year(2000), month(1), day(1) {} // Виправлено C26495 (ініціалізація)

    bool Init(unsigned int y, unsigned int m, unsigned int d);
    bool Init(const std::string& dateStr);
    bool Init(const Date& other);

    void Read();
    void Display() const;
    std::string toString() const;

    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }

    void setYear(unsigned int y);
    void setMonth(unsigned int m);
    void setDay(unsigned int d);

    bool isLeap() const { return isLeap(year); }
    void addDays(int days);
    void subtractDays(int days);
    static int daysBetween(const Date& d1, const Date& d2);

    int compare(const Date& other) const;
};

#endif