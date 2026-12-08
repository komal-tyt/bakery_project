#pragma once
#include <string>
#include <chrono>

class Batch {
public:
    Batch(long id, long productId, int quantity, std::string bakeDate, std::string expiryDate);

    long id() const { return id_; }
    long productId() const { return productId_; }
    int quantity() const { return quantity_; }
    std::string bakeDate() const { return bakeDate_; }
    std::string expiryDate() const { return expiryDate_; }

    bool isExpired() const;

private:
    long id_;
    long productId_;
    int quantity_;
    std::string bakeDate_;
    std::string expiryDate_;
};
