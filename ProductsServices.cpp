#include "ProductServices.h"
#include "Products.h"
#include "Database.h"
#include <iostream>
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/json.hpp>      
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/types.hpp>
#include <bsoncxx/document/view.hpp>
#include <bsoncxx/document/view_or_value.hpp>


using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;

using namespace std;
using namespace bsoncxx::builder::stream;

ProductServices::ProductServices(Database& db)
    : collection_(db.getDatabase()["products"]) {
}

void ProductServices::insert(Products& product) {
    auto doc = document{}
        << "name" << product.getName()
        << "price" << product.getPrice()
        << "stock" << product.getStock()
        << finalize;
    collection_.insert_one(doc.view());
    cout << "Product '" << product.getName() << "' inserted!\n";
}

void ProductServices::readAll() {
    auto cursor = collection_.find({});
    for (auto&& doc : cursor) {
        cout << bsoncxx::to_json(doc) << endl;
    }
}
bool ProductServices::findByName(const std::string& name, Products& product) {
    // Build filter with basic::make_document (type is document::value, but convertible)
    auto filter = make_document(kvp("name", name));

    // find_one works with document::view_or_value; make_document returns value convertible
    auto result = collection_.find_one(filter.view());
    if (!result) {
        std::cout << "Product '" << name << "' not found!\n";
        return false;
    }

    // result is optional<document::value>
    auto doc = result->view();

    auto nameVal = doc["name"].get_string().value;   // bsoncxx::string::view_or_value
    std::string foundName(nameVal.data(), nameVal.size());

    int price = doc["price"].get_int32().value;
    int stock = doc["stock"].get_int32().value;

    product = Products(foundName, price, stock);

    std::cout << "Found: " << name
        << " (Price: " << price
        << ", Stock: " << stock << ")\n";
    return true;
}


void ProductServices::updateByName(const std::string& name) {
    Products foundProduct;
    if (!findByName(name, foundProduct)) {
        return;
    }

    cout << "\nEnter NEW values for '" << name << "':\n";
    cout << "New Price: Rs"; int newPrice; cin >> newPrice;
    cout << "New Stock: "; int newStock; cin >> newStock;

    foundProduct.setPrice(newPrice);
    foundProduct.setStock(newStock);

    auto result = collection_.update_one(
        document{} << "name" << name << finalize,
        document{} << "$set" << open_document
        << "price" << newPrice
        << "stock" << newStock
        << close_document << finalize
    );

    if (result && result->matched_count() > 0) {
        cout << name << "' updated to Price: $" << newPrice
            << ", Stock: " << newStock << "\n";
    }
}

void ProductServices::deleteByName(const std::string& pname) {
    auto result = collection_.delete_one(document{} << "name" << pname << finalize);
    if (result && result->deleted_count() > 0) {
        cout << "Product '" << pname << "' deleted successfully!\n";
    }
    else {
        cout << "Product '" << pname << "' not found for deletion!\n";
    }
}
