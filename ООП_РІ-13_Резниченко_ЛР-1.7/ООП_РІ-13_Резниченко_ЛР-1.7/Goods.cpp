//#include "pch.h"
#include "Goods.h"
#include <iostream>

bool Goods::Init(std::string n, Date d, double p, int q, std::string inv) {
    if (p < 0 || q < 0 || n.empty()) return false;
    name = n;
    arrivalDate = d;
    price = p;
    quantity = q;
    invoice = inv;
    return true;
}

// Виправлено C2039 (тепер назви методів співпадають з оголошенням у .h)
void Goods::changeQuantity(int delta) {
    if (quantity + delta >= 0) quantity += delta;
}

double Goods::calculateTotalValue() const {
    return price * quantity;
}

int Goods::getStorageDuration(const Date& currentDate) const {
    return Date::daysBetween(arrivalDate, currentDate);
}

std::string Goods::toString() const {
    // Завдання: має повертати вартість товару
    return "Загальна вартість: " + std::to_string(calculateTotalValue());
}

void Goods::Read() {
    std::string n, inv;
    double p;
    int q;
    std::cout << "Назва: "; std::cin >> n;
    std::cout << "Дата надходження:\n"; arrivalDate.Read();
    std::cout << "Ціна: "; std::cin >> p;
    std::cout << "Кількість: "; std::cin >> q;
    std::cout << "Накладна: "; std::cin >> inv;
    if (!Init(n, arrivalDate, p, q, inv)) std::cout << "Помилка даних!\n";
}

void Goods::Display() const {
    std::cout << "Товар: " << name << "\nДата: " << arrivalDate.toString()
        << "\nКількість: " << quantity << " | Ціна: " << price
        << "\n" << toString() << std::endl;
}