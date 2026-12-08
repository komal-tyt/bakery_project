#include "product.h"

Product::Product(long id, std::string name, Category cat, double price)
    : id_(id), name_(std::move(name)), category_(cat), price_(price) {}

std::string Product::categoryStr() const {
    switch (category_) {
        case Category::Bread: return "Хлеб";
        case Category::Pastry: return "Выпечка";
        case Category::Cake: return "Сладость";
        case Category::Drink: return "Напиток";
    }
    return "—";
}
