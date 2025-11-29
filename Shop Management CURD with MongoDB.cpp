#include <iostream>
#include "Products.h"
#include "Database.h"
#include "ProductServices.h"
using namespace std;

int main() {
    try {
        Database db;
        ProductServices ps(db);

        int choice;
        do {
            cout << "\n === SHOP MANAGEMENT SYSTEM ===\n";
            cout << "1. Create Product\n";
            cout << "2. Read All Products\n";
            cout << "3. Update Product\n";
            cout << "4. Delete Product\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
            case 1: {
                string name;
                int price, stock;
                cout << "Enter product name: ";
                cin >> ws; getline(cin, name); 
                cout << "Enter price: $";
                cin >> price;
                cout << "Enter stock: ";
                cin >> stock;
                Products p(name, price, stock);
                ps.insert(p);
                break;
            }
            case 2:
                ps.readAll();
                break;
            case 3: {
                string name;
                cout << "Enter product name to update: ";
                cin >> ws; getline(cin, name);
                ps.updateByName(name);
                break;
            }
            case 4: {
                string name;
                cout << "Enter product name to delete: ";
                cin >> ws; getline(cin, name);
                ps.deleteByName(name);
                break;
            }
            case 5:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
            }
        } while (choice != 5);
    }
    catch (const std::exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}
