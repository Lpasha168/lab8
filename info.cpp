#include "info.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>

namespace SalesAnalysis {
    bool readfile(const std::string& filename, Product products[], int& count) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Ошибка: Не удалось открыть файл " << filename << std::endl;
            return false;
        }

        file >> count;
        if (count > 50 || count <= 0) {
            std::cerr << "Ошибка: Некорректное количество товаров: " << count << std::endl;
            return false;
        }

        for (int i = 0; i < count; i++) {
            file >> products[i].name >> products[i].quantity >> products[i].price;
        }

        file.close();
        return true;
    }

    void calculatetv(Product products[], int count) {
        for (int i = 0; i < count; i++) {
            products[i].totalValue = products[i].quantity * products[i].price;
        }
    }

    Product findmost(const Product products[], int count) {
        Product mostExpensive = products[0];
        for (int i = 1; i < count; i++) {
            if (products[i].totalValue > mostExpensive.totalValue) {
                mostExpensive = products[i];
            }
        }
        return mostExpensive;
    }

    void sortbyvalue(Product products[], int count) {
        
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (products[j].totalValue < products[j + 1].totalValue) {
                    std::swap(products[j], products[j + 1]);
                }
            }
        }
    }

    bool outputfile(const std::string& filename, const Product products[], int count, const Product& mostExpensive) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Ошибка: Не удалось создать файл " << filename << std::endl;
            return false;
        }

        file << std::fixed;
        file.precision(2);

        
        for (int i = 0; i < count; i++) {
            file << "Товар: " << products[i].name
                << ", Общая стоимость: " << products[i].totalValue << std::endl;
        }

        
        file << "\nСамый дорогой товар: " << mostExpensive.name
            << " (" << mostExpensive.totalValue << ")\n";

        
        file << "\nТовары по убыванию стоимости:\n";
        for (int i = 0; i < count; i++) {
            file << i + 1 << ". " << products[i].name << ": " << products[i].totalValue << std::endl;
        }

        file.close();
        return true;
    }
}