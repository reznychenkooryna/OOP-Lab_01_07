//#include "pch.h"
#include "Goods.h"
#include <iostream>

int main() {
    setlocale(LC_ALL, "Ukrainian");

    // Різні способи створення об'єктів
    Goods g1;
    Date d; d.Init(2024, 1, 10);
    g1.Init("Монітор", d, 4500.0, 5, "INV-001");

    std::cout << "--- Об'єкт 1 (через Init) ---\n";
    g1.Display();

    std::cout << "\n--- Об'єкт 2 (через Read) ---\n";
    Goods g2;
    g2.Read();
    g2.Display();

    // Масив об'єктів
    std::cout << "\n--- Масив об'єктів ---\n";
    Goods storage[2];
    for (int i = 0; i < 2; i++) {
        std::cout << "Заповнення товару #" << i + 1 << ":\n";
        storage[i].Read();
    }

    std::cout << "\nЗміна кількості першого товару в масиві на +10...\n";
    storage[0].changeQuantity(10);
    storage[0].Display();

    return 0;
}