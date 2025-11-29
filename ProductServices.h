#pragma once
#include "Products.h"
#include "Database.h"
#include <mongocxx/collection.hpp>

class ProductServices {
public:
    ProductServices(Database& db);
    void insert(Products& product);  
    void readAll();
    bool findByName(const std::string& name, Products& product); 
    void updateByName(const std::string& name);
    void deleteByName(const std::string& pname);

private:
    mongocxx::collection collection_;
};
