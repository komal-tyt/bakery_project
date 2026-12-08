#include "bakery_service.h"
#include <stdexcept>

std::vector<Product> BakeryService::getProducts() { return repo_.getAllProducts(); }
void BakeryService::createProduct(const std::string& name, int catIdx, double price) {
    if (name.empty()) throw std::invalid_argument("Название не может быть пустым");
    if (price < 0) throw std::invalid_argument("Цена не может быть отрицательной");
    repo_.addProduct(name, static_cast<Product::Category>(catIdx), price);
}
void BakeryService::removeProduct(long id) { repo_.deleteProduct(id); }
