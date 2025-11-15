#include <iostream>
#include "info.hpp"

int main() {

    setlocale(LC_ALL, "Russian");
    std::locale::global(std::locale(""));
    const int MAX_PRODUCTS = 50;
    SalesAnalysis::Product products[MAX_PRODUCTS];
    int productCount = 0;

    // 1. Чтение данных из файла
    if (!SalesAnalysis::readfile("input.txt", products, productCount)) {
        return 1;
    }

    // 2. Вычисление общей стоимости для каждого товара
    SalesAnalysis::calculatetv(products, productCount);

    // 3. Нахождение самого дорогого товара
    SalesAnalysis::Product mostExpensive = SalesAnalysis::findmost(products, productCount);

    // 4. Сортировка товаров по общей стоимости
    SalesAnalysis::sortbyvalue(products, productCount);

    // 5. Запись отчёта в выходной файл
    if (!SalesAnalysis::outputfile("output.txt", products, productCount, mostExpensive)) {
        return 1;
    }

    std::cout << "Отчёт успешно сгенерирован в файле output.txt" << std::endl;
    return 0;
}