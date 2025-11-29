#include "Database.h"
#include <iostream>

Database::Database()
    : inst(), conn{ mongocxx::uri{"mongodb://localhost:27017"} } {
    std::cout << "Connected Successfully\n";
}

mongocxx::database Database::getDatabase() {
    return conn["shopdb"];
}
