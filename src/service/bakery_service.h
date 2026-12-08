#pragma once
#include <vector>
#include <string>
#include "../repository/bakery_repository.h"

class BakeryService {
public:
    BakeryService(BakeryRepository& repo) : repo_(repo) {}
    std::vector<Product> getProducts();
    void createProduct(const std::string& name, int catIdx, double price);
    void removeProduct(long id);
private:
    BakeryRepository& repo_;
};
