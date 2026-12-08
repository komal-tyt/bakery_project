#include "db_manager.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

DBManager& DBManager::instance() {
    static DBManager mgr;
    return mgr;
}

void DBManager::connect(const std::string& connStr) {
    conn_ = std::make_unique<pqxx::connection>(connStr);
}

pqxx::connection& DBManager::conn() {
    if (!conn_ || !conn_->is_open()) throw std::runtime_error("Нет подключения к БД");
    return *conn_;
}

void DBManager::initializeSchema(const std::string& sqlFilePath) {
    pqxx::work txn(conn());
    auto res = txn.exec("SELECT EXISTS (SELECT FROM information_schema.tables WHERE table_name = 'products')");
    txn.commit();
    if (res[0][0].as<bool>()) return;

    std::ifstream file(sqlFilePath);
    if (!file.is_open()) throw std::runtime_error("Не найден " + sqlFilePath);
    std::stringstream buffer; buffer << file.rdbuf();

    pqxx::work txn2(conn());
    txn2.exec(buffer.str());
    txn2.commit();
}
