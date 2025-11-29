#pragma once
#include <string>

class Products {
private:
    std::string name;
    int price;
    int stock;

public:
    Products();
    Products(const std::string& n, int p, int s);
    std::string getName();
    int getPrice();
    int getStock();
    void setPrice(int p);
    void setStock(int s);
};
