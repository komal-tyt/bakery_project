#pragma once
#include "../domain/product.h"
#include "../domain/batch.h"
#include <vector>

class BakeryRepository {
public:
    std::vector<Product> getAllProducts();
    void addProduct(const std::string& name, Product::Category cat, double price);
    void deleteProduct(long id);
};
