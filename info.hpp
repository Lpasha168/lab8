#pragma once
#include <string>

namespace SalesAnalysis {
    struct Product {
        std::string name;
        int quantity;
        double price;
        double totalValue;
    };
    
    bool readfile(const std::string& filename, Product products[], int& count);
    void calculatetv(Product products[], int count);
    Product findmost(const Product products[], int count);
    void sortbyvalue(Product products[], int count);
    bool outputfile(const std::string& filename, const Product products[], int count, const Product& mostexpensive);
}
