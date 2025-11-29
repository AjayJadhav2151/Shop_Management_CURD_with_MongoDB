#include "Products.h"

Products::Products() : name(""), price(0), stock(0) {}

Products::Products(const std::string& n, int p, int s) : name(n), price(p), stock(s) {}

std::string Products::getName() { return name; }
int Products::getPrice() { return price; }
int Products::getStock() { return stock; }
void Products::setPrice(int p) { price = p; }
void Products::setStock(int s) { stock = s; }
