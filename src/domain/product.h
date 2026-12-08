#pragma once
#include <string>

class Product {
public:
    enum class Category { Bread, Pastry, Cake, Drink };
    Product(long id, std::string name, Category cat, double price);
    long id() const { return id_; }
    std::string name() const { return name_; }
    Category category() const { return category_; }
    double price() const { return price_; }
    std::string categoryStr() const;
private:
    long id_;
    std::string name_;
    Category category_;
    double price_;
};
