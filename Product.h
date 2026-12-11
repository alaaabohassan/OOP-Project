#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>
#include <iomanip>

class Product {
protected:
    std::string name;
    double price;

public:
    Product(const std::string& name, double price)
        : name(name), price(price >= 0.0 ? price : 0.0) {}

    virtual ~Product() = default;

    std::string getName() const {
        return name;
    }

    double getBasePrice() const {
        return price;
    }

    virtual double getFinalPrice() const {
        return price;
    }

    virtual void printInfo() const {
        std::cout << std::left << std::setw(22) << name
                  << " | Price: " << std::fixed << std::setprecision(2) << getFinalPrice();
    }
};

class DiscountedProduct : public Product {
private:
    double discountPercent;

public:
    DiscountedProduct(const std::string& name, double price, double discountPercent)
        : Product(name, price), discountPercent(0.0) {
        setDiscountPercent(discountPercent);
    }

    void setDiscountPercent(double percent) {
        if (percent < 0.0) {
            discountPercent = 0.0;
        } else if (percent > 100.0) {
            discountPercent = 100.0;
        } else {
            discountPercent = percent;
        }
    }

    double getDiscountPercent() const {
        return discountPercent;
    }

    double getFinalPrice() const override {
        return price * (1.0 - discountPercent / 100.0);
    }

    void printInfo() const override {
        std::cout << std::left << std::setw(22) << name
                  << " | Price: " << std::fixed << std::setprecision(2) << getFinalPrice()
                  << " (Discount " << discountPercent << "%)";
    }
};

#endif