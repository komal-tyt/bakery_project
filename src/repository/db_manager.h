#pragma once
#include <string>
#include <memory>
#include <pqxx/pqxx>

class DBManager {
public:
    static DBManager& instance();
    void connect(const std::string& connStr);
    pqxx::connection& conn();
    void initializeSchema(const std::string& sqlFilePath);
private:
    DBManager() = default;
    std::unique_ptr<pqxx::connection> conn_;
};
