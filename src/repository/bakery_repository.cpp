#include "bakery_repository.h"
#include "db_manager.h"

std::vector<Product> BakeryRepository::getAllProducts() {
    std::vector<Product> result;
    pqxx::work txn(DBManager::instance().conn());
    auto res = txn.exec("SELECT id, name, category, price FROM products ORDER BY id");
    for (auto row : res) {
        result.emplace_back(row["id"].as<long>(), row["name"].as<std::string>(),
                            static_cast<Product::Category>(row["category"].as<int>()), row["price"].as<double>());
    }
    return result;
}
void BakeryRepository::addProduct(const std::string& name, Product::Category cat, double price) {
    pqxx::work txn(DBManager::instance().conn());
    txn.exec_params("INSERT INTO products (name, category, price) VALUES ($1, $2, $3)", name, static_cast<int>(cat), price);
    txn.commit();
}
void BakeryRepository::deleteProduct(long id) {
    pqxx::work txn(DBManager::instance().conn());
    txn.exec_params("DELETE FROM products WHERE id = $1", id);
    txn.commit();
}
