#ifndef GOODS_H
#define GOODS_H

#include "Date.h"
#include <string>

class Goods {
private:
    std::string name;
    Date arrivalDate;
    double price;
    int quantity;
    std::string invoice;

public:
    Goods() : name(""), price(0.0), quantity(0), invoice("") {} // Виправлено C26495

    bool Init(std::string n, Date d, double p, int q, std::string inv);
    void Read();
    void Display() const;
    std::string toString() const;

    // Гетери/сетери з контролем за завданням
    std::string getName() const { return name; }
    void setName(std::string n) { if (!n.empty()) name = n; }

    double getPrice() const { return price; }
    void setPrice(double p) { if (p >= 0) price = p; }

    int getQuantity() const { return quantity; }
    void setQuantity(int q) { if (q >= 0) quantity = q; }

    // Методи з вашої умови (виправлено C2039)
    void changeQuantity(int delta);
    double calculateTotalValue() const;
    int getStorageDuration(const Date& currentDate) const;
};

#endif