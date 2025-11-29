#pragma once
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>
#include <mongocxx/database.hpp>

class Database {
public:
    Database();
    mongocxx::database getDatabase();

private:
    mongocxx::instance inst;
    mongocxx::client conn;
};
